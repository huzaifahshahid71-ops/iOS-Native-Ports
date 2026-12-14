#include "engine/drawing/old/_ps2/ZPS2Setup.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/drawing/old/_ps2/z2dfunctions.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"

int32 ZPS2Setup::m_GSDisplayDX = 0;
int32 ZPS2Setup::m_GSDisplayDY = 0;
uint32 uTexSync[108] = {
    0, 0, 0, 0, 0x13000000, 0x11000000, 0x6000000, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0x6008000,
    0, 0, 0, 0
};

// Field positions inside the high word of a GIFtag: NREG in the top nibble,
// FLG in the two bits below it.
enum {
    GIF_TAG_NREG_SHIFT = 28,
    GIF_TAG_FLG_SHIFT = 26,
    GIF_TAG_FLG_MASK = 3
};

// The display origin can be moved at most this far from the frame buffer
// origin. The recovered lower bound is compared as an unsigned value.
static const uint32 DISPLAY_OFFSET_LIMIT = 200;

// GS control registers the screen setup programs: PMODE (video mode), SMODE2
// (interlace), DISPFB2/DISPLAY2 (framebuffer and display area of the second
// circuit) and the EE-side display control word the graph driver uses.
static const uint32 Z_GS_PMODE_ADDRESS = 0x12000000;
static const uint32 Z_GS_SMODE2_ADDRESS = 0x12000020;
static const uint32 Z_GS_DISPFB2_ADDRESS = 0x12000090;
static const uint32 Z_GS_DISPLAY2_ADDRESS = 0x120000a0;
static const uint32 Z_GS_EXTWRITE_ADDRESS = 0x120000d0;
static const uint32 Z_EE_DISPLAY_CONTROL = 0x10003010;

extern "C" int sceGsResetGraph(int lInterlace, int lMode, int lVideoMode, int lPixelFormat);
extern "C" int sceGsSyncV(int lMode);
extern "C" int sceGsSyncPath(int lMode, uint32 lTimeout);
extern "C" void FlushCache(int lMode);

// VIF FLUSH command word carried in the upper 32 bits of a DMA REF tag.
static const uint64 PACKET_ROW_FLUSH = 0x1100000000000000;

enum {
    GS_TEX1_LINEAR_MAG = 0x20,
    GS_TEX2_PSM_CT16 = 0x200000,
    GS_TEXA_TA1_MAX = 0x000000ff00000000
};

static const uint64 GS_DIMX_DITHER_MATRIX = 0x6071243571603524;

// Field positions and values of the GS registers the region copies program.
enum {
    GS_ZBUF_ZMSK_SHIFT = 32,
    GS_TEX0_SIZE_1024_LOG2 = 10,
    GS_TEX0_SIZE_256_LOG2 = 8,
    GS_TEST_ALPHA_ZBUFFER = 0x30003,
    GS_ALPHA_SOURCE_HALF = 0x44
};

// 0x0028e870: ZPS2Setup::ZPS2Setup (132 bytes)
ZPS2Setup::ZPS2Setup() {
    CalcGifTags();
    m_bInitOk = false;
    m_bZBufferEnabled = true;
    m_bDrawChanged = false;
    m_bDisplayChanged = false;
    m_lLockCount = 0;
    m_bDitherEnabled = false;
    m_bFieldAliasing = false;
    m_bFieldBlur = false;
    SetDrawResolution(512, 896, 2);
    SetDisplayResolution(512, 448, 2);
    SetZBufferDepth(4);
}

// 0x0028e8f4: ZPS2Setup::~ZPS2Setup (16 bytes)
ZPS2Setup::~ZPS2Setup() {}

// 0x0028e924: ZPS2Setup::GetLargestAllowedTexture (8 bytes)
uint32 ZPS2Setup::GetLargestAllowedTexture() const {
    return 0x20000;
}

// 0x0028e92c: ZPS2Setup::GetTextureEnd (8 bytes)
// The Z-buffer is placed directly after the texture area, so the stored
// texture end is also the Z-buffer base address.
uint32 ZPS2Setup::GetTextureEnd() const {
    return m_lDrawZBufferStart;
}

