#include "engine/drawing/old/_ps2/z2dfunctions.h"
#include "engine/drawing/old/_ps2/ZPS2Setup.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/debugbreak.h"
#include "openblood/crt.h"
#include "engine/drawing/_ps2/zdmachain.h"

// The VU1 microprogram the screen-pass chain currently has loaded. The old
// renderer switches between the index and screen-pass programs and asserts
// that the expected one is active before it appends a transfer.
enum VU1PROGRAMTYPE {
    VU1PROGRAM_None = 0,
    VU1PROGRAM_Index = 1,
    VU1PROGRAM_ScreenPass = 2,
    VU1PROGRAM_CopyChain = 3,
    VU1PROGRAM_Shimmer = 4
};

// The microcode blobs live in .vutext, which keeps only the assembler's own
// labels: VUScrPass_Begin starts the shared screen-pass program and the other
// labels name the first byte of a program's final 8-byte instruction.
extern const uint8 VUScrPass_Begin[];
extern const uint8 IndexFetch[];
extern const uint8 sprite_64x16_UV[];
extern const uint8 VUInitScrPass[];
extern const uint8 IndexFetchInitRegs[];
extern const uint8 VUScrPass_End[];
extern const uint8 sprite_XxY_ST[];
extern const uint8 sprite_XxY_Noise[];
extern const uint8 sprite_64x16_ST[];
extern const uint8 DrawShimmer[];

// The page list builder stores one 64 bit VIF register-write seed per buffer
// column; the frame buffer column carries the STCOL code alone and the Z
// buffer column adds the column selector in the high word.
static const uint64 PAGELIST_SEED_FRAME = 0x31000000;
static const uint64 PAGELIST_SEED_ZBUF = 0x131000000;

static const uint32 PAGELIST_FLAG_FILL = 8;
static const uint32 PAGELIST_FLAG_ZBUF = 4;

static const uint64 PAGELIST_CLUT_TRANSFER = 0x6c02800001000101;
static const uint64 PAGELIST_ROW_FLUSH = 0x3000000001000103;
static const uint64 PAGELIST_RUN_ALPHA = 0x3000000000000000;
static const int PAGELIST_FILL_TAG = 0x306;
static const int PAGELIST_PAGE_TAG = 0x316;
static const uint64 PAGELIST_FILL_REGS = 0x2000400000008002;
static const uint64 PAGELIST_ZBUF_REGS = 0x4000400000008002;
static const uint64 PAGELIST_PAGE_REGS = 0x4000400000008060;

static const uint32 PACKET_FILTER_SCALE_X = 0x42000000;
static const uint32 PACKET_FILTER_SCALE_Y = 0x41800000;
static const uint64 PACKET_FILTER_RUN_TAG = 0x41ab400000008000;

static const uint32 PAGELIST_DIRECT = 0x5000000;
static const uint32 PAGELIST_UNPACK_FRAME = 0x6e00c003;
static const uint32 PAGELIST_UNPACK_TEX = 0x6e00c004;
static const uint32 PAGELIST_UNPACK_ZBUF = 0x6e00c005;

// VIFcodes and packet words the 2D transfer chains append: a FLUSHE word, a
// FLUSH followed by a DIRECT transfer of N quadwords, and the GS transfer
// register selectors that the VU1 2D microprogram reads.
static const uint64 PACKET_FLUSH_DIRECT2 = 0x5000000211000000;
static const uint64 PACKET_FLUSH_DIRECT6 = 0x5000000611000000;
static const uint64 PACKET_FLUSH_DIRECT7 = 0x5000000711000000;
static const uint64 PACKET_FLUSH_DIRECT10 = 0x5000000A11000000;
static const uint64 PACKET_FLUSH_DIRECT15 = 0x5000000F11000000;
static const uint64 PACKET_INDEX_CLAMP = 0x3F80000080808080;

// Microprogram upload tags: MSCAL starts the program whose entry address sits
// in the command's low 16 bits, the micro memory base is set before the call
// and the row register is reset between the tags.
static const uint32 PACKET_MSCAL_TAG = 0x01000101;
static const uint64 PACKET_ROW_FLUSH = 0x1100000000000000;
static const uint32 PACKET_MICRO_BASE = 0x2000200;
static const uint32 PACKET_MICRO_BANK = 3;
static const uint64 PACKET_MICRO_BASE_QW = 0x0300000002000200;
static const uint64 PACKET_FLUSH_DIRECT5 = 0x5000000511000000;

// Sprite chain tags: the FLUSH/MSCAL pair loads the sprite microprogram, the
// alpha-blended descriptor carries the sprite flags in its high word and the
// run tag ends the register list.
static const uint64 PACKET_FLUSH_MSCAL = 0x1100000001000101;
static const int PACKET_SPRITE_FIXED = 0x216;
static const int PACKET_SPRITE_ALPHA_SHIFT = 6;
static const uint32 PACKET_SPRITE_RUN_TAG = 0x5252;
static const uint64 PACKET_SPRITE_AD_REGS = 0x52525252;
static const uint32 PACKET_SPRITE_ROW = 0xd809;
static const int PACKET_NOISE_FIXED = 0x21c;
static const int PACKET_SHIMMER_FIXED = 0x214;
static const uint64 PACKET_NOISE_MICRO_BASE = 0x0300000002000200;
static const uint64 PACKET_NOISE_ROW = 0x6c0603fa00000000;
static const uint64 PACKET_FLUSHA_PAIR = 0x1300000013000000;

static const uint64 PACKET_SHIMMER_MICRO_BASE = 0x03000000020001fc;
static const uint64 PACKET_SHIMMER_ROW = 0x6c0c800001000101;

// The 2D filter chain uploads its own microprogram variant: the base quadword
// carries the bank selector in its high word and the micro memory base in its
// low word, and the run tag carries the sprite count in its low word.
static const uint64 PACKET_FILTER_MICRO_BASE = 0x6c04800002000200;
static const uint64 PACKET_SPRITE_RUN_BASE = 0x4000400000008000;
static const uint64 PACKET_SHRINK_RUN_TAG = 0x410b400000008000;

Z2DFunctions g_2DFunctions;
int32 g_bDebugShimmer = 0;
uint32 g_lCurrentVUProgramType = 0;

static uint32 uSeed2 = 0x25bd1ea;

static inline void SetRotateMatrix(float *m0, const float fAngleX, const float fAngleY) {
    float fCosX = fast_cos(fAngleX);
    float fSinY = fast_sin(fAngleY);
    m0[6] = fCosX;
    m0[7] = fSinY;
    m0[8] = 0.0f;
    float fSinX = -fast_sin(fAngleX);
    float fCosY = fast_cos(fAngleY);
    m0[4] = fCosY;
    m0[3] = fSinX;
    m0[5] = 0.0f;
}

// 0x0029387c: Z2DFunctions::Z2DFunctions (216 bytes)
Z2DFunctions::Z2DFunctions() {
    g_lCurrentVUProgramType = 0;
    m_bInitialized = false;
    m_pSetup = 0;
    memset(m_FrameIncreaseRef, 0, sizeof(m_FrameIncreaseRef));
    memset(m_TexIncreaseRef, 0, sizeof(m_TexIncreaseRef));
    for (uint32 i = 1; i != 40; i++) {
        m_TexIncreaseRef[i * 4] = 0x20;
        m_FrameIncreaseRef[i * 4] = 1;
    }
    memset(m_HalfScreenFrameIncreaseRef, 0, sizeof(m_HalfScreenFrameIncreaseRef));
    memset(m_HalfScreenTexIncreaseRef, 0, sizeof(m_HalfScreenTexIncreaseRef));
    for (uint32 i = 1; i != 40; i++) {
        if (i % 4 != 0) {
            m_HalfScreenTexIncreaseRef[i * 4] = 0x20;
            m_HalfScreenFrameIncreaseRef[i * 4] = 1;
        } else {
            m_HalfScreenTexIncreaseRef[i * 4] = 0xa0;
            m_HalfScreenFrameIncreaseRef[i * 4] = 5;
        }
    }
}

// 0x00293954: Z2DFunctions::Init (528 bytes)
void Z2DFunctions::Init(ZPS2Setup *pSetup) {
    if (m_bInitialized && m_lPaletteBufferStart == pSetup->GetTextureEnd()
        && pSetup->GetDrawBufferX() == m_lSizeX
        && pSetup->GetDrawBufferY() == m_lSizeY) {
        return;
    }
    m_pSetup = pSetup;
    m_bInitialized = true;
    for (uint32 a = 0; a != 0x100; a++) {
        const int32 iValue = a < 0x80 ? 0 : a - 0x7f;
        m_ILP_Palette[a] = (iValue << 24) | (iValue << 16) | (iValue << 8) | iValue;
        float fValue = iValue / 127.0f;
        if (fValue > 1.0f)
            fValue = 1.0f;
        fValue = fValue * fValue;
        fValue = fValue * fValue;
        fValue = fValue * fValue;
        fValue = fValue * fValue;
        fValue = fValue * 128.0f;
        const int32 iValuePow = static_cast<int32>(fValue + 0.5f);
        m_ILP_Palette_pow[a] = (iValuePow << 24) | (iValuePow << 16) | (iValuePow << 8) | iValuePow;
        uint32 lColor = a;
        m_LinearRGBAPalette[a] = (lColor << 24) | (lColor << 16) | (lColor << 8) | lColor;
        m_LinearAPalette[a] = (a << 24) | 0x808080;
        lColor = a >> 1;
        m_LinearRGBAHalfPalette[a] = (lColor << 24) | (lColor << 16) | (lColor << 8) | lColor;
    }
    PreparePaletteForTransfer(m_LinearAPalette);
    PreparePaletteForTransfer(m_LinearRGBAPalette);
    PreparePaletteForTransfer(m_LinearRGBAHalfPalette);
    PreparePaletteForTransfer(m_ILP_Palette);
    PreparePaletteForTransfer(m_ILP_Palette_pow);
    m_lPaletteBufferStart = pSetup->GetTextureEnd() - 0x100;
    m_lSizeX = pSetup->GetDrawBufferX();
    m_lSizeY = pSetup->GetDrawBufferY();
    m_lDrawPage = pSetup->m_lDrawBufferStart >> 11;
    m_lDisplayPage = pSetup->m_lDisplayBufferStart >> 11;
    m_lZPage = pSetup->m_lDrawZBufferStart >> 11;
    ScissorReset();
}

// 0x00293b64: Z2DFunctions::ScissorReset (36 bytes)
void Z2DFunctions::ScissorReset() {
    m_Scissor[0] = 0;
    m_Scissor[1] = m_lSizeX - 1;
    m_Scissor[2] = 0;
    m_Scissor[3] = m_lSizeY - 1;
}

// 0x00293b88: Z2DFunctions::TransferProgram (100 bytes)
void Z2DFunctions::TransferProgram(ZVifChain1 *pChain) const {
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(static_cast<uint64>(VIFCODE_FLUSH) << 32);
    pChain->AddMicroProgram(VUScrPass_Begin, VUScrPass_End, 0);
    g_lCurrentVUProgramType = VU1PROGRAM_None;
}

