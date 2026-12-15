// Character shadows, as the PS2 version draws them (ZOldDrawPS2::DrawShadow:
// each caster rendered from its light into a 256 x 256 silhouette, projected
// onto the receivers) and as the PC version's options extend them (soft or
// hard edges, self-shadowing).
//
// The port does not redraw the receivers. Each caster goes into a tile of a
// float atlas holding, per texel, its nearest (colour, MIN blend) and farthest
// (alpha, MAX blend) depth along the light, relative to its centre. A
// screen pass per caster rebuilds each pixel's root position from the depth
// buffer, projects it into the light and shades it when it lies behind the
// whole caster (the drop shadow) or, with self-shadows on, behind the
// caster's own front surface. The passes take the largest value per pixel
// into a mask, and one pass multiplies the picture by it, as the PS2 merges
// its shadows through destination alpha.
//
// A flush draws all its casters in one render pass on the atlas and all their
// shadows in one on the mask (MIN, MAX and MAX blends, so the order does not
// matter), and each shadow covers only the part of the picture its light's
// frustum through the caster reaches (ShadowScreenRect): the pass would leave
// every other pixel as it is.

#include "engine/drawing/old/_sdl/shadowmapsdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/_sdl/staticprojectionsdl.h"
#include "engine/drawing/_sdl/pclightingsdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

enum EShadowProgramSDL {
    SHADOW_CASTER = 0,
    SHADOW_MASK = 1,
    SHADOW_APPLY = 2,
    SHADOW_PROGRAM_COUNT = 3
};

enum {
    // ZOldDrawBase::HandleShadows draws at most eight pairs on PS2 (fifteen
    // while every position is forced) and up to sixteen with PC lighting.
    SHADOW_TILES_X = 4,
    SHADOW_TILES_Y = 4,
    SHADOW_TILES = SHADOW_TILES_X * SHADOW_TILES_Y,
    SHADOW_TILE_SIZE = 512,
    SHADOW_MAX_MESHES = 512,
    // ShadowScreenRect's rows: at most this many, at least this tall.
    SHADOW_MAX_BANDS = 8,
    SHADOW_BAND_MIN_HEIGHT = 48,
    COLOR_WRITE_RGB = 0x7,
    COLOR_WRITE_ALL = 0xf
};

static const char *const s_apszPrograms[SHADOW_PROGRAM_COUNT] = { "shadowcaster", "shadowmask", "shadowapply" };

// Atlas texels with no caster: above EMPTY_DEPTH in shadowmap.hlsl.
static const float EMPTY_NEAR = 60000.0f;
static const float EMPTY_FAR = -60000.0f;
// An environment light is directional: the PS2 puts it 100000 units behind
// the caster; nearer keeps the float depths precise and is as parallel.
static const float DIRECTIONAL_DISTANCE = 3000.0f;
// Root units (Hitman is about 190 tall).
static const float MIN_CASTER_RADIUS = 60.0f;
static const float DEPTH_BIAS = 2.0f;
static const float SHADOW_LENGTH = 600.0f;
static const float DROP_STRENGTH = 0.5f;
static const float SELF_STRENGTH = 0.35f;
static const float SOFT_RADIUS_TEXELS = 2.5f;
// ShadowScreenRect's depth range along the light is widened by this, and by
// RANGE_MARGIN_SCALE of the distance, for the atlas's 16-bit float depths.
static const float RANGE_MARGIN = 8.0f;
static const float RANGE_MARGIN_SCALE = 0.01f;
static const float DEPTH_NONE = 1e30f;
// HandleShadows' distance fade: 700..1000 on PS2, 1700..2000 on PC (PC 0x4b465b).
static const float FADE_START = 700.0f;
static const float FADE_END = 1000.0f;
static const float PC_FADE_START = 1700.0f;
static const float PC_FADE_END = 2000.0f;

// Matches cbuffer CasterUniforms in shadowmap.hlsl.
struct SCasterUniformsSDL {
    float ObjectToLight[16];
    float CasterDepth[4];
};

// Matches cbuffer MaskUniforms in shadowmap.hlsl.
struct SMaskUniformsSDL {
    float ClipToRoot[16];
    float RootToLight[16];
    float Target[4];
    float Tile[4];
    float Light[4];
    float LightAxis[4];
    float Shadow[4];
    float Fade[4];
    float Camera[4];
    float AtlasSize[4];
    float Color[4];
};

struct SCasterMeshSDL {
    const void *pKey;
    float ObjectToRoot[16];
    uint32 lFirstIndex;
    uint32 lCount;
    uint32 lFirstVertex;
    uint32 lNrVertices;
};

struct SShadowPassSDL {
    SDrawListSDL *pList;
    uint32 lTile;
    uint32 lFirstMesh;
    uint32 lNrMeshes;
    float RootToLight[16];
    float fCasterDepth;
    // The target pixels the shadow can reach, within the view: their bounds,
    // and the rows of them its mask pass draws.
    SDL_Rect MaskRect;
    SDL_Rect aBands[SHADOW_MAX_BANDS];
    uint32 lNrBands;
    SMaskUniformsSDL Mask;
};

// One flush's pairs, s_aPasses[lFirst] to [lEnd - 1], drawn by one RunShadows.
struct SShadowBatchSDL {
    uint32 lFirst;
    uint32 lEnd;
};

// A caster and light pair HandleShadows chose, waiting for the characters
// to be drawn.
struct SShadowRequestSDL {
    const ZBaseGeom *pLight;
    const ZBaseGeom *pCaster;
    const void *pKey;
    float fAlpha;
};

struct SShadowGpuSDL {
    SGpuSDL *pGpu;
    SDL_GPUShader *apVertex[SHADOW_PROGRAM_COUNT];
    SDL_GPUShader *apFragment[SHADOW_PROGRAM_COUNT];
    SDL_GPUGraphicsPipeline *apPipelines[SHADOW_PROGRAM_COUNT];
    SDL_GPUTexture *pAtlas;
    SDL_GPUTexture *pMask;
    // A copy of the PC static shadows' buffer (ShadowMapKeepStaticShadows).
    SDL_GPUTexture *pStatic;
    SDL_GPUSampler *pPointSampler;
    uint32 lViewWidth;
    uint32 lViewHeight;
    bool bOpen;
    bool bFailed;
};