// 0x0028e934: ZPS2Setup::CalcGifTags (864 bytes)
void ZPS2Setup::CalcGifTags() {
    ZGifTag GifTag;

    GifTag.Clear();
    GifTag.SetGouraud();
    GifTag.SetPrimSprite();
    GifTag.SetPre();
    GifTag.SetRegsRgbaq();
    GifTag.SetRegsXyzf2();
    GifTag.SetRegsRgbaq();
    GifTag.SetRegsXyzf2();
    GifTag.Get(m_GifTagRegsSolidSpriteNoEop);
    GifTag.SetEop();
    GifTag.Get(m_GifTagRegsSolidSprite);
    GifTag.SetAlphaBlend();
    GifTag.Get(m_GifTagRegsSolidSpriteAlpha);

    GifTag.Clear();
    GifTag.SetGouraud();
    GifTag.SetPrimSprite();
    GifTag.SetPre();
    GifTag.SetTexture();
    GifTag.SetEop();
    GifTag.SetRegsST();
    GifTag.SetRegsRgbaq();
    GifTag.SetRegsXyzf2();
    GifTag.SetRegsST();
    GifTag.SetRegsRgbaq();
    GifTag.SetRegsXyzf2();
    GifTag.Get(m_GifTagRegsTextureSprite);
    GifTag.SetAlphaBlend();
    GifTag.Get(m_GifTagRegsTextureSpriteAlpha);

    GifTag.Clear();
    GifTag.SetEop();
    GifTag.SetGouraud();
    GifTag.SetPrimSprite();
    GifTag.SetPre();
    GifTag.SetRegsST();
    GifTag.SetRegsRgbaq();
    GifTag.SetRegsXyzf2();
    GifTag.SetRegsST();
    GifTag.SetRegsRgbaq();
    GifTag.SetRegsXyzf2();
    GifTag.Get(m_GifTagRegsSprite);
    GifTag.SetAlphaBlend();
    GifTag.Get(m_GifTagRegsSpriteAlpha);

    GifTag.Clear();
    GifTag.SetPre();
    GifTag.SetTexture();
    GifTag.SetGouraud();
    GifTag.SetPre();
    GifTag.SetRegsST();
    GifTag.SetRegsRgbaq();
    GifTag.SetRegsXyzf2();
    GifTag.SetPrimTriangleStrip();
    GifTag.Get(m_GifTagStrip);
    GifTag.SetAlphaBlend();
    GifTag.Get(m_GifTagStripAlpha);

    GifTag.Clear();
    GifTag.SetPre();
    GifTag.SetTexture();
    GifTag.SetRegsST();
    GifTag.SetRegsRgbaq();
    GifTag.SetRegsXyz2();
    GifTag.SetRegsST();
    GifTag.SetRegsXyz2();
    GifTag.SetRegsST();
    GifTag.SetRegsXyz2();
    GifTag.SetRegsST();
    GifTag.SetRegsXyz2();
    GifTag.SetPrimTriangleStrip();
    GifTag.Get(m_GifTagStripParticle);
    GifTag.SetAlphaBlend();
    GifTag.Get(m_GifTagStripParticleAlpha);
}

// 0x0028ec94: ZPS2Setup::CalcDepthMode (44 bytes)
uint32 ZPS2Setup::CalcDepthMode(uint32 lBufferDepth) const {
    uint32 lMode = (lBufferDepth == 3) ? GS_PSMCT24 : GS_PSMCT32;
    if (lBufferDepth == 2) {
        lMode = GS_PSMCT16S;
        if (m_lDrawZBufferDepth == 2) {
            lMode = lBufferDepth;
        }
    }
    return lMode;
}

// 0x0028ecc0: ZPS2Setup::CalcZDepthMode (44 bytes)
uint32 ZPS2Setup::CalcZDepthMode() const {
    if (m_lDrawZBufferDepth != 2) {
        return GS_PSMZ24;
    }
    return (m_lDrawBufferDepth != 2) ? GS_PSMZ16S : GS_PSMZ16;
}

// 0x0028ecec: ZPS2Setup::SetDrawResolution (124 bytes)
bool ZPS2Setup::SetDrawResolution(uint32 lDrawBufferX, uint32 lDrawBufferY, uint32 lDrawBufferDepth) {
    lDrawBufferX += 63;
    lDrawBufferX &= ~63;
    if (m_lDrawBufferX == lDrawBufferX && m_lDrawBufferY == lDrawBufferY && m_lDrawBufferDepth == lDrawBufferDepth)
        return false;
    m_lDrawBufferX = lDrawBufferX;
    m_lDrawBufferY = lDrawBufferY;
    m_lDrawBufferDepth = lDrawBufferDepth;
    if (m_bInitOk && !m_lLockCount)
        CalcMemBuffers();
    else
        m_bDrawChanged = true;
    return true;
}

// 0x0028ed68: ZPS2Setup::SetZBufferDepth (76 bytes)
void ZPS2Setup::SetZBufferDepth(uint32 lZBufferDepth) {
    if (m_lDrawZBufferDepth != lZBufferDepth) {
        m_lDrawZBufferDepth = lZBufferDepth;
        if (m_bInitOk && !m_lLockCount) {
            CalcMemBuffers();
            return;
        }
        m_bDrawChanged = true;
    }
}

