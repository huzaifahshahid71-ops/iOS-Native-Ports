#include "engine/drawing/old/_sdl/enhancesdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/system/_sdl/settingssdl.h"

enum EEnhanceProgramSDL {
    ENHANCE_OCCLUSION = 0,
    ENHANCE_BLUR = 1,
    ENHANCE_APPLY = 2,
    ENHANCE_FXAA = 3,
    ENHANCE_GAMMA = 4,
    ENHANCE_PROGRAM_COUNT = 5
};

enum EEnhanceTextureSDL {
    ENHANCE_TEXTURE_AO = 0,
    ENHANCE_TEXTURE_AO_BLUR = 1,
    ENHANCE_TEXTURE_COLOR = 2,
    ENHANCE_TEXTURE_COUNT = 3
};

enum {
    ENHANCE_SAMPLERS = 2,
    // Passes the draw list can hold per frame: two per view.
    ENHANCE_MAX_PASSES = 16,
    COLOR_WRITE_RGB = 0x7,
    COLOR_WRITE_ALL = 0xf
};

// Camera units: Hitman is about 190 tall, so about a metre.
static const float AO_RADIUS = 100.0f;
// The power the occlusion is raised to at 100% in the launcher.
static const float AO_STRENGTH_MAX = 4.0f;
// How sharply the blur and the upsample stop at a change in distance.
static const float AO_BLUR_SHARPNESS = 64.0f;
// The occlusion and the distance of its point (enhance.hlsl PSOcclusion).
static const SDL_GPUTextureFormat AO_FORMAT = SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT;

static const char *const s_apszPrograms[ENHANCE_PROGRAM_COUNT] = { "enhanceao", "enhanceblur", "enhanceapply", "fxaa", "gamma" };

struct SEnhanceGpuSDL {
    SGpuSDL *pGpu;
    SDL_GPUShader *apVertex[ENHANCE_PROGRAM_COUNT];
    SDL_GPUShader *apFragment[ENHANCE_PROGRAM_COUNT];
    SDL_GPUGraphicsPipeline *apPipelines[ENHANCE_PROGRAM_COUNT];
    SDL_GPUTexture *apTextures[ENHANCE_TEXTURE_COUNT];
    SDL_GPUSampler *pSampler;
    uint32 lViewWidth;
    uint32 lViewHeight;
    bool bOpen;
    bool bFailed;
};

struct SEnhancePassSDL {
    SEnhanceUniformsSDL Uniforms;
    SDL_Rect Scissor;
};

static SEnhanceGpuSDL s_Enhance;
static SEnhancePassSDL s_aPasses[ENHANCE_MAX_PASSES];
static uint32 s_lNrPasses;
static uint32 s_lPassFrame;

static SDL_GPUGraphicsPipeline *CreatePipeline(SDL_GPUDevice *pDevice, SDL_GPUShader *pVertex, SDL_GPUShader *pFragment,
    SDL_GPUTextureFormat Format, bool bMultiply, uint8 lWriteMask)
{
    SDL_GPUColorTargetDescription Target;
    SDL_zero(Target);
    Target.format = Format;
    Target.blend_state.enable_color_write_mask = true;
    Target.blend_state.color_write_mask = lWriteMask;
    // Multiply: destination times source colour.
    Target.blend_state.enable_blend = bMultiply;
    Target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    Target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_COLOR;
    Target.blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
    Target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    Target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    Target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    SDL_GPUGraphicsPipelineCreateInfo Info;
    SDL_zero(Info);
    Info.vertex_shader = pVertex;
    Info.fragment_shader = pFragment;
    Info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    Info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    Info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    Info.target_info.color_target_descriptions = &Target;
    Info.target_info.num_color_targets = 1;
    return GpuCreateGraphicsPipeline(pDevice, &Info);
}

// lDivisor 2: half the target's size, rounded up (the occlusion).
static SDL_GPUTexture *CreateTexture(SDL_GPUDevice *pDevice, SDL_GPUTextureFormat Format, uint32 lDivisor = 1)
{
    SDL_GPUTextureCreateInfo Info;
    SDL_zero(Info);
    Info.type = SDL_GPU_TEXTURETYPE_2D;
    Info.format = Format;
    Info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
    Info.width = (GpuView().lWidth + lDivisor - 1) / lDivisor;
    Info.height = (GpuView().lHeight + lDivisor - 1) / lDivisor;
    Info.layer_count_or_depth = 1;
    Info.num_levels = 1;
    return SDL_CreateGPUTexture(pDevice, &Info);
}

