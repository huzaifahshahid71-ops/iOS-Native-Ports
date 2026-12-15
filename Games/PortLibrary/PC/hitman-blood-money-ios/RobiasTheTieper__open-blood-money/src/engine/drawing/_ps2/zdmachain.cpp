#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/system/debugbreak.h"
#include "engine/system/_ps2/ps2registers.h"

SGifTag g_GifTagRegsAD = { GIF_TAG_NREG_ONE | GIF_TAG_EOP, GIF_REG_AD };
SGifTag g_GifTagRegsADNoEop = { GIF_TAG_NREG_ONE, GIF_REG_AD };
const void *g_pCurrentVU1ProgramEnd = 0;
const void *g_pCurrentVU1ProgramStart = 0;

extern "C" int RemoveDmacHandler(int lChannel, int lHandlerId);
extern "C" int RemoveIntcHandler(int lCause, int lHandlerId);
extern "C" int AddDmacHandler2(int lChannel, IRQTAGINTERRUPT Func, int lArg, void *pArgs);
extern "C" int AddIntcHandler2(int lCause, IRQTAGINTERRUPT Func, int lArg, void *pArgs);
extern "C" void FlushCache(int lMode);
extern "C" void iFlushCache(int lMode);

// Set while a loader sequence owns the VIF1 channel; the chain then flushes
// through the interrupt-safe cache service.
extern bool g_interrupt;

int32 g_lVif0IRQVifId = -1;
int32 g_lVif1IRQVifId = -1;
int32 g_lVif0IRQTagId = -1;
int32 g_lVif1IRQTagId = -1;
int32 g_lGifIRQTagId = -1;

enum { HANDLER_NONE = -1 };
enum { DMAC_CHANNEL_VIF0 = 0,
    DMAC_CHANNEL_VIF1 = 1,
    DMAC_CHANNEL_GIF = 2 };
enum { INTC_CAUSE_VIF0 = 4,
    INTC_CAUSE_VIF1 = 1 };
// The interrupt line each VIF channel is registered on. The original removes
// the VIF1 handler by a different number than it registers it with.
enum { INTC_LINE_VIF0 = 4,
    INTC_LINE_VIF1 = 5 };

static inline void RemoveGifIRQTagHandler(IRQTAGINTERRUPT Func) {
    if (Func) {
        if (g_lGifIRQTagId != HANDLER_NONE) {
            if (RemoveDmacHandler(DMAC_CHANNEL_GIF, g_lGifIRQTagId) == HANDLER_NONE) {
                ZDebugBreak();
            }
            g_lGifIRQTagId = HANDLER_NONE;
        }
    }
}

// 0x00285dc4: ZGifTag::SetRegs (64 bytes)
void ZGifTag::SetRegs(unsigned long llValue) {
    uint32 lNrRegs = m_lGifTag[1] & NREG_MASK;
    m_llRegs |= llValue << (lNrRegs >> NREG_TO_REG_BIT_SHIFT);
    m_lGifTag[1] = (m_lGifTag[1] & ~NREG_MASK) | (lNrRegs + NREG_ONE);
}

// 0x00285e04: ZDMAChain::Add128 (20 bytes)
void ZDMAChain::Add128(uint128 lValue) {
    *reinterpret_cast<uint128 *>(m_pCurrent) = lValue;
    m_pCurrent += DMA_QUAD_BYTES;
}

// 0x00285e18: ZDMAChain::ZDMAChain (148 bytes)
ZDMAChain::ZDMAChain(uint32 lqSize, bool bAlloc) {
    if (bAlloc) {
        m_pOddStart = new unsigned char[(lqSize + DMA_BUFFER_PADDING_QUADS) << DMA_QUAD_SHIFT];
        m_pStart = reinterpret_cast<unsigned char *>((reinterpret_cast<uint32>(m_pOddStart) + DMA_QUAD_BYTES - 1) & ~(DMA_QUAD_BYTES - 1));
    } else {
        m_pOddStart = 0;
        m_pStart = 0;
    }
    m_lqSize = lqSize;
    m_pEnd = m_pStart + lqSize * DMA_QUAD_BYTES;
    m_pCurrent = m_pStart;
    m_pPacketBaseStack[0] = 0;
    m_lPacketBaseCount = 0;
    m_IRQTagInterrupt = 0;
}

