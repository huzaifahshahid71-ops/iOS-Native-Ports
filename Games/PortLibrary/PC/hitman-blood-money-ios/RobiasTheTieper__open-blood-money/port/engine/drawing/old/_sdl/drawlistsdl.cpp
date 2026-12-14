#include <stddef.h>
#include "engine/drawing/old/_sdl/drawlistsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/debug/_sdl/debugstats.h"
#include "engine/drawing/old/_sdl/pipelineseedsdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/debug/_sdl/tracesdl.h"

static const float GS_ALPHA_ONE = 128.0f;
static const uint32 WHITE_PIXEL = 0xffffffff;

static SDL_GPUBuffer *CreateBuffer(SDL_GPUDevice *pDevice, SDL_GPUBufferUsageFlags Usage, uint32 lSize)
{
    SDL_GPUBufferCreateInfo Info;
    SDL_zero(Info);
    Info.usage = Usage;
    Info.size = lSize;
    return SDL_CreateGPUBuffer(pDevice, &Info);
}

static SDL_GPUSamplerAddressMode GpuAddressMode(uint32 lMode)
{
    if (lMode == DRAW_ADDR_CLAMP)
        return SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    if (lMode == DRAW_ADDR_MIRROR)
        return SDL_GPU_SAMPLERADDRESSMODE_MIRRORED_REPEAT;
    return SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
}

static SDL_GPUSampler *CreateSampler(SDL_GPUDevice *pDevice, bool bLinear, uint32 lAddrU, uint32 lAddrV)
{
    SDL_GPUSamplerCreateInfo Info;
    GpuSamplerInfo(&Info, bLinear, GpuAddressMode(lAddrU));
    // Generated mip chains blend between levels (trilinear); the PS2's own
    // chains pick the nearest level, as the GS does with MMIN 4.
    Info.mipmap_mode = Settings().bMipmaps ? SDL_GPU_SAMPLERMIPMAPMODE_LINEAR : SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    Info.address_mode_v = GpuAddressMode(lAddrV);
    Info.max_lod = 16.0f;
    // The launcher's anisotropic filtering applies to the linear samplers; the
    // GS has none, so 1 (the default) keeps the PS2's look.
    if (bLinear && Settings().lAnisotropy > 1) {
        Info.enable_anisotropy = true;
        Info.max_anisotropy = static_cast<float>(Settings().lAnisotropy);
    }
    return SDL_CreateGPUSampler(pDevice, &Info);
}

static SDL_GPUTexture *CreateWhiteTexture(SDL_GPUDevice *pDevice)
{
    SDL_GPUTexture *pTexture = GpuCreateTexture2D(pDevice, 1, 1, 1);
    SDL_GPUTransferBuffer *pTransfer = pTexture ? GpuCreateUploadBuffer(pDevice, &WHITE_PIXEL, sizeof(WHITE_PIXEL)) : 0;
    if (!pTransfer)
        return pTexture;
    SDL_GPUCommandBuffer *pCommands = SDL_AcquireGPUCommandBuffer(pDevice);
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCommands);
    GpuUploadTextureLevel(pCopy, pTransfer, 0, pTexture, 0, 0, 1, 1);
    SDL_EndGPUCopyPass(pCopy);
    SDL_SubmitGPUCommandBuffer(pCommands);
    SDL_ReleaseGPUTransferBuffer(pDevice, pTransfer);
    return pTexture;
}

// The vertex and index storage for lMaxVertices and lMaxIndices.
static bool AllocateGeometry(SDrawListSDL *pList)
{
    SDL_GPUDevice *pDevice = pList->pGpu->pDevice;
    pList->pVertices = static_cast<SDrawVertexSDL *>(SDL_malloc(pList->lMaxVertices * sizeof(SDrawVertexSDL)));
    pList->pIndices = static_cast<uint32 *>(SDL_malloc(pList->lMaxIndices * sizeof(uint32)));
    pList->pVertexBuffer = CreateBuffer(pDevice, SDL_GPU_BUFFERUSAGE_VERTEX, pList->lMaxVertices * sizeof(SDrawVertexSDL));
    pList->pIndexBuffer = CreateBuffer(pDevice, SDL_GPU_BUFFERUSAGE_INDEX, pList->lMaxIndices * sizeof(uint32));
    SDL_GPUTransferBufferCreateInfo TransferInfo;
    SDL_zero(TransferInfo);
    TransferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    TransferInfo.size = pList->lMaxVertices * sizeof(SDrawVertexSDL) + pList->lMaxIndices * sizeof(uint32);
    pList->pTransfer = SDL_CreateGPUTransferBuffer(pDevice, &TransferInfo);
    return pList->pVertices && pList->pIndices && pList->pVertexBuffer && pList->pIndexBuffer && pList->pTransfer;
}

static void ReleaseGeometry(SDrawListSDL *pList)
{
    SDL_GPUDevice *pDevice = pList->pGpu->pDevice;
    if (pList->pVertexBuffer)
        SDL_ReleaseGPUBuffer(pDevice, pList->pVertexBuffer);
    if (pList->pIndexBuffer)
        SDL_ReleaseGPUBuffer(pDevice, pList->pIndexBuffer);
    if (pList->pTransfer)
        SDL_ReleaseGPUTransferBuffer(pDevice, pList->pTransfer);
    SDL_free(pList->pVertices);
    SDL_free(pList->pIndices);
    pList->pVertexBuffer = 0;
    pList->pIndexBuffer = 0;
    pList->pTransfer = 0;
    pList->pVertices = 0;
    pList->pIndices = 0;
}

// A frame that ran out of vertices or indices dropped its later draws; the
// next frame gets twice the room. The disc's frames stay within the first size.
static void GrowGeometry(SDrawListSDL *pList)
{
    if (pList->lMaxVertices >= DRAWLIST_MAX_VERTICES * DRAWLIST_GROWTH)
        return;
    // Drain in-flight frames so the old buffers and any deferred Vulkan
    // destroys are reclaimed before allocating doubled geometry buffers.
    SDL_WaitForGPUIdle(pList->pGpu->pDevice);
    ReleaseGeometry(pList);
    pList->lMaxVertices *= 2;
    pList->lMaxIndices *= 2;
    SDL_Log("draw list: out of room; now %u vertices and %u indices a frame", pList->lMaxVertices, pList->lMaxIndices);
    if (!AllocateGeometry(pList)) {
        SDL_Log("draw list: %s; back to %u vertices", SDL_GetError(), static_cast<uint32>(DRAWLIST_MAX_VERTICES));
        ReleaseGeometry(pList);
        pList->lMaxVertices = DRAWLIST_MAX_VERTICES;
        pList->lMaxIndices = DRAWLIST_MAX_INDICES;
        AllocateGeometry(pList);
    }
}

static void PrewarmPipelines(SDrawListSDL *pList);

bool DrawListOpen(SDrawListSDL *pList, SGpuSDL *pGpu)
{
    SDL_zerop(pList);
    pList->pGpu = pGpu;
    SDL_GPUDevice *pDevice = pGpu->pDevice;
    pList->lMaxVertices = DRAWLIST_MAX_VERTICES;
    pList->lMaxIndices = DRAWLIST_MAX_INDICES;
    AllocateGeometry(pList);
    pList->pCalls = static_cast<SDrawCallSDL *>(SDL_malloc(DRAWLIST_MAX_CALLS * sizeof(SDrawCallSDL)));
    pList->pUniforms = static_cast<SDrawUniformsSDL *>(SDL_malloc(DRAWLIST_MAX_UNIFORMS * sizeof(SDrawUniformsSDL)));
    pList->pFragmentUniforms = static_cast<SFragmentUniformsSDL *>(SDL_malloc(DRAWLIST_MAX_UNIFORMS * sizeof(SFragmentUniformsSDL)));
    pList->pTextureUploads = static_cast<STextureUploadsSDL *>(SDL_calloc(1, sizeof(STextureUploadsSDL)));
    pList->pBufferUploads = static_cast<SBufferUploadsSDL *>(SDL_calloc(1, sizeof(SBufferUploadsSDL)));
    MeshRetireInto(pList->pBufferUploads);
    for (uint32 i = 0; i != g_lNrShaderBlobs && i != SDL_arraysize(pList->apVertexShaders); i++) {
        const SShaderBlobSDL *pBlob = &g_aShaderBlobs[i];
        pList->apVertexShaders[i] = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_VERTEX);
        pList->apFragmentShaders[i] = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_FRAGMENT);
        if (!pList->apVertexShaders[i] || !pList->apFragmentShaders[i]) {
            SDL_Log("shader %s: %s", pBlob->pszName, SDL_GetError());
            return false;
        }
    }
    pList->pWhiteTexture = CreateWhiteTexture(pDevice);
    for (uint32 lAddrU = 0; lAddrU != DRAW_ADDR_COUNT; lAddrU++) {
        for (uint32 lAddrV = 0; lAddrV != DRAW_ADDR_COUNT; lAddrV++) {
            for (uint32 lLinear = 0; lLinear != 2; lLinear++) {
                pList->apSamplers[DrawSamplerMode(lLinear != 0, lAddrU, lAddrV)] = CreateSampler(pDevice, lLinear != 0, lAddrU, lAddrV);
            }
        }
    }
    DrawListReset(pList);
    PrewarmPipelines(pList);
    return pList->pVertexBuffer && pList->pIndexBuffer && pList->pTransfer;
}

