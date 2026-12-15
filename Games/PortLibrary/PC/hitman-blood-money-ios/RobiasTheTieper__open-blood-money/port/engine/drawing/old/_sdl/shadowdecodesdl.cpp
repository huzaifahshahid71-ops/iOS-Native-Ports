#include "engine/drawing/old/_sdl/shadowdecodesdl.h"
#include "engine/drawing/old/_sdl/primhandlesdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "openblood/crt.h"

enum EShadowVifCommand {
    SHADOWVIF_NOP = 0x00,
    SHADOWVIF_STMOD = 0x05,
    SHADOWVIF_MSCAL = 0x14,
    SHADOWVIF_STROW = 0x30,
    SHADOWVIF_UNPACK = 0x60,
    SHADOWVIF_UNPACK_MASKED = 0x10,
    SHADOWVIF_COMMAND_BITS = 0x7f
};

enum EShadowVifFormat {
    SHADOWVIF_S_8 = 0x62,
    SHADOWVIF_V2_32 = 0x64,
    SHADOWVIF_V3_16 = 0x69,
    SHADOWVIF_V4_8 = 0x6e
};

enum EShadowVuAddress {
    SHADOWVU_HEADER = 0x000,
    SHADOWVU_VERTICES = 0x002,
    SHADOWVU_INDICES = 0x082
};

enum EShadowBatchResult {
    SHADOWBATCH_READY = 0,
    SHADOWBATCH_END = 1,
    SHADOWBATCH_INVALID = 2
};

static const uint32 SHADOWVIF_ADDRESS_BITS = 0x3ff;
static const uint32 SHADOWVIF_ROW_BYTES = 16;
static const uint32 SHADOWVIF_POSITION_BYTES = 6;
static const uint32 SHADOWVIF_INDICES_PER_QUAD = 4;
static const uint32 SHADOWVIF_MAX_ELEMS = 256;
static const uint8 SHADOWDECODE_INDEX_BITS = 0x7f;
static const uint8 SHADOWDECODE_NO_KICK = 0x80;

struct SShadowBatch {
    int32 lRow[3];
    float fScale;
    uint32 lNrIndices;
    uint32 lNrVertices;
    uint32 lNrIntensities;
    uint32 lIndexBytes;
    const uint8 *pIntensities;
    const uint8 *pPositions;
    const uint8 *pIndices;
};

struct SShadowStream {
    const uint8 *pData;
    uint32 lSize;
    uint32 lOffset;
};

static uint32 ReadWord(const uint8 *pData)
{
    uint32 lWord;
    memcpy(&lWord, pData, sizeof(lWord));
    return lWord;
}

static int32 ReadHalf(const uint8 *pData)
{
    int16 lHalf;
    memcpy(&lHalf, pData, sizeof(lHalf));
    return lHalf;
}

static uint32 UnpackBytes(uint32 lCommand, uint32 lElems)
{
    uint32 lComponents = ((lCommand >> 2) & 3) + 1;
    uint32 lWidth = lCommand & 3;
    uint32 lBytes = lWidth == 3 ? 2 * lElems : lComponents * (4 >> lWidth) * lElems;
    return (lBytes + 3) & ~3u;
}

static bool BatchValid(const SShadowBatch *pBatch, bool bRow)
{
    if (!bRow || !pBatch->pPositions || !pBatch->pIntensities || !pBatch->pIndices)
        return false;
    if (pBatch->lNrVertices != pBatch->lNrIntensities || pBatch->lNrVertices > SHADOWDECODE_INDEX_BITS + 1u)
        return false;
    if (pBatch->lNrIndices > pBatch->lIndexBytes)
        return false;
    for (uint32 i = 0; i != pBatch->lNrIndices; i++) {
        if ((pBatch->pIndices[i] & SHADOWDECODE_INDEX_BITS) >= pBatch->lNrVertices)
            return false;
    }
    return true;
}

