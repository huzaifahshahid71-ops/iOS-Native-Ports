#include "engine/system/sysinterface.h"
#if defined(OPENBLOOD_TARGET_PS2)
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sync.h"
#include "engine/system/_ps2/interrupts.h"
#include "engine/system/_ps2/ps2registers.h"
#include "engine/system/_ps2/leadingbits.h"
#include "engine/system/_ps2/vu0wait.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/z2dfunctions.h"
#include "engine/system/_ps2/sysinterfaceps2.h"
#include "engine/system/sysinput.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/system/cconfiguration.h"
#include "openblood/crt.h"

volatile bool g_bVU0Done = true;
volatile bool g_bVU1Done = true;
uint32 g_lVU1Time = 0;
ZPS2Setup *g_jrsetup = 0;
extern Z2DFunctions g_2DFunctions;
extern bool g_bInNukeAndRestart;
extern short g_dVideoMode;
float g_CamPosOffsetY = 0.0f;
float g_CamSizeOffsetY = 0.0f;
uint32 uLastColBase = 0;
int iIRQCounter = 0;
int iBufActive = 0;
extern uint32 uTexSync[108];

int LightsDone(int ch, void *args, void *addr);

extern "C" int sceGsSyncPath(int lMode, uint32 lTimeout);
extern "C" int sceGsSyncV(int lMode);
extern "C" void FlushCache(int lMode);

uint32 SetBackGroundColor(uint32 lColor);

static const uint32 FRAME_MASK_ALPHA = 0xff000000;

static const int VU1_WAIT_TIMEOUT = 0x1312d00;
static const uint32 VU1_WAIT_BGCOLOR = 0xf0f00000;

static const uint64 GIF_TAG_NLOOP_FIVE = 5;
static const uint64 GIF_REG_NOP = 0xf;
static const uint64 LIGHT_CHAIN_BUILD_CODE = static_cast<uint64>(0x781) << 29;

static const uint32 VIF0_STATUS = 0x10003800;
static const uint32 VIF0_STALLED = 0x400;
static const uint32 VIF0_FORCE_BREAK = 0x10003810;
static const uint32 VIF0_RESET = 8;

static const uint32 VIF1_STATUS_BUSY = 0x1f000000;
static const uint32 VIF_MSKPATH3_HIDE_PATH3 = 0x00008000;
static const uint32 SPR_SIZE = 0x4000;
static const uint32 DMA_SPR0_CHCR_START = 0x104;
static const uint32 DMA_CHCR_BUSY = 0x100;
static const uint32 DMA_SPR1_CHCR_START = 0x100;
static const uint32 DMA_SPR_ADDRESS_MASK = 0x3fff;
static const uint32 SPR_BUFFER_OFFSET = 0x800;
static const uint32 VU0_LIGHT_BUFFER_ADDRESS = 0x11004800;
static const uint32 LIGHT_TRANSFER_QWC = 0x80;

static const uint64 GIF_TAG_NLOOP_FOUR = 4;

enum {
    GS_TEX0_TCC_RGBA = 1,
    GS_TEX0_CLD_LOAD = 1 << (GS_TEX0_CLD_SHIFT - GS_TEX0_TCC_SHIFT),
    GS_COLOR_MAX = 0x7f,
    GS_SPRITE_CENTER = 0x8000,
    GS_FIXED_POINT_SCALE = 16,
    PALETTE_BLOCKS = 4,
    PALETTE_QUADS = 4,
    PALETTE_WIDTH = 8,
    PALETTE_HEIGHT = 2,
    SMALL_PALETTE_COLORS = 16,
    QUAD_SHIFT_PSMCT32 = 2,
    QUAD_SHIFT_PSMT8 = 4,
    QUAD_SHIFT_PSMT4 = 5
};

static const uint64 PALETTE_TRXREG =
    (static_cast<uint64>(PALETTE_HEIGHT) << GS_TRXREG_RRH_SHIFT) | PALETTE_WIDTH;

extern const uint8 VLightTest_Begin[];
extern const uint8 VLightTest_End[];

void DataLaunch();

// 0x00291140: ZRenderPS2::ZRenderPS2 (260 bytes)
ZRenderPS2::ZRenderPS2(long hInstance, void *ParenthWnd)
    : ZRender(hInstance, ParenthWnd) {
    m_bScreenShotEnabled = false;
    g_bVU0Done = true;
    g_jrsetup = &m_Setup;
    m_pLockDrawBaseMemory = 0;
    m_pLightChain = 0;
    g_bVU1Done = true;
    g_lVU1Time = 0;
    m_pRenderDraw = new ZOldDrawPS2;
    m_lNrSprites = 0;
    m_lNrSpritesArray = 0;
    m_pVifDrawChain1 = 0;
    m_pVifDrawChain2 = 0;
    m_pGifTextureChain1 = 0;
    m_pGifTextureChain2 = 0;
    SetCopyToFrontAlpha(128);
    m_lMode = RENDERMODE_NORMAL;
    m_bInScene = false;
    m_lVifDrawChainSize = 0x6000;
    m_lGifTextureChainSize = 0x600;
    m_lLightChainSize = 0x4000;
    for (uint32 i = 0; i != 256; ++i) {
        m_ReceiverPalette[i] = i << 24;
    }
    g_2DFunctions.PreparePaletteForTransfer(m_ReceiverPalette);
}

// 0x00291244: ZRenderPS2::SetCopyToFrontAlpha (12 bytes)
void ZRenderPS2::SetCopyToFrontAlpha(uint32 lAlpha) {
    m_lCopyToFrontAlpha = lAlpha << 24;
}