static SShadowGpuSDL s_Gpu;
static SCasterMeshSDL s_aMeshes[SHADOW_MAX_MESHES];
static uint32 s_lNrMeshes;
static SShadowPassSDL s_aPasses[SHADOW_TILES];
static uint32 s_lNrPasses;
static SShadowBatchSDL s_aBatches[SHADOW_TILES];
static uint32 s_lNrBatches;
static SShadowRequestSDL s_aRequests[SHADOW_TILES];
static uint32 s_lNrRequests;
static uint32 s_lFrame = 0xffffffff;
static bool s_bHaveCamera;
static float s_RootToClip[16];
static float s_StaticRootToClip[16];
static uint32 s_lStaticFrame = 0xffffffff;
static float s_CameraPosition[3];
static uint32 s_Viewport[4];
// The view's area the apply pass covers (ShadowMapFlush's).
static uint32 s_ApplyViewport[4];
// The part of the target the frame's shadows went into: the union of the
// pairs' MaskRect, or the whole view once projected static shadows did.
static SDL_Rect s_ApplyRect;
static bool s_bApplyWholeView;
static bool s_bRecordingSuspended;
// Passes for this frame not yet run (the first clears the atlas and mask).
static bool s_bAtlasCleared;
static bool s_bMaskCleared;

static void NewFrame(SDrawListSDL *pList)
{
    const uint32 lFrame = pList->pGpu->lFrame;
    if (lFrame == s_lFrame)
        return;
    s_lFrame = lFrame;
    s_lNrMeshes = 0;
    s_lNrPasses = 0;
    s_lNrBatches = 0;
    s_lNrRequests = 0;
    s_bHaveCamera = false;
}

static SDL_GPUGraphicsPipeline *CreatePipeline(SDL_GPUDevice *pDevice, uint32 lProgram, SDL_GPUTextureFormat Format)
{
    SDL_GPUColorTargetDescription Target;
    SDL_zero(Target);
    Target.format = Format;
    Target.blend_state.enable_blend = true;
    Target.blend_state.enable_color_write_mask = true;
    Target.blend_state.color_write_mask = lProgram == SHADOW_APPLY ? COLOR_WRITE_RGB : COLOR_WRITE_ALL;
    if (lProgram == SHADOW_CASTER) {
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_MIN;
        Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_MAX;
    } else if (lProgram == SHADOW_MASK) {
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_MAX;
        Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_MAX;
    } else {
        // Destination times source colour.
        Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_COLOR;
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
    if (lProgram == SHADOW_CASTER)
        GpuSetVertexInput(&Info, &Buffer, sizeof(SDrawVertexSDL), Attributes, DRAW_VERTEX_ATTRIBUTES);
    Info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    Info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    Info.target_info.color_target_descriptions = &Target;
    Info.target_info.num_color_targets = 1;
    return GpuCreateGraphicsPipeline(pDevice, &Info);
}

static SDL_GPUTexture *CreateTexture(SDL_GPUDevice *pDevice, SDL_GPUTextureFormat Format, uint32 lWidth, uint32 lHeight)
{
    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_2D;
    Info.format = Format;
    Info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
    Info.width = lWidth;
    Info.height = lHeight;
    Info.layer_count_or_depth = 1;
    Info.num_levels = 1;
    return SDL_CreateGPUTexture(pDevice, &Info);
}

void ShadowMapClose(SDL_GPUDevice *pDevice)
{
    if (!pDevice)
        return;
    for (uint32 i = 0; i != SHADOW_PROGRAM_COUNT; i++) {
        if (s_Gpu.apPipelines[i])
            SDL_ReleaseGPUGraphicsPipeline(pDevice, s_Gpu.apPipelines[i]);
        if (s_Gpu.apVertex[i])
            SDL_ReleaseGPUShader(pDevice, s_Gpu.apVertex[i]);
        if (s_Gpu.apFragment[i])
            SDL_ReleaseGPUShader(pDevice, s_Gpu.apFragment[i]);
    }
    if (s_Gpu.pAtlas)
        SDL_ReleaseGPUTexture(pDevice, s_Gpu.pAtlas);
    if (s_Gpu.pMask)
        SDL_ReleaseGPUTexture(pDevice, s_Gpu.pMask);
    if (s_Gpu.pStatic)
        SDL_ReleaseGPUTexture(pDevice, s_Gpu.pStatic);
    if (s_Gpu.pPointSampler)
        SDL_ReleaseGPUSampler(pDevice, s_Gpu.pPointSampler);
    SDL_zero(s_Gpu);
    // The next session counts its frames from 0 again (highlightsdl.cpp's
    // HighlightClose): this frame's casters and passes are not its.
    s_lFrame = 0xffffffff;
    s_lStaticFrame = 0xffffffff;
    s_lNrMeshes = 0;
    s_lNrPasses = 0;
    s_lNrBatches = 0;
    s_lNrRequests = 0;
    s_bHaveCamera = false;
}

static bool ShadowViewTextures(SGpuSDL *pGpu)
{
    const SGpuViewSDL &View = GpuView();
    s_Gpu.pMask = CreateTexture(pGpu->pDevice, pGpu->ColorFormat, View.lWidth, View.lHeight);
    s_Gpu.pStatic = CreateTexture(pGpu->pDevice, pGpu->ColorFormat, View.lWidth, View.lHeight);
    s_Gpu.lViewWidth = View.lWidth;
    s_Gpu.lViewHeight = View.lHeight;
    s_lStaticFrame = 0xffffffff;
    return s_Gpu.pMask && s_Gpu.pStatic;
}

// The mask and static copy follow the picture's size. A size whose textures
// could not be created turns the shadows off until the picture changes size again.
static bool ShadowFollowView()
{
    if (s_Gpu.lViewWidth == GpuView().lWidth && s_Gpu.lViewHeight == GpuView().lHeight)
        return s_Gpu.pMask && s_Gpu.pStatic;
    if (s_Gpu.pMask)
        SDL_ReleaseGPUTexture(s_Gpu.pGpu->pDevice, s_Gpu.pMask);
    if (s_Gpu.pStatic)
        SDL_ReleaseGPUTexture(s_Gpu.pGpu->pDevice, s_Gpu.pStatic);
    return ShadowViewTextures(s_Gpu.pGpu);
}

static bool ShadowOpen(SGpuSDL *pGpu)
{
    if (s_Gpu.bOpen)
        return ShadowFollowView();
    if (s_Gpu.bFailed)
        return false;
    s_Gpu.bFailed = true;
    if (!pGpu || !pGpu->pDevice || !pGpu->bDepthSampler)
        return false;
    SDL_GPUDevice *pDevice = pGpu->pDevice;
    s_Gpu.pGpu = pGpu;
    const SDL_GPUTextureFormat AtlasFormat = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
    bool bReady = SDL_GPUTextureSupportsFormat(pDevice, AtlasFormat, SDL_GPU_TEXTURETYPE_2D,
        SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET);
    for (uint32 i = 0; bReady && i != SHADOW_PROGRAM_COUNT; i++) {
        const SShaderBlobSDL *pBlob = ShaderBlobSDL(s_apszPrograms[i]);
        if (!pBlob) {
            bReady = false;
            break;
        }
        s_Gpu.apVertex[i] = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_VERTEX);
        s_Gpu.apFragment[i] = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_FRAGMENT);
        bReady = s_Gpu.apVertex[i] && s_Gpu.apFragment[i];
        if (bReady) {
            s_Gpu.apPipelines[i] = CreatePipeline(pDevice, i, i == SHADOW_CASTER ? AtlasFormat : pGpu->ColorFormat);
            bReady = s_Gpu.apPipelines[i] != 0;
        }
    }
    if (bReady) {
        s_Gpu.pAtlas = CreateTexture(pDevice, AtlasFormat, SHADOW_TILES_X * SHADOW_TILE_SIZE, SHADOW_TILES_Y * SHADOW_TILE_SIZE);
        bReady = ShadowViewTextures(pGpu) && s_Gpu.pAtlas;
    }
    if (bReady) {
        SDL_GPUSamplerCreateInfo Info;
        GpuSamplerInfo(&Info, false, SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE);
        s_Gpu.pPointSampler = SDL_CreateGPUSampler(pDevice, &Info);
        bReady = s_Gpu.pPointSampler != 0;
    }
    if (!bReady) {
        SDL_Log("character shadows: %s", SDL_GetError());
        ShadowMapClose(pDevice);
        s_Gpu.bFailed = true;
        return false;
    }
    s_Gpu.bOpen = true;
    return true;
}