// 0x00293bec: Z2DFunctions::InitIndex (164 bytes)
void Z2DFunctions::InitIndex(ZVifChain1 *pChain) const {
    uint32 lInit = VU1PROGRAM_Index;
    uint64 lOffset1 = PACKET_MICRO_BASE;
    lOffset1 |= static_cast<uint64>(PACKET_MICRO_BANK) << 56;
    const uint32 lRun = (reinterpret_cast<uint32>(&IndexFetchInitRegs[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
    g_lCurrentVUProgramType = lInit;
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_ROW_FLUSH);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(lOffset1);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64((static_cast<uint64>(lRun | VIFCODE_MSCAL) << 32) | PACKET_MSCAL_TAG);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_ROW_FLUSH);
}

// 0x00293c90: Z2DFunctions::ExecuteIndex (52 bytes)
uint32 Z2DFunctions::ExecuteIndex() const {
    if (g_lCurrentVUProgramType != VU1PROGRAM_Index) {
        ZDebugBreak();
    }
    const uint32 lRun = (reinterpret_cast<uint32>(&IndexFetch[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
    return lRun;
}

// 0x00293cc4: Z2DFunctions::InitScrPass (152 bytes)
void Z2DFunctions::InitScrPass(ZVifChain1 *pChain) const {
    const uint32 iInitScrPass_LineNumber = VU1PROGRAM_ScreenPass;
    g_lCurrentVUProgramType = iInitScrPass_LineNumber;
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_ROW_FLUSH);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_MICRO_BASE_QW);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64((static_cast<uint64>((reinterpret_cast<uint32>(&VUInitScrPass[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE | VIFCODE_MSCAL) << 32) | PACKET_MSCAL_TAG);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_ROW_FLUSH);
}

// 0x00293d5c: Z2DFunctions::ExecuteScrPassUV (52 bytes)
uint32 Z2DFunctions::ExecuteScrPassUV() const {
    if (g_lCurrentVUProgramType != VU1PROGRAM_ScreenPass) {
        ZDebugBreak();
    }
    const uint32 lRun = (reinterpret_cast<uint32>(&sprite_64x16_UV[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
    return lRun;
}

// 0x00293d90: Z2DFunctions::PreparePaletteForTransfer (112 bytes)
void Z2DFunctions::PreparePaletteForTransfer(uint32 *pPalette) const {
    uint32 palette[256];
    memcpy(palette, pPalette, sizeof(palette));
    for (uint32 i = 0; i != 256; i++) {
        uint32 swizzled = (i & 0xe7) + ((i & 0x08) << 1) + ((i & 0x10) >> 1);
        pPalette[swizzled] = palette[i];
    }
}

// 0x00293e00: Z2DFunctions::AddPaletteTransfer (288 bytes)
void Z2DFunctions::AddPaletteTransfer(ZVifChain1 *pChain, const uint32 *pPalette, uint32 lClut) const {
    if (lClut == 0xffffffff) {
        lClut = m_lPaletteBufferStart;
    }
    uint32 uDstPtrClut = lClut >> 6;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT6);
    pChain->Add64((static_cast<uint64>(1) << 60) | 4);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(uDstPtrClut) << 32) | (static_cast<uint64>(1) << 48));
    pChain->Add64(GS_REG_BITBLTBUF);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TRXPOS);
    pChain->Add64((static_cast<uint64>(1) << 36) | 0x10);
    pChain->Add64(GS_REG_TRXREG);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TRXDIR);
    pChain->Add64((static_cast<uint64>(1) << 59) | 0x8040);
    pChain->Add64(0);
    pChain->EndPacket();
    pChain->Add32(DMATAG_REF | 0x40);
    pChain->Add32(reinterpret_cast<uint32>(pPalette));
    pChain->Add64(static_cast<uint64>(VIFCODE_DIRECT | 0x40) << 32);
}

// 0x00293f20: Z2DFunctions::AddTextureTransfer (340 bytes)
void Z2DFunctions::AddTextureTransfer(ZVifChain1 *pChain, const void *pIndices, uint32 lSizeX, uint32 lSizeY, uint32 lDest) const {
    pChain->BeginPacket();
    const uint32 uQsize = (lSizeX * lSizeY) >> 4;
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT5);
    pChain->Add64((static_cast<uint64>(1) << 60) | 3);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(lSizeX >> 6) << 48) | (static_cast<uint64>(lDest) << 32) | PACKET_FLUSHA_PAIR);
    pChain->Add64(GS_REG_BITBLTBUF);
    pChain->Add64((static_cast<uint64>(lSizeY) << 32) | lSizeX);
    pChain->Add64(GS_REG_TRXREG);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TRXDIR);
    pChain->Add64(static_cast<uint64>(uQsize) | (static_cast<uint64>(1) << 59) | 0x8000);
    pChain->Add64(0);
    pChain->EndPacket();
    pChain->Add32(DMATAG_REF | uQsize);
    pChain->Add32(reinterpret_cast<uint32>(pIndices));
    pChain->Add64(static_cast<uint64>(VIFCODE_DIRECT | uQsize) << 32);
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(static_cast<uint64>(VIFCODE_FLUSH) << 32);
}

// 0x00294074: Z2DFunctions::GetIndexerClampValue (84 bytes)
const uint64 Z2DFunctions::GetIndexerClampValue(const int iNrChannelNum) const {
    if (iNrChannelNum == 3) {
        return (static_cast<uint64>(m_lSizeY - 1) << 34) | (static_cast<uint64>(m_lSizeX - 1) << 14) | 0xa;
    }
    return iNrChannelNum == 2 ? 0x20f73 : 0xf73;
}

// 0x002940c8: Z2DFunctions::PrepareIndexAddAndRemapPass (296 bytes)
void Z2DFunctions::PrepareIndexAddAndRemapPass(ZVifChain1 *pChain, const int iNrChannelNum, const bool bAlphaSet) const {
    const int nloop = bAlphaSet ? 3 : 2;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    // Spelled inline so the two code words stay separate OR steps of the
    // packet word, the way the original compiled them.
    pChain->Add64((static_cast<uint64>(VIFCODE_DIRECT | (nloop + 1)) << 32) | VIFCODE_FLUSH);
    pChain->Add64(static_cast<uint64>(nloop) | (static_cast<uint64>(1) << 60) | 0x8000);
    pChain->Add64(GIF_REG_AD);
    if (bAlphaSet) {
        pChain->Add64((static_cast<uint64>(1) << 39) | 0x29);
        pChain->Add64(GS_REG_ALPHA_2);
    }
    pChain->Add64(g_2DFunctions.GetIndexerClampValue(iNrChannelNum));
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->EndPacket();
}

// 0x002941f0: Z2DFunctions::SetDefaultIndexCopyRegs (364 bytes)
void Z2DFunctions::SetDefaultIndexCopyRegs(ZVifChain1 *pChain, uint32 lChannel) const {
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT10);
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8009);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(1) << 39) | 0x2A);
    pChain->Add64(GS_REG_ALPHA_2);
    pChain->Add64(0x20000);
    pChain->Add64(GS_REG_TEST_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_XYOFFSET_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_FBA_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->Add64(1);
    pChain->Add64(GS_REG_TEX1_2);
    pChain->Add64((static_cast<uint64>(m_Scissor[3]) << 48) | (static_cast<uint64>(m_Scissor[2]) << 32) | (static_cast<uint64>(m_Scissor[1]) << 16) | m_Scissor[0]);
    pChain->Add64(GS_REG_SCISSOR_2);
    pChain->Add64(GetIndexerClampValue(lChannel));
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64(PACKET_INDEX_CLAMP);
    pChain->Add64(GS_REG_RGBAQ);
    pChain->EndPacket();
}

// 0x0029435c: Z2DFunctions::SetDefaultRegs (596 bytes)
void Z2DFunctions::SetDefaultRegs(ZVifChain1 *pChain, uint32 lColor, bool bPointSampling) const {
    pChain->BeginCntPacket(PACKET_FLUSH_DIRECT15);
    pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x800E);
    pChain->AddReg(GS_REG_TEXFLUSH, 0);
    pChain->AddReg(GS_REG_PABE, 0);
    pChain->AddReg(GS_REG_TEXA, (static_cast<uint64>(0x81) << 32) | 0x807F);
    pChain->AddReg(GS_REG_PRMODECONT, 1);
    pChain->AddReg(GS_REG_COLCLAMP, 1);
    pChain->AddReg(GS_REG_DTHE, 0);
    pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(1) << 39) | 0x2A);
    pChain->AddReg(GS_REG_TEST_2, 0x20000);
    pChain->AddReg(GS_REG_XYOFFSET_2, 0);
    pChain->AddReg(GS_REG_FBA_2, 0);
    if (bPointSampling) {
        pChain->AddReg(GS_REG_TEX1_2, 1);
    } else {
        pChain->AddReg(GS_REG_TEX1_2, 0x21);
    }
    pChain->AddReg(GS_REG_SCISSOR_2, (static_cast<uint64>(m_Scissor[3]) << 48) | (static_cast<uint64>(m_Scissor[2]) << 32) | (static_cast<uint64>(m_Scissor[1]) << 16) | m_Scissor[0]);
    pChain->AddReg(GS_REG_CLAMP_2, (static_cast<uint64>(m_lSizeY - 1) << 34) | (static_cast<uint64>(m_lSizeX - 1) << 14) | 0xa);
    pChain->AddReg(GS_REG_RGBAQ, (static_cast<uint64>(0x3f800000) << 32) | (static_cast<uint64>(lColor >> 24) << 24) | (static_cast<uint64>(lColor & 0xff) << 16) | (static_cast<uint64>((lColor >> 8) & 0xff) << 8) | static_cast<uint64>((lColor >> 16) & 0xff));
    pChain->EndPacket();
}