// 0x00291250: ZRenderPS2::AllocateDrawBuffers (52 bytes)
void ZRenderPS2::AllocateDrawBuffers() {
    ZRender::AllocateDrawBuffers();
    AllocateDMAChains();
}

// 0x00291284: ZRenderPS2::FreeDrawBuffers (48 bytes)
void ZRenderPS2::FreeDrawBuffers() {
    FreeDMAChains();
    ZRender::FreeDrawBuffers();
}

// 0x002912b4: ZRenderPS2::SetChainSizes (16 bytes)
void ZRenderPS2::SetChainSizes(uint32 lVifDrawChainSize, uint32 lGifTextureChainSize, uint32 lLightChainSize) {
    m_lVifDrawChainSize = lVifDrawChainSize;
    m_lGifTextureChainSize = lGifTextureChainSize;
    m_lLightChainSize = lLightChainSize;
}

// 0x002912c4: ZRenderPS2::AllocateDMAChains (232 bytes)
void ZRenderPS2::AllocateDMAChains() {
    m_pVifDrawChain1 = new ZVifChain1(m_lVifDrawChainSize, true);
    m_pVifDrawChain2 = new ZVifChain1(m_lVifDrawChainSize, true);
    m_pGifTextureChain1 = new ZGifChain(m_lGifTextureChainSize, true);
    m_pGifTextureChain2 = new ZGifChain(m_lGifTextureChainSize, true);
    ZVifChain0 *pLightChain = new ZVifChain0(m_lLightChainSize, true);
    ZVifChain1 *pVifDrawChain = m_pVifDrawChain1;
    ZGifChain *pGifTextureChain = m_pGifTextureChain1;
    m_pGifTextureChain = pGifTextureChain;
    m_pLightChain = pLightChain;
    m_pVifDrawChain = pVifDrawChain;
    InvalidateDraw();
}

// 0x002913ac: ZRenderPS2::FreeDMAChains (216 bytes)
void ZRenderPS2::FreeDMAChains() {
    if (m_pVifDrawChain1) {
        WaitVU1Done();
        delete m_pVifDrawChain1;
        delete m_pVifDrawChain2;
        delete m_pLightChain;
        delete m_pGifTextureChain1;
        delete m_pGifTextureChain2;
        m_pVifDrawChain1 = 0;
        m_pVifDrawChain2 = 0;
        m_pGifTextureChain1 = 0;
        m_pGifTextureChain2 = 0;
        m_pLightChain = 0;
        m_pVifDrawChain = 0;
        m_pGifTextureChain = 0;
    }
}

// 0x00291484: ZRenderPS2::~ZRenderPS2 (64 bytes)
ZRenderPS2::~ZRenderPS2() {
    ZRender::Close();
}

// 0x00291508: ZRenderPS2::PixelAspectXY (376 bytes)
float ZRenderPS2::PixelAspectXY() const {
    int iMissingLinesX = 0;
    int iMissingLinesY = 0;
    g_CamPosOffsetY = 0;
    g_CamSizeOffsetY = 0;
    float fAspectCorrection = 1.0f;
    switch (static_cast<ZSysInterfacePS2 *>(g_pSysInterface)->m_iVideoMode) {
    case ZPS2Setup::DTV480p:
        iMissingLinesX = 96;
        g_CamPosOffsetY = 0.03437499701976776f;
        g_CamSizeOffsetY = 0.0677083283662796f;
        break;
    }
    if (static_cast<ZSysInterfacePS2 *>(g_pSysInterface)->m_iVideoMode == ZPS2Setup::PAL) {
        iMissingLinesY = 32;
        fAspectCorrection = 0.9345793724060059f;
        g_CamPosOffsetY = -0.03437499701976776f;
        g_CamSizeOffsetY = -0.0677083283662796f;
    }
    if (m_bWideScreen)
        return (float(GetSizeX() + iMissingLinesX) / float(GetSizeY() + iMissingLinesY)) * fAspectCorrection * 0.5625f;
    return (float(GetSizeX() + iMissingLinesX) / float(GetSizeY() + iMissingLinesY)) * fAspectCorrection * 0.75f;
}

// 0x00291680: ZRenderPS2::ToggleMode (144 bytes)
void ZRenderPS2::ToggleMode(int eMode) {
    ZSysInterfacePS2 *pSysInterface = static_cast<ZSysInterfacePS2 *>(g_pSysInterface);
    if (eMode != pSysInterface->m_iVideoMode && eMode != g_dVideoMode) {
        ZPS2Setup *pSetup = &m_Setup;
        pSysInterface->m_iVideoMode = eMode;
        g_dVideoMode = eMode;
        if (pSetup->SetupScreen(static_cast<ZPS2Setup::Mode>(eMode))) {
            pSetup->ClearDisplay(0);
            pSetup->ClearDraw(0);
        }
        SetSize(pSetup->GetDisplayBufferX(), pSetup->GetDisplayBufferY());
    }
}

// 0x00291710: ZRenderPS2::Init (352 bytes)
void ZRenderPS2::Init() {
    m_pVifDrawChain = 0;
    m_pGifTextureChain = 0;
    bool bSetupOk = m_Setup.SetupScreen(static_cast<ZPS2Setup::Mode>(g_dVideoMode));
    m_Setup.EnableFieldAliasing(true);
    m_Setup.SetZBufferDepth(4);
    m_Setup.EnableDither(false);
    m_Setup.Init();
    if (bSetupOk) {
        m_Setup.ClearDisplay(0);
        m_Setup.ClearDraw(0);
    }
    SetSize(m_Setup.GetDisplayBufferX(), m_Setup.GetDisplayBufferY());
    ZVifChain1 VifChain(m_GifSetRegs, sizeof(m_GifSetRegs));
    VifChain.Add64(GIF_TAG_NREG_ONE | GIF_TAG_EOP | GIF_TAG_NLOOP_FIVE);
    VifChain.Add64(GIF_REG_AD);
    VifChain.AddReg(GS_REG_TEX0_1, 0);
    VifChain.AddReg(GS_REG_TEX1_1, 0);
    VifChain.AddReg(GS_REG_MIPTBP1_1, 0);
    VifChain.AddReg(GS_REG_MIPTBP2_1, 0);
    VifChain.AddReg(GS_REG_TEXFLUSH, 0);
    m_bInitialized = true;
    V2 FontSize = { 1.0f, 2.0f };
    SetFontSize(FontSize);
}

