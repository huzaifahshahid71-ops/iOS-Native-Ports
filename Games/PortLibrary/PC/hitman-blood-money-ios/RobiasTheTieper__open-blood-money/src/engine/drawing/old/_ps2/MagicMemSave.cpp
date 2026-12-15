#include "engine/drawing/old/_ps2/MagicMemSave.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/system/sync.h"
#include "engine/system/_ps2/ps2registers.h"

enum EDmaChannelControl {
    DMA_CHCR_DIR = 0x1
};

enum EDmaChannelStatus {
    DMA_STAT_VIF1 = 0x2,
    DMA_STAT_VIF1_MASK = 0x20000
};

enum EGsControl {
    GS_CSR_FINISH = 0x2,
    GS_BUSDIR_TO_GS = 0x1,
    GS_IMR_VIF1 = 0x200
};

enum EVif1Control {
    VIF1_STATUS_BUSY = 0x1f000003,
    VIF1_STATUS_RESET = 0x00800000
};

// A VIF1 packet starts with commands that hide path 3, flush the VU and hand
// the image registers below to the GS as one direct block.
static const uint32 VIF_NOP = 0x00000000;
static const uint32 VIF_MSKPATH3_MASK_PATH3 = 0x00008000;
static const uint32 VIF_FLUSHA = 0x13000000;

static const uint64 GS_TEXFLUSH_WRITES = 1;
static const uint64 GS_TRANSFER_WRITES = 5;
static const uint64 GS_UPLOAD_WRITES = 4;
static const uint32 GS_TRANSFER_PACKET_QUADS = 7;
static const uint32 GS_TRANSFER_DIRECT_QUADS = 6;

// An image row is 256 pixels of 32 bit texels and the transfer registers take
// the row count in the high word and the row width in the low word.
static const uint32 GS_TRANSFER_ROW_PIXELS = 0x100;
static const uint32 GS_TRANSFER_ROW_WIDTH = 4;
static const uint32 GS_BUFFER_WIDTH_UNIT = 64;
static const int GS_TRANSFER_ROW_WIDTH_SHIFT = 16;
static const int GS_TRANSFER_ROW_COUNT_SHIFT = 32;
static const int GS_BITBLTBUF_DST_SHIFT = 32;
static const int GS_BITBLTBUF_DST_WIDTH_SHIFT = 48;
static const uint64 GS_TRXDIR_TO_LOCAL = 0;
static const uint64 GS_TRXDIR_TO_HOST = 1;

// One 1024 byte block is 64 quadwords. A download moves at most 0x8000 of
// them per DMA run, an upload at most 0x4000.
static const uint32 MAGIC_MEM_BLOCK_QUADS = 0x40;
static const uint32 MAGIC_MEM_MAX_QUADS = 0x8000;
static const uint32 MAGIC_MEM_MAX_UPLOAD_QUADS = 0x4000;

extern "C" void FlushCache(int lMode);
extern "C" uint64 sceGsGetIMR();
extern "C" uint64 sceGsPutIMR(uint64 uIMR);

struct SGsReadbackPacket {
    uint32 uVifNop;
    uint32 uVifMaskPath3;
    uint32 uVifFlushA;
    uint32 uVifDirect;
    uint64 uGifTagLo;
    uint64 uGifTagHi;
    uint64 uBitBltBuf;
    uint64 uRegBitBltBuf;
    uint64 uTrxPos;
    uint64 uRegTrxPos;
    uint64 uTrxReg;
    uint64 uRegTrxReg;
    uint64 uFinish;
    uint64 uRegFinish;
    uint64 uTrxDir;
    uint64 uRegTrxDir;
    uint32 uPad[4];
};