// 0x0028edb4: ZPS2Setup::GetZBufferMin (8 bytes)
float ZPS2Setup::GetZBufferMin() const {
    return 0.0f;
}

// 0x0028edbc: ZPS2Setup::GetZBufferMax (44 bytes)
float ZPS2Setup::GetZBufferMax() const {
    if (m_lDrawZBufferDepth < 3) {
        return 65535.0f;
    }
    return 16777215.0f;
}

// 0x0028ede8: ZPS2Setup::SetDisplayResolution (120 bytes)
void ZPS2Setup::SetDisplayResolution(uint32 lDisplayBufferX, uint32 lDisplayBufferY, uint32 lDisplayBufferDepth) {
    if (m_lDisplayBufferX == ((lDisplayBufferX + 63) & ~63) && m_lDisplayBufferY == lDisplayBufferY && m_lDisplayBufferDepth == lDisplayBufferDepth)
        return;
    m_lDisplayBufferX = lDisplayBufferX;
    m_lDisplayBufferY = lDisplayBufferY;
    m_lDisplayBufferDepth = lDisplayBufferDepth;
    if (m_bInitOk && !m_lLockCount)
        Init();
    else
        m_bDisplayChanged = true;
}

// 0x0028ee60: ZPS2Setup::CalcMemBuffers (208 bytes)
void ZPS2Setup::CalcMemBuffers() {
    uint32 lDisplaySize = m_lDisplayBufferX * m_lDisplayBufferY * ((m_lDisplayBufferDepth + 1) & ~1);
    m_lTempBufferStart = 0;
    uint32 lDrawSize = m_lDrawBufferX * m_lDrawBufferY * ((m_lDrawBufferDepth + 1) & ~1);
    uint32 lZBufferSize = m_lDrawBufferX * m_lDrawBufferY * m_lDrawZBufferDepth;
    m_lDisplayBufferStart = (0x400000 - lDisplaySize) & ~0x1fff;
    m_lDrawBufferStart = (m_lDisplayBufferStart - lDrawSize) & ~0x1fff;
    m_lTextureStart = lDrawSize & ~0x1fff;
    m_lDrawZBufferStart = (m_lDrawBufferStart - lZBufferSize) & ~0x1fff;
    if (static_cast<int32>(m_lDrawZBufferStart - m_lTextureStart) < 0) {
        ZDebugBreak();
        m_bZBufferEnabled = false;
    }
    m_lDisplayBufferStart >>= 2;
    m_lDrawZBufferStart >>= 2;
    m_lDrawBufferStart >>= 2;
    m_lTempBufferStart >>= 2;
    m_lTextureStart >>= 2;
}

// 0x0028ef30: ZPS2Setup::EnableDither (16 bytes)
bool ZPS2Setup::EnableDither(bool bEnable) {
    bool bWasEnabled = m_bDitherEnabled;
    m_bDitherEnabled = bEnable;
    return bWasEnabled;
}

// 0x0028ef40: ZPS2Setup::EnableFieldAliasing (12 bytes)
bool ZPS2Setup::EnableFieldAliasing(bool bEnable) {
    m_bFieldAliasing = bEnable;
}

