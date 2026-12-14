#include "engine/drawing/old/_ps2/zpostfiltersps2.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/drawing/old/_ps2/zoldviewps2.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/old/_ps2/z2dfunctions.h"
#include "engine/system/sync.h"
#include "openblood/crt.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/system/_ps2/ps2registers.h"

uint8 g_PalSwizzle[256] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
    0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77,
    0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
    0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
    0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f,
    0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7,
    0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf, 0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf,
    0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7,
    0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf, 0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf,
    0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7,
    0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff
};
extern "C" float fmodf(float x, float y);
extern "C" uint32 IsDefaultPaletteAsm(const uint32 *pBluePalette, const uint32 *pGreenPalette, const uint32 *pRedPalette);
extern "C" void PrepareForTransfer(uint32 *pTransfer, ZPostFilterPS2::ZPalette *pPalette, const uint8 *pSwizzle);
extern "C" void CalcBlurPalette(uint32 *pPalette, float ny_a, float precalc_invfsa, float precalc_invfba, float fFinishSelectAmount);
extern "C" int DIntr();
extern "C" int EIntr();

enum EPostFilterScratchpad {
    SPR_PALETTE_START = 0x70000000,
    SPR_PALETTE_BLUR = 0x70000400
};

// 0x0028b5ac: ZPostFilterPS2::ZPostFilterPS2 (208 bytes)
ZPostFilterPS2::ZPostFilterPS2() {
    m_fRandOffset = 0.0f;
    m_iRandIndex = 0;
    m_bLastFrameOk = false;
    m_bZBufBlendEnabled = false;
    m_fShimmerTime = 0.0f;
    m_pSetup = &static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst)->m_Setup;
    m_iLastRandIndex = -1;
    float *pShimmerRand = m_pShimmerRands;
    int r = 30;
    while (r >= 0) {
        *pShimmerRand = static_cast<float>(rand()) * 2.0f / 2147483648.0f - 1.0f + 1.5f;
        pShimmerRand++;
        r--;
    }
}

// 0x0028b67c: ZPostFilterPS2::~ZPostFilterPS2 (36 bytes)
ZPostFilterPS2::~ZPostFilterPS2() {}

// 0x0028b6a0: ZPostFilterPS2::~ZPostFilterPS2 (52 bytes)

// 0x0028b6d4: ZPostFilterPS2::UpdateDynamic (744 bytes)
void ZPostFilterPS2::UpdateDynamic() {
    uint32 *pDest = reinterpret_cast<uint32 *>(SPR_PALETTE_START);
    uint32 i;
    for (i = 0; i != 4; i++) {
        PreparePaletteForTransfer(&m_RPalette[i], pDest);
        pDest += sizeof(ZPalette) / sizeof(uint32);
    }
    for (i = 0; i != 4; i++) {
        PreparePaletteForTransfer(&m_GPalette[i], pDest);
        pDest += sizeof(ZPalette) / sizeof(uint32);
    }
    for (i = 0; i != 4; i++) {
        PreparePaletteForTransfer(&m_BPalette[i], pDest);
        pDest += sizeof(ZPalette) / sizeof(uint32);
    }
    DIntr();
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_MADR) = reinterpret_cast<uint32>(m_PalTransferRGB);
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_SADR) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_QWC) = sizeof(m_PalTransferRGB) / 16;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_CHCR_STR;
    ZSyncMemory();
    EIntr();
    PreparePaletteForTransfer(&m_BlendAlphaRemap, reinterpret_cast<uint32 *>(SPR_PALETTE_START));
    PreparePaletteForTransfer(&m_BlurPalette, reinterpret_cast<uint32 *>(SPR_PALETTE_BLUR));
    DIntr();
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_MADR) = reinterpret_cast<uint32>(&m_PalTransferAlpha);
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_SADR) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_QWC) = (sizeof(m_PalTransferAlpha) + sizeof(m_PalTransferBlur)) / 16;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_CHCR_STR;
    ZSyncMemory();
    EIntr();
    if (m_fHeatShimmerSpeed != 0.0f) {
        float fYSize = static_cast<float>(m_pSetup->GetDrawBufferY()) * (1.01f - m_fHeatShimmerVScale);
        float fPeriod = fYSize * 32.0f;
        m_fShimmerTime = m_fShimmerTime + g_pSysInterface->DeltaFrameTime;
        m_fShimmerTime = fmodf(m_fShimmerTime, fPeriod);
        float fD = m_fHeatShimmerSpeed * m_fShimmerTime * 1000.0f;
        int iC = static_cast<int>(fD / fYSize);
        m_iRandIndex = iC;
        m_fRandOffset = static_cast<float>(iC) * fYSize - fD;
        if (m_iLastRandIndex != iC) {
            for (int i = 0; i < 32; i++) {
                m_pShimmerRandsDest[i] = m_pShimmerRands[(iC + i) % 31];
            }
            m_iLastRandIndex = iC;
        }
    } else {
        m_fShimmerTime = 0.0f;
    }
}

// 0x0028b9bc: ZPostFilterPS2::Init (240 bytes)
void ZPostFilterPS2::Init() {
    ZPostFilter::Init();
    uint32 i;
    for (uint32 b = 0; b != 4; b++) {
        for (i = 0; i != 256; i++) {
            m_RPalette[b].m_Palette[i] = i;
            m_GPalette[b].m_Palette[i] = i << 8;
            m_BPalette[b].m_Palette[i] = i << 16;
        }
    }
    for (i = 0; i != 256; i++) {
        m_BlendAlphaRemap.m_Palette[255 - i] = 0;
        m_ZPalette[i] = 0;
        m_BlurPalette.m_Palette[i] = (i << 24) | (i << 16) | (i << 8) | i;
        m_NoisePalette[i] = (i << 16) | (i << 8) | i | (i << 24);
    }
    m_bLastFrameOk = false;
}