void DrawListClose(SDrawListSDL *pList)
{
    SDL_GPUDevice *pDevice = pList->pGpu ? pList->pGpu->pDevice : 0;
    if (!pDevice)
        return;
    for (uint32 i = 0; i != pList->lNrPipelines; i++) {
        if (pList->apPipelines[i])
            SDL_ReleaseGPUGraphicsPipeline(pDevice, pList->apPipelines[i]);
    }
    for (uint32 i = 0; i != SDL_arraysize(pList->apVertexShaders); i++) {
        if (pList->apVertexShaders[i])
            SDL_ReleaseGPUShader(pDevice, pList->apVertexShaders[i]);
        if (pList->apFragmentShaders[i])
            SDL_ReleaseGPUShader(pDevice, pList->apFragmentShaders[i]);
    }
    for (uint32 i = 0; i != DRAW_SAMPLER_COUNT; i++)
        SDL_ReleaseGPUSampler(pDevice, pList->apSamplers[i]);
    SDL_ReleaseGPUTexture(pDevice, pList->pWhiteTexture);
    ReleaseGeometry(pList);
    SDL_free(pList->pCalls);
    SDL_free(pList->pUniforms);
    SDL_free(pList->pFragmentUniforms);
    if (pList->pTextureUploads)
        TextureUploadsFree(pDevice, pList->pTextureUploads);
    SDL_free(pList->pTextureUploads);
    MeshUploadsFree(pDevice, pList->pBufferUploads);
    SDL_free(pList->pBufferUploads);
    SDL_zerop(pList);
}

void DrawListReset(SDrawListSDL *pList)
{
    pList->lGeneration++;
    if (pList->pBufferUploads && !pList->pBufferUploads->lNrPending)
        MeshReleaseRetired(pList->pGpu->pDevice, pList->pBufferUploads);
    if (pList->bVertexOverflow) {
        pList->bVertexOverflow = false;
        GrowGeometry(pList);
    }
    pList->lNrVertices = 0;
    pList->lNrIndices = 0;
    pList->lNrCalls = 0;
    pList->lNrUniforms = 0;
    pList->lNrPasses = 0;
    pList->lColorMaskOverride = 0;
    SDL_zero(pList->Override);
    pList->bKeepColor = false;
    pList->bOverflow = false;
    pList->lTarget = DRAW_TARGET_FRAME;
    DrawListSetScissor(pList, 0, 0, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT);
}

void DrawListSetScissor(SDrawListSDL *pList, int32 lLeft, int32 lTop, int32 lRight, int32 lBottom)
{
    pList->Scissor[0] = SDL_max(lLeft, 0);
    pList->Scissor[1] = SDL_max(lTop, 0);
    pList->Scissor[2] = SDL_min(lRight, static_cast<int32>(GPU_TARGET_WIDTH));
    pList->Scissor[3] = SDL_min(lBottom, static_cast<int32>(GPU_TARGET_HEIGHT));
    pList->Scissor[4] = 0;
}

void DrawListSetScissorExact(SDrawListSDL *pList, int32 lLeft, int32 lTop, int32 lRight, int32 lBottom)
{
    DrawListSetScissor(pList, lLeft, lTop, lRight, lBottom);
    pList->Scissor[4] = 1;
}

void DrawListSetTarget(SDrawListSDL *pList, uint32 lTarget)
{
    pList->lTarget = static_cast<uint8>(lTarget);
}

uint32 DrawListAddUniforms(SDrawListSDL *pList, const SDrawUniformsSDL *pVertex, const SFragmentUniformsSDL *pFragment)
{
    if (pList->lNrUniforms == DRAWLIST_MAX_UNIFORMS) {
        pList->bOverflow = true;
        return DRAWLIST_MAX_UNIFORMS - 1;
    }
    pList->pUniforms[pList->lNrUniforms] = *pVertex;
    pList->pFragmentUniforms[pList->lNrUniforms] = *pFragment;
    const SDrawOverrideSDL *pOverride = &pList->Override;
    SDL_memcpy(pList->pUniforms[pList->lNrUniforms].ClipPlane, pOverride->ClipPlane, sizeof(pOverride->ClipPlane));
    if (pOverride->bFogColor)
        SDL_memcpy(pList->pFragmentUniforms[pList->lNrUniforms].FogColor, pOverride->FogColor, sizeof(pOverride->FogColor));
    return pList->lNrUniforms++;
}

static bool SameCall(const SDrawCallSDL *pCall, const SDrawStateSDL *pState, SDL_GPUTexture *pTexture, uint32 lSampler, uint32 lUniforms,
    uint32 lFixAlpha, const int32 *pScissor, uint8 lTarget)
{
    return !pCall->pPass && !pCall->bIndexed && !pCall->pVertexBuffer && !pCall->lNrExtraTextures && pCall->lTarget == lTarget && pCall->pTexture == pTexture &&
        pCall->lSampler == lSampler &&
        pCall->lUniforms == lUniforms && pCall->lFixAlpha == lFixAlpha && SDL_memcmp(&pCall->State, pState, sizeof(*pState)) == 0 &&
        SDL_memcmp(pCall->Scissor, pScissor, sizeof(pCall->Scissor)) == 0;
}

static SDrawCallSDL *NewCall(SDrawListSDL *pList, const SDrawStateSDL *pState, SDL_GPUTexture *pTexture, uint32 lSampler, uint32 lUniforms, uint32 lFixAlpha)
{
    if (pList->lNrCalls == DRAWLIST_MAX_CALLS) {
        pList->bOverflow = true;
        return 0;
    }
    SDrawCallSDL *pCall = &pList->pCalls[pList->lNrCalls++];
    SDL_zerop(pCall);
    pCall->State = *pState;
    pCall->pTexture = pTexture ? pTexture : pList->pWhiteTexture;
    pCall->lSampler = lSampler;
    pCall->lUniforms = lUniforms;
    pCall->lFixAlpha = lFixAlpha;
    SDL_memcpy(pCall->Scissor, pList->Scissor, sizeof(pCall->Scissor));
    pCall->lTarget = pList->lTarget;
    return pCall;
}

static SDrawStateSDL MaskedState(const SDrawListSDL *pList, const SDrawStateSDL *pState)
{
    SDrawStateSDL State = *pState;
    if (pList->lColorMaskOverride)
        State.lColorMask = pList->lColorMaskOverride;
    if (pList->Override.lStencil)
        State.lStencil = pList->Override.lStencil;
    if (pList->Override.bOpaqueDestAlpha && State.bBlend && State.lBlendC == GS_BLEND_DEST_ALPHA)
        State.bBlend = 0;
    if (pList->Override.bFlipCull) {
        if (State.lCull == DRAW_CULL_BACK)
            State.lCull = DRAW_CULL_FRONT;
        else if (State.lCull == DRAW_CULL_FRONT)
            State.lCull = DRAW_CULL_BACK;
    }
    return State;
}

SDrawVertexSDL *DrawListAddVertices(SDrawListSDL *pList, const SDrawStateSDL *pState, SDL_GPUTexture *pTexture, uint32 lSampler,
    uint32 lUniforms, uint32 lFixAlpha, uint32 lNrVertices)
{
    if (pList->lNrVertices + lNrVertices > pList->lMaxVertices) {
        pList->bOverflow = true;
        pList->bVertexOverflow = true;
        return 0;
    }
    SDrawStateSDL State = MaskedState(pList, pState);
    SDL_GPUTexture *pBound = pTexture ? pTexture : pList->pWhiteTexture;
    SDrawCallSDL *pCall = pList->lNrCalls ? &pList->pCalls[pList->lNrCalls - 1] : 0;
    if (!pCall || !SameCall(pCall, &State, pBound, lSampler, lUniforms, lFixAlpha, pList->Scissor, pList->lTarget) ||
        pCall->lFirstVertex + pCall->lCount != pList->lNrVertices) {
        pCall = NewCall(pList, &State, pTexture, lSampler, lUniforms, lFixAlpha);
        if (!pCall)
            return 0;
        pCall->lFirstVertex = pList->lNrVertices;
    }
    pCall->lCount += lNrVertices;
    SDrawVertexSDL *pVertices = &pList->pVertices[pList->lNrVertices];
    pList->lNrVertices += lNrVertices;
    return pVertices;
}

