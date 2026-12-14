#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING__PS2_ZDMACHAIN_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING__PS2_ZDMACHAIN_H

#include "openblood/engine_types.h"
#include "engine/system/_ps2/ps2registers.h"
#include "engine/zstdlib/_ps2/ps2_optimize.h"
#include "openblood/crt.h"

typedef int (*IRQTAGINTERRUPT)(int, void *, void *);
typedef __uint128_t uint128;
typedef char check_dma_quadword_size[(sizeof(uint128) == DMA_QUAD_BYTES) ? 1 : -1];

extern const void *g_pCurrentVU1ProgramStart;
extern const void *g_pCurrentVU1ProgramEnd;

// GS register addresses used by the A+D register lists.
enum GSREGISTER {
    GS_REG_PRIM = 0x00,
    GS_REG_RGBAQ = 0x01,
    GS_REG_ST = 0x02,
    GS_REG_XYZ2 = 0x05,
    GS_REG_TEX0_1 = 0x06,
    GS_REG_TEX0_2 = 0x07,
    GS_REG_CLAMP_1 = 0x08,
    GS_REG_CLAMP_2 = 0x09,
    GS_REG_TEX1_1 = 0x14,
    GS_REG_TEX1_2 = 0x15,
    GS_REG_TEX2_1 = 0x16,
    GS_REG_TEX2_2 = 0x17,
    GS_REG_XYOFFSET_1 = 0x18,
    GS_REG_XYOFFSET_2 = 0x19,
    GS_REG_PRMODECONT = 0x1a,
    GS_REG_TEXCLUT = 0x1c,
    GS_REG_SCANMSK = 0x22,
    GS_REG_MIPTBP1_1 = 0x34,
    GS_REG_MIPTBP2_1 = 0x36,
    GS_REG_TEXA = 0x3b,
    GS_REG_FOGCOL = 0x3d,
    GS_REG_TEXFLUSH = 0x3f,
    GS_REG_SCISSOR_1 = 0x40,
    GS_REG_SCISSOR_2 = 0x41,
    GS_REG_ALPHA_1 = 0x42,
    GS_REG_ALPHA_2 = 0x43,
    GS_REG_DIMX = 0x44,
    GS_REG_DTHE = 0x45,
    GS_REG_COLCLAMP = 0x46,
    GS_REG_TEST_1 = 0x47,
    GS_REG_TEST_2 = 0x48,
    GS_REG_PABE = 0x49,
    GS_REG_FBA_1 = 0x4a,
    GS_REG_FBA_2 = 0x4b,
    GS_REG_FRAME_1 = 0x4c,
    GS_REG_FRAME_2 = 0x4d,
    GS_REG_ZBUF_1 = 0x4e,
    GS_REG_ZBUF_2 = 0x4f,
    GS_REG_BITBLTBUF = 0x50,
    GS_REG_TRXPOS = 0x51,
    GS_REG_TRXREG = 0x52,
    GS_REG_TRXDIR = 0x53,
    GS_REG_HWREG = 0x54,
    GS_REG_FINISH = 0x61
};

enum EGsPixelFormat {
    GS_PSMT8 = 0x13,
    GS_PSMT4 = 0x14
};

enum EGsRegisterShift {
    GS_TEX0_TBW_SHIFT = 14,
    GS_TEX0_PSM_SHIFT = 20,
    GS_TEX0_TW_SHIFT = 26,
    GS_TEX0_TH_SHIFT = 30,
    GS_TEX0_TCC_SHIFT = 34,
    GS_TEX0_TFX_SHIFT = 35,
    GS_TEX0_CBP_SHIFT = 37,
    GS_TEX0_CLD_SHIFT = 61,
    GS_BITBLTBUF_DBP_SHIFT = 32,
    GS_BITBLTBUF_DBW_SHIFT = 48,
    GS_BITBLTBUF_DPSM_SHIFT = 56,
    GS_TRXREG_RRH_SHIFT = 32
};

enum EGsTestPreset {
    GS_TEST_ZTE_ALWAYS = 0x30000,
    GS_TEST_ZTE_GEQUAL = 0x50000
};