// 0x00291870: ZRenderPS2::BeginScene (60 bytes)
bool ZRenderPS2::BeginScene() {
    ZRender::BeginScene();
    if (m_bInScene)
        return false;
    m_bInScene = true;
    return true;
}

// 0x002918ac: ZRenderPS2::EndScene (28 bytes)
bool ZRenderPS2::EndScene() {
    if (!m_bInScene)
        return false;
    m_bInScene = false;
    return true;
}

// 0x002918c8: ZRenderPS2::WaitVU0Done (80 bytes)
void ZRenderPS2::WaitVU0Done() {
    while (!g_bVU0Done) {
    }
    if (m_pLightChain) {
        m_pLightChain->Wait();
    }
}

// 0x00291918: ZRenderPS2::WaitVU1Done (168 bytes)
void ZRenderPS2::WaitVU1Done() {
    int lLoop = 0;
    while (!g_bVU1Done) {
        lLoop++;
        if (lLoop > VU1_WAIT_TIMEOUT) {
            uint32 lValue = VU1_WAIT_BGCOLOR;
            while (!g_bVU1Done) {
                *reinterpret_cast<volatile uint64 *>(GS_BGCOLOR_ADDRESS) = static_cast<uint64>(lValue);
                lValue = (lValue << 8) | (lValue >> 24);
            }
        }
    }
    if (m_pVifDrawChain) {
        m_pVifDrawChain->Wait();
    }
}

// 0x002919c0: GetDMAEndTime (152 bytes)
int GetDMAEndTime(int ch, void *args, void *addr) {
    if (ch != 1)
        ZDebugBreak();
    volatile int32 *pChannelControl = reinterpret_cast<volatile int32 *>(DMA_VIF1_CHCR);
    if (*pChannelControl < 0) {
        *pChannelControl = DMA_CHCR_START_VIF1 | DMA_CHCR_TRANSFER_IRQ;
    } else {
        g_bVU1Done = true;
        g_lVU1Time = g_pSysInterface->TimeStampCounter(0, 0) - g_lVU1Time;
    }
    ZSyncMemory();
    ZEnableInterrupts();
    return -1;
}

// 0x00291a58: ZRenderPS2::BeginGifChain (164 bytes)
void ZRenderPS2::BeginGifChain() {
    ZGifChain *pChain = m_pGifTextureChain;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(0);
    pChain->Add64(GIF_TAG_NREG_ONE | 1);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TRXPOS);
    pChain->Add64(GIF_TAG_NREG_ONE | 3);
    pChain->Add64(GIF_REG_AD);
    pChain->EndPacket();
}

// 0x00291afc: ZRenderPS2::EndGifChain (168 bytes)
void ZRenderPS2::EndGifChain() {
    ZGifChain *pChain = m_pGifTextureChain;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(0);
    pChain->Add64(0);
    pChain->Add64(GIF_REG_NOP);
    pChain->Add64(0);
    pChain->Add64(GIF_REG_NOP);
    pChain->Add64(0);
    pChain->Add64(GIF_REG_NOP);
    pChain->Add64(GIF_TAG_NREG_ONE | GIF_TAG_EOP | GIF_TAG_NLOOP_ONE);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64(0);
    pChain->Add64(GIF_REG_NOP);
    pChain->EndPacket();
}

// 0x00291ba4: ZRenderPS2::ExecuteDrawLists (636 bytes)
void ZRenderPS2::ExecuteDrawLists() {
    m_lNrVU1Chunks = 0;
    m_lStripCount = 0;
    EndGifChain();
    m_pGifTextureChain->BeginPacket();
    m_pGifTextureChain->Add32(DMATAG_END);
    m_pGifTextureChain->Add32(0);
    m_pGifTextureChain->Add64(0);
    m_pGifTextureChain->EndPacket();
    m_pVifDrawChain->BeginPacket();
    m_pVifDrawChain->Add32(DMATAG_END);
    m_pVifDrawChain->Add32(0);
    m_pVifDrawChain->Add64(VIF_MSKPATH3);
    m_pVifDrawChain->EndPacket();
    g_lVU1Time = g_pSysInterface->TimeStampCounter(0, 0);
    m_pVifDrawChain->SetIRQTagInterrupt(GetDMAEndTime, this);
    const uint32 disable_path3[4] = { VIF_MSKPATH3 | VIF_MSKPATH3_HIDE_PATH3, 0, 0, 0 };
    while (*reinterpret_cast<volatile uint32 *>(VIF1_STATUS) & VIF1_STATUS_BUSY) {
    }
    *reinterpret_cast<volatile uint128 *>(VIF1_FIFO) = *reinterpret_cast<const uint128 *>(disable_path3);
    ZSyncMemory();
    while (*reinterpret_cast<volatile uint32 *>(VIF1_STATUS) & VIF1_STATUS_BUSY) {
    }
    g_bVU1Done = false;
    m_pGifTextureChain->Execute();
    m_pVifDrawChain->Execute();
    if (m_pVifDrawChain == m_pVifDrawChain1) {
        m_pVifDrawChain = m_pVifDrawChain2;
        m_pGifTextureChain = m_pGifTextureChain2;
    } else {
        m_pVifDrawChain = m_pVifDrawChain1;
        m_pGifTextureChain = m_pGifTextureChain1;
    }
    m_pGifTextureChain->Reset();
    BeginGifChain();
    m_pVifDrawChain->Reset();
    m_pVifDrawChain->AddMicroProgramTag(DMATAG_REF | TEXTURE_SYNC_QWORDS, &uTexSync[4], 0);
}