// 0x0028baac: ZPostFilterPS2::UpdateBlurPalette (84 bytes)
void ZPostFilterPS2::UpdateBlurPalette() {
    float ny_a = m_fFinishBlendAmount * 255.0f - 255.0f;
    float precalc_invfsa = 1.0f - m_fFinishSelectAmount;
    float precalc_invfba = 1.0f / m_fFinishBlendAmount;
    CalcBlurPalette(m_BlurPalette.m_Palette, ny_a, precalc_invfsa, precalc_invfba, m_fFinishSelectAmount);
}

// 0x0028bb00: ZPostFilterPS2::UpdateCurvePalettes (116 bytes)
void ZPostFilterPS2::UpdateCurvePalettes() {
    m_bZBufBlendEnabled = false;
    int i = 0;
    uint32 *pBlend = m_BlendAlphaRemap.m_Palette;
    do {
        if (*pBlend++)
            m_bZBufBlendEnabled = true;
        // The Z palette holds a per-depth blend strength in its low seven
        // bits; half of it becomes the alpha byte of the remapped entry.
        m_BlendAlphaRemap.m_Palette[255 - i] = (m_ZPalette[i] >> 1) << 24;
        i++;
    } while (i != 256);
}

// 0x0028bb74: ZPostFilterPS2::RestoreDrawBackup (412 bytes)
bool ZPostFilterPS2::RestoreDrawBackup(uint32 lDestFBP) {
    if (!m_bLastFrameOk)
        return false;
    uint32 lDisplayPage = m_pSetup->GetDisplayBufferPage();
    const uint32 lSizeY = m_pSetup->GetDrawBufferY();
    const uint32 lSizeX = m_pSetup->GetDrawBufferX();
    g_2DFunctions.InitIndex(m_pChain);
    uint32 lNrPagesX = ((lSizeX >> 1) + 63) >> 6;
    uint32 lNrPagesY = ((lSizeY >> 1) + 31) >> 5;
    const uint32 uNumPages = lNrPagesX * lNrPagesY;
    uint32 lDPage1 = lDisplayPage + uNumPages;
    uint32 lDPage2 = lDisplayPage + uNumPages * 2;
    g_2DFunctions.AddPaletteTransfer(m_pChain, g_2DFunctions.m_LinearRGBAPalette, 0xffffffff);
    g_2DFunctions.SetDefaultIndexCopyRegs(m_pChain, 3);
    g_2DFunctions.BuildIndexChain(m_pChain, lDisplayPage, lDestFBP, 0, 0x100, uNumPages, 1, 3, 0xffffff00, false, false);
    g_2DFunctions.BuildIndexChain(m_pChain, lDPage1, lDestFBP, 0, 0x100, uNumPages, 1, 3, 0xffff00ff, false, false);
    g_2DFunctions.BuildIndexChain(m_pChain, lDPage2, lDestFBP, 0, 0x100, uNumPages, 1, 3, 0xff00ffff, false, false);
    return true;
}

// 0x0028bd10: ZPostFilterPS2::GetTempPage (108 bytes)
uint32 ZPostFilterPS2::GetTempPage(uint32 lBufferIndex) const {
    uint32 lZPage = m_pSetup->GetTempBufferStart() >> 11;
    uint32 lNrPagesX = ((m_pSetup->GetDrawBufferX() >> 1) + 63) >> 6;
    uint32 lNrPagesY = ((m_pSetup->GetDrawBufferY() >> 1) + 31) >> 5;
    uint32 lPage = lZPage + lNrPagesX;
    if (lBufferIndex != 1) {
        lPage = lZPage;
        if (lBufferIndex != 0) {
            lPage = lZPage + (lNrPagesX << 1) * lNrPagesY;
            if (lBufferIndex != 2) {
                lPage += lNrPagesX;
                if (lBufferIndex != 3) {
                    ZDebugBreak();
                }
            }
        }
    }
    return lPage;
}

static const float BLEND_ANGLE_EPSILON = 0.0001220703125f;
static const float BLEND_ANGLE_MAX = 359.9998779296875f;
static const float BLEND_ZOOM_MIN = 0.9998779296875f;
static const float DEGREES_TO_RADIANS = 0.01745329052209854f;

static inline bool IsNullAngle(float fAngle) {
    if (fAngle < BLEND_ANGLE_EPSILON)
        return true;
    return fAngle > BLEND_ANGLE_MAX;
}