// 0x0028afd0: CMagicMemSave::Upload (592 bytes)
void CMagicMemSave::Upload(void *pPtr, uint32 uSizeIn1024Bytes, uint32 uDstPtr) {
    uint32 uTah[4096];
    ZGifChain dmaGifTex(uTah, 0x400);
    uint8 *pSrc = static_cast<uint8 *>(pPtr);
    m_pPtr = pPtr;
    m_uSizeIn1024Bytes = uSizeIn1024Bytes;
    while (uSizeIn1024Bytes) {
        uint32 uQSize = uSizeIn1024Bytes * MAGIC_MEM_BLOCK_QUADS;
        if (uQSize > MAGIC_MEM_MAX_UPLOAD_QUADS) {
            uQSize = MAGIC_MEM_MAX_UPLOAD_QUADS;
        }
        uSizeIn1024Bytes -= uQSize / MAGIC_MEM_BLOCK_QUADS;
        uint32 uHeight = uQSize * sizeof(uint128) / (GS_TRANSFER_ROW_PIXELS * sizeof(uint32));
        dmaGifTex.BeginCntPacket(0);
        dmaGifTex.Add64(GIF_TAG_NREG_ONE | GS_UPLOAD_WRITES);
        dmaGifTex.Add64(GIF_REG_AD);
        dmaGifTex.Add64((static_cast<uint64>(uDstPtr) << GS_BITBLTBUF_DST_SHIFT) | (static_cast<uint64>(GS_TRANSFER_ROW_WIDTH) << GS_BITBLTBUF_DST_WIDTH_SHIFT));
        dmaGifTex.Add64(GS_REG_BITBLTBUF);
        dmaGifTex.Add64(0);
        dmaGifTex.Add64(GS_REG_TRXPOS);
        dmaGifTex.Add64((static_cast<uint64>(uHeight) << GS_TRANSFER_ROW_COUNT_SHIFT) | GS_TRANSFER_ROW_PIXELS);
        dmaGifTex.Add64(GS_REG_TRXREG);
        dmaGifTex.Add64(GS_TRXDIR_TO_LOCAL);
        dmaGifTex.Add64(GS_REG_TRXDIR);
        dmaGifTex.Add64(static_cast<uint64>(uQSize) | GIF_TAG_IMAGE);
        dmaGifTex.Add64(0);
        dmaGifTex.EndPacket();
        dmaGifTex.AddRefPacket(pSrc, uQSize, 0);
        uDstPtr += uQSize * 4 / MAGIC_MEM_BLOCK_QUADS;
        pSrc += MAGIC_MEM_MAX_UPLOAD_QUADS * sizeof(uint128);
    }
    dmaGifTex.BeginEndPacket(0);
    dmaGifTex.Add64(GIF_TAG_NREG_ONE | GIF_TAG_EOP | GS_TEXFLUSH_WRITES);
    dmaGifTex.Add64(GIF_REG_AD);
    dmaGifTex.Add64(0);
    dmaGifTex.Add64(GS_REG_TEXFLUSH);
    dmaGifTex.EndPacket();
    dmaGifTex.Execute();
    dmaGifTex.Wait();
}

// 0x0028b220: CMagicMemSave::Download (244 bytes)
void CMagicMemSave::Download(void *pPointerDest, uint32 uSizeIn1024Bytes, uint32 uGSPtr) {
    if (!pPointerDest) {
        pPointerDest = m_pPtr;
    }
    uint32 base_addr = reinterpret_cast<uint32>(pPointerDest);
    while (*reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) & DMA_CHCR_STR) {
    }
    if (*reinterpret_cast<volatile uint32 *>(DMA_STAT) & DMA_STAT_VIF1_MASK) {
        *reinterpret_cast<volatile uint32 *>(DMA_STAT) = DMA_STAT_VIF1_MASK | DMA_STAT_VIF1;
    } else {
        *reinterpret_cast<volatile uint32 *>(DMA_STAT) = DMA_STAT_VIF1;
    }
    if (uSizeIn1024Bytes) {
        m_uSizeIn1024Bytes = uSizeIn1024Bytes;
    }
    while (m_uSizeIn1024Bytes) {
        uint32 uQSize = m_uSizeIn1024Bytes * MAGIC_MEM_BLOCK_QUADS;
        if (uQSize > MAGIC_MEM_MAX_QUADS) {
            uQSize = MAGIC_MEM_MAX_QUADS;
        }
        Fetch(base_addr, uGSPtr, uQSize);
        m_uSizeIn1024Bytes -= uQSize / MAGIC_MEM_BLOCK_QUADS;
        base_addr += uQSize * 16;
        uGSPtr += uQSize * 4 / MAGIC_MEM_BLOCK_QUADS;
    }
}