// 0x0028ef4c: ZPS2Setup::SetupScreen (616 bytes)
bool ZPS2Setup::SetupScreen(Mode mode) {
    uint32 uVCKv = 1;
    uint32 uVCKh;
    uint32 uDispX;
    uint32 uDispY;
    uint32 uWidth;
    uint32 uHeight;
    if (mode == NTSC) {
        sceGsResetGraph(0, 1, 2, 0);
        uVCKh = 5;
        uDispX = 0x27c;
        uDispY = 0x32;
        uWidth = 0x200;
        uHeight = 0x1c0;
        g_pSysInterface->m_fFramesPerSecond = 60.0f;
        *reinterpret_cast<volatile uint64 *>(Z_GS_SMODE2_ADDRESS) = 1;
    } else if (mode == PAL) {
        sceGsResetGraph(0, 1, 3, 0);
        uVCKh = 5;
        uDispX = 0x290;
        uDispY = 0x58;
        uWidth = 0x200;
        uHeight = 0x1e0;
        g_pSysInterface->m_fFramesPerSecond = 50.0f;
        *reinterpret_cast<volatile uint64 *>(Z_GS_SMODE2_ADDRESS) = 1;
    } else if (mode == DTV480p) {
        sceGsResetGraph(0, 0, 0x50, 1);
        uVCKh = 2;
        uDispX = 0x1ae;
        uDispY = 0x23;
        uWidth = 0x200;
        uHeight = 0x1c0;
        g_pSysInterface->m_fFramesPerSecond = 60.0f;
        *reinterpret_cast<volatile uint64 *>(Z_GS_SMODE2_ADDRESS) = 2;
    } else {
        sceGsResetGraph(0, 1, 2, 0);
        uVCKh = 5;
        uDispX = 0x27c;
        uDispY = 0x32;
        uWidth = 0x200;
        uHeight = 0x1c0;
        g_pSysInterface->m_fFramesPerSecond = 60.0f;
        *reinterpret_cast<volatile uint64 *>(Z_GS_SMODE2_ADDRESS) = 1;
    }
    sceGsSyncV(0);
    FlushCache(0);
    g_pSysInterface->m_lResolution[0] = uWidth;
    g_pSysInterface->m_lResolution[1] = uHeight;
    SetDrawResolution(0x200, uHeight, 4);
    SetDisplayResolution(0x200, uHeight, 4);
    CalcMemBuffers();
    *reinterpret_cast<volatile uint32 *>(Z_EE_DISPLAY_CONTROL) = 4;
    *reinterpret_cast<volatile uint64 *>(Z_GS_PMODE_ADDRESS) = 0x66;
    *reinterpret_cast<volatile unsigned long *>(Z_GS_DISPFB2_ADDRESS) =
        static_cast<unsigned long>(m_lDisplayBufferStart >> 11) | (static_cast<unsigned long>(uWidth >> 6) << 9);
    m_GSDisplay = (static_cast<unsigned long>(uHeight * uVCKv - 1) << 44) | (static_cast<unsigned long>(uWidth * uVCKh - 1) << 32) | (static_cast<unsigned long>(uVCKv - 1) << 27) | (static_cast<unsigned long>(uVCKh - 1) << 23) | (static_cast<unsigned long>(uDispY) << 12) | static_cast<unsigned long>(uDispX);
    *reinterpret_cast<volatile unsigned long *>(Z_GS_DISPLAY2_ADDRESS) = m_GSDisplay;
    SetDisplayOffset(m_GSDisplayDX, m_GSDisplayDY);
    UpdateDisplayOffset();
    sceGsSyncPath(0, 0);
    return true;
}

// 0x0028f1b4: ZPS2Setup::GetDisplayOffset (28 bytes)
void ZPS2Setup::GetDisplayOffset(int32 &dx, int32 &dy) {
    dx = m_GSDisplayDX;
    dy = m_GSDisplayDY;
}

// 0x0028f1d0: ZPS2Setup::SetDisplayOffset (120 bytes)
void ZPS2Setup::SetDisplayOffset(int32 dx, int32 dy) {
    tGS_DISPLAY2 &disp = *reinterpret_cast<tGS_DISPLAY2 *>(&m_GSDisplay);
    int dxmin = -disp.DX;
    if (dxmin < -DISPLAY_OFFSET_LIMIT) {
        dxmin = -DISPLAY_OFFSET_LIMIT;
    }
    if (dx < dxmin) {
        dx = dxmin;
    } else if (dx > 200) {
        dx = 200;
    }
    int dymin = -disp.DY;
    if (dymin < -DISPLAY_OFFSET_LIMIT) {
        dymin = -DISPLAY_OFFSET_LIMIT;
    }
    if (dy < dymin) {
        dy = dymin;
    } else if (dy > 50) {
        dy = 50;
    }
    m_GSDisplayDX = dx;
    m_GSDisplayDY = dy;
}

// 0x0028f248: ZPS2Setup::UpdateDisplayOffset (124 bytes)
void ZPS2Setup::UpdateDisplayOffset() {
    tGS_DISPLAY2 disp = *reinterpret_cast<tGS_DISPLAY2 *>(&m_GSDisplay);
    disp.DX += m_GSDisplayDX;
    disp.DY += m_GSDisplayDY;
    *reinterpret_cast<volatile uint64 *>(Z_GS_DISPLAY2_ADDRESS) =
        *reinterpret_cast<const uint64 *>(&disp);
}

