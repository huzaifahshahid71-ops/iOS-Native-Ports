#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_Z2DFUNCTIONS_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_Z2DFUNCTIONS_H

#include "openblood/engine_types.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/drawing/old/_ps2/spritevertices.h"

class ZPS2Setup;
class ZVifChain1;

class Z2DFunctions {
public:
    struct GS_Buf {
        uint32 uPage;
        uint32 uBufferWidth;
        uint32 uSizeX;
        uint32 uSizeY;
    };

    struct BL_region {
        uint16 pos_x;
        uint16 pos_y;
        uint16 width;
        uint16 height;
    };

    Z2DFunctions();
    void ScissorReset();
    void InitIndex(ZVifChain1 *pChain) const;
    void CopyRegion(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lPageWidth, int32 lSizeX, int32 lSizeY, uint32 lMask, bool bAlphaBlend) const;
    void CopyRegion(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, int32 lSizeX, int32 lSizeY, uint32 lMask, bool bAlphaBlend) const;
    const uint64 GetIndexerClampValue(const int iNrChannelNum) const;
    void PreparePaletteForTransfer(uint32 *pPalette) const;
    void AddPaletteTransfer(ZVifChain1 *pChain, const uint32 *pPalette, uint32 lClut) const;
    void TransferProgram(ZVifChain1 *pChain) const;
    void OffsetFrame(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, uint32 lZPage, uint32 lPageWidth, uint32 lSizeX, uint32 lSizeY, int32 lUOffset, int32 lVOffset, uint32 lMask, bool bAlphaBlend) const;
    void SetDefaultIndexCopyRegs(ZVifChain1 *pChain, uint32 lChannel) const;
    void SetDefaultRegs(ZVifChain1 *pChain, uint32 lColor, bool bPointSampling) const;
    void BuildFillChain(ZVifChain1 *pChain, uint32 lDestFBP, uint32 lZPage, uint32 lMask, bool bUpdateZBuffer) const;
    void BuildIndexCopyChain(ZVifChain1 *pChain, uint32 lSourceFBP, uint32 lDestFBP, uint32 lZPage, uint32 lChannel, uint32 lMask, bool bSourceIsZBuffer) const;
    void CopyDrawBToZBufA(ZVifChain1 *pChain) const;
    void CopyZBufAToDrawB(ZVifChain1 *pChain) const;
    void CopyHalfDrawBToDrawA(ZVifChain1 *pChain) const;
    void CopyDrawAToDrawRGB(ZVifChain1 *pChain) const;
    void FillDraw(ZVifChain1 *pChain, uint32 lColor, uint32 lMask) const;
    void BuildIndexChain(ZVifChain1 *pChain, uint32 lSourceFBP, uint32 lDestFBP, uint32 lZPage, uint32 lSizeX, uint32 lNrPagesX, uint32 lNrPagesY, uint32 lChannel, uint32 lMask, bool bAlphaBlend, bool bSourceIsZBuffer) const;
    void BuildPageListChain(ZVifChain1 *pChain, uint32 lNrPages, unsigned long lFrame, unsigned long lTex, unsigned long lZBuf, uint32 lFlag, bool bAlphaBlend) const;
    void BuildFillChainRegion(ZVifChain1 *pChain, uint32 lDestFBP, uint32 lZPage, uint32 lMask, uint32 lSizeX, uint32 lNrPagesX, uint32 lNrPagesY) const;
    void Init(ZPS2Setup *pSetup);
    void InitScrPass(ZVifChain1 *pChain) const;
    uint32 ExecuteScrPassUV() const;
    uint32 ExecuteIndex() const;
    void AddTextureTransfer(ZVifChain1 *pChain, const void *pIndices, uint32 lSizeX, uint32 lSizeY, uint32 lDest) const;
    void PrepareIndexAddAndRemapPass(ZVifChain1 *pChain, const int iNrChannelNum, const bool bAlphaSet) const;
    void CreateVU1ShimmerChain(ZVifChain1 *pChain, float fSpeed, float fUScale, float fVScale, float fOffset, float fXSize, float fYSize, float *pShimmerRandsDest, float fTexUScale, float fTexVScale, bool bAlphaBlend) const;
    void CreateVU1CopyChain(ZVifChain1 *pChain, uint32 lNrSpritesX, uint32 lNrSpritesY, int32 lPosStartX, int32 lPosStartY, int32 lPosStepX, int32 lPosStepY, float fPosStartU, float fPosStartV, float fPosStepU, float fPosStepV, bool bAlphaBlend) const;
    void CreateVU1CopyChainNoise(ZVifChain1 *pChain, uint32 lNrSpritesX, uint32 lNrSpritesY, int32 lPosStartX, int32 lPosStartY, int32 lPosStepX, int32 lPosStepY, bool bAlphaBlend, float *pCol, float fScale, float fNoiseMin, float fNoiseMax) const;
    void CopyZBufGToDrawA(ZVifChain1 *pChain, const uint32 *pPalette) const;
    void FillRegion(ZVifChain1 *pChain, uint32 lPage, uint32 lPageWidth, int32 lLeft, int32 lRight, int32 lTop, int32 lBottom, uint32 lColor, uint32 lMask, unsigned long uTestSet64, uint32 uZDepth);
    void ScaleFrameToHalf(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, int32 lSourceSizeX, int32 lSourceSizeY, uint32 lMask, bool bAlphaBlend) const;
    void ScaleFrameToDouble(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, int32 lSourceSizeX, int32 lSourceSizeY, uint32 lMask, bool bAlphaBlend) const;
    void ScaleAndShimmerFrameToDouble(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, int32 lSourceSizeX, int32 lSourceSizeY, uint32 lMask, bool bAlphaBlend, float fSpeed, float fUScale, float fVScale, float fOffset, float fXSize, float fYSize, float *pShimmerRandsDest) const;
    void ScaleFrame(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, float fSourceX, float fSourceY, int32 lDestPageWidth, int32 lDestX, int32 lDestY, uint32 lMask, bool bAlphaBlend) const;
    void ScaleFrameBlur(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lPageWidth, float fSourceX, float fSourceY, int32 lDestX, int32 lDestY, uint32 lMask, bool bCompensateForFilter, bool bDecal) const;
    void ScaleRotateFrame(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, float fSourceX, float fSourceY, float fAngleX, float fAngleY, float fScaleX, float fScaleY, int32 lDestX, int32 lDestY, uint32 lMask) const;
    void Blur(ZVifChain1 *pChain, uint32 lPage, int32 lPageWidth, int32 lSizeX, int32 lSizeY, float fAmount, uint32 lMask, float fGain) const;
    void BlurAndRemapToBW(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lPageWidth, int32 lSizeX, int32 lSizeY, float fAmount, const uint32 *pPalette, float fGain) const;
    void DoClassyBlur(ZVifChain1 *pChain, const uint32 uPageDst, const uint32 uBufferWidth, const uint32 uWidth, const uint32 uHeight, float fLevel, bool bRemapToBW, const uint32 *pPalette, bool bDecal) const;
    void Filter121_242_121(ZVifChain1 *pChain, uint32 lPage, int32 lPageWidth, int32 lSizeX, int32 lSizeY, float fPercent, uint32 lMask) const;
    void Filter121_242_121(ZVifChain1 *pChain, const GS_Buf uBuf, const BL_region *region_stack, const int32 iCurPosIndex) const;
    void Shrink(ZVifChain1 *pChain, const GS_Buf uBuf, const BL_region *region_stack, const int32 iCurPosIndex, const bool bFlip, const bool bDecal) const;
    void Magnify(ZVifChain1 *pChain, const GS_Buf uBuf, const BL_region *region_stack, const int32 iCurPosIndex, const bool bFlip, const bool bSkumlerMode, const bool bDecal) const;
    void CopyFrame(ZVifChain1 *pChain, const GS_Buf uBuf, const BL_region dst, const BL_region src, const bool bFlipFrame, const bool bWasShifted, const float fBlend) const;