static const uint64 GIF_REG_AD = 0xe;
static const uint64 GIF_TAG_NLOOP_ONE = 1;
static const uint64 GIF_TAG_EOP = 0x8000;
static const uint64 GIF_TAG_IMAGE = static_cast<uint64>(2) << 58;
static const uint64 GIF_TAG_NREG_ONE = static_cast<uint64>(1) << 60;

static const uint32 VIF_MSKPATH3 = 0x06000000;
static const uint64 VIF_STCYCL_1_1 = 0x01000101;
static const uint64 VIF_OFFSET_BASE = 0x03000000020001dbULL;
static const uint64 VIF_FLUSH_DIRECT_2 = 0x5000000211000000ULL;
static const uint64 VIF_FLUSH_DIRECT_3 = 0x5000000311000000ULL;
static const uint64 VIF_FLUSH_DIRECT_4 = 0x5000000411000000ULL;

enum {
    DMA_BUFFER_PADDING_QUADS = 2,
    GIF_CHAIN_LOCAL_QUADS = 128
};

static const uint32 VU1_INSTRUCTION_SIZE = 8;
static const uint32 VU1_QUAD_SIZE = DMA_QUAD_BYTES;
static const uint32 TEXTURE_SYNC_QWORDS = 0x1a;

struct SGifTag {
    uint64 tag;
    uint64 registers;
};

typedef char check_gif_tag_layout[(sizeof(SGifTag) == 0x10) ? 1 : -1];

extern SGifTag g_GifTagRegsAD;
extern SGifTag g_GifTagRegsADNoEop;

class ZGifTag {
public:
    enum {
        NREG_MASK = 0xf0000000,
        NREG_ONE = 0x10000000,
        NREG_TO_REG_BIT_SHIFT = 26
    };

    // Fields of the 128-bit GIFtag. The low word holds NLOOP and the
    // end-of-packet bit, the high word holds PRE, PRIM, FLG and NREG.
    enum {
        EOP = 0x00008000,
        PRE = 0x00004000,
        PRIM_POINT = 0x00000000,
        PRIM_LINE = 0x00008000,
        PRIM_LINESTRIP = 0x00010000,
        PRIM_TRIANGLE = 0x00018000,
        PRIM_TRIANGLESTRIP = 0x00020000,
        PRIM_TRIANGLEFAN = 0x00028000,
        PRIM_SPRITE = 0x00030000,
        IIP = 0x00040000,
        TME = 0x00080000,
        FGE = 0x00100000,
        ABE = 0x00200000
    };

    ZGifTag() {}
    ZGifTag(const ZGifTag &Tag) { memcpy(this, &Tag, sizeof(ZGifTag)); }

    void SetRegs(ee_ulong llValue);
    void SetByteSize(unsigned int llValue);

    void Clear() {
        m_lGifTag[0] = 0;
        m_lGifTag[1] = 0;
        m_lRegs[0] = 0;
        m_lRegs[1] = 0;
    }
    void SetPre() { m_lGifTag[1] |= PRE; }
    void SetGouraud() { m_lGifTag[1] |= IIP; }
    void SetTexture() { m_lGifTag[1] |= TME; }
    void SetFog() { m_lGifTag[1] |= FGE; }
    void SetAlphaBlend() { m_lGifTag[1] |= ABE; }
    void SetPrimPoint() { m_lGifTag[1] |= PRIM_POINT; }
    void SetPrimLine() { m_lGifTag[1] |= PRIM_LINE; }
    void SetPrimLineStrip() { m_lGifTag[1] |= PRIM_LINESTRIP; }
    void SetPrimTriangle() { m_lGifTag[1] |= PRIM_TRIANGLE; }
    void SetPrimTriangleStrip() { m_lGifTag[1] |= PRIM_TRIANGLESTRIP; }
    void SetPrimSprite() { m_lGifTag[1] |= PRIM_SPRITE; }