// 0x0028f2c4: ZPS2Setup::Init (740 bytes)
void ZPS2Setup::Init() {
    CalcMemBuffers();
    *reinterpret_cast<volatile uint64 *>(Z_GS_EXTWRITE_ADDRESS) = 0;
    ZGifChain128 GifChain;
    GifChain.BeginEndPacket(0);
    GifChain.BeginGifPacket(&g_GifTagRegsAD);
    GifChain.AddReg(GS_REG_TEST_1, GS_TEST_ZTE_ALWAYS);
    GifChain.AddReg(GS_REG_TEST_2, GS_TEST_ZTE_ALWAYS);
    GifChain.AddReg(GS_REG_FRAME_1,
        (m_lDisplayBufferStart >> 11) | ((m_lDisplayBufferX >> 6) << 16) | (CalcDepthMode(m_lDisplayBufferDepth) << 24));
    GifChain.AddReg(GS_REG_FRAME_2, static_cast<unsigned long>(1) << GS_ZBUF_ZMSK_SHIFT);
    GifChain.AddReg(GS_REG_ZBUF_1, static_cast<unsigned long>(1) << GS_ZBUF_ZMSK_SHIFT);
    GifChain.AddReg(GS_REG_ZBUF_2, static_cast<unsigned long>(1) << GS_ZBUF_ZMSK_SHIFT);
    GifChain.AddReg(GS_REG_HWREG, 0);
    GifChain.AddReg(GS_REG_DTHE, 0);
    GifChain.AddReg(GS_REG_FBA_1, 0);
    GifChain.AddReg(GS_REG_COLCLAMP, 1);
    GifChain.AddReg(GS_REG_ALPHA_1, 0);
    GifChain.AddReg(GS_REG_ALPHA_2, 0);
    GifChain.AddReg(GS_REG_CLAMP_1, 0);
    GifChain.AddReg(GS_REG_CLAMP_2, 0);
    GifChain.AddReg(GS_REG_RGBAQ, 0);
    GifChain.AddReg(GS_REG_SCANMSK, 0);
    GifChain.AddReg(GS_REG_SCISSOR_1, 0);
    GifChain.AddReg(GS_REG_TEX0_1, 0);
    GifChain.AddReg(GS_REG_TEX0_2, 0);
    GifChain.AddReg(GS_REG_TEX1_1, GS_TEX1_LINEAR_MAG);
    GifChain.AddReg(GS_REG_TEX1_2, 0);
    GifChain.AddReg(GS_REG_TEX2_1, GS_TEX2_PSM_CT16);
    GifChain.AddReg(GS_REG_TEX2_2, 0);
    GifChain.AddReg(GS_REG_XYOFFSET_1, 0);
    GifChain.AddReg(GS_REG_XYOFFSET_2, 0);
    GifChain.AddReg(GS_REG_TEXA, GS_TEXA_TA1_MAX);
    GifChain.AddReg(GS_REG_DIMX, GS_DIMX_DITHER_MATRIX);
    GifChain.AddReg(GS_REG_DTHE, m_bDitherEnabled != 0);
    GifChain.AddReg(GS_REG_PRMODECONT, 1);
    GifChain.AddReg(GS_REG_TRXPOS, 0);
    GifChain.EndGifPacket();
    GifChain.EndPacket();
    GifChain.Execute();
    GifChain.Wait();
    m_bInitOk = true;
    g_2DFunctions.Init(this);
}

// 0x0028f5a8: ZPS2Setup::CopyDrawToDisplay (308 bytes)
void ZPS2Setup::CopyDrawToDisplay(ZVifChain1 *pChain) {
    uint32 lDrawPage = m_lDrawBufferStart >> 11;
    uint32 lDisplayPage = m_lDisplayBufferStart >> 11;
    g_2DFunctions.TransferProgram(pChain);
    g_2DFunctions.SetDefaultRegs(pChain, 0x80808080, true);
    g_2DFunctions.CopyRegion(pChain, lDrawPage, lDisplayPage, m_lDrawBufferX, m_lDrawBufferX,
        m_lDrawBufferY, 0xff000000, true);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_ROW_FLUSH);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_ROW_FLUSH);
    pChain->BeginPacket();
    pChain->Add32(DMATAG_END);
    pChain->Add32(0);
    pChain->Add64(0);
    pChain->EndPacket();
}

// 0x0028f6dc: ZPS2Setup::ClearDraw (288 bytes)
void ZPS2Setup::ClearDraw(uint32 lColor) {
    uint32 lDrawPage = m_lDrawBufferStart >> 11;
    char VifChainData[2048];
    ZVifChain1 VifChain(VifChainData, 0x80);
    g_2DFunctions.TransferProgram(&VifChain);
    g_2DFunctions.InitIndex(&VifChain);
    g_2DFunctions.SetDefaultRegs(&VifChain, lColor, true);
    g_2DFunctions.BuildFillChain(&VifChain, lDrawPage, 0, 0, false);
    VifChain.BeginPacket();
    VifChain.Add32(DMATAG_END);
    VifChain.Add32(0);
    VifChain.Add64(0);
    VifChain.EndPacket();
    VifChain.Execute();
    VifChain.Wait();
}

