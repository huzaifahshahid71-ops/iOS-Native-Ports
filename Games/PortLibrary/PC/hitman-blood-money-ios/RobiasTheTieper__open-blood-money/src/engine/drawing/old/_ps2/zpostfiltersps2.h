#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_ZPOSTFILTERSPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_ZPOSTFILTERSPS2_H

#include "openblood/engine_types.h"
#include "engine/drawing/zpostfilters.h"

class ZVifChain1;
class ZPS2Setup;
class ZRenderViewBase;

class ZPostFilterPS2 : public ZPostFilter {
public:
    struct ZPalette {
        uint32 m_Palette[256];
    };

    ZPostFilterPS2();
    virtual ~ZPostFilterPS2();
    virtual void Update(ZRenderViewBase *pViewBase);
    virtual void Init();
    virtual void UpdateDynamic();
    virtual uint32 *GetRedPalette(uint32 lIndex);
    virtual uint32 *GetGreenPalette(uint32 lIndex);
    virtual uint32 *GetBluePalette(uint32 lIndex);
    virtual uint8 *GetZBufferPalette();
    virtual void UpdateCurvePalettes();
    uint32 GetTempPage(uint32 lBufferIndex) const;
    virtual void SaveScreenShot();

    void BeginUpdate();
    void EndUpdate();
    void MakeDrawBackup();
    bool RestoreDrawBackup(uint32 lDestFBP);
    void UpdateBlurPalette();
    void CalcNoiseTexture();
    bool IsDefaultCurvesPalette(uint32 lPaletteIndex);
    void PreparePaletteForTransfer(ZPalette *pPalette, uint32 *pDest);
    void ApplyCurvesFilter(uint32 lPaletteIndex, uint32 lSourceFBP, uint32 lDestFBP, uint32 lNrPagesX, uint32 lNrPagesY);

    ZVifChain1 *m_pChain; // 0x28f0
    ZPS2Setup *m_pSetup; // 0x28f4
    float m_fRandOffset; // 0x28f8
    int m_iRandIndex; // 0x28fc
    float m_pShimmerRands[31]; // 0x2900
    int m_iLastRandIndex; // 0x297c
    float m_fShimmerTime; // 0x2980
    unsigned char unknown_2984[0x7c];
    float m_pShimmerRandsDest[32]; // 0x2a00
    ZPalette m_RPalette[4]; // 0x2a80
    ZPalette m_GPalette[4]; // 0x3a80
    ZPalette m_BPalette[4]; // 0x4a80
    ZPalette m_BlendAlphaRemap; // 0x5a80
    ZPalette m_BlurPalette; // 0x5e80
    ZPalette m_PalTransferRGB[3][4]; // 0x6280
    ZPalette m_PalTransferAlpha; // 0x9280
    ZPalette m_PalTransferBlur; // 0x9680
    uint8 m_ZPalette[256]; // 0x9a80
    uint32 m_NoisePalette[256]; // 0x9b80
    uint8 m_NoiseTexture[4096]; // 0x9f80
    bool m_bLastFrameOk; // 0xaf80
    bool m_bZBufBlendEnabled; // 0xaf81
    unsigned char unknown_af82[0x7e];
};

typedef char check_zpostfilterps2_size[(sizeof(ZPostFilterPS2) == 0xb000) ? 1 : -1];

#endif