    // Writes the four words of the tag packet: the two tag words followed by
    // the two halves of the A+D register list.
    void Get(void *pTagDest) {
        uint32 *pDest = static_cast<uint32 *>(pTagDest);
        pDest[0] = m_lGifTag[0];
        pDest[1] = m_lGifTag[1];
        pDest[2] = m_lRegs[0];
        pDest[3] = m_lRegs[1];
    }

    void SetEop() { m_lGifTag[0] |= EOP; }
    void SetRegsRgbaq() { SetRegs(1); }
    void SetRegsST() { SetRegs(2); }
    void SetRegsUV() { SetRegs(3); }
    void SetRegsXyzf2() { SetRegs(4); }
    void SetRegsXyz2() { SetRegs(5); }

protected:
    uint32 m_lGifTag[2];
    // The A+D register list is one 64-bit word that the tag packet writes as
    // two 32-bit halves.
    union {
        ee_ulong m_llRegs;
        uint32 m_lRegs[2];
    };
};

// VIF commands that the old renderer writes into a chain. Only the ones the
// recovered functions use are listed.
enum ZVIFCODE {
    VIFCODE_NOP = 0x00000000,
    VIFCODE_STCYCL = 0x01000000,
    VIFCODE_BASE = 0x03000000,
    VIFCODE_ITOP = 0x04000000,
    VIFCODE_FLUSHE = 0x10000000,
    VIFCODE_FLUSH = 0x11000000,
    VIFCODE_FLUSHA = 0x13000000,
    VIFCODE_MSCAL = 0x14000000,
    VIFCODE_STROW = 0x30000000,
    VIFCODE_MPG = 0x4a800000,
    VIFCODE_DIRECT = 0x50000000,
    VIFCODE_UNPACK_V4_32 = 0x6c000000
};

// A microprogram is uploaded in blocks of 64 quadwords, and the VU micro
// memory address advances by one eighth of the block size.
enum {
    MICRO_PROGRAM_BLOCK_QUADS = 0x40,
    MICRO_PROGRAM_BLOCK_SIZE = 0x400,
    MICRO_PROGRAM_BLOCK_ADDRESS_STEP = 0x80,
    MICRO_PROGRAM_MAX_QUADS = 0x400
};

// The chains drive their own DMA channel directly. The channel number also
// selects the register block, so a chain only needs the tag address, the
// quadword count and the control word of its own block.
enum EChainDmaTagId {
    DMATAG_CNT = 0x10000000,
    DMATAG_NEXT = 0x20000000,
    DMATAG_REF = 0x30000000,
    DMATAG_CALL = 0x50000000,
    DMATAG_RET = 0x60000000,
    DMATAG_END = 0x70000000
};

enum EChainDmaTagIdField {
    DMATAG_ID_CNT = 1,
    DMATAG_ID_NEXT = 2,
    DMATAG_ID_REF = 3,
    DMATAG_ID_CALL = 5,
    DMATAG_ID_RET = 6,
    DMATAG_ID_END = 7,
    DMATAG_ID_SHIFT = 28
};

enum EChainDmaTagAddress {
    DMA_VIF0_TADR = 0x10008030,
    DMA_VIF1_TADR = 0x10009030,
    DMA_GIF_TADR = 0x1000a030
};

// D_STAT reports the channel interrupt status in bits 0..9 and the matching
// interrupt mask in bits 16..25.
enum EChainDmaStatus {
    DMA_STAT = 0x1000e010,
    DMA_PCR = 0x1000e020,
    DMA_STAT_SPR0 = 0x100,
    DMA_STAT_SPR1 = 0x200,
    DMA_STAT_MASK_SHIFT = 16
};

// Channel control: start a tag-chain transfer with the tags in main memory.
// A chain that installed an interrupt handler also sets the transfer
// interrupt enable.
enum EChainDmaControl {
    DMA_CHCR_START_VIF0 = 0x144,
    DMA_CHCR_START_VIF1 = 0x145,
    DMA_CHCR_START_GIF = 0x145,
    DMA_CHCR_TRANSFER_IRQ = 0x80
};

// The tag address register holds a physical address, so the cached segment
// bits of the chain pointer are dropped.
enum { DMA_TAG_ADDRESS_MASK = 0x0fffffff };