static uint32 NextBatch(SShadowStream *pStream, SShadowBatch *pBatch)
{
    memset(pBatch, 0, sizeof(*pBatch));
    bool bRow = false;
    while (pStream->lOffset + 4 <= pStream->lSize) {
        uint32 lCode = ReadWord(pStream->pData + pStream->lOffset);
        pStream->lOffset += 4;
        uint32 lCommand = (lCode >> 24) & SHADOWVIF_COMMAND_BITS;
        uint32 lAddress = lCode & SHADOWVIF_ADDRESS_BITS;
        if (lCommand == SHADOWVIF_NOP || lCommand == SHADOWVIF_STMOD)
            continue;
        if (lCommand == SHADOWVIF_MSCAL)
            return BatchValid(pBatch, bRow) ? SHADOWBATCH_READY : SHADOWBATCH_INVALID;
        if (lCommand == SHADOWVIF_STROW) {
            if (pStream->lOffset + SHADOWVIF_ROW_BYTES > pStream->lSize)
                return SHADOWBATCH_INVALID;
            for (uint32 i = 0; i != 3; i++)
                pBatch->lRow[i] = static_cast<int32>(ReadWord(pStream->pData + pStream->lOffset + i * 4));
            pStream->lOffset += SHADOWVIF_ROW_BYTES;
            bRow = true;
            continue;
        }
        if ((lCommand & SHADOWVIF_UNPACK) != SHADOWVIF_UNPACK)
            return SHADOWBATCH_INVALID;
        uint32 lElems = (lCode >> 16) & 0xff;
        if (!lElems)
            lElems = SHADOWVIF_MAX_ELEMS;
        uint32 lBytes = UnpackBytes(lCommand, lElems);
        if (pStream->lOffset + lBytes > pStream->lSize)
            return SHADOWBATCH_INVALID;
        const uint8 *pPayload = pStream->pData + pStream->lOffset;
        pStream->lOffset += lBytes;
        uint32 lFormat = lCommand & ~static_cast<uint32>(SHADOWVIF_UNPACK_MASKED);
        if (lFormat == SHADOWVIF_V2_32 && lAddress == SHADOWVU_HEADER) {
            pBatch->lNrIndices = ReadWord(pPayload);
            memcpy(&pBatch->fScale, pPayload + 4, sizeof(pBatch->fScale));
        } else if (lFormat == SHADOWVIF_S_8 && lAddress == SHADOWVU_VERTICES) {
            pBatch->pIntensities = pPayload;
            pBatch->lNrIntensities = lElems;
        } else if (lFormat == SHADOWVIF_V3_16 && lAddress == SHADOWVU_VERTICES) {
            pBatch->pPositions = pPayload;
            pBatch->lNrVertices = lElems;
        } else if (lFormat == SHADOWVIF_V4_8 && lAddress == SHADOWVU_INDICES) {
            pBatch->pIndices = pPayload;
            pBatch->lIndexBytes = lElems * SHADOWVIF_INDICES_PER_QUAD;
        }
    }
    return SHADOWBATCH_END;
}

static bool OpenStream(const SPrimShadowMesh *pShadow, SShadowStream *pStream)
{
    pStream->pData = static_cast<const uint8 *>(PrimHandleData(pShadow->uVifStreamPrim));
    pStream->lSize = pShadow->iSizeOfVifStream > 0 ? static_cast<uint32>(pShadow->iSizeOfVifStream) : 0;
    pStream->lOffset = 0;
    return pStream->pData && pStream->lSize;
}

static uint32 BatchTriangles(const SShadowBatch *pBatch)
{
    uint32 lTriangles = 0;
    for (uint32 k = 2; k < pBatch->lNrIndices; k++) {
        if (!(pBatch->pIndices[k] & SHADOWDECODE_NO_KICK))
            lTriangles++;
    }
    return lTriangles;
}

const SPrimShadowMesh *ShadowDecodeRecord(uint32 lPrim)
{
    const SPrims *pPrim = static_cast<const SPrims *>(PrimHandleData(lPrim));
    if (!pPrim || pPrim->lType != SHADOWDECODE_PRIM_TYPE)
        return 0;
    return static_cast<const SPrimShadowMesh *>(static_cast<const void *>(pPrim));
}

