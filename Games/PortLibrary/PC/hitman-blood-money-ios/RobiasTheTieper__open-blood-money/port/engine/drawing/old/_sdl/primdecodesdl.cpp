#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/old/_sdl/primhandlesdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "openblood/crt.h"

enum EPrimDecodeType {
    PRIMDECODE_TYPE_STRIPS = 0,
    PRIMDECODE_TYPE_BONE_STRIPS = 1,
    PRIMDECODE_TYPE_WIRE_STRIPS = 3,
    PRIMDECODE_TYPE_SPLINES = 4,
    PRIMDECODE_TYPE_BONE_VARIANT = 5,
    PRIMDECODE_TYPE_STRIPS_DOT3 = 6
};

enum EPrimDecodeUnpack {
    PRIMDECODE_UNPACK_V4_16 = 0x6d,
    PRIMDECODE_UNPACK_V4_8 = 0x6e,
    PRIMDECODE_UNPACK_USN = 0x4000,
    PRIMDECODE_UNPACK_FLG = 0x8000
};

static const uint32 PRIMDECODE_MAX_ELEMS = 256;
static const uint32 PRIMDECODE_MAX_SLOTS = 256;
static const uint32 PRIMDECODE_PACK_RIGID_BONE = 8;
static const uint32 PRIMDECODE_DRAWMODE_HIDDEN = 0x800000;
static const uint32 PRIMDECODE_COLORS16_BIT = 0x80000000;
static const uint32 PRIMDECODE_STREAM_WORDS_PER_QUAD = 4;
static const uint32 PRIMDECODE_STREAM_HEADER_WORDS = 8;
static const uint32 PRIMDECODE_FULL_WEIGHT = 255;
static const uint32 PRIMDECODE_WEIGHT_HEADER_SIZE = 4;
static const uint32 PRIMDECODE_WEIGHT_VU_BASE = 2;
static const uint32 PRIMDECODE_ROWS_PER_BONE = 4;
static const uint32 PRIMDECODE_COPY_OFFSET_PER_BONE = 16;
static const uint8 PRIMDECODE_LIST_END = 0xff;
static const uint8 PRIMDECODE_WHITE = 0x80;
static const float PRIMDECODE_NORMAL_SCALE = 0.0158730149269104f;
static const float PRIMDECODE_TANGENT_SCALE = 1.0f / 127.0f;
// A converted PC dot3 record (PC-data mode, pcprims.cpp) keeps its binormals
// right after its tangents in one block, to spare a prim handle per sub-prim:
// lBiNormals is then the tangent handle with this bit set. No disc record sets
// it (handles stay below 0xa000).
static const uint32 PRIMDECODE_BINORMALS_AFTER_TANGENTS = 0x80000000;

static bool DecodableType(uint32 lType)
{
    switch (lType) {
    case PRIMDECODE_TYPE_STRIPS:
    case PRIMDECODE_TYPE_BONE_STRIPS:
    case PRIMDECODE_TYPE_WIRE_STRIPS:
    case PRIMDECODE_TYPE_SPLINES:
    case PRIMDECODE_TYPE_BONE_VARIANT:
    case PRIMDECODE_TYPE_STRIPS_DOT3:
        return true;
    default:
        return false;
    }
}

static bool KnownType(uint32 lType)
{
    return lType <= 12 && lType != 8;
}

static bool LimitsDrawnStrips(uint32 lType)
{
    return lType == PRIMDECODE_TYPE_STRIPS || lType == PRIMDECODE_TYPE_WIRE_STRIPS || lType == PRIMDECODE_TYPE_SPLINES;
}

static const SPrimStripsPS2 *MeshRecord(const SPrimStripsPS2 *pStrips)
{
    if (pStrips->lType != PRIMDECODE_TYPE_BONE_VARIANT)
        return pStrips;
    const SPrimBoneStripVariant *pVariant = static_cast<const SPrimBoneStripVariant *>(static_cast<const SPrimDrawSetup *>(pStrips));
    const SPrimStripsPS2 *pMesh = static_cast<const SPrimStripsPS2 *>(PrimHandleData(pVariant->lPrim));
    if (!pMesh || pMesh->lType != PRIMDECODE_TYPE_BONE_STRIPS)
        return 0;
    return pMesh;
}