SDrawVertexSDL *DrawListAddIndexed(SDrawListSDL *pList, const SDrawStateSDL *pState, SDL_GPUTexture *pTexture, uint32 lSampler,
    uint32 lUniforms, uint32 lFixAlpha, uint32 lNrVertices, uint32 lNrIndices, uint32 **ppIndices)
{
    if (pList->lNrVertices + lNrVertices > pList->lMaxVertices || pList->lNrIndices + lNrIndices > pList->lMaxIndices) {
        pList->bOverflow = true;
        pList->bVertexOverflow = true;
        return 0;
    }
    SDrawStateSDL State = MaskedState(pList, pState);
    SDrawCallSDL *pCall = NewCall(pList, &State, pTexture, lSampler, lUniforms, lFixAlpha);
    if (!pCall)
        return 0;
    pCall->bIndexed = true;
    pCall->lFirstIndex = pList->lNrIndices;
    pCall->lCount = lNrIndices;
    pCall->lFirstVertex = pList->lNrVertices;
    *ppIndices = &pList->pIndices[pList->lNrIndices];
    pList->lNrIndices += lNrIndices;
    SDrawVertexSDL *pVertices = &pList->pVertices[pList->lNrVertices];
    pList->lNrVertices += lNrVertices;
    return pVertices;
}

SDrawVertexSDL *DrawListReserveVertices(SDrawListSDL *pList, uint32 lNrVertices, uint32 *pFirst)
{
    if (pList->lNrVertices + lNrVertices > pList->lMaxVertices) {
        pList->bOverflow = true;
        pList->bVertexOverflow = true;
        return 0;
    }
    *pFirst = pList->lNrVertices;
    SDrawVertexSDL *pVertices = &pList->pVertices[pList->lNrVertices];
    pList->lNrVertices += lNrVertices;
    return pVertices;
}

bool DrawListAddMesh(SDrawListSDL *pList, const SDrawStateSDL *pState, SDL_GPUTexture *pTexture, uint32 lSampler, uint32 lUniforms,
    uint32 lFixAlpha, SDL_GPUBuffer *pVertexBuffer, SDL_GPUBuffer *pIndexBuffer, bool bIndex16,
    uint32 lFirstIndex, uint32 lNrIndices, uint32 lBaseVertex)
{
    SDrawStateSDL State = MaskedState(pList, pState);
    SDrawCallSDL *pCall = NewCall(pList, &State, pTexture, lSampler, lUniforms, lFixAlpha);
    if (!pCall)
        return false;
    pCall->pVertexBuffer = pVertexBuffer;
    pCall->pIndexBuffer = pIndexBuffer;
    pCall->bIndexed = true;
    pCall->bIndex16 = bIndex16;
    pCall->lFirstIndex = lFirstIndex;
    pCall->lCount = lNrIndices;
    pCall->lFirstVertex = lBaseVertex;
    return true;
}

void DrawListSetExtraTextures(SDrawListSDL *pList, uint32 lNrTextures, SDL_GPUTexture *const *ppTextures, const uint32 *pSamplers)
{
    if (!pList->lNrCalls || pList->pCalls[pList->lNrCalls - 1].pPass)
        return;
    SDrawCallSDL *pCall = &pList->pCalls[pList->lNrCalls - 1];
    if (lNrTextures > DRAW_MAX_EXTRA_TEXTURES)
        lNrTextures = DRAW_MAX_EXTRA_TEXTURES;
    pCall->lNrExtraTextures = static_cast<uint8>(lNrTextures);
    for (uint32 i = 0; i != lNrTextures; i++) {
        pCall->apExtraTextures[i] = ppTextures[i] ? ppTextures[i] : pList->pWhiteTexture;
        pCall->aExtraSamplers[i] = static_cast<uint8>(pSamplers[i]);
    }
}

void DrawListAddPass(SDrawListSDL *pList, void (*pRun)(void *pData, SDL_GPUCommandBuffer *pCommands), void *pData,
    SDL_GPUTexture *pColorTarget, bool bClearColor)
{
    if (pList->lNrPasses == DRAWLIST_MAX_PASSES || pList->lNrCalls == DRAWLIST_MAX_CALLS) {
        pList->bOverflow = true;
        return;
    }
    SDrawPassSDL *pPass = &pList->aPasses[pList->lNrPasses++];
    pPass->pRun = pRun;
    pPass->pData = pData;
    pPass->pColorTarget = pColorTarget;
    pPass->bClearColor = bClearColor;
    pPass->pDepthTarget = 0;
    pPass->bClearDepth = false;
    pPass->bSkipCalls = false;
    SDrawCallSDL *pCall = &pList->pCalls[pList->lNrCalls++];
    SDL_zerop(pCall);
    pCall->pPass = pPass;
}

void DrawListAddTargetPass(SDrawListSDL *pList, SDL_GPUTexture *pColorTarget, bool bClearColor, SDL_GPUTexture *pDepthTarget, bool bClearDepth)
{
    uint32 lPass = pList->lNrPasses;
    DrawListAddPass(pList, 0, 0, pColorTarget, bClearColor);
    if (pList->lNrPasses == lPass)
        return;
    pList->aPasses[lPass].pDepthTarget = pDepthTarget;
    pList->aPasses[lPass].bClearDepth = bClearDepth;
}

static bool WritesFrameDepth(const SDrawCallSDL *pCall)
{
    return !pCall->pPass && pCall->State.bDepthWrite && pCall->State.lDepthTest != DRAW_DEPTH_ALWAYS && pCall->lTarget == DRAW_TARGET_FRAME;
}

void DrawListHoistDepthWriters(SDrawListSDL *pList, uint32 lFirst, uint32 lSplit)
{
    const uint32 lEnd = pList->lNrCalls;
    if (pList->bOverflow || lFirst >= lSplit || lSplit >= lEnd)
        return;
    uint32 lLimit = lFirst;
    while (lLimit != lSplit && !pList->pCalls[lLimit].pPass)
        lLimit++;
    static SDrawCallSDL *s_pScratch;
    static uint32 s_lScratch;
    const uint32 lCount = lEnd - lFirst;
    if (lCount > s_lScratch) {
        SDrawCallSDL *pScratch = static_cast<SDrawCallSDL *>(SDL_realloc(s_pScratch, lCount * sizeof(SDrawCallSDL)));
        if (!pScratch)
            return;
        s_pScratch = pScratch;
        s_lScratch = lCount;
    }
    uint32 n = 0;
    for (uint32 i = lFirst; i != lLimit; i++) {
        if (WritesFrameDepth(&pList->pCalls[i]))
            s_pScratch[n++] = pList->pCalls[i];
    }
    for (uint32 i = lSplit; i != lEnd; i++)
        s_pScratch[n++] = pList->pCalls[i];
    for (uint32 i = lFirst; i != lLimit; i++) {
        if (!WritesFrameDepth(&pList->pCalls[i]))
            s_pScratch[n++] = pList->pCalls[i];
    }
    for (uint32 i = lLimit; i != lSplit; i++)
        s_pScratch[n++] = pList->pCalls[i];
    SDL_memcpy(&pList->pCalls[lFirst], s_pScratch, lCount * sizeof(SDrawCallSDL));
}

void DrawListCancelPasses(SDrawListSDL *pList, void *pData)
{
    for (uint32 i = 0; i != pList->lNrPasses; i++) {
        SDrawPassSDL *pPass = &pList->aPasses[i];
        if (pPass->pData != pData)
            continue;
        pPass->bSkipCalls = pPass->pColorTarget && pPass->pColorTarget != pList->pGpu->pColorTarget;
        pPass->pRun = 0;
        pPass->pData = 0;
        pPass->pColorTarget = 0;
    }
}

void DrawListSetColorMaskOverride(SDrawListSDL *pList, uint8 lColorMask)
{
    pList->lColorMaskOverride = lColorMask;
}

void DrawListSetOverride(SDrawListSDL *pList, const SDrawOverrideSDL *pOverride)
{
    pList->Override = *pOverride;
}

void DrawListClearOverride(SDrawListSDL *pList)
{
    SDL_zero(pList->Override);
}