// 0x0028bd7c: ZPostFilterPS2::MakeDrawBackup (896 bytes)
void ZPostFilterPS2::MakeDrawBackup() {
    m_bLastFrameOk = true;
    uint32 lSizeX = m_pSetup->GetDrawBufferX();
    uint32 lSizeY = m_pSetup->GetDrawBufferY();
    uint32 lNrPagesX = ((lSizeX >> 1) + 63) >> 6;
    uint32 lNrPagesY = ((lSizeY >> 1) + 31) >> 5;
    uint32 lDrawPage = m_pSetup->GetDrawBufferPage();
    uint32 lTempPage = m_pSetup->GetTexturePage();
    uint32 lDisplayPage = m_pSetup->GetDisplayBufferPage();
    g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, false);
    if (!IsNullAngle(m_fLastBlendAngleX) || !IsNullAngle(m_fLastBlendAngleY) || m_fLastBlendZoomX < BLEND_ZOOM_MIN || m_fLastBlendZoomY < BLEND_ZOOM_MIN) {
        lTempPage = GetTempPage(3);
        g_2DFunctions.ScaleRotateFrame(m_pChain, lDrawPage, lTempPage, 0x200, 0x100, lSizeX, lSizeY, m_fLastBlendAngleX * DEGREES_TO_RADIANS, m_fLastBlendAngleY * DEGREES_TO_RADIANS, m_fLastBlendZoomX, m_fLastBlendZoomY, lSizeX >> 1, lSizeY >> 1, 0);
    } else {
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, false);
        g_2DFunctions.ScaleFrameToHalf(m_pChain, lDrawPage, lTempPage, 0x200, 0x100, lSizeX, lSizeY, 0, false);
    }
    g_2DFunctions.InitIndex(m_pChain);
    const uint32 uNumPages = lNrPagesX * lNrPagesY;
    uint32 lDPage1 = lDisplayPage + uNumPages;
    uint32 lDPage2 = lDisplayPage + uNumPages * 2;
    g_2DFunctions.AddPaletteTransfer(m_pChain, g_2DFunctions.m_LinearRGBAPalette, 0xffffffff);
    g_2DFunctions.SetDefaultIndexCopyRegs(m_pChain, 0);
    g_2DFunctions.BuildIndexChain(m_pChain, lTempPage, lDisplayPage, 0, 0x100, uNumPages, 1, 0, 0xffffff, false, false);
    g_2DFunctions.SetDefaultIndexCopyRegs(m_pChain, 1);
    g_2DFunctions.BuildIndexChain(m_pChain, lTempPage, lDPage1, 0, 0x100, uNumPages, 1, 1, 0xffffff, false, false);
    g_2DFunctions.SetDefaultIndexCopyRegs(m_pChain, 2);
    g_2DFunctions.BuildIndexChain(m_pChain, lTempPage, lDPage2, 0, 0x100, uNumPages, 1, 2, 0xffffff, false, false);
}

// 0x0028c0fc: ZPostFilterPS2::BeginUpdate (8 bytes)
void ZPostFilterPS2::BeginUpdate() {}

// One VIF direct-transfer packet: the DMA tag whose transfer size EndPacket
// patches in, the VIF codes that flush the VU1 program and start a three
// quadword direct transfer, then the GIF tag and its register writes.
struct ZPostFilterPacket {
    uint32 m_lDmaTag;      // 0x00
    uint32 m_lDmaTagData;  // 0x04
    uint64 m_llVifCodes;   // 0x08 VIFCODE FLUSH, VIFCODE DIRECT(3)
    uint64 m_llGifTag;     // 0x10
    uint64 m_llGifRegs;    // 0x18
    uint64 m_llGifData[4]; // 0x20
};

static const uint64 VIF_FLUSH_DIRECT_7 = 0x5000000711000000;
static const uint64 VIF_DIRECT_2 = 0x5000000200000000;
static const uint64 GIF_TAG_AD_1 = 0x1000000000008001;
static const uint64 GIF_TAG_AD_2 = 0x1000000000008002;
static const uint64 GIF_TAG_AD_3 = 0x1000000000008003;
static const uint64 GIF_TAG_AD_6 = 0x1000000000008006;
static const uint64 BLOOM_TEX0_FORMAT = 0xea8a00000;
static const uint64 NOISE_TEX0_FORMAT = 0x2000000599304000;
static const uint64 NOISE_CLAMP_64X64 = 0xfc000fc000;
static const uint64 FRAME_MASK_ALPHA = 0xff00000000000000;
static const uint64 ALPHA_FIX_128 = 0x8000000000;
static const uint64 FINISH_SELECT_COLOR = 0x3f800000800f4b26;
static const uint64 FINISH_NEUTRAL_COLOR = 0x3f80000080808080;
static const uint64 TEST_ALPHA_ALWAYS = 0x3c000;

// 0x0028c104: ZPostFilterPS2::EndUpdate (212 bytes)
void ZPostFilterPS2::EndUpdate() {
    g_2DFunctions.ScissorReset();
    ZVifChain1 *pChain = m_pChain;
    pChain->BeginPacket();
    ZPostFilterPacket *pPacket = reinterpret_cast<ZPostFilterPacket *>(pChain->Current());
    pPacket->m_lDmaTag = DMATAG_CNT;
    pPacket->m_lDmaTagData = 0;
    pPacket->m_llVifCodes = VIF_FLUSH_DIRECT_3;
    pPacket->m_llGifTag = GIF_TAG_AD_2;
    pPacket->m_llGifRegs = GIF_REG_AD;
    pPacket->m_llGifData[0] = FINISH_NEUTRAL_COLOR;
    pPacket->m_llGifData[1] = GS_REG_RGBAQ;
    pPacket->m_llGifData[2] = 0;
    pPacket->m_llGifData[3] = GS_REG_TEXFLUSH;
    pChain->SetCurrent(reinterpret_cast<unsigned char *>(pPacket) + sizeof(ZPostFilterPacket));
    pChain->EndPacket();
}