// Chain buffers outside the uncached segment are written back to main memory
// before the DMA controller reads the tag chain.
enum { DMA_CHAIN_UNCACHED_SEGMENT = 0x30000000 };

class ZDMAChain {
public:
    ZDMAChain(uint32 lqSize, bool bAlloc);
    ZDMAChain(void *pStart, uint32 lqSize);
    virtual ~ZDMAChain();
    virtual void Execute() = 0;
    virtual void Wait() = 0;
    virtual void RemoveIRQTagInterrupt() = 0;
    virtual void AddMicroProgram(const void *pProgramStart, const void *pProgramEnd, uint32 lDest);
    void SetIRQTagInterrupt(IRQTAGINTERRUPT Func, void *pArgs);
    bool CheckChainRoomDebug(unsigned int lqSize, char *pFile, unsigned int lLine);
    // A transfer tag packs the DMA tag (ID + QWC) in the low word and the
    // source/target address in the high word, followed by 64 bits of VIF/tag
    // data.
    void AddTransferTag(uint32 lDmaTag, const void *pSource, uint64 llValue) {
        Add64((reinterpret_cast<ee_ulong>(pSource) << 32) | lDmaTag);
        Add64(llValue);
    }

    // Emits a 128-bit DMA tag quadword as two 32-bit writes (DMA tag ID + QWC,
    // source/target address) followed by 64 bits of VIF/tag data (such as the
    // MPG code for a VU microprogram block).
    void AddMicroProgramTag(uint32 lDmaTag, const void *pSource, uint64 llValue) {
        Add32(lDmaTag);
        Add32(reinterpret_cast<uintptr>(pSource));
        Add64(llValue);
    }

    // The draw backends fill whole packets in the chain buffer, so the write
    // cursor is readable and settable from outside the chain.
    unsigned char *Current() const { return m_pCurrent; }
    unsigned char *Start() const { return m_pStart; }
    unsigned int GetAvailSize() const { return static_cast<unsigned int>(m_pEnd - m_pCurrent) >> DMA_QUAD_SHIFT; }
    unsigned int GetUsedSize() const { return (m_pCurrent - m_pStart) >> DMA_QUAD_SHIFT; }
    void SetCurrent(unsigned char *pCurrent) { m_pCurrent = pCurrent; }
    void SetCurrent(void *pCurrent, unsigned int lByteSize) { m_pCurrent = static_cast<unsigned char *>(pCurrent) + lByteSize; }

    static uint64 RegisterField(uint32 lValue, uint32 lShift) {
        return static_cast<uint64>(lValue) << lShift;
    }

    void Add32(uint32 lValue) {
        *reinterpret_cast<uint32 *>(m_pCurrent) = lValue;
        m_pCurrent += sizeof(uint32);
    }
    void AddFloat(float fValue) {
        *reinterpret_cast<uint32 *>(m_pCurrent) = *reinterpret_cast<uint32 *>(&fValue);
        m_pCurrent += sizeof(uint32);
    }
    void Add64(uint64 llValue) {
        *reinterpret_cast<ee_ulong *>(m_pCurrent) = llValue;
        m_pCurrent += sizeof(ee_ulong);
    }
    void Add128(uint128 lValue);
    void AddData128(const void *pData, unsigned int lqSize) {
        ZCopyQuadWords(m_pCurrent, pData, lqSize * DMA_QUAD_BYTES);
        m_pCurrent += lqSize * DMA_QUAD_BYTES;
    }
    void AddReg(ee_ulong llRegister, ee_ulong llValue) {
        Add64(llValue);
        Add64(llRegister);
    }

    void *AddQuadsEnd(uint32 lNrQuads) {
        m_pEnd -= lNrQuads << DMA_QUAD_SHIFT;
        return m_pEnd;
    }