void DrawListKeepColor(SDrawListSDL *pList)
{
    pList->bKeepColor = true;
}

void DrawStateOpaque(SDrawStateSDL *pState)
{
    SDL_zerop(pState);
    pState->lBlendA = GS_BLEND_SOURCE;
    pState->lBlendB = GS_BLEND_DEST;
    pState->lBlendC = GS_BLEND_SOURCE_ALPHA;
    pState->lBlendD = GS_BLEND_DEST;
    pState->lDepthTest = DRAW_DEPTH_GEQUAL;
    pState->bDepthWrite = 1;
    pState->lColorMask = 0xf;
    pState->lPrimitive = DRAW_TRIANGLES;
}

void DrawVertexAttributes(SDL_GPUVertexAttribute *pAttributes)
{
    GpuVertexAttribute(&pAttributes[0], 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(SDrawVertexSDL, Position));
    GpuVertexAttribute(&pAttributes[1], 1, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(SDrawVertexSDL, UV));
    GpuVertexAttribute(&pAttributes[2], 2, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(SDrawVertexSDL, Color));
}

uint32 DrawSampler(bool bLinear, bool bClampU, bool bClampV)
{
    if (bClampU && bClampV)
        return bLinear ? DRAW_SAMPLER_LINEAR_CLAMP : DRAW_SAMPLER_POINT_CLAMP;
    if (bClampU)
        return bLinear ? DRAW_SAMPLER_LINEAR_CLAMP_U : DRAW_SAMPLER_POINT_CLAMP_U;
    if (bClampV)
        return bLinear ? DRAW_SAMPLER_LINEAR_CLAMP_V : DRAW_SAMPLER_POINT_CLAMP_V;
    return bLinear ? DRAW_SAMPLER_LINEAR_REPEAT : DRAW_SAMPLER_POINT_REPEAT;
}

uint32 DrawSamplerMode(bool bLinear, uint32 lAddrU, uint32 lAddrV)
{
    if (lAddrU < DRAW_ADDR_MIRROR && lAddrV < DRAW_ADDR_MIRROR)
        return DrawSampler(bLinear, lAddrU == DRAW_ADDR_CLAMP, lAddrV == DRAW_ADDR_CLAMP);
    // 5 mirrored pairs: (M,R)=0, (M,C)=1, (R,M)=2, (C,M)=3, (M,M)=4 -> indices 8..17.
    uint32 lPair = 4;
    if (lAddrU == DRAW_ADDR_MIRROR && lAddrV != DRAW_ADDR_MIRROR)
        lPair = lAddrV;
    else if (lAddrU != DRAW_ADDR_MIRROR && lAddrV == DRAW_ADDR_MIRROR)
        lPair = 2 + lAddrU;
    return 8 + lPair * 2 + (bLinear ? 1u : 0u);
}

void DrawPixelToClip(float *pScreenToClip, float fWidth, float fHeight)
{
    SDL_memset(pScreenToClip, 0, 16 * sizeof(float));
    pScreenToClip[0] = 2.0f / fWidth;
    pScreenToClip[5] = -2.0f / fHeight;
    pScreenToClip[10] = 1.0f;
    pScreenToClip[12] = -1.0f;
    pScreenToClip[13] = 1.0f;
    pScreenToClip[15] = 1.0f;
}

uint8 DrawSurfaceLightShader()
{
    static const uint8 s_lProgram = ShaderIndexSDL("surfacelight");
    return s_lProgram;
}

void DrawUniformsDefault(SDrawUniformsSDL *pUniforms)
{
    SDL_zerop(pUniforms);
    for (uint32 i = 0; i != 4; i++)
        pUniforms->ColorScale[i] = 1.0f;
}

void DrawListFillRect(SDrawListSDL *pList, float fLeft, float fTop, float fRight, float fBottom, uint32 lColor, bool bColor, bool bDepth, uint8 lAlpha)
{
    if (TraceLevelSDL(TRACE_DRAW))
        SDL_Log("fill: %.0f,%.0f to %.0f,%.0f col %06x coloron %d", fLeft, fTop, fRight, fBottom, lColor & 0xffffff,
            bColor ? 1 : 0);
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    // Fills are in the game's screen pixels; one reaching a border of the 4:3
    // picture (a camera clear, a letterbox bar) reaches the widescreen border.
    GpuScreenToClip(Vertex.ObjectToClip, 0.0f, 0.0f);
    GpuWidenScreenEdges(&fLeft, &fRight);
    SFragmentUniformsSDL Fragment;
    SDL_zero(Fragment);
    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    SDrawStateSDL State;
    DrawStateOpaque(&State);
    State.lDepthTest = DRAW_DEPTH_ALWAYS;
    State.bDepthWrite = bDepth;
    State.lColorMask = bColor ? 0xf : 0;
    SDrawVertexSDL *pVertices = DrawListAddVertices(pList, &State, 0, DRAW_SAMPLER_POINT_CLAMP, lUniforms, 0, 6);
    if (!pVertices)
        return;
    const float Corners[6][2] = { { fLeft, fTop }, { fRight, fTop }, { fLeft, fBottom }, { fRight, fTop }, { fRight, fBottom }, { fLeft, fBottom } };
    for (uint32 i = 0; i != 6; i++) {
        pVertices[i].Position[0] = Corners[i][0];
        pVertices[i].Position[1] = Corners[i][1];
        pVertices[i].Position[2] = 0.0f;
        pVertices[i].Position[3] = 1.0f;
        pVertices[i].UV[0] = 0.0f;
        pVertices[i].UV[1] = 0.0f;
        pVertices[i].Color[0] = static_cast<uint8>(lColor >> 16);
        pVertices[i].Color[1] = static_cast<uint8>(lColor >> 8);
        pVertices[i].Color[2] = static_cast<uint8>(lColor);
        pVertices[i].Color[3] = lAlpha;
    }
}

static void BlendFactor(int32 lCoefficient, uint8 lAlpha, SDL_GPUBlendFactor *pFactor)
{
    const SDL_GPUBlendFactor Factors[3] = { SDL_GPU_BLENDFACTOR_SRC_ALPHA, SDL_GPU_BLENDFACTOR_DST_ALPHA, SDL_GPU_BLENDFACTOR_CONSTANT_COLOR };
    const SDL_GPUBlendFactor Inverse[3] = { SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA,
        SDL_GPU_BLENDFACTOR_ONE_MINUS_CONSTANT_COLOR };
    if (lCoefficient == 0)
        *pFactor = SDL_GPU_BLENDFACTOR_ZERO;
    else if (lCoefficient == 1 || lCoefficient == 3)
        *pFactor = Factors[lAlpha];
    else if (lCoefficient == 2)
        *pFactor = SDL_GPU_BLENDFACTOR_ONE;
    else
        *pFactor = Inverse[lAlpha];
}

static int32 BlendCoefficient(const SDrawStateSDL *pState, uint8 lInput, bool *pNegative)
{
    int32 lScaled = (pState->lBlendA == lInput ? 1 : 0) - (pState->lBlendB == lInput ? 1 : 0);
    bool bConstant = pState->lBlendD == lInput;
    *pNegative = lScaled < 0 && !bConstant;
    if (lScaled == 0)
        return bConstant ? 2 : 0;
    if (lScaled > 0)
        return bConstant ? 2 : 1;
    return bConstant ? 4 : 3;
}

bool DrawStateOnlyDarkens(const SDrawStateSDL *pState)
{
    if (!pState->bBlend)
        return false;
    if (pState->lBlendFactors == DRAW_BLEND_INVERSE_COLOR || pState->lBlendFactors == DRAW_BLEND_MODULATE)
        return true;
    if (pState->lBlendFactors != DRAW_BLEND_GS)
        return false;
    // No source term, or only a subtracted one.
    bool bNegative = false;
    const int32 lSource = BlendCoefficient(pState, GS_BLEND_SOURCE, &bNegative);
    return lSource == 0 || lSource == 3;
}