static uint32 MeshHandle(const SPrimStripsPS2 *pStrips, uint32 lPrim)
{
    if (pStrips->lType != PRIMDECODE_TYPE_BONE_VARIANT)
        return lPrim;
    return static_cast<const SPrimBoneStripVariant *>(static_cast<const SPrimDrawSetup *>(pStrips))->lPrim;
}

static const ZPrimChunk *PrimChunk(const SPrimStripsPS2 *pMesh, uint32 lChunk)
{
    const char *pChunks = static_cast<const char *>(PrimHandleData(pMesh->lPrimChunks));
    uint32 lStride = pMesh->lType == PRIMDECODE_TYPE_BONE_STRIPS ? sizeof(ZPrimChunkBones) : sizeof(ZPrimChunk);
    return reinterpret_cast<const ZPrimChunk *>(pChunks + lChunk * lStride);
}

static const SPrimKeyHeader *KeyHeader(const SPrimStripsPS2 *pMesh)
{
    if (!pMesh->lKeys || pMesh->lType == PRIMDECODE_TYPE_BONE_STRIPS)
        return 0;
    return static_cast<const SPrimKeyHeader *>(PrimHandleData(pMesh->lKeys));
}

static const SPrimKey *KeyAt(const SPrimKeyHeader *pHeader, uint32 lKey)
{
    return reinterpret_cast<const SPrimKey *>(pHeader + 1) + lKey;
}

static bool DrawsLines(uint32 lType)
{
    return lType == PRIMDECODE_TYPE_WIRE_STRIPS || lType == PRIMDECODE_TYPE_SPLINES;
}

static uint32 StripIndices(uint32 lType, uint32 lLength)
{
    if (DrawsLines(lType))
        return lLength > 1 ? (lLength - 1) * 2 : 0;
    return lLength > 2 ? (lLength - 2) * 3 : 0;
}

static bool StreamHeaderValid(const int32 *pStream, uint32 lElems)
{
    uint32 lCode = static_cast<uint32>(pStream[7]);
    uint32 lCommand = lCode >> 24;
    if (lCommand != PRIMDECODE_UNPACK_V4_8 && lCommand != PRIMDECODE_UNPACK_V4_16)
        return false;
    if (((lCode >> 16) & 0xff) != lElems)
        return false;
    return (lCode & PRIMDECODE_UNPACK_FLG) && !(lCode & PRIMDECODE_UNPACK_USN);
}

static bool StreamsValid(const SPrimStripsPS2 *pMesh, uint32 lVertices, uint32 lUVCds)
{
    const int32 *pVertexStream = static_cast<const int32 *>(PrimHandleData(lVertices));
    const int32 *pUVStream = static_cast<const int32 *>(PrimHandleData(lUVCds));
    if (!pVertexStream || (lUVCds && !pUVStream))
        return false;
    for (uint32 c = 0; c != pMesh->lNrChunks; c++) {
        const ZPrimChunk *pChunk = PrimChunk(pMesh, c);
        if (!StreamHeaderValid(pVertexStream, pChunk->m_lNrElems))
            return false;
        pVertexStream += pChunk->m_lDMAVertexSize * PRIMDECODE_STREAM_WORDS_PER_QUAD;
        if (!pUVStream)
            continue;
        if (!StreamHeaderValid(pUVStream, pChunk->m_lNrElems))
            return false;
        pUVStream += pChunk->m_lDMAUVSize * PRIMDECODE_STREAM_WORDS_PER_QUAD;
    }
    return true;
}