// 0x002945b0: Z2DFunctions::CreateVU1ShimmerChain (1188 bytes)
void Z2DFunctions::CreateVU1ShimmerChain(ZVifChain1 *pChain, float fSpeed, float fUScale, float fVScale, float fOffset, float fXSize, float fYSize, float *pShimmerRandsDest, float fTexUScale, float fTexVScale, bool bAlphaBlend) const {
    unsigned long STRIPGIFTag[2] = { static_cast<uint64>(bAlphaBlend << PACKET_SPRITE_ALPHA_SHIFT | PACKET_SHIMMER_FIXED) << 47 | (static_cast<uint64>(0x8001) << 46) | 0x8000, 0x52 };
    unsigned long STRIPGIFTag2[2] = { 0x2101400000008000, 0x52 };
    g_lCurrentVUProgramType = VU1PROGRAM_Shimmer;
    int iWidth = m_pSetup->GetDrawBufferX();
    int iHeight = m_pSetup->GetDrawBufferY();
    uint32 uDispOffsX = 0x800;
    uint32 uDispOffsY = 0x800;
    int i;
    pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_FLUSH) << 32);
    pChain->Add64(PACKET_SHIMMER_MICRO_BASE);
    pChain->Add64(PACKET_SHIMMER_ROW);
    pChain->AddFloat(fTexUScale);
    pChain->AddFloat(fTexVScale);
    pChain->Add64(0);
    pChain->Add64(STRIPGIFTag[0]);
    pChain->Add64(STRIPGIFTag[1]);
    pChain->AddFloat(uDispOffsX - (iWidth >> 1));
    pChain->AddFloat(uDispOffsY - (iHeight >> 1));
    pChain->AddFloat(iWidth);
    pChain->AddFloat(iHeight);
    pChain->AddFloat(fXSize);
    pChain->AddFloat(fYSize);
    pChain->AddFloat(fOffset);
    pChain->AddFloat(fUScale * fXSize);
    for (i = 0; i < 8; i++) {
        pChain->Add128(reinterpret_cast<const uint128 *>(pShimmerRandsDest)[i]);
    }
    pChain->Add64(static_cast<uint64>(VIFCODE_MSCAL | (reinterpret_cast<uint32>(&DrawShimmer[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE) << 32);
    pChain->Add64(0);
    pChain->EndPacket();
    if (g_bDebugShimmer) {
        pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_FLUSH) << 32);
        pChain->Add64(PACKET_SHIMMER_MICRO_BASE);
        pChain->Add64(PACKET_SHIMMER_ROW);
        pChain->AddFloat(fTexUScale);
        pChain->AddFloat(fTexVScale);
        pChain->Add64(0);
        pChain->Add64(STRIPGIFTag2[0]);
        pChain->Add64(STRIPGIFTag2[1]);
        pChain->AddFloat(uDispOffsX - (iWidth >> 1));
        pChain->AddFloat(uDispOffsY - (iHeight >> 1));
        pChain->AddFloat(iWidth);
        pChain->AddFloat(iHeight);
        pChain->AddFloat(fXSize);
        pChain->AddFloat(fYSize);
        pChain->AddFloat(fOffset);
        pChain->AddFloat(fUScale * fXSize);
        for (i = 0; i < 8; i++) {
            pChain->Add128(reinterpret_cast<const uint128 *>(pShimmerRandsDest)[i]);
        }
        pChain->Add64(static_cast<uint64>(VIFCODE_MSCAL | (reinterpret_cast<uint32>(&DrawShimmer[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE) << 32);
        pChain->Add64(0);
        pChain->EndPacket();
    }
}

// 0x00294a54: Z2DFunctions::CreateVU1CopyChain (360 bytes)
void Z2DFunctions::CreateVU1CopyChain(ZVifChain1 *pChain, uint32 lNrSpritesX, uint32 lNrSpritesY, int32 lPosStartX, int32 lPosStartY, int32 lPosStepX, int32 lPosStepY, float fPosStartU, float fPosStartV, float fPosStepU, float fPosStepV, bool bAlphaBlend) const {
    const uint32 runsprite_XxY_ST = (reinterpret_cast<uint32>(&sprite_XxY_ST[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
    const uint32 runsprite_XxY_Noise = (reinterpret_cast<uint32>(&sprite_XxY_Noise[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
    g_lCurrentVUProgramType = VU1PROGRAM_CopyChain;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_MSCAL);
    pChain->Add64(PACKET_MICRO_BASE_QW);
    pChain->Add64(static_cast<uint64>(PACKET_SPRITE_ROW) << 47);
    pChain->Add32(lPosStartX);
    pChain->Add32(lPosStartY);
    pChain->Add32(lPosStepX);
    pChain->Add32(lPosStepY);
    pChain->Add32(reinterpret_cast<const uint32 &>(fPosStartU));
    pChain->Add32(reinterpret_cast<const uint32 &>(fPosStartV));
    pChain->Add32(reinterpret_cast<const uint32 &>(fPosStepU));
    pChain->Add32(reinterpret_cast<const uint32 &>(fPosStepV));
    pChain->Add32(lNrSpritesY);
    pChain->Add32(lNrSpritesX);
    pChain->Add32(0);
    pChain->Add32(0);
    pChain->Add64(static_cast<uint64>(bAlphaBlend << PACKET_SPRITE_ALPHA_SHIFT | PACKET_SPRITE_FIXED) << 47 | 0x4000400000008000ULL);
    pChain->Add64(PACKET_SPRITE_RUN_TAG);
    pChain->Add64(static_cast<uint64>(runsprite_XxY_ST | VIFCODE_MSCAL) << 32);
    pChain->Add64(0);
    pChain->EndPacket();
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(static_cast<uint64>(VIFCODE_FLUSH) << 32);
}

static inline uint32 GetNoiseRand() {
    uint32 rotation = uSeed2 & 31;
    const uint32 shifted = uSeed2 << rotation;
    uint32 rightShift = 32 - rotation;
#if !defined(OPENBLOOD_TARGET_PS2)
    rightShift &= 31;
#endif
    const uint32 wrapped = uSeed2 >> rightShift;
    rotation = shifted | wrapped;
    uSeed2 += rotation + 0x36ca3f71;
    return uSeed2;
}

// 0x00294bbc: Z2DFunctions::CreateVU1CopyChainNoise (592 bytes)
void Z2DFunctions::CreateVU1CopyChainNoise(ZVifChain1 *pChain, uint32 lNrSpritesX, uint32 lNrSpritesY, int32 lPosStartX, int32 lPosStartY, int32 lPosStepX, int32 lPosStepY, bool bAlphaBlend, float *pCol, float fScale, float fNoiseMin, float fNoiseMax) const {
    g_lCurrentVUProgramType = VU1PROGRAM_CopyChain;
    const uint32 runsprite_XxY_Noise = (reinterpret_cast<uint32>(&sprite_XxY_Noise[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE;
    pChain->BeginCntPacket(PACKET_ROW_FLUSH);
    pChain->Add64(PACKET_NOISE_MICRO_BASE);
    pChain->Add64(PACKET_NOISE_ROW);
    pChain->Add32(lPosStartX);
    pChain->Add32(lPosStartY);
    pChain->Add32(lPosStepX);
    pChain->Add32(lPosStepY);
    pChain->Add32(lNrSpritesY);
    pChain->Add32(lNrSpritesX);
    pChain->Add32((lNrSpritesX + 1) * (lNrSpritesY + 1));
    pChain->Add32(reinterpret_cast<const uint32 &>(fScale));
    pChain->Add64(static_cast<uint64>(bAlphaBlend << PACKET_SPRITE_ALPHA_SHIFT | PACKET_NOISE_FIXED) << 47 | 0x3000400000000004ULL);
    pChain->Add64(0x512);
    pChain->Add32(reinterpret_cast<const uint32 &>(pCol[0]));
    pChain->Add32(reinterpret_cast<const uint32 &>(pCol[1]));
    pChain->Add32(reinterpret_cast<const uint32 &>(pCol[2]));
    pChain->Add32(GetNoiseRand());
    pChain->Add32(GetNoiseRand());
    pChain->Add32(GetNoiseRand());
    pChain->Add32(GetNoiseRand());
    pChain->Add32(GetNoiseRand());
    pChain->Add32(reinterpret_cast<const uint32 &>(fNoiseMin));
    pChain->Add32(reinterpret_cast<const uint32 &>(fNoiseMax));
    pChain->Add32(0);
    pChain->Add32(0);
    pChain->Add64(static_cast<uint64>(runsprite_XxY_Noise | VIFCODE_MSCAL) << 32);
    pChain->Add64(0);
    pChain->EndPacket();
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_ROW_FLUSH);
}

// 0x00294e0c: Z2DFunctions::CopyRegion (56 bytes)
void Z2DFunctions::CopyRegion(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lPageWidth, int32 lSizeX, int32 lSizeY, uint32 lMask, bool bAlphaBlend) const {
    CopyRegion(pChain, lSourcePage, lDestPage, lPageWidth, lPageWidth, lSizeX, lSizeY, lMask, bAlphaBlend);
}

// 0x00294e44: Z2DFunctions::CopyRegion (436 bytes)
void Z2DFunctions::CopyRegion(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, int32 lSizeX, int32 lSizeY, uint32 lMask, bool bAlphaBlend) const {
    int32 lSpriteSizeX = 32;
    int32 lSpriteSizeY = 32;
    uint32 lNrSpritesX = (lSizeX + 0x1f) / lSpriteSizeX;
    uint32 lNrSpritesY = (lSizeY + 0x1f) / lSpriteSizeY;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT5);
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8004);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(lSizeY - 1) << 34) | (static_cast<uint64>(lSizeX - 1) << 14) | 0xa);
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64((static_cast<uint64>(lSourcePageWidth >> 6) << 14) | static_cast<uint64>(lSourcePage << 5) | (static_cast<uint64>(0xd5) << 27));
    pChain->Add64(GS_REG_TEX0_2);
    pChain->Add64((static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lDestPageWidth >> 6) << 16) | lDestPage);
    pChain->Add64(GS_REG_FRAME_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->EndPacket();
    CreateVU1CopyChain(pChain, lNrSpritesX, lNrSpritesY, 0, 0, 0x200, 0x200, 8.0f, 8.0f, 512.0f, 512.0f, bAlphaBlend);
}

// 0x00294ff8: Z2DFunctions::ScaleFrameToHalf (444 bytes)
void Z2DFunctions::ScaleFrameToHalf(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, int32 lSourceSizeX, int32 lSourceSizeY, uint32 lMask, bool bAlphaBlend) const {
    int32 lSpriteSizeX = 32;
    int32 lSpriteSizeY = 32;
    uint32 lNrSpritesX = ((lSourceSizeX >> 1) + 0x1f) / lSpriteSizeX;
    uint32 lNrSpritesY = ((lSourceSizeY >> 1) + 0x1f) / lSpriteSizeY;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT5);
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8004);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(lSourceSizeY - 1) << 34) | (static_cast<uint64>(lSourceSizeX - 1) << 14) | 0xa);
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64((static_cast<uint64>(lSourcePageWidth >> 6) << 14) | static_cast<uint64>(lSourcePage << 5) | (static_cast<uint64>(0xd5) << 27));
    pChain->Add64(GS_REG_TEX0_2);
    pChain->Add64((static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lDestPageWidth >> 6) << 16) | lDestPage);
    pChain->Add64(GS_REG_FRAME_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->EndPacket();
    CreateVU1CopyChain(pChain, lNrSpritesX, lNrSpritesY, 0, 0, 0x200, 0x200, 16.0f, 16.0f, 1024.0f, 1024.0f, bAlphaBlend);
}

// 0x002951b4: Z2DFunctions::ScaleAndShimmerFrameToDouble (524 bytes)
void Z2DFunctions::ScaleAndShimmerFrameToDouble(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, int32 lSourceSizeX, int32 lSourceSizeY, uint32 lMask, bool bAlphaBlend, float fSpeed, float fUScale, float fVScale, float fOffset, float fXSize, float fYSize, float *pShimmerRandsDest) const {
    int32 lDestSizeX = lSourceSizeX * 2;
    int32 lDestSizeY = lSourceSizeY * 2;
    uint32 uOffsX = (0x800 - (lDestSizeX >> 1)) << 4;
    uint32 uOffsY = (0x800 - (lDestSizeY >> 1)) << 4;
    pChain->BeginCntPacket(PACKET_FLUSH_DIRECT7);
    pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8006);
    pChain->AddReg(GS_REG_CLAMP_2, (static_cast<uint64>(lSourceSizeY - 1) << 34) | (static_cast<uint64>(lSourceSizeX - 1) << 14) | 0xa);
    pChain->AddReg(GS_REG_TEX0_2, (static_cast<uint64>(lSourcePageWidth >> 6) << 14) | static_cast<uint64>(lSourcePage << 5) | (static_cast<uint64>(0xd5) << 27));
    pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lDestPageWidth >> 6) << 16) | lDestPage);
    pChain->AddReg(GS_REG_RGBAQ, PACKET_INDEX_CLAMP);
    pChain->AddReg(GS_REG_TEST_2, GS_TEST_ZTE_ALWAYS);
    pChain->AddReg(GS_REG_XYOFFSET_2, (static_cast<uint64>(uOffsY) << 32) | uOffsX);
    pChain->AddReg(GS_REG_TEXFLUSH, 0);
    pChain->EndPacket();
    float fTexUSize = static_cast<float>(lSourceSizeX) / static_cast<float>(lSourceSizeX * 4);
    float fTexVSize = static_cast<float>(lSourceSizeY) * 0.875f / static_cast<float>(lSourceSizeY * 4);
    CreateVU1ShimmerChain(pChain, fSpeed, fUScale, fVScale, fOffset, fXSize, fYSize, pShimmerRandsDest, fTexUSize, fTexVSize, bAlphaBlend);
}

// 0x002953c0: Z2DFunctions::ScaleFrameToDouble (456 bytes)
void Z2DFunctions::ScaleFrameToDouble(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, int32 lSourceSizeX, int32 lSourceSizeY, uint32 lMask, bool bAlphaBlend) const {
    int32 lSpriteSizeX = 32;
    int32 lSpriteSizeY = 16;
    uint32 lNrSpritesX = ((lSourceSizeX << 1) + 0x1f) / lSpriteSizeX;
    uint32 lNrSpritesY = ((lSourceSizeY << 1) + 0xf) / lSpriteSizeY;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT5);
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8004);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(lSourceSizeY - 1) << 34) | (static_cast<uint64>(lSourceSizeX - 1) << 14) | 0xa);
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64((static_cast<uint64>(lSourcePageWidth >> 6) << 14) | static_cast<uint64>(lSourcePage << 5) | (static_cast<uint64>(0xd5) << 27));
    pChain->Add64(GS_REG_TEX0_2);
    pChain->Add64((static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lDestPageWidth >> 6) << 16) | lDestPage);
    pChain->Add64(GS_REG_FRAME_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->EndPacket();
    CreateVU1CopyChain(pChain, lNrSpritesX, lNrSpritesY, 0, 0, 0x200, 0x100, 4.0f, 4.0f, 256.0f, 128.0f, bAlphaBlend);
}