// 0x0028f7fc: ZPS2Setup::ClearDisplay (288 bytes)
void ZPS2Setup::ClearDisplay(uint32 lColor) {
    uint32 lDisplayPage = m_lDisplayBufferStart >> 11;
    char VifChainData[2048];
    ZVifChain1 VifChain(VifChainData, 0x80);
    g_2DFunctions.TransferProgram(&VifChain);
    g_2DFunctions.InitIndex(&VifChain);
    g_2DFunctions.SetDefaultRegs(&VifChain, lColor, true);
    g_2DFunctions.BuildFillChain(&VifChain, lDisplayPage, 0, 0, false);
    VifChain.BeginPacket();
    VifChain.Add32(DMATAG_END);
    VifChain.Add32(0);
    VifChain.Add64(0);
    VifChain.EndPacket();
    VifChain.Execute();
    VifChain.Wait();
}

// 0x0028f91c: ZPS2Setup::CopyDisplayRegionToBuffer (1184 bytes)
void ZPS2Setup::CopyDisplayRegionToBuffer(uint32 lBuffer, uint32 lStartX, uint32 lStartY,
    uint32 lEndX, uint32 lEndY, uint32 lMask) {
    uint32 lSizeX = lEndX - lStartX;
    uint32 lSizeY = lEndY - lStartY;
    int32 lOffsetX = 0x8000 - ((lSizeX / 2) << 4);
    int32 lOffsetY = 0x8000 - ((lSizeY / 2) << 4);
    int32 Color[4] = { 0, 0, 0, 0 };
    int32 Vertex[8] = {
        lOffsetX, lOffsetY, 1, 0,
        static_cast<int32>(lSizeX << 4) + lOffsetX,
        static_cast<int32>(lSizeY << 4) + lOffsetY, 1, 0
    };
    float fOffsetX = 1.0f / 16384.0f;
    float fOffsetY = 1.0f / 16384.0f;
    float ST0[4] = {
        static_cast<float>(lStartX) / 1024.0f + fOffsetX,
        static_cast<float>(lStartY) / 1024.0f + fOffsetY, 1.0f, 0.0f
    };
    float ST1[4] = {
        static_cast<float>(lEndX) / 1024.0f + fOffsetX,
        static_cast<float>(lEndY) / 1024.0f + fOffsetY, 1.0f, 0.0f
    };
    uint32 lDepthMode = CalcDepthMode(m_lDisplayBufferDepth);
    char VifChainData[2048];
    ZVifChain1 VifChain(VifChainData, 0x80);

    VifChain.BeginEndPacket(0);
    VifChain.Add32(VIFCODE_NOP);
    VifChain.Add32(VIFCODE_NOP);
    VifChain.Add32(VIFCODE_FLUSH);
    VifChain.BeginDirectPacket();
    VifChain.BeginGifPacket(&g_GifTagRegsAD);
    AddFrameBufferRegs(&VifChain, lBuffer, lSizeX, lSizeY, m_lDisplayBufferDepth, lMask);
    VifChain.AddReg(GS_REG_SCISSOR_1,
        static_cast<unsigned long>(m_lDisplayBufferX << 16) | (static_cast<unsigned long>(m_lDisplayBufferY) << 48));
    VifChain.AddReg(GS_REG_TEX0_1,
        static_cast<unsigned long>((m_lDisplayBufferStart >> 6) | ((m_lDisplayBufferX >> 6) << GS_TEX0_TBW_SHIFT) | (lDepthMode << GS_TEX0_PSM_SHIFT) | (GS_TEX0_SIZE_1024_LOG2 << GS_TEX0_TW_SHIFT)) | (static_cast<unsigned long>(GS_TEX0_SIZE_1024_LOG2) << GS_TEX0_TH_SHIFT) | (static_cast<unsigned long>(1) << GS_TEX0_TCC_SHIFT) | (static_cast<unsigned long>(1) << GS_TEX0_TFX_SHIFT));
    VifChain.AddReg(GS_REG_TEX1_1, 0);
    VifChain.AddReg(GS_REG_TEST_1, GS_TEST_ZTE_ALWAYS);
    VifChain.AddReg(GS_REG_CLAMP_1, 0);
    VifChain.AddReg(GS_REG_ALPHA_1, 0);
    VifChain.AddReg(GS_REG_ZBUF_1, GetGifRegZBufferDisable());
    VifChain.AddReg(GS_REG_FOGCOL, 0);
    VifChain.EndGifPacket();
    VifChain.BeginGifPacket(m_GifTagRegsTextureSprite);
    VifChain.Add128(*reinterpret_cast<const uint128 *>(ST0));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Color));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Vertex));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(ST1));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Color));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Vertex + 4));
    VifChain.EndGifPacket();
    VifChain.EndDirectPacket();
    VifChain.EndPacket();
    VifChain.Execute();
    VifChain.Wait();
}