// 0x00291e20: ZRenderPS2::Flip (564 bytes)
void ZRenderPS2::Flip() {
    WaitVU1Done();
    if (m_pRenderDraw)
        m_pRenderDraw->UpdateDynamic();
    ExecuteVU0Lists();
    char VifChainData[2048];
    ZVifChain1 VifChain(VifChainData, 0x80);
    static int64 lRemStartTime;
    g_pSysInterface->TimeStampCounter(0, 0);
    float fCyclesFrame = g_pSysInterface->CycSec / g_pSysInterface->m_fFramesPerSecond;
    int32 lCyclesWait = static_cast<int32>(fCyclesFrame * m_lMaxFrameInterval);
    lCyclesWait -= 100000;
    while (g_pSysInterface->TimeStampCounter(0, 0) - lRemStartTime < lCyclesWait) {
    }
    sceGsSyncV(0);
    int32 lDiffTime = static_cast<int32>(g_pSysInterface->TimeStampCounter(0, 0) - lRemStartTime);
    lRemStartTime = g_pSysInterface->TimeStampCounter(0, 0);
    m_FPS = static_cast<int32>(g_pSysInterface->CycSec / static_cast<float>(lDiffTime) + 0.5f);
    m_Setup.CopyDrawToDisplay(&VifChain);
    ZDMAChain *pChain = &VifChain;
    pChain->Execute();
    SetBackGroundColor(0);
    if (SysInput::instance)
        SysInput::instance->Update();
    m_Setup.UpdateDisplayOffset();
    WaitVU0Done();
    pChain->Wait();
    UpdateFlipCallBacks();
    ExecuteDrawLists();
}

// 0x00292054: ZRenderPS2::FadeScreen (476 bytes)
void ZRenderPS2::FadeScreen(float fTime, uint32 lColor) {
    WaitVU0Done();
    WaitVU1Done();
    sceGsSyncPath(0, 0);
    int32 lNrFrames = static_cast<int32>(fTime * g_pSysInterface->m_fFramesPerSecond);
    for (uint32 lFrame = 0; lFrame != lNrFrames; lFrame++) {
        sceGsSyncV(0);
        lColor &= 0xffffff;
        float fPercent = static_cast<float>(lFrame) / static_cast<float>(lNrFrames + 1);
        fPercent = fPercent * fPercent;
        int32 lPrc = static_cast<int32>(fPercent * 254.0f + 1.0f);
        lColor |= static_cast<uint32>(lPrc) << 24;
        m_Setup.ClearBuffer(lColor, m_Setup.GetDisplayBufferStart(), 0, 0, m_Setup.GetDisplayBufferX(), m_Setup.GetDisplayBufferY(), m_Setup.GetDisplayBufferX(), m_Setup.GetDisplayBufferY(), m_Setup.GetDisplayBufferDepth(), 0);
    }
    sceGsSyncV(0);
    lColor &= 0xffffff;
    m_Setup.ClearBuffer(0, m_Setup.GetDrawBufferStart(), 0, 0, m_Setup.GetDrawBufferX(), m_Setup.GetDrawBufferY(), m_Setup.GetDrawBufferX(), m_Setup.GetDrawBufferY(), m_Setup.GetDisplayBufferDepth(), 0);
    m_Setup.ClearBuffer(lColor, m_Setup.GetDisplayBufferStart(), 0, 0, m_Setup.GetDisplayBufferX(), m_Setup.GetDisplayBufferY(), m_Setup.GetDisplayBufferX(), m_Setup.GetDisplayBufferY(), m_Setup.GetDisplayBufferDepth(), 0);
}

// 0x00292230: ZRenderPS2::ParseConfiguration (184 bytes)
void ZRenderPS2::ParseConfiguration() {
    CConfiguration *pConfiguration = g_pSysInterface->GetConfiguration();
    if (pConfiguration) {
        int32 lDX;
        int32 lDY;
        m_Setup.GetDisplayOffset(lDX, lDY);
        int32 lAdjustDX = pConfiguration->GetGenericInt("AdjustDX", lDX);
        int32 lAdjustDY = pConfiguration->GetGenericInt("AdjustDY", lDY);
        m_Setup.SetDisplayOffset(lAdjustDX, lAdjustDY);
        m_Setup.UpdateDisplayOffset();
    }
}