// 0x00295588: Z2DFunctions::ScaleFrame (880 bytes)
void Z2DFunctions::ScaleFrame(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, float fSourceX, float fSourceY, int32 lDestPageWidth, int32 lDestX, int32 lDestY, uint32 lMask, bool bAlphaBlend) const {
    float fScaleX = fSourceX / static_cast<float>(lDestX);
    float fScaleY = fSourceY / static_cast<float>(lDestY);
    if (lSourcePage == lDestPage && fScaleX == 1.0f && fScaleY == 1.0f) {
        return;
    }
    int32 lSpriteSizeX = 32;
    int32 lSpriteSizeY = 16;
    if (fSourceY < static_cast<float>(lDestY) && ZAbs(fSourceY - static_cast<float>(lDestY)) < 16.0f) {
        lSpriteSizeY = 8;
    }
    int32 lNrSpritesX = (lDestX + 0x1f) / lSpriteSizeX;
    int32 lNrSpritesY = (lDestY + lSpriteSizeY - 1) / lSpriteSizeY;
    pChain->BeginCntPacket(PACKET_FLUSH_DIRECT5);
    pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8004);
    pChain->AddReg(GS_REG_CLAMP_2, (static_cast<uint64>(static_cast<int32>(fSourceY - 1.0f)) << 34) | (static_cast<uint64>(static_cast<int32>(fSourceX - 1.0f)) << 14) | 0xa);
    pChain->AddReg(GS_REG_TEX0_2, (static_cast<uint64>(lSourcePageWidth >> 6) << 14) | static_cast<uint64>(lSourcePage << 5) | (static_cast<uint64>(0xd5) << 27));
    pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lDestPageWidth >> 6) << 16) | lDestPage);
    pChain->AddReg(GS_REG_TEXFLUSH, 0);
    pChain->EndPacket();
    int32 lPosStepX = 0x200;
    int32 lPosStepY = lSpriteSizeY << 4;
    float fPosStepU = fScaleX * static_cast<float>(lSpriteSizeX) * 16.0f;
    float fPosStepV = fScaleY * static_cast<float>(lSpriteSizeY) * 16.0f;
    float fPosStartU;
    float fPosStartV = 0.0f;
    int32 lPosStartX = 0;
    int32 lPosStartY = 0;
    if (fSourceX <= static_cast<float>(lDestX)) {
        fPosStartU = 8.0f;
        fPosStartU = fPosStartU + (lNrSpritesX - 1) * fPosStepU;
        lPosStartX = (lNrSpritesX - 1) << 9;
        lPosStepX = -0x200;
        fPosStepU = -fPosStepU;
    } else {
        float fClampedU = 2.0f - fScaleX >= 0.0f ? (2.0f - fScaleX > 1.0f ? 1.0f : 2.0f - fScaleX) : 0.0f;
        fPosStartU = fClampedU * 8.0f;
    }
    if (fSourceY <= static_cast<float>(lDestY)) {
        fPosStartV = 8.0f;
        fPosStartV = fPosStartV + (lNrSpritesY - 1) * fPosStepV;
        lPosStartY = (lNrSpritesY - 1) * lPosStepY;
        lPosStepY = -lPosStepY;
        fPosStepV = -fPosStepV;
    } else {
        float fClampedV = 2.0f - fScaleY >= 0.0f ? (2.0f - fScaleY > 1.0f ? 1.0f : 2.0f - fScaleY) : 0.0f;
        fPosStartV = fClampedV * 8.0f;
    }
    CreateVU1CopyChain(pChain, lNrSpritesX, lNrSpritesY, lPosStartX, lPosStartY, lPosStepX, lPosStepY, fPosStartU, fPosStartV, fPosStepU, fPosStepV, bAlphaBlend);
}

// 0x002958f8: Z2DFunctions::ScaleFrameBlur (1076 bytes)
void Z2DFunctions::ScaleFrameBlur(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lPageWidth, float fSourceX, float fSourceY, int32 lDestX, int32 lDestY, uint32 lMask, bool bCompensateForFilter, bool bDecal) const {
    float fScaleX = fSourceX / lDestX;
    float fScaleY = fSourceY / lDestY;
    if (lSourcePage == lDestPage && fScaleX == 1.0f && fScaleY == 1.0f && bDecal) {
        return;
    }
    int32 lSpriteSizeX = 32;
    int32 lSpriteSizeY = 16;
    if (fSourceY < lDestY && ZAbs(fSourceY - lDestY) < 16.0f) {
        lSpriteSizeY = 8;
    }
    int32 lNrSpritesX = (lDestX + lSpriteSizeX - 1) / lSpriteSizeX;
    int32 lNrSpritesY = (lDestY + lSpriteSizeY - 1) / lSpriteSizeY;
    pChain->BeginCntPacket(PACKET_FLUSH_DIRECT6);
    pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8005);
    pChain->AddReg(GS_REG_CLAMP_2, (static_cast<uint64>(static_cast<int32>(fSourceY - 1.0f)) << 34) | (static_cast<uint64>(static_cast<int32>(fSourceX - 1.0f)) << 14) | 0xa);
    pChain->AddReg(GS_REG_TEX0_2, (static_cast<uint64>(bDecal) << 35) | (static_cast<uint64>(0xd5) << 27) | (static_cast<uint64>(lPageWidth >> 6) << 14) | static_cast<uint64>(lSourcePage << 5));
    pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lPageWidth >> 6) << 16) | lDestPage);
    pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(1) << 39) | 0xa8);
    pChain->AddReg(GS_REG_TEXFLUSH, 0);
    pChain->EndPacket();
    int32 lPosStepX = 0x200;
    int32 lPosStepY = lSpriteSizeY << 4;
    float fPosStepU = fScaleX * lSpriteSizeX * 16.0f;
    float fPosStepV = fScaleY * lSpriteSizeY * 16.0f;
    float fPosStartV = 0.0f;
    float fPosStartU;
    int32 lPosStartX = 0;
    int32 lPosStartY = 0;
    if (fSourceX <= lDestX) {
        float t = (fScaleX * 2.0f - 1.0f) >= 0.0f ? ((fScaleX * 2.0f - 1.0f) > 1.0f ? 1.0f : (fScaleX * 2.0f - 1.0f)) : 0.0f;
        if (bCompensateForFilter) {
            fPosStartU = -12.0f + t * 20.0f;
        } else {
            fPosStartU = 8.0f;
        }
        fPosStartU = fPosStartU + (lNrSpritesX - 1) * fPosStepU;
        lPosStartX = (lNrSpritesX - 1) << 9;
        lPosStepX = -0x200;
        fPosStepU = -fPosStepU;
    } else {
        float t = (2.0f - fScaleX) >= 0.0f ? ((2.0f - fScaleX) > 1.0f ? 1.0f : (2.0f - fScaleX)) : 0.0f;
        fPosStartU = t * 8.0f;
    }
    if (fSourceY <= lDestY) {
        float t = (fScaleY * 2.0f - 1.0f) >= 0.0f ? ((fScaleY * 2.0f - 1.0f) > 1.0f ? 1.0f : (fScaleY * 2.0f - 1.0f)) : 0.0f;
        if (bCompensateForFilter) {
            fPosStartV = -12.0f + t * 20.0f;
        } else {
            fPosStartV = 8.0f;
        }
        fPosStartV = fPosStartV + (lNrSpritesY - 1) * fPosStepV;
        lPosStartY = (lNrSpritesY - 1) * lPosStepY;
        lPosStepY = -lPosStepY;
        fPosStepV = -fPosStepV;
    } else {
        float t = (2.0f - fScaleY) >= 0.0f ? ((2.0f - fScaleY) > 1.0f ? 1.0f : (2.0f - fScaleY)) : 0.0f;
        fPosStartV = t * 8.0f;
    }
    CreateVU1CopyChain(pChain, lNrSpritesX, lNrSpritesY, lPosStartX, lPosStartY, lPosStepX, lPosStepY, fPosStartU, fPosStartV, fPosStepU, fPosStepV, true);
}

// 0x00295d2c: Z2DFunctions::ScaleRotateFrame (1012 bytes)
void Z2DFunctions::ScaleRotateFrame(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lSourcePageWidth, int32 lDestPageWidth, float fSourceX, float fSourceY, float fAngleX, float fAngleY, float fScaleX, float fScaleY, int32 lDestX, int32 lDestY, uint32 lMask) const {
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT15);
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8005);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(static_cast<int32>(fSourceY - 1.0f)) << 34) | (static_cast<uint64>(static_cast<int32>(fSourceX - 1.0f)) << 14) | 0xa);
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64((static_cast<uint64>(lSourcePageWidth >> 6) << 14) | static_cast<uint64>(lSourcePage << 5) | (static_cast<uint64>(0x1d5) << 27));
    pChain->Add64(GS_REG_TEX0_2);
    pChain->Add64((static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lDestPageWidth >> 6) << 16) | static_cast<uint64>(lDestPage));
    pChain->Add64(GS_REG_FRAME_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->Add64(0x215);
    pChain->Add64(GS_REG_PRIM);
    pChain->Add64((static_cast<uint64>(1) << 63) | 0x8001);
    pChain->Add64(PACKET_SPRITE_AD_REGS);
    float fSTSizeX = fSourceX / 2048.0f;
    float fSTSizeY = fSourceY / 2048.0f;
    V3 c0 = { fSTSizeX, fSTSizeY, 0.0f };
    fSTSizeX = fSTSizeX * fScaleX;
    fSTSizeY = fSTSizeY * fScaleY;
    M33 m0;
    mreset(m0);
    SetRotateMatrix(m0, fAngleX, fAngleY);
    float ST0[4] = { -fSTSizeX, -fSTSizeY, 1.0f, 0.0f };
    float ST1[4] = { fSTSizeX, -fSTSizeY, 1.0f, 0.0f };
    float ST2[4] = { fSTSizeX, fSTSizeY, 1.0f, 0.0f };
    float ST3[4] = { -fSTSizeX, fSTSizeY, 1.0f, 0.0f };
    vmmul(ST0, m0);
    vmmul(ST1, m0);
    vmmul(ST2, m0);
    vmmul(ST3, m0);
    vadd(ST0, c0);
    vadd(ST1, c0);
    vadd(ST2, c0);
    vadd(ST3, c0);
    int32 Vertex0[4] = { 0, 0, 0, 0 };
    int32 Vertex1[4] = { lDestX << 4, 0, 0, 0 };
    int32 Vertex2[4] = { lDestX << 4, lDestY << 4, 0, 0 };
    int32 Vertex3[4] = { 0, lDestY << 4, 0, 0 };
    pChain->Add128(*reinterpret_cast<const uint128 *>(ST0));
    pChain->Add128(*reinterpret_cast<const uint128 *>(Vertex0));
    pChain->Add128(*reinterpret_cast<const uint128 *>(ST1));
    pChain->Add128(*reinterpret_cast<const uint128 *>(Vertex1));
    pChain->Add128(*reinterpret_cast<const uint128 *>(ST2));
    pChain->Add128(*reinterpret_cast<const uint128 *>(Vertex2));
    pChain->Add128(*reinterpret_cast<const uint128 *>(ST3));
    pChain->Add128(*reinterpret_cast<const uint128 *>(Vertex3));
    pChain->EndPacket();
}

// 0x00296120: Z2DFunctions::Blur (936 bytes)
void Z2DFunctions::Blur(ZVifChain1 *pChain, uint32 lPage, int32 lPageWidth, int32 lSizeX, int32 lSizeY, float fAmount, uint32 lMask, float fGain) const {
    fAmount = fclamp(fAmount, 0.0f, 1.0f);
    if (fAmount == 0.0f && ZAbs(1.0f - fGain) < 0.0001220703125f) {
        return;
    }
    int32 lValue = static_cast<int32>(fGain * 128.0f);
    const int32 lAlpha = lValue < 0 ? 0 : (lValue > 0xff ? 0xff : lValue);
    bool bDecal = lAlpha == 0x80;
    bool bCompensateForFilter = true;
    SetDefaultRegs(pChain, 0x80808080, false);
    pChain->BeginCntPacket(PACKET_FLUSH_DIRECT2);
    pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8001);
    pChain->AddReg(GS_REG_RGBAQ, (static_cast<uint64>(0x3f800000) << 32) | (static_cast<uint64>(0x80) << 24) | (static_cast<uint64>(lAlpha) << 16) | (static_cast<uint64>(lAlpha) << 8) | static_cast<uint64>(lAlpha));
    pChain->EndPacket();
    if (fAmount > 0.24987793f) {
        float fLevel = fAmount - 0.25f;
        fLevel = fLevel < 0.0f ? 0.0f : fLevel;
        fLevel = fLevel * 4.0f + 1.0f;
        DoClassyBlur(pChain, lPage, lPageWidth, lSizeX, lSizeY, fLevel, false, 0, bDecal);
    } else if (fAmount != 0.0f) {
        fAmount = fAmount * 4.0f;
        float fSizeX = static_cast<float>(lSizeX);
        float fSizeY = static_cast<float>(lSizeY);
        int32 lDestX = static_cast<int32>((fSizeX * 0.5f - fSizeX) * fAmount + fSizeX);
        int32 lDestY = static_cast<int32>((fSizeY * 0.5f - fSizeY) * fAmount + fSizeY);
        Filter121_242_121(pChain, lPage, lPageWidth, lSizeX, lSizeY, fAmount, lMask);
        ScaleFrameBlur(pChain, lPage, lPage, lPageWidth, fSizeX, fSizeY, lDestX, lDestY, lMask, bCompensateForFilter, bDecal);
        Filter121_242_121(pChain, lPage, lPageWidth, lDestX, lDestY, fAmount, lMask);
        ScaleFrameBlur(pChain, lPage, lPage, lPageWidth, static_cast<float>(lDestX), static_cast<float>(lDestY), lSizeX, lSizeY, lMask, bCompensateForFilter, bDecal);
    } else {
        ScaleFrameBlur(pChain, lPage, lPage, lPageWidth, static_cast<float>(lSizeX), static_cast<float>(lSizeY), lSizeX, lSizeY, lMask, bCompensateForFilter, bDecal);
    }
}

