#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_PS2REGISTERS_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_PS2REGISTERS_H

// These are hardware addresses rather than object layouts, so they live
// behind named accessors instead of being spelled at each call site.
#include "openblood/engine_types.h"

enum EPs2Register {
    T0_COUNT = 0x10000000,
    T0_MODE = 0x10000010
};

inline uint32 ReadTimerCount() {
    return *reinterpret_cast<volatile uint32 *>(T0_COUNT);
}

inline void WriteTimerMode(uint32 value) {
    *reinterpret_cast<volatile uint32 *>(T0_MODE) = value;
}

inline void WriteTimerCount(uint32 value) {
    *reinterpret_cast<volatile uint32 *>(T0_COUNT) = value;
}

enum EPs2GifRegister {
    GIF_CTRL = 0x1000A020,
    GIF_MODE = 0x1000A030,
    GIF_TAG0 = 0x1000A040,
    GIF_TAG1 = 0x1000A050,
    GIF_CNT = 0x1000A090
};

enum EPs2DmaRegister {
    VIF1_STATUS = 0x10003c00,
    VIF1_FIFO = 0x10005000,
    DMA_GIF_CHCR = 0x1000A000,
    DMA_GIF_MADR = 0x1000A010,
    DMA_GIF_QWC = 0x1000A020,
    DMA_VIF0_CHCR = 0x10008000,
    DMA_VIF0_MADR = 0x10008010,
    DMA_VIF0_QWC = 0x10008020,
    DMA_VIF1_CHCR = 0x10009000,
    DMA_VIF1_MADR = 0x10009010,
    DMA_VIF1_QWC = 0x10009020,
    DMA_TO_IPU_CHCR = 0x1000b400,
    DMA_TO_IPU_MADR = 0x1000b410,
    DMA_TO_IPU_QWC = 0x1000b420,
    DMA_SPR0_CHCR = 0x1000d000,
    DMA_SPR0_MADR = 0x1000d010,
    DMA_SPR0_QWC = 0x1000d020,
    DMA_SPR0_SADR = 0x1000d080,
    DMA_SPR1_CHCR = 0x1000d400,
    DMA_SPR1_MADR = 0x1000d410,
    DMA_SPR1_QWC = 0x1000d420,
    DMA_SPR1_TADR = 0x1000d430,
    DMA_SPR1_SADR = 0x1000d480,
    GS_BGCOLOR_ADDRESS = 0x120000e0,
    GS_CSR = 0x12001000,
    GS_BUSDIR = 0x12001040,
    SPR_ADDRESS = 0x70000000
};

enum EPs2DmaChcr {
    DMA_CHCR_FROM_MEMORY = 0x1,
    DMA_CHCR_STR = 0x100,
    DMA_CHCR_STR_CHAIN = 0x104
};

enum {
    DMA_QUAD_SHIFT = 4,
    DMA_QUAD_BYTES = 1 << DMA_QUAD_SHIFT
};

inline uint32 ReadDmaVif0Chcr() {
    return *reinterpret_cast<volatile uint32 *>(DMA_VIF0_CHCR);
}

inline uint32 ReadDmaVif1Chcr() {
    return *reinterpret_cast<volatile uint32 *>(DMA_VIF1_CHCR);
}

inline uint32 ReadDmaGifChcr() {
    return *reinterpret_cast<volatile uint32 *>(DMA_GIF_CHCR);
}

inline void WriteGifCtrl(uint32 value) {
    *reinterpret_cast<volatile uint32 *>(GIF_CTRL) = value;
}

inline void WriteGifMode(uint32 value) {
    *reinterpret_cast<volatile uint32 *>(GIF_MODE) = value;
}

#if !defined(OPENBLOOD_TARGET_PS2)
// The port's count of EE cycles: real time at the EE's rate, or the virtual
// clock of a deterministic run (port/engine/system/_sdl/sysinterfacesdl.cpp).
uint32 HostCycleCount();
#endif

inline uint32 ReadCycleCount() {
#if defined(OPENBLOOD_TARGET_PS2)
    uint32 value;
    __asm__ __volatile__("mfc0 %0, $9" : "=r"(value));
    return value;
#else
    return HostCycleCount();
#endif
}

#endif