void ShadowMapRecordMesh(SDrawListSDL *pList, const void *pKey, const float *pObjectToRoot44, uint32 lFirstIndex, uint32 lCount,
    uint32 lFirstVertex, uint32 lNrVertices, const float *pRootToClip, const float *pCameraPosition, const uint32 *pViewport)
{
    if (Settings().lShadowDetail == SHADOW_DETAIL_NONE || !pKey || !lCount || s_bRecordingSuspended)
        return;
    NewFrame(pList);
    if (!s_bHaveCamera) {
        s_bHaveCamera = true;
        SDL_memcpy(s_RootToClip, pRootToClip, sizeof(s_RootToClip));
        SDL_memcpy(s_CameraPosition, pCameraPosition, sizeof(s_CameraPosition));
        SDL_memcpy(s_Viewport, pViewport, sizeof(s_Viewport));
    } else if (SDL_memcmp(s_RootToClip, pRootToClip, sizeof(s_RootToClip)) != 0) {
        // Another view's camera (the picture-in-picture): its characters cast
        // no shadows there.
        return;
    }
    if (s_lNrMeshes == SHADOW_MAX_MESHES)
        return;
    SCasterMeshSDL *pMesh = &s_aMeshes[s_lNrMeshes++];
    pMesh->pKey = pKey;
    SDL_memcpy(pMesh->ObjectToRoot, pObjectToRoot44, sizeof(pMesh->ObjectToRoot));
    pMesh->lFirstIndex = lFirstIndex;
    pMesh->lCount = lCount;
    pMesh->lFirstVertex = lFirstVertex;
    pMesh->lNrVertices = lNrVertices;
}

static void RunKeepStatic(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    (void)pData;
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCommands);
    if (!pCopy)
        return;
    SDL_GPUTextureLocation Source;
    SDL_zero(Source);
    Source.texture = s_Gpu.pGpu->pTempTarget;
    SDL_GPUTextureLocation Destination;
    SDL_zero(Destination);
    Destination.texture = s_Gpu.pStatic;
    SDL_CopyGPUTextureToTexture(pCopy, &Source, &Destination, GpuView().lWidth, GpuView().lHeight, 1, false);
    SDL_EndGPUCopyPass(pCopy);
}

void ShadowMapKeepStaticShadows(SDrawListSDL *pList, const float *pRootToClip)
{
    if (Settings().lShadowDetail == SHADOW_DETAIL_NONE || !PcLightingActive() || !ShadowOpen(pList->pGpu))
        return;
    s_lStaticFrame = pList->pGpu->lFrame;
    SDL_memcpy(s_StaticRootToClip, pRootToClip, sizeof(s_StaticRootToClip));
    DrawListAddPass(pList, RunKeepStatic, 0, pList->pGpu->pColorTarget, false);
}

void ShadowMapSuspendRecording(bool bSuspend)
{
    s_bRecordingSuspended = bSuspend;
}

