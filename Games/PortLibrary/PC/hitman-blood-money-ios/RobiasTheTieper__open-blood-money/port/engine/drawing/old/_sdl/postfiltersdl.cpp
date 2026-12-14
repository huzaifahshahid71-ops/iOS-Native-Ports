#include "engine/drawing/old/_sdl/postfiltersdl.h"
#include "engine/drawing/old/_sdl/highlightsdl.h"
#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/eventsbase/postfilter.h"
#include "engine/geomsbase/zcamera.h"
#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"
#include "engine/debug/_sdl/tracesdl.h"

enum EPostModeSDL {
    POST_MODE_COPY = 0,
    POST_MODE_BLUR = 1,
    POST_MODE_CURVES = 2,
    POST_MODE_DEPTH_KEY = 3,
    POST_MODE_LUMA_KEY = 4,
    POST_MODE_FINISH = 5,
    POST_MODE_NOISE = 6,
    POST_MODE_BLUR_PC = 7
};

enum {
    POST_SOURCES = 3,
    POST_SAMPLERS = 4,
    HALF_WIDTH = GPU_TARGET_WIDTH / 2,
    HALF_HEIGHT = GPU_TARGET_HEIGHT / 2,
    COLOR_MASK_RGB = 0x7,
    COLOR_MASK_ALPHA = 0x8,
    COLOR_MASK_ALL = 0xf,
    BLUR_MAX_TAPS = 48,
    NOISE_CELL = 64,
    SHIMMER_CELL = 32,
    GS_WHITE = 0x80,
    BYTE_MAX = 0xff
};

static const float POST_EPSILON = 0.0001220703125f;
static const float BLEND_ANGLE_MAX = 359.9998779296875f;
static const float BLEND_ZOOM_MIN = 0.9998779296875f;
static const float DEGREES_TO_RADIANS = 0.01745329052209854f;
static const float BLUR_SMALL_LIMIT = 0.24987793f;
static const float BLUR_LEVEL_START = 0.25f;
static const float BLUR_SMALL_VARIANCE = 1.67f;
static const float BLUR_PYRAMID_VARIANCE = 1.14f;
static const float BLUR_TAPS_PER_SIGMA = 3.0f;
// Below this sigma (in taps) the first tap's weight, exp(-0.5 / sigma^2),
// is under 1e-21: the taps add nothing, and below about 0.076 both weights of
// a pair underflow to 0 and postfilter.hlsl's Blur divides 0 by 0 for the
// tap offset. Such a pass draws no taps.
static const float BLUR_MIN_SIGMA = 0.1f;
static const float GS_ONE = 128.0f;
static const float LAST_ALPHA_SCALE = 128.5f;
static const float Z24_PALETTE_DEPTH = 65535.0f / 16777215.0f;
static const float SHIMMER_V_SCALE = 1.01f;
static const float SHIMMER_PERIOD_ROWS = 32.0f;
static const float SHIMMER_MILLISECONDS = 1000.0f;
static const float SHIMMER_CENTER = 1.5f;
static const float SHIMMER_MIN_ROW = 4.0f;
static const float GS_TEXTURE_SIZE = 1024.0f;
static const float GS_HALF_TEXTURE = 2048.0f;
static const float NOISE_ALPHA_SCALE = 64.0f;
static const float NOISE_EDGE = 1.0f / 128.0f;
static const uint64 NOISE_SEED = 0x984ab72f23435267ull;
static const uint32 NOISE_SEED_STEP_LOW = 0x01020304;
static const uint32 NOISE_SEED_STEP_HIGH = 0x04030201;
static const uint32 NOISE_RAND_SEED = 0x25bd1ea;
static const uint32 NOISE_RAND_STEP = 0x36ca3f71;
static const uint32 VU_RANDOM_ONE = 0x3f800000;
static const uint32 VU_RANDOM_MANTISSA = 0x7fffff;
static const uint32 BLUR_PALETTE_LIMIT = 256;

struct SPostUniformsSDL {
    float Pass[4];
    float Step[4];
    float Tint[4];
};

struct SPostPassSDL {
    SDL_GPUTexture *pTarget;
    uint32 lBlend;
    SDL_GPUTexture *apSources[POST_SOURCES];
    bool bRepeat;
    SDL_GPUBuffer *pVertices;
    SPostRangeSDL Range;
    float fConstant;
    SPostUniformsSDL Uniforms;
};

struct SPostBlendSDL {
    bool bBlend;
    SDL_GPUBlendFactor Source;
    SDL_GPUBlendFactor Dest;
    uint8 lWriteMask;
};

// lDivisor 1 or 2: the render target's size or half of it, which follows the
// render scale and widescreen; 0: a fixed lWidth x lHeight table.
struct SPostTextureInfoSDL {
    uint32 lWidth;
    uint32 lHeight;
    bool bTarget;
    uint32 lDivisor;
};

static const SPostBlendSDL s_aPostBlends[POST_BLEND_COUNT] = {
    { false, SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_ZERO, COLOR_MASK_ALL },
    { false, SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_ZERO, COLOR_MASK_RGB },
    { false, SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_ZERO, COLOR_MASK_ALPHA },
    { true, SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_ONE, COLOR_MASK_RGB },
    { true, SDL_GPU_BLENDFACTOR_DST_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA, COLOR_MASK_RGB },
    { true, SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_CONSTANT_COLOR, COLOR_MASK_RGB },
    { true, SDL_GPU_BLENDFACTOR_SRC_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, COLOR_MASK_RGB }
};

static const SPostTextureInfoSDL s_aPostTextures[POST_TEXTURE_COUNT] = {
    { GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT, true, 1 },
    { GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT, true, 1 },
    { HALF_WIDTH, HALF_HEIGHT, true, 2 },
    { HALF_WIDTH, HALF_HEIGHT, true, 2 },
    { HALF_WIDTH, HALF_HEIGHT, true, 2 },
    { HALF_WIDTH, HALF_HEIGHT, true, 2 },
    { HALF_WIDTH, HALF_HEIGHT, true, 2 },
    { HALF_WIDTH, HALF_HEIGHT, true, 2 },
    { HALF_WIDTH, HALF_HEIGHT, true, 2 },
    { POST_PALETTE_SIZE, POST_LUT_ROWS, false, 0 },
    { POST_NOISE_SIZE, POST_NOISE_SIZE, false, 0 }
};

static bool PostTrace()
{
    return TraceLevelSDL(TRACE_POSTFILTER) != 0;
}

static const float s_aQuadCorners[POST_QUAD_VERTICES][2] = { { 0, 0 }, { 1, 0 }, { 0, 1 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };

// A mod's custom post-process shader: its pipeline and fragment shader, the
// device they were made on and the shader paths they were made from.
static char s_szCustomShaderKey[384];
static SDL_GPUShader *s_pCustomFrag;
static SDL_GPUGraphicsPipeline *s_pCustomPipe;
static SDL_GPUDevice *s_pCustomDev;

void PostFilterCustomShaderClose()
{
    if (s_pCustomDev) {
        if (s_pCustomPipe)
            SDL_ReleaseGPUGraphicsPipeline(s_pCustomDev, s_pCustomPipe);
        if (s_pCustomFrag)
            SDL_ReleaseGPUShader(s_pCustomDev, s_pCustomFrag);
    }
    s_pCustomPipe = 0;
    s_pCustomFrag = 0;
    s_pCustomDev = 0;
    s_szCustomShaderKey[0] = 0;
}

static SDL_GPUSampler *CreatePostSampler(SDL_GPUDevice *pDevice, SDL_GPUSamplerAddressMode Mode)
{
    SDL_GPUSamplerCreateInfo Info;
    GpuSamplerInfo(&Info, true, Mode);
    return SDL_CreateGPUSampler(pDevice, &Info);
}

static SDL_GPUTexture *CreatePostTexture(SDL_GPUDevice *pDevice, SDL_GPUTextureFormat Format, const SPostTextureInfoSDL *pInfo)
{
    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_2D;
    Info.format = Format;
    Info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | (pInfo->bTarget ? SDL_GPU_TEXTUREUSAGE_COLOR_TARGET : 0);
    Info.width = pInfo->lDivisor ? GpuView().lWidth / pInfo->lDivisor : pInfo->lWidth;
    Info.height = pInfo->lDivisor ? GpuView().lHeight / pInfo->lDivisor : pInfo->lHeight;
    Info.layer_count_or_depth = 1;
    Info.num_levels = 1;
    return SDL_CreateGPUTexture(pDevice, &Info);
}

static SDL_GPUBuffer *CreatePostBuffer(SDL_GPUDevice *pDevice, uint32 lSize)
{
    SDL_GPUBufferCreateInfo Info;
    SDL_zero(Info);
    Info.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
    Info.size = lSize;
    return SDL_CreateGPUBuffer(pDevice, &Info);
}

static SDL_GPUGraphicsPipeline *CreatePostPipeline(const SPostGpuSDL *pPost, SDL_GPUShader *pFragmentShader, const SPostBlendSDL *pBlend,
    SDL_GPUTextureFormat Format)
{
    SDL_GPUVertexAttribute Attributes[3];
    GpuVertexAttribute(&Attributes[0], 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(SPostVertexSDL, Position));
    GpuVertexAttribute(&Attributes[1], 1, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(SPostVertexSDL, UV));
    GpuVertexAttribute(&Attributes[2], 2, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(SPostVertexSDL, Color));
    SDL_GPUColorTargetDescription Target;
    SDL_zero(Target);
    Target.format = Format;
    Target.blend_state.enable_color_write_mask = true;
    Target.blend_state.color_write_mask = pBlend->lWriteMask;
    Target.blend_state.enable_blend = pBlend->bBlend;
    Target.blend_state.src_color_blendfactor = pBlend->Source;
    Target.blend_state.dst_color_blendfactor = pBlend->Dest;
    Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
    Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    SDL_GPUGraphicsPipelineCreateInfo Info;
    SDL_zero(Info);
    Info.vertex_shader = pPost->pVertexShader;
    Info.fragment_shader = pFragmentShader;
    SDL_GPUVertexBufferDescription Buffer;
    GpuSetVertexInput(&Info, &Buffer, sizeof(SPostVertexSDL), Attributes, SDL_arraysize(Attributes));
    Info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    Info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    Info.target_info.color_target_descriptions = &Target;
    Info.target_info.num_color_targets = 1;
    return GpuCreateGraphicsPipeline(pPost->pGpu->pDevice, &Info);
}

static void SetPostVertex(SPostVertexSDL *pVertex, float fX, float fY, float fU, float fV, const uint8 *pColor)
{
    pVertex->Position[0] = fX;
    pVertex->Position[1] = fY;
    pVertex->UV[0] = fU;
    pVertex->UV[1] = fV;
    SDL_memcpy(pVertex->Color, pColor, sizeof(pVertex->Color));
}

static bool UploadQuad(SPostGpuSDL *pPost)
{
    SDL_GPUDevice *pDevice = pPost->pGpu->pDevice;
    const uint8 White[4] = { GS_WHITE, GS_WHITE, GS_WHITE, GS_WHITE };
    SPostVertexSDL *pMapped = static_cast<SPostVertexSDL *>(SDL_MapGPUTransferBuffer(pDevice, pPost->pTransfer, false));
    if (!pMapped)
        return false;
    for (uint32 i = 0; i != POST_QUAD_VERTICES; i++)
        SetPostVertex(&pMapped[i], s_aQuadCorners[i][0], s_aQuadCorners[i][1], s_aQuadCorners[i][0], s_aQuadCorners[i][1], White);
    SDL_UnmapGPUTransferBuffer(pDevice, pPost->pTransfer);
    SDL_GPUCommandBuffer *pCommands = SDL_AcquireGPUCommandBuffer(pDevice);
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCommands);
    SDL_GPUTransferBufferLocation Source;
    SDL_zero(Source);
    Source.transfer_buffer = pPost->pTransfer;
    SDL_GPUBufferRegion Destination;
    SDL_zero(Destination);
    Destination.buffer = pPost->pQuadBuffer;
    Destination.size = POST_QUAD_VERTICES * sizeof(SPostVertexSDL);
    SDL_UploadToGPUBuffer(pCopy, &Source, &Destination, false);
    SDL_EndGPUCopyPass(pCopy);
    return SDL_SubmitGPUCommandBuffer(pCommands);
}