// 0x002964c8: Z2DFunctions::BlurAndRemapToBW (1800 bytes)
void Z2DFunctions::BlurAndRemapToBW(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, int32 lPageWidth, int32 lSizeX, int32 lSizeY, float fAmount, const uint32 *pPalette, float fGain) const {
    fAmount = fclamp(fAmount, 0.0f, 1.0f);
    SetDefaultRegs(pChain, 0x80808080, false);
    bool bDecal = true;
    if (ZAbs(1.0f - fGain) > 0.0001220703125f) {
        int32 lValue = static_cast<int32>(fGain * 128.0f);
        int32 lAlpha = lValue < 0 ? 0 : (lValue < 0x100 ? lValue : 0xff);
        bDecal = lAlpha == 0x80;
        pChain->BeginCntPacket(PACKET_FLUSH_DIRECT2);
        pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8001);
        pChain->AddReg(GS_REG_RGBAQ, (static_cast<uint64>(0x3f800000) << 32) | (static_cast<uint64>(0x80) << 24) | (static_cast<uint64>(lAlpha) << 16) | (static_cast<uint64>(lAlpha) << 8) | static_cast<uint64>(lAlpha));
        pChain->EndPacket();
    }
    if (fAmount > 0.24987793f) {
        float fLevel = fAmount - 0.25f;
        fLevel = fLevel < 0.0f ? 0.0f : fLevel;
        fLevel = fLevel * 4.0f + 1.0f;
        DoClassyBlur(pChain, lDestPage, lPageWidth, lSizeX, lSizeY, fLevel, true, pPalette, bDecal);
    } else {
        fAmount *= 4.0f;
        float fSizeX = static_cast<float>(lSizeX);
        float fSizeY = static_cast<float>(lSizeY);
        int32 lDestX = static_cast<int32>((fSizeX * 0.5f - fSizeX) * fAmount + fSizeX);
        int32 lDestY = static_cast<int32>((fSizeY * 0.5f - fSizeY) * fAmount + fSizeY);
        Filter121_242_121(pChain, lSourcePage, lPageWidth, lSizeX, lSizeY, fAmount, 0);
        ScaleFrameBlur(pChain, lSourcePage, lSourcePage, lPageWidth, fSizeX, fSizeY, lDestX, lDestY, 0, true, bDecal);
        InitIndex(pChain);
        uint32 lNrPagesX = (lDestX + 0x3f) >> 6;
        uint32 lNrPagesY = (lDestY + 0x1f) >> 5;
        AddPaletteTransfer(pChain, m_LinearRGBAPalette, m_lPaletteBufferStart);
        SetDefaultIndexCopyRegs(pChain, 0);
        pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 4) << 32);
        pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8003);
        pChain->AddReg(GS_REG_COLCLAMP, 1);
        pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(0x2b) << 32) | 0x29);
        pChain->AddReg(GS_REG_RGBAQ, (static_cast<uint64>(0x2b) << 24) | ZDMAChain::RegisterField(0x2b, 16) | ZDMAChain::RegisterField(0x3f800000, 32) | (static_cast<uint64>(0x2b) << 8) | 0x2b);
        pChain->EndPacket();
        BuildIndexChain(pChain, lSourcePage, lSourcePage, 0, lPageWidth, lNrPagesX, lNrPagesY, 0, 0xff00ffff, true, false);
        pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 2) << 32);
        pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8001);
        pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(1) << 39) | 0x29);
        pChain->EndPacket();
        BuildIndexChain(pChain, lSourcePage, lSourcePage, 0, lPageWidth, lNrPagesX, lNrPagesY, 1, 0xff00ffff, true, false);
        pChain->BeginCntPacket(PACKET_FLUSH_DIRECT2);
        pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8001);
        pChain->AddReg(GS_REG_TEX1_2, 0x21);
        pChain->EndPacket();
        Filter121_242_121(pChain, lSourcePage, lPageWidth, lDestX, lDestY, fAmount, 0);
        if (pPalette)
            AddPaletteTransfer(pChain, pPalette, m_lPaletteBufferStart);
        InitIndex(pChain);
        SetDefaultIndexCopyRegs(pChain, 2);
        BuildIndexChain(pChain, lSourcePage, lSourcePage, 0, lPageWidth, lNrPagesX, lNrPagesY, 2, 0, false, false);
        SetDefaultRegs(pChain, 0x80808080, false);
        ScaleFrameBlur(pChain, lSourcePage, lSourcePage, lPageWidth, static_cast<float>(lDestX), static_cast<float>(lDestY), lSizeX, lSizeY, 0, true, bDecal);
    }
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(VIFCODE_FLUSH);
}

// 0x00296bd0: Z2DFunctions::BuildPageListChain (948 bytes)
void Z2DFunctions::BuildPageListChain(ZVifChain1 *pChain, uint32 lNrPages, unsigned long lFrame, unsigned long lTex, unsigned long lZBuf, uint32 lFlag, bool bAlphaBlend) const {
    pChain->BeginCntPacket(PAGELIST_CLUT_TRANSFER);
    pChain->Add32(lFlag);
    pChain->Add32(lNrPages);
    pChain->Add32(0xffff);
    pChain->Add32(0);
    if (lFlag & PAGELIST_FLAG_FILL) {
        pChain->Add64(static_cast<uint64>(bAlphaBlend << PACKET_SPRITE_ALPHA_SHIFT | PAGELIST_FILL_TAG) << 47 | PAGELIST_FILL_REGS);
        pChain->Add64(0x55);
    } else {
        if (lFlag & PAGELIST_FLAG_ZBUF) {
            pChain->Add64(static_cast<uint64>(bAlphaBlend << PACKET_SPRITE_ALPHA_SHIFT | PAGELIST_PAGE_TAG) << 47 | PAGELIST_ZBUF_REGS);
        } else {
            pChain->Add64(static_cast<uint64>(bAlphaBlend << PACKET_SPRITE_ALPHA_SHIFT | PAGELIST_PAGE_TAG) << 47 | PAGELIST_PAGE_REGS);
        }
        pChain->Add64(0x5353);
    }
    pChain->EndPacket();
    pChain->BeginCntPacket(PAGELIST_ROW_FLUSH);
    pChain->AddReg(GS_REG_FRAME_2, lFrame);
    pChain->EndPacket();
    uint32 lTransferSize = (lNrPages + 3) >> 2;
    pChain->AddRefPacket(m_FrameIncreaseRef, lTransferSize, static_cast<uint64>((lNrPages << 16) | PAGELIST_UNPACK_FRAME) << 32 | PAGELIST_DIRECT | 2);
    pChain->BeginCntPacket(PAGELIST_RUN_ALPHA);
    pChain->AddReg(GS_REG_TEX0_2, lTex);
    pChain->EndPacket();
    pChain->AddRefPacket(m_TexIncreaseRef, lTransferSize, static_cast<uint64>((lNrPages << 16) | PAGELIST_UNPACK_TEX) << 32 | PAGELIST_DIRECT | 2);
    pChain->BeginCntPacket(PAGELIST_RUN_ALPHA);
    pChain->AddReg(GS_REG_ZBUF_2, lZBuf);
    pChain->EndPacket();
    pChain->AddRefPacket(m_FrameIncreaseRef, lTransferSize, static_cast<uint64>((lNrPages << 16) | PAGELIST_UNPACK_ZBUF) << 32 | PAGELIST_DIRECT | 2);
    pChain->AddRefPacket(0, 0, static_cast<uint64>(ExecuteIndex() | VIFCODE_MSCAL) << 32 | PAGELIST_DIRECT);
    pChain->AddRefPacket(0, 0, PACKET_MSCAL_TAG);
}

// 0x00296f84: Z2DFunctions::BuildFillChain (276 bytes)
void Z2DFunctions::BuildFillChain(ZVifChain1 *pChain, uint32 lDestFBP, uint32 lZPage, uint32 lMask, bool bUpdateZBuffer) const {
    uint32 lNrPages = (m_lSizeX >> 6) * (m_lSizeY >> 5);
    while (lNrPages != 0) {
        uint32 lPages = lNrPages < 41 ? lNrPages : 40;
        BuildPageListChain(pChain, lPages,
            (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(m_lSizeX >> 6) << 16) | lDestFBP,
            0,
            (static_cast<uint64>(!bUpdateZBuffer) << 32) | lZPage | PAGELIST_SEED_FRAME,
            PAGELIST_FLAG_FILL, false);
        lDestFBP += lPages;
        lNrPages -= lPages;
        lZPage += lPages;
    }
}

// 0x00297098: Z2DFunctions::BuildFillChainRegion (240 bytes)
void Z2DFunctions::BuildFillChainRegion(ZVifChain1 *pChain, uint32 lDestFBP, uint32 lZPage, uint32 lMask, uint32 lSizeX, uint32 lNrPagesX, uint32 lNrPagesY) const {
    uint32 lPagesPerRow = lSizeX >> 6;
    for (uint32 i = 0; i != lNrPagesY; i++) {
        BuildPageListChain(pChain, lNrPagesX,
            (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lPagesPerRow) << 16) | lDestFBP,
            0,
            lZPage | PAGELIST_SEED_ZBUF,
            PAGELIST_FLAG_FILL, false);
        lDestFBP += lPagesPerRow;
        lZPage += lPagesPerRow;
    }
}

// 0x00297188: Z2DFunctions::BuildIndexCopyChain (76 bytes)
void Z2DFunctions::BuildIndexCopyChain(ZVifChain1 *pChain, uint32 lSourceFBP, uint32 lDestFBP, uint32 lZPage, uint32 lChannel, uint32 lMask, bool bSourceIsZBuffer) const {
    BuildIndexChain(pChain, lSourceFBP, lDestFBP, lZPage, m_lSizeX, (m_lSizeX >> 6) * (m_lSizeY >> 5), 1, lChannel, lMask, false, bSourceIsZBuffer);
}

// 0x002971d4: Z2DFunctions::BuildIndexChain (812 bytes)
void Z2DFunctions::BuildIndexChain(ZVifChain1 *pChain, uint32 lSourceFBP, uint32 lDestFBP, uint32 lZPage, uint32 lSizeX, uint32 lNrPagesX, uint32 lNrPagesY, uint32 lChannel, uint32 lMask, bool bAlphaBlend, bool bSourceIsZBuffer) const {
    pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 2) << 32);
    pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8001);
    pChain->AddReg(GS_REG_TEX0_2, (static_cast<uint64>(m_lPaletteBufferStart >> 6) << 37) | 0x2000000001300000ULL);
    pChain->EndPacket();
    uint32 lFlag;
    if (!bSourceIsZBuffer) {
        lFlag = 0;
    } else {
        lFlag = 2;
    }
    uint32 lPSM = 0x13;
    if (lChannel == 3 && !bSourceIsZBuffer) {
        lFlag = 4;
        lPSM = 0x1b;
    } else if (lChannel == 2 || lChannel == 0) {
        lFlag = 1;
    }
    if (lNrPagesY != 1) {
        uint32 lNrPagesStep = lSizeX >> 6;
        for (uint32 y = 0; y != lNrPagesY; y++) {
            uint64 lFrame = (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lNrPagesStep) << 16) | lDestFBP;
            uint64 lTex = ((static_cast<uint64>(0xd5) << 27) | 0x8000) | (static_cast<uint64>(m_lPaletteBufferStart >> 6) << 37) | (static_cast<uint64>(lPSM) << 20) | (lSourceFBP << 5);
            uint64 lZBuf = lZPage | (static_cast<uint64>(0x131) << 24);
            BuildPageListChain(pChain, lNrPagesX, lFrame, lTex, lZBuf, lFlag, bAlphaBlend);
            lDestFBP += lNrPagesStep;
            lZPage += lNrPagesStep;
            lSourceFBP += lNrPagesStep;
        }
    } else {
        while (lNrPagesX != 0) {
            uint32 lUseNrPages = lNrPagesX < 41 ? lNrPagesX : 40;
            lNrPagesX -= lUseNrPages;
            uint64 lFrame = (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lSizeX >> 6) << 16) | lDestFBP;
            uint64 lTex = ((static_cast<uint64>(0xd5) << 27) | 0x8000) | (static_cast<uint64>(m_lPaletteBufferStart >> 6) << 37) | (static_cast<uint64>(lPSM) << 20) | (lSourceFBP << 5);
            uint64 lZBuf = lZPage | (static_cast<uint64>(0x131) << 24);
            BuildPageListChain(pChain, lUseNrPages, lFrame, lTex, lZBuf, lFlag, bAlphaBlend);
            lDestFBP += lUseNrPages;
            lZPage += lUseNrPages;
            lSourceFBP += lUseNrPages;
        }
    }
}

