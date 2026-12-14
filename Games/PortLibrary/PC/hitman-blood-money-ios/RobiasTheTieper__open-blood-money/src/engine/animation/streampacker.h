#ifndef OPENBLOOD_INCLUDE_ENGINE_ANIMATION_STREAMPACKER_H
#define OPENBLOOD_INCLUDE_ENGINE_ANIMATION_STREAMPACKER_H

#include "openblood/engine_types.h"
#include "engine/system/scratchpad.h"

namespace StreamPacker {

#if defined(OPENBLOOD_TARGET_PS2)
enum EStreamPackerScratchpad {
    SPR_SAMPLE_SINK = 0x70002fd0
};
#else
unsigned char *const SPR_SAMPLE_SINK = g_Scratchpad + 0x2fd0;
#endif

struct BlockCache {
    int16 m_Block;                                // 0x0
    int16 m_Size;                                 // 0x2
    uint16 *m_Ids;                                // 0x4
    uint8 *m_Lps;                                 // 0x8
    float *m_Data;                                // 0xc
};

struct DepackInfo2 {
    int8 floats;
    int8 quats;
};

uint16 *GetVectorIds(uint8 *data8, int &size);
void DePackBlock(uint8 *data8, int samples, int block, BlockCache *entry);
void DePackBlockVector(BlockCache *entry, int samples, float frame, int16 *pId2Pos, float *pSamples, int bailAt);
int32 GetBlock(int samples, float frame);
void DePackVector(uint8 *data8, int samples, float frame2, int16 *pId2Pos, float *pSamples, int bailAt);

}

#endif