static bool SubPrimSizes(const SPrimStripsPS2 *pStrips, SPrimDecodeSizes *pSizes)
{
    const SPrimStripsPS2 *pMesh = MeshRecord(pStrips);
    if (!pMesh)
        return false;
    uint32 lVertices = 0;
    uint32 lIndices = 0;
    if (pMesh->lNrChunks) {
        if (!PrimHandleData(pMesh->lPrimChunks))
            return false;
        int32 lDrawStrips = pMesh->lNrStrips;
        bool bLimited = LimitsDrawnStrips(pMesh->lType);
        for (uint32 c = 0; c != pMesh->lNrChunks; c++) {
            const ZPrimChunk *pChunk = PrimChunk(pMesh, c);
            const uint8 *pLengths = static_cast<const uint8 *>(PrimHandleData(pChunk->m_lLengths));
            if (!pLengths)
                return false;
            uint32 lSum = 0;
            for (uint32 s = 0; s != pChunk->m_lNrStrips; s++) {
                lSum += pLengths[s];
                if (bLimited && lDrawStrips <= 0)
                    continue;
                lDrawStrips--;
                lIndices += StripIndices(pMesh->lType, pLengths[s]);
            }
            if (lSum != pChunk->m_lNrElems)
                return false;
            lVertices += pChunk->m_lNrElems;
        }
        if (!StreamsValid(pMesh, pMesh->lVertices, pMesh->lUVCds))
            return false;
    }
    uint32 lKeyVertices = 0;
    if (pMesh->lKeys && pMesh->lType != PRIMDECODE_TYPE_BONE_STRIPS) {
        const SPrimKeyHeader *pHeader = KeyHeader(pMesh);
        if (!pHeader)
            return false;
        for (uint32 k = 0; k != pHeader->lNrKeys; k++) {
            const SPrimKey *pKey = KeyAt(pHeader, k);
            uint32 lKeyVertexHandle = pKey->lVertices ? pKey->lVertices : pMesh->lVertices;
            uint32 lKeyUVHandle = pKey->lUVCds ? pKey->lUVCds : pMesh->lUVCds;
            if (pMesh->lNrChunks && !StreamsValid(pMesh, lKeyVertexHandle, lKeyUVHandle))
                return false;
        }
        lKeyVertices = pHeader->lNrKeys * lVertices;
    }
    pSizes->lNrSubMeshes++;
    pSizes->lNrVertices += lVertices;
    pSizes->lNrIndices += lIndices;
    pSizes->lNrKeyVertices += lKeyVertices;
    return true;
}

static void UnpackStream(const int32 *pStream, uint32 lElems, int32 (*pValues)[4])
{
    int32 aCurrent[4];
    for (uint32 i = 0; i != 4; i++)
        aCurrent[i] = pStream[i];
    bool b16Bit = (static_cast<uint32>(pStream[7]) >> 24) == PRIMDECODE_UNPACK_V4_16;
    const signed char *pBytes = reinterpret_cast<const signed char *>(pStream + PRIMDECODE_STREAM_HEADER_WORDS);
    const int16 *pHalves = reinterpret_cast<const int16 *>(pStream + PRIMDECODE_STREAM_HEADER_WORDS);
    for (uint32 e = 0; e != lElems; e++) {
        for (uint32 i = 0; i != 4; i++) {
            aCurrent[i] += b16Bit ? pHalves[e * 4 + i] : pBytes[e * 4 + i];
            pValues[e][i] = aCurrent[i];
        }
    }
}

static void DecodeColor(const uint8 *pColors, bool bColors16, uint32 lElem, uint8 *pColor)
{
    if (!pColors) {
        for (uint32 i = 0; i != 4; i++)
            pColor[i] = PRIMDECODE_WHITE;
        return;
    }
    if (!bColors16) {
        for (uint32 i = 0; i != 4; i++)
            pColor[i] = pColors[lElem * 4 + i];
        return;
    }
    uint32 lHalf = pColors[lElem * 2] | (pColors[lElem * 2 + 1] << 8);
    pColor[0] = (lHalf & 0x1f) << 3;
    pColor[1] = ((lHalf >> 5) & 0x1f) << 3;
    pColor[2] = ((lHalf >> 10) & 0x1f) << 3;
    pColor[3] = (lHalf & 0x8000) ? 0x80 : 0;
}