static uint32 PostTransferSize()
{
    return POST_MAX_VERTICES * sizeof(SPostVertexSDL) + POST_LUT_ROWS * POST_PALETTE_SIZE * sizeof(uint32) +
        POST_NOISE_SIZE * POST_NOISE_SIZE * sizeof(uint32);
}

static void PostGpuClose(SPostGpuSDL *pPost)
{
    if (!pPost->pGpu || !pPost->pGpu->pDevice)
        return;
    SDL_GPUDevice *pDevice = pPost->pGpu->pDevice;
    for (uint32 i = 0; i != POST_BLEND_COUNT; i++) {
        if (pPost->apPipelines[i])
            SDL_ReleaseGPUGraphicsPipeline(pDevice, pPost->apPipelines[i]);
        if (pPost->apFloatPipelines[i])
            SDL_ReleaseGPUGraphicsPipeline(pDevice, pPost->apFloatPipelines[i]);
    }
    for (uint32 i = 0; i != POST_TEXTURE_COUNT; i++) {
        if (pPost->apTextures[i])
            SDL_ReleaseGPUTexture(pDevice, pPost->apTextures[i]);
    }
    if (pPost->pVertexShader)
        SDL_ReleaseGPUShader(pDevice, pPost->pVertexShader);
    if (pPost->pFragmentShader)
        SDL_ReleaseGPUShader(pDevice, pPost->pFragmentShader);
    if (pPost->pClampSampler)
        SDL_ReleaseGPUSampler(pDevice, pPost->pClampSampler);
    if (pPost->pRepeatSampler)
        SDL_ReleaseGPUSampler(pDevice, pPost->pRepeatSampler);
    if (pPost->pQuadBuffer)
        SDL_ReleaseGPUBuffer(pDevice, pPost->pQuadBuffer);
    if (pPost->pVertexBuffer)
        SDL_ReleaseGPUBuffer(pDevice, pPost->pVertexBuffer);
    if (pPost->pTransfer)
        SDL_ReleaseGPUTransferBuffer(pDevice, pPost->pTransfer);
    SDL_free(pPost->pVertices);
    SDL_zerop(pPost);
}

// The picture-sized textures (those with a divisor) follow the picture's size.
// A size whose textures could not all be created turns the filters off until
// the picture changes size again.
static bool PostViewReady(const SPostGpuSDL *pPost)
{
    for (uint32 i = 0; i != POST_TEXTURE_COUNT; i++) {
        if (s_aPostTextures[i].lDivisor && !pPost->apTextures[i])
            return false;
    }
    return true;
}

static bool PostViewTextures(SPostGpuSDL *pPost)
{
    SDL_GPUDevice *pDevice = pPost->pGpu->pDevice;
    const SDL_GPUTextureFormat FloatFormat = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
    bool bReady = true;
    for (uint32 i = 0; i != POST_TEXTURE_COUNT; i++) {
        if (!s_aPostTextures[i].lDivisor)
            continue;
        if (pPost->apTextures[i])
            SDL_ReleaseGPUTexture(pDevice, pPost->apTextures[i]);
        const bool bFloat = pPost->bFloatBlur && (i == POST_TEXTURE_HALF || i == POST_TEXTURE_SCRATCH);
        pPost->apTextures[i] = CreatePostTexture(pDevice, bFloat ? FloatFormat : pPost->pGpu->ColorFormat, &s_aPostTextures[i]);
        bReady = bReady && pPost->apTextures[i];
    }
    pPost->lViewWidth = GpuView().lWidth;
    pPost->lViewHeight = GpuView().lHeight;
    return bReady;
}

static bool PostGpuOpen(SPostGpuSDL *pPost, SGpuSDL *pGpu)
{
    if (pPost->bOpen && pPost->lViewWidth == GpuView().lWidth && pPost->lViewHeight == GpuView().lHeight)
        return PostViewReady(pPost);
    if (pPost->bOpen)
        return PostViewTextures(pPost);
    if (pPost->bFailed)
        return false;
    pPost->bFailed = true;
    const SShaderBlobSDL *pBlob = ShaderBlobSDL("postfilter");
    if (!pGpu || !pGpu->pDevice || !pBlob)
        return false;
    pPost->pGpu = pGpu;
    // Viewport keeps what SetViewport gave it: ZOldViewSDL::CreatePostfilter
    // seeds it from the view, which defaults to the whole picture.
    SDL_GPUDevice *pDevice = pGpu->pDevice;
    pPost->pVertexShader = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_VERTEX);
    pPost->pFragmentShader = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_FRAGMENT);
    bool bReady = pPost->pVertexShader && pPost->pFragmentShader;
    const SDL_GPUTextureFormat FloatFormat = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
    pPost->bFloatBlur = Settings().bHdrBloom &&
        SDL_GPUTextureSupportsFormat(pDevice, FloatFormat, SDL_GPU_TEXTURETYPE_2D,
            SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET);
    for (uint32 i = 0; bReady && i != POST_BLEND_COUNT; i++) {
        pPost->apPipelines[i] = CreatePostPipeline(pPost, pPost->pFragmentShader, &s_aPostBlends[i], pGpu->ColorFormat);
        bReady = pPost->apPipelines[i] != 0;
        if (bReady && pPost->bFloatBlur) {
            pPost->apFloatPipelines[i] = CreatePostPipeline(pPost, pPost->pFragmentShader, &s_aPostBlends[i], FloatFormat);
            bReady = pPost->apFloatPipelines[i] != 0;
        }
    }
    for (uint32 i = 0; bReady && i != POST_TEXTURE_COUNT; i++) {
        if (!s_aPostTextures[i].lDivisor) {
            pPost->apTextures[i] = CreatePostTexture(pDevice, pGpu->ColorFormat, &s_aPostTextures[i]);
            bReady = pPost->apTextures[i] != 0;
        }
    }
    bReady = bReady && PostViewTextures(pPost);
    pPost->pClampSampler = CreatePostSampler(pDevice, SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE);
    pPost->pRepeatSampler = CreatePostSampler(pDevice, SDL_GPU_SAMPLERADDRESSMODE_REPEAT);
    pPost->pQuadBuffer = CreatePostBuffer(pDevice, POST_QUAD_VERTICES * sizeof(SPostVertexSDL));
    pPost->pVertexBuffer = CreatePostBuffer(pDevice, POST_MAX_VERTICES * sizeof(SPostVertexSDL));
    SDL_GPUTransferBufferCreateInfo TransferInfo;
    SDL_zero(TransferInfo);
    TransferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    TransferInfo.size = PostTransferSize();
    pPost->pTransfer = SDL_CreateGPUTransferBuffer(pDevice, &TransferInfo);
    pPost->pVertices = static_cast<SPostVertexSDL *>(SDL_malloc(POST_MAX_VERTICES * sizeof(SPostVertexSDL)));
    bReady = bReady && pPost->pClampSampler && pPost->pRepeatSampler && pPost->pQuadBuffer && pPost->pVertexBuffer && pPost->pTransfer &&
        pPost->pVertices && UploadQuad(pPost);
    if (!bReady) {
        SDL_Log("post filter: %s", SDL_GetError());
        PostGpuClose(pPost);
        pPost->bFailed = true;
        return false;
    }
    pPost->bFailed = false;
    pPost->bOpen = true;
    return true;
}

static void PostPassInit(SPostPassSDL *pPass, const SPostGpuSDL *pPost, SDL_GPUTexture *pTarget, uint32 lBlend, uint32 lMode, SDL_GPUTexture *pSource)
{
    SDL_zerop(pPass);
    pPass->pTarget = pTarget;
    pPass->lBlend = lBlend;
    pPass->apSources[0] = pSource;
    pPass->pVertices = pPost->pQuadBuffer;
    pPass->Range.lCount = POST_QUAD_VERTICES;
    pPass->Uniforms.Pass[0] = static_cast<float>(lMode);
    for (uint32 i = 0; i != 4; i++)
        pPass->Uniforms.Tint[i] = 1.0f;
}

void ZPostFilterSDL::SetViewport(uint32 x, uint32 y, uint32 w, uint32 h)
{
    m_Gpu.Viewport[0] = x;
    m_Gpu.Viewport[1] = y;
    m_Gpu.Viewport[2] = x + w;
    m_Gpu.Viewport[3] = y + h;
}

static void PostRun(const SPostGpuSDL *pPost, SDL_GPUCommandBuffer *pCommands, const SPostPassSDL *pPass)
{
    if (!pPass->Range.lCount)
        return;
    SDL_GPUColorTargetInfo Color;
    SDL_zero(Color);
    Color.texture = pPass->pTarget;
    Color.load_op = SDL_GPU_LOADOP_LOAD;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass *pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
    if (!pRenderPass) {
        SDL_Log("post pass: %s", SDL_GetError());
        return;
    }
    // The PS2 clips the effect with the GS scissor set from the view viewport.
    // Without it a secondary view's pass paints the whole picture.
    if (pPass->pTarget == pPost->pGpu->pColorTarget) {
        SDL_Rect Scissor;
        GpuScissorRect(static_cast<int32>(pPost->Viewport[0]), static_cast<int32>(pPost->Viewport[1]), static_cast<int32>(pPost->Viewport[2]),
            static_cast<int32>(pPost->Viewport[3]), true, &Scissor);
        if (Scissor.w > 0 && Scissor.h > 0)
            SDL_SetGPUScissor(pRenderPass, &Scissor);
    }
    bool bFloatTarget = pPost->bFloatBlur && (pPass->pTarget == pPost->apTextures[POST_TEXTURE_HALF] || pPass->pTarget == pPost->apTextures[POST_TEXTURE_SCRATCH]);
    SDL_BindGPUGraphicsPipeline(pRenderPass, bFloatTarget ? pPost->apFloatPipelines[pPass->lBlend] : pPost->apPipelines[pPass->lBlend]);
    SDL_FColor Constant;
    Constant.r = pPass->fConstant;
    Constant.g = pPass->fConstant;
    Constant.b = pPass->fConstant;
    Constant.a = pPass->fConstant;
    SDL_SetGPUBlendConstants(pRenderPass, Constant);
    SDL_PushGPUFragmentUniformData(pCommands, 0, &pPass->Uniforms, sizeof(pPass->Uniforms));
    SDL_GPUTextureSamplerBinding Samplers[POST_SAMPLERS];
    for (uint32 i = 0; i != POST_SOURCES; i++) {
        Samplers[i].texture = pPass->apSources[i] ? pPass->apSources[i] : pPost->apTextures[POST_TEXTURE_LUT];
        Samplers[i].sampler = pPass->bRepeat ? pPost->pRepeatSampler : pPost->pClampSampler;
    }
    Samplers[POST_SOURCES].texture = pPost->apTextures[POST_TEXTURE_LUT];
    Samplers[POST_SOURCES].sampler = pPost->pClampSampler;
    SDL_BindGPUFragmentSamplers(pRenderPass, 0, Samplers, POST_SAMPLERS);
    SDL_GPUBufferBinding Vertices;
    Vertices.buffer = pPass->pVertices;
    Vertices.offset = 0;
    SDL_BindGPUVertexBuffers(pRenderPass, 0, &Vertices, 1);
    SDL_DrawGPUPrimitives(pRenderPass, pPass->Range.lCount, 1, pPass->Range.lFirst, 0);
    SDL_EndGPURenderPass(pRenderPass);
}

