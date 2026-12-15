#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_RENDERSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_RENDERSDL_H

#include "engine/drawing/renderbase.h"
#include "engine/drawing/old/_sdl/drawlistsdl.h"

enum {
    RENDER_WIDTH = 512,
    RENDER_HEIGHT = 448,
    RENDER_MAX_FLIP_CALLBACKS = 8
};

struct SFlipCallBack {
    void (*m_pCallBack)(void *pData);
    void *m_pData;
};

class ZRenderSDL : public ZRender {
public:
    ZRenderSDL();
    virtual ~ZRenderSDL();
    virtual bool BeginScene();
    virtual bool EndScene();
    virtual void FadeScreen(float fTime, uint32 lColor);
    virtual void Flip();
    virtual void ToggleMode(int eMode);
    virtual float PixelAspectXY() const;
    virtual void DrawMouse(int iMouse);
    virtual void ProgressBar(float fPercent, uint32 dwColor1, uint32 dwColor2);

    void Init();
    void AddFlipCallBack(void (*pCallBack)(void *pData), void *pData);
    void UpdateFlipCallBacks();
    void WaitForNextFrame();

    // The picture's command buffer, then the present's (GpuSubmitScene).
    void RenderScene();
    void Present();
    void PresentOverlay(float fLeft, float fTop, float fRight, float fBottom, uint32 lColor, uint32 lAlpha);

    SFlipCallBack m_FlipCallBacks[RENDER_MAX_FLIP_CALLBACKS];
    uint32 m_lNrFlipCallBacks;
    bool m_bInScene;
    bool m_bGpu;
    uint64 m_lNextFrameTime;
    SGpuSDL &m_Gpu;
    SDrawListSDL &m_DrawList;
};

SDL_GPUDevice *RenderDeviceSDL();
uint32 RenderFrameRateSDL();
void RenderUpdateFlipCallBacksSDL();
void RenderShutdownSDL();
bool RenderSavePictureSDL(const char *pszPath);
uint8 *RenderReadPictureSDL(uint32 *pWidth, uint32 *pHeight);

#endif
