// Instinct mode's and the interaction hints' highlights. The drawing records
// each highlighted character's or object's meshes as it draws them (the mesh
// stays in the frame's vertex buffer or the mesh cache); at the view's
// post-filter point they are drawn again into a mask, compared with the
// scene's depth, and two full-screen passes tint, silhouette and outline them
// (shaders/highlight.hlsl).

#include "engine/drawing/old/_sdl/highlightsdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/_sdl/pcdata/pcprims.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

enum EHighlightProgramSDL {
    HIGHLIGHT_MASK = 0,
    HIGHLIGHT_APPLY = 1,
    // Multiplies the picture: the filled characters' colour.
    HIGHLIGHT_TINT = 2,
    HIGHLIGHT_PROGRAM_COUNT = 3,
    // The mask program again, blending to zero: 47 clears the mask where he
    // is in front of a highlighted character.
    HIGHLIGHT_CLEAR = 3,
    HIGHLIGHT_PC_MASK = 4,
    HIGHLIGHT_PIPELINE_COUNT = 5,
    HIGHLIGHT_OCCLUDER = 0xffff
};

enum {
    HIGHLIGHT_MAX_MESHES = 512
};

// The mask alpha of an overlay highlight (HighlightAddOverlay); its red names
// the palette entry, in sevenths so the value survives the mask's format.
static const float OVERLAY_MASK_ALPHA = 0.375f;

// Reprisal's outline size (ObjectHighlightOutlineSize, default 2.0). Its
// unit and the passes' depth test are in Reprisal's encrypted effect files;
// the port takes pixels of a 1080-line picture and draws only what is seen.
static const float OVERLAY_OUTLINE_PIXELS = 2.0f;

static const char *const s_apszPrograms[HIGHLIGHT_PROGRAM_COUNT] = { "highlightmask", "highlightapply", "highlighttint" };

struct SHighlightSDL {
    const ZBaseGeom *pGeom;
    float Color[4];
    bool bThroughWalls;
    // The geom's own sub-objects drawn (bit n for the n-th prim of its
    // chain), or 0 for the geom and its children.
    uint32 lSubobjects;
};

enum {
    // The last sub-object a mask can name.
    HIGHLIGHT_MAX_SUBOBJECT = 31
};

struct SHighlightMeshSDL {
    uint32 lHighlight;
    float ObjectToClip[16];
    // The mesh's own buffers (16-bit indices), or 0 for the frame's draw
    // list's.
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    bool bPcMaterial;
    uint32 lFirstIndex;
    uint32 lCount;
    uint32 lFirstVertex;
};

// Matches cbuffer MeshUniforms in highlight.hlsl.
struct SHighlightMeshUniformsSDL {
    float ObjectToClip[16];
};

// Matches cbuffer HighlightUniforms in highlight.hlsl.
struct SHighlightUniformsSDL {
    float Color[4];
    float Params[4];
    float Overlay[4];
    float Palette[HIGHLIGHT_PALETTE_MAX * 2][4];
};

struct SHighlightGpuSDL {
    SGpuSDL *pGpu;
    SDL_GPUShader *apVertex[HIGHLIGHT_PROGRAM_COUNT];
    SDL_GPUShader *apFragment[HIGHLIGHT_PROGRAM_COUNT];
    SDL_GPUGraphicsPipeline *apPipelines[HIGHLIGHT_PIPELINE_COUNT];
    SDL_GPUTexture *pMask;
    SDL_GPUSampler *pPointSampler;
    uint32 lViewWidth;
    uint32 lViewHeight;
    bool bOpen;
    bool bFailed;
};

struct SHighlightPassSDL {
    SDrawListSDL *pList;
    uint32 lNrMeshes;
    float RootToClip[16];
    uint32 Viewport[4];
};

static SHighlightGpuSDL s_Gpu;
static SHighlightSDL s_aHighlights[HIGHLIGHT_MAX];
static uint32 s_lNrHighlights;
// The overlay highlights' fill and outline colours, a pair per entry.
static float s_aPalette[HIGHLIGHT_PALETTE_MAX * 2][4];
static uint32 s_lNrPalette;
static float s_fPulse;
static float s_fDim;
static float s_fVignette;
static float s_fSaturation = 1.0f;
static float s_fFill = 1.0f;
static const ZBaseGeom *s_pOccluder;
static SHighlightMeshSDL s_aMeshes[HIGHLIGHT_MAX_MESHES];
static uint32 s_lNrMeshes;
static uint32 s_lFrame = 0xffffffff;
static bool s_bHaveCamera;
static float s_RecordRootToClip[16];
static bool s_bRecordingSuspended;
static SHighlightPassSDL s_Pass;
// The frame's first camera (HighlightProject).
static uint32 s_lCameraFrame = 0xffffffff;
static bool s_bHaveMainCamera;
static float s_MainRootToClip[16];