// 0x002922e8: ZRenderPS2::InvalidateDraw (1152 bytes)
void ZRenderPS2::InvalidateDraw() {
    sceGsSyncPath(0, 0);
    WaitVU0Done();
    WaitVU1Done();
    memset(reinterpret_cast<void *>(SPR_ADDRESS), 0, SPR_SIZE);
    iIRQCounter = 0;
    iBufActive = 0x70003000;
    m_iNumColsInOutBuf = 0;
    m_pPrevTagSet = 0;
    m_iTagColCount = 0;
    ZRender::InvalidateDraw();
    if (m_pVifDrawChain1) {
        m_pLightChain->RemoveIRQTagInterrupt();
        m_pLightChain->RemoveIRQVifInterrupt();
        m_pGifTextureChain1->RemoveIRQTagInterrupt();
        m_pGifTextureChain2->RemoveIRQTagInterrupt();
        m_pVifDrawChain1->RemoveIRQTagInterrupt();
        m_pVifDrawChain1->RemoveIRQTagInterrupt();
        m_pVifDrawChain2->RemoveIRQVifInterrupt();
        m_pVifDrawChain2->RemoveIRQVifInterrupt();
        m_pLightChain->Reset();
        m_pGifTextureChain1->Reset();
        m_pGifTextureChain2->Reset();
        m_pVifDrawChain1->Reset();
        m_pVifDrawChain2->Reset();
        m_pLightChain->BeginPacket();
        m_pLightChain->Add32(DMATAG_END);
        m_pLightChain->Add32(0);
        m_pLightChain->Add64(0);
        m_pLightChain->EndPacket();
        m_pGifTextureChain1->BeginPacket();
        m_pGifTextureChain1->Add32(DMATAG_END);
        m_pGifTextureChain1->Add32(0);
        m_pGifTextureChain1->Add64(0);
        m_pGifTextureChain1->EndPacket();
        m_pGifTextureChain2->BeginPacket();
        m_pGifTextureChain2->Add32(DMATAG_END);
        m_pGifTextureChain2->Add32(0);
        m_pGifTextureChain2->Add64(0);
        m_pGifTextureChain2->EndPacket();
        m_pVifDrawChain1->BeginPacket();
        m_pVifDrawChain1->Add32(DMATAG_END);
        m_pVifDrawChain1->Add32(0);
        m_pVifDrawChain1->Add64(0);
        m_pVifDrawChain1->EndPacket();
        m_pVifDrawChain2->BeginPacket();
        m_pVifDrawChain2->Add32(DMATAG_END);
        m_pVifDrawChain2->Add32(0);
        m_pVifDrawChain2->Add64(0);
        m_pVifDrawChain2->EndPacket();
        m_pLightChain->Reset();
        m_pGifTextureChain1->Reset();
        m_pGifTextureChain2->Reset();
        m_pVifDrawChain1->Reset();
        m_pVifDrawChain2->Reset();
        BeginGifChain();
        PrepareLightChainBuild();
        m_pVifDrawChain = m_pVifDrawChain1;
        m_pGifTextureChain = m_pGifTextureChain1;
        m_pVifDrawChain->AddMicroProgramTag(DMATAG_REF | TEXTURE_SYNC_QWORDS, &uTexSync[4], 0);
    }
    g_bVU0Done = true;
    g_bVU1Done = true;
    g_lVU1Time = 0;
    FlushCache(0);
}

// 0x00292768: ZRenderPS2::ExecuteVU0Lists (220 bytes)
void ZRenderPS2::ExecuteVU0Lists() {
    uLastColBase = 0;
    iIRQCounter = 0;
    iBufActive = 0x70003000;
    m_iNumColsInOutBuf = 0;
    m_pPrevTagSet = 0;
    m_iTagColCount = 0;
    uint32 lUsedSize = m_pLightChain->GetUsedSize();
    if (lUsedSize != 5) {
        if (lUsedSize < 5)
            ZDebugBreak();
        g_bVU0Done = false;
        CloseUpLightChainBuild();
        m_pLightChain->SetIRQTagInterrupt(LightsDone, this);
        m_pLightChain->SetIRQVifInterrupt(LightsDone, this);
        m_pLightChain->Execute();
    } else {
        g_bVU0Done = true;
    }
}

// 0x00292844: ZRenderPS2::PrepareLightChainBuild (244 bytes)
void ZRenderPS2::PrepareLightChainBuild() {
    m_pLightChain->Reset();
    m_pLightChain->AddMicroProgram(VLightTest_Begin, VLightTest_End, 0);
    m_pLightChain->BeginPacket();
    m_pLightChain->Add32(DMATAG_CNT);
    m_pLightChain->Add32(0);
    m_pLightChain->Add64(LIGHT_CHAIN_BUILD_CODE);
    m_pLightChain->EndPacket();
    if (m_pLightChain->GetUsedSize() != 5)
        ZDebugBreak();
}

// 0x00292938: ZRenderPS2::CloseUpLightChainBuild (384 bytes)
void ZRenderPS2::CloseUpLightChainBuild() {
    ZVifChain0 *pChain = m_pLightChain;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(GIF_TAG_NREG_ONE);
    pChain->EndPacket();
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(0);
    pChain->EndPacket();
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(0);
    pChain->EndPacket();
    pChain->BeginPacket();
    pChain->Add32(DMATAG_END);
    pChain->Add32(0);
    pChain->Add64(0);
    pChain->EndPacket();
}

// 0x00292ab8: ZRenderPS2::AddFlipCallBack (68 bytes)
void ZRenderPS2::AddFlipCallBack(FLIPCALLBACK pCallBack, void *pData) {
    ZStackArray<8, ZFlipCallBack> *pCallBacks = &m_FlipCallBacks;
    ZFlipCallBack callBack = { pCallBack, pData };
    uint32 lIndex = pCallBacks->m_lNrEntries;
    if (lIndex + 1 > 8)
        ZDebugBreak();
    pCallBacks->m_lNrEntries = lIndex + 1;
    ZFlipCallBack *pEntry = pCallBacks->m_Array + lIndex;
    *pEntry = callBack;
}

// 0x00292afc: ZRenderPS2::UpdateFlipCallBacks (120 bytes)
void ZRenderPS2::UpdateFlipCallBacks() {
    if (g_bInNukeAndRestart) {
        m_FlipCallBacks.m_lNrEntries = 0;
        return;
    }
    ZStackArray<8, ZFlipCallBack> *pCallBacks = &m_FlipCallBacks;
    for (uint32 lIndex = 0; lIndex != m_FlipCallBacks.m_lNrEntries; lIndex++)
        pCallBacks->m_Array[lIndex].m_CallBack(pCallBacks->m_Array[lIndex].m_pData);
    m_FlipCallBacks.m_lNrEntries = 0;
}