    void Reset() {
        m_pCurrent = m_pStart;
        m_pPacketBaseStack[0] = 0;
        m_lPacketBaseCount = 0;
        m_pEnd = m_pStart + m_lqSize * DMA_QUAD_BYTES;
    }

protected:
    int32 m_lqSize;
    unsigned char *m_pOddStart;
    unsigned char *m_pStart;
    unsigned char *m_pEnd;
    unsigned char *m_pCurrent;
    unsigned char *m_pPacketBaseStack[4];
    uint32 m_lPacketBaseCount;
    IRQTAGINTERRUPT m_IRQTagInterrupt;
    void *m_pIRQTagInterruptArgs;

public:
    // Marks the start of a packet so EndPacket can give its DMA tag the final
    // quadword count.
    void BeginPacket() {
        m_pPacketBaseStack[m_lPacketBaseCount++] = m_pCurrent;
    }
    void EndPacket() {
        unsigned char *pPacketBase = m_pPacketBaseStack[--m_lPacketBaseCount];
        unsigned int lByteSize = m_pCurrent - pPacketBase - sizeof(uint32);
        unsigned int lqSize = lByteSize >> DMA_QUAD_SHIFT;
        *reinterpret_cast<uint32 *>(pPacketBase) |= lqSize;
    }

    void SetBuffer(void *pStart, uint32 lqSize) {
        m_pOddStart = 0;
        m_pStart = static_cast<unsigned char *>(pStart);
        m_lqSize = lqSize;
        m_IRQTagInterrupt = 0;
        Reset();
    }

    void BeginCntPacket(ee_ulong llData) { BeginPacket(DMATAG_ID_CNT, 0, 0, llData); }
    void BeginRetPacket(ee_ulong llData) { BeginPacket(DMATAG_ID_RET, 0, 0, llData); }
    void BeginEndPacket(ee_ulong llData) { BeginPacket(DMATAG_ID_END, 0, 0, llData); }
    void BeginCallPacket(const void *pAddress, ee_ulong llData) { BeginPacket(DMATAG_ID_CALL, pAddress, 0, llData); }
    void AddRefPacket(const void *pAddress, unsigned int lqSize, ee_ulong llData) { AddPacket(DMATAG_ID_REF, pAddress, lqSize, llData); }
    void AddCallPacket(const void *pAddress, ee_ulong llData) { AddPacket(DMATAG_ID_CALL, pAddress, 0, llData); }

protected:
    void BeginPacket(unsigned int lId, const void *pAddress, unsigned int lqSize, ee_ulong llData) {
        m_pPacketBaseStack[m_lPacketBaseCount++] = m_pCurrent;
        Add32((lId << DMATAG_ID_SHIFT) | lqSize);
        Add32(reinterpret_cast<uintptr>(pAddress));
        Add64(llData);
    }
    void AddPacket(unsigned int lId, const void *pAddress, unsigned int lqSize, ee_ulong llData) {
        Add32((lId << DMATAG_ID_SHIFT) | lqSize);
        Add32(reinterpret_cast<uintptr>(pAddress));
        Add64(llData);
    }
};

class ZGifChain : public ZDMAChain {
public:
    ZGifChain(uint32 lqSize, bool bAlloc);
    ZGifChain(void *lqSize, uint32 bAlloc);
    virtual ~ZGifChain();
    virtual void Execute();
    virtual void Wait();
    virtual void RemoveIRQTagInterrupt();

    unsigned char *GifTagBase() const { return m_pGifTagBase; }
    void SetGifTagBase(unsigned char *pTagBase) { m_pGifTagBase = pTagBase; }
    void BeginGifPacket(const void *pGifTag) {
        m_pGifTagBase = m_pCurrent;
        Add64(static_cast<const ee_ulong *>(pGifTag)[0]);
        Add64(static_cast<const ee_ulong *>(pGifTag)[1]);
    }
    void EndGifPacket() {
        unsigned int lByteSize = m_pCurrent - m_pGifTagBase - sizeof(ZGifTag);
        reinterpret_cast<ZGifTag *>(m_pGifTagBase)->SetByteSize(lByteSize);
    }

protected:
    unsigned char *m_pGifTagBase;
};