static void NewFrame(SDrawListSDL *pList)
{
    const uint32 lFrame = pList->pGpu->lFrame;
    if (lFrame == s_lFrame)
        return;
    s_lFrame = lFrame;
    s_lNrMeshes = 0;
    s_bHaveCamera = false;
}

void HighlightClear()
{
    s_lNrHighlights = 0;
    s_lNrPalette = 0;
    s_pOccluder = 0;
}

void HighlightSetOccluder(const ZBaseGeom *pGeom)
{
    s_pOccluder = pGeom;
}

void HighlightSetDim(float fDim, float fVignette)
{
    s_fDim = fDim;
    s_fVignette = fVignette;
}

void HighlightSetSaturation(float fSaturation)
{
    s_fSaturation = SDL_clamp(fSaturation, 0.0f, 1.0f);
}

float HighlightSaturation()
{
    return s_fSaturation;
}

void HighlightSetFill(float fFill)
{
    s_fFill = SDL_clamp(fFill, 0.0f, 1.0f);
}

void HighlightAdd(const ZBaseGeom *pGeom, uint32 lColor, bool bThroughWalls, bool bOutlineOnly, bool bFill)
{
    if (!pGeom || s_lNrHighlights == HIGHLIGHT_MAX)
        return;
    SHighlightSDL *pHighlight = &s_aHighlights[s_lNrHighlights++];
    pHighlight->pGeom = pGeom;
    RenderUnpackRGB(pHighlight->Color, lColor);
    // The mask alpha names the look (shaders/highlight.hlsl).
    pHighlight->Color[3] = bOutlineOnly ? 0.875f : (bFill ? 0.6875f : 1.0f);
    pHighlight->bThroughWalls = bThroughWalls;
    pHighlight->lSubobjects = 0;
}

bool HighlightAddOverlay(const ZBaseGeom *pGeom, const float *pFill, const float *pOutline, uint32 lSubobjects)
{
    if (!pGeom || s_lNrHighlights == HIGHLIGHT_MAX)
        return false;
    float Fill[4];
    float Outline[4];
    for (uint32 c = 0; c != 4; c++) {
        Fill[c] = SDL_clamp(pFill[c], 0.0f, 1.0f);
        Outline[c] = SDL_clamp(pOutline[c], 0.0f, 1.0f);
    }
    uint32 lEntry = 0;
    while (lEntry < s_lNrPalette &&
        (SDL_memcmp(s_aPalette[lEntry * 2], Fill, sizeof(Fill)) != 0 || SDL_memcmp(s_aPalette[lEntry * 2 + 1], Outline, sizeof(Outline)) != 0))
        lEntry++;
    if (lEntry == s_lNrPalette) {
        if (s_lNrPalette == HIGHLIGHT_PALETTE_MAX)
            return false;
        SDL_memcpy(s_aPalette[lEntry * 2], Fill, sizeof(Fill));
        SDL_memcpy(s_aPalette[lEntry * 2 + 1], Outline, sizeof(Outline));
        s_lNrPalette++;
    }
    SHighlightSDL *pHighlight = &s_aHighlights[s_lNrHighlights++];
    pHighlight->pGeom = pGeom;
    pHighlight->Color[0] = static_cast<float>(lEntry) / static_cast<float>(HIGHLIGHT_PALETTE_MAX - 1);
    pHighlight->Color[1] = 0.0f;
    pHighlight->Color[2] = 0.0f;
    pHighlight->Color[3] = OVERLAY_MASK_ALPHA;
    pHighlight->bThroughWalls = false;
    pHighlight->lSubobjects = lSubobjects;
    return true;
}

void HighlightSetPulse(float fPulse)
{
    s_fPulse = fPulse;
}