static void FillBlendState(const SDrawStateSDL *pState, SDL_GPUColorTargetBlendState *pBlend)
{
    SDL_zerop(pBlend);
    pBlend->color_write_mask = pState->lColorMask;
    pBlend->enable_color_write_mask = true;
    if (!pState->bBlend)
        return;
    bool bSourceNegative = false;
    bool bDestNegative = false;
    int32 lSource = BlendCoefficient(pState, GS_BLEND_SOURCE, &bSourceNegative);
    int32 lDest = BlendCoefficient(pState, GS_BLEND_DEST, &bDestNegative);
    pBlend->enable_blend = true;
    pBlend->src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    pBlend->dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    pBlend->alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    pBlend->color_blend_op = SDL_GPU_BLENDOP_ADD;
    if (pState->lBlendFactors == DRAW_BLEND_PREMULTIPLIED) {
        pBlend->src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        pBlend->dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        return;
    }
    if (pState->lBlendFactors == DRAW_BLEND_INVERSE_COLOR) {
        pBlend->src_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        pBlend->dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR;
        return;
    }
    if (pState->lBlendFactors == DRAW_BLEND_MODULATE) {
        pBlend->src_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        pBlend->dst_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_COLOR;
        return;
    }
    if (pState->lBlendFactors == DRAW_BLEND_MAX) {
        pBlend->src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        pBlend->dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        pBlend->color_blend_op = SDL_GPU_BLENDOP_MAX;
        return;
    }
    BlendFactor(lSource, pState->lBlendC, &pBlend->src_color_blendfactor);
    BlendFactor(lDest, pState->lBlendC, &pBlend->dst_color_blendfactor);
    if (bSourceNegative)
        pBlend->color_blend_op = SDL_GPU_BLENDOP_REVERSE_SUBTRACT;
    else if (bDestNegative)
        pBlend->color_blend_op = SDL_GPU_BLENDOP_SUBTRACT;
}

static SDL_GPUCompareOp DepthCompare(uint8 lDepthTest)
{
    switch (lDepthTest) {
    case DRAW_DEPTH_NEVER:
        return SDL_GPU_COMPAREOP_NEVER;
    case DRAW_DEPTH_GEQUAL:
        return SDL_GPU_COMPAREOP_GREATER_OR_EQUAL;
    case DRAW_DEPTH_GREATER:
        return SDL_GPU_COMPAREOP_GREATER;
    case DRAW_DEPTH_LESS:
        return SDL_GPU_COMPAREOP_LESS;
    default:
        return SDL_GPU_COMPAREOP_ALWAYS;
    }
}

static void FillStencilState(const SDrawStateSDL *pState, SDL_GPUDepthStencilState *pDepthStencil)
{
    SDL_GPUStencilOpState Op;
    SDL_zero(Op);
    Op.fail_op = SDL_GPU_STENCILOP_KEEP;
    Op.depth_fail_op = SDL_GPU_STENCILOP_KEEP;
    Op.pass_op = SDL_GPU_STENCILOP_KEEP;
    Op.compare_op = SDL_GPU_COMPAREOP_EQUAL;
    if (pState->lStencil == DRAW_STENCIL_WRITE) {
        Op.pass_op = SDL_GPU_STENCILOP_REPLACE;
        Op.compare_op = SDL_GPU_COMPAREOP_ALWAYS;
    } else if (pState->lStencil == DRAW_STENCIL_CLEAR) {
        Op.pass_op = SDL_GPU_STENCILOP_ZERO;
    }
    pDepthStencil->enable_stencil_test = true;
    pDepthStencil->front_stencil_state = Op;
    pDepthStencil->back_stencil_state = Op;
    pDepthStencil->compare_mask = 0xff;
    pDepthStencil->write_mask = 0xff;
}

static void AlphaFailState(const SDrawStateSDL *pState, SDrawStateSDL *pFail)
{
    *pFail = *pState;
    pFail->lAlphaFail = DRAW_ALPHA_FAIL_NONE;
    if (pState->lAlphaFail == DRAW_ALPHA_FAIL_DEPTH) {
        pFail->lColorMask = 0;
        return;
    }
    pFail->bDepthWrite = 0;
    if (pState->lAlphaFail == DRAW_ALPHA_FAIL_RGB)
        pFail->lColorMask &= DRAW_COLOR_MASK_RGB;
}

struct SBoundResourcesSDL {
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    SDL_GPUIndexElementSize IndexSize;
    uint32 lNrSamplers;
    SDL_GPUTextureSamplerBinding aSamplers[1 + DRAW_MAX_EXTRA_TEXTURES];

    void Reset()
    {
        pVertexBuffer = 0;
        pIndexBuffer = 0;
        IndexSize = SDL_GPU_INDEXELEMENTSIZE_16BIT;
        lNrSamplers = 0;
    }
};

static void DrawCallPrimitives(SDL_GPURenderPass *pPass, const SDrawCallSDL *pCall)
{
    if (pCall->bIndexed)
        SDL_DrawGPUIndexedPrimitives(pPass, pCall->lCount, 1, pCall->lFirstIndex, static_cast<Sint32>(pCall->lFirstVertex), 0);
    else
        SDL_DrawGPUPrimitives(pPass, pCall->lCount, 1, pCall->lFirstVertex, 0);
}

static float InvertedAlphaTest(float fMethod)
{
    static const uint8 Inverse[8] = { 1, 0, 5, 6, 7, 2, 3, 4 };
    return static_cast<float>(Inverse[static_cast<uint32>(fMethod) & 7]);
}

static uint32 PipelineHash(const SDrawStateSDL *pState)
{
    const uint8 *pBytes = reinterpret_cast<const uint8 *>(pState);
    uint32 lHash = 2166136261u;
    for (uint32 i = 0; i != sizeof(*pState); i++)
        lHash = (lHash ^ pBytes[i]) * 16777619u;
    return lHash & (DRAWLIST_PIPELINE_HASH - 1);
}

// The draw states pipelines were made for, kept in the user's cache folder
// (pipelines.txt) and made again when the draw list opens, before a level is
// loaded: a graphics driver compiles a pipeline when it is created, which
// takes several milliseconds even on a fast PC the first time it meets it (a
// new install, a driver update), so one first made in play misses frames.
// A line is the program's name and the state's bytes in hex, its program
// byte zero: the name survives programs being added to the manifest. The
// header names the state's size and the file's version; a file with another
// header is started again. s_apPipelineSeed (pipelineseedsdl.h) holds the states
// a play through every mission made, for players who have not yet met them.
static const char PIPELINE_FILE[] = "pipelines.txt";
static const uint32 PIPELINE_FILE_VERSION = 1;
static bool s_bPrewarming;
static bool s_bPipelineFileChecked;

static void PipelineFileHeader(char *pszHeader, size_t lSize)
{
    SDL_snprintf(pszHeader, lSize, "openblood pipelines %u %u", PIPELINE_FILE_VERSION, static_cast<uint32>(sizeof(SDrawStateSDL)));
}

static void FormatPipelineState(const SDrawStateSDL *pState, char *pszLine, size_t lSize)
{
    SDrawStateSDL State = *pState;
    State.lShader = 0;
    const uint8 *pBytes = reinterpret_cast<const uint8 *>(&State);
    int lUsed = SDL_snprintf(pszLine, lSize, "%s ", g_aShaderBlobs[pState->lShader].pszName);
    for (uint32 i = 0; i != sizeof(State) && lUsed > 0 && static_cast<size_t>(lUsed) + 3 < lSize; i++)
        lUsed += SDL_snprintf(pszLine + lUsed, lSize - lUsed, "%02x", pBytes[i]);
}

static bool ParsePipelineState(const char *pszLine, SDrawStateSDL *pState)
{
    const char *pszSpace = SDL_strchr(pszLine, ' ');
    if (!pszSpace)
        return false;
    const size_t lNameLength = static_cast<size_t>(pszSpace - pszLine);
    uint32 lShader = g_lNrShaderBlobs;
    for (uint32 i = 0; i != g_lNrShaderBlobs; i++) {
        if (SDL_strlen(g_aShaderBlobs[i].pszName) == lNameLength && SDL_strncmp(g_aShaderBlobs[i].pszName, pszLine, lNameLength) == 0) {
            lShader = i;
            break;
        }
    }
    if (lShader == g_lNrShaderBlobs || lShader > 255)
        return false;
    uint8 *pBytes = reinterpret_cast<uint8 *>(pState);
    const char *pszHex = pszSpace + 1;
    for (uint32 i = 0; i != sizeof(*pState); i++) {
        const char szByte[3] = { pszHex[0], pszHex[0] ? pszHex[1] : '\0', '\0' };
        char *pszEnd = 0;
        const unsigned long lByte = SDL_strtoul(szByte, &pszEnd, 16);
        if (pszEnd != szByte + 2)
            return false;
        pBytes[i] = static_cast<uint8>(lByte);
        pszHex += 2;
    }
    pState->lShader = static_cast<uint8>(lShader);
    return true;
}

static SDL_GPUGraphicsPipeline *FindPipeline(SDrawListSDL *pList, const SDrawStateSDL *pState);