static void PostCopy(const SPostGpuSDL *pPost, SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pTarget, SDL_GPUTexture *pSource, uint32 lBlend)
{
    SPostPassSDL Pass;
    PostPassInit(&Pass, pPost, pTarget, lBlend, POST_MODE_COPY, pSource);
    PostRun(pPost, pCommands, &Pass);
}

static void PostCurves(const SPostGpuSDL *pPost, SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pTarget, SDL_GPUTexture *pSource, uint32 lPalette,
    uint32 lBlend)
{
    SPostPassSDL Pass;
    PostPassInit(&Pass, pPost, pTarget, lBlend, POST_MODE_CURVES, pSource);
    Pass.Uniforms.Pass[1] = static_cast<float>(lPalette * POST_CHANNELS);
    PostRun(pPost, pCommands, &Pass);
}

static void PostCurvesOrCopy(const SPostGpuSDL *pPost, SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pTarget, SDL_GPUTexture *pSource,
    uint32 lPalette, bool bCurves)
{
    if (bCurves)
        PostCurves(pPost, pCommands, pTarget, pSource, lPalette, POST_BLEND_REPLACE);
    else
        PostCopy(pPost, pCommands, pTarget, pSource, POST_BLEND_REPLACE);
}

static float BlurSigma(float fAmount)
{
    if (fAmount <= BLUR_SMALL_LIMIT)
        return SDL_sqrtf(BLUR_SMALL_VARIANCE * fAmount / BLUR_LEVEL_START);
    float fLevel = (fAmount - BLUR_LEVEL_START) / BLUR_LEVEL_START + 1.0f;
    return SDL_sqrtf(BLUR_PYRAMID_VARIANCE * (SDL_powf(4.0f, fLevel) - 1.0f));
}

static uint32 BlurGainPasses(float fAmount)
{
    if (fAmount == 0.0f)
        return 1;
    if (fAmount <= BLUR_SMALL_LIMIT)
        return 2;
    float fLevel = SDL_max(fAmount - BLUR_LEVEL_START, 0.0f) / BLUR_LEVEL_START + 1.0f;
    uint32 lLevel = static_cast<uint32>(fLevel);
    if (fLevel != static_cast<float>(lLevel))
        lLevel++;
    return lLevel * 2;
}

static void PostBlur(const SPostGpuSDL *pPost, SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pTexture, float fAmount, float fGain)
{
    fAmount = SDL_clamp(fAmount, 0.0f, 1.0f);
    if (fAmount == 0.0f && SDL_fabsf(1.0f - fGain) < POST_EPSILON)
        return;
    int32 lAlpha = SDL_clamp(static_cast<int32>(fGain * GS_ONE), 0, BYTE_MAX);
    float fTint = SDL_powf(static_cast<float>(lAlpha) / GS_ONE, static_cast<float>(BlurGainPasses(fAmount)));
    // The PS2 blurs its 256 x 224 half picture; the half textures here have the
    // target's half size. Sampling them a PS2 texel apart skipped texels and
    // left a fine grid over the blur (M13's funeral at 1024 x 768: every other
    // column), so the taps step one texture texel, or wider only where the
    // tap count runs out.
    float fTexelsX = static_cast<float>(SDL_max(GpuView().lWidth / 2, 1u)) / HALF_WIDTH;
    float fTexelsY = static_cast<float>(SDL_max(GpuView().lHeight / 2, 1u)) / HALF_HEIGHT;
    float fSigma = BlurSigma(fAmount);
    SDL_GPUTexture *pScratch = pPost->apTextures[POST_TEXTURE_SCRATCH];
    SPostPassSDL Pass;
    PostPassInit(&Pass, pPost, pScratch, POST_BLEND_REPLACE, POST_MODE_BLUR, pTexture);
    for (uint32 i = 0; i != 3; i++)
        Pass.Uniforms.Tint[i] = fTint;
    for (uint32 lAxis = 0; lAxis != 2; lAxis++) {
        float fTexels = lAxis ? fTexelsY : fTexelsX;
        float fSize = lAxis ? HALF_HEIGHT : HALF_WIDTH;
        float fSpan = fSigma * fTexels * BLUR_TAPS_PER_SIGMA;
        uint32 lTaps = SDL_min(static_cast<uint32>(SDL_ceilf(fSpan)), static_cast<uint32>(BLUR_MAX_TAPS));
        float fStep = SDL_max(fSpan / BLUR_MAX_TAPS, 1.0f);
        Pass.Uniforms.Pass[3] = SDL_max(fSigma * fTexels / fStep, POST_EPSILON);
        if (Pass.Uniforms.Pass[3] < BLUR_MIN_SIGMA)
            lTaps = 0;
        Pass.Uniforms.Pass[2] = static_cast<float>(lTaps);
        Pass.Uniforms.Step[0] = lAxis ? 0.0f : fStep / (fTexels * fSize);
        Pass.Uniforms.Step[1] = lAxis ? fStep / (fTexels * fSize) : 0.0f;
        if (lAxis) {
            Pass.pTarget = pTexture;
            Pass.apSources[0] = pScratch;
            for (uint32 i = 0; i != 3; i++)
                Pass.Uniforms.Tint[i] = 1.0f;
        }
        PostRun(pPost, pCommands, &Pass);
    }
}

// The PC's blur (ZPostFilterWintelD3D: the entry 0x4aaa80, the level recursion
// 0x4aa910, the pass 0x4a6c40). Its blur textures are half the window's size
// (AllocateDeviceBuffers, 0x4a5bf0), and the amount is the record's times
// 3.7999. A pass draws the whole texture with four taps at (+-d, +-d) texels;
// a level of the amount doubles d. 0x4aa910(level, amount): an amount up to 1
// is one pass of d = amount * 2^level into a third texture, copied back;
// above it a = amount - 1 makes a pass of d = min(a, 1) * 2^(level + 1), the
// next level with a, and a pass of d = min(a, 1) * 2^(level + 2). The passes
// ping-pong between two textures and the result is the one the deepest level
// copied into (0x108), so with an odd number of levels the last pass is lost.
// Each tap weighs (bloom * b * 0.8 + 64) / 255, bloom being the bloom amount's
// amount * 128 - 64 for the bloom and 0 otherwise, b the pass's third
// argument (a on the way down, 1 on the way back).
enum {
    PC_BLUR_MAX_PASSES = 24,
    PC_BLUR_MAX_LEVEL = 6
};

static const float PC_BLUR_AMOUNT_SCALE = 3.7999f;
static const float PC_BLUR_BLOOM_WEIGHT = 0.8f;
static const float PC_BLUR_TAP_BASE = 64.0f;

struct SPcBlurPassSDL {
    float fOffset;
    float fWeight;
};

struct SPcBlurTextureSDL {
    SPcBlurPassSDL aPasses[PC_BLUR_MAX_PASSES];
    uint32 lCount;
};

struct SPcBlurStateSDL {
    SPcBlurTextureSDL aTextures[3];
    int32 lTarget;
    int32 lResult;
    int32 lBloom;
};

static void PcBlurPass(SPcBlurStateSDL *pState, int32 lLevel, float fAmount, float fB)
{
    if (lLevel > PC_BLUR_MAX_LEVEL)
        return;
    fAmount = SDL_clamp(fAmount, 0.0f, 1.0f);
    fB = SDL_clamp(fB, 0.0f, 1.0f);
    int32 lShift = lLevel + 1;
    if (pState->lTarget == 2) {
        lShift = lLevel;
    } else {
        pState->lTarget = (lLevel - 1) & 1;
    }
    const SPcBlurTextureSDL *pSource = &pState->aTextures[lLevel & 1];
    SPcBlurTextureSDL Result = *pSource;
    if (Result.lCount != PC_BLUR_MAX_PASSES) {
        SPcBlurPassSDL *pPass = &Result.aPasses[Result.lCount++];
        pPass->fOffset = fAmount * static_cast<float>(1 << lShift);
        // The weight goes to the vertex colour as a whole byte (_ftol).
        pPass->fWeight = static_cast<float>(static_cast<int32>(static_cast<float>(pState->lBloom) * fB * PC_BLUR_BLOOM_WEIGHT + PC_BLUR_TAP_BASE)) / 255.0f;
    }
    pState->aTextures[pState->lTarget] = Result;
}

static void PcBlurLevel(SPcBlurStateSDL *pState, int32 lLevel, float fAmount)
{
    if (fAmount < 0.0f)
        return;
    if (fAmount <= 1.0f) {
        pState->lTarget = 2;
        PcBlurPass(pState, lLevel, fAmount, fAmount);
        pState->lTarget = lLevel & 1;
        pState->aTextures[lLevel & 1] = pState->aTextures[2];
        pState->lResult = lLevel & 1;
        return;
    }
    float fRest = fAmount - 1.0f;
    PcBlurPass(pState, lLevel, fRest, fRest);
    PcBlurLevel(pState, lLevel + 1, fRest);
    PcBlurPass(pState, lLevel + 1, fRest, 1.0f);
}

static void PostBlurPc(const SPostGpuSDL *pPost, SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pTexture, float fAmount, int32 lBloom,
    float fScale)
{
    SPcBlurStateSDL State;
    SDL_zero(State);
    State.lBloom = lBloom;
    PcBlurLevel(&State, 0, fAmount * PC_BLUR_AMOUNT_SCALE);
    const SPcBlurTextureSDL *pChain = &State.aTextures[State.lResult];
    float fWidth = static_cast<float>(SDL_max(GpuView().lWidth / 2, 1u));
    float fHeight = static_cast<float>(SDL_max(GpuView().lHeight / 2, 1u));
    SDL_GPUTexture *pScratch = pPost->apTextures[POST_TEXTURE_SCRATCH];
    SDL_GPUTexture *pSource = pTexture;
    for (uint32 i = 0; i != pChain->lCount; i++) {
        SDL_GPUTexture *pTarget = pSource == pTexture ? pScratch : pTexture;
        SPostPassSDL Pass;
        PostPassInit(&Pass, pPost, pTarget, POST_BLEND_REPLACE, POST_MODE_BLUR_PC, pSource);
        Pass.Uniforms.Step[0] = pChain->aPasses[i].fOffset * fScale / fWidth;
        Pass.Uniforms.Step[1] = pChain->aPasses[i].fOffset * fScale / fHeight;
        Pass.Uniforms.Step[2] = pChain->aPasses[i].fWeight;
        PostRun(pPost, pCommands, &Pass);
        pSource = pTarget;
    }
    if (pSource != pTexture)
        PostCopy(pPost, pCommands, pTexture, pSource, POST_BLEND_REPLACE);
}

// The PC's or the PS2's blur. lBloom is the PC's bloom byte (0 but for the
// bloom); fGain the PS2's.
static void PostBlurAny(const SPostGpuSDL *pPost, SDL_GPUCommandBuffer *pCommands, const SPostFrameSDL *pFrame, SDL_GPUTexture *pTexture,
    float fAmount, float fGain, int32 lBloom)
{
    if (pFrame->bPcBlur)
        PostBlurPc(pPost, pCommands, pTexture, fAmount, lBloom, pFrame->fPcBlurScale);
    else
        PostBlur(pPost, pCommands, pTexture, fAmount, fGain);
}

