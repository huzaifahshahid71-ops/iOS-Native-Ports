// The PC version's projected static shadows on characters (pc_lighting;
// staticprojectionsdl.h, shaders/staticprojection.hlsl).
//
// On the PC, ComputeStaticShadowMultiplier (PC 0x473310) is called for every
// character's draw entry by the shadow-buffer pass (PC 0x4b42d0), which then
// draws, for each projection index below the largest count, every entry that
// has that many projections and whose texture word lacks 0x20000000 (PC
// 0x4b4110): the entry and the geoms attached to it, with layer 0xc
// (TextureProjection) and the index in the binder (+0x180, command 0x28).
// These draws go to the shadow buffer between commands 0xd (MAX blending)
// and 0xe; command 0xf multiplies the picture by one minus the buffer. The
// projections whose word has 0x20000000 (M12's windows) are drawn by a second
// call (PC 0x4b4110 with 1 and layer 0x10, TextureProjectionAdditive) straight
// into the picture with SrcBlend DESTCOLOR and DestBlend ONE, which brightens
// it by the same term.
//
// The port records each mesh of a character with projections as the bone
// drawing draws it (zoldviewbonessdl.cpp), with its normals, and draws them
// again here into the character shadows' mask (shadowmapsdl.cpp), whose
// apply pass does the same multiplication; the additive kind is drawn into
// the picture with the PC's blend.

#include "engine/drawing/old/_sdl/staticprojectionsdl.h"
#include "engine/drawing/old/_sdl/shadowmapsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/_sdl/pclightingsdl.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include <stddef.h>

enum {
    PROJECTION_MAX_MESHES = 256,
    PROJECTION_MAX_DRAWS = PROJECTION_MAX_MESHES * STATIC_SHADOW_MAX_PROJECTIONS,
    // Clamp or wrap along U and V (the texture word's two top bits).
    PROJECTION_SAMPLERS = 4
};

// Standard20.fx: the skinned technique doubles N.L, the rigid one does not.
static const float SKINNED_DOT_SCALE = 2.0f;
static const float RIGID_DOT_SCALE = 1.0f;

// Matches cbuffer MeshUniforms in staticprojection.hlsl.
struct SProjectionMeshUniformsSDL {
    float ObjectToClip[16];
    float ObjectToRoot[16];
    float FogDepth[4];
};

// Matches cbuffer ProjectionUniforms in staticprojection.hlsl.
struct SProjectionUniformsSDL {
    float RootToTexture[16];
    float Amount[4];
    float Light[4];
};

struct SProjectionMeshSDL {
    SProjectionMeshUniformsSDL Mesh;
    uint32 lVertices;
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    uint32 lFirstIndex;
    uint32 lCount;
    uint32 lFirstVertex;
    bool bSkinned;
    uint32 lNrProjections;
    SStaticShadowProjectionSDL aProjections[STATIC_SHADOW_MAX_PROJECTIONS];
    float aaRecords[STATIC_SHADOW_MAX_PROJECTIONS][STATIC_SHADOW_RECORD_SIZE / 4];
};

struct SProjectionDrawSDL {
    uint32 lMesh;
    SProjectionUniformsSDL Uniforms;
    SDL_GPUTexture *pTexture;
    uint32 lSampler;
};

struct SProjectionPassSDL {
    SDrawListSDL *pList;
    // The shadows, into the mask, then the additive kind, into the picture.
    uint32 lNrShadowDraws;
    uint32 lNrDraws;
    uint32 Viewport[4];
};

struct SProjectionGpuSDL {
    SGpuSDL *pGpu;
    SDL_GPUShader *pVertex;
    SDL_GPUShader *pFragment;
    // By the additive kind, then EStaticProjectionVerticesSDL.
    SDL_GPUGraphicsPipeline *apPipelines[2][2];
    SDL_GPUSampler *pPointSampler;
    SDL_GPUSampler *apSamplers[PROJECTION_SAMPLERS];
    bool bOpen;
    bool bFailed;
};