// pPrim's sub-object of the geom, or -1: with the PC data, the place of its
// PC mesh object in the header (as Reprisal numbers them, also when the
// converter split an earlier object into several prims or left one out),
// else its position in the geom's prim chain.
static int32 SubobjectOf(const ZBaseGeom *pGeom, const void *pPrim)
{
    uint32 lHandle = pPrim ? pGeom->GetPrimHandle() : 0;
    for (int32 i = 0; lHandle && i < 256; i++) {
        const SPrims *pChain = ResolvePrim(lHandle);
        if (!pChain)
            break;
        if (pChain == pPrim) {
            const int32 lPcObject = PcPrimPcObject(lHandle);
            const int32 lSubobject = lPcObject >= 0 ? lPcObject : i;
            return lSubobject <= HIGHLIGHT_MAX_SUBOBJECT ? lSubobject : -1;
        }
        lHandle = pChain->lNextPrim;
    }
    return -1;
}

void HighlightRecordMesh(SDrawListSDL *pList, const ZBaseGeom *pOwner, const float *pObjectToClip, uint32 lFirstIndex, uint32 lCount,
    uint32 lFirstVertex, const float *pRootToClip, SDL_GPUBuffer *pVertexBuffer, SDL_GPUBuffer *pIndexBuffer, bool bPcMaterial, const void *pPrim)
{
    if (!s_lNrHighlights || !pOwner || !lCount || s_bRecordingSuspended)
        return;
    // A pickup or door prompt refers to the whole object. Its visible meshes
    // can belong to child nodes, for example the two panels of a double door.
    // A highlight of some sub-objects takes only those of its own geom.
    uint32 lHighlight = s_lNrHighlights;
    int32 lSubobject = -2;
    for (const ZBaseGeom *pNode = pOwner; pNode; pNode = pVertexBuffer ? pNode->Parent() : 0) {
        for (uint32 i = 0; i < s_lNrHighlights; ++i) {
            if (s_aHighlights[i].pGeom != pNode)
                continue;
            if (s_aHighlights[i].lSubobjects) {
                if (lSubobject == -2)
                    lSubobject = SubobjectOf(pOwner, pPrim);
                if (pNode != pOwner || lSubobject < 0 || !(s_aHighlights[i].lSubobjects & (1u << lSubobject)))
                    continue;
            }
            lHighlight = i;
            break;
        }
        if (lHighlight != s_lNrHighlights)
            break;
    }
    if (lHighlight == s_lNrHighlights) {
        if (pOwner != s_pOccluder || pVertexBuffer)
            return;
        lHighlight = HIGHLIGHT_OCCLUDER;
    }
    NewFrame(pList);
    if (!s_bHaveCamera) {
        s_bHaveCamera = true;
        SDL_memcpy(s_RecordRootToClip, pRootToClip, sizeof(s_RecordRootToClip));
    } else if (SDL_memcmp(s_RecordRootToClip, pRootToClip, sizeof(s_RecordRootToClip)) != 0) {
        return;
    }
    if (s_lNrMeshes == HIGHLIGHT_MAX_MESHES)
        return;
    SHighlightMeshSDL *pMesh = &s_aMeshes[s_lNrMeshes++];
    pMesh->pVertexBuffer = pVertexBuffer;
    pMesh->pIndexBuffer = pIndexBuffer;
    pMesh->bPcMaterial = bPcMaterial;
    pMesh->lHighlight = lHighlight;
    SDL_memcpy(pMesh->ObjectToClip, pObjectToClip, sizeof(pMesh->ObjectToClip));
    pMesh->lFirstIndex = lFirstIndex;
    pMesh->lCount = lCount;
    pMesh->lFirstVertex = lFirstVertex;
}

void HighlightSuspendRecording(bool bSuspend)
{
    s_bRecordingSuspended = bSuspend;
}