static void UploadFrame(const SPostGpuSDL *pPost, SDL_GPUCommandBuffer *pCommands, const SPostFrameSDL *pFrame)
{
    SDL_GPUDevice *pDevice = pPost->pGpu->pDevice;
    uint32 lLutBytes = sizeof(pFrame->Lut);
    uint32 lNoiseBytes = POST_NOISE_SIZE * POST_NOISE_SIZE * sizeof(uint32);
    uint32 lVertexBytes = pFrame->lNrVertices * sizeof(SPostVertexSDL);
    uint8 *pMapped = static_cast<uint8 *>(SDL_MapGPUTransferBuffer(pDevice, pPost->pTransfer, true));
    if (!pMapped)
        return;
    SDL_memcpy(pMapped, pFrame->Lut, lLutBytes);
    uint32 *pNoise = reinterpret_cast<uint32 *>(pMapped + lLutBytes);
    for (uint32 i = 0; i != POST_NOISE_SIZE * POST_NOISE_SIZE; i++)
        pNoise[i] = pFrame->NoiseTexture[i] * 0x01010101u;
    SDL_memcpy(pMapped + lLutBytes + lNoiseBytes, pPost->pVertices, lVertexBytes);
    SDL_UnmapGPUTransferBuffer(pDevice, pPost->pTransfer);
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCommands);
    SDL_GPUTextureTransferInfo Source;
    SDL_zero(Source);
    Source.transfer_buffer = pPost->pTransfer;
    SDL_GPUTextureRegion Region;
    SDL_zero(Region);
    Region.texture = pPost->apTextures[POST_TEXTURE_LUT];
    Region.w = POST_PALETTE_SIZE;
    Region.h = POST_LUT_ROWS;
    Region.d = 1;
    SDL_UploadToGPUTexture(pCopy, &Source, &Region, true);
    if (pFrame->bNoise) {
        Source.offset = lLutBytes;
        Region.texture = pPost->apTextures[POST_TEXTURE_NOISE];
        Region.w = POST_NOISE_SIZE;
        Region.h = POST_NOISE_SIZE;
        SDL_UploadToGPUTexture(pCopy, &Source, &Region, true);
    }
    if (lVertexBytes) {
        SDL_GPUTransferBufferLocation Location;
        SDL_zero(Location);
        Location.transfer_buffer = pPost->pTransfer;
        Location.offset = lLutBytes + lNoiseBytes;
        SDL_GPUBufferRegion Destination;
        SDL_zero(Destination);
        Destination.buffer = pPost->pVertexBuffer;
        Destination.size = lVertexBytes;
        SDL_UploadToGPUBuffer(pCopy, &Location, &Destination, true);
    }
    SDL_EndGPUCopyPass(pCopy);
}

static void RunBloom(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    ZPostFilterSDL *pFilter = static_cast<ZPostFilterSDL *>(pData);
    const SPostGpuSDL *pPost = &pFilter->m_Gpu;
    const SPostFrameSDL *pFrame = &pFilter->m_Frame;
    SDL_GPUTexture *pHalf = pPost->apTextures[POST_TEXTURE_HALF];
    PostCopy(pPost, pCommands, pHalf, pPost->apTextures[POST_TEXTURE_BLOOM], POST_BLEND_REPLACE);
    // OPENBLOOD_BLOOM_DEBUG=1 shows the bloom list's picture in place of the
    // frame, 2 the blurred picture that is added.
    static const char *s_pszBloomDebug = SDL_getenv("OPENBLOOD_BLOOM_DEBUG");
    if (s_pszBloomDebug && SDL_atoi(s_pszBloomDebug) == 1) {
        PostCopy(pPost, pCommands, pPost->pGpu->pColorTarget, pHalf, POST_BLEND_REPLACE);
        return;
    }
    // The PC's bloom byte (PC 0x4aab3f): amount * 128 - 64 as a signed char.
    int32 lBloom = static_cast<int8>(static_cast<int32>(pFrame->fBloomAmount * GS_ONE - PC_BLUR_TAP_BASE));
    PostBlurAny(pPost, pCommands, pFrame, pHalf, pFrame->fBloomBlur, pFrame->fBloomAmount * 2.0f, lBloom);
    PostCopy(pPost, pCommands, pPost->pGpu->pColorTarget, pHalf, s_pszBloomDebug ? POST_BLEND_REPLACE : POST_BLEND_ADD);
}

static void RunMain(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    ZPostFilterSDL *pFilter = static_cast<ZPostFilterSDL *>(pData);
    const SPostGpuSDL *pPost = &pFilter->m_Gpu;
    const SPostFrameSDL *pFrame = &pFilter->m_Frame;
    SDL_GPUTexture *const *ppTextures = pPost->apTextures;
    SDL_GPUTexture *pMain = pPost->pGpu->pColorTarget;
    UploadFrame(pPost, pCommands, pFrame);
    SPostPassSDL Pass;
    if (pFrame->bDepthKey) {
        PostPassInit(&Pass, pPost, pMain, POST_BLEND_REPLACE_ALPHA, POST_MODE_DEPTH_KEY, pPost->pGpu->pDepthTarget);
        Pass.Uniforms.Pass[1] = POST_LUT_DEPTH;
        PostRun(pPost, pCommands, &Pass);
    }
    bool bHalfMatchesMain = false;
    if (pFrame->bZBufBlend || pFrame->bLast)
        PostCopy(pPost, pCommands, ppTextures[POST_TEXTURE_HALF], pMain, POST_BLEND_REPLACE);
    if (pFrame->bZBufBlend) {
        PostCurvesOrCopy(pPost, pCommands, ppTextures[POST_TEXTURE_DEPTH_BLUR], ppTextures[POST_TEXTURE_HALF], 1, pFrame->bCurves[1]);
        PostBlurAny(pPost, pCommands, pFrame, ppTextures[POST_TEXTURE_DEPTH_BLUR], pFrame->fDepthBlur, 1.0f, 0);
    }
    if (pFrame->bCurves[0]) {
        PostCopy(pPost, pCommands, ppTextures[POST_TEXTURE_FRAME], pMain, POST_BLEND_REPLACE);
        PostCurves(pPost, pCommands, pMain, ppTextures[POST_TEXTURE_FRAME], 0, POST_BLEND_REPLACE_RGB);
    }
    if (pFrame->bZBufBlend) {
        PostPassInit(&Pass, pPost, pMain, POST_BLEND_DEST_ALPHA, POST_MODE_COPY, ppTextures[POST_TEXTURE_DEPTH_BLUR]);
        if (pFrame->Shimmer.lCount) {
            Pass.pVertices = pPost->pVertexBuffer;
            Pass.Range = pFrame->Shimmer;
        }
        PostRun(pPost, pCommands, &Pass);
        PostCopy(pPost, pCommands, ppTextures[POST_TEXTURE_HALF], pMain, POST_BLEND_REPLACE);
        bHalfMatchesMain = true;
    }
    if (pFrame->bLast) {
        if (pFrame->bLastValid) {
            PostCurvesOrCopy(pPost, pCommands, ppTextures[POST_TEXTURE_LAST_BLUR], ppTextures[POST_TEXTURE_LAST], 2, pFrame->bCurves[2]);
            PostBlurAny(pPost, pCommands, pFrame, ppTextures[POST_TEXTURE_LAST_BLUR], pFrame->fLastBlur, 1.0f, 0);
            PostPassInit(&Pass, pPost, pMain, POST_BLEND_CONSTANT, POST_MODE_COPY, ppTextures[POST_TEXTURE_LAST_BLUR]);
            for (uint32 i = 0; i != 3; i++)
                Pass.Uniforms.Tint[i] = static_cast<float>(pFrame->lLastFrameAlpha) / GS_ONE;
            Pass.fConstant = SDL_clamp(static_cast<float>(pFrame->lDrawFrameAlpha) / GS_ONE, 0.0f, 1.0f);
            PostRun(pPost, pCommands, &Pass);
        }
        PostPassInit(&Pass, pPost, ppTextures[POST_TEXTURE_LAST], POST_BLEND_REPLACE, POST_MODE_COPY, pMain);
        if (pFrame->bRotateLast) {
            Pass.pVertices = pPost->pVertexBuffer;
            Pass.Range = pFrame->Rotate;
        }
        PostRun(pPost, pCommands, &Pass);
    }
    if (pFrame->bFinish) {
        if (!bHalfMatchesMain)
            PostCopy(pPost, pCommands, ppTextures[POST_TEXTURE_HALF], pMain, POST_BLEND_REPLACE);
        PostPassInit(&Pass, pPost, ppTextures[POST_TEXTURE_KEY], POST_BLEND_REPLACE, POST_MODE_LUMA_KEY, ppTextures[POST_TEXTURE_HALF]);
        Pass.Uniforms.Pass[1] = POST_LUT_BLUR;
        Pass.Uniforms.Pass[2] = pFrame->bPcFinish ? 1.0f : 0.0f;
        PostRun(pPost, pCommands, &Pass);
        PostBlurAny(pPost, pCommands, pFrame, ppTextures[POST_TEXTURE_KEY], pFrame->fFinishBlur, 1.0f, 0);
        PostCurves(pPost, pCommands, ppTextures[POST_TEXTURE_CURVED], ppTextures[POST_TEXTURE_HALF], 3, POST_BLEND_REPLACE);
        PostCopy(pPost, pCommands, ppTextures[POST_TEXTURE_FRAME], pMain, POST_BLEND_REPLACE);
        PostPassInit(&Pass, pPost, pMain, POST_BLEND_REPLACE_RGB, POST_MODE_FINISH, ppTextures[POST_TEXTURE_FRAME]);
        Pass.apSources[1] = ppTextures[POST_TEXTURE_CURVED];
        Pass.apSources[2] = ppTextures[POST_TEXTURE_KEY];
        Pass.Uniforms.Pass[2] = pFrame->bPcFinish ? 1.0f : 0.0f;
        PostRun(pPost, pCommands, &Pass);
    }
    if (pFrame->bNoise) {
        PostPassInit(&Pass, pPost, pMain, POST_BLEND_SOURCE_ALPHA, POST_MODE_NOISE, ppTextures[POST_TEXTURE_NOISE]);
        Pass.bRepeat = true;
        Pass.pVertices = pPost->pVertexBuffer;
        Pass.Range = pFrame->Noise;
        PostRun(pPost, pCommands, &Pass);
    }
    // Optional custom mod-supplied SPIR-V / MSL post-process fragment shader (#7).
    SModShaderConfig ShaderCfg;
    if (PortModGetShader(&ShaderCfg) && ShaderCfg.bCustom && (ShaderCfg.szSpvPath[0] || ShaderCfg.szMslPath[0])) {
        char szKey[384];
        SDL_snprintf(szKey, sizeof(szKey), "%s|%s", ShaderCfg.szSpvPath, ShaderCfg.szMslPath);
        if (s_pCustomDev != pPost->pGpu->pDevice || SDL_strcmp(szKey, s_szCustomShaderKey) != 0) {
            PostFilterCustomShaderClose();
            s_pCustomDev = pPost->pGpu->pDevice;
            SDL_strlcpy(s_szCustomShaderKey, szKey, sizeof(s_szCustomShaderKey));
            // SPIR-V on Vulkan, MSL on Metal; Direct3D 12 has no custom shader.
            const SDL_GPUShaderFormat Formats = SDL_GetGPUShaderFormats(s_pCustomDev);
            const bool bSpirv = (Formats & SDL_GPU_SHADERFORMAT_SPIRV) != 0;
            const char *pszPath = "";
            if (bSpirv)
                pszPath = ShaderCfg.szSpvPath;
            else if (Formats & SDL_GPU_SHADERFORMAT_MSL)
                pszPath = ShaderCfg.szMslPath;
            size_t lSize = 0;
            void *pCode = pszPath[0] ? ModVfsReadFile(pszPath, &lSize) : 0;
            if (pCode && lSize > 0) {
                SDL_GPUShaderCreateInfo SInfo;
                SDL_zero(SInfo);
                SInfo.code = static_cast<const Uint8 *>(pCode);
                SInfo.code_size = lSize;
                SInfo.entrypoint = "PSMain";
                SInfo.format = bSpirv ? SDL_GPU_SHADERFORMAT_SPIRV : SDL_GPU_SHADERFORMAT_MSL;
                SInfo.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
                SInfo.num_samplers = POST_SAMPLERS;
                SInfo.num_uniform_buffers = 1;
                s_pCustomFrag = SDL_CreateGPUShader(s_pCustomDev, &SInfo);
                // The post filter's own vertex stage and layout, writing RGB.
                if (s_pCustomFrag)
                    s_pCustomPipe = CreatePostPipeline(pPost, s_pCustomFrag, &s_aPostBlends[POST_BLEND_REPLACE_RGB], pPost->pGpu->ColorFormat);
            }
            SDL_free(pCode);
        }
        if (s_pCustomPipe) {
            PostCopy(pPost, pCommands, ppTextures[POST_TEXTURE_FRAME], pMain, POST_BLEND_REPLACE);
            SDL_GPUColorTargetInfo Color;
            SDL_zero(Color);
            Color.texture = pMain;
            Color.load_op = SDL_GPU_LOADOP_LOAD;
            Color.store_op = SDL_GPU_STOREOP_STORE;
            SDL_GPURenderPass *pRp = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
            if (pRp) {
                SDL_BindGPUGraphicsPipeline(pRp, s_pCustomPipe);
                SPostUniformsSDL Uni;
                SDL_zero(Uni);
                for (int k = 0; k < 4; k++)
                    Uni.Tint[k] = ShaderCfg.afParams[k];
                SDL_PushGPUFragmentUniformData(pCommands, 0, &Uni, sizeof(Uni));
                SDL_GPUTextureSamplerBinding aBind[POST_SAMPLERS];
                aBind[0].texture = ppTextures[POST_TEXTURE_FRAME];
                aBind[0].sampler = pPost->pClampSampler;
                // The depth target is a sampler only where the device has a
                // sampleable depth format (GpuOpen's bDepthSampler).
                aBind[1].texture = pPost->pGpu->bDepthSampler ? pPost->pGpu->pDepthTarget : ppTextures[POST_TEXTURE_FRAME];
                aBind[1].sampler = pPost->pClampSampler;
                aBind[2].texture = ppTextures[POST_TEXTURE_NOISE];
                aBind[2].sampler = pPost->pRepeatSampler;
                aBind[3].texture = ppTextures[POST_TEXTURE_LUT];
                aBind[3].sampler = pPost->pClampSampler;
                SDL_BindGPUFragmentSamplers(pRp, 0, aBind, POST_SAMPLERS);
                SDL_GPUBufferBinding VbBind = { pPost->pQuadBuffer, 0 };
                SDL_BindGPUVertexBuffers(pRp, 0, &VbBind, 1);
                SDL_DrawGPUPrimitives(pRp, POST_QUAD_VERTICES, 1, 0, 0);
                SDL_EndGPURenderPass(pRp);
            }
        }
    }
}