// 0x0028c1d8: ZPostFilterPS2::Update (5320 bytes)
void ZPostFilterPS2::Update(ZRenderViewBase *pViewBase) {
    ZOldViewPS2 *pViewPS2 = static_cast<ZOldViewPS2 *>(pViewBase);
    bool bFinishEnabled = false;
    bool bBloomEnabled = false;
    bool bLastEnabled = false;
    bool bNoiseEnabled = false;
    bool bZBufBlendEnabled = m_bZBufBlendEnabled;
    if (m_ZBlurSortList.Count())
        bZBufBlendEnabled = true;
    if (m_fFinishBlendAmount != 0.0f)
        bFinishEnabled = true;
    if (m_fLastBlendAmountLastBuffer != 0.0f)
        bLastEnabled = true;
    if (m_BloomSortList.Count() && m_fBloomAmount != 0.0f)
        bBloomEnabled = true;
    if (m_fNoiseMax != 0.0f)
        bNoiseEnabled = true;
    BeginUpdate();
    UpdateBlurPalette();
    const int32 lDrawX = m_pSetup->GetDrawBufferX();
    const int32 lDrawY = m_pSetup->GetDrawBufferY();
    int32 lTempX = lDrawX >> 1;
    int32 lTempY = lDrawY >> 1;
    uint32 lDrawPage = m_pSetup->GetDrawBufferPage();
    uint32 lTempDrawPage = m_pSetup->GetTempBufferPage();
    uint32 lTexturePage = m_pSetup->GetTexturePage();
    g_2DFunctions.TransferProgram(m_pChain);
    if (bBloomEnabled) {
        g_2DFunctions.InitIndex(m_pChain);
        g_2DFunctions.SetDefaultRegs(m_pChain, 0, true);
        g_2DFunctions.BuildFillChainRegion(m_pChain, lTempDrawPage, 0, 0, lDrawX, lDrawX >> 6, (lTempY + 31) >> 5);
        pViewPS2->TextureSync(m_pChain);
        pViewPS2->BeginDraw(&m_BloomSortList);
        pViewPS2->Draw();
        pViewPS2->EndDraw();
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_2);
        pViewPS2->SetFrameBuffer(m_pChain, 0xff000000);
        m_pChain->EndPacket();
        g_2DFunctions.TransferProgram(m_pChain);
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, false);
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_4);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_3);
        m_pChain->AddReg(GS_REG_TEX0_2, (static_cast<uint64>(lDrawX / 64) << 14) | static_cast<uint64>(lTempDrawPage << 5) | BLOOM_TEX0_FORMAT);
        m_pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lDrawX / 64) << 16) | lTempDrawPage | FRAME_MASK_ALPHA);
        m_pChain->AddReg(GS_REG_CLAMP_2, (static_cast<uint64>(lDrawY - 1) << 34) | (static_cast<uint64>(lDrawX - 1) << 14) | 0xa);
        m_pChain->EndPacket();
        g_2DFunctions.CreateVU1CopyChain(m_pChain, lDrawX >> 6, lDrawY >> 5, 0, 0, 0x200, 0x100, 16.0f, 16.0f, 1024.0f, 512.0f, false);
        g_2DFunctions.Blur(m_pChain, lTempDrawPage, lDrawX, lTempX, lTempY, m_fBloomBlurriness, 0, m_fBloomAmount * 2.0f);
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, false);
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
        m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0x68);
        m_pChain->EndPacket();
        g_2DFunctions.ScaleFrameToDouble(m_pChain, lTempDrawPage, lDrawPage, lDrawX, lDrawX, lTempX, lTempY, 0xff000000, true);
        pViewPS2->m_bDrawAlphaZero = false;
    }
    if (!m_bFirstPersonOnlyInBuffer1 && m_1stPersonEndLayer.Count()) {
        pViewPS2->TextureSync(m_pChain);
        pViewPS2->BeginDraw(&m_1stPersonEndLayer);
        pViewPS2->m_bFirstPersonZClear = true;
        pViewPS2->Draw();
        pViewPS2->m_bFirstPersonZClear = false;
        pViewPS2->EndDraw();
        g_2DFunctions.TransferProgram(m_pChain);
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, true);
        pViewPS2->m_bDrawAlphaZero = false;
    }
    if (bZBufBlendEnabled) {
        g_2DFunctions.InitIndex(m_pChain);
        g_2DFunctions.FillDraw(m_pChain, m_PalTransferAlpha.m_Palette[255], 0x00ffffff);
        if (m_ZBlurSortList.Count()) {
            pViewPS2->BeginDraw(&m_ZBlurSortList);
            pViewPS2->Draw();
            pViewPS2->EndDraw();
            g_2DFunctions.TransferProgram(m_pChain);
        } else {
            g_2DFunctions.CopyZBufGToDrawA(m_pChain, m_PalTransferAlpha.m_Palette);
        }
    }
    if (m_bFirstPersonOnlyInBuffer1 && m_1stPersonEndLayer.Count()) {
        pViewPS2->TextureSync(m_pChain);
        uint32 lRemMask = pViewPS2->m_lRGBAMask;
        pViewPS2->m_lRGBAMask = 0;
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
        m_pChain->AddReg(GS_REG_FBA_1, 1);
        m_pChain->EndPacket();
        pViewPS2->BeginDraw(&m_1stPersonEndLayer);
        pViewPS2->Draw();
        pViewPS2->EndDraw();
        g_2DFunctions.TransferProgram(m_pChain);
        pViewPS2->m_bDrawAlphaZero = false;
        pViewPS2->m_lRGBAMask = lRemMask;
        g_2DFunctions.InitIndex(m_pChain);
        g_2DFunctions.SetDefaultRegs(m_pChain, 0, true);
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_2);
        m_pChain->AddReg(GS_REG_FBA_1, 0);
        m_pChain->AddReg(GS_REG_TEST_2, TEST_ALPHA_ALWAYS);
        m_pChain->EndPacket();
        g_2DFunctions.BuildFillChain(m_pChain, lDrawPage, 0, 0x00ffffff, false);
    }
    uint32 lTempPage0 = GetTempPage(0);
    if (bZBufBlendEnabled || bLastEnabled) {
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, false);
        g_2DFunctions.ScaleFrameToHalf(m_pChain, lDrawPage, lTempPage0, 0x200, 0x200, lDrawX, lDrawY, 0, false);
    }
    if (bZBufBlendEnabled) {
        uint32 lTempPage = GetTempPage(3);
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, true);
        if (IsDefaultCurvesPalette(1)) {
            g_2DFunctions.CopyRegion(m_pChain, lTempPage0, lTempPage, 0x200, lTempX, lTempY, 0, false);
            g_2DFunctions.Blur(m_pChain, lTempPage, 0x200, lTempX, lTempY, m_fDepthBlur, 0, 1.0f);
        } else {
            ApplyCurvesFilter(1, lTempPage0, lTempPage, (lTempX + 63) >> 6, (lTempY + 31) >> 5);
            g_2DFunctions.Blur(m_pChain, lTempPage, 0x200, lTempX, lTempY, m_fDepthBlur, 0, 1.0f);
        }
    }
    if (!IsDefaultCurvesPalette(0)) {
        ApplyCurvesFilter(0, lDrawPage, lDrawPage, lDrawX / 64, lDrawY / 32);
    }
    bool bTemp0MatchingDraw = false;
    if (bZBufBlendEnabled) {
        uint32 lTempPage = GetTempPage(3);
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, false);
        m_pChain->BeginCntPacket(VIF_DIRECT_2);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
        m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0x54);
        m_pChain->EndPacket();
        if (m_fHeatShimmerSpeed != 0.0f) {
            float fXSize = 32.0f;
            float fYSize = static_cast<float>(m_pSetup->GetDrawBufferY()) * (1.01f - m_fHeatShimmerVScale);
            g_2DFunctions.ScaleAndShimmerFrameToDouble(m_pChain, lTempPage, lDrawPage, 0x200, 0x200, lTempX, lTempY, 0xff000000, true,
                m_fHeatShimmerSpeed, m_fHeatShimmerUScale, 1.01f - m_fHeatShimmerVScale, m_fRandOffset, fXSize, fYSize, m_pShimmerRandsDest);
        } else {
            g_2DFunctions.ScaleFrameToDouble(m_pChain, lTempPage, lDrawPage, 0x200, 0x200, lTempX, lTempY, 0xff000000, true);
        }
        g_2DFunctions.ScaleFrameToHalf(m_pChain, lDrawPage, lTempPage0, 0x200, 0x200, lDrawX, lDrawY, 0, false);
        bTemp0MatchingDraw = true;
    }
    if (bLastEnabled) {
        uint32 lTempPage = GetTempPage(1);
        bool bDefault = IsDefaultCurvesPalette(2);
        if (!bDefault)
            lTempPage = GetTempPage(2);
        if (RestoreDrawBackup(lTexturePage)) {
            g_2DFunctions.CopyRegion(m_pChain, lTexturePage, lTempPage, 0x100, 0x200, lTempX, lTempY, 0, false);
            uint32 lTempPage1 = GetTempPage(1);
            if (!bDefault)
                ApplyCurvesFilter(2, lTempPage, lTempPage1, (lTempX + 63) >> 6, (lTempY + 31) >> 5);
            g_2DFunctions.Blur(m_pChain, lTempPage1, 0x200, lTempX, lTempY, m_fLastBlur, 0, 1.0f);
            int32 lLastFrameAlpha = static_cast<int32>(m_fLastBlendAmountLastBuffer * 128.5f);
            int32 lDrawFrameAlpha = static_cast<int32>(m_fLastBlendAmountFrameBuffer * 128.5f);
            int32 lColor = (lLastFrameAlpha << 16) | (lLastFrameAlpha << 8) | lLastFrameAlpha;
            g_2DFunctions.SetDefaultRegs(m_pChain, lColor, false);
            m_pChain->BeginCntPacket(VIF_DIRECT_2);
            m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
            m_pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(lDrawFrameAlpha) << 32) | 0x29);
            m_pChain->EndPacket();
            g_2DFunctions.ScaleFrameToDouble(m_pChain, lTempPage1, lDrawPage, 0x200, 0x200, lTempX, lTempY, 0xff000000, true);
        }
        MakeDrawBackup();
    } else {
        m_bLastFrameOk = false;
    }
    if (bFinishEnabled) {
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, false);
        if (!bTemp0MatchingDraw) {
            g_2DFunctions.ScaleFrameToHalf(m_pChain, lDrawPage, lTempPage0, 0x200, 0x200, lDrawX, lDrawY, 0, false);
        }
        uint32 lTempPage = GetTempPage(2);
        bool bDefault = IsDefaultCurvesPalette(3);
        if (!bDefault) {
            m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
            m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
            m_pChain->AddReg(GS_REG_RGBAQ, FINISH_SELECT_COLOR);
            m_pChain->EndPacket();
            g_2DFunctions.CopyRegion(m_pChain, lTempPage0, lTempPage, 0x200, lTempX, lTempY, 0xff000000, false);
            m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
            m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
            m_pChain->AddReg(GS_REG_RGBAQ, FINISH_NEUTRAL_COLOR);
            m_pChain->EndPacket();
            const int uNrPagesHorz = (lTempX + 63) >> 6;
            const int uNrPagesVert = (lTempY + 31) >> 5;
            g_2DFunctions.InitIndex(m_pChain);
            g_2DFunctions.AddPaletteTransfer(m_pChain, g_2DFunctions.m_LinearRGBAPalette, 0xffffffff);
            g_2DFunctions.PrepareIndexAddAndRemapPass(m_pChain, 0, true);
            g_2DFunctions.BuildIndexChain(m_pChain, lTempPage, lTempPage, 0, 0x200, uNrPagesHorz, uNrPagesVert, 0, 0xff00ffff, true, false);
            g_2DFunctions.PrepareIndexAddAndRemapPass(m_pChain, 1, false);
            g_2DFunctions.BuildIndexChain(m_pChain, lTempPage, lTempPage, 0, 0x200, uNrPagesHorz, uNrPagesVert, 1, 0xff00ffff, true, false);
            g_2DFunctions.AddPaletteTransfer(m_pChain, m_PalTransferBlur.m_Palette, 0xffffffff);
            g_2DFunctions.PrepareIndexAddAndRemapPass(m_pChain, 2, false);
            g_2DFunctions.BuildIndexChain(m_pChain, lTempPage, lTempPage, 0, 0x200, uNrPagesHorz, uNrPagesVert, 2, 0xff000000, false, false);
            g_2DFunctions.Blur(m_pChain, lTempPage, 0x200, lTempX, lTempY, m_fFinishBlur, 0, 1.0f);
            g_2DFunctions.InitIndex(m_pChain);
            g_2DFunctions.AddPaletteTransfer(m_pChain, g_2DFunctions.m_LinearRGBAPalette, 0xffffffff);
            g_2DFunctions.PrepareIndexAddAndRemapPass(m_pChain, 0, false);
            g_2DFunctions.BuildIndexChain(m_pChain, lTempPage, lTempPage, 0, 0x200, uNrPagesHorz, uNrPagesVert, 2, 0, false, false);
            ApplyCurvesFilter(3, lTempPage0, lTempPage, uNrPagesHorz, uNrPagesVert);
            g_2DFunctions.SetDefaultRegs(m_pChain, 0x80808080, false);
            m_pChain->BeginCntPacket(VIF_DIRECT_2);
            m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
            m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0x44);
            m_pChain->EndPacket();
            g_2DFunctions.ScaleFrameToDouble(m_pChain, lTempPage, lDrawPage, 0x200, 0x200, lTempX, lTempY, 0xff000000, true);
        }
    }
    if (bNoiseEnabled) {
        CalcNoiseTexture();
        g_2DFunctions.AddPaletteTransfer(m_pChain, m_NoisePalette, g_2DFunctions.m_lPaletteBufferStart);
        g_2DFunctions.AddTextureTransfer(m_pChain, m_NoiseTexture, 0x40, 0x40, 0);
        g_2DFunctions.SetDefaultRegs(m_pChain, 0x80800080, false);
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_7);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_6);
        m_pChain->AddReg(GS_REG_CLAMP_2, NOISE_CLAMP_64X64);
        m_pChain->AddReg(GS_REG_TEX0_2, (static_cast<uint64>(g_2DFunctions.m_lPaletteBufferStart >> 6) << 37) | NOISE_TEX0_FORMAT);
        m_pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lDrawX >> 6) << 16) | lDrawPage | FRAME_MASK_ALPHA);
        m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0x44);
        m_pChain->AddReg(GS_REG_TEXFLUSH, 0);
        m_pChain->EndPacket();
        g_2DFunctions.CreateVU1CopyChainNoise(m_pChain, lDrawX / 64, (lDrawY + 63) / 64, 0, 0, 0x400, 0x400, true,
            m_fNoiseColor, m_fNoiseScale, m_fNoiseMin, m_fNoiseMax);
    }
    EndUpdate();
    pViewPS2->TextureSync(m_pChain);
}