// 0x00285eac: ZDMAChain::ZDMAChain (56 bytes)
ZDMAChain::ZDMAChain(void *pStart, uint32 lqSize) {
    m_pOddStart = 0;
    m_pStart = static_cast<unsigned char *>(pStart);
    m_lqSize = lqSize;
    m_IRQTagInterrupt = 0;
    Reset();
}

// 0x00285ee4: ZDMAChain::~ZDMAChain (52 bytes)
ZDMAChain::~ZDMAChain() {
    if (m_pOddStart) {
        delete m_pOddStart;
    }
}

// 0x00285f18: ZDMAChain::~ZDMAChain (52 bytes)

// 0x00285f4c: ZDMAChain::~ZDMAChain (68 bytes)

// 0x00285f90: ZDMAChain::SetIRQTagInterrupt (12 bytes)
void ZDMAChain::SetIRQTagInterrupt(IRQTAGINTERRUPT Func, void *pArgs) {
    m_IRQTagInterrupt = Func;
    m_pIRQTagInterruptArgs = pArgs;
}

// 0x00285f9c: ZDMAChain::AddMicroProgram (124 bytes)
void ZDMAChain::AddMicroProgram(const void *pProgramStart, const void *pProgramEnd, uint32 lDest) {
    uint32 lLength128 = (reinterpret_cast<uintptr>(pProgramEnd) - reinterpret_cast<uintptr>(pProgramStart) + DMA_QUAD_BYTES - 1) >> DMA_QUAD_SHIFT;
    if (lLength128 >= MICRO_PROGRAM_MAX_QUADS + 1) {
        ZDebugBreak();
    }
    uint32 lNrBlocks = (lLength128 + MICRO_PROGRAM_BLOCK_QUADS - 1) / MICRO_PROGRAM_BLOCK_QUADS;
    if (lNrBlocks == 0) {
        return;
    }
    const uint64 *pSource = static_cast<const uint64 *>(pProgramStart);
    uint32 i;
    for (i = 0; i != lNrBlocks; i++) {
        AddMicroProgramTag(DMATAG_REF | MICRO_PROGRAM_BLOCK_QUADS, pSource, static_cast<uint64>(lDest | VIFCODE_MPG) << 32);
        pSource += MICRO_PROGRAM_BLOCK_SIZE / sizeof(*pSource);
        lDest += MICRO_PROGRAM_BLOCK_ADDRESS_STEP;
    }
}

// 0x00286018: ZGifChain::ZGifChain (56 bytes)
ZGifChain::ZGifChain(uint32 lqSize, bool bAlloc) : ZDMAChain(lqSize, bAlloc) {
    m_pGifTagBase = 0;
}

// 0x00286050: ZGifChain::ZGifChain (56 bytes)

// 0x00286088: ZGifChain::ZGifChain (52 bytes)
ZGifChain::ZGifChain(void *pStart, uint32 bAlloc) : ZDMAChain(pStart, bAlloc) {
    m_pGifTagBase = 0;
}

// 0x002860bc: ZGifChain::~ZGifChain (56 bytes)
ZGifChain::~ZGifChain() {
    RemoveIRQTagInterrupt();
}

// 0x002860f4: ZGifChain::~ZGifChain (56 bytes)

// 0x0028612c: ZGifChain::~ZGifChain (60 bytes)

// 0x00286168: ZGifChain::RemoveIRQTagInterrupt (88 bytes)
void ZGifChain::RemoveIRQTagInterrupt() {
    RemoveGifIRQTagHandler(m_IRQTagInterrupt);
}