// One flush's pairs: every caster into its tile, then every shadow into the
// mask.
static void RunShadows(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    const SShadowBatchSDL *pBatch = static_cast<const SShadowBatchSDL *>(pData);
    SDrawListSDL *pList = s_aPasses[pBatch->lFirst].pList;
    SDL_GPUColorTargetInfo Color;
    SDL_zero(Color);
    Color.texture = s_Gpu.pAtlas;
    Color.load_op = s_bAtlasCleared ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    Color.clear_color.r = EMPTY_NEAR;
    Color.clear_color.g = EMPTY_NEAR;
    Color.clear_color.b = EMPTY_NEAR;
    Color.clear_color.a = EMPTY_FAR;
    s_bAtlasCleared = true;
    SDL_GPURenderPass *pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
    if (!pRenderPass)
        return;
    SDL_BindGPUGraphicsPipeline(pRenderPass, s_Gpu.apPipelines[SHADOW_CASTER]);
    SDL_GPUBufferBinding Vertices;
    Vertices.buffer = pList->pVertexBuffer;
    Vertices.offset = 0;
    SDL_BindGPUVertexBuffers(pRenderPass, 0, &Vertices, 1);
    SDL_GPUBufferBinding Indices;
    Indices.buffer = pList->pIndexBuffer;
    Indices.offset = 0;
    SDL_BindGPUIndexBuffer(pRenderPass, &Indices, SDL_GPU_INDEXELEMENTSIZE_32BIT);
    for (uint32 p = pBatch->lFirst; p != pBatch->lEnd; p++) {
        const SShadowPassSDL *pPass = &s_aPasses[p];
        // The caster's tile.
        SDL_GPUViewport Viewport;
        SDL_zero(Viewport);
        Viewport.x = static_cast<float>((pPass->lTile % SHADOW_TILES_X) * SHADOW_TILE_SIZE);
        Viewport.y = static_cast<float>((pPass->lTile / SHADOW_TILES_X) * SHADOW_TILE_SIZE);
        Viewport.w = static_cast<float>(SHADOW_TILE_SIZE);
        Viewport.h = static_cast<float>(SHADOW_TILE_SIZE);
        Viewport.max_depth = 1.0f;
        SDL_SetGPUViewport(pRenderPass, &Viewport);
        SDL_Rect Scissor;
        Scissor.x = static_cast<int>(Viewport.x);
        Scissor.y = static_cast<int>(Viewport.y);
        Scissor.w = SHADOW_TILE_SIZE;
        Scissor.h = SHADOW_TILE_SIZE;
        SDL_SetGPUScissor(pRenderPass, &Scissor);
        for (uint32 m = 0; m != pPass->lNrMeshes; m++) {
            const SCasterMeshSDL *pMesh = &s_aMeshes[pPass->lFirstMesh + m];
            SCasterUniformsSDL Uniforms;
            SDL_zero(Uniforms);
            mmmul44(Uniforms.ObjectToLight, pMesh->ObjectToRoot, pPass->RootToLight);
            Uniforms.CasterDepth[0] = pPass->fCasterDepth;
            SDL_PushGPUVertexUniformData(pCommands, 0, &Uniforms, sizeof(Uniforms));
            SDL_DrawGPUIndexedPrimitives(pRenderPass, pMesh->lCount, 1, pMesh->lFirstIndex, static_cast<Sint32>(pMesh->lFirstVertex), 0);
        }
    }
    SDL_EndGPURenderPass(pRenderPass);
    // Their shadows, into the mask.
    SDL_zero(Color);
    Color.texture = s_Gpu.pMask;
    Color.load_op = s_bMaskCleared ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    s_bMaskCleared = true;
    pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
    if (!pRenderPass)
        return;
    SDL_BindGPUGraphicsPipeline(pRenderPass, s_Gpu.apPipelines[SHADOW_MASK]);
    SDL_GPUTextureSamplerBinding Samplers[3];
    Samplers[0].texture = s_Gpu.pGpu->pDepthTarget;
    Samplers[0].sampler = s_Gpu.pPointSampler;
    Samplers[1].texture = s_Gpu.pAtlas;
    Samplers[1].sampler = s_Gpu.pPointSampler;
    Samplers[2].texture = s_Gpu.pStatic;
    Samplers[2].sampler = s_Gpu.pPointSampler;
    SDL_BindGPUFragmentSamplers(pRenderPass, 0, Samplers, 3);
    for (uint32 p = pBatch->lFirst; p != pBatch->lEnd; p++) {
        const SShadowPassSDL *pPass = &s_aPasses[p];
        SDL_PushGPUFragmentUniformData(pCommands, 0, &pPass->Mask, sizeof(pPass->Mask));
        for (uint32 b = 0; b != pPass->lNrBands; b++) {
            SDL_SetGPUScissor(pRenderPass, &pPass->aBands[b]);
            SDL_DrawGPUPrimitives(pRenderPass, 3, 1, 0, 0);
        }
    }
    SDL_EndGPURenderPass(pRenderPass);
}

// The nearest and farthest of the caster's vertices along the light,
// relative to its centre (the depths PSCaster writes to the atlas).
static bool CasterDepthRange(const SDrawListSDL *pList, uint32 lFirstMesh, uint32 lNrMeshes, const float *pRootToLight, float fCasterDepth,
    float *pfNearest, float *pfFarthest)
{
    float fNearest = DEPTH_NONE;
    float fFarthest = -DEPTH_NONE;
    for (uint32 m = 0; m != lNrMeshes; m++) {
        const SCasterMeshSDL *pMesh = &s_aMeshes[lFirstMesh + m];
        if (pMesh->lFirstVertex + pMesh->lNrVertices > pList->lNrVertices)
            return false;
        // The w column of ObjectToRoot x RootToLight (row vectors).
        float Column[4];
        for (uint32 r = 0; r != 4; r++) {
            Column[r] = 0.0f;
            for (uint32 k = 0; k != 4; k++)
                Column[r] += pMesh->ObjectToRoot[r * 4 + k] * pRootToLight[k * 4 + 3];
        }
        const SDrawVertexSDL *pVertex = pList->pVertices + pMesh->lFirstVertex;
        for (uint32 v = 0; v != pMesh->lNrVertices; v++, pVertex++) {
            const float *p = pVertex->Position;
            const float fDepth = p[0] * Column[0] + p[1] * Column[1] + p[2] * Column[2] + p[3] * Column[3] - fCasterDepth;
            fNearest = SDL_min(fNearest, fDepth);
            fFarthest = SDL_max(fFarthest, fDepth);
        }
    }
    *pfNearest = fNearest;
    *pfFarthest = fFarthest;
    return fNearest <= fFarthest;
}

// A homogeneous root point (w 0 for a direction) in the camera's clip space.
static void RootToClip(double *pClip, const double *pRoot)
{
    for (uint32 c = 0; c != 4; c++) {
        pClip[c] = 0.0;
        for (uint32 r = 0; r != 4; r++)
            pClip[c] += pRoot[r] * static_cast<double>(s_RootToClip[r * 4 + c]);
    }
}

// A point of the projected frustum, kept homogeneous (x, y and w of the clip
// space, w above 0) so that points just in front of the camera, far outside
// the target, keep their precision.
struct SClipPoint2SDL {
    double x;
    double y;
    double w;
};

// The sign of the turn a, b, c in the picture (positive anticlockwise, y up).
static double Turn(const SClipPoint2SDL &a, const SClipPoint2SDL &b, const SClipPoint2SDL &c)
{
    return a.x * (b.y * c.w - b.w * c.y) - a.y * (b.x * c.w - b.w * c.x) + a.w * (b.x * c.y - b.y * c.x);
}

static bool PointBefore(const SClipPoint2SDL &a, const SClipPoint2SDL &b)
{
    const double dX = a.x * b.w - b.x * a.w;
    return dX < 0.0 || (dX == 0.0 && a.y * b.w < b.y * a.w);
}

