#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_SPHERECHECKS_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_SPHERECHECKS_H

#include "openblood/engine_types.h"

struct ZExitViewEntry;

void doSpeedCheck(void *pBVols, int32 iNumBVols, const void *pCamPlanes, ZExitViewEntry *pExits, int iNExits, void *pResults, float *m0, float *p0, const char *pRoomName);

#if defined(OPENBLOOD_TARGET_PS2)

// Scratchpad (SPR) area the sphere checks work in. The bounding volumes of one
// batch are DMA'd into one of two alternating buffers of 83 records; the
// vector unit writes its per-sphere results into the area above both.
enum ESphereCheckScratchpad {
    SPR_TRANSFER_BUFFER_0 = 0x70000000,
    SPR_TRANSFER_BUFFER_1 = 0x700014c0,
    SPR_CAMERA_PLANES = 0x70002980,
    SPR_RESULT_BUFFER = 0x70002fe0,
    SPR_TRANSFER_BUFFER_SIZE = 0x14c0
};

// Channel 9 (SPR1) of the EE DMA controller moves the bounding volumes from
// main memory into the scratchpad.
#include "engine/system/_ps2/ps2registers.h"

inline uint32 ReadSpr1Chcr() {
    return *reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR);
}

inline void WriteSpr1Chcr(uint32 uValue) {
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) = uValue;
}

inline void WriteSpr1Madr(const void *pAddress) {
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_MADR) = reinterpret_cast<uintptr>(pAddress);
}

inline void WriteSpr1Qwc(uint32 uQuadWords) {
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_QWC) = uQuadWords;
}

inline void WriteSpr1Sadr(uint32 uScratchpadAddress) {
    *reinterpret_cast<volatile uint32 *>(DMA_SPR1_SADR) = uScratchpadAddress;
}

inline uint64 *ScratchpadResults() {
    return reinterpret_cast<uint64 *>(SPR_RESULT_BUFFER);
}

extern int32 iNumExits;
extern int32 iLastNumBVols;
extern uint32 uBVolPollNumber;
extern uint32 uGlobTransPtr;
extern uint64 *pGlobCachResults;
extern uint64 uGlobBitSet;

uint64 *SpeedCheck(void *pSheres, int iNumSpheres);
void speedCheckDBuf(void *pBVols, int32 iNumBVols, uint32 uFlushNum);
void TransferCamAndExits(const void *pCamPlanes, ZExitViewEntry *pExitViewEntry, int iNExits, float *m0, float *p0);

#endif

#endif