    uint8 *HalfScreenFrameIncreaseRef() const { return const_cast<uint8 *>(m_HalfScreenFrameIncreaseRef); }
    uint8 *HalfScreenTexIncreaseRef() const { return const_cast<uint8 *>(m_HalfScreenTexIncreaseRef); }

    uint32 m_lPaletteBufferStart;                  // 0x0000
    uint32 m_LinearRGBAPalette[256] __attribute__((aligned(16)));  // 0x0010
    uint32 m_LinearAPalette[256];                  // 0x0410
    uint32 m_ILP_Palette[256];                     // 0x0810
    uint32 m_ILP_Palette_pow[256];                 // 0x0c10
protected:
    bool m_bInitialized;                           // 0x1010
    ZPS2Setup *m_pSetup;                           // 0x1014
    uint32 m_lSizeX;                               // 0x1018
    uint32 m_lSizeY;                               // 0x101c
    uint32 m_lDrawPage;                            // 0x1020
    uint32 m_lDisplayPage;                         // 0x1024
    uint32 m_lZPage;                               // 0x1028
    int32 m_Scissor[4];                            // 0x102c
    uint32 m_LinearRGBAHalfPalette[256] __attribute__((aligned(16)));  // 0x1040
    uint8 m_FrameIncreaseRef[160];                 // 0x1440
    uint8 m_TexIncreaseRef[160];                   // 0x14e0
    uint8 m_HalfScreenFrameIncreaseRef[160];       // 0x1580
    uint8 m_HalfScreenTexIncreaseRef[160];         // 0x1620
};

typedef char check_z2dfunctions_size[(sizeof(void *) != 4 || (sizeof(Z2DFunctions) == 0x16c0)) ? 1 : -1];

extern Z2DFunctions g_2DFunctions;
extern int32 g_bDebugShimmer;

#endif