void EnhanceClose(SDL_GPUDevice *pDevice)
{
    if (!pDevice)
        return;
    for (uint32 i = 0; i != ENHANCE_PROGRAM_COUNT; i++) {
        if (s_Enhance.apPipelines[i])
            SDL_ReleaseGPUGraphicsPipeline(pDevice, s_Enhance.apPipelines[i]);
        if (s_Enhance.apVertex[i])
            SDL_ReleaseGPUShader(pDevice, s_Enhance.apVertex[i]);
        if (s_Enhance.apFragment[i])
            SDL_ReleaseGPUShader(pDevice, s_Enhance.apFragment[i]);
    }
    for (uint32 i = 0; i != ENHANCE_TEXTURE_COUNT; i++) {
        if (s_Enhance.apTextures[i])
            SDL_ReleaseGPUTexture(pDevice, s_Enhance.apTextures[i]);
    }
    if (s_Enhance.pSampler)
        SDL_ReleaseGPUSampler(pDevice, s_Enhance.pSampler);
    SDL_zero(s_Enhance);
}

// The colour copy follows the picture's size. A size whose copy could not be
// created turns the pass off until the picture changes size again.
static bool EnhanceFollowView()
{
    const SGpuViewSDL &View = GpuView();
    if (s_Enhance.lViewWidth == View.lWidth && s_Enhance.lViewHeight == View.lHeight)
        return s_Enhance.apTextures[ENHANCE_TEXTURE_COLOR] != 0;
    SDL_GPUDevice *pDevice = s_Enhance.pGpu->pDevice;
    for (uint32 i = 0; i != ENHANCE_TEXTURE_COUNT; i++) {
        if (s_Enhance.apTextures[i])
            SDL_ReleaseGPUTexture(pDevice, s_Enhance.apTextures[i]);
        s_Enhance.apTextures[i] = 0;
    }
    s_Enhance.apTextures[ENHANCE_TEXTURE_COLOR] = CreateTexture(pDevice, s_Enhance.pGpu->ColorFormat);
    s_Enhance.lViewWidth = View.lWidth;
    s_Enhance.lViewHeight = View.lHeight;
    return s_Enhance.apTextures[ENHANCE_TEXTURE_COLOR] != 0;
}

static bool EnhanceOpen(SGpuSDL *pGpu)
{
    if (s_Enhance.bOpen)
        return EnhanceFollowView();
    if (s_Enhance.bFailed)
        return false;
    s_Enhance.bFailed = true;
    if (!pGpu || !pGpu->pDevice)
        return false;
    SDL_GPUDevice *pDevice = pGpu->pDevice;
    s_Enhance.pGpu = pGpu;
    bool bReady = true;
    for (uint32 i = 0; bReady && i != ENHANCE_PROGRAM_COUNT; i++) {
        const SShaderBlobSDL *pBlob = ShaderBlobSDL(s_apszPrograms[i]);
        if (!pBlob) {
            bReady = false;
            break;
        }
        s_Enhance.apVertex[i] = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_VERTEX);
        s_Enhance.apFragment[i] = ShaderCreateSDL(pDevice, pBlob, SDL_GPU_SHADERSTAGE_FRAGMENT);
        bReady = s_Enhance.apVertex[i] && s_Enhance.apFragment[i];
        if (bReady) {
            bool bApply = i == ENHANCE_APPLY;
            uint8 lMask = bApply || i == ENHANCE_FXAA ? COLOR_WRITE_RGB : COLOR_WRITE_ALL;
            // The occlusion and its blur draw into the half-size occlusion texture.
            const bool bOcclusion = i == ENHANCE_OCCLUSION || i == ENHANCE_BLUR;
            s_Enhance.apPipelines[i] = CreatePipeline(pDevice, s_Enhance.apVertex[i], s_Enhance.apFragment[i],
                bOcclusion ? AO_FORMAT : pGpu->ColorFormat, bApply, lMask);
            bReady = s_Enhance.apPipelines[i] != 0;
        }
    }
    // The occlusion's two textures are made the first time it is drawn
    // (OcclusionTextures): with it off they would only take memory, which an
    // integrated graphics chip shares with the system.
    if (bReady) {
        s_Enhance.apTextures[ENHANCE_TEXTURE_COLOR] = CreateTexture(pDevice, pGpu->ColorFormat);
        s_Enhance.lViewWidth = GpuView().lWidth;
        s_Enhance.lViewHeight = GpuView().lHeight;
        bReady = s_Enhance.apTextures[ENHANCE_TEXTURE_COLOR] != 0;
    }
    if (bReady) {
        SDL_GPUSamplerCreateInfo Info;
        GpuSamplerInfo(&Info, true, SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE);
        s_Enhance.pSampler = SDL_CreateGPUSampler(pDevice, &Info);
        bReady = s_Enhance.pSampler != 0;
    }
    if (!bReady) {
        SDL_Log("enhancements: %s", SDL_GetError());
        EnhanceClose(pDevice);
        s_Enhance.bFailed = true;
        return false;
    }
    s_Enhance.bOpen = true;
    return true;
}