// The convex hull of the points (monotone chain), anticlockwise; returns its
// size.
static uint32 ConvexHull(SClipPoint2SDL *pPoints, uint32 lCount, SClipPoint2SDL *pHull)
{
    for (uint32 i = 1; i < lCount; i++) {
        const SClipPoint2SDL Point = pPoints[i];
        uint32 j = i;
        for (; j && PointBefore(Point, pPoints[j - 1]); j--)
            pPoints[j] = pPoints[j - 1];
        pPoints[j] = Point;
    }
    if (lCount < 3) {
        for (uint32 i = 0; i != lCount; i++)
            pHull[i] = pPoints[i];
        return lCount;
    }
    uint32 lSize = 0;
    for (uint32 i = 0; i != lCount; i++) {
        while (lSize >= 2 && Turn(pHull[lSize - 2], pHull[lSize - 1], pPoints[i]) <= 0.0)
            lSize--;
        pHull[lSize++] = pPoints[i];
    }
    const uint32 lLower = lSize + 1;
    for (uint32 i = lCount - 1; i-- != 0;) {
        while (lSize >= lLower && Turn(pHull[lSize - 2], pHull[lSize - 1], pPoints[i]) <= 0.0)
            lSize--;
        pHull[lSize++] = pPoints[i];
    }
    return lSize - 1;
}

// The target pixels PSMask can shade for a pair: the light's frustum through
// the caster's tile (|x|, |y| < w in the light's clip space) between the
// distances dNear and dFar along the light (dFar 0: no end), clipped in front
// of the camera and projected. A pixel whose root position lies outside
// returns 0, which the MAX blend leaves as it was. pRect bounds it; the bands
// split pRect into rows, each as wide as the projection is within it (a
// long shadow crosses the picture diagonally). False when the frustum is out
// of sight.
static bool ShadowScreenRect(const float *vLight, const float *vAxis, const float *vSide, const float *vUp, float fTan, double dNear,
    double dFar, const SDL_Rect *pView, SDL_Rect *pRect, SDL_Rect *pBands, uint32 *pNrBands)
{
    // Corners 0-3 at dNear, 4-7 at dFar (or the edges' directions).
    double aCorners[8][4];
    for (uint32 i = 0; i != 4; i++) {
        const double dX = (i & 1) ? fTan : -fTan;
        const double dY = (i & 2) ? fTan : -fTan;
        double Root[4];
        double Direction[3];
        for (uint32 c = 0; c != 3; c++)
            Direction[c] = vAxis[c] + dX * vSide[c] + dY * vUp[c];
        for (uint32 c = 0; c != 3; c++)
            Root[c] = vLight[c] + dNear * Direction[c];
        Root[3] = 1.0;
        RootToClip(aCorners[i], Root);
        for (uint32 c = 0; c != 3; c++)
            Root[c] = dFar > 0.0 ? vLight[c] + dFar * Direction[c] : Direction[c];
        Root[3] = dFar > 0.0 ? 1.0 : 0.0;
        RootToClip(aCorners[4 + i], Root);
    }
    static const uint8 s_aEdges[12][2] = { { 0, 1 }, { 1, 3 }, { 3, 2 }, { 2, 0 }, { 4, 5 }, { 5, 7 }, { 7, 6 }, { 6, 4 }, { 0, 4 }, { 1, 5 },
        { 2, 6 }, { 3, 7 } };
    // Clip space w above this is in front of the camera; nearer than its near
    // plane projects outside the target and is clamped.
    const double MIN_W = 1e-3;
    // The clipped frustum's corners: those in front, and where its edges
    // cross MIN_W.
    SClipPoint2SDL aPoints[8 + 12];
    uint32 lNrPoints = 0;
    for (uint32 i = 0; i != 8; i++) {
        if (aCorners[i][3] >= MIN_W) {
            SClipPoint2SDL Point = { aCorners[i][0], aCorners[i][1], aCorners[i][3] };
            aPoints[lNrPoints++] = Point;
        }
    }
    for (uint32 e = 0; e != 12; e++) {
        const double *a = aCorners[s_aEdges[e][0]];
        const double *b = aCorners[s_aEdges[e][1]];
        const double dA = a[3] - MIN_W;
        const double dB = b[3] - MIN_W;
        if ((dA < 0.0) == (dB < 0.0))
            continue;
        const double t = dA / (dA - dB);
        SClipPoint2SDL Point = { a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, MIN_W };
        aPoints[lNrPoints++] = Point;
    }
    if (!lNrPoints)
        return false;
    // RootAt in shadowmap.hlsl, the other way: pixel x = (ndc x + 1) / 2 x
    // width, y = (1 - ndc y) / 2 x height.
    const double dWidth = static_cast<double>(GpuView().lWidth);
    const double dHeight = static_cast<double>(GpuView().lHeight);
    auto PixelX = [&](double dX, double dW) { return SDL_clamp((dX / dW + 1.0) * 0.5 * dWidth, -1.0, dWidth + 1.0); };
    auto PixelY = [&](double dY, double dW) { return SDL_clamp((1.0 - dY / dW) * 0.5 * dHeight, -1.0, dHeight + 1.0); };
    double dLeft = DEPTH_NONE;
    double dTop = DEPTH_NONE;
    double dRight = -DEPTH_NONE;
    double dBottom = -DEPTH_NONE;
    for (uint32 i = 0; i != lNrPoints; i++) {
        const double dX = PixelX(aPoints[i].x, aPoints[i].w);
        const double dY = PixelY(aPoints[i].y, aPoints[i].w);
        dLeft = SDL_min(dLeft, dX);
        dRight = SDL_max(dRight, dX);
        dTop = SDL_min(dTop, dY);
        dBottom = SDL_max(dBottom, dY);
    }
    // Whole pixels around it, and a margin for rounding.
    const int32 lMargin = 2;
    const int32 lLeft = SDL_max(static_cast<int32>(SDL_floor(dLeft)) - lMargin, pView->x);
    const int32 lTop = SDL_max(static_cast<int32>(SDL_floor(dTop)) - lMargin, pView->y);
    const int32 lRight = SDL_min(static_cast<int32>(SDL_ceil(dRight)) + lMargin, pView->x + pView->w);
    const int32 lBottom = SDL_min(static_cast<int32>(SDL_ceil(dBottom)) + lMargin, pView->y + pView->h);
    if (lRight <= lLeft || lBottom <= lTop)
        return false;
    pRect->x = lLeft;
    pRect->y = lTop;
    pRect->w = lRight - lLeft;
    pRect->h = lBottom - lTop;
    // The bands: for each, the projection's x range between the band's top
    // and bottom edges (its corners within, and where its outline crosses
    // them).
    SClipPoint2SDL aHull[8 + 12 + 1];
    const uint32 lNrHull = ConvexHull(aPoints, lNrPoints, aHull);
    const uint32 lNrBands = SDL_clamp(static_cast<uint32>(pRect->h) / SHADOW_BAND_MIN_HEIGHT, 1u, static_cast<uint32>(SHADOW_MAX_BANDS));
    const int32 lBandHeight = (pRect->h + static_cast<int32>(lNrBands) - 1) / static_cast<int32>(lNrBands);
    *pNrBands = 0;
    for (int32 lY0 = pRect->y; lY0 < pRect->y + pRect->h; lY0 += lBandHeight) {
        const int32 lY1 = SDL_min(lY0 + lBandHeight, pRect->y + pRect->h);
        // The band's edges in the clip space's y (up).
        const double dYTop = 1.0 - 2.0 * static_cast<double>(lY0) / dHeight;
        const double dYBottom = 1.0 - 2.0 * static_cast<double>(lY1) / dHeight;
        double dMin = DEPTH_NONE;
        double dMax = -DEPTH_NONE;
        for (uint32 i = 0; i != lNrHull; i++) {
            const SClipPoint2SDL &a = aHull[i];
            if (a.y <= dYTop * a.w && a.y >= dYBottom * a.w) {
                dMin = SDL_min(dMin, PixelX(a.x, a.w));
                dMax = SDL_max(dMax, PixelX(a.x, a.w));
            }
            if (lNrHull < 2)
                continue;
            const SClipPoint2SDL &b = aHull[(i + 1) % lNrHull];
            const double adLines[2] = { dYTop, dYBottom };
            for (uint32 k = 0; k != 2; k++) {
                const double dA = a.y - adLines[k] * a.w;
                const double dB = b.y - adLines[k] * b.w;
                if ((dA < 0.0) == (dB < 0.0))
                    continue;
                const double t = dA / (dA - dB);
                const double dX = PixelX(a.x + (b.x - a.x) * t, a.w + (b.w - a.w) * t);
                dMin = SDL_min(dMin, dX);
                dMax = SDL_max(dMax, dX);
            }
        }
        if (dMin > dMax)
            continue;
        const int32 lX0 = SDL_max(static_cast<int32>(SDL_floor(dMin)) - lMargin, pRect->x);
        const int32 lX1 = SDL_min(static_cast<int32>(SDL_ceil(dMax)) + lMargin, pRect->x + pRect->w);
        if (lX1 <= lX0)
            continue;
        SDL_Rect *pBand = &pBands[(*pNrBands)++];
        pBand->x = lX0;
        pBand->y = lY0;
        pBand->w = lX1 - lX0;
        pBand->h = lY1 - lY0;
    }
    return *pNrBands != 0;
}