static SProjectionGpuSDL s_Gpu;
static SProjectionMeshSDL s_aMeshes[PROJECTION_MAX_MESHES];
static uint32 s_lNrMeshes;
static SProjectionDrawSDL s_aDraws[PROJECTION_MAX_DRAWS];
static SProjectionPassSDL s_Pass;
static uint32 s_lFrame = 0xffffffff;
static bool s_bHaveCamera;
// Set by the frame's flush: its pass reads s_aMeshes when the list is
// submitted, so nothing more is recorded over them until the next frame.
static bool s_bFlushed;
static float s_RootToClip[16];
static uint32 s_Viewport[4];
static bool s_bRecordingSuspended;

static void NewFrame(SDrawListSDL *pList)
{
    const uint32 lFrame = pList->pGpu->lFrame;
    if (lFrame == s_lFrame)
        return;
    s_lFrame = lFrame;
    s_lNrMeshes = 0;
    s_bHaveCamera = false;
    s_bFlushed = false;
}

static bool AnyVisible(const SStaticShadowProjectionSDL *pProjections, uint32 lCount)
{
    for (uint32 i = 0; i != lCount; i++) {
        if (pProjections[i].fFade > 0.0f)
            return true;
    }
    return false;
}

// The entry's own projections, or its owner's for an attached geom.
static uint32 EntryProjections(const ZGeomDrawEntry *pEntry, const ZGeomDrawEntry *pOwner, SStaticShadowProjectionSDL *pOut)
{
    uint32 lCount = StaticShadowProjections(pEntry, pOut);
    if (!lCount && pOwner && pOwner != pEntry)
        lCount = StaticShadowProjections(pOwner, pOut);
    return lCount;
}

bool StaticProjectionWanted(const ZGeomDrawEntry *pEntry, const ZGeomDrawEntry *pOwner)
{
    if (s_bRecordingSuspended || !PcLightingActive())
        return false;
    SStaticShadowProjectionSDL aProjections[STATIC_SHADOW_MAX_PROJECTIONS];
    return AnyVisible(aProjections, EntryProjections(pEntry, pOwner, aProjections));
}

void StaticProjectionRecordMesh(SDrawListSDL *pList, const ZGeomDrawEntry *pEntry, const ZGeomDrawEntry *pOwner, const SStaticProjectionMeshSDL *pDrawn,
    const float *pRootToClip, const uint32 *pViewport, float fFogScale, float fFogAdd)
{
    if (s_bRecordingSuspended || !pDrawn->lCount)
        return;
    NewFrame(pList);
    if (s_bFlushed)
        return;
    if (!s_bHaveCamera) {
        s_bHaveCamera = true;
        SDL_memcpy(s_RootToClip, pRootToClip, sizeof(s_RootToClip));
        SDL_memcpy(s_Viewport, pViewport, sizeof(s_Viewport));
    } else if (SDL_memcmp(s_RootToClip, pRootToClip, sizeof(s_RootToClip)) != 0) {
        // Another view's camera (a picture-in-picture).
        return;
    }
    if (s_lNrMeshes == PROJECTION_MAX_MESHES)
        return;
    SProjectionMeshSDL *pMesh = &s_aMeshes[s_lNrMeshes];
    pMesh->lNrProjections = EntryProjections(pEntry, pOwner, pMesh->aProjections);
    if (!AnyVisible(pMesh->aProjections, pMesh->lNrProjections))
        return;
    // The records are the slot's; keep them for the pass.
    for (uint32 i = 0; i != pMesh->lNrProjections; i++) {
        SDL_memcpy(pMesh->aaRecords[i], pMesh->aProjections[i].pMatrix, STATIC_SHADOW_RECORD_SIZE);
        pMesh->aProjections[i].pMatrix = pMesh->aaRecords[i];
        pMesh->aProjections[i].pLight = pMesh->aaRecords[i] + STATIC_SHADOW_RECORD_LIGHT / 4;
    }
    s_lNrMeshes++;
    SDL_memcpy(pMesh->Mesh.ObjectToClip, pDrawn->pObjectToClip, sizeof(pMesh->Mesh.ObjectToClip));
    SDL_memcpy(pMesh->Mesh.ObjectToRoot, pDrawn->pObjectToRoot44, sizeof(pMesh->Mesh.ObjectToRoot));
    pMesh->Mesh.FogDepth[0] = fFogScale;
    pMesh->Mesh.FogDepth[1] = fFogAdd;
    // staticprojection.hlsl: the normal is a float vector, not an encoded colour.
    pMesh->Mesh.FogDepth[2] = pDrawn->lVertices == STATIC_PROJECTION_PC_MATERIAL ? 1.0f : 0.0f;
    pMesh->Mesh.FogDepth[3] = 0.0f;
    pMesh->lVertices = pDrawn->lVertices;
    pMesh->pVertexBuffer = pDrawn->pVertexBuffer;
    pMesh->pIndexBuffer = pDrawn->pIndexBuffer;
    pMesh->lFirstIndex = pDrawn->lFirstIndex;
    pMesh->lCount = pDrawn->lCount;
    pMesh->lFirstVertex = pDrawn->lFirstVertex;
    pMesh->bSkinned = pDrawn->bSkinned;
}