static bool OcclusionTextures()
{
    for (uint32 i = ENHANCE_TEXTURE_AO; i <= ENHANCE_TEXTURE_AO_BLUR; i++) {
        if (!s_Enhance.apTextures[i])
            s_Enhance.apTextures[i] = CreateTexture(s_Enhance.pGpu->pDevice, AO_FORMAT, 2);
        if (!s_Enhance.apTextures[i])
            return false;
    }
    return true;
}

static void SetTarget(SEnhanceUniformsSDL *pUniforms)
{
    const SGpuViewSDL &View = GpuView();
    pUniforms->Target[0] = static_cast<float>(View.lWidth);
    pUniforms->Target[1] = static_cast<float>(View.lHeight);
    pUniforms->Target[2] = 1.0f / static_cast<float>(View.lWidth);
    pUniforms->Target[3] = 1.0f / static_cast<float>(View.lHeight);
}

// Each view's pass data lives until the frame's draw list is submitted.
static SEnhancePassSDL *NewPass(const uint32 *pViewport)
{
    const uint32 lFrame = s_Enhance.pGpu ? s_Enhance.pGpu->lFrame : 0;
    if (lFrame != s_lPassFrame) {
        s_lPassFrame = lFrame;
        s_lNrPasses = 0;
    }
    if (s_lNrPasses == ENHANCE_MAX_PASSES)
        return 0;
    SEnhancePassSDL *pPass = &s_aPasses[s_lNrPasses++];
    SDL_zerop(pPass);
    GpuScissorRect(static_cast<int32>(pViewport[0]), static_cast<int32>(pViewport[1]), static_cast<int32>(pViewport[2]),
        static_cast<int32>(pViewport[3]), true, &pPass->Scissor);
    SetTarget(&pPass->Uniforms);
    return pPass->Scissor.w > 0 && pPass->Scissor.h > 0 ? pPass : 0;
}

// bHalf: the target is half-size (the occlusion), and so is the scissor.
static void Draw(SDL_GPUCommandBuffer *pCommands, EEnhanceProgramSDL eProgram, SDL_GPUTexture *pTarget, SDL_GPUTexture *pSource,
    const SEnhancePassSDL *pPass, bool bHalf = false)
{
    SDL_GPUColorTargetInfo Color;
    SDL_zero(Color);
    Color.texture = pTarget;
    Color.load_op = SDL_GPU_LOADOP_LOAD;
    Color.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass *pRenderPass = SDL_BeginGPURenderPass(pCommands, &Color, 1, 0);
    if (!pRenderPass)
        return;
    SDL_Rect Scissor = pPass->Scissor;
    if (bHalf) {
        Scissor.w = (Scissor.x + Scissor.w + 1) / 2 - Scissor.x / 2;
        Scissor.h = (Scissor.y + Scissor.h + 1) / 2 - Scissor.y / 2;
        Scissor.x /= 2;
        Scissor.y /= 2;
    }
    SDL_SetGPUScissor(pRenderPass, &Scissor);
    SDL_BindGPUGraphicsPipeline(pRenderPass, s_Enhance.apPipelines[eProgram]);
    SDL_PushGPUFragmentUniformData(pCommands, 0, &pPass->Uniforms, sizeof(pPass->Uniforms));
    SDL_GPUTextureSamplerBinding Samplers[ENHANCE_SAMPLERS];
    Samplers[0].texture = pSource;
    Samplers[0].sampler = s_Enhance.pSampler;
    // Passes that read no depth still bind slot 1; a depth target that
    // cannot be sampled is replaced by the source.
    Samplers[1].texture = s_Enhance.pGpu->bDepthSampler ? s_Enhance.pGpu->pDepthTarget : pSource;
    Samplers[1].sampler = s_Enhance.pSampler;
    SDL_BindGPUFragmentSamplers(pRenderPass, 0, Samplers, ENHANCE_SAMPLERS);
    SDL_DrawGPUPrimitives(pRenderPass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pRenderPass);
}