// 0x0028fdbc: ZPS2Setup::CopyBufferToDisplayRegion (1076 bytes)
void ZPS2Setup::CopyBufferToDisplayRegion(uint32 lBuffer, uint32 lStartX, uint32 lStartY,
    uint32 lEndX, uint32 lEndY, uint32 lMask) {
    uint32 lSizeX = lEndX - lStartX;
    uint32 lSizeY = lEndY - lStartY;
    int32 lOffsetX = 0x8000 - ((m_lDisplayBufferX / 2) << 4);
    int32 lOffsetY = 0x8000 - ((m_lDisplayBufferY / 2) << 4);
    int32 Color[4] = { 0, 0, 0, 0 };
    int32 Vertex[8] = {
        static_cast<int32>(lStartX << 4) + lOffsetX,
        static_cast<int32>(lStartY << 4) + lOffsetY, 1, 0,
        static_cast<int32>(lEndX << 4) + lOffsetX,
        static_cast<int32>(lEndY << 4) + lOffsetY, 1, 0
    };
    float fOffsetX = 1.0f / 4096.0f;
    float fOffsetY = 1.0f / 4096.0f;
    float ST0[4] = { fOffsetX, fOffsetY, 1.0f, 0.0f };
    float ST1[4] = {
        static_cast<float>(lSizeX) / 256.0f + fOffsetX,
        static_cast<float>(lSizeY) / 256.0f + fOffsetY, 1.0f, 0.0f
    };
    uint32 lDepthMode = CalcDepthMode(m_lDisplayBufferDepth);
    char VifChainData[2048];
    ZVifChain1 VifChain(VifChainData, 0x80);

    VifChain.BeginEndPacket(0);
    VifChain.Add32(VIFCODE_NOP);
    VifChain.Add32(VIFCODE_NOP);
    VifChain.Add32(VIFCODE_FLUSH);
    VifChain.BeginDirectPacket();
    VifChain.BeginGifPacket(&g_GifTagRegsAD);
    AddFrameBufferRegs(&VifChain, m_lDisplayBufferStart, m_lDisplayBufferX,
        m_lDisplayBufferY, m_lDisplayBufferDepth, lMask);
    VifChain.AddReg(GS_REG_SCISSOR_1,
        static_cast<unsigned long>(m_lDisplayBufferX << 16) | (static_cast<unsigned long>(m_lDisplayBufferY) << 48));
    VifChain.AddReg(GS_REG_TEX0_1,
        static_cast<unsigned long>((lBuffer >> 6) | ((lSizeX >> 6) << GS_TEX0_TBW_SHIFT) | (lDepthMode << GS_TEX0_PSM_SHIFT) | (GS_TEX0_SIZE_256_LOG2 << GS_TEX0_TW_SHIFT)) | (static_cast<unsigned long>(GS_TEX0_SIZE_256_LOG2) << GS_TEX0_TH_SHIFT) | (static_cast<unsigned long>(1) << GS_TEX0_TCC_SHIFT) | (static_cast<unsigned long>(1) << GS_TEX0_TFX_SHIFT));
    VifChain.AddReg(GS_REG_TEX1_1, 0);
    VifChain.AddReg(GS_REG_TEST_1, GS_TEST_ZTE_ALWAYS);
    VifChain.AddReg(GS_REG_CLAMP_1, 0);
    VifChain.AddReg(GS_REG_ALPHA_1, 0);
    VifChain.AddReg(GS_REG_ZBUF_1, GetGifRegZBufferDisable());
    VifChain.AddReg(GS_REG_FOGCOL, 0);
    VifChain.EndGifPacket();
    VifChain.BeginGifPacket(m_GifTagRegsTextureSprite);
    VifChain.Add128(*reinterpret_cast<const uint128 *>(ST0));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Color));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Vertex));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(ST1));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Color));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Vertex + 4));
    VifChain.EndGifPacket();
    VifChain.EndDirectPacket();
    VifChain.EndPacket();
    VifChain.Execute();
    VifChain.Wait();
}