// 0x00297500: Z2DFunctions::CopyDrawBToZBufA (108 bytes)
void Z2DFunctions::CopyDrawBToZBufA(ZVifChain1 *pChain) const {
    AddPaletteTransfer(pChain, m_LinearRGBAPalette, m_lPaletteBufferStart);
    SetDefaultIndexCopyRegs(pChain, 2);
    BuildIndexCopyChain(pChain, m_lDrawPage, m_lZPage, 0, 2, 0x00ffffff, false);
}

// 0x0029756c: Z2DFunctions::CopyZBufAToDrawB (108 bytes)
void Z2DFunctions::CopyZBufAToDrawB(ZVifChain1 *pChain) const {
    AddPaletteTransfer(pChain, m_LinearRGBAPalette, m_lPaletteBufferStart);
    SetDefaultIndexCopyRegs(pChain, 3);
    BuildIndexCopyChain(pChain, m_lZPage, m_lDrawPage, 0, 3, 0xff00ffff, false);
}

// 0x002975d8: Z2DFunctions::CopyHalfDrawBToDrawA (108 bytes)
void Z2DFunctions::CopyHalfDrawBToDrawA(ZVifChain1 *pChain) const {
    AddPaletteTransfer(pChain, m_LinearRGBAHalfPalette, m_lPaletteBufferStart);
    SetDefaultIndexCopyRegs(pChain, 2);
    BuildIndexCopyChain(pChain, m_lDrawPage, m_lDrawPage, 0, 2, 0x00ffffff, false);
}

// 0x00297644: Z2DFunctions::CopyDrawAToDrawRGB (104 bytes)
void Z2DFunctions::CopyDrawAToDrawRGB(ZVifChain1 *pChain) const {
    AddPaletteTransfer(pChain, m_LinearRGBAPalette, m_lPaletteBufferStart);
    SetDefaultIndexCopyRegs(pChain, 3);
    BuildIndexCopyChain(pChain, m_lDrawPage, m_lDrawPage, 0, 3, 0xff000000, false);
}

// 0x002976ac: Z2DFunctions::CopyZBufGToDrawA (256 bytes)
void Z2DFunctions::CopyZBufGToDrawA(ZVifChain1 *pChain, const uint32 *pPalette) const {
    AddPaletteTransfer(pChain, pPalette, m_lPaletteBufferStart);
    SetDefaultIndexCopyRegs(pChain, 1);
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT2);
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8001);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64(0x51001);
    pChain->Add64(GS_REG_TEST_2);
    pChain->EndPacket();
    BuildIndexCopyChain(pChain, m_lZPage, m_lDrawPage, m_lZPage, 1, 0xffffff, true);
}

// 0x002977ac: Z2DFunctions::FillRegion (616 bytes)
void Z2DFunctions::FillRegion(ZVifChain1 *pChain, uint32 lPage, uint32 lPageWidth, int32 lLeft, int32 lRight, int32 lTop, int32 lBottom, uint32 lColor, uint32 lMask, unsigned long uTestSet64, uint32 uZDepth) {
    int lRemain = lRight - lLeft;
    int lStartWidth = 0;
    if (lLeft & 0x1f) {
        lStartWidth = 0x20 - (lLeft & 0x1f);
        lRemain -= lStartWidth;
    }
    int lSegments = lRemain / 32;
    int lLastWidth = lRemain - lSegments * 32;
    lLeft <<= 4;
    lTop <<= 4;
    lBottom <<= 4;
    int nLoop = lStartWidth > 0;
    nLoop += lLastWidth > 0;
    nLoop += lSegments;
    SetDefaultRegs(pChain, lColor, true);
    pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | (nLoop + 5)) << 32);
    pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8003);
    pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lPageWidth >> 6) << 16) | lPage);
    pChain->AddReg(GS_REG_TEST_2, uTestSet64);
    pChain->AddReg(GS_REG_PRIM, 0x206);
    pChain->AddReg(0x55, (static_cast<uint64>(9) << 58) | 0x8000 | nLoop);
    SPackedSpriteVertexPair vertexPair;
    vertexPair.vertices[0].y = lTop;
    vertexPair.vertices[0].z = uZDepth;
    vertexPair.vertices[1].y = lBottom;
    vertexPair.vertices[1].z = uZDepth;
    uint32 lCurX = lLeft;
    if (lStartWidth > 0) {
        vertexPair.vertices[0].x = lCurX;
        lCurX += lStartWidth << 4;
        vertexPair.vertices[1].x = lCurX;
        pChain->Add128(vertexPair.packed);
    }
    for (int lSeg = 0; lSeg < lSegments; lSeg++) {
        vertexPair.vertices[0].x = lCurX;
        lCurX += 0x200;
        vertexPair.vertices[1].x = lCurX;
        pChain->Add128(vertexPair.packed);
    }
    if (lLastWidth > 0) {
        vertexPair.vertices[0].x = lCurX;
        lCurX += lLastWidth << 4;
        vertexPair.vertices[1].x = lCurX;
        pChain->Add128(vertexPair.packed);
    }
    pChain->EndPacket();
}

// 0x00297a14: Z2DFunctions::FillDraw (88 bytes)
void Z2DFunctions::FillDraw(ZVifChain1 *pChain, uint32 lColor, uint32 lMask) const {
    SetDefaultRegs(pChain, lColor, true);
    BuildFillChain(pChain, m_lDrawPage, 0, lMask, false);
}

// 0x00297a6c: Z2DFunctions::OffsetFrame (604 bytes)
void Z2DFunctions::OffsetFrame(ZVifChain1 *pChain, uint32 lSourcePage, uint32 lDestPage, uint32 lZPage, uint32 lPageWidth, uint32 lSizeX, uint32 lSizeY, int32 lUOffset, int32 lVOffset, uint32 lMask, bool bAlphaBlend) const {
    SetDefaultRegs(pChain, 0x80808080, true);
    uint32 lSpriteSizeX = 0x20;
    uint32 lSpriteSizeY = 0x10;
    pChain->BeginPacket();
    pChain->Add32(DMATAG_CNT);
    pChain->Add32(0);
    pChain->Add64(PACKET_FLUSH_DIRECT6);
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8005);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(lSizeY - 1) << 34) | (static_cast<uint64>(lSizeX - 1) << 14) | 0xa);
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64((static_cast<uint64>(lPageWidth >> 6) << 14) | static_cast<uint64>(lSourcePage << 5) | (static_cast<uint64>(0x1d5) << 27));
    pChain->Add64(GS_REG_TEX0_2);
    pChain->Add64((static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(lPageWidth >> 6) << 16) | lDestPage);
    pChain->Add64(GS_REG_FRAME_2);
    pChain->Add64(GS_TEST_ZTE_GEQUAL);
    pChain->Add64(GS_REG_TEST_2);
    pChain->Add64(static_cast<uint64>(lZPage) | (static_cast<uint64>(0x131) << 24));
    pChain->Add64(GS_REG_ZBUF_2);
    pChain->EndPacket();
    CreateVU1CopyChain(pChain, lSizeX / lSpriteSizeX, lSizeY / lSpriteSizeY, 0, 0, 0x200, 0x100, static_cast<float>(lUOffset), static_cast<float>(lVOffset), 512.0f, 256.0f, bAlphaBlend);
}

// 0x00297cc8: Z2DFunctions::Filter121_242_121 (848 bytes)
void Z2DFunctions::Filter121_242_121(ZVifChain1 *pChain, uint32 lPage, int32 lPageWidth, int32 lSizeX, int32 lSizeY, float fPercent, uint32 lMask) const {
    int64 lAlphaFixed = static_cast<int32>(fPercent * -96.0f + 128.0f);
    if (lAlphaFixed == 0x80) {
        return;
    }
    for (int k = 0; k < 2; k++) {
        InitScrPass(pChain);
        const uint32 uDstPtr = (lPage << 11) >> 6;
        const int32 row_stop = lPageWidth >> 6;
        pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 6) << 32);
        pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8005);
        pChain->AddReg(GS_REG_TEX0_2, (static_cast<uint64>(0x1cd) << 27) | (static_cast<uint64>(row_stop) << 14) | uDstPtr);
        pChain->AddReg(GS_REG_FRAME_2, (static_cast<uint64>(lMask) << 32) | (static_cast<uint64>(row_stop) << 16) | lPage);
        pChain->AddReg(GS_REG_CLAMP_2, (static_cast<uint64>(lSizeY - 1) << 34) | (static_cast<uint64>(lSizeX - 1) << 14) | 0xa);
        pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(lAlphaFixed) << 32) | 0x21);
        pChain->AddReg(GS_REG_TEXFLUSH, 0);
        pChain->Add64(0);
        pChain->Add64(0);
        pChain->Add64(static_cast<uint64>(PACKET_SPRITE_ROW) << 47);
        const float fWeightX = k == 0 ? 1.8333334f : 0.5f;
        const float fWeightY = k == 1 ? 1.8333334f : 0.5f;
        float fUnitX = 32.0f;
        float fUnitY = 16.0f;
        int32 lNrX = static_cast<int32>((lSizeX + fUnitX - 1.0f) / fUnitX);
        int32 lNrY = static_cast<int32>((lSizeY + fUnitY - 1.0f) / fUnitY);
        pChain->Add32(0);
        pChain->Add32(0);
        pChain->Add32(PACKET_FILTER_SCALE_X);
        pChain->Add32(PACKET_FILTER_SCALE_Y);
        pChain->Add32(reinterpret_cast<const uint32 &>(fWeightX));
        pChain->Add32(reinterpret_cast<const uint32 &>(fWeightY));
        pChain->Add32(PACKET_FILTER_SCALE_X);
        pChain->Add32(PACKET_FILTER_SCALE_Y);
        pChain->Add32(lNrY);
        pChain->Add32(lNrX);
        pChain->Add32(0);
        pChain->Add32(0);
        pChain->Add64(static_cast<uint64>(lNrY) | PACKET_FILTER_RUN_TAG);
        pChain->Add64(0x5353);
        pChain->Add64(static_cast<uint64>(ExecuteScrPassUV() | VIFCODE_MSCAL) << 32);
        pChain->EndPacket();
    }
    pChain->Add32(DMATAG_REF);
    pChain->Add32(0);
    pChain->Add64(PACKET_ROW_FLUSH);
}