static bool DecodeStreams(const SPrimStripsPS2 *pMesh, uint32 lVertices, uint32 lUVCds, uint32 lColors, SPrimDecodeVertex *pOut)
{
    const int32 *pVertexStream = static_cast<const int32 *>(PrimHandleData(lVertices));
    const int32 *pUVStream = static_cast<const int32 *>(PrimHandleData(lUVCds));
    const uint8 *pColors = static_cast<const uint8 *>(PrimHandleData(lColors));
    bool bColors16 = (lColors & PRIMDECODE_COLORS16_BIT) != 0;
    bool bNormals = false;
    int32 aPositions[PRIMDECODE_MAX_ELEMS][4];
    int32 aUVs[PRIMDECODE_MAX_ELEMS][4];
    for (uint32 c = 0; c != pMesh->lNrChunks; c++) {
        const ZPrimChunk *pChunk = PrimChunk(pMesh, c);
        uint32 lElems = pChunk->m_lNrElems;
        UnpackStream(pVertexStream, lElems, aPositions);
        if (pUVStream)
            UnpackStream(pUVStream, lElems, aUVs);
        else
            memset(aUVs, 0, sizeof(aUVs));
        for (uint32 e = 0; e != lElems; e++) {
            SPrimDecodeVertex *pVertex = &pOut[e];
            memset(pVertex, 0, sizeof(*pVertex));
            for (uint32 i = 0; i != 3; i++)
                pVertex->vPosition[i] = static_cast<float>(aPositions[e][i]) * pChunk->m_fVertexScale;
            pVertex->vNormal[0] = static_cast<float>(aUVs[e][2]) * PRIMDECODE_NORMAL_SCALE;
            pVertex->vNormal[1] = static_cast<float>(aUVs[e][3]) * PRIMDECODE_NORMAL_SCALE;
            pVertex->vNormal[2] = static_cast<float>(aPositions[e][3]) * PRIMDECODE_NORMAL_SCALE;
            pVertex->vUV[0] = static_cast<float>(aUVs[e][0]) * pMesh->fUVScale;
            pVertex->vUV[1] = static_cast<float>(aUVs[e][1]) * pMesh->fUVScale;
            DecodeColor(pColors, bColors16, e, pVertex->aColor);
            if (aUVs[e][2] || aUVs[e][3] || aPositions[e][3])
                bNormals = true;
        }
        pVertexStream += pChunk->m_lDMAVertexSize * PRIMDECODE_STREAM_WORDS_PER_QUAD;
        if (pUVStream)
            pUVStream += pChunk->m_lDMAUVSize * PRIMDECODE_STREAM_WORDS_PER_QUAD;
        if (pColors)
            pColors += lElems * (bColors16 ? 2 : 4);
        pOut += lElems;
    }
    return bNormals;
}

static void DecodeInt8Vectors(uint32 lHandle, uint32 lCount, SPrimDecodeVertex *pVertices, bool bBiNormal)
{
    uint32 lSkip = 0;
    if (bBiNormal && (lHandle & PRIMDECODE_BINORMALS_AFTER_TANGENTS)) {
        lHandle &= ~PRIMDECODE_BINORMALS_AFTER_TANGENTS;
        lSkip = lCount * 4;
    }
    const signed char *pVectors = static_cast<const signed char *>(PrimHandleData(lHandle));
    if (!pVectors)
        return;
    pVectors += lSkip;
    for (uint32 v = 0; v != lCount; v++) {
        float *pDest = bBiNormal ? pVertices[v].vBiNormal : pVertices[v].vTangent;
        for (uint32 i = 0; i != 3; i++)
            pDest[i] = static_cast<float>(pVectors[v * 4 + i]) * PRIMDECODE_TANGENT_SCALE;
    }
}

static uint32 CopyBoneSlots(const SPrimBoneStripsPS2 *pBones, uint8 *pSlots)
{
    const uint32 *pCopyBones = static_cast<const uint32 *>(PrimHandleData(pBones->lCopyBones));
    uint32 lNrSlots = 0;
    if (!pCopyBones)
        return 0;
    for (uint32 b = 0; b != pBones->lNrCopyBones; b++) {
        uint32 lRows = pCopyBones[b * 2];
        uint32 lFirst = pCopyBones[b * 2 + 1] / PRIMDECODE_COPY_OFFSET_PER_BONE;
        for (uint32 i = 0; i != lRows / PRIMDECODE_ROWS_PER_BONE && lNrSlots != PRIMDECODE_MAX_SLOTS; i++)
            pSlots[lNrSlots++] = lFirst + i;
    }
    return lNrSlots;
}

static void AssignBones(SPrimDecodeVertex *pVertices, uint32 lElems, uint8 *pAssigned, uint8 lVertexByte, const uint8 *pSlotBytes, uint32 lNrBones, const uint8 *pWeights, const uint8 *pSlots, uint32 lNrSlots)
{
    pAssigned[lVertexByte] = 1;
    if ((lVertexByte & 1) || lVertexByte / 2 >= lElems)
        return;
    SPrimDecodeVertex *pVertex = &pVertices[lVertexByte / 2];
    uint32 lUsed = 0;
    for (uint32 i = 0; i != 4; i++) {
        pVertex->aBoneIndex[i] = 0;
        pVertex->aBoneWeight[i] = 0;
    }
    for (uint32 i = 0; i != lNrBones; i++) {
        uint32 lSlotByte = pSlotBytes[i];
        if (!(lSlotByte & 3) && lSlotByte / 4 < lNrSlots)
            pVertex->aBoneIndex[i] = pSlots[lSlotByte / 4];
        if (i + 1 != lNrBones) {
            pVertex->aBoneWeight[i] = pWeights[i];
            lUsed += pWeights[i];
        }
    }
    pVertex->aBoneWeight[lNrBones - 1] = lUsed < PRIMDECODE_FULL_WEIGHT ? PRIMDECODE_FULL_WEIGHT - lUsed : 0;
}