static SDL_GPUGraphicsPipeline *CreatePipeline(SDL_GPUDevice *pDevice, uint32 lProgram, SDL_GPUTextureFormat Format, bool bClear = false, bool bPcMaterial = false)
{
    SDL_GPUColorTargetDescription Target;
    SDL_zero(Target);
    Target.format = Format;
    Target.blend_state.enable_blend = true;
    if (bClear) {
        // Whatever passes writes zero.
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
        Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    } else if (lProgram == HIGHLIGHT_MASK) {
        // The strongest entry per pixel: a visible surface over a hidden one.
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_MAX;
        Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_MAX;
    } else if (lProgram == HIGHLIGHT_TINT) {
        // The picture times the output.
        Target.blend_state.enable_color_write_mask = true;
        Target.blend_state.color_write_mask = SDL_GPU_COLORCOMPONENT_R | SDL_GPU_COLORCOMPONENT_G | SDL_GPU_COLORCOMPONENT_B;
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_DST_COLOR;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
        Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    } else {
        Target.blend_state.enable_color_write_mask = true;
        Target.blend_state.color_write_mask = SDL_GPU_COLORCOMPONENT_R | SDL_GPU_COLORCOMPONENT_G | SDL_GPU_COLORCOMPONENT_B;
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
        Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    }
    SDL_GPUVertexBufferDescription Buffer;
    SDL_GPUVertexAttribute Attributes[DRAW_VERTEX_ATTRIBUTES];
    DrawVertexAttributes(Attributes);
    SDL_GPUGraphicsPipelineCreateInfo Info;
    SDL_zero(Info);
    Info.vertex_shader = s_Gpu.apVertex[lProgram];
    Info.fragment_shader = s_Gpu.apFragment[lProgram];
    if (lProgram == HIGHLIGHT_MASK)
        GpuSetVertexInput(&Info, &Buffer, bPcMaterial ? sizeof(SDrawPcMaterialVertexSDL) : sizeof(SDrawVertexSDL), Attributes, DRAW_VERTEX_ATTRIBUTES);
    Info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    Info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    Info.target_info.color_target_descriptions = &Target;
    Info.target_info.num_color_targets = 1;
    return GpuCreateGraphicsPipeline(pDevice, &Info);
}

void HighlightClose(SDL_GPUDevice *pDevice)
{
    if (!pDevice)
        return;
    for (uint32 i = 0; i != HIGHLIGHT_PIPELINE_COUNT; i++) {
        if (s_Gpu.apPipelines[i])
            SDL_ReleaseGPUGraphicsPipeline(pDevice, s_Gpu.apPipelines[i]);
    }
    for (uint32 i = 0; i != HIGHLIGHT_PROGRAM_COUNT; i++) {
        if (s_Gpu.apVertex[i])
            SDL_ReleaseGPUShader(pDevice, s_Gpu.apVertex[i]);
        if (s_Gpu.apFragment[i])
            SDL_ReleaseGPUShader(pDevice, s_Gpu.apFragment[i]);
    }
    if (s_Gpu.pMask)
        SDL_ReleaseGPUTexture(pDevice, s_Gpu.pMask);
    if (s_Gpu.pPointSampler)
        SDL_ReleaseGPUSampler(pDevice, s_Gpu.pPointSampler);
    SDL_zero(s_Gpu);
    // The recorded meshes are the mesh cache's buffers on this device. The next
    // session counts its frames from 0 again: on the frame number this one ended
    // on, NewFrame took the frame as begun and drew these.
    s_lNrMeshes = 0;
    s_lFrame = 0xffffffff;
    s_bHaveCamera = false;
    s_lCameraFrame = 0xffffffff;
    s_bHaveMainCamera = false;
}

static SDL_GPUTexture *CreateMask(SGpuSDL *pGpu)
{
    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_2D;
    Info.format = pGpu->ColorFormat;
    Info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
    Info.width = GpuView().lWidth;
    Info.height = GpuView().lHeight;
    Info.layer_count_or_depth = 1;
    Info.num_levels = 1;
    s_Gpu.lViewWidth = Info.width;
    s_Gpu.lViewHeight = Info.height;
    return SDL_CreateGPUTexture(pGpu->pDevice, &Info);
}

// The mask follows the picture's size. A size whose mask could not be created
// turns the highlight off until the picture changes size again.
static bool HighlightFollowView()
{
    if (s_Gpu.lViewWidth == GpuView().lWidth && s_Gpu.lViewHeight == GpuView().lHeight)
        return s_Gpu.pMask != 0;
    if (s_Gpu.pMask)
        SDL_ReleaseGPUTexture(s_Gpu.pGpu->pDevice, s_Gpu.pMask);
    s_Gpu.pMask = CreateMask(s_Gpu.pGpu);
    return s_Gpu.pMask != 0;
}