// 0x00298018: Z2DFunctions::DoClassyBlur (2964 bytes)
void Z2DFunctions::DoClassyBlur(ZVifChain1 *pChain, const uint32 uPageDst, const uint32 uBufferWidth, const uint32 uWidth, const uint32 uHeight, float fLevel, bool bRemapToBW, const uint32 *pPalette, bool bDecal) const {
    pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 2) << 32);
    pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8001);
    pChain->AddReg(GS_REG_XYOFFSET_2, 0);
    pChain->EndPacket();
    const bool bCrossBlend = fLevel != static_cast<float>(static_cast<int32>(fLevel));
    const int32 level = bCrossBlend ? static_cast<int32>(fLevel) + 1 : static_cast<int32>(fLevel);
    const float fBlend = bCrossBlend ? fLevel - static_cast<float>(static_cast<int32>(fLevel)) : 0.0f;
    bool bRecordFlip = false;
    bool bDebugSkipFirstFilter = false;
    bool bNormOrientation = true;
    bool bRecordOrientation = true;
    GS_Buf buf;
    buf.uPage = uPageDst;
    buf.uSizeX = uWidth;
    buf.uSizeY = uHeight;
    buf.uBufferWidth = uBufferWidth;
    BL_region region_stack[10];
    int32 iFutPosIndex = 1;
    for (int q = 0; q < 2; q++) {
        region_stack[q].pos_x = 0;
        region_stack[q].pos_y = 0;
        region_stack[q].width = uWidth >> q;
        region_stack[q].height = uHeight >> q;
    }
    int32 expandPass = 0;
    for (int shrinkPass = 0; shrinkPass < level; shrinkPass++) {
        Filter121_242_121(pChain, buf, region_stack, iFutPosIndex - 1);
        const bool bFlipSide = shrinkPass != 0 || fLevel < 1.5f;
        Shrink(pChain, buf, region_stack, iFutPosIndex - 1, bFlipSide && shrinkPass != 0, bDecal);
        if (bFlipSide && shrinkPass == 0) {
            BL_region tmp_buf = region_stack[iFutPosIndex];
            tmp_buf.pos_x += tmp_buf.width;
            CopyFrame(pChain, buf, tmp_buf, region_stack[iFutPosIndex], true, false, -1.0f);
            region_stack[iFutPosIndex] = tmp_buf;
        }
        iFutPosIndex++;
        region_stack[iFutPosIndex].pos_x = 0;
        region_stack[iFutPosIndex].pos_y = region_stack[iFutPosIndex - 1].pos_y + region_stack[iFutPosIndex - 1].height;
        region_stack[iFutPosIndex].width = region_stack[iFutPosIndex - 1].width >> 1;
        region_stack[iFutPosIndex].height = region_stack[iFutPosIndex - 1].height >> 1;
        bRecordOrientation = bNormOrientation;
        if (bFlipSide)
            bNormOrientation = !bNormOrientation;
        bRecordFlip = bFlipSide;
    }
    iFutPosIndex -= 2;
    int32 final_itteration = level - 1;
    bool bSkipFilter = false;
    bool bFirstItteration = true;
    if (level > 1)
        bSkipFilter = bDebugSkipFirstFilter;
    expandPass += bSkipFilter;
    for (; expandPass < final_itteration; expandPass++) {
        const bool bLastItteration = final_itteration == expandPass + 1;
        if (!bSkipFilter) {
            Filter121_242_121(pChain, buf, region_stack, iFutPosIndex + 1);
        } else {
            bSkipFilter = false;
        }
        const bool bFlipSide = expandPass != 1;
        const bool bCrossBlendNow = bCrossBlend && bFirstItteration;
        const BL_region org_region = region_stack[iFutPosIndex];
        const bool bLocatedAtOrigin = org_region.pos_x == 0 && org_region.pos_y == 0;
        bool bToTopLeft = false;
        if (bLastItteration || bCrossBlendNow) {
            if (!bCrossBlendNow || !bLocatedAtOrigin) {
                if (bNormOrientation == !bFlipSide && bLastItteration)
                    bToTopLeft = true;
            }
            region_stack[iFutPosIndex].pos_x = bToTopLeft ? 0 : buf.uSizeX >> 1;
            region_stack[iFutPosIndex].pos_y = bToTopLeft || !bCrossBlendNow ? 0 : buf.uSizeY >> 1;
        }
        Magnify(pChain, buf, region_stack, iFutPosIndex + 1, bFlipSide, false, bDecal);
        if (bCrossBlendNow) {
            Filter121_242_121(pChain, buf, region_stack, iFutPosIndex);
            const bool bInheritParentOrientation = fBlend <= 0.5f && !bToTopLeft;
            if (bInheritParentOrientation || bLocatedAtOrigin) {
                CopyFrame(pChain, buf, org_region, region_stack[iFutPosIndex], bFlipSide != bRecordFlip, true, 1.0f - fBlend);
                region_stack[iFutPosIndex] = org_region;
                if (bFlipSide) {
                    bNormOrientation = !bRecordOrientation;
                } else {
                    bNormOrientation = bRecordOrientation;
                }
                if (bInheritParentOrientation) {
                    expandPass--;
                    final_itteration--;
                }
            } else {
                CopyFrame(pChain, buf, region_stack[iFutPosIndex], org_region, bFlipSide != bRecordFlip, true, fBlend);
            }
            bSkipFilter = true;
        }
        iFutPosIndex--;
        bRecordOrientation = bNormOrientation;
        bFirstItteration = false;
        if (bFlipSide) {
            bNormOrientation = !bNormOrientation;
        }
    }
    if (!bNormOrientation) {
        const BL_region org_region = region_stack[1];
        region_stack[1].pos_x = 0;
        region_stack[1].pos_y = 0;
        CopyFrame(pChain, buf, region_stack[1], org_region, true, bSkipFilter, -1.0f);
    }
    if (!bSkipFilter) {
        Filter121_242_121(pChain, buf, region_stack, iFutPosIndex + 1);
    }
    if (bRemapToBW) {
        uint32 lPage = buf.uPage;
        InitIndex(pChain);
        uint32 lNrPagesX = (static_cast<int32>(uWidth) + 0x3f) >> 6;
        uint32 lNrPagesY = (static_cast<int32>(uHeight) + 0x1f) >> 5;
        AddPaletteTransfer(pChain, m_LinearRGBAPalette, m_lPaletteBufferStart);
        SetDefaultIndexCopyRegs(pChain, 0);
        pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 4) << 32);
        pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8003);
        pChain->AddReg(GS_REG_COLCLAMP, 1);
        pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(0x2b) << 32) | 0x29);
        pChain->AddReg(GS_REG_RGBAQ, (static_cast<uint64>(0x2b) << 24) | ZDMAChain::RegisterField(0x2b, 16) | ZDMAChain::RegisterField(0x3f800000, 32) | (static_cast<uint64>(0x2b) << 8) | 0x2b);
        pChain->EndPacket();
        BuildIndexChain(pChain, lPage, lPage, 0, uBufferWidth, lNrPagesX, lNrPagesY, 0, 0xff00ffff, true, false);
        pChain->BeginCntPacket(static_cast<uint64>(VIFCODE_DIRECT | 2) << 32);
        pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8001);
        pChain->AddReg(GS_REG_ALPHA_2, (static_cast<uint64>(1) << 39) | 0x29);
        pChain->EndPacket();
        BuildIndexChain(pChain, lPage, lPage, 0, uBufferWidth, lNrPagesX, lNrPagesY, 1, 0xff00ffff, true, false);
        pChain->BeginCntPacket(PACKET_FLUSH_DIRECT2);
        pChain->AddReg(GIF_REG_AD, (static_cast<uint64>(1) << 60) | 0x8001);
        pChain->AddReg(GS_REG_TEX1_2, 0x21);
        pChain->EndPacket();
        if (pPalette) {
            AddPaletteTransfer(pChain, pPalette, m_lPaletteBufferStart);
        }
        SetDefaultIndexCopyRegs(pChain, 2);
        BuildIndexChain(pChain, lPage, lPage, 0, uBufferWidth, lNrPagesX, lNrPagesY, 2, 0, false, false);
    }
    Magnify(pChain, buf, region_stack, iFutPosIndex + 1, false, true, bDecal);
}