static const uint32 UNCACHED_ACCELERATED_SEGMENT = 0x30000000;

// 0x0028d6a0: ZPostFilterPS2::CalcNoiseTexture (244 bytes)
void ZPostFilterPS2::CalcNoiseTexture() {
    static uint64 lRandSeed2 = 0x984ab72f23435267;
    uint64 lRandSeed;
    uint32 lSeed0;
    uint32 lSeed1;
    {
        uint32 *pSeed = reinterpret_cast<uint32 *>(&lRandSeed2);
        uint32 lMid;
        pSeed[0] += (pSeed[0] << 16) | (pSeed[1] >> 16);
        lMid = ((pSeed[0] << 16) | (pSeed[1] >> 16)) + pSeed[1];
        pSeed[0] = (pSeed[0] & 0xffff0000) | (lMid >> 16);
        pSeed[1] = (pSeed[1] & 0xffff) | (lMid << 16);
        pSeed[1] += pSeed[0];
        pSeed[0] += 0x01020304;
        pSeed[1] += 0x04030201;
    }
    lRandSeed = lRandSeed2;
    uint32 *const pNoise = reinterpret_cast<uint32 *>(reinterpret_cast<uint32>(m_NoiseTexture) | UNCACHED_ACCELERATED_SEGMENT);
    const uint32 *const pRandSeed = reinterpret_cast<uint32 *>(&lRandSeed);
    lSeed0 = pRandSeed[0];
    lSeed1 = pRandSeed[1];
    for (int i = 0; i < 0x400;) {
        {
            uint32 lMid;
            lSeed0 += (lSeed0 << 16) | (lSeed1 >> 16);
            lMid = ((lSeed0 << 16) | (lSeed1 >> 16)) + lSeed1;
            lSeed0 = (lSeed0 & 0xffff0000) | (lMid >> 16);
            lSeed1 = (lSeed1 & 0xffff) | (lMid << 16);
            lSeed1 += lSeed0;
        }
        pNoise[i++] = lSeed0;
        pNoise[i++] = lSeed1;
    }
}