static void DecodeWeights(const SPrimStripsPS2 *pMesh, SPrimDecodeVertex *pVertices)
{
    const SPrimBoneStripsPS2 *pBones = static_cast<const SPrimBoneStripsPS2 *>(pMesh);
    const uint8 *pWeightData = static_cast<const uint8 *>(PrimHandleData(pBones->lVU1Weights));
    uint8 aSlots[PRIMDECODE_MAX_SLOTS];
    uint32 lNrSlots = CopyBoneSlots(pBones, aSlots);
    if (!pWeightData)
        return;
    for (uint32 c = 0; c != pMesh->lNrChunks; c++) {
        const ZPrimChunkBones *pChunk = static_cast<const ZPrimChunkBones *>(PrimChunk(pMesh, c));
        const uint8 *pBlock = pWeightData + pChunk->m_lWeights;
        int32 lSize = pChunk->m_lWeightsSize;
        uint32 lElems = pChunk->m_lNrElems;
        int32 lDoublesStart = (static_cast<int32>(pBlock[0]) - PRIMDECODE_WEIGHT_VU_BASE) * 4;
        uint8 aAssigned[256];
        memset(aAssigned, 0, sizeof(aAssigned));
        int32 lPos = PRIMDECODE_WEIGHT_HEADER_SIZE;
        while (lPos + 1 < lDoublesStart && pBlock[lPos] != PRIMDECODE_LIST_END) {
            AssignBones(pVertices, lElems, aAssigned, pBlock[lPos], &pBlock[lPos + 1], 1, 0, aSlots, lNrSlots);
            lPos += 2;
        }
        lPos = lDoublesStart;
        for (uint32 i = 0; i != pBlock[1]; i++) {
            const uint8 *pEntry = &pBlock[lPos];
            uint8 aSlotBytes[2] = { pEntry[1], pEntry[3] };
            AssignBones(pVertices, lElems, aAssigned, pEntry[0], aSlotBytes, 2, &pEntry[2], aSlots, lNrSlots);
            lPos += 4;
        }
        for (uint32 i = 0; i != pBlock[2]; i++) {
            const uint8 *pEntry = &pBlock[lPos];
            AssignBones(pVertices, lElems, aAssigned, pEntry[0], &pEntry[3], 3, &pEntry[1], aSlots, lNrSlots);
            lPos += 8;
        }
        for (uint32 i = 0; i != pBlock[3]; i++) {
            const uint8 *pEntry = &pBlock[lPos];
            AssignBones(pVertices, lElems, aAssigned, pEntry[0], &pEntry[4], 4, &pEntry[1], aSlots, lNrSlots);
            lPos += 8;
        }
        while (lPos + 1 < lSize && pBlock[lPos] != PRIMDECODE_LIST_END) {
            uint8 lSource = pBlock[lPos];
            uint8 lTarget = pBlock[lPos + 1];
            if (aAssigned[lSource] && lSource / 2 < lElems && lTarget / 2 < lElems) {
                aAssigned[lTarget] = 1;
                for (uint32 i = 0; i != 4; i++) {
                    pVertices[lTarget / 2].aBoneIndex[i] = pVertices[lSource / 2].aBoneIndex[i];
                    pVertices[lTarget / 2].aBoneWeight[i] = pVertices[lSource / 2].aBoneWeight[i];
                }
            }
            lPos += 2;
        }
        pVertices += lElems;
    }
}