struct SSprLightBuffer {
    uint32 m_lDmaTag;
    uint32 m_lColorAddr;
    uint64 m_uColorCount;
    uint32 m_aColors[1];
};

// 0x00292b74: DataLaunch (368 bytes)
void DataLaunch() {
    static uint32 uLastColBase;
    register uint32 uColBase __asm__("$8");
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) & DMA_CHCR_BUSY) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_PCR) = DMA_STAT_SPR1;
    *reinterpret_cast<volatile uint32 *>(DMA_STAT) = DMA_STAT_SPR1;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_MADR) = VU0_LIGHT_BUFFER_ADDRESS;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_SADR) = iBufActive & DMA_SPR_ADDRESS_MASK;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_QWC) = LIGHT_TRANSFER_QWC;
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "qmfc2 $8, $vf31\n\t"
        "pcpyud $8, $8, $0\n\t"
        "dsrl32 $8, $8, 0\n\t"
        ".set reorder\n\t"
        : "=r"(uColBase));
    if (iIRQCounter >= 2) {
        uint32 iLastBuf = iBufActive ^ SPR_BUFFER_OFFSET;
        SSprLightBuffer *pLastBuf = reinterpret_cast<SSprLightBuffer *>(iLastBuf);
        uint64 uID = pLastBuf->m_uColorCount;
        pLastBuf->m_lColorAddr += uLastColBase;
        if (uID != 0) {
            pLastBuf->m_uColorCount = 0;
            uint64 uAddr = pLastBuf->m_lColorAddr;
            uint32 *pCols = reinterpret_cast<uint32 *>(static_cast<uint32>(uAddr & DMA_TAG_ADDRESS_MASK) | DMA_CHAIN_UNCACHED_SEGMENT);
            for (int i = 0; i < uID; i++)
                pLastBuf->m_aColors[i] = pCols[i];
        }
        while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_BUSY) {
        }
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_SADR) = iLastBuf & DMA_SPR_ADDRESS_MASK;
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_QWC) = 0;
    }
    uLastColBase = uColBase;
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) = DMA_SPR1_CHCR_START;
    ZSyncMemory();
}

// 0x00292ce4: LightsDone (256 bytes)
int LightsDone(int ch, void *args, void *addr) {
    iIRQCounter++;
    ZSyncMemory();
    if (*reinterpret_cast<volatile uint32 *>(VIF0_STATUS) & VIF0_STALLED) {
        DataLaunch();
        ZWaitVU0Microprogram();
        *reinterpret_cast<volatile uint32 *>(VIF0_FORCE_BREAK) = VIF0_RESET;
        if (iIRQCounter >= 2)
            *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_SPR0_CHCR_START;
    } else {
        DataLaunch();
        if (iIRQCounter >= 2)
            *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_SPR0_CHCR_START;
        g_bVU0Done = true;
    }
    iBufActive ^= 0x800;
    ZSyncMemory();
    ZEnableInterrupts();
    return 0;
}
// 0x00292de4: ZRenderPS2::ProgressBar (408 bytes)
void ZRenderPS2::ProgressBar(float fPercent, uint32 dwColor1, uint32 dwColor2) {
    if (!m_bInitialized)
        return;
    float fUsePercent = fPercent < 1.0f ? fPercent : 1.0f;
    int32 lSizeX = static_cast<int32>(g_pSysInterface->m_v4ProgressBarRect[2] * GetSizeX());
    int32 lSizeY = static_cast<int32>(g_pSysInterface->m_v4ProgressBarRect[3] * GetSizeY());
    int32 lStartX = static_cast<int32>(g_pSysInterface->m_v4ProgressBarRect[0] * GetSizeX());
    int32 lStartY = static_cast<int32>((1.0f - (g_pSysInterface->m_v4ProgressBarRect[1] + g_pSysInterface->m_v4ProgressBarRect[3])) * GetSizeY());
    int32 lBarColor = dwColor1 & 0xffffff;
    int32 lEndY = lStartY + lSizeY;
    int32 lBarEndX = static_cast<int32>(lStartX + lSizeX * fUsePercent);
    bool bRemZBuffer = m_Setup.m_bZBufferEnabled;
    m_Setup.m_bZBufferEnabled = false;
    m_Setup.ClearBuffer(lBarColor, m_Setup.GetDisplayBufferStart(), lStartX, lStartY, lBarEndX, lEndY, m_Setup.GetDisplayBufferX(), m_Setup.GetDisplayBufferY(), m_Setup.GetDisplayBufferDepth(), 0);
    m_Setup.m_bZBufferEnabled = bRemZBuffer;
}

// 0x00292f7c: ZRenderPS2::MakeMe (36 bytes)
void ZRenderPS2::MakeMe(void *Parent) {
    Init();
}

// 0x00292fa0: ZRenderPS2::BackupFrontBuffer (116 bytes)
void ZRenderPS2::BackupFrontBuffer(uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY) {
    if (lStartX == lEndX) {
        m_Setup.CopyDisplayRegionToBuffer(m_Setup.GetDrawBufferStart(), 0, 0, m_Setup.GetDisplayBufferX(), m_Setup.GetDisplayBufferY(), FRAME_MASK_ALPHA);
    } else {
        uint32 lSizeX = lEndX - lStartX;
        uint32 lSizeY = lEndY - lStartY;
        uint32 lBuffer = m_Setup.GetDrawBufferStart() - lSizeX * lSizeY * sizeof(uint32) / 4;
        m_Setup.CopyDisplayRegionToBuffer(lBuffer, lStartX, lStartY, lEndX, lEndY, FRAME_MASK_ALPHA);
    }
}