// 0x002861c0: ZGifChain::Execute (256 bytes)
void ZGifChain::Execute() {
    *reinterpret_cast<volatile uint32 *>(DMA_GIF_QWC) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_GIF_TADR) = reinterpret_cast<uint32>(m_pStart) & DMA_TAG_ADDRESS_MASK;
    if (m_IRQTagInterrupt) {
        RemoveIRQTagInterrupt();
        if (m_IRQTagInterrupt) {
            g_lGifIRQTagId = AddDmacHandler2(DMAC_CHANNEL_GIF, m_IRQTagInterrupt, 0, m_pIRQTagInterruptArgs);
        }
        uint32 lMask = 1 << DMAC_CHANNEL_GIF;
        uint32 lMaskBit = lMask << DMA_STAT_MASK_SHIFT;
        uint32 lStatus = *reinterpret_cast<volatile uint32 *>(DMA_STAT);
        // A handler is installed, so the channel interrupt has to be enabled;
        // the same write acknowledges a transfer that is already pending.
        if (lStatus & lMaskBit) {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMask;
        } else {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMaskBit | lMask;
        }
        FlushCache(0);
        *reinterpret_cast<volatile uint32 *>(DMA_GIF_CHCR) = DMA_CHCR_START_GIF | DMA_CHCR_TRANSFER_IRQ;
    } else {
        uint32 lMask = 1 << DMAC_CHANNEL_GIF;
        uint32 lMaskBit = lMask << DMA_STAT_MASK_SHIFT;
        uint32 lStatus = *reinterpret_cast<volatile uint32 *>(DMA_STAT);
        // Without a handler the interrupt enable state is left as it is; the
        // write only acknowledges a pending transfer.
        if (lStatus & lMaskBit) {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMaskBit | lMask;
        } else {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMask;
        }
        FlushCache(0);
        *reinterpret_cast<volatile uint32 *>(DMA_GIF_CHCR) = DMA_CHCR_START_GIF;
    }
}

// 0x002862c0: ZGifChain::Wait (40 bytes)
void ZGifChain::Wait() {
    while (ReadDmaGifChcr() & DMA_CHCR_STR) {
    }
}

// 0x002862e8: ZGifChain128::ZGifChain128 (108 bytes)
ZGifChain128::ZGifChain128() : ZGifChain(GIF_CHAIN_LOCAL_QUADS, false) {
    unsigned char *pStart = reinterpret_cast<unsigned char *>((reinterpret_cast<uint32>(m_Buffer) + DMA_QUAD_BYTES - 1) & ~(DMA_QUAD_BYTES - 1));
    m_pEnd = pStart + m_lqSize * DMA_QUAD_BYTES;
    m_pOddStart = m_Buffer;
    m_pCurrent = pStart;
    m_pStart = pStart;
    m_lPacketBaseCount = 0;
    m_pPacketBaseStack[0] = 0;
}

// 0x00286354: ZGifChain128::~ZGifChain128 (40 bytes)
ZGifChain128::~ZGifChain128() {
    m_pOddStart = 0;
}

// 0x0028637c: ZGifChain128::~ZGifChain128 (56 bytes)

// 0x002863b4: ZVifChain::ZVifChain (60 bytes)
ZVifChain::ZVifChain(uint32 lqSize, bool bAlloc) : ZDMAChain(lqSize, bAlloc) {
    m_pVifTagBase = 0;
    m_IRQVifInterrupt = 0;
}

// 0x002863f0: ZVifChain::ZVifChain (56 bytes)
ZVifChain::ZVifChain(void *pStart, uint32 lqSize) : ZDMAChain(pStart, lqSize) {
    m_pVifTagBase = 0;
    m_IRQVifInterrupt = 0;
}

// 0x00286428: ZVifChain::~ZVifChain (120 bytes)
ZVifChain::~ZVifChain() {
    RemoveGifIRQTagHandler(m_IRQTagInterrupt);
}

// 0x002864a0: ZVifChain::~ZVifChain (120 bytes)

// 0x00286518: ZVifChain::~ZVifChain (124 bytes)

// 0x00286594: ZVifChain::SetIRQVifInterrupt (12 bytes)
void ZVifChain::SetIRQVifInterrupt(IRQTAGINTERRUPT Func, void *pArgs) {
    m_IRQVifInterrupt = Func;
    m_pIRQVifInterruptArgs = pArgs;
}

// 0x002865a0: ZVifChain0::ZVifChain0 (52 bytes)
ZVifChain0::ZVifChain0(uint32 lqSize, bool bAlloc) : ZVifChain(lqSize, bAlloc) {
}

// 0x002865d4: ZVifChain0::ZVifChain0 (48 bytes)
ZVifChain0::ZVifChain0(void *pStart, uint32 lqSize) : ZVifChain(pStart, lqSize) {
}

// 0x00286604: ZVifChain0::~ZVifChain0 (64 bytes)
ZVifChain0::~ZVifChain0() {
    RemoveIRQTagInterrupt();
    RemoveIRQVifInterrupt();
}

// 0x00286644: ZVifChain0::~ZVifChain0 (68 bytes)

