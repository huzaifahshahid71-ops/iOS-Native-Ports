#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_RENDERSTATICSHADOWSAMPLING_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_RENDERSTATICSHADOWSAMPLING_H

#include "openblood/engine_types.h"

class ZGeomDrawEntry;
struct ZROOM;

// Sample blocks are laid out around their bounding box: the box limits come
// first, then the grid dimensions and the cell offset table that indexes the
// block lists. One block describes either a single shadow sample (the flat
// array the sample count indexes) or the grid a room uses to find the samples
// around a position.
struct ZStaticShadowSampleBlock {
    V3 m_vMin;                     // 0x00
    V3 m_vMax;                     // 0x0c
    uint8 m_iGridSizeX;            // 0x18
    uint8 m_iGridSizeZ;            // 0x19
    uint8 m_Pad[2];
    uint16 m_aGridCellOffsets[1];  // 0x1c
};

typedef char check_zstaticshadowsampleblock_size[(sizeof(ZStaticShadowSampleBlock) == 0x20) ? 1 : -1];

// One shadow sample. It shares the bounding box of a grid block but its tail
// holds the offset of the sample bits inside the room's sample data, the flags
// that select how the sample is read and the alpha the sample contributes.
struct ZStaticShadowSample {
    V3 m_vMin;             // 0x00
    V3 m_vMax;             // 0x0c
    uint32 m_iDataOffset;  // 0x18
    uint8 m_Pad[2];
    uint8 m_iFlags;        // 0x1e
    uint8 m_iAlpha;        // 0x1f
};

typedef char check_zstaticshadowsample_size[(sizeof(ZStaticShadowSample) == 0x20) ? 1 : -1];

struct ZStaticShadowBitMapHeader {
    uint16 m_iWidth;       // 0x00
    uint16 m_iHeight;      // 0x02
};

typedef char check_zstaticshadowbitmapheader_size[(sizeof(ZStaticShadowBitMapHeader) == 0x4) ? 1 : -1];

// Header of ZROOM::m_StaticShadowSampleData. The block array follows it, and
// m_lGridOffset is zero for a room that stores its samples without a grid.
struct ZStaticShadowSampleData {
    uint32 m_lNrBlocks;    // 0x00
    uint32 m_lGridOffset;  // 0x04
    ZStaticShadowSampleBlock m_aBlocks[1];  // 0x08
};

void SetStaticShadowSampleHeightLimit(float fL);
bool SampleStaticShadowData(uint8 *pSampleShadowData, const float *pfPos, uint8 *pTemp, float &col, float **pfMatrix);
float GetStaticShadowSampleIntensity(void *pVoidRenderEntry, ZROOM *pRoom, const float *pfPos);
void ComputeStaticShadowMultiplier(ZGeomDrawEntry *pRenderEntryBones, uint32 &lMaxProjections);

#endif