void StaticProjectionSuspendRecording(bool bSuspend)
{
    s_bRecordingSuspended = bSuspend;
}

void StaticProjectionClose(SDL_GPUDevice *pDevice)
{
    if (!pDevice)
        return;
    for (uint32 k = 0; k != 2; k++) {
        for (uint32 i = 0; i != 2; i++) {
            if (s_Gpu.apPipelines[k][i])
                SDL_ReleaseGPUGraphicsPipeline(pDevice, s_Gpu.apPipelines[k][i]);
        }
    }
    if (s_Gpu.pVertex)
        SDL_ReleaseGPUShader(pDevice, s_Gpu.pVertex);
    if (s_Gpu.pFragment)
        SDL_ReleaseGPUShader(pDevice, s_Gpu.pFragment);
    if (s_Gpu.pPointSampler)
        SDL_ReleaseGPUSampler(pDevice, s_Gpu.pPointSampler);
    for (uint32 i = 0; i != PROJECTION_SAMPLERS; i++) {
        if (s_Gpu.apSamplers[i])
            SDL_ReleaseGPUSampler(pDevice, s_Gpu.apSamplers[i]);
    }
    SDL_zero(s_Gpu);
    // The recorded meshes are the mesh cache's buffers on this device; the next
    // session counts its frames from 0 again (highlightsdl.cpp's HighlightClose).
    s_lNrMeshes = 0;
    s_lFrame = 0xffffffff;
    s_bHaveCamera = false;
    s_bFlushed = false;
}

static SDL_GPUSampler *CreateSampler(SDL_GPUDevice *pDevice, bool bLinear, bool bWrapU, bool bWrapV)
{
    // samplerTextureProjection2D: linear, mip filter POINT.
    SDL_GPUSamplerCreateInfo Info;
    GpuSamplerInfo(&Info, bLinear, SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE);
    Info.address_mode_u = bWrapU ? SDL_GPU_SAMPLERADDRESSMODE_REPEAT : SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    Info.address_mode_v = bWrapV ? SDL_GPU_SAMPLERADDRESSMODE_REPEAT : SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    Info.max_lod = 1000.0f;
    return SDL_CreateGPUSampler(pDevice, &Info);
}

