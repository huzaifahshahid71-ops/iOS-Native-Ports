#include "engine/drawing/renderstaticshadowsampling.h"
#include "openblood/replaceable.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"

OBM_STATIC float g_fStaticShadowSampleHeightLimit = 10000.0f;

// 0x0013f3fc: SetStaticShadowSampleHeightLimit (12 bytes)
void SetStaticShadowSampleHeightLimit(float fL) {
    g_fStaticShadowSampleHeightLimit = fL;
}

static inline float ZShadowSampleBit(uint8 *pBits, const int iW, const int iH, const int x, const int z) {
    if (x < 0 || x >= iW || z < 0 || z >= iH)
        return 0.0f;
    const int iOffset = iW * z + x;
    uint8 iBit = (pBits[iOffset / 8] >> (iOffset % 8)) & 1;
    if (iBit)
        return 1.0f;
    return 0.0f;
}

// 0x0013f408: SampleStaticShadowData (1316 bytes)
bool SampleStaticShadowData(uint8 *pSampleShadowData, const float *pfPos, uint8 *pTemp, float &col, float **pfMatrix) {
    static const float cfSampleInterval = 50.0f;
    static const float cfInvSampleInterval = 0.02f;
    ZStaticShadowSample *pBlock = reinterpret_cast<ZStaticShadowSample *>(pTemp);
    const float *pfMax = pBlock->m_vMax;
    if (pfPos[0] > pBlock->m_vMin[0] && pfPos[0] < pfMax[0]
        && pfPos[2] > pBlock->m_vMin[2] && pfPos[2] < pfMax[2]
        && pfPos[1] >= pBlock->m_vMin[1] - 10.0f && pfPos[1] <= pfMax[1] + 10.0f
        && pfPos[1] - pBlock->m_vMin[1] < g_fStaticShadowSampleHeightLimit) {
        const float fX = static_cast<float>(static_cast<int>(FCeil(pBlock->m_vMin[0] * cfInvSampleInterval))) * cfSampleInterval;
        const float fZ = static_cast<float>(static_cast<int>(FCeil(pBlock->m_vMin[2] * cfInvSampleInterval))) * cfSampleInterval;
        const int x = static_cast<int>(FFloor((pfPos[0] - fX) * cfInvSampleInterval));
        const int z = static_cast<int>(FFloor((pfPos[2] - fZ) * cfInvSampleInterval));
        const uint8 iFlags = pBlock->m_iFlags;
        const float fMaxAlpha = pBlock->m_iAlpha / 255.0f;
        const ZStaticShadowBitMapHeader *pHeader =
            reinterpret_cast<const ZStaticShadowBitMapHeader *>(pSampleShadowData + pBlock->m_iDataOffset);
        const int iW = pHeader->m_iWidth;
        const int iH = pHeader->m_iHeight;
        uint8 *pBits = reinterpret_cast<uint8 *>(const_cast<ZStaticShadowBitMapHeader *>(pHeader + 1));
        float fCol;
        if (iFlags & 8) {
            fCol = 0.0f;
            *pfMatrix = 0;
        } else {
            if (!(iFlags & 6)) {
                float delta[4];
                delta[0] = ZShadowSampleBit(pBits, iW, iH, x, z);
                delta[1] = ZShadowSampleBit(pBits, iW, iH, x + 1, z);
                delta[2] = ZShadowSampleBit(pBits, iW, iH, x, z + 1);
                delta[3] = ZShadowSampleBit(pBits, iW, iH, x + 1, z + 1);
                const float fdX = (pfPos[0] - (fX + x * cfSampleInterval)) * cfInvSampleInterval;
                const float fdZ = (pfPos[2] - (fZ + z * cfSampleInterval)) * cfInvSampleInterval;
                const float A = 1.0f - fdX;
                const float fTop = A * delta[0] + fdX * delta[1];
                const float fBottom = A * delta[2] + fdX * delta[3];
                const float B = 1.0f - fdZ;
                fCol = B * fTop + fdZ * fBottom;
            } else if (!(iFlags & 2)) {
                fCol = 1.0f;
            } else if (!(iFlags & 4)) {
                fCol = 0.0f;
            }
            if (fCol > 0.0f)
                *pfMatrix = 0;
        }
        fCol *= fMaxAlpha;
        if (col < fCol || *pfMatrix) {
            if (fCol > 1.0f)
                fCol = 1.0f;
            col = fCol;
            return true;
        }
    }
    return false;
}

