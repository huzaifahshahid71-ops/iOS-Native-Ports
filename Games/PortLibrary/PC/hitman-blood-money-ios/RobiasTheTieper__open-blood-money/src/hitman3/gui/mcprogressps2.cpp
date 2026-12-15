#include "openblood/include_asm.h"
#include "hitman3/gui/mcprogressps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/drawing/_ps2/loader_sequence_player_ps2.h"
#include "engine/serializerlib/_ps2/filestreamps2.h"
#include "engine/system/sync.h"
#include "engine/system/_ps2/interrupts.h"

extern "C" void *sceGsSyncVCallback(int (*pCallback)(int));

int ProgressHandler(int a);

int g_startx = 88;
int g_starty = 366;
int g_height = 8;
int g_width = 337;
int g_lTotal = 0;
uint32 g_barcolor[4] = { 93, 15, 15, 255 };
bool g_bType = false;
float g_fFakedProgress = 0.0f;
float g_advancespeed = 1.0f;
float g_minadvancespeed = 0.0005f;
float g_readme = 0.0f;

enum {
    GS_PRIM_SPRITE = 6,
    GS_TEST_ZTST_ALWAYS = 0x20000,
    GS_TEST_ZTE_ZTST_ALWAYS = 0x30000,
    GS_CLAMP_CLAMP_UV = 5,
    GS_ALPHA_SOURCE_TIMES_ALPHA = 0x88,
    GIF_REGS_XYZ2_RGBAQ = 0x15
};

static const uint64 GIF_TAG_NREG_TWO = static_cast<uint64>(2) << 60;

// 0x003bc914: ProgressHandler (1168 bytes)
// Debug signature: static int ProgressHandler(/* a0 4 */ int a)
#ifdef NON_MATCHING
int ProgressHandler(int) {
    uint32 aFloats[32];
    uint8 VifChainData[1000];

    LoadHandlerInit(aFloats);
    g_interrupt = true;
    ZVifChain1 VifChain(VifChainData, sizeof(VifChainData) / 16);
    int32 lRight;
    float fPct;
    float fAdvance;
    int32 lLeft;
    int32 lTop;
    int32 lBottom;

    if (g_bType) {
        fPct = static_cast<float>(ZMCInputStream::m_lTotalRead) / g_lTotal;
    } else {
        fPct = static_cast<float>(ZMCOutputStream::m_lTotalWritten) / g_lTotal;
    }
    if (fPct > 1.0f)
        fPct = 1.0f;
    fAdvance = (fPct - g_fFakedProgress) * g_advancespeed;
    fAdvance = fAdvance > g_minadvancespeed ? fAdvance : g_minadvancespeed;
    g_fFakedProgress += fAdvance;
    g_fFakedProgress = g_fFakedProgress > 1.0f ? 1.0f : g_fFakedProgress;
    g_readme = g_fFakedProgress;
    lRight = g_startx + static_cast<int32>(g_fFakedProgress * g_width) + 0x700;
    lLeft = (g_startx + 0x700) << 4;
    lRight <<= 4;
    lTop = (g_starty + 0x700) << 4;
    lBottom = (g_starty + g_height + 0x700) << 4;

    VifChain.BeginCntPacket(0);
    VifChain.SetNopPacket();
    VifChain.SetNopPacket();
    VifChain.SetFlushPacket();
    VifChain.BeginDirectPacket();
    VifChain.BeginGifPacket(&g_GifTagRegsAD);
    g_jrsetup->AddDisplayFrameBufferRegs(&VifChain, 0);
    VifChain.AddReg(GS_REG_TEST_1, GS_TEST_ZTST_ALWAYS);
    VifChain.AddReg(GS_REG_SCISSOR_1,
        static_cast<uint64>(g_jrsetup->GetDisplayBufferX() << 16) | (static_cast<uint64>(g_jrsetup->GetDisplayBufferY()) << 48));
    VifChain.EndGifPacket();
    VifChain.EndDirectPacket();
    VifChain.EndPacket();

    uint64 uNloop = 5;
    VifChain.BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | (uNloop + 8)) << 32);
    VifChain.Add64(uNloop | GIF_TAG_NREG_ONE | GIF_TAG_EOP);
    VifChain.Add64(GIF_REG_AD);
    VifChain.Add64(GS_TEST_ZTE_ZTST_ALWAYS);
    VifChain.Add64(GS_REG_TEST_1);
    VifChain.Add64(0);
    VifChain.Add64(GS_REG_PABE);
    VifChain.Add64(GS_CLAMP_CLAMP_UV);
    VifChain.Add64(GS_REG_CLAMP_1);
    VifChain.Add64(1);
    VifChain.Add64(GS_REG_COLCLAMP);
    VifChain.Add64(GS_ALPHA_SOURCE_TIMES_ALPHA);
    VifChain.Add64(GS_REG_ALPHA_1);
    VifChain.AddReg(GIF_REG_AD, GIF_TAG_NREG_ONE | GIF_TAG_EOP | 1);
    VifChain.AddReg(GS_REG_PRIM, GS_PRIM_SPRITE);
    VifChain.AddReg(GIF_REGS_XYZ2_RGBAQ, GIF_TAG_NREG_TWO | GIF_TAG_EOP | 2);
    VifChain.Add32(lLeft);
    VifChain.Add32(lTop);
    VifChain.Add32(0);
    VifChain.Add32(0);
    VifChain.Add128(*reinterpret_cast<const uint128 *>(g_barcolor));
    VifChain.Add32(lRight);
    VifChain.Add32(lBottom);
    VifChain.Add32(0);
    VifChain.Add32(0);
    VifChain.Add128(*reinterpret_cast<const uint128 *>(g_barcolor));
    VifChain.EndPacket();

    VifChain.AddRefPacket(0, 0, static_cast<uint64>(VIFCODE_FLUSHA) << 32);
    VifChain.BeginEndPacket(0);
    VifChain.EndPacket();
    VifChain.Execute();
    VifChain.Wait();

    g_interrupt = false;
    LoadHandlerExit(aFloats);
    ZSyncMemory();
    ZEnableInterrupts();
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hitman3/gui/mcprogressps2/003bc914.s", ob_003bc914);
#endif

// 0x003bcda4: SaveProgress_Init (120 bytes)
void SaveProgress_Init(int lTotalBytes, bool bLoad, float advanceSpeed) {
    g_fFakedProgress = 0.0f;
    g_lTotal = lTotalBytes;
    g_bType = bLoad;
    g_advancespeed = advanceSpeed;
    if (advanceSpeed > 1.0f)
        g_advancespeed = 1.0f;
    ZMCInputStream::m_lTotalRead = 0;
    ZMCOutputStream::m_lTotalWritten = 0;
#if defined(OPENBLOOD_TARGET_PS2)
    ZRenderPS2 *pRenderDraw = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    pRenderDraw->WaitVU1Done();
#endif
    sceGsSyncVCallback(ProgressHandler);
}

// 0x003bce1c: SaveProgress_End (24 bytes)
void SaveProgress_End() {
    sceGsSyncVCallback(0);
}