static SDL_GPUGraphicsPipeline *CreatePipeline(SDL_GPUDevice *pDevice, SDL_GPUTextureFormat Format, bool bAdditive, uint32 lVertices)
{
    SDL_GPUColorTargetDescription Target;
    SDL_zero(Target);
    Target.format = Format;
    Target.blend_state.enable_blend = true;
    if (bAdditive) {
        // TextureProjectionAdditive: SrcBlend DESTCOLOR, DestBlend ONE, so
        // the picture is multiplied by one plus the projection; alpha kept.
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_DST_COLOR;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
        Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    } else {
        // The PC's shadow buffer blends with MAX (PC 0x4b091b, D3DRS_BLENDOP
        // 5), as the character shadows' mask does.
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_MAX;
        Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_MAX;
    }
    // The draw list's vertices, or the PC material's with its normal in place
    // of the colour.
    SDL_GPUVertexAttribute Attributes[DRAW_VERTEX_ATTRIBUTES];
    DrawVertexAttributes(Attributes);
    uint32 lPitch = sizeof(SDrawVertexSDL);
    if (lVertices == STATIC_PROJECTION_PC_MATERIAL) {
        lPitch = sizeof(SDrawPcMaterialVertexSDL);
        GpuVertexAttribute(&Attributes[2], 2, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(SDrawPcMaterialVertexSDL, Normal));
    }
    SDL_GPUGraphicsPipelineCreateInfo Info;
    SDL_zero(Info);
    Info.vertex_shader = s_Gpu.pVertex;
    Info.fragment_shader = s_Gpu.pFragment;
    SDL_GPUVertexBufferDescription Buffer;
    GpuSetVertexInput(&Info, &Buffer, lPitch, Attributes, DRAW_VERTEX_ATTRIBUTES);
    Info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    Info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    Info.target_info.color_target_descriptions = &Target;
    Info.target_info.num_color_targets = 1;
    return GpuCreateGraphicsPipeline(pDevice, &Info);
}

static bool ProjectionOpen(SGpuSDL *pGpu)
{
    if (s_Gpu.bOpen || s_Gpu.bFailed)
        return s_Gpu.bOpen;
    s_Gpu.bFailed = true;
    if (!pGpu || !pGpu->pDevice || !pGpu->bDepthSampler)
        return false;
    SDL_GPUDevice *pDevice = pGpu->pDevice;
    s_Gpu.pGpu = pGpu;
    const SShaderBlobSDL *pBlob = ShaderBlobSDL("staticprojection");
    bool bReady = pBlob != 0;
    if (bReady) {
        s_Gpu.pVertex = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_VERTEX);
        s_Gpu.pFragment = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_FRAGMENT);
        bReady = s_Gpu.pVertex && s_Gpu.pFragment;
    }
    for (uint32 k = 0; bReady && k != 2; k++) {
        for (uint32 i = 0; bReady && i != 2; i++) {
            s_Gpu.apPipelines[k][i] = CreatePipeline(pDevice, pGpu->ColorFormat, k != 0, i);
            bReady = s_Gpu.apPipelines[k][i] != 0;
        }
    }
    if (bReady) {
        s_Gpu.pPointSampler = CreateSampler(pDevice, false, false, false);
        bReady = s_Gpu.pPointSampler != 0;
        for (uint32 i = 0; bReady && i != PROJECTION_SAMPLERS; i++) {
            s_Gpu.apSamplers[i] = CreateSampler(pDevice, true, (i & 1) != 0, (i & 2) != 0);
            bReady = s_Gpu.apSamplers[i] != 0;
        }
    }
    if (!bReady) {
        SDL_Log("projected static shadows: %s", SDL_GetError());
        StaticProjectionClose(pDevice);
        s_Gpu.bFailed = true;
        return false;
    }
    s_Gpu.bOpen = true;
    return true;
}

bool StaticProjectionPending(SDrawListSDL *pList, const float *pRootToClip)
{
    return s_lFrame == pList->pGpu->lFrame && s_lNrMeshes && s_bHaveCamera && SDL_memcmp(pRootToClip, s_RootToClip, sizeof(s_RootToClip)) == 0;
}