static void PrewarmLine(SDrawListSDL *pList, const char *pszLine, uint32 *plCount)
{
    SDrawStateSDL State;
    if (!ParsePipelineState(pszLine, &State) || State.lShader >= SDL_arraysize(pList->apVertexShaders) || !pList->apVertexShaders[State.lShader])
        return;
    const uint32 lBefore = pList->lNrPipelines;
    FindPipeline(pList, &State);
    *plCount += pList->lNrPipelines - lBefore;
}

// The seed's and the file's states, made now. A file from another version
// is replaced by one with only the header.
static void PrewarmPipelines(SDrawListSDL *pList)
{
    const uint64 lStart = SDL_GetTicksNS();
    uint32 lCount = 0;
    s_bPrewarming = true;
    for (uint32 i = 0; i != SDL_arraysize(s_apPipelineSeed); i++)
        PrewarmLine(pList, s_apPipelineSeed[i], &lCount);
    const uint32 lSeeded = lCount;
    char szPath[USER_FILE_MAX_PATH];
    UserCachePath(PIPELINE_FILE, szPath);
    char szHeader[64];
    PipelineFileHeader(szHeader, sizeof(szHeader));
    size_t lSize = 0;
    char *pText = static_cast<char *>(SDL_LoadFile(szPath, &lSize));
    bool bCurrent = false;
    if (pText) {
        char *pLine = pText;
        bool bFirst = true;
        while (pLine && *pLine) {
            char *pNext = SDL_strchr(pLine, '\n');
            if (pNext)
                *pNext++ = 0;
            const size_t lLength = SDL_strlen(pLine);
            if (lLength && pLine[lLength - 1] == '\r')
                pLine[lLength - 1] = 0;
            if (bFirst) {
                bCurrent = SDL_strcmp(pLine, szHeader) == 0;
                bFirst = false;
                if (!bCurrent)
                    break;
            } else {
                PrewarmLine(pList, pLine, &lCount);
            }
            pLine = pNext;
        }
        SDL_free(pText);
    }
    s_bPrewarming = false;
    s_bPipelineFileChecked = bCurrent;
    SDL_Log("pipelines: made %u ahead in %.1f ms (%u from the seed, %u from %s)", lCount,
        static_cast<double>(SDL_GetTicksNS() - lStart) / SDL_NS_PER_MS, lSeeded, lCount - lSeeded, bCurrent ? szPath : "no file");
}

// A state first met in play, for PrewarmPipelines next time.
static void RememberPipeline(const SDrawStateSDL *pState)
{
    char szPath[USER_FILE_MAX_PATH];
    UserCachePath(PIPELINE_FILE, szPath);
    SDL_IOStream *pFile = 0;
    if (!s_bPipelineFileChecked) {
        // No file, or one from another version: start it again.
        if (!UserFileMakeParent(szPath))
            return;
        pFile = SDL_IOFromFile(szPath, "w");
        if (pFile) {
            char szHeader[64];
            PipelineFileHeader(szHeader, sizeof(szHeader));
            SDL_IOprintf(pFile, "%s\n", szHeader);
        }
        s_bPipelineFileChecked = true;
    } else {
        pFile = SDL_IOFromFile(szPath, "a");
    }
    if (!pFile)
        return;
    char szLine[128];
    FormatPipelineState(pState, szLine, sizeof(szLine));
    SDL_IOprintf(pFile, "%s\n", szLine);
    SDL_CloseIO(pFile);
}

static SDL_GPUGraphicsPipeline *FindPipeline(SDrawListSDL *pList, const SDrawStateSDL *pState)
{
    uint32 lSlot = PipelineHash(pState);
    for (; pList->aPipelineHash[lSlot]; lSlot = (lSlot + 1) & (DRAWLIST_PIPELINE_HASH - 1)) {
        const uint32 lIndex = pList->aPipelineHash[lSlot] - 1u;
        if (SDL_memcmp(&pList->aPipelineStates[lIndex], pState, sizeof(*pState)) == 0)
            return pList->apPipelines[lIndex];
    }
    if (pList->lNrPipelines == DRAWLIST_MAX_PIPELINES)
        return 0;
    uint32 lPitch = sizeof(SDrawVertexSDL);
    SDL_GPUVertexAttribute Attributes[9];
    DrawVertexAttributes(Attributes);
    uint32 lNrAttributes = DRAW_VERTEX_ATTRIBUTES;
    if (pState->lVertexFormat == DRAW_VERTEX_PC_MATERIAL) {
        static const struct {
            SDL_GPUVertexElementFormat Format;
            uint32 lOffset;
        } s_aPcMaterial[] = {
            { SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, Tangent) },
            { SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, Binormal) },
            { SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, Normal) },
            { SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, LightDir) },
            { SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(SDrawPcMaterialVertexSDL, Ambient) },
            { SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(SDrawPcMaterialVertexSDL, LightColor) },
        };
        lPitch = sizeof(SDrawPcMaterialVertexSDL);
        for (uint32 i = 0; i != SDL_arraysize(s_aPcMaterial); i++, lNrAttributes++)
            GpuVertexAttribute(&Attributes[lNrAttributes], lNrAttributes, s_aPcMaterial[i].Format, s_aPcMaterial[i].lOffset);
    }
    SDL_GPUColorTargetDescription Target;
    SDL_zero(Target);
    Target.format = pList->pGpu->ColorFormat;
    FillBlendState(pState, &Target.blend_state);
    SDL_GPUGraphicsPipelineCreateInfo Info;
    SDL_zero(Info);
    Info.vertex_shader = pList->apVertexShaders[pState->lShader];
    Info.fragment_shader = pList->apFragmentShaders[pState->lShader];
    SDL_GPUVertexBufferDescription Buffer;
    GpuSetVertexInput(&Info, &Buffer, lPitch, Attributes, lNrAttributes);
    Info.primitive_type = pState->lPrimitive == DRAW_LINES ? SDL_GPU_PRIMITIVETYPE_LINELIST : SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    Info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    // The GS screen's y runs down (GsScreenToClip flips it), so a triangle
    // whose decoded winding agrees with its normals is clockwise in clip space:
    // the back of the model is the pipeline's counter-clockwise front face.
    // A reflected camera reverses triangle winding, so DRAW_CULL_FRONT culls
    // the opposite (back) face of the pipeline.
    if (pState->lCull == DRAW_CULL_BACK)
        Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_FRONT;
    else if (pState->lCull == DRAW_CULL_FRONT)
        Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_BACK;
    else
        Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    Info.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
    // Depth clamping (enable_depth_clip false) where the device has it.
    // OPENBLOOD_DEPTH_CLIP=1 clips at the far plane instead, as GPUs without
    // clamping do (the Retroid Pocket's Adreno drew M02's sky in pieces).
    static int s_lDepthClip = -1;
    if (s_lDepthClip < 0)
        s_lDepthClip = SDL_getenv("OPENBLOOD_DEPTH_CLIP") ? 1 : 0;
    Info.rasterizer_state.enable_depth_clip = s_lDepthClip != 0;
    Info.depth_stencil_state.compare_op = DepthCompare(pState->lDepthTest);
    Info.depth_stencil_state.enable_depth_test = true;
    Info.depth_stencil_state.enable_depth_write = pState->bDepthWrite != 0;
    if (pState->lStencil && pList->pGpu->bStencil)
        FillStencilState(pState, &Info.depth_stencil_state);
    Info.target_info.color_target_descriptions = &Target;
    Info.target_info.num_color_targets = 1;
    Info.target_info.depth_stencil_format = pList->pGpu->DepthFormat;
    Info.target_info.has_depth_stencil_target = true;
    SDL_GPUGraphicsPipeline *pPipeline = GpuCreateGraphicsPipeline(pList->pGpu->pDevice, &Info);
    if (!pPipeline)
        SDL_Log("pipeline %s: %s", g_aShaderBlobs[pState->lShader].pszName, SDL_GetError());
    if (pPipeline && !s_bPrewarming) {
        RememberPipeline(pState);
        if (TraceLevelSDL(TRACE_PIPELINES))
            SDL_Log("pipeline %u at frame %u: %s", pList->lNrPipelines, DebugStatsFrame(), g_aShaderBlobs[pState->lShader].pszName);
    }
    // Cache failed states too. Retrying an invalid shader or pipeline for
    // every draw can spend the entire frame in the graphics driver.
    pList->aPipelineStates[pList->lNrPipelines] = *pState;
    pList->apPipelines[pList->lNrPipelines++] = pPipeline;
    pList->aPipelineHash[lSlot] = static_cast<uint16>(pList->lNrPipelines);
    return pPipeline;
}

