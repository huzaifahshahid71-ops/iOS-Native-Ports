#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_RENDERPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_RENDERPS2_H

#include "openblood/engine_types.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/old/_ps2/ZPS2Setup.h"
#include "engine/zstdlib/zstackarray.h"

class ZVifChain0;
class ZVifChain1;
class ZGifChain;
class BlkMem;
class ZTexturePS2;

typedef void (*FLIPCALLBACK)(void *pData);

struct ZFlipCallBack {
    FLIPCALLBACK m_CallBack;
    void *m_pData;
};

// m_lMode (0x31c) lives in the tail padding of ZRender, whose header ends at 0x320.
class ZRenderPS2 : public ZRender {
public:
    ZRenderPS2(long hInstance, void *ParenthWnd);
    virtual ~ZRenderPS2();
    virtual void SetCopyToFrontAlpha(uint32 lAlpha);
    virtual bool BeginScene();
    virtual bool EndScene();
    virtual void AllocateDrawBuffers();
    virtual void FreeDrawBuffers();
    virtual void InvalidateDraw();
    virtual void FadeScreen(float fTime, uint32 lColor);
    virtual void Flip();
    virtual void DrawMemory(uint32 lData);
    virtual void ToggleMode(int eMode);
    virtual float PixelAspectXY() const;
    virtual void DrawMouse(int Restore);
    virtual void ProgressBar(float fPercent, uint32 dwColor1, uint32 dwColor2);
    virtual void UpdateShortCuts();
    virtual void ResetTimes();
    virtual void AddDrawList(ZCAMERA *ZCamPtr, BlkMem *pBlkMem);
    virtual void OnKeyDown(int32 nVirtKey);
    virtual void OnKeyUp(int32 nVirtKey);
    virtual void OnChar(char chCharCode);
    virtual void ConsoleDraw();
    virtual void PlotStatCounters();
    virtual void DrawMemoryDisplayText(uint32 lNrMemoryBlocks, uint32);
    virtual void DrawMemoryDisplay(ZVifChain1 *pVifDrawChain, const uint16 *pMemoryBlocksUsed, uint32 lNrMemoryBlocks, uint32);
    virtual void SetChainSizes(uint32 lVifDrawChainSize, uint32 lGifTextureChainSize, uint32 lLightChainSize);
    virtual void Init();
    virtual void OnSize(int32 sx, int32 sy);
    virtual void OnPaint(uint32 hdc);
    virtual void FreeDMAChains();
    virtual void AllocateDMAChains();
    virtual void GetDisplayOffset(int32 &dx, int32 &dy);
    virtual void SetDisplayOffset(int32 dx, int32 dy);
    virtual void MakeMe(void *Parent);

    using ZRender::DrawMemory;
    using ZRender::PlotStatCounters;

    void WaitVU0Done();
    void WaitVU1Done();
    void ExecuteVU0Lists();
    void ExecuteDrawLists();
    void PrepareLightChainBuild();
    void CloseUpLightChainBuild();
    void BeginGifChain();
    void EndGifChain();
    void BackupFrontBuffer(uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY);
    void RestoreFrontBuffer(uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY);
    void DrawFrontSprite(ZTexturePS2 *pTexture, uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY, float *vUVTopLeft, float *vUVBottomRight);
    void ParseConfiguration();
    void AddFlipCallBack(FLIPCALLBACK pCallBack, void *pData);
    void UpdateFlipCallBacks();

    // Debug render modes, named after the locals that test them: UpdateLight's
    // bDisableLight is mode 1 and CalcGSRegs' bForceWireframe mode 2. The
    // constructor sets mode 0 and nothing in the release build changes it.
    enum {
        RENDERMODE_NORMAL = 0,
        RENDERMODE_NO_LIGHTING = 1,
        RENDERMODE_WIREFRAME = 2
    };
    uint32 m_lMode;
    uint32 m_lVU1EndTime; // 0x320
    bool m_bScreenShotEnabled; // 0x324
    unsigned char unknown_325[0x3];
    float *m_pCameraToScreenMatrix; // 0x328
    unsigned char unknown_32c[0x4];
    ZPS2Setup m_Setup; // 0x330
    ZPS2Setup *GetSetup() { return &m_Setup; }
    uint32 m_lVifDrawChainSize; // 0x430
    uint32 m_lGifTextureChainSize; // 0x434
    uint32 m_lLightChainSize; // 0x438
    ZVifChain1 *m_pVifDrawChain1; // 0x43c
    ZGifChain *m_pGifTextureChain1; // 0x440
    ZVifChain1 *m_pVifDrawChain2; // 0x444
    ZGifChain *m_pGifTextureChain2; // 0x448
    ZVifChain1 *m_pVifDrawChain; // 0x44c
    ZGifChain *m_pGifTextureChain; // 0x450
    uint32 m_iNumColsInOutBuf; // 0x454
    void *m_pPrevTagSet; // 0x458
    int m_iTagColCount; // 0x45c
    ZVifChain0 *m_pLightChain; // 0x460
    uint32 m_lNrVU1Chunks; // 0x464
    uint32 m_lNrSprites; // 0x468
    uint32 m_lNrSpritesArray; // 0x46c
    bool m_bInScene; // 0x470
    unsigned char unknown_471[0x3];
    ZStackArray<8, ZFlipCallBack> m_FlipCallBacks; // 0x474
    unsigned char unknown_4b8[0x8];
    float m_GifSetRegs[24]; // 0x4c0
    uint32 m_lCopyToFrontAlpha; // 0x520
    unsigned char unknown_524[0xc];
    uint32 m_ReceiverPalette[256]; // 0x530
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zrenderps2_mode_offset[((unsigned int)&((ZRenderPS2 *)0)->m_lMode == 0x31c) ? 1 : -1];
typedef char check_zrenderps2_time_offset[((unsigned int)&((ZRenderPS2 *)0)->m_lVU1EndTime == 0x320) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_zrenderps2_size[(sizeof(void *) != 4 || (sizeof(ZRenderPS2) == 0x930)) ? 1 : -1];
#endif

extern ZPS2Setup *g_jrsetup;

#endif