static void DrawProjections(SDL_GPURenderPass *pRenderPass, SDL_GPUCommandBuffer *pCommands, SDrawListSDL *pList, uint32 lFirst, uint32 lEnd,
    bool bAdditive)
{
    uint32 lBound = 0xffffffff;
    for (uint32 d = lFirst; d != lEnd; d++) {
        const SProjectionDrawSDL *pDraw = &s_aDraws[d];
        const SProjectionMeshSDL *pMesh = &s_aMeshes[pDraw->lMesh];
        if (pDraw->lMesh != lBound) {
            lBound = pDraw->lMesh;
            const bool bOwn = pMesh->lVertices == STATIC_PROJECTION_PC_MATERIAL;
            SDL_BindGPUGraphicsPipeline(pRenderPass, s_Gpu.apPipelines[bAdditive ? 1 : 0][pMesh->lVertices]);
            SDL_GPUBufferBinding Vertices;
            Vertices.buffer = bOwn ? pMesh->pVertexBuffer : pList->pVertexBuffer;
            Vertices.offset = 0;
            SDL_BindGPUVertexBuffers(pRenderPass, 0, &Vertices, 1);
            SDL_GPUBufferBinding Indices;
            Indices.buffer = bOwn ? pMesh->pIndexBuffer : pList->pIndexBuffer;
            Indices.offset = 0;
            SDL_BindGPUIndexBuffer(pRenderPass, &Indices, bOwn ? SDL_GPU_INDEXELEMENTSIZE_16BIT : SDL_GPU_INDEXELEMENTSIZE_32BIT);
        }
        SDL_PushGPUVertexUniformData(pCommands, 0, &pMesh->Mesh, sizeof(pMesh->Mesh));
        SDL_PushGPUFragmentUniformData(pCommands, 0, &pDraw->Uniforms, sizeof(pDraw->Uniforms));
        SDL_GPUTextureSamplerBinding Samplers[2];
        Samplers[0].texture = s_Gpu.pGpu->pDepthTarget;
        Samplers[0].sampler = s_Gpu.pPointSampler;
        Samplers[1].texture = pDraw->pTexture;
        Samplers[1].sampler = s_Gpu.apSamplers[pDraw->lSampler];
        SDL_BindGPUFragmentSamplers(pRenderPass, 0, Samplers, 2);
        SDL_DrawGPUIndexedPrimitives(pRenderPass, pMesh->lCount, 1, pMesh->lFirstIndex, static_cast<Sint32>(pMesh->lFirstVertex), 0);
    }
}

static void RunProjection(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    const SProjectionPassSDL *pPass = static_cast<const SProjectionPassSDL *>(pData);
    SDrawListSDL *pList = pPass->pList;
    if (pPass->lNrShadowDraws) {
        SDL_GPURenderPass *pRenderPass = ShadowMapBeginMask(pCommands, pPass->Viewport);
        if (!pRenderPass)
            return;
        DrawProjections(pRenderPass, pCommands, pList, 0, pPass->lNrShadowDraws, false);
        SDL_EndGPURenderPass(pRenderPass);
    }
    if (pPass->lNrDraws != pPass->lNrShadowDraws) {
        // The additive kind multiplies the picture itself (PC 0x4b4110 called
        // with 1 and layer 0x10, after the scene's lighting passes); as both
        // kinds multiply the picture, the order does not matter.
        SDL_GPUColorTargetInfo Color;
        SDL_zero(Color);
        Color.texture = s_Gpu.pGpu->pColorTarget;
        Color.load_op = SDL_GPU_LOADOP_LOAD;
        Color.store_op = SDL_GPU_STOREOP_STORE;
        SDL_GPURenderPass *pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
        if (!pRenderPass)
            return;
        SDL_Rect Scissor;
        GpuScissorRect(static_cast<int32>(pPass->Viewport[0]), static_cast<int32>(pPass->Viewport[1]), static_cast<int32>(pPass->Viewport[2]),
            static_cast<int32>(pPass->Viewport[3]), true, &Scissor);
        SDL_SetGPUScissor(pRenderPass, &Scissor);
        DrawProjections(pRenderPass, pCommands, pList, pPass->lNrShadowDraws, pPass->lNrDraws, true);
        SDL_EndGPURenderPass(pRenderPass);
    }
}