// 0x00286688: ZVifChain0::RemoveIRQVifInterrupt (88 bytes)
void ZVifChain0::RemoveIRQVifInterrupt() {
    if (m_IRQVifInterrupt) {
        if (g_lVif0IRQVifId != HANDLER_NONE) {
            if (RemoveIntcHandler(INTC_CAUSE_VIF0, g_lVif0IRQVifId) == HANDLER_NONE) {
                ZDebugBreak();
            }
            g_lVif0IRQVifId = HANDLER_NONE;
        }
    }
}

// 0x002866e0: ZVifChain0::RemoveIRQTagInterrupt (88 bytes)
void ZVifChain0::RemoveIRQTagInterrupt() {
    if (m_IRQTagInterrupt) {
        if (g_lVif0IRQTagId != HANDLER_NONE) {
            if (RemoveDmacHandler(DMAC_CHANNEL_VIF0, g_lVif0IRQTagId) == HANDLER_NONE) {
                ZDebugBreak();
            }
            g_lVif0IRQTagId = HANDLER_NONE;
        }
    }
}

// 0x00286738: ZVifChain0::Execute (348 bytes)
void ZVifChain0::Execute() {
    *reinterpret_cast<volatile uint32 *>(DMA_VIF0_QWC) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_VIF0_TADR) = reinterpret_cast<uint32>(m_pStart) & DMA_TAG_ADDRESS_MASK;
    if (m_IRQVifInterrupt) {
        RemoveIRQVifInterrupt();
        g_lVif0IRQVifId = AddIntcHandler2(INTC_LINE_VIF0, m_IRQVifInterrupt, 0, m_pIRQVifInterruptArgs);
    }
    if (m_IRQTagInterrupt) {
        RemoveIRQTagInterrupt();
        g_lVif0IRQTagId = AddDmacHandler2(DMAC_CHANNEL_VIF0, m_IRQTagInterrupt, 0, m_pIRQTagInterruptArgs);
        uint32 lMask = 1 << DMAC_CHANNEL_VIF0;
        uint32 lMaskBit = lMask << DMA_STAT_MASK_SHIFT;
        uint32 lStatus = *reinterpret_cast<volatile uint32 *>(DMA_STAT);
        // A handler is installed, so the channel interrupt has to be enabled;
        // the same write acknowledges a transfer that is already pending.
        if (lStatus & lMaskBit) {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMask;
        } else {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMaskBit | lMask;
        }
        if ((reinterpret_cast<uint32>(m_pStart) & DMA_CHAIN_UNCACHED_SEGMENT) == 0) {
            FlushCache(0);
        }
        *reinterpret_cast<volatile uint32 *>(DMA_VIF0_CHCR) = DMA_CHCR_START_VIF0 | DMA_CHCR_TRANSFER_IRQ;
    } else {
        uint32 lMask = 1 << DMAC_CHANNEL_VIF0;
        uint32 lMaskBit = lMask << DMA_STAT_MASK_SHIFT;
        uint32 lStatus = *reinterpret_cast<volatile uint32 *>(DMA_STAT);
        // Without a handler the interrupt enable state is left as it is; the
        // write only acknowledges a pending transfer.
        if (lStatus & lMaskBit) {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMaskBit | lMask;
        } else {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMask;
        }
        if ((reinterpret_cast<uint32>(m_pStart) & DMA_CHAIN_UNCACHED_SEGMENT) == 0) {
            FlushCache(0);
        }
        *reinterpret_cast<volatile uint32 *>(DMA_VIF0_CHCR) = DMA_CHCR_START_VIF0;
    }
}

// 0x00286894: ZVifChain0::Wait (40 bytes)
void ZVifChain0::Wait() {
    while (ReadDmaVif0Chcr() & DMA_CHCR_STR) {
    }
}

// 0x002868bc: ZVifChain1::ZVifChain1 (56 bytes)
ZVifChain1::ZVifChain1(uint32 lqSize, bool bAlloc) : ZVifChain(lqSize, bAlloc) {
    m_pGifTagBase = 0;
}

// 0x002868f4: ZVifChain1::ZVifChain1 (52 bytes)
ZVifChain1::ZVifChain1(void *pStart, uint32 lqSize) : ZVifChain(pStart, lqSize) {
    m_pGifTagBase = 0;
}

// 0x00286928: ZVifChain1::~ZVifChain1 (64 bytes)
ZVifChain1::~ZVifChain1() {
    RemoveIRQTagInterrupt();
    RemoveIRQVifInterrupt();
}