class ZGifChain128 : public ZGifChain {
public:
    ZGifChain128();
    virtual ~ZGifChain128();

protected:
    unsigned char m_Buffer[(GIF_CHAIN_LOCAL_QUADS + DMA_BUFFER_PADDING_QUADS) * DMA_QUAD_BYTES];
};

class ZVifChain : public ZDMAChain {
public:
    ZVifChain(uint32 lqSize, bool bAlloc);
    ZVifChain(void *pStart, uint32 lqSize);
    virtual ~ZVifChain();
    void SetIRQVifInterrupt(IRQTAGINTERRUPT Func, void *pArgs);

protected:
    unsigned char *m_pVifTagBase;
    IRQTAGINTERRUPT m_IRQVifInterrupt;
    void *m_pIRQVifInterruptArgs;

public:
    unsigned char *VifTagBase() const { return m_pVifTagBase; }
    void SetVifTagBase(unsigned char *pTagBase) { m_pVifTagBase = pTagBase; }
    void SetNopPacket() { Add32(VIFCODE_NOP); }
    void SetFlushPacket() { Add32(VIFCODE_FLUSH); }
    void BeginDirectPacket() {
        m_pVifTagBase = m_pCurrent;
        Add32(VIFCODE_DIRECT);
    }
    void EndDirectPacket() {
        unsigned int lByteSize = m_pCurrent - m_pVifTagBase - sizeof(uint32);
        *m_pVifTagBase |= lByteSize >> DMA_QUAD_SHIFT;
    }
};

class ZVifChain0 : public ZVifChain {
public:
    ZVifChain0(uint32 lqSize, bool bAlloc);
    ZVifChain0(void *pStart, uint32 lqSize);
    virtual ~ZVifChain0();
    virtual void Execute();
    virtual void Wait();
    virtual void RemoveIRQTagInterrupt();
    virtual void RemoveIRQVifInterrupt();
};

class ZVifChain1 : public ZVifChain {
public:
    ZVifChain1(uint32 lqSize, bool bAlloc);
    ZVifChain1(void *pStart, uint32 lqSize);
    virtual ~ZVifChain1();
    virtual void Execute();
    virtual void Wait();
    virtual void RemoveIRQTagInterrupt();
    virtual void AddMicroProgram(const void *pProgramStart, const void *pProgramEnd, uint32 lDest);
    virtual void RemoveIRQVifInterrupt();

protected:
    unsigned char *m_pGifTagBase;

public:
    unsigned char *GifTagBase() const { return m_pGifTagBase; }
    void SetGifTagBase(unsigned char *pTagBase) { m_pGifTagBase = pTagBase; }
    void BeginGifPacket(void *pGifTag) {
        m_pGifTagBase = m_pCurrent;
        Add64(static_cast<ee_ulong *>(pGifTag)[0]);
        Add64(static_cast<ee_ulong *>(pGifTag)[1]);
    }
    void EndGifPacket() {
        unsigned int lByteSize = m_pCurrent - m_pGifTagBase - sizeof(ZGifTag);
        reinterpret_cast<ZGifTag *>(m_pGifTagBase)->SetByteSize(lByteSize);
    }
};

typedef char check_zgiftag_size[(sizeof(void *) != 4 || (sizeof(ZGifTag) == 0x10)) ? 1 : -1];
typedef char check_zdmachain_size[(sizeof(void *) != 4 || (sizeof(ZDMAChain) == 0x34)) ? 1 : -1];
typedef char check_zgifchain_size[(sizeof(void *) != 4 || (sizeof(ZGifChain) == 0x38)) ? 1 : -1];
typedef char check_zgifchain128_size[(sizeof(void *) != 4 || (sizeof(ZGifChain128) == 0x858)) ? 1 : -1];
typedef char check_zvifchain_size[(sizeof(void *) != 4 || (sizeof(ZVifChain) == 0x40)) ? 1 : -1];
typedef char check_zvifchain0_size[(sizeof(void *) != 4 || (sizeof(ZVifChain0) == 0x40)) ? 1 : -1];
typedef char check_zvifchain1_size[(sizeof(void *) != 4 || (sizeof(ZVifChain1) == 0x44)) ? 1 : -1];

#endif