static void UniteRect(SDL_Rect *pUnion, const SDL_Rect *pRect)
{
    if (pUnion->w <= 0 || pUnion->h <= 0) {
        *pUnion = *pRect;
        return;
    }
    const int32 lRight = SDL_max(pUnion->x + pUnion->w, pRect->x + pRect->w);
    const int32 lBottom = SDL_max(pUnion->y + pUnion->h, pRect->y + pRect->h);
    pUnion->x = SDL_min(pUnion->x, pRect->x);
    pUnion->y = SDL_min(pUnion->y, pRect->y);
    pUnion->w = lRight - pUnion->x;
    pUnion->h = lBottom - pUnion->y;
}

void ShadowMapDraw(SDrawListSDL *pList, const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const void *pCasterKey, float fAlpha)
{
    if (Settings().lShadowDetail == SHADOW_DETAIL_NONE || !pLight || !pCaster || !pCasterKey)
        return;
    NewFrame(pList);
    if (s_lNrRequests == SHADOW_TILES)
        return;
    SShadowRequestSDL *pRequest = &s_aRequests[s_lNrRequests++];
    pRequest->pLight = pLight;
    pRequest->pCaster = pCaster;
    pRequest->pKey = pCasterKey;
    pRequest->fAlpha = fAlpha;
}

