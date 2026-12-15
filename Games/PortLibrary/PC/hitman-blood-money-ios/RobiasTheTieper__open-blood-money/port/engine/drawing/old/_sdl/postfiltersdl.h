#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_POSTFILTERSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_POSTFILTERSDL_H

#include "engine/drawing/zpostfilters.h"
#include "engine/drawing/old/_sdl/drawlistsdl.h"

enum {
    POST_PALETTE_COUNT = 4,
    POST_PALETTE_SIZE = 256,
    POST_CHANNELS = 3,
    POST_LUT_ROWS = 16,
    POST_LUT_DEPTH = 12,
    POST_LUT_BLUR = 13,
    POST_NOISE_SIZE = 64,
    POST_SHIMMER_RANDS = 31,
    POST_SHIMMER_ROWS = 32,
    POST_QUAD_VERTICES = 6,
    POST_MAX_VERTICES = 32768
};

enum EPostTextureSDL {
    POST_TEXTURE_BLOOM = 0,
    POST_TEXTURE_FRAME = 1,
    POST_TEXTURE_HALF = 2,
    POST_TEXTURE_DEPTH_BLUR = 3,
    POST_TEXTURE_LAST_BLUR = 4,
    POST_TEXTURE_CURVED = 5,
    POST_TEXTURE_KEY = 6,
    POST_TEXTURE_SCRATCH = 7,
    POST_TEXTURE_LAST = 8,
    POST_TEXTURE_LUT = 9,
    POST_TEXTURE_NOISE = 10,
    POST_TEXTURE_COUNT = 11
};

enum EPostBlendSDL {
    POST_BLEND_REPLACE = 0,
    POST_BLEND_REPLACE_RGB = 1,
    POST_BLEND_REPLACE_ALPHA = 2,
    POST_BLEND_ADD = 3,
    POST_BLEND_DEST_ALPHA = 4,
    POST_BLEND_CONSTANT = 5,
    POST_BLEND_SOURCE_ALPHA = 6,
    POST_BLEND_COUNT = 7
};

struct SPostVertexSDL {
    float Position[2];
    float UV[2];
    uint8 Color[4];
};

struct SPostRangeSDL {
    uint32 lFirst;
    uint32 lCount;
};

struct SPostGpuSDL {
    SGpuSDL *pGpu;
    SDL_GPUShader *pVertexShader;
    SDL_GPUShader *pFragmentShader;
    SDL_GPUGraphicsPipeline *apPipelines[POST_BLEND_COUNT];
    // The launcher's high-precision bloom: the blur's working textures (half
    // size and scratch) are 16-bit float, drawn with these pipelines.
    SDL_GPUGraphicsPipeline *apFloatPipelines[POST_BLEND_COUNT];
    bool bFloatBlur;
    SDL_GPUSampler *pClampSampler;
    SDL_GPUSampler *pRepeatSampler;
    SDL_GPUTexture *apTextures[POST_TEXTURE_COUNT];
    SDL_GPUBuffer *pQuadBuffer;
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUTransferBuffer *pTransfer;
    SPostVertexSDL *pVertices;
    // Area of the frame the effect applies to. The PS2 clips the passes with
    // the GS scissor; without it a secondary view's pass covers the whole
    // picture (the one-frame sepia fill when the PIP opens and closes).
    uint32 Viewport[4];
    uint32 lViewWidth;
    uint32 lViewHeight;
    bool bOpen;
    bool bFailed;
};

struct SPostFrameSDL {
    bool bBloom;
    bool bZBufBlend;
    bool bDepthKey;
    bool bLast;
    bool bLastValid;
    bool bRotateLast;
    bool bFinish;
    bool bPcFinish;
    // The PC's blur (ZPostFilterWintelD3D, PC 0x4aaa80): four-tap passes in
    // pixels of the window instead of the PS2's blur in its 512 x 448 picture.
    bool bPcBlur;
    // The window's picture height in target pixels per window pixel (the
    // render scale), for the PC's blur.
    float fPcBlurScale;
    bool bNoise;
    bool bShimmer;
    bool bCurves[POST_PALETTE_COUNT];
    float fDepthBlur;
    float fLastBlur;
    float fFinishBlur;
    float fBloomAmount;
    float fBloomBlur;
    int32 lLastFrameAlpha;
    int32 lDrawFrameAlpha;
    SPostRangeSDL Rotate;
    SPostRangeSDL Shimmer;
    SPostRangeSDL Noise;
    uint32 lNrVertices;
    uint32 Lut[POST_LUT_ROWS][POST_PALETTE_SIZE];
    uint8 NoiseTexture[POST_NOISE_SIZE * POST_NOISE_SIZE];
};

class ZPostFilterSDL : public ZPostFilter {
public:
    ZPostFilterSDL();
    virtual ~ZPostFilterSDL();
    virtual void Update(ZRenderViewBase *pViewBase);
    virtual void SetViewport(uint32 x, uint32 y, uint32 w, uint32 h);
    virtual void Init();
    virtual void UpdateDynamic();
    virtual uint32 *GetRedPalette(uint32 lIndex);
    virtual uint32 *GetGreenPalette(uint32 lIndex);
    virtual uint32 *GetBluePalette(uint32 lIndex);
    virtual uint8 *GetZBufferPalette();
    virtual void UpdateCurvePalettes();
    virtual void SaveScreenShot();

    bool IsDefaultCurvesPalette(uint32 lPaletteIndex);
    void UpdateBlurPalette();
    // Whether pSortList is this filter's bloom list (the static shadow pass
    // leaves its darkening meshes out of it, zoldviewshadowssdl.cpp).
    bool IsBloomSortList(const ZOldDrawSortListBase *pSortList) const { return pSortList == &m_BloomSortList; }
    void CalcNoiseTexture(uint8 *pNoise);
    uint32 GetNoiseRand();
    void PrepareFrame(SPostFrameSDL *pFrame);
    void AddRotateGeometry(SPostFrameSDL *pFrame);
    void AddShimmerGeometry(SPostFrameSDL *pFrame);
    void AddNoiseGeometry(SPostFrameSDL *pFrame);

    uint32 m_RPalette[POST_PALETTE_COUNT][POST_PALETTE_SIZE];
    uint32 m_GPalette[POST_PALETTE_COUNT][POST_PALETTE_SIZE];
    uint32 m_BPalette[POST_PALETTE_COUNT][POST_PALETTE_SIZE];
    uint32 m_BlendAlphaRemap[POST_PALETTE_SIZE];
    uint32 m_BlurPalette[POST_PALETTE_SIZE];
    uint8 m_ZPalette[POST_PALETTE_SIZE];
    float m_pShimmerRands[POST_SHIMMER_RANDS];
    float m_pShimmerRandsDest[POST_SHIMMER_ROWS];
    float m_fRandOffset;
    int32 m_iRandIndex;
    int32 m_iLastRandIndex;
    float m_fShimmerTime;
    uint64 m_lNoiseSeed;
    uint32 m_lNoiseRand;
    bool m_bLastFrameOk;
    bool m_bZBufBlendEnabled;
    SDrawListSDL *m_pList;
    SPostGpuSDL m_Gpu;
    SPostFrameSDL m_Frame;
};

// Releases a mod's custom post-process shader while its device is open; kept
// past the session it was destroyed with the device, and the next session
// released its pipeline and shader on that destroyed device (RenderShutdownSDL).
void PostFilterCustomShaderClose();

#endif