static void DecodeTriangles(const SPrimStripsPS2 *pMesh, uint16 *pIndices)
{
    int32 lDrawStrips = pMesh->lNrStrips;
    bool bLimited = LimitsDrawnStrips(pMesh->lType);
    uint32 lBase = 0;
    for (uint32 c = 0; c != pMesh->lNrChunks; c++) {
        const ZPrimChunk *pChunk = PrimChunk(pMesh, c);
        const uint8 *pLengths = static_cast<const uint8 *>(PrimHandleData(pChunk->m_lLengths));
        uint32 lFirst = lBase;
        for (uint32 s = 0; s != pChunk->m_lNrStrips; s++) {
            if (bLimited && lDrawStrips <= 0)
                break;
            lDrawStrips--;
            if (DrawsLines(pMesh->lType)) {
                for (uint32 i = 0; i + 1 < pLengths[s]; i++) {
                    *pIndices++ = lFirst + i;
                    *pIndices++ = lFirst + i + 1;
                }
                lFirst += pLengths[s];
                continue;
            }
            for (uint32 i = 0; i + 2 < pLengths[s]; i++) {
                uint32 a = lFirst + i;
                *pIndices++ = a;
                *pIndices++ = (i & 1) ? a + 1 : a + 2;
                *pIndices++ = (i & 1) ? a + 2 : a + 1;
            }
            lFirst += pLengths[s];
        }
        lBase += pChunk->m_lNrElems;
    }
}

static void FillSubMesh(SPrimDecodeSubMesh *pSub, const SPrimStripsPS2 *pStrips, const SPrimStripsPS2 *pMesh, uint32 lPrim)
{
    memset(pSub, 0, sizeof(*pSub));
    pSub->lPrim = lPrim;
    pSub->lMeshPrim = MeshHandle(pStrips, lPrim);
    pSub->lType = pStrips->lType;
    pSub->lDrawDestination = pStrips->lDrawDestination;
    pSub->lPackType = pStrips->lPackType;
    pSub->lTextureId = pStrips->lTextureId;
    pSub->lVariantId = pStrips->lVariantId;
    pSub->lLODControl = pStrips->lLODControl;
    pSub->lBias = pStrips->lBias;
    pSub->lDrawMode = pStrips->lDrawMode;
    pSub->lDiffuseColor = pStrips->lDiffuseColor;
    pSub->lTempHeader = pStrips->lTempHeader;
    pSub->lRigidBoneId = pMesh->lRigidBoneId;
    pSub->lZOffset = pMesh->lZOffset;
    pSub->lAlphaCutoff = pMesh->lAlphaCutoff;
    pSub->lNrChunks = pMesh->lNrChunks;
    pSub->lColiBits = pMesh->lColiBits;
    pSub->fUVScale = pMesh->fUVScale;
    if (pMesh->lType == PRIMDECODE_TYPE_STRIPS_DOT3) {
        const SPrimStripsDot3PS2 *pDot3 = static_cast<const SPrimStripsDot3PS2 *>(pMesh);
        pSub->lNormalMapId = pDot3->lNormalMapId;
        pSub->lSpecularMapId = pDot3->lSpecularMapId;
        pSub->lSpecularColor = pDot3->lSpecularColor;
        pSub->fDisableDot3AtDistSq = pDot3->fDisableDot3AtDistSq;
        pSub->fDisableSpecularAtDistSq = pDot3->fDisableSpecularAtDistSq;
    }
}

static uint32 SubMeshFlags(const SPrimStripsPS2 *pStrips, const SPrimStripsPS2 *pMesh, bool bNormals)
{
    uint32 lFlags = 0;
    if (pStrips->lType == PRIMDECODE_TYPE_BONE_VARIANT)
        lFlags |= PRIMDECODE_VARIANT;
    if (pMesh->lUVCds)
        lFlags |= PRIMDECODE_UVS;
    if (pStrips->lDrawMode & PRIMDECODE_DRAWMODE_HIDDEN)
        lFlags |= PRIMDECODE_HIDDEN;
    if (pMesh->lColors) {
        lFlags |= PRIMDECODE_COLORS;
        if (pMesh->lColors & PRIMDECODE_COLORS16_BIT)
            lFlags |= PRIMDECODE_COLORS16;
    }
    if (bNormals)
        lFlags |= PRIMDECODE_NORMALS;
    if (pMesh->lType == PRIMDECODE_TYPE_BONE_STRIPS && pMesh->lNrChunks)
        lFlags |= PRIMDECODE_BONES;
    if (pMesh->lPackType == PRIMDECODE_PACK_RIGID_BONE && pMesh->lType != PRIMDECODE_TYPE_BONE_STRIPS)
        lFlags |= PRIMDECODE_RIGID_BONE;
    if (pMesh->lType == PRIMDECODE_TYPE_STRIPS_DOT3)
        lFlags |= PRIMDECODE_TANGENTS;
    if (KeyHeader(pMesh))
        lFlags |= PRIMDECODE_KEYS;
    return lFlags;
}