static bool HighlightOpen(SGpuSDL *pGpu)
{
    if (s_Gpu.bOpen)
        return HighlightFollowView();
    if (s_Gpu.bFailed)
        return false;
    s_Gpu.bFailed = true;
    if (!pGpu || !pGpu->pDevice || !pGpu->bDepthSampler)
        return false;
    SDL_GPUDevice *pDevice = pGpu->pDevice;
    s_Gpu.pGpu = pGpu;
    bool bReady = true;
    for (uint32 i = 0; bReady && i != HIGHLIGHT_PROGRAM_COUNT; i++) {
        const SShaderBlobSDL *pBlob = ShaderBlobSDL(s_apszPrograms[i]);
        if (!pBlob) {
            bReady = false;
            break;
        }
        s_Gpu.apVertex[i] = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_VERTEX);
        s_Gpu.apFragment[i] = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_FRAGMENT);
        bReady = s_Gpu.apVertex[i] && s_Gpu.apFragment[i];
        if (bReady) {
            s_Gpu.apPipelines[i] = CreatePipeline(pDevice, i, pGpu->ColorFormat);
            bReady = s_Gpu.apPipelines[i] != 0;
        }
    }
    if (bReady) {
        s_Gpu.apPipelines[HIGHLIGHT_CLEAR] = CreatePipeline(pDevice, HIGHLIGHT_MASK, pGpu->ColorFormat, true);
        s_Gpu.apPipelines[HIGHLIGHT_PC_MASK] = CreatePipeline(pDevice, HIGHLIGHT_MASK, pGpu->ColorFormat, false, true);
        bReady = s_Gpu.apPipelines[HIGHLIGHT_CLEAR] && s_Gpu.apPipelines[HIGHLIGHT_PC_MASK];
    }
    if (bReady) {
        s_Gpu.pMask = CreateMask(pGpu);
        bReady = s_Gpu.pMask != 0;
    }
    if (bReady) {
        SDL_GPUSamplerCreateInfo Info;
        GpuSamplerInfo(&Info, false, SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE);
        s_Gpu.pPointSampler = SDL_CreateGPUSampler(pDevice, &Info);
        bReady = s_Gpu.pPointSampler != 0;
    }
    if (!bReady) {
        SDL_Log("instinct highlights: %s", SDL_GetError());
        HighlightClose(pDevice);
        s_Gpu.bFailed = true;
        return false;
    }
    s_Gpu.bOpen = true;
    return true;
}