static void Upload(SDrawListSDL *pList, SDL_GPUCommandBuffer *pCommands)
{
    TextureStreamCollect(pList);
    if (!pList->lNrVertices && !pList->lNrIndices && !pList->pTextureUploads->lNrPending && !pList->pBufferUploads->lNrPending)
        return;
    SDL_GPUDevice *pDevice = pList->pGpu->pDevice;
    uint32 lVertexBytes = pList->lNrVertices * sizeof(SDrawVertexSDL);
    uint32 lIndexBytes = pList->lNrIndices * sizeof(uint32);
    if (lVertexBytes || lIndexBytes) {
        uint8 *pMapped = static_cast<uint8 *>(SDL_MapGPUTransferBuffer(pDevice, pList->pTransfer, true));
        if (pMapped) {
            if (lVertexBytes)
                SDL_memcpy(pMapped, pList->pVertices, lVertexBytes);
            if (lIndexBytes)
                SDL_memcpy(pMapped + lVertexBytes, pList->pIndices, lIndexBytes);
            SDL_UnmapGPUTransferBuffer(pDevice, pList->pTransfer);
        } else {
            lVertexBytes = 0;
            lIndexBytes = 0;
        }
    }
    g_DebugPresent.lTextureUploads = pList->pTextureUploads->lNrPending;
    g_DebugPresent.lMeshUploads = pList->pBufferUploads->lNrPending;
    uint64 lT0 = SDL_GetPerformanceCounter();
    MeshPreparePending(pList);
    TexturePrepareUploads(pList);
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCommands);
    TextureUploadPending(pList, pCopy);
    uint64 lT1 = SDL_GetPerformanceCounter();
    MeshUploadPending(pList, pCopy);
    g_DebugPresent.lTextureUpload = lT1 - lT0;
    g_DebugPresent.lMeshUpload = SDL_GetPerformanceCounter() - lT1;
    SDL_GPUTransferBufferLocation Source;
    SDL_GPUBufferRegion Destination;
    if (lVertexBytes) {
        Source.transfer_buffer = pList->pTransfer;
        Source.offset = 0;
        Destination.buffer = pList->pVertexBuffer;
        Destination.offset = 0;
        Destination.size = lVertexBytes;
        SDL_UploadToGPUBuffer(pCopy, &Source, &Destination, true);
    }
    if (lIndexBytes) {
        Source.transfer_buffer = pList->pTransfer;
        Source.offset = lVertexBytes;
        Destination.buffer = pList->pIndexBuffer;
        Destination.offset = 0;
        Destination.size = lIndexBytes;
        SDL_UploadToGPUBuffer(pCopy, &Source, &Destination, true);
    }
    SDL_EndGPUCopyPass(pCopy);
}

static SDL_GPURenderPass *BeginTarget(SDrawListSDL *pList, SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pColorTarget, bool bClearColor,
    bool bClearDepth, SDL_GPUTexture *pDepthTarget = 0)
{
    SDL_GPUColorTargetInfo Color;
    SDL_zero(Color);
    Color.texture = pColorTarget;
    Color.load_op = bClearColor ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    Color.clear_color.a = 1.0f;
    SDL_GPUDepthStencilTargetInfo Depth;
    SDL_zero(Depth);
    Depth.texture = pDepthTarget ? pDepthTarget : pList->pGpu->pDepthTarget;
    Depth.clear_depth = 0.0f;
    Depth.load_op = bClearDepth ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    Depth.store_op = SDL_GPU_STOREOP_STORE;
    Depth.stencil_load_op = bClearDepth ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    Depth.stencil_store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass *pPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, &Depth);
    if (pPass && pList->pGpu->bStencil)
        SDL_SetGPUStencilReference(pPass, 1);
    return pPass;
}