static uint32 VuRandomInit(uint32 lSeed)
{
    return VU_RANDOM_ONE | (lSeed & VU_RANDOM_MANTISSA);
}

static uint32 VuRandomNext(uint32 lRandom)
{
    uint32 lFeedback = ((lRandom >> 4) ^ (lRandom >> 22)) & 1;
    return VU_RANDOM_ONE | (((lRandom << 1) ^ lFeedback) & VU_RANDOM_MANTISSA);
}

static uint32 VuRandomXor(uint32 lRandom, uint32 lValue)
{
    return VU_RANDOM_ONE | ((lRandom ^ lValue) & VU_RANDOM_MANTISSA);
}

static float VuRandomFloat(uint32 lRandom)
{
    float fValue;
    SDL_memcpy(&fValue, &lRandom, sizeof(fValue));
    return fValue;
}

static uint32 FloatBits(float fValue)
{
    uint32 lBits;
    SDL_memcpy(&lBits, &fValue, sizeof(lBits));
    return lBits;
}

static bool IsNullAngle(float fAngle)
{
    if (fAngle < POST_EPSILON)
        return true;
    return fAngle > BLEND_ANGLE_MAX;
}

static uint8 ClampByte(int32 lValue)
{
    return static_cast<uint8>(SDL_clamp(lValue, 0, BYTE_MAX));
}

static void CalcBlurPalette(uint32 *pPalette, float fNyA, float fInvSelect, float fInvBlend, float fSelect)
{
    for (uint32 i = 0; i != POST_PALETTE_SIZE; i++) {
        float fValue = (fNyA + static_cast<float>(i)) * fInvBlend;
        uint32 lValue = 0;
        if (fValue > 0.0f) {
            int32 lLevel = static_cast<int32>(fValue * fInvSelect + fSelect * 255.0f);
            lValue = lLevel < static_cast<int32>(BLUR_PALETTE_LIMIT) ? static_cast<uint32>(lLevel) & BYTE_MAX : BYTE_MAX;
        }
        pPalette[i] = lValue * 0x01010101u;
    }
}

static void DrawSortList(ZOldViewSDL *pView, ZOldDrawSortListBase *pSortList)
{
    pView->BeginDraw(pSortList);
    while (pView->Draw()) {
    }
    pView->EndDraw();
}

static void AddScreenQuad(SDrawListSDL *pList, const uint32 *pViewport, uint8 lDepthTest, bool bDepthWrite, uint8 lColorMask, float fDepth, uint8 lAlpha)
{
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    GpuScreenToClip(Vertex.ObjectToClip, 0.0f, 0.0f);
    SFragmentUniformsSDL Fragment;
    SDL_zero(Fragment);
    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    SDrawStateSDL State;
    DrawStateOpaque(&State);
    State.lDepthTest = lDepthTest;
    State.bDepthWrite = bDepthWrite;
    State.lColorMask = lColorMask;
    DrawListSetScissor(pList, pViewport[0], pViewport[1], pViewport[2], pViewport[3]);
    SDrawVertexSDL *pVertices = DrawListAddVertices(pList, &State, 0, DRAW_SAMPLER_POINT_CLAMP, lUniforms, 0, POST_QUAD_VERTICES);
    if (!pVertices)
        return;
    // The view's viewport in screen pixels; a full-width one covers the
    // widescreen picture.
    float fLeft = static_cast<float>(pViewport[0]);
    float fRight = static_cast<float>(pViewport[2]);
    GpuWidenScreenEdges(&fLeft, &fRight);
    float fWidth = fRight - fLeft;
    float fHeight = static_cast<float>(pViewport[3] - pViewport[1]);
    for (uint32 i = 0; i != POST_QUAD_VERTICES; i++) {
        SDL_zerop(&pVertices[i]);
        pVertices[i].Position[0] = fLeft + s_aQuadCorners[i][0] * fWidth;
        pVertices[i].Position[1] = static_cast<float>(pViewport[1]) + s_aQuadCorners[i][1] * fHeight;
        pVertices[i].Position[2] = fDepth;
        pVertices[i].Position[3] = 1.0f;
        pVertices[i].Color[3] = lAlpha;
    }
}

ZPostFilterSDL::ZPostFilterSDL()
{
    m_fRandOffset = 0.0f;
    m_iRandIndex = 0;
    m_iLastRandIndex = -1;
    m_fShimmerTime = 0.0f;
    m_lNoiseSeed = NOISE_SEED;
    m_lNoiseRand = NOISE_RAND_SEED;
    m_bLastFrameOk = false;
    m_bZBufBlendEnabled = false;
    m_pList = 0;
    SDL_zero(m_Gpu);
    SDL_zero(m_Frame);
    SDL_zero(m_pShimmerRandsDest);
    for (uint32 i = 0; i != POST_SHIMMER_RANDS; i++)
        m_pShimmerRands[i] = static_cast<float>(SDL_rand_bits() >> 1) * 2.0f / 2147483648.0f - 1.0f + SHIMMER_CENTER;
}

ZPostFilterSDL::~ZPostFilterSDL()
{
    if (m_pList)
        DrawListCancelPasses(m_pList, this);
    PostGpuClose(&m_Gpu);
}

void ZPostFilterSDL::Init()
{
    ZPostFilter::Init();
    for (uint32 b = 0; b != POST_PALETTE_COUNT; b++) {
        for (uint32 i = 0; i != POST_PALETTE_SIZE; i++) {
            m_RPalette[b][i] = i;
            m_GPalette[b][i] = i << 8;
            m_BPalette[b][i] = i << 16;
        }
    }
    for (uint32 i = 0; i != POST_PALETTE_SIZE; i++) {
        m_BlendAlphaRemap[i] = 0;
        m_ZPalette[i] = 0;
        m_BlurPalette[i] = i * 0x01010101u;
    }
    m_bLastFrameOk = false;
}

uint32 *ZPostFilterSDL::GetRedPalette(uint32 lIndex)
{
    return m_RPalette[lIndex];
}

uint32 *ZPostFilterSDL::GetGreenPalette(uint32 lIndex)
{
    return m_GPalette[lIndex];
}

uint32 *ZPostFilterSDL::GetBluePalette(uint32 lIndex)
{
    return m_BPalette[lIndex];
}

uint8 *ZPostFilterSDL::GetZBufferPalette()
{
    return m_ZPalette;
}

void ZPostFilterSDL::SaveScreenShot() {}

void ZPostFilterSDL::UpdateCurvePalettes()
{
    m_bZBufBlendEnabled = false;
    for (uint32 i = 0; i != POST_PALETTE_SIZE; i++) {
        if (m_BlendAlphaRemap[i])
            m_bZBufBlendEnabled = true;
        m_BlendAlphaRemap[POST_PALETTE_SIZE - 1 - i] = static_cast<uint32>(m_ZPalette[i] >> 1) << 24;
    }
}

bool ZPostFilterSDL::IsDefaultCurvesPalette(uint32 lPaletteIndex)
{
    const uint32 *pRed = GetRedPalette(lPaletteIndex);
    const uint32 *pGreen = GetGreenPalette(lPaletteIndex);
    const uint32 *pBlue = GetBluePalette(lPaletteIndex);
    for (uint32 i = 0; i != POST_PALETTE_SIZE; i++) {
        if (pRed[i] != i || pGreen[i] != i << 8 || pBlue[i] != i << 16)
            return false;
    }
    return true;
}

void ZPostFilterSDL::UpdateBlurPalette()
{
    if (m_fFinishBlendAmount == 0.0f)
        return;
    float fNyA = m_fFinishBlendAmount * 255.0f - 255.0f;
    float fInvSelect = 1.0f - m_fFinishSelectAmount;
    float fInvBlend = 1.0f / m_fFinishBlendAmount;
    CalcBlurPalette(m_BlurPalette, fNyA, fInvSelect, fInvBlend, m_fFinishSelectAmount);
}

void ZPostFilterSDL::UpdateDynamic()
{
    if (m_fHeatShimmerSpeed == 0.0f) {
        m_fShimmerTime = 0.0f;
        return;
    }
    float fYSize = static_cast<float>(GPU_TARGET_HEIGHT) * (SHIMMER_V_SCALE - m_fHeatShimmerVScale);
    float fPeriod = fYSize * SHIMMER_PERIOD_ROWS;
    m_fShimmerTime = SDL_fmodf(m_fShimmerTime + g_pSysInterface->DeltaFrameTime, fPeriod);
    float fDistance = m_fHeatShimmerSpeed * m_fShimmerTime * SHIMMER_MILLISECONDS;
    int32 iCell = static_cast<int32>(fDistance / fYSize);
    m_iRandIndex = iCell;
    m_fRandOffset = static_cast<float>(iCell) * fYSize - fDistance;
    if (m_iLastRandIndex == iCell)
        return;
    for (int32 i = 0; i != POST_SHIMMER_ROWS; i++)
        m_pShimmerRandsDest[i] = m_pShimmerRands[(iCell + i) % POST_SHIMMER_RANDS];
    m_iLastRandIndex = iCell;
}