// 0x002901f0: ZPS2Setup::ClearBuffer (876 bytes)
void ZPS2Setup::ClearBuffer(uint32 lColor, uint32 lBufferStart, uint32 lStartX, uint32 lStartY,
    uint32 lEndX, uint32 lEndY, uint32 lBufferX, uint32 lBufferY, uint32 lBufferDepth, uint32 lMask) {
    ZGifChain128 GifChain;
    int32 Color[4] = {
        static_cast<int32>((lColor >> 16) & 0xff), static_cast<int32>((lColor >> 8) & 0xff),
        static_cast<int32>(lColor & 0xff), static_cast<int32>(lColor >> 24)
    };
    int32 Vertex[8] = {
        static_cast<int32>(lStartX << 4), static_cast<int32>(lStartY << 4), 1, 0,
        static_cast<int32>(lEndX << 4), static_cast<int32>(lEndY << 4), 1, 0
    };
    GifChain.BeginEndPacket(0);
    GifChain.BeginGifPacket(&g_GifTagRegsAD);
    GifChain.AddReg(GS_REG_XYOFFSET_1, 0);
    GifChain.AddReg(GS_REG_FRAME_1,
        static_cast<uint64>((lBufferStart >> 11) | ((lBufferX >> 6) << 16) | (CalcDepthMode(lBufferDepth) << 24)) | (static_cast<uint64>(lMask) << GS_ZBUF_ZMSK_SHIFT));
    GifChain.AddReg(GS_REG_SCISSOR_1,
        static_cast<uint64>(lBufferX << 16) | (static_cast<uint64>(lBufferY) << 48));
    if (m_bZBufferEnabled) {
        GifChain.AddReg(GS_REG_ZBUF_1,
            static_cast<uint64>((m_lDrawZBufferStart >> 11) | (CalcZDepthMode() << 24)));
        GifChain.AddReg(GS_REG_TEST_1, GS_TEST_ALPHA_ZBUFFER);
    } else {
        GifChain.AddReg(GS_REG_ZBUF_1, static_cast<uint64>(1) << GS_ZBUF_ZMSK_SHIFT);
        GifChain.AddReg(GS_REG_TEST_1, GS_TEST_ALPHA_ZBUFFER);
    }
    if (lColor & 0xff000000) {
        GifChain.AddReg(GS_REG_ALPHA_1, GS_ALPHA_SOURCE_HALF);
        GifChain.EndGifPacket();
        GifChain.BeginGifPacket(m_GifTagRegsSolidSpriteAlpha);
    } else {
        GifChain.EndGifPacket();
        GifChain.BeginGifPacket(m_GifTagRegsSolidSprite);
    }
    GifChain.Add128(*reinterpret_cast<const uint128 *>(Color));
    GifChain.Add128(*reinterpret_cast<const uint128 *>(Vertex));
    GifChain.Add128(*reinterpret_cast<const uint128 *>(Color));
    GifChain.Add128(*reinterpret_cast<const uint128 *>(Vertex + 4));
    GifChain.EndGifPacket();
    GifChain.EndPacket();
    GifChain.Execute();
    GifChain.Wait();
}

// 0x0029055c: ZPS2Setup::AddFrameBufferRegs (220 bytes)
void ZPS2Setup::AddFrameBufferRegs(ZDMAChain *pChain, uint32 lBufferStart, uint32 lBufferSizeX,
    uint32 lBufferSizeY, uint32 lDepth, uint32 lMask) const {

    uint32 lReg = (lBufferStart >> 11) | ((lBufferSizeX >> 6) << 16);
    lReg |= CalcDepthMode(lDepth) << 24;
    pChain->Add64(static_cast<uint64>(lReg) | (static_cast<uint64>(lMask) << 32));
    pChain->Add64(GS_REG_FRAME_1);
    uint32 lOffsetX = 0x8000 - ((lBufferSizeX >> 1) << 4);
    uint32 lOffsetY = 0x8000 - ((lBufferSizeY >> 1) << 4);
    pChain->Add64(static_cast<uint64>(lOffsetX) | (static_cast<uint64>(lOffsetY) << 32));
    pChain->Add64(GS_REG_XYOFFSET_1);
}

// 0x00290638: ZPS2Setup::AddDisplayFrameBufferRegs (40 bytes)
void ZPS2Setup::AddDisplayFrameBufferRegs(ZDMAChain *pChain, uint32 lMask) const {
    AddFrameBufferRegs(pChain, m_lDisplayBufferStart, m_lDisplayBufferX, m_lDisplayBufferY, m_lDisplayBufferDepth, lMask);
}

// 0x00459b28: ZGifTag::SetByteSize (112 bytes)
void ZGifTag::SetByteSize(unsigned int llValue) {
    if (!llValue) {
        return;
    }
    uint32 lFlg = (m_lGifTag[1] >> GIF_TAG_FLG_SHIFT) & GIF_TAG_FLG_MASK;
    if (lFlg == 0) {
        uint32 lNrRegs = m_lGifTag[1] >> GIF_TAG_NREG_SHIFT;
        m_lGifTag[0] |= (llValue >> 4) / lNrRegs;
    } else if (lFlg == 1) {
        m_lGifTag[0] |= llValue >> 2;
    } else {
        m_lGifTag[0] |= llValue >> 4;
    }
}