static void RunHighlight(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    const SHighlightPassSDL *pPass = static_cast<const SHighlightPassSDL *>(pData);
    SDrawListSDL *pList = pPass->pList;
    SDL_Rect Scissor;
    GpuScissorRect(static_cast<int32>(pPass->Viewport[0]), static_cast<int32>(pPass->Viewport[1]), static_cast<int32>(pPass->Viewport[2]),
        static_cast<int32>(pPass->Viewport[3]), true, &Scissor);
    // The characters into the mask.
    SDL_GPUColorTargetInfo Color;
    SDL_zero(Color);
    Color.texture = s_Gpu.pMask;
    Color.load_op = SDL_GPU_LOADOP_CLEAR;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass *pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
    if (!pRenderPass)
        return;
    SDL_SetGPUScissor(pRenderPass, &Scissor);
    SDL_BindGPUGraphicsPipeline(pRenderPass, s_Gpu.apPipelines[HIGHLIGHT_MASK]);
    SDL_GPUTextureSamplerBinding Sampler;
    Sampler.texture = s_Gpu.pGpu->pDepthTarget;
    Sampler.sampler = s_Gpu.pPointSampler;
    SDL_BindGPUFragmentSamplers(pRenderPass, 0, &Sampler, 1);
    for (uint32 m = 0; m != pPass->lNrMeshes; m++) {
        const SHighlightMeshSDL *pMesh = &s_aMeshes[m];
        if (pMesh->lHighlight == HIGHLIGHT_OCCLUDER)
            continue;
        SDL_BindGPUGraphicsPipeline(pRenderPass, s_Gpu.apPipelines[pMesh->bPcMaterial ? HIGHLIGHT_PC_MASK : HIGHLIGHT_MASK]);
        SDL_GPUBufferBinding Vertices = { pMesh->pVertexBuffer ? pMesh->pVertexBuffer : pList->pVertexBuffer, 0 };
        SDL_GPUBufferBinding Indices = { pMesh->pIndexBuffer ? pMesh->pIndexBuffer : pList->pIndexBuffer, 0 };
        SDL_BindGPUVertexBuffers(pRenderPass, 0, &Vertices, 1);
        SDL_BindGPUIndexBuffer(pRenderPass, &Indices, pMesh->pIndexBuffer ? SDL_GPU_INDEXELEMENTSIZE_16BIT : SDL_GPU_INDEXELEMENTSIZE_32BIT);
        const SHighlightSDL *pHighlight = &s_aHighlights[pMesh->lHighlight];
        SHighlightMeshUniformsSDL MeshUniforms;
        SDL_memcpy(MeshUniforms.ObjectToClip, pMesh->ObjectToClip, sizeof(MeshUniforms.ObjectToClip));
        SDL_PushGPUVertexUniformData(pCommands, 0, &MeshUniforms, sizeof(MeshUniforms));
        SHighlightUniformsSDL Uniforms;
        SDL_zero(Uniforms);
        SDL_memcpy(Uniforms.Color, pHighlight->Color, sizeof(Uniforms.Color));
        Uniforms.Params[0] = pHighlight->bThroughWalls ? 1.0f : 0.0f;
        Uniforms.Params[1] = DRAW_DEPTH_TOLERANCE;
        SDL_PushGPUFragmentUniformData(pCommands, 0, &Uniforms, sizeof(Uniforms));
        SDL_DrawGPUIndexedPrimitives(pRenderPass, pMesh->lCount, 1, pMesh->lFirstIndex, static_cast<Sint32>(pMesh->lFirstVertex), 0);
    }
    // 47 clears the mask wherever he is the nearest surface, so nobody's
    // silhouette shows through him.
    SDL_BindGPUGraphicsPipeline(pRenderPass, s_Gpu.apPipelines[HIGHLIGHT_CLEAR]);
    for (uint32 m = 0; m != pPass->lNrMeshes; m++) {
        const SHighlightMeshSDL *pMesh = &s_aMeshes[m];
        if (pMesh->lHighlight != HIGHLIGHT_OCCLUDER)
            continue;
        SDL_GPUBufferBinding Vertices = { pList->pVertexBuffer, 0 };
        SDL_GPUBufferBinding Indices = { pList->pIndexBuffer, 0 };
        SDL_BindGPUVertexBuffers(pRenderPass, 0, &Vertices, 1);
        SDL_BindGPUIndexBuffer(pRenderPass, &Indices, SDL_GPU_INDEXELEMENTSIZE_32BIT);
        SHighlightMeshUniformsSDL MeshUniforms;
        SDL_memcpy(MeshUniforms.ObjectToClip, pMesh->ObjectToClip, sizeof(MeshUniforms.ObjectToClip));
        SDL_PushGPUVertexUniformData(pCommands, 0, &MeshUniforms, sizeof(MeshUniforms));
        SHighlightUniformsSDL Uniforms;
        SDL_zero(Uniforms);
        Uniforms.Params[0] = 2.0f;
        Uniforms.Params[1] = DRAW_DEPTH_TOLERANCE;
        SDL_PushGPUFragmentUniformData(pCommands, 0, &Uniforms, sizeof(Uniforms));
        SDL_DrawGPUIndexedPrimitives(pRenderPass, pMesh->lCount, 1, pMesh->lFirstIndex, static_cast<Sint32>(pMesh->lFirstVertex), 0);
    }
    SDL_EndGPURenderPass(pRenderPass);
    // The mask over the picture.
    SDL_zero(Color);
    Color.texture = s_Gpu.pGpu->pColorTarget;
    Color.load_op = SDL_GPU_LOADOP_LOAD;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
    if (!pRenderPass)
        return;
    SDL_SetGPUScissor(pRenderPass, &Scissor);
    Sampler.texture = s_Gpu.pMask;
    SHighlightUniformsSDL Uniforms;
    SDL_zero(Uniforms);
    Uniforms.Params[0] = s_fDim;
    Uniforms.Params[1] = s_fVignette;
    Uniforms.Params[2] = s_fPulse;
    Uniforms.Params[3] = s_fFill;
    // The overlay outline's width in the colour target's pixels.
    const float fHeight = static_cast<float>(pPass->Viewport[3] - pPass->Viewport[1]);
    Uniforms.Overlay[0] = SDL_clamp(SDL_roundf(OVERLAY_OUTLINE_PIXELS * fHeight / 1080.0f), 1.0f, 4.0f);
    SDL_memcpy(Uniforms.Palette, s_aPalette, sizeof(Uniforms.Palette));
    // The filled characters' colour first, then the outlines and darkening.
    static const uint32 s_alPrograms[2] = { HIGHLIGHT_TINT, HIGHLIGHT_APPLY };
    for (uint32 i = 0; i != 2; i++) {
        SDL_BindGPUGraphicsPipeline(pRenderPass, s_Gpu.apPipelines[s_alPrograms[i]]);
        SDL_BindGPUFragmentSamplers(pRenderPass, 0, &Sampler, 1);
        SDL_PushGPUFragmentUniformData(pCommands, 0, &Uniforms, sizeof(Uniforms));
        SDL_DrawGPUPrimitives(pRenderPass, 3, 1, 0, 0);
    }
    SDL_EndGPURenderPass(pRenderPass);
}