void ZPostFilterSDL::CalcNoiseTexture(uint8 *pNoise)
{
    uint32 lLow = static_cast<uint32>(m_lNoiseSeed);
    uint32 lHigh = static_cast<uint32>(m_lNoiseSeed >> 32);
    lLow += (lLow << 16) | (lHigh >> 16);
    uint32 lMid = ((lLow << 16) | (lHigh >> 16)) + lHigh;
    lLow = (lLow & 0xffff0000) | (lMid >> 16);
    lHigh = (lHigh & 0xffff) | (lMid << 16);
    lHigh += lLow;
    lLow += NOISE_SEED_STEP_LOW;
    lHigh += NOISE_SEED_STEP_HIGH;
    m_lNoiseSeed = (static_cast<uint64>(lHigh) << 32) | lLow;
    uint32 lSeed0 = lLow;
    uint32 lSeed1 = lHigh;
    for (uint32 i = 0; i != POST_NOISE_SIZE * POST_NOISE_SIZE; i += 8) {
        lSeed0 += (lSeed0 << 16) | (lSeed1 >> 16);
        lMid = ((lSeed0 << 16) | (lSeed1 >> 16)) + lSeed1;
        lSeed0 = (lSeed0 & 0xffff0000) | (lMid >> 16);
        lSeed1 = (lSeed1 & 0xffff) | (lMid << 16);
        lSeed1 += lSeed0;
        SDL_memcpy(&pNoise[i], &lSeed0, sizeof(lSeed0));
        SDL_memcpy(&pNoise[i + 4], &lSeed1, sizeof(lSeed1));
    }
}

uint32 ZPostFilterSDL::GetNoiseRand()
{
    uint32 lShift = m_lNoiseRand & 31;
    uint32 lRotated = lShift ? (m_lNoiseRand << lShift) | (m_lNoiseRand >> (32 - lShift)) : m_lNoiseRand;
    m_lNoiseRand = m_lNoiseRand + lRotated + NOISE_RAND_STEP;
    return m_lNoiseRand;
}

static SPostVertexSDL *AddPostVertices(SPostGpuSDL *pPost, SPostFrameSDL *pFrame, SPostRangeSDL *pRange, uint32 lCount)
{
    if (pFrame->lNrVertices + lCount > POST_MAX_VERTICES)
        return 0;
    pRange->lFirst = pFrame->lNrVertices;
    pRange->lCount = lCount;
    pFrame->lNrVertices += lCount;
    return &pPost->pVertices[pRange->lFirst];
}

void ZPostFilterSDL::AddRotateGeometry(SPostFrameSDL *pFrame)
{
    SPostVertexSDL *pVertices = AddPostVertices(&m_Gpu, pFrame, &pFrame->Rotate, POST_QUAD_VERTICES);
    if (!pVertices)
        return;
    float fAngleX = m_fLastBlendAngleX * DEGREES_TO_RADIANS;
    float fAngleY = m_fLastBlendAngleY * DEGREES_TO_RADIANS;
    float fCenterS = GPU_TARGET_WIDTH / GS_HALF_TEXTURE;
    float fCenterT = GPU_TARGET_HEIGHT / GS_HALF_TEXTURE;
    float fSizeS = fCenterS * m_fLastBlendZoomX;
    float fSizeT = fCenterT * m_fLastBlendZoomY;
    const float Corners[4][2] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    const uint32 Fan[POST_QUAD_VERTICES] = { 0, 1, 2, 0, 2, 3 };
    const uint8 White[4] = { GS_WHITE, GS_WHITE, GS_WHITE, GS_WHITE };
    for (uint32 i = 0; i != POST_QUAD_VERTICES; i++) {
        const float *pCorner = Corners[Fan[i]];
        float fX = pCorner[0] * fSizeS;
        float fY = pCorner[1] * fSizeT;
        float fS = fX * SDL_cosf(fAngleX) - fY * SDL_sinf(fAngleX) + fCenterS;
        float fT = fX * SDL_sinf(fAngleY) + fY * SDL_cosf(fAngleY) + fCenterT;
        SetPostVertex(&pVertices[i], (pCorner[0] + 1.0f) * 0.5f, (pCorner[1] + 1.0f) * 0.5f, fS * GS_TEXTURE_SIZE / GPU_TARGET_WIDTH,
            fT * GS_TEXTURE_SIZE / GPU_TARGET_HEIGHT, White);
    }
}

void ZPostFilterSDL::AddShimmerGeometry(SPostFrameSDL *pFrame)
{
    float fWidth = static_cast<float>(GPU_TARGET_WIDTH);
    float fHeight = static_cast<float>(GPU_TARGET_HEIGHT);
    float fCellX = static_cast<float>(SHIMMER_CELL);
    float fCellY = SDL_max(fHeight * (SHIMMER_V_SCALE - m_fHeatShimmerVScale), SHIMMER_MIN_ROW);
    float fAmplitude = m_fHeatShimmerUScale * fCellX;
    uint32 lColumns = SDL_min(static_cast<uint32>((fCellX - 1.0f + fWidth) / fCellX) + 3, static_cast<uint32>(SHIMMER_CELL));
    uint32 lRows = static_cast<uint32>((fCellY - 1.0f + fHeight) / fCellY) + 3;
    SPostVertexSDL *pVertices = AddPostVertices(&m_Gpu, pFrame, &pFrame->Shimmer, (lRows - 1) * (lColumns - 1) * POST_QUAD_VERTICES);
    if (!pVertices)
        return;
    const uint8 White[4] = { GS_WHITE, GS_WHITE, GS_WHITE, GS_WHITE };
    const uint32 Quad[POST_QUAD_VERTICES][2] = { { 0, 0 }, { 0, 1 }, { 1, 0 }, { 0, 1 }, { 1, 1 }, { 1, 0 } };
    SPostVertexSDL Previous[SHIMMER_CELL];
    SPostVertexSDL Current[SHIMMER_CELL];
    for (uint32 r = 0; r != lRows; r++) {
        float fSeed = m_pShimmerRandsDest[r % POST_SHIMMER_ROWS];
        uint32 lRandom = VuRandomInit(FloatBits(fSeed));
        float fShiftX = (fSeed - SHIMMER_CENTER) * fAmplitude;
        float fY = -fCellY + m_fRandOffset + static_cast<float>(r) * fCellY;
        for (uint32 c = 0; c != lColumns; c++) {
            lRandom = VuRandomNext(lRandom);
            float fShiftY = (VuRandomFloat(lRandom) - SHIMMER_CENTER) * fAmplitude;
            float fX = -fCellX + static_cast<float>(c) * fCellX;
            SetPostVertex(&Current[c], (fX + fShiftX) / fWidth, (fY + fShiftY) / fHeight, fX / fWidth, fY / fHeight, White);
        }
        if (r) {
            for (uint32 c = 0; c + 1 != lColumns; c++) {
                for (uint32 v = 0; v != POST_QUAD_VERTICES; v++)
                    *pVertices++ = Quad[v][0] ? Current[c + Quad[v][1]] : Previous[c + Quad[v][1]];
            }
        }
        SDL_memcpy(Previous, Current, sizeof(Previous));
    }
}

void ZPostFilterSDL::AddNoiseGeometry(SPostFrameSDL *pFrame)
{
    uint32 lColumns = GPU_TARGET_WIDTH / NOISE_CELL;
    uint32 lRows = (GPU_TARGET_HEIGHT + NOISE_CELL - 1) / NOISE_CELL;
    SPostVertexSDL *pVertices = AddPostVertices(&m_Gpu, pFrame, &pFrame->Noise, lColumns * lRows * POST_QUAD_VERTICES);
    if (!pVertices)
        return;
    uint32 Rotation[4];
    uint32 lRandom = VuRandomInit(GetNoiseRand());
    for (uint32 i = 0; i != 4; i++)
        Rotation[i] = GetNoiseRand();
    float Offsets[(GPU_TARGET_WIDTH / NOISE_CELL + 1) * (GPU_TARGET_HEIGHT / NOISE_CELL + 2)][2];
    uint8 Alphas[(GPU_TARGET_WIDTH / NOISE_CELL + 1) * (GPU_TARGET_HEIGHT / NOISE_CELL + 2)];
    uint32 lNrPoints = (lColumns + 1) * (lRows + 1);
    for (uint32 i = 0; i != lNrPoints; i++) {
        lRandom = VuRandomNext(lRandom);
        float fAlpha = (VuRandomFloat(lRandom) - 1.0f) * (m_fNoiseMax - m_fNoiseMin) + m_fNoiseMin;
        uint32 lGot = lRandom;
        lRandom = VuRandomNext(VuRandomXor(lRandom, lGot));
        lRandom = VuRandomNext(VuRandomXor(lRandom, lGot));
        lRandom = VuRandomNext(VuRandomXor(lRandom, lGot));
        Offsets[i][0] = VuRandomFloat(lRandom) - 1.0f;
        lRandom = VuRandomNext(VuRandomXor(lRandom, Rotation[i & 3]));
        Offsets[i][1] = VuRandomFloat(lRandom) - 1.0f;
        Alphas[i] = ClampByte(static_cast<int32>(fAlpha * NOISE_ALPHA_SCALE));
    }
    uint8 Color[4];
    for (uint32 c = 0; c != 3; c++)
        Color[c] = ClampByte(static_cast<int32>(m_fNoiseColor[c] * GS_ONE));
    float fSpan = m_fNoiseScale * (1.0f - NOISE_EDGE);
    const uint32 Quad[POST_QUAD_VERTICES][2] = { { 0, 0 }, { 0, 1 }, { 1, 0 }, { 0, 1 }, { 1, 1 }, { 1, 0 } };
    for (uint32 r = 0; r != lRows; r++) {
        for (uint32 c = 0; c != lColumns; c++) {
            const float *pOffset = Offsets[r * (lColumns + 1) + c];
            for (uint32 v = 0; v != POST_QUAD_VERTICES; v++) {
                uint32 lColumn = c + Quad[v][0];
                uint32 lRow = r + Quad[v][1];
                Color[3] = Alphas[lRow * (lColumns + 1) + lColumn];
                SetPostVertex(pVertices++, static_cast<float>(lColumn * NOISE_CELL) / GPU_TARGET_WIDTH,
                    static_cast<float>(lRow * NOISE_CELL) / GPU_TARGET_HEIGHT, NOISE_EDGE + pOffset[0] + Quad[v][0] * fSpan,
                    NOISE_EDGE + pOffset[1] + Quad[v][1] * fSpan, Color);
            }
        }
    }
}

// The view ZPostFilterSDL::Update prepares a frame for: COLOUR CORRECTION looks
// at its camera.
static ZRenderViewBase *s_pPrepareView;

typedef ZStackArray<32, ZPostFilterInfo *> TPostFiltersToMix;
OBM_PRIVATE_MEMBER(PostFiltersToMix, ZPostFilterEvent, TPostFiltersToMix, m_PostFiltersToMix);

// How much of each palette ZPostFilterEvent::MixPalettes took from the post
// filters above SCENE priority, the scripted looks such as 47's dying look and
// the cut sequences' cameras, for the view's camera. The rest is the level's
// own grading: the camera's curves and the SCENE post filter boxes.
static void ScriptedLookShares(ZRenderViewBase *pView, float *pfShares)
{
    for (uint32 p = 0; p != POST_PALETTE_COUNT; p++)
        pfShares[p] = 0.0f;
    ZCAMERA *pCamera = pView ? static_cast<ZOldViewBase *>(pView)->GetDefaultCamera() : 0;
    ZPostFilterEvent *pEvent = pCamera ? static_cast<ZPostFilterEvent *>(pCamera->FindEvent("PostFilter")) : 0;
    if (!pEvent)
        return;
    const TPostFiltersToMix &Mix = pEvent->*OBM_PRIVATE(PostFiltersToMix);
    for (uint32 p = 0; p != POST_PALETTE_COUNT; p++) {
        // As MixPalettes blends a stage: each priority from the highest takes
        // its share of what the ones above left.
        float fLeft = 1.0f;
        for (int32 lPriority = CAMERAEFFECT; lPriority > SCENE && lPriority >= ZPostFilterEvent::m_lLowestPriority; lPriority--) {
            float fValue = 0.0f;
            for (uint32 i = 0; i != Mix.Count(); i++) {
                const ZPostFilterInfo *pInfo = Mix[i];
                if (pInfo->m_Priority == lPriority && pInfo->m_pData &&
                    pInfo->m_pData->m_PalettesUsed[p * POSTFILTER_PALETTES_PER_STAGE] != POSTFILTER_NO_PALETTE)
                    fValue += pInfo->m_fValue;
            }
            fLeft -= fLeft * SDL_min(fValue, 1.0f);
        }
        pfShares[p] = 1.0f - fLeft;
    }
}