// 0x00286968: ZVifChain1::~ZVifChain1 (68 bytes)

// 0x002869ac: ZVifChain1::RemoveIRQVifInterrupt (84 bytes)
void ZVifChain1::RemoveIRQVifInterrupt() {
    if (m_IRQVifInterrupt) {
        if (g_lVif1IRQVifId != HANDLER_NONE) {
            if (RemoveIntcHandler(INTC_CAUSE_VIF1, g_lVif1IRQVifId) == HANDLER_NONE) {
                ZDebugBreak();
            }
            g_lVif1IRQTagId = HANDLER_NONE;
        }
    }
}

// 0x00286a00: ZVifChain1::RemoveIRQTagInterrupt (88 bytes)
void ZVifChain1::RemoveIRQTagInterrupt() {
    if (m_IRQTagInterrupt) {
        if (g_lVif1IRQTagId != HANDLER_NONE) {
            if (RemoveDmacHandler(DMAC_CHANNEL_VIF1, g_lVif1IRQTagId) == HANDLER_NONE) {
                ZDebugBreak();
            }
            g_lVif1IRQTagId = HANDLER_NONE;
        }
    }
}

// 0x00286a58: ZVifChain1::Execute (380 bytes)
void ZVifChain1::Execute() {
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_QWC) = 0;
    *reinterpret_cast<volatile uint32 *>(DMA_VIF1_TADR) = reinterpret_cast<uint32>(m_pStart) & DMA_TAG_ADDRESS_MASK;
    if (m_IRQVifInterrupt) {
        RemoveIRQVifInterrupt();
        g_lVif1IRQVifId = AddIntcHandler2(INTC_LINE_VIF1, m_IRQVifInterrupt, 0, m_pIRQVifInterruptArgs);
    }
    if (m_IRQTagInterrupt) {
        RemoveIRQTagInterrupt();
        g_lVif1IRQTagId = AddDmacHandler2(DMAC_CHANNEL_VIF1, m_IRQTagInterrupt, 0, m_pIRQTagInterruptArgs);
        uint32 lMask = 1 << DMAC_CHANNEL_VIF1;
        uint32 lMaskBit = lMask << DMA_STAT_MASK_SHIFT;
        uint32 lStatus = *reinterpret_cast<volatile uint32 *>(DMA_STAT);
        // A handler is installed, so the channel interrupt has to be enabled;
        // the same write acknowledges a transfer that is already pending.
        if (lStatus & lMaskBit) {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMask;
        } else {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMaskBit | lMask;
        }
        if ((reinterpret_cast<uint32>(m_pStart) & DMA_CHAIN_UNCACHED_SEGMENT) == 0) {
            FlushCache(0);
        }
        *reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) = DMA_CHCR_START_VIF1 | DMA_CHCR_TRANSFER_IRQ;
    } else {
        uint32 lMask = 1 << DMAC_CHANNEL_VIF1;
        uint32 lMaskBit = lMask << DMA_STAT_MASK_SHIFT;
        uint32 lStatus = *reinterpret_cast<volatile uint32 *>(DMA_STAT);
        // Without a handler the interrupt enable state is left as it is; the
        // write only acknowledges a pending transfer.
        if (lStatus & lMaskBit) {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMaskBit | lMask;
        } else {
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = lMask;
        }
        if ((reinterpret_cast<uint32>(m_pStart) & DMA_CHAIN_UNCACHED_SEGMENT) == 0) {
            if (g_interrupt) {
                iFlushCache(0);
            } else {
                FlushCache(0);
            }
        }
        *reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR) = DMA_CHCR_START_VIF1;
    }
}

// 0x00286bd4: ZVifChain1::Wait (40 bytes)
void ZVifChain1::Wait() {
    while (ReadDmaVif1Chcr() & DMA_CHCR_STR) {
    }
}

// 0x00286bfc: ZVifChain1::AddMicroProgram (84 bytes)
void ZVifChain1::AddMicroProgram(const void *pProgramStart, const void *pProgramEnd, uint32 lDest) {
    g_pCurrentVU1ProgramStart = pProgramStart;
    g_pCurrentVU1ProgramEnd = pProgramEnd;
    ZDMAChain::AddMicroProgram(pProgramStart, pProgramEnd, lDest);
    Add32(DMATAG_REF);
    Add32(0);
    Add64(VIFCODE_FLUSH);
}