static void DecodeKeys(const SPrimStripsPS2 *pMesh, SPrimDecodeSubMesh *pSub, const SPrimDecodeVertex *pBase, SPrimDecodeVertex *pKeyVertices)
{
    const SPrimKeyHeader *pHeader = KeyHeader(pMesh);
    if (!pHeader)
        return;
    pSub->lNrKeys = pHeader->lNrKeys;
    pSub->lFrameStart = pHeader->lFrameStart;
    pSub->lFrameEnd = pHeader->lFrameEnd;
    pSub->lFrameStep = pHeader->lFrameStep;
    for (uint32 k = 0; k != pHeader->lNrKeys; k++) {
        const SPrimKey *pKey = KeyAt(pHeader, k);
        SPrimDecodeVertex *pKeyBase = pKeyVertices + k * pSub->lNrVertices;
        uint32 lKeyVertexHandle = pKey->lVertices ? pKey->lVertices : pMesh->lVertices;
        uint32 lKeyUVHandle = pKey->lUVCds ? pKey->lUVCds : pMesh->lUVCds;
        DecodeStreams(pMesh, lKeyVertexHandle, lKeyUVHandle, pKey->lColors, pKeyBase);
        for (uint32 v = 0; v != pSub->lNrVertices; v++) {
            for (uint32 i = 0; i != 4; i++) {
                pKeyBase[v].aBoneIndex[i] = pBase[v].aBoneIndex[i];
                pKeyBase[v].aBoneWeight[i] = pBase[v].aBoneWeight[i];
            }
            for (uint32 i = 0; i != 3; i++) {
                pKeyBase[v].vTangent[i] = pBase[v].vTangent[i];
                pKeyBase[v].vBiNormal[i] = pBase[v].vBiNormal[i];
            }
        }
    }
}

static bool FitsCapacity(const SPrimDecodeMesh *pMesh, const SPrimDecodeSizes *pSizes)
{
    return pMesh->Used.lNrSubMeshes + pSizes->lNrSubMeshes <= pMesh->Capacity.lNrSubMeshes &&
        pMesh->Used.lNrVertices + pSizes->lNrVertices <= pMesh->Capacity.lNrVertices &&
        pMesh->Used.lNrIndices + pSizes->lNrIndices <= pMesh->Capacity.lNrIndices &&
        pMesh->Used.lNrKeyVertices + pSizes->lNrKeyVertices <= pMesh->Capacity.lNrKeyVertices;
}

static bool DecodeSubPrim(const SPrimStripsPS2 *pStrips, uint32 lPrim, SPrimDecodeMesh *pOut)
{
    SPrimDecodeSizes Sizes;
    memset(&Sizes, 0, sizeof(Sizes));
    if (!SubPrimSizes(pStrips, &Sizes) || !FitsCapacity(pOut, &Sizes))
        return false;
    const SPrimStripsPS2 *pMesh = MeshRecord(pStrips);
    SPrimDecodeSubMesh *pSub = &pOut->pSubMeshes[pOut->Used.lNrSubMeshes];
    SPrimDecodeVertex *pVertices = pOut->pVertices + pOut->Used.lNrVertices;
    FillSubMesh(pSub, pStrips, pMesh, lPrim);
    pSub->lFirstVertex = pOut->Used.lNrVertices;
    pSub->lNrVertices = Sizes.lNrVertices;
    pSub->lFirstIndex = pOut->Used.lNrIndices;
    pSub->lNrIndices = Sizes.lNrIndices;
    pSub->lFirstKeyVertex = pOut->Used.lNrKeyVertices;
    bool bNormals = DecodeStreams(pMesh, pMesh->lVertices, pMesh->lUVCds, pMesh->lColors, pVertices);
    pSub->lFlags = SubMeshFlags(pStrips, pMesh, bNormals);
    if (pSub->lFlags & PRIMDECODE_BONES)
        DecodeWeights(pMesh, pVertices);
    if (pSub->lFlags & PRIMDECODE_TANGENTS) {
        const SPrimStripsDot3PS2 *pDot3 = static_cast<const SPrimStripsDot3PS2 *>(pMesh);
        DecodeInt8Vectors(pDot3->lTangents, Sizes.lNrVertices, pVertices, false);
        DecodeInt8Vectors(pDot3->lBiNormals, Sizes.lNrVertices, pVertices, true);
    }
    DecodeTriangles(pMesh, pOut->pIndices + pOut->Used.lNrIndices);
    DecodeKeys(pMesh, pSub, pVertices, pOut->pKeyVertices + pOut->Used.lNrKeyVertices);
    pOut->Used.lNrSubMeshes += Sizes.lNrSubMeshes;
    pOut->Used.lNrVertices += Sizes.lNrVertices;
    pOut->Used.lNrIndices += Sizes.lNrIndices;
    pOut->Used.lNrKeyVertices += Sizes.lNrKeyVertices;
    return true;
}