void HighlightFlush(SDrawListSDL *pList, const float *pRootToClip, const uint32 *pViewport)
{
    const uint32 lFrame = pList->pGpu->lFrame;
    // Only the main view, which fills the screen, gets highlights and is the
    // camera Instinct projects with. A picture-in-picture (a CCTV feed) has a
    // small viewport and may draw first; the meshes recorded under its camera
    // are dropped so the main view records its own.
    const float fArea = static_cast<float>(pViewport[2] - pViewport[0]) * static_cast<float>(pViewport[3] - pViewport[1]);
    if (fArea < 512.0f * 448.0f * 0.5f) {
        if (s_lFrame == lFrame && s_bHaveCamera && SDL_memcmp(pRootToClip, s_RecordRootToClip, sizeof(s_RecordRootToClip)) == 0) {
            s_lNrMeshes = 0;
            s_bHaveCamera = false;
        }
        return;
    }
    if (lFrame != s_lCameraFrame) {
        s_lCameraFrame = lFrame;
        s_bHaveMainCamera = true;
        SDL_memcpy(s_MainRootToClip, pRootToClip, sizeof(s_MainRootToClip));
    }
    const bool bMeshes = s_lFrame == lFrame && s_lNrMeshes && s_bHaveCamera && SDL_memcmp(pRootToClip, s_RecordRootToClip, sizeof(s_RecordRootToClip)) == 0;
    // Instinct darkens the main view even with nobody to highlight.
    const bool bDim = s_fDim + s_fVignette > 0.0f && SDL_memcmp(pRootToClip, s_MainRootToClip, sizeof(s_MainRootToClip)) == 0;
    if ((!bMeshes && !bDim) || !HighlightOpen(pList->pGpu))
        return;
    s_Pass.pList = pList;
    s_Pass.lNrMeshes = bMeshes ? s_lNrMeshes : 0;
    SDL_memcpy(s_Pass.RootToClip, pRootToClip, sizeof(s_Pass.RootToClip));
    SDL_memcpy(s_Pass.Viewport, pViewport, sizeof(s_Pass.Viewport));
    DrawListAddPass(pList, RunHighlight, &s_Pass, pList->pGpu->pColorTarget, false);
    // Drawn once per frame.
    s_bHaveCamera = false;
}

bool HighlightCameraAxes(float *pForward, float *pRight)
{
    if (!s_bHaveMainCamera)
        return false;
    // Row vectors: clip w is the depth along the view, clip x grows to the
    // right of the picture.
    const float *M = s_MainRootToClip;
    for (uint32 c = 0; c != 3; c++) {
        pForward[c] = M[c * 4 + 3];
        pRight[c] = M[c * 4 + 0];
    }
    return true;
}

bool HighlightProject(const float *pRootPosition, float *pfU, float *pfV, float *pfDistance)
{
    if (!s_bHaveMainCamera)
        return false;
    const float *M = s_MainRootToClip;
    float Clip[4];
    for (uint32 c = 0; c != 4; c++)
        Clip[c] = pRootPosition[0] * M[c] + pRootPosition[1] * M[4 + c] + pRootPosition[2] * M[8 + c] + M[12 + c];
    if (Clip[3] <= 1.0f)
        return false;
    *pfU = Clip[0] / Clip[3] * 0.5f + 0.5f;
    *pfV = 0.5f - Clip[1] / Clip[3] * 0.5f;
    *pfDistance = Clip[3];
    return true;
}