// 0x00293014: ZRenderPS2::RestoreFrontBuffer (116 bytes)
void ZRenderPS2::RestoreFrontBuffer(uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY) {
    if (lStartX == lEndX) {
        m_Setup.CopyBufferToDisplayRegion(m_Setup.GetDrawBufferStart(), 0, 0, m_Setup.GetDisplayBufferX(), m_Setup.GetDisplayBufferY(), FRAME_MASK_ALPHA);
    } else {
        uint32 lSizeX = lEndX - lStartX;
        uint32 lSizeY = lEndY - lStartY;
        uint32 lBuffer = m_Setup.GetDrawBufferStart() - lSizeX * lSizeY * sizeof(uint32) / 4;
        m_Setup.CopyBufferToDisplayRegion(lBuffer, lStartX, lStartY, lEndX, lEndY, FRAME_MASK_ALPHA);
    }
}

// 0x00293088: ZRenderPS2::DrawFrontSprite (1948 bytes)
void ZRenderPS2::DrawFrontSprite(ZTexturePS2 *pTexture, uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY, float *vUVTopLeft, float *vUVBottomRight) {
    uint32 lBufferX = lEndX - lStartX;
    uint32 lBufferY = lEndY - lStartY;
    int ShadowColor[4];
    ShadowColor[3] = ShadowColor[2] = ShadowColor[1] = ShadowColor[0] = GS_COLOR_MAX;
    uint64 lOffsetX = GS_SPRITE_CENTER - ((m_Setup.GetDisplayBufferX() >> 1) * GS_FIXED_POINT_SCALE);
    uint64 lOffsetY = GS_SPRITE_CENTER - ((m_Setup.GetDisplayBufferY() >> 1) * GS_FIXED_POINT_SCALE);
    lOffsetX += lStartX << 4;
    lOffsetY += lStartY << 4;
    int Vertex[8] = { lOffsetX, lOffsetY, 1, 0, (lBufferX << 4) + lOffsetX, (lBufferY << 4) + lOffsetY, 1, 0 };

    float fOffsetX = 1.0f / lBufferX;
    float fOffsetY = 1.0f / lBufferX;
    float ST0[4] = { vUVTopLeft[0] + fOffsetX, vUVTopLeft[1] + fOffsetY, 1.0f, 0.0f };
    float ST1[4] = { vUVBottomRight[0] + fOffsetX, vUVBottomRight[1] + fOffsetY, 1.0f, 0.0f };

    bool bGotPalette = true;
    uint64 lNrColors = pTexture->m_lNrColors;
    char VifChainData[2048];
    ZVifChain1 VifChain(VifChainData, sizeof(VifChainData) / 16);
    const uint32 uQPal = PALETTE_QUADS;

    VifChain.BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | 6) << 32) | VIFCODE_FLUSH);
    VifChain.Add64(GIF_TAG_NREG_ONE | GIF_TAG_NLOOP_FOUR);
    VifChain.Add64(GIF_REG_AD);
    VifChain.AddReg(GS_REG_BITBLTBUF, static_cast<uint64>(1) << GS_BITBLTBUF_DBW_SHIFT);
    VifChain.AddReg(GS_REG_TRXPOS, 0);
    VifChain.AddReg(GS_REG_TRXREG, PALETTE_TRXREG);
    VifChain.AddReg(GS_REG_TRXDIR, 0);
    VifChain.Add64(GIF_TAG_IMAGE | GIF_TAG_EOP | uQPal);
    VifChain.Add64(0);
    VifChain.EndPacket();
    VifChain.AddRefPacket(reinterpret_cast<const void *>(pTexture->m_lOffsetPaletteData), uQPal, static_cast<uint64>(VIFCODE_DIRECT | uQPal) << 32);

    const int32 top_dimX = pTexture->GetSizeX();
    const int32 top_dimY = pTexture->GetSizeY();
    const uint32 uShift = bGotPalette ? (lNrColors <= SMALL_PALETTE_COLORS ? QUAD_SHIFT_PSMT4 : QUAD_SHIFT_PSMT8) : QUAD_SHIFT_PSMCT32;
    const uint32 uQTopSize = (top_dimX * top_dimY) >> uShift;
    MakeLocations(top_dimX, top_dimY, 3);
    const STexLevLoc &sTexLoc = sTexLevLoc[0];

    const uint128 *pData = reinterpret_cast<const uint128 *>(pTexture->m_lOffsetTextureData);
    VifChain.BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 5) << 32);
    VifChain.Add64(GIF_TAG_NREG_ONE | 3);
    VifChain.Add64(GIF_REG_AD);
    VifChain.AddReg(GS_REG_BITBLTBUF,
        (static_cast<uint64>(sTexLoc.up_mode) << GS_BITBLTBUF_DPSM_SHIFT) | (static_cast<uint64>(sTexLoc.buffer_width) << GS_BITBLTBUF_DBW_SHIFT) | ((static_cast<uint64>(sTexLoc.block) + PALETTE_BLOCKS) << GS_BITBLTBUF_DBP_SHIFT));
    VifChain.AddReg(GS_REG_TRXREG, (static_cast<uint64>(sTexLoc.up_dimY) << GS_TRXREG_RRH_SHIFT) | sTexLoc.up_dimX);
    VifChain.AddReg(GS_REG_TRXDIR, 0);
    VifChain.Add64(GIF_TAG_IMAGE | GIF_TAG_EOP | uQTopSize);
    VifChain.Add64(0);
    VifChain.EndPacket();
    VifChain.AddRefPacket(pData, uQTopSize, static_cast<uint64>(VIFCODE_DIRECT | uQTopSize) << 32);

    VifChain.BeginEndPacket(0);
    VifChain.Add32(0);
    VifChain.Add32(0);
    VifChain.Add32(VIFCODE_FLUSH);
    VifChain.BeginDirectPacket();
    VifChain.BeginGifPacket(&g_GifTagRegsAD);
    VifChain.AddReg(GS_REG_TEX1_1, 0);
    const uint32 tbw = MakeBufWidth(top_dimX, bGotPalette);
    const uint32 tw = HighestBit(top_dimX);
    const uint32 th = HighestBit(top_dimY);
    const int32 mode = bGotPalette ? (lNrColors <= SMALL_PALETTE_COLORS ? GS_PSMT4 : GS_PSMT8) : GS_PSMCT32;
    VifChain.AddReg(GS_REG_TEX0_1,
        (static_cast<uint64>(bGotPalette ? GS_TEX0_CLD_LOAD | GS_TEX0_TCC_RGBA : GS_TEX0_TCC_RGBA) << GS_TEX0_TCC_SHIFT) | (static_cast<uint64>((1 << th) < top_dimY ? th + 1 : th) << GS_TEX0_TH_SHIFT) | (static_cast<uint64>((1 << tw) < top_dimX ? tw + 1 : tw) << GS_TEX0_TW_SHIFT) | (static_cast<uint64>(mode) << GS_TEX0_PSM_SHIFT) | (static_cast<uint64>(tbw) << GS_TEX0_TBW_SHIFT) | PALETTE_BLOCKS);
    m_Setup.AddDisplayFrameBufferRegs(&VifChain, FRAME_MASK_ALPHA);
    VifChain.AddReg(GS_REG_SCISSOR_1,
        static_cast<uint64>(m_Setup.GetDisplayBufferX() << 16) | (static_cast<uint64>(m_Setup.GetDisplayBufferY()) << 48));
    VifChain.AddReg(GS_REG_TEST_1, GS_TEST_ZTE_ALWAYS);
    VifChain.AddReg(GS_REG_CLAMP_1, 0);
    VifChain.AddReg(GS_REG_ALPHA_1, 0);
    VifChain.AddReg(GS_REG_ZBUF_1, m_Setup.GetGifRegZBufferDisable());
    VifChain.AddReg(GS_REG_FOGCOL, 0);
    VifChain.EndGifPacket();
    VifChain.BeginGifPacket(m_Setup.m_GifTagRegsTextureSprite);
    VifChain.Add128(*reinterpret_cast<const uint128 *>(ST0));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(ShadowColor));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Vertex));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(ST1));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(ShadowColor));
    VifChain.Add128(*reinterpret_cast<const uint128 *>(Vertex + 4));
    VifChain.EndGifPacket();
    VifChain.EndDirectPacket();
    VifChain.EndPacket();
    sceGsSyncV(0);
    VifChain.Execute();
    VifChain.Wait();
}