bool PrimDecodeQueryStrips(const SPrimStripsPS2 *pStrips, SPrimDecodeSizes *pSizes)
{
    memset(pSizes, 0, sizeof(*pSizes));
    if (!pStrips || !DecodableType(pStrips->lType))
        return false;
    return SubPrimSizes(pStrips, pSizes);
}

bool PrimDecodeStrips(const SPrimStripsPS2 *pStrips, uint32 lPrim, SPrimDecodeMesh *pMesh)
{
    memset(&pMesh->Used, 0, sizeof(pMesh->Used));
    if (!pStrips || !DecodableType(pStrips->lType))
        return false;
    return DecodeSubPrim(pStrips, lPrim, pMesh);
}

bool PrimDecodeStripsAlloc(const SPrimStripsPS2 *pStrips, const SPrimDecodeSizes *pSizes, SPrimDecodeMesh *pMesh)
{
    SDL_zerop(pMesh);
    pMesh->pSubMeshes = static_cast<SPrimDecodeSubMesh *>(SDL_calloc(pSizes->lNrSubMeshes, sizeof(SPrimDecodeSubMesh)));
    pMesh->pVertices = static_cast<SPrimDecodeVertex *>(SDL_calloc(pSizes->lNrVertices, sizeof(SPrimDecodeVertex)));
    pMesh->pIndices = static_cast<uint16 *>(SDL_calloc(pSizes->lNrIndices, sizeof(uint16)));
    pMesh->pKeyVertices = static_cast<SPrimDecodeVertex *>(SDL_calloc(pSizes->lNrKeyVertices ? pSizes->lNrKeyVertices : 1, sizeof(SPrimDecodeVertex)));
    pMesh->Capacity = *pSizes;
    const bool bDecoded = pMesh->pSubMeshes && pMesh->pVertices && pMesh->pIndices && pMesh->pKeyVertices && PrimDecodeStrips(pStrips, 0, pMesh);
    SDL_free(pMesh->pKeyVertices);
    pMesh->pKeyVertices = 0;
    if (!bDecoded)
        PrimDecodeFreeMesh(pMesh);
    return bDecoded;
}

void PrimDecodeFreeMesh(SPrimDecodeMesh *pMesh)
{
    SDL_free(pMesh->pSubMeshes);
    SDL_free(pMesh->pVertices);
    SDL_free(pMesh->pIndices);
    SDL_free(pMesh->pKeyVertices);
    SDL_zerop(pMesh);
}

bool PrimDecodeQuery(uint32 lPrim, SPrimDecodeSizes *pSizes)
{
    memset(pSizes, 0, sizeof(*pSizes));
    uint32 lHandle = lPrim;
    for (uint32 lSteps = 0; lHandle; lSteps++) {
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(PrimHandleData(lHandle));
        if (lSteps == SDL_arraysize(g_apPrimHandleToPointerTable))
            return false;
        if (!pStrips || !KnownType(pStrips->lType))
            return lSteps != 0;
        if (DecodableType(pStrips->lType) && !SubPrimSizes(pStrips, pSizes))
            return false;
        lHandle = pStrips->lNextPrim;
    }
    return true;
}

bool PrimDecode(uint32 lPrim, SPrimDecodeMesh *pMesh)
{
    memset(&pMesh->Used, 0, sizeof(pMesh->Used));
    uint32 lHandle = lPrim;
    for (uint32 lSteps = 0; lHandle; lSteps++) {
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(PrimHandleData(lHandle));
        if (lSteps == SDL_arraysize(g_apPrimHandleToPointerTable))
            return false;
        if (!pStrips || !KnownType(pStrips->lType))
            return lSteps != 0;
        if (DecodableType(pStrips->lType) && !DecodeSubPrim(pStrips, lHandle, pMesh))
            return false;
        lHandle = pStrips->lNextPrim;
    }
    return true;
}