// One pair: the caster's tile and its shadow in the mask.
static void DrawPair(SDrawListSDL *pList, const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const void *pCasterKey, float fAlpha, uint32 lRecordedMeshes)
{
    if (s_lNrPasses == SHADOW_TILES || !s_bHaveCamera)
        return;
    // The caster's meshes this frame, gathered into one run.
    uint32 lFirst = s_lNrMeshes;
    uint32 lCount = 0;
    for (uint32 i = 0; i != lRecordedMeshes && s_lNrMeshes + lCount < SHADOW_MAX_MESHES; i++) {
        if (s_aMeshes[i].pKey != pCasterKey)
            continue;
        s_aMeshes[lFirst + lCount] = s_aMeshes[i];
        lCount++;
    }
    if (!lCount)
        return;
    // Fade with the caster's distance from the camera, as HandleShadows ranks
    // the pairs.
    const bool bPcLighting = PcLightingActive();
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pCaster->GetGeom());
    float fCameraFade = 1.0f;
    if (pLnkObj && pLnkObj->GetBoneModifier()) {
        const float fDistance = pLnkObj->GetBoneModifier()->GetDistanceFromCamera();
        const float fStart = bPcLighting ? PC_FADE_START : FADE_START;
        const float fEnd = bPcLighting ? PC_FADE_END : FADE_END;
        fCameraFade = SDL_clamp((fEnd - fDistance) / (fEnd - fStart), 0.0f, 1.0f);
    }
    if (fCameraFade <= 0.0f)
        return;
    // The caster's bounds and the light.
    float m0[9];
    float p0[3];
    pCaster->GetRootTM(m0, p0);
    float vCentre[3];
    const float *pCen = pCaster->Cen();
    for (uint32 c = 0; c != 3; c++)
        vCentre[c] = p0[c] + pCen[0] * m0[c] + pCen[1] * m0[3 + c] + pCen[2] * m0[6 + c];
    const float *pSize = pCaster->Size();
    float fRadius = SDL_sqrtf(pSize[0] * pSize[0] + pSize[1] * pSize[1] + pSize[2] * pSize[2]);
    fRadius = fRadius > MIN_CASTER_RADIUS ? fRadius : MIN_CASTER_RADIUS;
    float mLight[9];
    float vLight[3];
    pLight->GetRootTM(mLight, vLight);
    const SPrimLightOmni *pPrimLight = static_cast<const SPrimLightOmni *>(ResolvePrim(pLight->GetPrimHandle()));
    if (!pPrimLight)
        return;
    const uint32 lType = pPrimLight->lLightType;
    const bool bDirectional = lType == LIGHTTYPE_ENVIRONMENT || lType == LIGHTTYPE_ENVIRONMENT_DIRECTIONAL;
    if (bDirectional) {
        for (uint32 c = 0; c != 3; c++)
            vLight[c] = vCentre[c] - DIRECTIONAL_DISTANCE * mLight[c];
    }
    float vAxis[3] = { vCentre[0] - vLight[0], vCentre[1] - vLight[1], vCentre[2] - vLight[2] };
    const float fDistance = SDL_sqrtf(RenderDot3(vAxis, vAxis));
    if (fDistance < fRadius * 1.1f)
        return;
    RenderNormalize3(vAxis);
    float vUp[3] = { 0.0f, 1.0f, 0.0f };
    if (SDL_fabsf(vAxis[1]) > 0.99f) {
        vUp[0] = 1.0f;
        vUp[1] = 0.0f;
    }
    float vSide[3];
    RenderCross3(vSide, vAxis, vUp);
    RenderNormalize3(vSide);
    float vUp2[3];
    RenderCross3(vUp2, vSide, vAxis);
    const float fTan = fRadius / SDL_sqrtf(fDistance * fDistance - fRadius * fRadius);
    SShadowPassSDL *pPass = &s_aPasses[s_lNrPasses];
    SDL_zerop(pPass);
    pPass->pList = pList;
    pPass->lTile = s_lNrPasses;
    pPass->lFirstMesh = lFirst;
    pPass->lNrMeshes = lCount;
    pPass->fCasterDepth = fDistance;
    // Root to the light's clip space: x and y over the caster's cone, z half
    // the distance (inside the depth range), w the distance along the axis.
    float *M = pPass->RootToLight;
    for (uint32 r = 0; r != 3; r++) {
        M[r * 4 + 0] = vSide[r] / fTan;
        M[r * 4 + 1] = vUp2[r] / fTan;
        M[r * 4 + 2] = 0.5f * vAxis[r];
        M[r * 4 + 3] = vAxis[r];
    }
    M[12] = -RenderDot3(vLight, vSide) / fTan;
    M[13] = -RenderDot3(vLight, vUp2) / fTan;
    M[14] = -0.5f * RenderDot3(vLight, vAxis);
    M[15] = -RenderDot3(vLight, vAxis);
    SMaskUniformsSDL *pMask = &pPass->Mask;
    if (!RenderInvert44(pMask->ClipToRoot, s_RootToClip))
        return;
    SDL_memcpy(pMask->RootToLight, M, sizeof(pMask->RootToLight));
    const SGpuViewSDL &View = GpuView();
    pMask->Target[0] = static_cast<float>(View.lWidth);
    pMask->Target[1] = static_cast<float>(View.lHeight);
    pMask->Target[2] = 1.0f / static_cast<float>(View.lWidth);
    pMask->Target[3] = 1.0f / static_cast<float>(View.lHeight);
    const float fAtlasWidth = static_cast<float>(SHADOW_TILES_X * SHADOW_TILE_SIZE);
    const float fAtlasHeight = static_cast<float>(SHADOW_TILES_Y * SHADOW_TILE_SIZE);
    pMask->Tile[0] = static_cast<float>((pPass->lTile % SHADOW_TILES_X) * SHADOW_TILE_SIZE) / fAtlasWidth;
    pMask->Tile[1] = static_cast<float>((pPass->lTile / SHADOW_TILES_X) * SHADOW_TILE_SIZE) / fAtlasHeight;
    pMask->Tile[2] = static_cast<float>(SHADOW_TILE_SIZE) / fAtlasWidth;
    pMask->Tile[3] = static_cast<float>(SHADOW_TILE_SIZE) / fAtlasHeight;
    for (uint32 c = 0; c != 3; c++) {
        pMask->Light[c] = vLight[c];
        pMask->LightAxis[c] = vAxis[c];
        pMask->Camera[c] = s_CameraPosition[c];
    }
    pMask->Light[3] = bDirectional ? 1.0f : 0.0f;
    pMask->LightAxis[3] = fDistance;
    // With pc_lighting the PC's drop shadow: the light record's static shadow
    // colour is the light left in the shadow (PC 0x4b5672 packs it as
    // g_vDropShadowColor with the alpha min(4.24 x strength, 255), which is
    // 255 for 47 and for a strong pair; ShadowDrop_VS20 in Standard20.fx
    // takes (1 - colour) x alpha), where the PS2's shadows are a grey half.
    float fStrength = DROP_STRENGTH;
    pMask->Color[0] = 1.0f;
    pMask->Color[1] = 1.0f;
    pMask->Color[2] = 1.0f;
    pMask->Color[3] = 0.0f;
    if (PcLightingActive()) {
        pMask->Color[3] = s_lStaticFrame == pList->pGpu->lFrame && SDL_memcmp(s_StaticRootToClip, s_RootToClip, sizeof(s_RootToClip)) == 0 ? 1.0f : 0.0f;
        const uint32 lColor = pPrimLight->lStaticShadowColor;
        fStrength = 1.0f;
        pMask->Color[0] = 1.0f - static_cast<float>((lColor >> 16) & 0xff) / 255.0f;
        pMask->Color[1] = 1.0f - static_cast<float>((lColor >> 8) & 0xff) / 255.0f;
        pMask->Color[2] = 1.0f - static_cast<float>(lColor & 0xff) / 255.0f;
    }
    pMask->Shadow[0] = fStrength * (bPcLighting ? fAlpha : fCameraFade);
    pMask->Shadow[1] = DEPTH_BIAS;
    pMask->Shadow[2] = Settings().bSoftShadows ? SOFT_RADIUS_TEXELS : 0.0f;
    pMask->Shadow[3] = Settings().bSelfShadows ? SELF_STRENGTH / fStrength : 0.0f;
    if (!bDirectional && lType < LIGHTTYPE_ENVIRONMENT && pPrimLight->fFarRange > pPrimLight->fNearRange) {
        pMask->Fade[0] = pPrimLight->fNearRange;
        pMask->Fade[1] = pPrimLight->fFarRange;
    }
    // PC's ShadowDrop_VS20 does not fade drop shadows by distance behind the
    // caster (only by the light's NearRange..FarRange above).
    pMask->Fade[2] = bPcLighting ? 0.0f : SHADOW_LENGTH;
    pMask->Fade[3] = fRadius;
    pMask->AtlasSize[0] = 1.0f / fAtlasWidth;
    pMask->AtlasSize[1] = 1.0f / fAtlasHeight;
    // Where the shadow can fall: from the caster's nearest depth (PSMask
    // shades nothing in front of it) to the PS2's shadow length past its
    // farthest, or the light's range, or without end.
    SDL_Rect ViewRect;
    GpuScissorRect(static_cast<int32>(s_Viewport[0]), static_cast<int32>(s_Viewport[1]), static_cast<int32>(s_Viewport[2]),
        static_cast<int32>(s_Viewport[3]), true, &ViewRect);
    float fNearest;
    float fFarthest;
    if (CasterDepthRange(pList, lFirst, lCount, M, fDistance, &fNearest, &fFarthest)) {
        const double dNear = SDL_max(fDistance + fNearest - RANGE_MARGIN - RANGE_MARGIN_SCALE * (fDistance + SDL_fabsf(fNearest)), 1.0f);
        double dFar = 0.0;
        if (pMask->Fade[2] > 0.0f)
            dFar = fDistance + fFarthest + pMask->Fade[2];
        if (pMask->Fade[1] > pMask->Fade[0])
            dFar = dFar > 0.0 ? SDL_min(dFar, static_cast<double>(pMask->Fade[1])) : pMask->Fade[1];
        if (dFar > 0.0)
            dFar += RANGE_MARGIN + RANGE_MARGIN_SCALE * dFar;
        if (dFar > 0.0 && dFar <= dNear)
            return;
        if (!ShadowScreenRect(vLight, vAxis, vSide, vUp2, fTan, dNear, dFar, &ViewRect, &pPass->MaskRect, pPass->aBands, &pPass->lNrBands))
            return;
    } else {
        pPass->MaskRect = ViewRect;
        pPass->aBands[0] = ViewRect;
        pPass->lNrBands = 1;
    }
    if (pPass->MaskRect.w <= 0 || pPass->MaskRect.h <= 0)
        return;
    UniteRect(&s_ApplyRect, &pPass->MaskRect);
    s_lNrMeshes += lCount;
    s_lNrPasses++;
}