bool ShadowDecodeQuery(const SPrimShadowMesh *pShadow, SShadowDecodeSizes *pSizes)
{
    pSizes->lNrVertices = 0;
    pSizes->lNrIndices = 0;
    SShadowStream Stream;
    if (!OpenStream(pShadow, &Stream))
        return false;
    SShadowBatch Batch;
    uint32 lResult;
    while ((lResult = NextBatch(&Stream, &Batch)) == SHADOWBATCH_READY) {
        pSizes->lNrVertices += Batch.lNrVertices;
        pSizes->lNrIndices += BatchTriangles(&Batch) * 3;
    }
    return lResult == SHADOWBATCH_END && pSizes->lNrVertices && pSizes->lNrVertices <= SHADOWDECODE_MAX_VERTICES;
}

static void DecodeVertex(const SShadowBatch *pBatch, uint32 lVertex, const float *pProjection, SShadowDecodeVertex *pOut)
{
    const uint8 *pPosition = pBatch->pPositions + lVertex * SHADOWVIF_POSITION_BYTES;
    for (uint32 c = 0; c != 3; c++)
        pOut->vPosition[c] = static_cast<float>(pBatch->lRow[c] + ReadHalf(pPosition + c * 2)) * pBatch->fScale;
    pOut->lIntensity = pBatch->pIntensities[lVertex];
    pOut->Pad[0] = 0;
    pOut->Pad[1] = 0;
    pOut->Pad[2] = 0;
    if (!pProjection) {
        pOut->vProjection[0] = 0.0f;
        pOut->vProjection[1] = 0.0f;
        pOut->vProjection[2] = 1.0f;
        return;
    }
    for (uint32 c = 0; c != 3; c++)
        pOut->vProjection[c] = pOut->vPosition[0] * pProjection[c] + pOut->vPosition[1] * pProjection[3 + c] + pOut->vPosition[2] * pProjection[6 + c] +
            pProjection[9 + c];
}

static uint16 *DecodeTriangles(const SShadowBatch *pBatch, uint32 lBase, uint16 *pIndices)
{
    for (uint32 k = 2; k < pBatch->lNrIndices; k++) {
        if (pBatch->pIndices[k] & SHADOWDECODE_NO_KICK)
            continue;
        uint32 a = lBase + (pBatch->pIndices[k - 2] & SHADOWDECODE_INDEX_BITS);
        uint32 b = lBase + (pBatch->pIndices[k - 1] & SHADOWDECODE_INDEX_BITS);
        uint32 c = lBase + (pBatch->pIndices[k] & SHADOWDECODE_INDEX_BITS);
        *pIndices++ = static_cast<uint16>(a);
        *pIndices++ = static_cast<uint16>((k & 1) ? b : c);
        *pIndices++ = static_cast<uint16>((k & 1) ? c : b);
    }
    return pIndices;
}

bool ShadowDecode(const SPrimShadowMesh *pShadow, SShadowDecodeMesh *pMesh)
{
    SShadowDecodeSizes Sizes;
    pMesh->Used.lNrVertices = 0;
    pMesh->Used.lNrIndices = 0;
    if (!ShadowDecodeQuery(pShadow, &Sizes))
        return false;
    if (Sizes.lNrVertices > pMesh->Capacity.lNrVertices || Sizes.lNrIndices > pMesh->Capacity.lNrIndices)
        return false;
    const float *pProjection = pShadow->lTempHeader ? static_cast<const float *>(PrimHandleData(pShadow->lTempHeader)) : 0;
    SShadowStream Stream;
    OpenStream(pShadow, &Stream);
    SShadowBatch Batch;
    SShadowDecodeVertex *pVertex = pMesh->pVertices;
    uint16 *pIndex = pMesh->pIndices;
    uint32 lBase = 0;
    while (NextBatch(&Stream, &Batch) == SHADOWBATCH_READY) {
        for (uint32 v = 0; v != Batch.lNrVertices; v++)
            DecodeVertex(&Batch, v, pProjection, pVertex++);
        pIndex = DecodeTriangles(&Batch, lBase, pIndex);
        lBase += Batch.lNrVertices;
    }
    pMesh->Used.lNrVertices = lBase;
    pMesh->Used.lNrIndices = static_cast<uint32>(pIndex - pMesh->pIndices);
    return true;
}