// 0x0028b314: CMagicMemSave::Fetch (664 bytes)
void CMagicMemSave::Fetch(uint32 base_addr, uint32 uGSSrc, uint32 uQuadSize) {
    SGsReadbackPacket packet;
    uint32 prev_imr;
    uint32 prev_chcr;
    static uint32 enable_path3[4] = { VIF_MSKPATH3, 0, 0, 0 };
    uint32 lRowPixels = GS_TRANSFER_ROW_PIXELS;
    uint32 lRows = uQuadSize * sizeof(uint128) / (lRowPixels * sizeof(uint32));
    packet.uVifNop = VIF_NOP;
    packet.uVifMaskPath3 = VIF_MSKPATH3 | VIF_MSKPATH3_MASK_PATH3;
    packet.uVifFlushA = VIF_FLUSHA;
    packet.uVifDirect = VIFCODE_DIRECT | GS_TRANSFER_DIRECT_QUADS;
    packet.uGifTagLo = GIF_TAG_NREG_ONE | GIF_TAG_EOP | GS_TRANSFER_WRITES;
    packet.uGifTagHi = GIF_REG_AD;
    packet.uBitBltBuf = static_cast<uint64>(uGSSrc) | (static_cast<uint64>(lRowPixels / GS_BUFFER_WIDTH_UNIT) << GS_TRANSFER_ROW_WIDTH_SHIFT);
    packet.uRegBitBltBuf = GS_REG_BITBLTBUF;
    packet.uTrxPos = 0;
    packet.uRegTrxPos = GS_REG_TRXPOS;
    packet.uTrxReg = (static_cast<uint64>(lRows) << GS_TRANSFER_ROW_COUNT_SHIFT) | lRowPixels;
    packet.uRegTrxReg = GS_REG_TRXREG;
    packet.uFinish = 0;
    packet.uRegFinish = GS_REG_FINISH;
    packet.uTrxDir = GS_TRXDIR_TO_HOST;
    packet.uRegTrxDir = GS_REG_TRXDIR;
    prev_imr = sceGsPutIMR(sceGsGetIMR() | GS_IMR_VIF1);
    prev_chcr = *reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR);
    *reinterpret_cast<volatile uint64 *>(GS_CSR) = GS_CSR_FINISH;
    FlushCache(0);
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_QWC) = GS_TRANSFER_PACKET_QUADS;
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_MADR) = reinterpret_cast<uint32>(&packet) & DMA_TAG_ADDRESS_MASK;
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) = DMA_CHCR_DIR | DMA_CHCR_STR;
    ZSyncMemory();
    while (*reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) & DMA_CHCR_STR) {
    }
    while (!(*reinterpret_cast<volatile uint64 *>(GS_CSR) & GS_CSR_FINISH)) {
    }
    while (*reinterpret_cast<volatile uint32 *>(VIF1_STATUS) & VIF1_STATUS_BUSY) {
    }
    *reinterpret_cast<volatile uint32 *>(VIF1_STATUS) = VIF1_STATUS_RESET;
    *reinterpret_cast<volatile uint64 *>(GS_BUSDIR) = GS_BUSDIR_TO_GS;
    FlushCache(0);
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_QWC) = uQuadSize;
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_MADR) = base_addr & DMA_TAG_ADDRESS_MASK;
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) = DMA_CHCR_STR;
    ZSyncMemory();
    while (*reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) & DMA_CHCR_STR) {
    }
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) = prev_chcr;
    ZSyncMemory();
    while (*reinterpret_cast<volatile uint32 *>(VIF1_STATUS) & VIF1_STATUS_BUSY) {
    }
    *reinterpret_cast<volatile uint32 *>(VIF1_STATUS) = 0;
    *reinterpret_cast<volatile uint64 *>(GS_BUSDIR) = 0;
    sceGsPutIMR(prev_imr);
    *reinterpret_cast<volatile uint128 *>(VIF1_FIFO) = *reinterpret_cast<uint128 *>(enable_path3);
}