// 0x00298bac: Z2DFunctions::Filter121_242_121 (968 bytes)
void Z2DFunctions::Filter121_242_121(ZVifChain1 *pChain, const GS_Buf uBuf, const BL_region *region_stack, const int32 iCurPosIndex) const {
    const int32 cur_width = region_stack[iCurPosIndex].width;
    const int32 cur_height = region_stack[iCurPosIndex].height;
    const int32 cur_posx = region_stack[iCurPosIndex].pos_x;
    const int32 cur_posy = region_stack[iCurPosIndex].pos_y;
    int32 iStepX = 0x20;
    int32 iStepY = 0x10;
    while (iStepX >= 2 && (cur_width & (iStepX - 1)) != 0) {
        iStepX >>= 1;
    }
    while (iStepY >= 2 && (cur_height & (iStepY - 1)) != 0) {
        iStepY >>= 1;
    }
    for (int k = 0; k < 2; k++) {
        pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | 7) << 32) | (VIFCODE_MSCAL | (reinterpret_cast<uint32>(&VUInitScrPass[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE));
        pChain->Add64((static_cast<uint64>(1) << 60) | 0x8006);
        pChain->Add64(GIF_REG_AD);
        pChain->Add64((static_cast<uint64>(uBuf.uBufferWidth >> 6) << 14) | (uBuf.uPage << 5) | (static_cast<uint64>(0x1cd) << 27));
        pChain->Add64(GS_REG_TEX0_2);
        pChain->Add64(0x60);
        pChain->Add64(GS_REG_TEX1_2);
        pChain->Add64((static_cast<uint64>(uBuf.uBufferWidth >> 6) << 16) | uBuf.uPage);
        pChain->Add64(GS_REG_FRAME_2);
        pChain->Add64((static_cast<uint64>(cur_height + cur_posy - 1) << 34) | (static_cast<uint64>(cur_posy) << 24) | (static_cast<uint64>(cur_width + cur_posx - 1) << 14) | (static_cast<uint64>(cur_posx) << 4) | 8 | 2);
        pChain->Add64(GS_REG_CLAMP_2);
        pChain->Add64((static_cast<uint64>(0x20) << 32) | 0x21);
        pChain->Add64(GS_REG_ALPHA_2);
        pChain->Add64(0);
        pChain->Add64(GS_REG_TEXFLUSH);
        pChain->Add64(0);
        pChain->Add64(static_cast<uint64>(PACKET_MICRO_BANK) << 56);
        pChain->Add64(PACKET_FILTER_MICRO_BASE);
        const float fPosX = cur_posx;
        const float fPosY = cur_posy;
        const float fStepX = iStepX;
        const float fStepY = iStepY;
        const float fSourceX = fPosX + (k == 0 ? 1.8333334f : 0.5f);
        const float fSourceY = fPosY + (k == 1 ? 1.8333334f : 0.5f);
        const float fNrSpritesX = cur_width / fStepX;
        const int32 row_stop = static_cast<int32>(cur_height / fStepY);
        pChain->Add32(reinterpret_cast<const uint32 &>(fPosX));
        pChain->Add32(reinterpret_cast<const uint32 &>(fPosY));
        pChain->Add32(reinterpret_cast<const uint32 &>(fStepX));
        pChain->Add32(reinterpret_cast<const uint32 &>(fStepY));
        pChain->Add32(reinterpret_cast<const uint32 &>(fSourceX));
        pChain->Add32(reinterpret_cast<const uint32 &>(fSourceY));
        pChain->Add32(reinterpret_cast<const uint32 &>(fStepX));
        pChain->Add32(reinterpret_cast<const uint32 &>(fStepY));
        pChain->Add32(row_stop);
        pChain->Add32(static_cast<int32>(fNrSpritesX));
        pChain->Add32(0);
        pChain->Add32(0);
        pChain->Add64(row_stop | PACKET_FILTER_RUN_TAG);
        pChain->Add64(0x5353);
        pChain->Add64(static_cast<uint64>(VIFCODE_MSCAL | (reinterpret_cast<uint32>(&sprite_64x16_UV[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE) << 32);
        pChain->EndPacket();
    }
}

// 0x00298f74: Z2DFunctions::Shrink (1052 bytes)
void Z2DFunctions::Shrink(ZVifChain1 *pChain, const GS_Buf uBuf, const BL_region *region_stack, const int32 iCurPosIndex, const bool bFlip, const bool bDecal) const {
    const int32 cur_width = region_stack[iCurPosIndex].width;
    const int32 cur_height = region_stack[iCurPosIndex].height;
    const int32 cur_posx = region_stack[iCurPosIndex].pos_x;
    const int32 cur_posy = region_stack[iCurPosIndex].pos_y;
    const int32 fut_posx = region_stack[iCurPosIndex + 1].pos_x;
    const int32 fut_posy = region_stack[iCurPosIndex + 1].pos_y;
    int32 iStepX = 0x20;
    int32 iStepY = 0x10;
    while (iStepX > 2 && (cur_width & (iStepX - 1)) != 0) {
        iStepX >>= 1;
    }
    while (iStepY > 2 && (cur_height & (iStepY - 1)) != 0) {
        iStepY >>= 1;
    }
    const uint32 uDstPtr = (uBuf.uPage << 11) >> 6;
    pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | 6) << 32) | (VIFCODE_MSCAL | (reinterpret_cast<uint32>(&VUInitScrPass[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE));
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8005);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(0xcd) << 27) | (static_cast<uint64>(bDecal) << 35) | (static_cast<uint64>(uBuf.uBufferWidth >> 6) << 14) | uDstPtr);
    pChain->Add64(GS_REG_TEX0_2);
    pChain->Add64(0x60);
    pChain->Add64(GS_REG_TEX1_2);
    pChain->Add64((static_cast<uint64>(uBuf.uBufferWidth >> 6) << 16) | uBuf.uPage);
    pChain->Add64(GS_REG_FRAME_2);
    pChain->Add64((static_cast<uint64>(cur_height + cur_posy - 1) << 34) | (static_cast<uint64>(cur_posy) << 24) | (static_cast<uint64>(cur_width + cur_posx - 1) << 14) | (static_cast<uint64>(cur_posx) << 4) | 8 | 2);
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->Add64(0);
    pChain->Add64(static_cast<uint64>(PACKET_MICRO_BANK) << 56);
    pChain->Add64(PACKET_FILTER_MICRO_BASE);
    const int32 scr_width = cur_width >> 1;
    const int32 scr_height = cur_height >> 1;
    const float fFutPosX = fut_posx;
    const float fFutPosY = fut_posy;
    const float fHalfStepX = iStepX >> 1;
    const float fHalfStepY = iStepY >> 1;
    float Upos_begin = static_cast<float>(cur_posx) / 1024.0f;
    float Vpos_begin = static_cast<float>(cur_posy) / 512.0f;
    float Ustep = static_cast<float>(iStepX) / 1024.0f;
    float Vstep = static_cast<float>(iStepY) / 512.0f;
    if (bFlip) {
        Ustep = -Ustep;
        Vstep = -Vstep;
        Upos_begin = static_cast<float>(cur_width + cur_posx - 2) / 1024.0f;
        Vpos_begin = static_cast<float>(cur_height + cur_posy - 2) / 512.0f;
    }
    const float fNrSpritesX = scr_width / fHalfStepX;
    const int32 row_stop = static_cast<int32>(scr_height / fHalfStepY);
    pChain->Add32(reinterpret_cast<const uint32 &>(fFutPosX));
    pChain->Add32(reinterpret_cast<const uint32 &>(fFutPosY));
    pChain->Add32(reinterpret_cast<const uint32 &>(fHalfStepX));
    pChain->Add32(reinterpret_cast<const uint32 &>(fHalfStepY));
    pChain->Add32(reinterpret_cast<const uint32 &>(Upos_begin));
    pChain->Add32(reinterpret_cast<const uint32 &>(Vpos_begin));
    pChain->Add32(reinterpret_cast<const uint32 &>(Ustep));
    pChain->Add32(reinterpret_cast<const uint32 &>(Vstep));
    pChain->Add32(row_stop);
    pChain->Add32(static_cast<int32>(fNrSpritesX));
    pChain->Add32(0);
    pChain->Add32(0);
    pChain->Add64(row_stop | PACKET_SHRINK_RUN_TAG);
    pChain->Add64(PACKET_SPRITE_RUN_TAG);
    pChain->Add64(static_cast<uint64>(VIFCODE_MSCAL | (reinterpret_cast<uint32>(&sprite_64x16_ST[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE) << 32);
    pChain->EndPacket();
}

// 0x00299390: Z2DFunctions::Magnify (1420 bytes)
void Z2DFunctions::Magnify(ZVifChain1 *pChain, const GS_Buf uBuf, const BL_region *region_stack, const int32 iCurPosIndex, const bool bFlip, const bool bSkumlerMode, const bool bDecal) const {
    const int32 cur_width = region_stack[iCurPosIndex].width;
    const int32 cur_height = region_stack[iCurPosIndex].height;
    const int32 cur_posx = region_stack[iCurPosIndex].pos_x;
    const int32 cur_posy = region_stack[iCurPosIndex].pos_y;
    const int32 fut_posx = region_stack[iCurPosIndex - 1].pos_x;
    const int32 fut_posy = region_stack[iCurPosIndex - 1].pos_y;
    int32 iStepX = 0x20;
    int32 iStepY = 0x8;
    while (iStepX >= 2 && (cur_width & (iStepX - 1)) != 0) {
        iStepX >>= 1;
    }
    while (iStepY >= 2 && (cur_height & (iStepY - 1)) != 0) {
        iStepY >>= 1;
    }
    const uint32 uDstPtr = (uBuf.uPage << 11) >> 6;
    pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | 6) << 32) | (VIFCODE_MSCAL | (reinterpret_cast<uint32>(&VUInitScrPass[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE));
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8005);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(0xcd) << 27) | (static_cast<uint64>(bDecal) << 35) | (static_cast<uint64>(uBuf.uBufferWidth >> 6) << 14) | uDstPtr);
    pChain->Add64(GS_REG_TEX0_2);
    pChain->Add64(0x60);
    pChain->Add64(GS_REG_TEX1_2);
    pChain->Add64((static_cast<uint64>(uBuf.uBufferWidth >> 6) << 16) | uBuf.uPage);
    pChain->Add64(GS_REG_FRAME_2);
    pChain->Add64((static_cast<uint64>(cur_height + cur_posy - 1) << 34) | (static_cast<uint64>(cur_posy) << 24) | (static_cast<uint64>(cur_width + cur_posx - 1) << 14) | (static_cast<uint64>(cur_posx) << 4) | 8 | 2);
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->Add64(0);
    pChain->Add64(static_cast<uint64>(PACKET_MICRO_BANK) << 56);
    pChain->Add64(PACKET_FILTER_MICRO_BASE);
    const int32 scr_width = cur_width << 1;
    const int32 scr_height = cur_height << 1;
    float Xstep = iStepX << 1;
    float Ystep = iStepY << 1;
    const int32 col_stop = static_cast<int32>(scr_width / Xstep);
    const int32 row_stop = static_cast<int32>(scr_height / Ystep);
    if (bSkumlerMode) {
        Xstep = -Xstep;
        Ystep = -Ystep;
    }
    const float fFutPosX = bSkumlerMode ? fut_posx + -col_stop * Xstep : fut_posx;
    const float fFutPosY = bSkumlerMode ? fut_posy + -row_stop * Ystep : fut_posy;
    if (bSkumlerMode) {
        iStepX = -iStepX;
        iStepY = -iStepY;
    }
    float Ustep = static_cast<float>(iStepX) / 1024.0f;
    float Vstep = static_cast<float>(iStepY) / 512.0f;
    float Upos_begin = bSkumlerMode ? (cur_posx + -0.75f + -col_stop * iStepX) / 1024.0f : (cur_posx + -0.75f) / 1024.0f;
    float Vpos_begin = bSkumlerMode ? (cur_posy + -0.75f + -row_stop * iStepY) / 512.0f : (cur_posy + -0.75f) / 512.0f;
    if (bFlip) {
        Ustep = -Ustep;
        Vstep = -Vstep;
        Upos_begin = (cur_width + 0.25f - 0.5f - 1.0f + cur_posx) / 1024.0f;
        Vpos_begin = (cur_height + 0.25f - 0.5f - 1.0f + cur_posy) / 512.0f;
    }
    pChain->Add32(reinterpret_cast<const uint32 &>(fFutPosX));
    pChain->Add32(reinterpret_cast<const uint32 &>(fFutPosY));
    pChain->Add32(reinterpret_cast<const uint32 &>(Xstep));
    pChain->Add32(reinterpret_cast<const uint32 &>(Ystep));
    pChain->Add32(reinterpret_cast<const uint32 &>(Upos_begin));
    pChain->Add32(reinterpret_cast<const uint32 &>(Vpos_begin));
    pChain->Add32(reinterpret_cast<const uint32 &>(Ustep));
    pChain->Add32(reinterpret_cast<const uint32 &>(Vstep));
    pChain->Add32(row_stop);
    pChain->Add32(col_stop);
    pChain->Add32(0);
    pChain->Add32(0);
    pChain->Add64(row_stop | PACKET_SHRINK_RUN_TAG);
    pChain->Add64(PACKET_SPRITE_RUN_TAG);
    pChain->Add64(static_cast<uint64>(VIFCODE_MSCAL | (reinterpret_cast<uint32>(&sprite_64x16_ST[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE) << 32);
    pChain->EndPacket();
}

// 0x0029991c: Z2DFunctions::CopyFrame (1196 bytes)
void Z2DFunctions::CopyFrame(ZVifChain1 *pChain, const GS_Buf uBuf, const BL_region dst, const BL_region src, const bool bFlipFrame, const bool bWasShifted, const float fBlend) const {
    const bool bBlendOn = fBlend > 0.0f && fBlend < 1.0f;
    const int32 cur_width = dst.width;
    const int32 cur_height = dst.height;
    const int32 cur_posx = src.pos_x;
    const int32 cur_posy = src.pos_y;
    const int32 fut_posx = dst.pos_x;
    const int32 fut_posy = dst.pos_y;
    const uint32 uDstPtr = (uBuf.uPage << 11) >> 6;
    pChain->BeginCntPacket((static_cast<uint64>(VIFCODE_DIRECT | 7) << 32) | (VIFCODE_MSCAL | (reinterpret_cast<uint32>(&VUInitScrPass[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE));
    pChain->Add64((static_cast<uint64>(1) << 60) | 0x8006);
    pChain->Add64(GIF_REG_AD);
    pChain->Add64((static_cast<uint64>(uBuf.uBufferWidth >> 6) << 14) | uDstPtr | (static_cast<uint64>(0x1cd) << 27));
    pChain->Add64(GS_REG_TEX0_2);
    pChain->Add64((static_cast<uint64>(uBuf.uBufferWidth >> 6) << 16) | uBuf.uPage);
    pChain->Add64(GS_REG_FRAME_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEX1_2);
    pChain->Add64((static_cast<uint64>(cur_height + cur_posy - 1) << 34) | (static_cast<uint64>(cur_posy) << 24) | (static_cast<uint64>(cur_width + cur_posx - 1) << 14) | (static_cast<uint64>(cur_posx) << 4) | 8 | 2);
    pChain->Add64(GS_REG_CLAMP_2);
    pChain->Add64((static_cast<uint64>(static_cast<int32>(fBlend * 128.0f)) << 32) | 0x21);
    pChain->Add64(GS_REG_ALPHA_2);
    pChain->Add64(0);
    pChain->Add64(GS_REG_TEXFLUSH);
    pChain->Add64(0);
    pChain->Add64(static_cast<uint64>(PACKET_MICRO_BANK) << 56);
    pChain->Add64(PACKET_FILTER_MICRO_BASE);
    const float fDstX = fut_posx;
    const float fDstY = fut_posy;
    int32 iXstep = 0x40, iYstep = 0x10;
    while ((cur_width & (iXstep - 1)) != 0) {
        iXstep >>= 1;
    }
    while ((cur_height & (iYstep - 1)) != 0) {
        iYstep >>= 1;
    }
    const float fStepX = iXstep;
    const float fStepY = iYstep;
    const int32 iShift = bWasShifted ? 2 : 0;
    const float fUStart = static_cast<float>(bFlipFrame ? cur_posx + (cur_width - iShift) - 1 : cur_posx) / 1024.0f;
    const float fVStart = static_cast<float>(bFlipFrame ? cur_posy + (cur_height - iShift) - 1 : cur_posy) / 512.0f;
    const float fUStep = (bFlipFrame ? -fStepX : fStepX) / 1024.0f;
    const float fVStep = (bFlipFrame ? -fStepY : fStepY) / 512.0f;
    const float fNrSpritesX = cur_width / fStepX;
    const int32 row_stop = static_cast<int32>(cur_height / fStepY);
    pChain->Add32(reinterpret_cast<const uint32 &>(fDstX));
    pChain->Add32(reinterpret_cast<const uint32 &>(fDstY));
    pChain->Add32(reinterpret_cast<const uint32 &>(fStepX));
    pChain->Add32(reinterpret_cast<const uint32 &>(fStepY));
    pChain->Add32(reinterpret_cast<const uint32 &>(fUStart));
    pChain->Add32(reinterpret_cast<const uint32 &>(fVStart));
    pChain->Add32(reinterpret_cast<const uint32 &>(fUStep));
    pChain->Add32(reinterpret_cast<const uint32 &>(fVStep));
    pChain->Add32(row_stop);
    pChain->Add32(static_cast<int32>(fNrSpritesX));
    pChain->Add32(0);
    pChain->Add32(0);
    const uint32 lSpriteTag = bBlendOn ? PACKET_SPRITE_FIXED | (1 << PACKET_SPRITE_ALPHA_SHIFT) : PACKET_SPRITE_FIXED;
    pChain->Add64((static_cast<uint64>(lSpriteTag) << 47) | row_stop | PACKET_SPRITE_RUN_BASE);
    pChain->Add64(PACKET_SPRITE_RUN_TAG);
    pChain->Add64(static_cast<uint64>(VIFCODE_MSCAL | (reinterpret_cast<uint32>(&sprite_64x16_ST[0]) - reinterpret_cast<uint32>(&VUScrPass_Begin[0]) + (VU1_INSTRUCTION_SIZE - 1)) / VU1_INSTRUCTION_SIZE) << 32);
    pChain->EndPacket();
}

// 0x00299dc8: __static_initialization_and_destruction_0 (56 bytes)

// 0x00299e00: global constructors keyed to g_2DFunctions (28 bytes)