// 0x0028d794: ZPostFilterPS2::IsDefaultCurvesPalette (140 bytes)
bool ZPostFilterPS2::IsDefaultCurvesPalette(uint32 lPaletteIndex) {
    uint32 *pBluePalette = GetBluePalette(lPaletteIndex);
    uint32 *pGreenPalette = GetGreenPalette(lPaletteIndex);
    uint32 *pRedPalette = GetRedPalette(lPaletteIndex);
    return IsDefaultPaletteAsm(pBluePalette, pGreenPalette, pRedPalette) != 0;
}

static const uint64 CURVES_FRAME_FORMAT = 0xff00000000010000;
static const uint64 CURVES_TEX0_FORMAT = 0x2000000ea9304000;
static const uint64 CURVES_COPY_TEX0_FORMAT = 0xea8004000;
static const uint64 CURVES_CLUT_TRANSFER = 0x6c02800001000101;
static const uint64 CURVES_PAGE_REGS = 0x418b400000008060;
static const uint64 CURVES_PAGE_REGS_ALPHA = 0x41ab400000008060;
static const uint64 CURVES_ROW_FLUSH = 0x3000000001000103;
static const uint64 CURVES_RUN = 0x3000000000000000;
static const uint64 CURVES_END_TAG = 0x0100010111000000;
static const uint64 CURVES_TRXDIR_PAIR = 0x5353;
static const uint64 CURVES_CLAMP = 0xf73;
static const uint64 CURVES_CLAMP_ALPHA = 0x20f73;
static const uint32 CURVES_UNPACK_FRAME = 0x6e00c003;
static const uint32 CURVES_UNPACK_TEX = 0x6e00c004;
static const uint32 CURVES_UNPACK_ZBUF = 0x6e00c005;
static const uint32 CURVES_VIF_STMOD = 0x05000000;
static const uint32 CURVES_VIF_MSCAL = 0x14000000;
static const uint32 CURVES_MAX_PAGES = 40;