// A mod's grain for this frame: at least fNoise, at full scale where the game
// has none. PrepareFrame puts the game's own values back.
static void RaiseNoise(SPostFrameSDL *pFrame, float *pfNoiseMax, float *pfNoiseScale, float fNoise)
{
    pFrame->bNoise = true;
    if (*pfNoiseMax < fNoise) {
        *pfNoiseMax = fNoise;
        if (*pfNoiseScale <= 0.0f)
            *pfNoiseScale = 1.0f;
    }
}

void ZPostFilterSDL::PrepareFrame(SPostFrameSDL *pFrame)
{
    bool bZBlurList = m_ZBlurSortList.Count() != 0;
    pFrame->bZBufBlend = (m_bZBufBlendEnabled && m_Gpu.pGpu->bDepthSampler) || bZBlurList;
    pFrame->bDepthKey = pFrame->bZBufBlend && !bZBlurList;
    for (uint32 p = 0; p != POST_PALETTE_COUNT; p++)
        pFrame->bCurves[p] = !IsDefaultCurvesPalette(p);
    pFrame->bFinish = m_fFinishBlendAmount != 0.0f && pFrame->bCurves[3];
    // From the PC installation the finish keys and blends as the PC's
    // ZPostFilterWintelD3D does (pc-data.md "Post filters").
    pFrame->bPcFinish = PcDataActive();
    // From the PC installation the blurs are the PC's, sized in window pixels
    // (pc-data.md "Post filters").
    static const bool s_bPs2Blur = SDL_getenv("OPENBLOOD_PS2_BLUR") != 0;
    pFrame->bPcBlur = PcDataActive() && !s_bPs2Blur;
    float fLeft, fWidth, fPixelsW, fPixelsH;
    pFrame->fPcBlurScale = 1.0f;
    if (GpuHudArea(&fLeft, &fWidth, &fPixelsW, &fPixelsH) && fPixelsH > 0.0f)
        pFrame->fPcBlurScale = static_cast<float>(GpuView().lHeight) / fPixelsH;
    static const bool s_bNoFinish = SDL_getenv("OPENBLOOD_NO_FINISH") != 0;
    if (s_bNoFinish)
        pFrame->bFinish = false;
    pFrame->bLast = m_fLastBlendAmountLastBuffer != 0.0f;
    pFrame->bLastValid = m_bLastFrameOk;
    m_bLastFrameOk = pFrame->bLast;
    pFrame->bRotateLast = !IsNullAngle(m_fLastBlendAngleX) || !IsNullAngle(m_fLastBlendAngleY) || m_fLastBlendZoomX < BLEND_ZOOM_MIN ||
        m_fLastBlendZoomY < BLEND_ZOOM_MIN;
    pFrame->bBloom = m_BloomSortList.Count() && m_fBloomAmount != 0.0f;
    pFrame->bNoise = m_fNoiseMax != 0.0f;
    pFrame->bShimmer = m_fHeatShimmerSpeed != 0.0f;
    pFrame->fDepthBlur = m_fDepthBlur;
    pFrame->fLastBlur = m_fLastBlur;
    pFrame->fFinishBlur = m_fFinishBlur;
    pFrame->fBloomAmount = m_fBloomAmount;
    pFrame->fBloomBlur = m_fBloomBlurriness;
    pFrame->lLastFrameAlpha = static_cast<int32>(m_fLastBlendAmountLastBuffer * LAST_ALPHA_SCALE);
    pFrame->lDrawFrameAlpha = static_cast<int32>(m_fLastBlendAmountFrameBuffer * LAST_ALPHA_SCALE);
    UpdateBlurPalette();
    SDL_zero(pFrame->Lut);
    for (uint32 p = 0; p != POST_PALETTE_COUNT; p++) {
        SDL_memcpy(pFrame->Lut[p * POST_CHANNELS], m_RPalette[p], sizeof(m_RPalette[p]));
        SDL_memcpy(pFrame->Lut[p * POST_CHANNELS + 1], m_GPalette[p], sizeof(m_GPalette[p]));
        SDL_memcpy(pFrame->Lut[p * POST_CHANNELS + 2], m_BPalette[p], sizeof(m_BPalette[p]));
    }
    SDL_memcpy(pFrame->Lut[POST_LUT_DEPTH], m_BlendAlphaRemap, sizeof(m_BlendAlphaRemap));
    SDL_memcpy(pFrame->Lut[POST_LUT_BLUR], m_BlurPalette, sizeof(m_BlurPalette));
    // COLOUR CORRECTION off (openblood.reprisal_graphics): the level's grading
    // goes and its curves become the identity. The scripted looks keep their
    // share, so 47's dying look still fades in. The atmosphere and saturation
    // below work on the result.
    if (!m_bCurveMenuOverride && !ReprisalGraphicsOption("colour_correction")) {
        float afShares[POST_PALETTE_COUNT];
        ScriptedLookShares(s_pPrepareView, afShares);
        for (uint32 p = 0; p != POST_PALETTE_COUNT; p++) {
            const float fShare = afShares[p];
            if (fShare <= 0.0f)
                pFrame->bCurves[p] = false;
            for (uint32 c = 0; c != POST_CHANNELS; c++) {
                uint32 *pRow = pFrame->Lut[p * POST_CHANNELS + c];
                for (uint32 i = 0; i != POST_PALETTE_SIZE; i++) {
                    uint32 lPacked = 0;
                    for (uint32 k = 0; k != POST_CHANNELS; k++) {
                        const float fIdentity = k == c ? static_cast<float>(i) : 0.0f;
                        const float fGame = static_cast<float>((pRow[i] >> (8 * k)) & 0xffu);
                        lPacked |= static_cast<uint32>(fIdentity + (fGame - fIdentity) * fShare + 0.5f) << (8 * k);
                    }
                    pRow[i] = lPacked;
                }
            }
        }
        // The finish only runs with curves of its own (above).
        pFrame->bFinish = pFrame->bFinish && pFrame->bCurves[3];
        if (PostTrace() && m_Gpu.pGpu->lFrame % 50 == 0)
            SDL_Log("post filter colour correction off: scripted shares %.3f %.3f %.3f %.3f", afShares[0], afShares[1], afShares[2],
                afShares[3]);
    }
    // The mod atmosphere and shader presets raise the noise for this frame
    // only: the game's own values come back once the geometry is built, or a
    // preset's grain stayed after the preset was turned off.
    const float fGameNoiseMax = m_fNoiseMax;
    const float fGameNoiseScale = m_fNoiseScale;
    // Zeroed: PortModGetAtmosphere leaves it untouched when no mod sets one,
    // and the saturation below reads it either way (an uninitialised
    // bActive and fSaturation 0 turned the picture grey in some builds).
    SModAtmosphere ModAtmo;
    SDL_zero(ModAtmo);
    if (PortModGetAtmosphere(&ModAtmo) && ModAtmo.bActive) {
        pFrame->bCurves[0] = true;
        const float afTint[3] = { ModAtmo.fTintR, ModAtmo.fTintG, ModAtmo.fTintB };
        const uint32 alShift[3] = { 0, 8, 16 };
        for (uint32 c = 0; c < 3; c++) {
            for (uint32 i = 0; i < POST_PALETTE_SIZE; i++) {
                uint32 lSrc = (pFrame->Lut[c][i] >> alShift[c]) & 0xffu;
                float fVal = static_cast<float>(lSrc) / 255.0f;
                fVal = (fVal - 0.5f) * ModAtmo.fContrast + 0.5f + ModAtmo.fBrightness;
                fVal *= afTint[c];
                int32 lOut = static_cast<int32>(SDL_clamp(fVal, 0.0f, 1.0f) * 255.0f + 0.5f);
                pFrame->Lut[c][i] = static_cast<uint32>(lOut) << alShift[c];
            }
        }
        if (ModAtmo.fBloomBoost > 0.0f && m_BloomSortList.Count()) {
            pFrame->bBloom = true;
            pFrame->fBloomAmount += ModAtmo.fBloomBoost;
        }
        if (ModAtmo.fNoise > 0.0f)
            RaiseNoise(pFrame, &m_fNoiseMax, &m_fNoiseScale, ModAtmo.fNoise);
    }
    // Saturation: the mod atmosphere's and Instinct's. Each channel's curve
    // feeds the others through the cross-channel LUT, towards Rec. 601 luma.
    float fSaturation = HighlightSaturation();
    if (ModAtmo.bActive)
        fSaturation *= SDL_clamp(ModAtmo.fSaturation, 0.0f, 1.0f);
    if (fSaturation < 0.999f) {
        // Every palette: the depth blur and the last-frame blend copy the
        // picture through their own, and would bring its colour back.
        static const float afLuma[3] = { 0.299f, 0.587f, 0.114f };
        static const uint32 alShift[3] = { 0, 8, 16 };
        for (uint32 p = 0; p != POST_PALETTE_COUNT; p++) {
            if (p != 3)
                pFrame->bCurves[p] = true;
            for (uint32 c = 0; c < 3; c++) {
                uint32 *pRow = pFrame->Lut[p * POST_CHANNELS + c];
                for (uint32 i = 0; i < POST_PALETTE_SIZE; i++) {
                    const float v = static_cast<float>((pRow[i] >> alShift[c]) & 0xffu) / 255.0f;
                    const float fGrey = (1.0f - fSaturation) * afLuma[c] * v;
                    float afOut[3] = { fGrey, fGrey, fGrey };
                    afOut[c] += fSaturation * v;
                    uint32 lPacked = 0;
                    for (uint32 k = 0; k < 3; k++)
                        lPacked |= static_cast<uint32>(SDL_clamp(afOut[k], 0.0f, 1.0f) * 255.0f + 0.5f) << alShift[k];
                    pRow[i] = lPacked;
                }
            }
        }
    }
    // Built-in vision / post-FX shader presets (#7) using full 3x256 RGB cross-channel LUTs.
    SModShaderConfig ShaderPreset;
    if (PortModGetShader(&ShaderPreset) && ShaderPreset.ePreset != MOD_SHADER_NONE) {
        pFrame->bCurves[0] = true;
        auto PackRgb = [](float r, float g, float b) -> uint32 {
            uint32 ur = static_cast<uint32>(SDL_clamp(r, 0.0f, 1.0f) * 255.0f + 0.5f);
            uint32 ug = static_cast<uint32>(SDL_clamp(g, 0.0f, 1.0f) * 255.0f + 0.5f);
            uint32 ub = static_cast<uint32>(SDL_clamp(b, 0.0f, 1.0f) * 255.0f + 0.5f);
            return ur | (ug << 8) | (ub << 16);
        };
        if (ShaderPreset.ePreset == MOD_SHADER_THERMAL) {
            // FLIR heatmap: shadows -> deep blue, mids -> violet/red, bright -> amber/white.
            for (uint32 i = 0; i < POST_PALETTE_SIZE; i++) {
                float t = static_cast<float>(i) / 255.0f;
                float hr = SDL_clamp((t - 0.30f) * 2.1f, 0.0f, 1.0f);
                float hg = SDL_clamp((t - 0.55f) * 2.5f, 0.0f, 1.0f);
                float hb = t < 0.45f ? (0.15f + t * 1.4f) : SDL_clamp((1.0f - t) * 1.4f + (t > 0.85f ? (t - 0.85f) * 6.0f : 0.0f), 0.0f, 1.0f);
                pFrame->Lut[0][i] = PackRgb(hr * 0.35f, hg * 0.35f, hb * 0.35f);
                pFrame->Lut[1][i] = PackRgb(hr * 0.50f, hg * 0.50f, hb * 0.50f);
                pFrame->Lut[2][i] = PackRgb(hr * 0.15f, hg * 0.15f, hb * 0.15f);
            }
            RaiseNoise(pFrame, &m_fNoiseMax, &m_fNoiseScale, 0.07f);
        } else if (ShaderPreset.ePreset == MOD_SHADER_NIGHTVISION) {
            // High-gain emerald phosphor NVG + bloom + grain.
            for (uint32 i = 0; i < POST_PALETTE_SIZE; i++) {
                float t = SDL_powf(static_cast<float>(i) / 255.0f, 0.72f);
                pFrame->Lut[0][i] = PackRgb(t * 0.08f, t * 0.42f, t * 0.10f);
                pFrame->Lut[1][i] = PackRgb(t * 0.14f, t * 0.78f, t * 0.18f);
                pFrame->Lut[2][i] = PackRgb(t * 0.04f, t * 0.22f, t * 0.06f);
            }
            RaiseNoise(pFrame, &m_fNoiseMax, &m_fNoiseScale, 0.16f);
            if (m_BloomSortList.Count()) {
                pFrame->bBloom = true;
                pFrame->fBloomAmount += 0.45f;
            }
        } else if (ShaderPreset.ePreset == MOD_SHADER_SINCITY) {
            // High-contrast monochrome with vivid selective crimson reds!
            for (uint32 i = 0; i < POST_PALETTE_SIZE; i++) {
                float t = SDL_clamp((static_cast<float>(i) / 255.0f - 0.5f) * 1.65f + 0.5f, 0.0f, 1.0f);
                pFrame->Lut[0][i] = PackRgb(t * 0.85f, t * 0.12f, t * 0.12f);
                pFrame->Lut[1][i] = PackRgb(t * 0.25f, t * 0.56f, t * 0.56f);
                pFrame->Lut[2][i] = PackRgb(t * 0.10f, t * 0.30f, t * 0.30f);
            }
        } else if (ShaderPreset.ePreset == MOD_SHADER_SONAR) {
            // Cyan tactical sonar pulse.
            for (uint32 i = 0; i < POST_PALETTE_SIZE; i++) {
                float t = SDL_powf(static_cast<float>(i) / 255.0f, 0.85f);
                pFrame->Lut[0][i] = PackRgb(t * 0.06f, t * 0.26f, t * 0.34f);
                pFrame->Lut[1][i] = PackRgb(t * 0.10f, t * 0.52f, t * 0.62f);
                pFrame->Lut[2][i] = PackRgb(t * 0.05f, t * 0.22f, t * 0.30f);
            }
        } else if (ShaderPreset.ePreset == MOD_SHADER_COMIC) {
            // Quantized 5-band graphic novel / cel-shaded contrast.
            for (uint32 i = 0; i < POST_PALETTE_SIZE; i++) {
                float t = static_cast<float>(i) / 255.0f;
                float q = SDL_floorf(t * 5.0f + 0.5f) / 5.0f;
                pFrame->Lut[0][i] = PackRgb(q, 0.0f, 0.0f);
                pFrame->Lut[1][i] = PackRgb(0.0f, q, 0.0f);
                pFrame->Lut[2][i] = PackRgb(0.0f, 0.0f, q);
            }
        } else if (ShaderPreset.ePreset == MOD_SHADER_CRT) {
            // Warm PS1/CRT phosphor contrast + subtle film noise (scanlines drawn in overlay).
            for (uint32 i = 0; i < POST_PALETTE_SIZE; i++) {
                float t = SDL_clamp((static_cast<float>(i) / 255.0f - 0.5f) * 1.18f + 0.5f, 0.0f, 1.0f);
                pFrame->Lut[0][i] = PackRgb(t * 1.04f, 0.0f, 0.0f);
                pFrame->Lut[1][i] = PackRgb(0.0f, t * 0.98f, 0.0f);
                pFrame->Lut[2][i] = PackRgb(0.0f, 0.0f, t * 0.92f);
            }
            RaiseNoise(pFrame, &m_fNoiseMax, &m_fNoiseScale, 0.06f);
        }
    }
    pFrame->lNrVertices = 0;
    SDL_zero(pFrame->Rotate);
    SDL_zero(pFrame->Shimmer);
    SDL_zero(pFrame->Noise);
    if (pFrame->bLast && pFrame->bRotateLast)
        AddRotateGeometry(pFrame);
    if (pFrame->bZBufBlend && pFrame->bShimmer)
        AddShimmerGeometry(pFrame);
    if (pFrame->bNoise) {
        CalcNoiseTexture(pFrame->NoiseTexture);
        AddNoiseGeometry(pFrame);
    }
    m_fNoiseMax = fGameNoiseMax;
    m_fNoiseScale = fGameNoiseScale;
    if (PostTrace() && m_Gpu.pGpu->lFrame % 50 == 0) {
        for (uint32 p = 0; p != POST_PALETTE_COUNT; p++)
            SDL_Log("  palette %u: r %06x/%06x/%06x g %06x/%06x/%06x b %06x/%06x/%06x", p, m_RPalette[p][0], m_RPalette[p][128],
                m_RPalette[p][255], m_GPalette[p][0], m_GPalette[p][128], m_GPalette[p][255], m_BPalette[p][0], m_BPalette[p][128],
                m_BPalette[p][255]);
    }
    if (PostTrace() && m_Gpu.pGpu->lFrame % 50 == 0)
        SDL_Log("post filter frame %u: bloom %d (%u entries, amount %.3f, blur %.3f), depth %d (blur %.3f, zblur %u), curves %d%d%d%d, "
                "last %d (last %.3f, frame %.3f, blur %.3f, angle %.2f %.2f, zoom %.3f %.3f), finish %d (amount %.3f, select %.3f, blur %.3f), "
                "noise %d (%.3f..%.3f, scale %.3f), shimmer %.3f, first person %u",
            m_Gpu.pGpu->lFrame, pFrame->bBloom, m_BloomSortList.Count(), m_fBloomAmount, m_fBloomBlurriness, pFrame->bZBufBlend, m_fDepthBlur,
            m_ZBlurSortList.Count(), pFrame->bCurves[0], pFrame->bCurves[1], pFrame->bCurves[2], pFrame->bCurves[3], pFrame->bLast,
            m_fLastBlendAmountLastBuffer, m_fLastBlendAmountFrameBuffer, m_fLastBlur, m_fLastBlendAngleX, m_fLastBlendAngleY,
            m_fLastBlendZoomX, m_fLastBlendZoomY, pFrame->bFinish, m_fFinishBlendAmount, m_fFinishSelectAmount, m_fFinishBlur,
            pFrame->bNoise, m_fNoiseMin, m_fNoiseMax, m_fNoiseScale, m_fHeatShimmerSpeed, m_1stPersonEndLayer.Count());
}