// 0x00293824: ZRenderPS2::UpdateShortCuts (8 bytes)
void ZRenderPS2::UpdateShortCuts() {}

// 0x0029382c: ZRenderPS2::DrawMemory (8 bytes)
void ZRenderPS2::DrawMemory(uint32) {}

// 0x00293834: ZRenderPS2::DrawMemoryDisplay (8 bytes)
void ZRenderPS2::DrawMemoryDisplay(ZVifChain1 *, const uint16 *, uint32, uint32) {}

// 0x0029383c: ZRenderPS2::PlotStatCounters (8 bytes)
void ZRenderPS2::PlotStatCounters() {}

// 0x00293844: ZRenderPS2::DrawMemoryDisplayText (8 bytes)
void ZRenderPS2::DrawMemoryDisplayText(uint32, uint32) {}

// 0x0029384c: ZRenderPS2::OnKeyDown (8 bytes)
void ZRenderPS2::OnKeyDown(int32 nVirtKey) {}

// 0x00293854: ZRenderPS2::OnKeyUp (8 bytes)
void ZRenderPS2::OnKeyUp(int32 nVirtKey) {}

// 0x0029385c: ZRenderPS2::OnChar (8 bytes)
void ZRenderPS2::OnChar(char chCharCode) {}

// 0x00293864: ZRenderPS2::ConsoleDraw (8 bytes)
void ZRenderPS2::ConsoleDraw() {}

// 0x0029386c: ZRenderPS2::OnSize (8 bytes)
void ZRenderPS2::OnSize(int32 sx, int32 sy) {}

// 0x00293874: ZRenderPS2::OnPaint (8 bytes)
void ZRenderPS2::OnPaint(uint32 hdc) {}

// 0x00459b98: ZRenderPS2::ResetTimes (8 bytes)
void ZRenderPS2::ResetTimes() {}

// 0x00459ba0: ZRenderPS2::AddDrawList (8 bytes)
void ZRenderPS2::AddDrawList(ZCAMERA *ZCamPtr, BlkMem *pBlkMem) {}

// 0x00459ba8: ZRenderPS2::DrawMouse (8 bytes)
void ZRenderPS2::DrawMouse(int Restore) {}

// 0x00459bb0: ZRenderPS2::GetDisplayOffset (24 bytes)
void ZRenderPS2::GetDisplayOffset(int32 &dx, int32 &dy) {
    m_Setup.GetDisplayOffset(dx, dy);
}

// 0x00459bc8: ZRenderPS2::SetDisplayOffset (24 bytes)
void ZRenderPS2::SetDisplayOffset(int32 dx, int32 dy) {
    m_Setup.SetDisplayOffset(dx, dy);
}
#endif