// 0x0028d820: ZPostFilterPS2::ApplyCurvesFilter (4044 bytes)
void ZPostFilterPS2::ApplyCurvesFilter(uint32 lPaletteIndex, uint32 lSourceFBP, uint32 lDestFBP, uint32 lNrPagesX, uint32 lNrPagesY) {
    if (lSourceFBP == lDestFBP)
        lDestFBP = 0;
    uint32 lRPalette = m_pSetup->GetTextureEnd() - 0x100;
    uint32 lGPalette = lRPalette - 0x100;
    uint32 lBPalette = lGPalette - 0x100;
    g_2DFunctions.AddPaletteTransfer(m_pChain, m_PalTransferRGB[0][lPaletteIndex].m_Palette, lRPalette);
    g_2DFunctions.AddPaletteTransfer(m_pChain, m_PalTransferRGB[1][lPaletteIndex].m_Palette, lGPalette);
    g_2DFunctions.AddPaletteTransfer(m_pChain, m_PalTransferRGB[2][lPaletteIndex].m_Palette, lBPalette);
    g_2DFunctions.InitIndex(m_pChain);
    g_2DFunctions.SetDefaultIndexCopyRegs(m_pChain, 0);
    uint32 lMaxNrPages = lRPalette >> 11;
    uint32 lPageStep;
    if (lMaxNrPages <= CURVES_MAX_PAGES)
        lPageStep = lMaxNrPages;
    else
        lPageStep = CURVES_MAX_PAGES;

    uint32 lNrPages = lNrPagesX * lNrPagesY;
    if (lNrPagesX == 4) {

        if (lSourceFBP == lDestFBP)
            ZDebugBreak();

        uint8 *pFrameIncreaseRef = g_2DFunctions.HalfScreenFrameIncreaseRef();
        uint8 *pTexIncreaseRef = g_2DFunctions.HalfScreenTexIncreaseRef();
        if (lNrPages > CURVES_MAX_PAGES)
            ZDebugBreak();

        uint32 lTransferSize = (lNrPages + 3) >> 2;

        uint64 lFrame = static_cast<uint64>(lDestFBP) | CURVES_FRAME_FORMAT;
        uint64 lTex = (static_cast<uint64>(lRPalette >> 6) << 37) | static_cast<uint64>(lSourceFBP << 5) | CURVES_TEX0_FORMAT;
        m_pChain->BeginCntPacket(CURVES_CLUT_TRANSFER);
        m_pChain->Add32(1);
        m_pChain->Add32(lNrPages);
        m_pChain->Add64(0);
        m_pChain->Add64(CURVES_PAGE_REGS);
        m_pChain->Add64(CURVES_TRXDIR_PAIR);
        m_pChain->EndPacket();
        m_pChain->BeginCntPacket(CURVES_ROW_FLUSH);
        m_pChain->AddReg(GS_REG_FRAME_2, lFrame);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pFrameIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_FRAME) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(CURVES_RUN);
        m_pChain->AddReg(GS_REG_TEX0_2, lTex);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pTexIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_TEX) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(CURVES_RUN);
        m_pChain->AddReg(GS_REG_ZBUF_2, 0);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pTexIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_ZBUF) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_2);
        m_pChain->AddReg(GS_REG_CLAMP_2, CURVES_CLAMP);
        m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0xa8);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(0, 0, (static_cast<uint64>(g_2DFunctions.ExecuteIndex() | CURVES_VIF_MSCAL) << 32) | CURVES_VIF_STMOD);

        lTex = (static_cast<uint64>(lBPalette >> 6) << 37) | static_cast<uint64>(lSourceFBP << 5) | CURVES_TEX0_FORMAT;
        m_pChain->BeginCntPacket(CURVES_CLUT_TRANSFER);
        m_pChain->Add32(1);
        m_pChain->Add32(lNrPages);
        m_pChain->Add64(0);
        m_pChain->Add64(CURVES_PAGE_REGS_ALPHA);
        m_pChain->Add64(CURVES_TRXDIR_PAIR);
        m_pChain->EndPacket();
        m_pChain->BeginCntPacket(CURVES_ROW_FLUSH);
        m_pChain->AddReg(GS_REG_FRAME_2, lFrame);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pFrameIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_FRAME) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(CURVES_RUN);
        m_pChain->AddReg(GS_REG_TEX0_2, lTex);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pTexIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_TEX) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(CURVES_RUN);
        m_pChain->AddReg(GS_REG_ZBUF_2, 0);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pTexIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_ZBUF) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_2);
        m_pChain->AddReg(GS_REG_CLAMP_2, CURVES_CLAMP_ALPHA);
        m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0x68);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(0, 0, (static_cast<uint64>(g_2DFunctions.ExecuteIndex() | CURVES_VIF_MSCAL) << 32) | CURVES_VIF_STMOD);

        lTex = (static_cast<uint64>(lGPalette >> 6) << 37) | static_cast<uint64>(lSourceFBP << 5) | CURVES_TEX0_FORMAT;
        m_pChain->BeginCntPacket(CURVES_CLUT_TRANSFER);
        m_pChain->Add32(0);
        m_pChain->Add32(lNrPages);
        m_pChain->Add64(0);
        m_pChain->Add64(CURVES_PAGE_REGS_ALPHA);
        m_pChain->Add64(CURVES_TRXDIR_PAIR);
        m_pChain->EndPacket();
        m_pChain->BeginCntPacket(CURVES_ROW_FLUSH);
        m_pChain->AddReg(GS_REG_FRAME_2, lFrame);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pFrameIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_FRAME) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(CURVES_RUN);
        m_pChain->AddReg(GS_REG_TEX0_2, lTex);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pTexIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_TEX) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(CURVES_RUN);
        m_pChain->AddReg(GS_REG_ZBUF_2, 0);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(pTexIncreaseRef, lTransferSize, (static_cast<uint64>((lNrPages << 16) | CURVES_UNPACK_ZBUF) << 32) | CURVES_VIF_STMOD | 2);
        m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
        m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
        m_pChain->AddReg(GS_REG_CLAMP_2, CURVES_CLAMP);
        m_pChain->EndPacket();
        m_pChain->AddRefPacket(0, 0, (static_cast<uint64>(g_2DFunctions.ExecuteIndex() | CURVES_VIF_MSCAL) << 32) | CURVES_VIF_STMOD);
    } else {
        if (lDestFBP != 0)
            ZDebugBreak();
        while (lNrPages != 0) {

            uint32 lUseNrPages = lPageStep < lNrPages ? lPageStep : lNrPages;
            m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
            m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_2);
            m_pChain->AddReg(GS_REG_CLAMP_2, CURVES_CLAMP);
            m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0xa8);
            m_pChain->EndPacket();
            uint64 lFrame = static_cast<uint64>(lDestFBP) | CURVES_FRAME_FORMAT;
            uint64 lTex = (static_cast<uint64>(lRPalette >> 6) << 37) | static_cast<uint64>(lSourceFBP << 5) | CURVES_TEX0_FORMAT;
            g_2DFunctions.BuildPageListChain(m_pChain, lUseNrPages, lFrame, lTex, 0, 1, false);

            m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
            m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_2);
            m_pChain->AddReg(GS_REG_CLAMP_2, CURVES_CLAMP_ALPHA);
            m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0x68);
            m_pChain->EndPacket();
            lTex = (static_cast<uint64>(lBPalette >> 6) << 37) | static_cast<uint64>(lSourceFBP << 5) | CURVES_TEX0_FORMAT;
            g_2DFunctions.BuildPageListChain(m_pChain, lUseNrPages, lFrame, lTex, 0, 1, true);

            m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_2);
            m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_1);
            m_pChain->AddReg(GS_REG_CLAMP_2, CURVES_CLAMP);
            m_pChain->EndPacket();
            lTex = (static_cast<uint64>(lGPalette >> 6) << 37) | static_cast<uint64>(lSourceFBP << 5) | CURVES_TEX0_FORMAT;
            g_2DFunctions.BuildPageListChain(m_pChain, lUseNrPages, lFrame, lTex, 0, 0, true);

            m_pChain->BeginCntPacket(VIF_FLUSH_DIRECT_3);
            m_pChain->AddReg(GIF_REG_AD, GIF_TAG_AD_2);
            m_pChain->AddReg(GS_REG_CLAMP_2, 0);
            m_pChain->AddReg(GS_REG_ALPHA_2, ALPHA_FIX_128 | 0xa8);
            m_pChain->EndPacket();
            lTex = static_cast<uint64>(lDestFBP << 5) | CURVES_COPY_TEX0_FORMAT;
            lFrame = static_cast<uint64>(lSourceFBP) | CURVES_FRAME_FORMAT;
            g_2DFunctions.BuildPageListChain(m_pChain, lUseNrPages, lFrame, lTex, 0, 4, false);
            lSourceFBP += lPageStep;
            lNrPages -= lUseNrPages;
        }
    }
    m_pChain->AddRefPacket(0, 0, CURVES_END_TAG);
}