void ZPostFilterSDL::Update(ZRenderViewBase *pViewBase)
{
    ZOldViewSDL *pView = static_cast<ZOldViewSDL *>(pViewBase);
    SDrawListSDL *pList = pView->DrawList();
    if (!PostGpuOpen(&m_Gpu, pList->pGpu))
        return;
    m_pList = pList;
    SPostFrameSDL *pFrame = &m_Frame;
    s_pPrepareView = pViewBase;
    PrepareFrame(pFrame);
    s_pPrepareView = 0;
    // A comparison switch: the frame as the scene draws it, without the bloom
    // and the grade (pc-data.md "Post filters").
    static const bool s_bNoPostFilter = SDL_getenv("OPENBLOOD_NO_POSTFILTER") != 0;
    bool bOff = s_bNoPostFilter;
    // OPENBLOOD_TRACE_POSTFILTER: every 50th frame, the geoms of the bloom list.
    if (PostTrace() && m_Gpu.pGpu->lFrame % 50 == 0) {
        for (ZSortEntry *pEntry = m_BloomSortList.Entries(); pEntry != m_BloomSortList.EntriesEnd(); pEntry++) {
            ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
            ZGeomViewEntry *pGeomView = pPrimInst ? pPrimInst->m_pGeomViewEntry : 0;
            ZGeomDrawEntry *pGeomDraw = pGeomView ? pGeomView->DrawEntry() : 0;
            ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst ? pPrimInst->DrawEntry() : 0;
            const SPrims *pPrim = pPrimInstDraw && pPrimInstDraw->m_pPrimDrawEntry ? static_cast<const SPrims *>(pPrimInstDraw->m_pPrimDrawEntry->m_pPrim) : 0;
            const SPrimDrawSetup *pSetup = static_cast<const SPrimDrawSetup *>(pPrim);
            SDL_Log("  bloom entry: %s, material %u, prim type %u, destination %02x, texture %u, draw mode %08x, colour %08x, at %.0f %.0f %.0f",
                pGeomDraw && pGeomDraw->m_pBaseGeom ? pGeomDraw->m_pBaseGeom->Name() : "?", pEntry->MaterialType(),
                pPrim ? static_cast<uint32>(pPrim->lType) : 0xffffffffu, pPrim ? pPrim->lDrawDestination : 0, pPrim ? static_cast<uint32>(pPrim->lTextureId) : 0,
                pSetup ? static_cast<uint32>(pSetup->lDrawMode) : 0, pSetup ? static_cast<uint32>(pSetup->lDiffuseColor) : 0,
                pGeomDraw ? pGeomDraw->m_RootMatrix.p0[0] : 0.0f, pGeomDraw ? pGeomDraw->m_RootMatrix.p0[1] : 0.0f,
                pGeomDraw ? pGeomDraw->m_RootMatrix.p0[2] : 0.0f);
        }
    }
    if (pFrame->bBloom && !bOff) {
        // The pass carries this filter, so that ~ZPostFilterSDL cancels it
        // with the others before it releases the bloom target.
        DrawListAddPass(pList, 0, this, m_Gpu.apTextures[POST_TEXTURE_BLOOM], true);
        DrawSortList(pView, &m_BloomSortList);
        DrawListAddPass(pList, RunBloom, this, 0, false);
    }
    if (m_1stPersonEndLayer.Count()) {
        if (!m_bFirstPersonOnlyInBuffer1)
            AddScreenQuad(pList, m_Gpu.Viewport, DRAW_DEPTH_LESS, true, 0, Z24_PALETTE_DEPTH, 0);
        DrawSortList(pView, &m_1stPersonEndLayer);
    }
    if (pFrame->bZBufBlend && !pFrame->bDepthKey) {
        AddScreenQuad(pList, m_Gpu.Viewport, DRAW_DEPTH_ALWAYS, false, COLOR_MASK_ALPHA, 0.0f,
            static_cast<uint8>(m_BlendAlphaRemap[POST_PALETTE_SIZE - 1] >> 24));
        DrawListSetColorMaskOverride(pList, COLOR_MASK_ALPHA);
        DrawSortList(pView, &m_ZBlurSortList);
        DrawListSetColorMaskOverride(pList, 0);
    }
    if (!bOff && (pFrame->bZBufBlend || pFrame->bCurves[0] || pFrame->bLast || pFrame->bFinish || pFrame->bNoise))
        DrawListAddPass(pList, RunMain, this, 0, false);
}