// 0x0013f92c: GetStaticShadowSampleIntensity (568 bytes)
float GetStaticShadowSampleIntensity(void *pVoidRenderEntry, ZROOM *pRoom, const float *pfPos) {
    if (!pRoom)
        return 0.0f;
    ZStaticShadowSampleData *pSampleShadowData = static_cast<ZStaticShadowSampleData *>(pRoom->m_StaticShadowSampleData.m_Data);
    float col = 0.0f;
    float *pfMatrix = 0;
    if (pSampleShadowData) {
        uint32 nBoxes = pSampleShadowData->m_lNrBlocks;
        uint8 *pTemp = reinterpret_cast<uint8 *>(pSampleShadowData->m_aBlocks);
        uint32 lGridIndex = pSampleShadowData->m_lGridOffset;
        if (lGridIndex == 0) {
            for (int i = 0; i < nBoxes; i++) {
                if (SampleStaticShadowData(reinterpret_cast<uint8 *>(pSampleShadowData), pfPos, pTemp, col, &pfMatrix) && pfMatrix) {
                    ++*static_cast<uint32 *>(pVoidRenderEntry);
                }
                pTemp += sizeof(ZStaticShadowSampleBlock);
            }
        } else {
            ZStaticShadowSampleBlock *pGrid = reinterpret_cast<ZStaticShadowSampleBlock *>(reinterpret_cast<uint8 *>(pSampleShadowData) + lGridIndex);
            const float *pfGridMax = pGrid->m_vMax;
            uint8 iGridSizeX = pGrid->m_iGridSizeX;
            uint8 iGridSizeZ = pGrid->m_iGridSizeZ;
            uint8 *pGridBegin = reinterpret_cast<uint8 *>(pGrid->m_aGridCellOffsets);
            if (pGrid->m_vMin[0] < pfPos[0] && pfPos[0] < pfGridMax[0]
                && pfPos[2] > pGrid->m_vMin[2] && pfPos[2] < pfGridMax[2]
                && pGrid->m_vMin[1] - 10.0f <= pfPos[1]
                && pfPos[1] <= pfGridMax[1] + 10.0f) {
                int iGridX = static_cast<int>((pfPos[0] - pGrid->m_vMin[0]) / (pfGridMax[0] - pGrid->m_vMin[0]) * iGridSizeX);
                int iGridZ = static_cast<int>((pfPos[2] - pGrid->m_vMin[2]) / (pfGridMax[2] - pGrid->m_vMin[2]) * iGridSizeZ);
                int iOffset = iGridZ * iGridSizeX + iGridX;
                uint16 iGridCellOffset = reinterpret_cast<uint16 *>(pGridBegin)[iOffset];
                if (iGridCellOffset) {
                    uint8 *pIndexPointer = pGridBegin + iGridCellOffset;
                    while (*pIndexPointer != 0xff) {
                        if (SampleStaticShadowData(reinterpret_cast<uint8 *>(pSampleShadowData), pfPos,
                                reinterpret_cast<uint8 *>(&pSampleShadowData->m_aBlocks[*pIndexPointer++]), col, &pfMatrix)
                            && pfMatrix) {
                            ++*static_cast<uint32 *>(pVoidRenderEntry);
                        }
                    }
                }
            }
        }
    }
    return col;
}

// 0x0013fb64: ComputeStaticShadowMultiplier (196 bytes)
OBM_FN void ComputeStaticShadowMultiplier(ZGeomDrawEntry *pRenderEntryBones, uint32 &lMaxProjections) {
    ZBaseGeom *pDynamic = pRenderEntryBones->m_pBaseGeom->GetDynamicParent();
    float fMultiplier = 1.0f;
    if (pDynamic) {
        const ZMatrix &ObjectMatrix = pRenderEntryBones->m_RootMatrix;
        ZBaseGeomRoomList *pRoomList = pDynamic->GetRoomListPtr();
        ZROOM *pRoom = pRoomList && pRoomList->m_cNrRooms ? pRoomList->GetRoom(0) : g_pEngineData->m_pRoot;
        uint32 lNumProj = 0;
        float fI = GetStaticShadowSampleIntensity(&lNumProj, pRoom, ObjectMatrix.p0);
        float fShadow = 1.0f - fI;
        if (lNumProj) {
            fShadow = 1.0f;
        }
        fMultiplier = fShadow;
    }
    pRenderEntryBones->m_MulColor = fMultiplier * 255.0f;
}