bool StaticProjectionFlush(SDrawListSDL *pList, const float *pRootToClip)
{
    if (!StaticProjectionPending(pList, pRootToClip) || !ProjectionOpen(pList->pGpu))
        return false;
    uint32 lNrDraws = 0;
    uint32 lNrShadowDraws = 0;
    // The shadows first, then the additive kind (TextureProjectionAdditive,
    // the texture words with bit 29: M12's windows).
    for (uint32 lKind = 0; lKind != 2; lKind++) {
        for (uint32 m = 0; m != s_lNrMeshes; m++) {
            const SProjectionMeshSDL *pMesh = &s_aMeshes[m];
            for (uint32 i = 0; i != pMesh->lNrProjections; i++) {
                const SStaticShadowProjectionSDL *pProjection = &pMesh->aProjections[i];
                if (pProjection->fFade <= 0.0f || ((pProjection->lWord & STATIC_SHADOW_WORD_ADDITIVE) != 0) != (lKind != 0))
                    continue;
                const uint32 lId = pProjection->lWord & STATIC_SHADOW_WORD_TEXTURE;
                ZTextureBase *pTexture = g_pRenderDll && lId ? g_pRenderDll->GetTexture(lId) : 0;
                bool bLinear = true;
                SDL_GPUTexture *pGpuTexture = pTexture ? TextureForDraw(pList, pTexture, &bLinear) : 0;
                if (!pGpuTexture)
                    continue;
                SProjectionDrawSDL *pDraw = &s_aDraws[lNrDraws++];
                pDraw->lMesh = m;
                pDraw->pTexture = pGpuTexture;
                pDraw->lSampler = ((pProjection->lWord & STATIC_SHADOW_WORD_WRAP_U) ? 1 : 0) | ((pProjection->lWord & STATIC_SHADOW_WORD_WRAP_V) ? 2 : 0);
                SProjectionUniformsSDL *pUniforms = &pDraw->Uniforms;
                SDL_memcpy(pUniforms->RootToTexture, pProjection->pMatrix, sizeof(pUniforms->RootToTexture));
                // PC 0x4929c0: the colour faded towards white; the shader takes
                // one minus it.
                const float fFade = pProjection->fFade;
                for (uint32 c = 0; c != 3; c++) {
                    const float fColor = static_cast<float>((pProjection->lColor >> (16 - c * 8)) & 0xff) / 255.0f;
                    pUniforms->Amount[c] = 1.0f - (fColor * fFade + (1.0f - fFade));
                }
                pUniforms->Amount[3] = pMesh->bSkinned ? SKINNED_DOT_SCALE : RIGID_DOT_SCALE;
                for (uint32 c = 0; c != 3; c++)
                    pUniforms->Light[c] = pProjection->pLight[c];
                pUniforms->Light[3] = DRAW_DEPTH_TOLERANCE;
            }
        }
        if (!lKind)
            lNrShadowDraws = lNrDraws;
    }
    // OPENBLOOD_TRACE_STATIC_SHADOW (staticshadowoverridesdl.cpp) also logs
    // what the pass draws, every 30 frames.
    static const bool s_bTrace = SDL_getenv("OPENBLOOD_TRACE_STATIC_SHADOW") != 0;
    if (s_bTrace && g_pSysInterface && g_pSysInterface->m_lFrameCount % 30 == 0) {
        uint32 aKinds[3] = { 0, 0, 0 };
        for (uint32 m = 0; m != s_lNrMeshes; m++)
            aKinds[s_aMeshes[m].lVertices == STATIC_PROJECTION_PC_MATERIAL ? 2 : (s_aMeshes[m].bSkinned ? 0 : 1)]++;
        SDL_Log("projected static shadows: %u meshes (%u skinned, %u rigid, %u PC material), %u draws (%u additive)", s_lNrMeshes, aKinds[0],
            aKinds[1], aKinds[2], lNrDraws, lNrDraws - lNrShadowDraws);
    }
    // The camera stays the frame's: a picture-in-picture view drawn after this
    // flush recorded its characters over the meshes the pass is about to read
    // and replaced the pass with its own.
    s_lNrMeshes = 0;
    s_bFlushed = true;
    if (!lNrDraws)
        return false;
    s_Pass.pList = pList;
    s_Pass.lNrDraws = lNrDraws;
    s_Pass.lNrShadowDraws = lNrShadowDraws;
    SDL_memcpy(s_Pass.Viewport, s_Viewport, sizeof(s_Pass.Viewport));
    DrawListAddPass(pList, RunProjection, &s_Pass, pList->pGpu->pColorTarget, false);
    // The mask is applied only when shadows went into it.
    return lNrShadowDraws != 0;
}