// 0x0028e7ec: ZPostFilterPS2::GetRedPalette (20 bytes)
uint32 *ZPostFilterPS2::GetRedPalette(uint32 lIndex) {
    return m_RPalette[lIndex].m_Palette;
}

// 0x0028e800: ZPostFilterPS2::GetGreenPalette (20 bytes)
uint32 *ZPostFilterPS2::GetGreenPalette(uint32 lIndex) {
    return m_GPalette[lIndex].m_Palette;
}

// 0x0028e814: ZPostFilterPS2::GetBluePalette (20 bytes)
uint32 *ZPostFilterPS2::GetBluePalette(uint32 lIndex) {
    return m_BPalette[lIndex].m_Palette;
}

// 0x0028e828: ZPostFilterPS2::GetZBufferPalette (16 bytes)
uint8 *ZPostFilterPS2::GetZBufferPalette() {
    return m_ZPalette;
}

// 0x0028e838: ZPostFilterPS2::PreparePaletteForTransfer (32 bytes)
void ZPostFilterPS2::PreparePaletteForTransfer(ZPalette *pPalette, uint32 *pDest) {
    PrepareForTransfer(pDest, pPalette, g_PalSwizzle);
}

// 0x0028e858: ZPostFilterPS2::SaveScreenShot (24 bytes)
void ZPostFilterPS2::SaveScreenShot() {
    ZRenderPS2 *pRender = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    pRender->m_bScreenShotEnabled = true;
}