static void RunOcclusion(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    SEnhancePassSDL *pPass = static_cast<SEnhancePassSDL *>(pData);
    SDL_GPUTexture *pColor = s_Enhance.pGpu->pColorTarget;
    SDL_GPUTexture *pAo = s_Enhance.apTextures[ENHANCE_TEXTURE_AO];
    SDL_GPUTexture *pBlurred = s_Enhance.apTextures[ENHANCE_TEXTURE_AO_BLUR];
    // The occlusion pass reads only the depth; slot 0 just needs a texture.
    Draw(pCommands, ENHANCE_OCCLUSION, pAo, pBlurred, pPass, true);
    pPass->Uniforms.Blur[0] = 1.0f;
    pPass->Uniforms.Blur[1] = 0.0f;
    Draw(pCommands, ENHANCE_BLUR, pBlurred, pAo, pPass, true);
    pPass->Uniforms.Blur[0] = 0.0f;
    pPass->Uniforms.Blur[1] = 1.0f;
    Draw(pCommands, ENHANCE_BLUR, pAo, pBlurred, pPass, true);
    Draw(pCommands, ENHANCE_APPLY, pColor, pAo, pPass);
}

// Copies the picture to the scratch texture and draws a program reading it
// back into the picture.
static void Refilter(SDL_GPUCommandBuffer *pCommands, EEnhanceProgramSDL eProgram, const SEnhancePassSDL *pPass)
{
    SDL_GPUTexture *pColor = s_Enhance.pGpu->pColorTarget;
    SDL_GPUTexture *pCopy = s_Enhance.apTextures[ENHANCE_TEXTURE_COLOR];
    SDL_GPUCopyPass *pCopyPass = SDL_BeginGPUCopyPass(pCommands);
    SDL_GPUTextureLocation Source;
    SDL_zero(Source);
    Source.texture = pColor;
    SDL_GPUTextureLocation Destination;
    SDL_zero(Destination);
    Destination.texture = pCopy;
    SDL_CopyGPUTextureToTexture(pCopyPass, &Source, &Destination, GpuView().lWidth, GpuView().lHeight, 1, false);
    SDL_EndGPUCopyPass(pCopyPass);
    Draw(pCommands, eProgram, pColor, pCopy, pPass);
}

static void RunFxaa(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    Refilter(pCommands, ENHANCE_FXAA, static_cast<SEnhancePassSDL *>(pData));
}

void EnhanceBeforePostFilter(SDrawListSDL *pList, const float *pCameraToClip, float fFogScale, float fFogAdd, const uint32 *pViewport)
{
    const int32 lStrength = Settings().lAmbientOcclusion;
    if (lStrength <= 0 || !pList->pGpu->bDepthSampler || !EnhanceOpen(pList->pGpu) || !OcclusionTextures())
        return;
    SEnhancePassSDL *pPass = NewPass(pViewport);
    if (!pPass)
        return;
    SEnhanceUniformsSDL *pUniforms = &pPass->Uniforms;
    SDL_memcpy(pUniforms->CameraToClip, pCameraToClip, sizeof(pUniforms->CameraToClip));
    if (!RenderInvert44(pUniforms->ClipToCamera, pCameraToClip))
        return;
    pUniforms->Occlusion[0] = AO_RADIUS;
    // The occlusion is raised to this power: the strength.
    pUniforms->Occlusion[1] = AO_STRENGTH_MAX * static_cast<float>(lStrength) / static_cast<float>(AMBIENT_OCCLUSION_MAX);
    pUniforms->Fog[0] = fFogScale;
    pUniforms->Fog[1] = fFogAdd;
    pUniforms->Blur[2] = AO_BLUR_SHARPNESS;
    DrawListAddPass(pList, RunOcclusion, pPass, pList->pGpu->pColorTarget, false);
}

void EnhanceAfterPostFilter(SDrawListSDL *pList, const uint32 *pViewport)
{
    if (Settings().lAntiAliasing != ANTI_ALIASING_FXAA || !EnhanceOpen(pList->pGpu))
        return;
    SEnhancePassSDL *pPass = NewPass(pViewport);
    if (pPass)
        DrawListAddPass(pList, RunFxaa, pPass, pList->pGpu->pColorTarget, false);
}

void EnhanceFinishFrame(SGpuSDL *pGpu)
{
    const int32 lBrightness = Settings().lBrightness;
    if (lBrightness == BRIGHTNESS_DEFAULT || !pGpu->pCommands || !EnhanceOpen(pGpu))
        return;
    SEnhancePassSDL Pass;
    SDL_zero(Pass);
    const SGpuViewSDL &View = GpuView();
    Pass.Scissor.w = static_cast<int>(View.lWidth);
    Pass.Scissor.h = static_cast<int>(View.lHeight);
    SetTarget(&Pass.Uniforms);
    // Gamma g brightens with out = in ^ (1 / g).
    Pass.Uniforms.Grade[0] = static_cast<float>(BRIGHTNESS_DEFAULT) / static_cast<float>(lBrightness);
    Refilter(pGpu->pCommands, ENHANCE_GAMMA, &Pass);
}