static void RunApply(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    (void)pData;
    if (!s_bMaskCleared)
        return;
    SDL_GPUColorTargetInfo Color;
    SDL_zero(Color);
    Color.texture = s_Gpu.pGpu->pColorTarget;
    Color.load_op = SDL_GPU_LOADOP_LOAD;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    SDL_Rect Scissor;
    GpuScissorRect(static_cast<int32>(s_ApplyViewport[0]), static_cast<int32>(s_ApplyViewport[1]), static_cast<int32>(s_ApplyViewport[2]),
        static_cast<int32>(s_ApplyViewport[3]), true, &Scissor);
    // The mask is 0, and the picture multiplied by 1, outside what the
    // shadows went into.
    if (!s_bApplyWholeView) {
        SDL_Rect Shadows;
        if (!SDL_GetRectIntersection(&Scissor, &s_ApplyRect, &Shadows))
            return;
        Scissor = Shadows;
    }
    if (Scissor.w <= 0 || Scissor.h <= 0)
        return;
    SDL_GPURenderPass *pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
    if (!pRenderPass)
        return;
    SDL_SetGPUScissor(pRenderPass, &Scissor);
    SDL_BindGPUGraphicsPipeline(pRenderPass, s_Gpu.apPipelines[SHADOW_APPLY]);
    SDL_GPUTextureSamplerBinding Sampler;
    Sampler.texture = s_Gpu.pMask;
    Sampler.sampler = s_Gpu.pPointSampler;
    SDL_BindGPUFragmentSamplers(pRenderPass, 0, &Sampler, 1);
    SDL_DrawGPUPrimitives(pRenderPass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pRenderPass);
}

SDL_GPURenderPass *ShadowMapBeginMask(SDL_GPUCommandBuffer *pCommands, const uint32 *pViewport)
{
    SDL_GPUColorTargetInfo Color;
    SDL_zero(Color);
    Color.texture = s_Gpu.pMask;
    Color.load_op = s_bMaskCleared ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    s_bMaskCleared = true;
    SDL_GPURenderPass *pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
    if (!pRenderPass)
        return 0;
    SDL_Rect Scissor;
    GpuScissorRect(static_cast<int32>(pViewport[0]), static_cast<int32>(pViewport[1]), static_cast<int32>(pViewport[2]),
        static_cast<int32>(pViewport[3]), true, &Scissor);
    SDL_SetGPUScissor(pRenderPass, &Scissor);
    return pRenderPass;
}

void ShadowMapFlush(SDrawListSDL *pList, const float *pRootToClip, const uint32 *pViewport)
{
    const bool bPairs = s_lFrame == pList->pGpu->lFrame && s_lNrRequests && s_bHaveCamera && SDL_memcmp(pRootToClip, s_RootToClip, sizeof(s_RootToClip)) == 0;
    // The PC's projected static shadows on characters go into the same mask
    // (staticprojectionsdl.cpp), as the PC draws them into its shadow buffer.
    const bool bProjections = StaticProjectionPending(pList, pRootToClip);
    if ((!bPairs && !bProjections) || !ShadowOpen(pList->pGpu))
        return;
    NewFrame(pList);
    if (s_lNrPasses == 0) {
        s_bAtlasCleared = false;
        s_bMaskCleared = false;
        SDL_zero(s_ApplyRect);
        s_bApplyWholeView = false;
    }
    if (bPairs) {
        const uint32 lRecordedMeshes = s_lNrMeshes;
        const uint32 lFirst = s_lNrPasses;
        for (uint32 i = 0; i != s_lNrRequests; i++)
            DrawPair(pList, s_aRequests[i].pLight, s_aRequests[i].pCaster, s_aRequests[i].pKey, s_aRequests[i].fAlpha, lRecordedMeshes);
        if (s_lNrPasses != lFirst && s_lNrBatches != SHADOW_TILES) {
            SShadowBatchSDL *pBatch = &s_aBatches[s_lNrBatches++];
            pBatch->lFirst = lFirst;
            pBatch->lEnd = s_lNrPasses;
            DrawListAddPass(pList, RunShadows, pBatch, pList->pGpu->pColorTarget, false);
        }
    }
    s_lNrRequests = 0;
    const bool bProjected = bProjections && StaticProjectionFlush(pList, pRootToClip);
    s_bApplyWholeView = s_bApplyWholeView || bProjected;
    SDL_memcpy(s_ApplyViewport, pViewport, sizeof(s_ApplyViewport));
    if (s_lNrPasses || bProjected)
        DrawListAddPass(pList, RunApply, 0, pList->pGpu->pColorTarget, false);
}