void DrawListSubmit(SDrawListSDL *pList, SDL_GPUCommandBuffer *pCommands)
{
    const bool bTraceDraw = TraceLevelSDL(TRACE_DRAW) != 0;
    const bool bTraceDrawList = TraceLevelSDL(TRACE_DRAWLIST) != 0;
    if (g_lCaptureBurst > 0 && bTraceDraw) {
        SDL_Log("draw: frame %u calls %u vertices %u indices %u passes %u overflow %d", pList->pGpu->lFrame, pList->lNrCalls,
            pList->lNrVertices, pList->lNrIndices, pList->lNrPasses, pList->bOverflow ? 1 : 0);
        for (uint32 i = 0; i != pList->lNrCalls; i++) {
            const SDrawCallSDL *pCall = &pList->pCalls[i];
            const SDrawVertexSDL *pVertex = pList->pVertices + pCall->lFirstVertex;
            SDL_Log("draw:  call %u scissor %d,%d,%d,%d count %u tex %d target %u v0 %.0f,%.0f col %02x%02x%02x%02x",
                i, pCall->Scissor[0], pCall->Scissor[1], pCall->Scissor[2], pCall->Scissor[3], pCall->lCount,
                pCall->pTexture != 0, pCall->lTarget, pVertex->Position[0], pVertex->Position[1], pVertex->Color[0],
                pVertex->Color[1], pVertex->Color[2], pVertex->Color[3]);
        }
    }
    if (bTraceDrawList && pList->pGpu->lFrame % 50 == 0)
        SDL_Log("frame %u: %u calls, %u vertices, %u uniforms, %u passes%s", pList->pGpu->lFrame, pList->lNrCalls, pList->lNrVertices,
            pList->lNrUniforms, pList->lNrPasses, pList->bOverflow ? ", overflow" : "");
    const uint64 lUploadStart = SDL_GetPerformanceCounter();
    g_DebugPresent.lTextureUpload = 0;
    g_DebugPresent.lMeshUpload = 0;
    g_DebugPresent.lTextureUploads = 0;
    g_DebugPresent.lMeshUploads = 0;
    g_DebugPresent.lPassRuns = 0;
    Upload(pList, pCommands);
    const uint64 lCallsStart = SDL_GetPerformanceCounter();
    g_DebugPresent.lUpload = lCallsStart - lUploadStart;
    SDL_GPUTexture *pMainTarget = pList->pGpu->pColorTarget;
    SDL_GPUTexture *pOpenTarget = pMainTarget;
    SDL_GPUTexture *pMainDepth = 0;
    // A render pass begins at the first call that draws into it. One between
    // two pass callbacks with nothing to draw (the shadow and post-filter
    // passes follow each other) is begun only to clear, so it costs neither an
    // encoder nor, on tiled GPUs, a load and store of the whole frame.
    SDL_GPURenderPass *pPass = 0;
    bool bPendingClearColor = !pList->bKeepColor;
    bool bPendingClearDepth = true;
    SDL_GPUGraphicsPipeline *pBoundPipeline = 0;
    uint32 lBoundUniforms = 0xffffffff;
    bool bHaveVertexUniform = false;
    bool bHaveFragmentUniform = false;
    SDrawUniformsSDL BoundVertexUniform;
    SFragmentUniformsSDL BoundFragmentUniform;
    uint32 lBoundFix = 0xffffffff;
    bool bLightsBound = false;
    const uint8 lSurfaceShader = DrawSurfaceLightShader();
    int32 BoundScissor[DRAW_SCISSOR_WORDS] = { -1, -1, -1, -1, -1 };
    // What the open render pass has bound. SDL's backends track every buffer
    // and texture a command buffer uses with a linear search, and Metal's
    // index buffer bind does not skip a repeat, so binding only what changes
    // saves most of the submission's driver time.
    SBoundResourcesSDL Bound;
    Bound.Reset();
    auto ClosePass = [&]() {
        if (!pPass && (bPendingClearColor || bPendingClearDepth))
            pPass = BeginTarget(pList, pCommands, pOpenTarget, bPendingClearColor, bPendingClearDepth, pMainDepth);
        if (pPass)
            SDL_EndGPURenderPass(pPass);
        pPass = 0;
        bPendingClearColor = false;
        bPendingClearDepth = false;
    };
    bool bSkipping = false;
    for (uint32 i = 0; i != pList->lNrCalls; i++) {
        const SDrawCallSDL *pCall = &pList->pCalls[i];
        if (pCall->pPass && pCall->pPass->bSkipCalls) {
            bSkipping = true;
            continue;
        }
        if (pCall->pPass) {
            bSkipping = false;
            ClosePass();
            if (pCall->pPass->pRun) {
                const uint64 lRunStart = SDL_GetPerformanceCounter();
                pCall->pPass->pRun(pCall->pPass->pData, pCommands);
                g_DebugPresent.lPassRuns += SDL_GetPerformanceCounter() - lRunStart;
            }
            pMainTarget = pCall->pPass->pColorTarget ? pCall->pPass->pColorTarget : pList->pGpu->pColorTarget;
            pMainDepth = pCall->pPass->pDepthTarget;
            pOpenTarget = pMainTarget;
            bPendingClearColor = pCall->pPass->bClearColor;
            bPendingClearDepth = pCall->pPass->bClearDepth;
            pBoundPipeline = 0;
            bLightsBound = false;
            lBoundUniforms = 0xffffffff;
            bHaveVertexUniform = false;
            bHaveFragmentUniform = false;
            lBoundFix = 0xffffffff;
            SDL_memset(BoundScissor, 0xff, sizeof(BoundScissor));
            Bound.Reset();
            continue;
        }
        if (bSkipping)
            continue;
        SDrawStateSDL Key = pCall->State;
        Key.lAlphaFail = DRAW_ALPHA_FAIL_NONE;
        SDL_GPUGraphicsPipeline *pPipeline = FindPipeline(pList, &Key);
        if (!pPipeline || !pCall->lCount)
            continue;
        SDL_GPUTexture *pTarget = pCall->lTarget == DRAW_TARGET_TEMP ? pList->pGpu->pTempTarget : pMainTarget;
        if (pTarget != pOpenTarget) {
            ClosePass();
            pOpenTarget = pTarget;
            bLightsBound = false;
            lBoundUniforms = 0xffffffff;
        }
        if (!pPass) {
            pPass = BeginTarget(pList, pCommands, pOpenTarget, bPendingClearColor, bPendingClearDepth, pMainDepth);
            bPendingClearColor = false;
            bPendingClearDepth = false;
            if (!pPass)
                continue;
            pBoundPipeline = 0;
            lBoundFix = 0xffffffff;
            SDL_memset(BoundScissor, 0xff, sizeof(BoundScissor));
            Bound.Reset();
        }
        if (pPipeline != pBoundPipeline) {
            SDL_BindGPUGraphicsPipeline(pPass, pPipeline);
            pBoundPipeline = pPipeline;
        }
        if (SDL_memcmp(BoundScissor, pCall->Scissor, sizeof(BoundScissor)) != 0) {
            SDL_Rect Rect;
            GpuScissorRect(pCall->Scissor[0], pCall->Scissor[1], pCall->Scissor[2], pCall->Scissor[3], pCall->Scissor[4] == 0, &Rect);
            SDL_SetGPUScissor(pPass, &Rect);
            SDL_memcpy(BoundScissor, pCall->Scissor, sizeof(BoundScissor));
        }
        if (pCall->lFixAlpha != lBoundFix) {
            SDL_FColor Constant;
            float fFix = SDL_min(static_cast<float>(pCall->lFixAlpha) / GS_ALPHA_ONE, 1.0f);
            Constant.r = fFix;
            Constant.g = fFix;
            Constant.b = fFix;
            Constant.a = fFix;
            SDL_SetGPUBlendConstants(pPass, Constant);
            lBoundFix = pCall->lFixAlpha;
        }
        if (pCall->lUniforms != lBoundUniforms) {
            const SDrawUniformsSDL &Vertex = pList->pUniforms[pCall->lUniforms];
            const size_t lVertexUniformSize = offsetof(SDrawUniformsSDL, ObjectToWorld);
            if (!bHaveVertexUniform || SDL_memcmp(&BoundVertexUniform, &Vertex, lVertexUniformSize) != 0) {
                SDL_PushGPUVertexUniformData(pCommands, 0, &Vertex, lVertexUniformSize);
                SDL_memcpy(&BoundVertexUniform, &Vertex, lVertexUniformSize);
                bHaveVertexUniform = true;
            }
            if (lSurfaceShader && pCall->State.lShader == lSurfaceShader) {
                SDL_PushGPUVertexUniformData(pCommands, 1, Vertex.ObjectToWorld, sizeof(Vertex.ObjectToWorld));
                if (!bLightsBound) {
                    SModSurfaceLights Lights;
                    PortModReadSurfaceLights(&Lights);
                    SDL_PushGPUFragmentUniformData(pCommands, 1, &Lights, sizeof(Lights));
                    bLightsBound = true;
                }
            }
            const SFragmentUniformsSDL &Fragment = pList->pFragmentUniforms[pCall->lUniforms];
            if (!bHaveFragmentUniform || SDL_memcmp(&BoundFragmentUniform, &Fragment, sizeof(Fragment)) != 0) {
                SDL_PushGPUFragmentUniformData(pCommands, 0, &Fragment, sizeof(Fragment));
                BoundFragmentUniform = Fragment;
                bHaveFragmentUniform = true;
            }
            lBoundUniforms = pCall->lUniforms;
        }
        SDL_GPUTextureSamplerBinding Samplers[1 + DRAW_MAX_EXTRA_TEXTURES];
        const uint32 lNrSamplers = 1 + pCall->lNrExtraTextures;
        Samplers[0].texture = pCall->pTexture;
        Samplers[0].sampler = pList->apSamplers[pCall->lSampler];
        for (uint32 t = 0; t != pCall->lNrExtraTextures; t++) {
            Samplers[1 + t].texture = pCall->apExtraTextures[t];
            Samplers[1 + t].sampler = pList->apSamplers[pCall->aExtraSamplers[t]];
        }
        // Slots past this call's last stay bound from an earlier call; its
        // program does not read them.
        uint32 lFirstChanged = 0;
        while (lFirstChanged != lNrSamplers && lFirstChanged < Bound.lNrSamplers &&
            Bound.aSamplers[lFirstChanged].texture == Samplers[lFirstChanged].texture &&
            Bound.aSamplers[lFirstChanged].sampler == Samplers[lFirstChanged].sampler)
            lFirstChanged++;
        if (lFirstChanged != lNrSamplers) {
            SDL_BindGPUFragmentSamplers(pPass, lFirstChanged, Samplers + lFirstChanged, lNrSamplers - lFirstChanged);
            SDL_memcpy(Bound.aSamplers + lFirstChanged, Samplers + lFirstChanged, (lNrSamplers - lFirstChanged) * sizeof(Samplers[0]));
            Bound.lNrSamplers = SDL_max(Bound.lNrSamplers, lNrSamplers);
        }
        SDL_GPUBuffer *pVertexBuffer = pCall->pVertexBuffer ? pCall->pVertexBuffer : pList->pVertexBuffer;
        if (pVertexBuffer != Bound.pVertexBuffer) {
            SDL_GPUBufferBinding Vertices;
            Vertices.buffer = pVertexBuffer;
            Vertices.offset = 0;
            SDL_BindGPUVertexBuffers(pPass, 0, &Vertices, 1);
            Bound.pVertexBuffer = pVertexBuffer;
        }
        if (pCall->bIndexed) {
            SDL_GPUBuffer *pIndexBuffer = pCall->pIndexBuffer ? pCall->pIndexBuffer : pList->pIndexBuffer;
            const SDL_GPUIndexElementSize IndexSize = pCall->bIndex16 ? SDL_GPU_INDEXELEMENTSIZE_16BIT : SDL_GPU_INDEXELEMENTSIZE_32BIT;
            if (pIndexBuffer != Bound.pIndexBuffer || IndexSize != Bound.IndexSize) {
                SDL_GPUBufferBinding Indices;
                Indices.buffer = pIndexBuffer;
                Indices.offset = 0;
                SDL_BindGPUIndexBuffer(pPass, &Indices, IndexSize);
                Bound.pIndexBuffer = pIndexBuffer;
                Bound.IndexSize = IndexSize;
            }
        }
        DrawCallPrimitives(pPass, pCall);
        if (!pCall->State.lAlphaFail)
            continue;
        SDrawStateSDL FailState;
        AlphaFailState(&pCall->State, &FailState);
        SDL_GPUGraphicsPipeline *pFailPipeline = FindPipeline(pList, &FailState);
        if (!pFailPipeline)
            continue;
        SFragmentUniformsSDL Fragment = pList->pFragmentUniforms[pCall->lUniforms];
        Fragment.AlphaTest[0] = InvertedAlphaTest(Fragment.AlphaTest[0]);
        SDL_BindGPUGraphicsPipeline(pPass, pFailPipeline);
        pBoundPipeline = pFailPipeline;
        SDL_PushGPUFragmentUniformData(pCommands, 0, &Fragment, sizeof(Fragment));
        BoundFragmentUniform = Fragment;
        bHaveFragmentUniform = true;
        lBoundUniforms = 0xffffffff;
        DrawCallPrimitives(pPass, pCall);
    }
    ClosePass();
    g_DebugPresent.lCalls = SDL_GetPerformanceCounter() - lCallsStart - g_DebugPresent.lPassRuns;
}
