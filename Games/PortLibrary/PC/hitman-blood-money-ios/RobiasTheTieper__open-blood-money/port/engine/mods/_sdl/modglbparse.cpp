#include "engine/mods/_sdl/modglbparse.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/system/_sdl/portbytes.h"
#include <SDL3/SDL.h>

enum {
    GLB_MAGIC = 0x46546c67u,
    GLB_VERSION = 2,
    GLB_HEADER_SIZE = 12,
    GLB_CHUNK_HEADER_SIZE = 8,
    GLB_CHUNK_JSON = 0x4e4f534au,
    GLB_CHUNK_BIN = 0x004e4942u,
    GLTF_COMP_BYTE = 5120,
    GLTF_COMP_UBYTE = 5121,
    GLTF_COMP_SHORT = 5122,
    GLTF_COMP_USHORT = 5123,
    GLTF_COMP_UINT = 5125,
    GLTF_COMP_FLOAT = 5126,
    // glTF 2.0: bufferView.byteStride is at most 252.
    GLTF_MAX_STRIDE = 252,
    PNG_IHDR_END = 24
};

enum EJsonField {
    JSON_FIELD_ABSENT,
    JSON_FIELD_OK,
    JSON_FIELD_BAD
};

struct SGlbDocument {
    const SModJson *pRoot;
    const SModJson *pAccessors;
    const SModJson *pViews;
    const uint8 *pBin;
    uint32 lBinSize;
};

struct SAccessorView {
    const uint8 *pData;
    uint32 lCount;
    uint32 lStride;
    uint32 lCompType;
    uint32 lComponents;
};

// What one primitive contributes, resolved and checked before anything is
// allocated.
struct SGlbPrimitive {
    SAccessorView Pos;
    SAccessorView Norm;
    SAccessorView Uv;
    SAccessorView Col;
    SAccessorView Joints;
    SAccessorView Weights;
    SAccessorView Idx;
    bool bHasNorm;
    bool bHasUv;
    bool bHasCol;
    bool bHasSkin;
    bool bHasIdx;
};

// A non-negative integer member that fits in 32 bits. A fraction, a negative
// or a huge number is JSON_FIELD_BAD rather than a wrapped cast.
static EJsonField JsonUInt(const SModJson *pObject, const char *pszKey, uint32 *plOut)
{
    const SModJson *pValue = ModJsonGet(pObject, pszKey);
    if (!pValue)
        return JSON_FIELD_ABSENT;
    if (pValue->eType != MOD_JSON_NUMBER)
        return JSON_FIELD_BAD;
    const double dValue = pValue->fValue;
    if (!(dValue >= 0.0 && dValue <= 4294967295.0) || dValue != SDL_floor(dValue))
        return JSON_FIELD_BAD;
    *plOut = static_cast<uint32>(dValue);
    return JSON_FIELD_OK;
}

static bool JsonUIntOr(const SModJson *pObject, const char *pszKey, uint32 lDefault, uint32 *plOut)
{
    const EJsonField eField = JsonUInt(pObject, pszKey, plOut);
    if (eField == JSON_FIELD_ABSENT)
        *plOut = lDefault;
    return eField != JSON_FIELD_BAD;
}

static uint32 TypeComponentCount(const char *pszType)
{
    if (!pszType)
        return 0;
    if (SDL_strcmp(pszType, "SCALAR") == 0)
        return 1;
    if (SDL_strcmp(pszType, "VEC2") == 0)
        return 2;
    if (SDL_strcmp(pszType, "VEC3") == 0)
        return 3;
    if (SDL_strcmp(pszType, "VEC4") == 0)
        return 4;
    return 0;
}

static uint32 ComponentByteSize(uint32 lCompType)
{
    switch (lCompType) {
    case GLTF_COMP_BYTE:
    case GLTF_COMP_UBYTE:
        return 1;
    case GLTF_COMP_SHORT:
    case GLTF_COMP_USHORT:
        return 2;
    case GLTF_COMP_UINT:
    case GLTF_COMP_FLOAT:
        return 4;
    default:
        return 0;
    }
}

// A bufferView of the GLB's own buffer, inside the BIN chunk.
static bool ResolveView(const SGlbDocument &Doc, uint32 lViewIndex, uint32 *plOffset, uint32 *plLength, uint32 *plStride)
{
    if (!Doc.pViews || Doc.pViews->eType != MOD_JSON_ARRAY || lViewIndex >= Doc.pViews->lCount)
        return false;
    const SModJson *pView = Doc.pViews->ppItems[lViewIndex];
    if (!pView || pView->eType != MOD_JSON_OBJECT)
        return false;
    uint32 lBuffer = 0;
    if (!JsonUIntOr(pView, "buffer", 0, &lBuffer) || lBuffer != 0)
        return false;
    if (!JsonUIntOr(pView, "byteOffset", 0, plOffset) || JsonUInt(pView, "byteLength", plLength) != JSON_FIELD_OK ||
        !JsonUIntOr(pView, "byteStride", 0, plStride)) {
        return false;
    }
    return *plLength > 0 && static_cast<uint64>(*plOffset) + *plLength <= Doc.lBinSize;
}

static bool ResolveAccessor(const SGlbDocument &Doc, uint32 lIndex, SAccessorView *pOut)
{
    if (!Doc.pAccessors || Doc.pAccessors->eType != MOD_JSON_ARRAY || lIndex >= Doc.pAccessors->lCount)
        return false;
    const SModJson *pAcc = Doc.pAccessors->ppItems[lIndex];
    if (!pAcc || pAcc->eType != MOD_JSON_OBJECT || ModJsonGet(pAcc, "sparse"))
        return false;
    uint32 lViewIndex = 0;
    uint32 lViewOffset = 0;
    uint32 lViewLength = 0;
    uint32 lViewStride = 0;
    uint32 lAccOffset = 0;
    uint32 lCount = 0;
    uint32 lCompType = 0;
    if (JsonUInt(pAcc, "bufferView", &lViewIndex) != JSON_FIELD_OK ||
        !ResolveView(Doc, lViewIndex, &lViewOffset, &lViewLength, &lViewStride) ||
        !JsonUIntOr(pAcc, "byteOffset", 0, &lAccOffset) || JsonUInt(pAcc, "count", &lCount) != JSON_FIELD_OK ||
        JsonUInt(pAcc, "componentType", &lCompType) != JSON_FIELD_OK) {
        return false;
    }
    const uint32 lComps = TypeComponentCount(ModJsonString(pAcc, "type", ""));
    const uint32 lElemSize = ComponentByteSize(lCompType) * lComps;
    if (!lCount || !lElemSize)
        return false;
    if (lViewStride && (lViewStride < lElemSize || lViewStride > GLTF_MAX_STRIDE))
        return false;
    const uint32 lStride = lViewStride ? lViewStride : lElemSize;
    // The last element must end inside the view (which is inside the BIN chunk).
    const uint64 lEnd = static_cast<uint64>(lAccOffset) + static_cast<uint64>(lCount - 1) * lStride + lElemSize;
    if (lEnd > lViewLength)
        return false;
    pOut->pData = Doc.pBin + lViewOffset + lAccOffset;
    pOut->lCount = lCount;
    pOut->lStride = lStride;
    pOut->lCompType = lCompType;
    pOut->lComponents = lComps;
    return true;
}

// An attribute or the indices of a primitive: absent, valid, or naming an
// accessor that does not hold up.
static EJsonField ResolveMember(const SGlbDocument &Doc, const SModJson *pObject, const char *pszKey, SAccessorView *pOut)
{
    uint32 lIndex = 0;
    const EJsonField eField = JsonUInt(pObject, pszKey, &lIndex);
    if (eField != JSON_FIELD_OK)
        return eField;
    return ResolveAccessor(Doc, lIndex, pOut) ? JSON_FIELD_OK : JSON_FIELD_BAD;
}

static uint32 ReadIndex(const SAccessorView &Idx, uint32 k)
{
    const uint8 *pSrc = Idx.pData + static_cast<size_t>(k) * Idx.lStride;
    if (Idx.lCompType == GLTF_COMP_UBYTE)
        return pSrc[0];
    if (Idx.lCompType == GLTF_COMP_USHORT)
        return PortReadU16LE(pSrc);
    return PortReadU32LE(pSrc);
}

// Scales a 0..1 float to a byte; NaN and negatives are 0.
static uint8 UnitToByte(float fValue, float fScale, float fRound)
{
    if (!(fValue > 0.0f))
        return 0;
    const float fClamped = fValue < 1.0f ? fValue : 1.0f;
    return static_cast<uint8>(fClamped * fScale + fRound);
}

bool ModGlbSplitChunks(const uint8 *pBytes, size_t lSize, const uint8 **ppJson, uint32 *plJsonSize,
    const uint8 **ppBin, uint32 *plBinSize)
{
    *ppJson = 0;
    *ppBin = 0;
    *plJsonSize = 0;
    *plBinSize = 0;
    if (!pBytes || lSize < GLB_HEADER_SIZE + GLB_CHUNK_HEADER_SIZE)
        return false;
    if (PortReadU32LE(pBytes) != GLB_MAGIC || PortReadU32LE(pBytes + 4) != GLB_VERSION)
        return false;
    size_t lOff = GLB_HEADER_SIZE;
    while (lOff + GLB_CHUNK_HEADER_SIZE <= lSize) {
        const uint32 lChunkLen = PortReadU32LE(pBytes + lOff);
        const uint32 lChunkType = PortReadU32LE(pBytes + lOff + 4);
        lOff += GLB_CHUNK_HEADER_SIZE;
        if (lChunkLen > lSize - lOff)
            break;
        if (lChunkType == GLB_CHUNK_JSON && !*ppJson) {
            *ppJson = pBytes + lOff;
            *plJsonSize = lChunkLen;
        } else if (lChunkType == GLB_CHUNK_BIN && !*ppBin) {
            *ppBin = pBytes + lOff;
            *plBinSize = lChunkLen;
        }
        lOff += lChunkLen;
    }
    return *ppJson && *ppBin;
}

void ModGlbFreeMesh(SPrimDecodeMesh *pMesh)
{
    if (!pMesh)
        return;
    SDL_free(pMesh->pSubMeshes);
    SDL_free(pMesh->pVertices);
    SDL_free(pMesh->pIndices);
    SDL_free(pMesh->pKeyVertices);
    SDL_zero(*pMesh);
}

// Resolves one primitive. Returns false when it names something invalid (the
// whole model is then refused); *pbUse is false for a primitive that is
// simply skipped (no attributes, no float positions).
static bool CheckPrimitive(const SGlbDocument &Doc, const SModJson *pPrim, SGlbPrimitive *pOut, bool *pbUse)
{
    SDL_zero(*pOut);
    *pbUse = false;
    const SModJson *pAttrs = ModJsonGet(pPrim, "attributes");
    if (!pAttrs || pAttrs->eType != MOD_JSON_OBJECT)
        return true;
    const EJsonField ePos = ResolveMember(Doc, pAttrs, "POSITION", &pOut->Pos);
    if (ePos == JSON_FIELD_BAD)
        return false;
    if (ePos == JSON_FIELD_ABSENT || pOut->Pos.lCompType != GLTF_COMP_FLOAT || pOut->Pos.lComponents < 3)
        return true;
    const uint32 lCount = pOut->Pos.lCount;
    // One primitive past the model's limits refuses the model before any of
    // its data is read: the index check below reads every index, and 256
    // primitives could share one huge accessor.
    if (lCount > MOD_GLB_MAX_VERTICES)
        return false;
    // A NaN or infinite position would reach the bounds and, for a solid
    // prop, 47's position (ModPropsResolveCollision).
    for (uint32 v = 0; v < lCount; v++) {
        float vPos[3];
        SDL_memcpy(vPos, pOut->Pos.pData + static_cast<size_t>(v) * pOut->Pos.lStride, sizeof(vPos));
        if (SDL_isnan(vPos[0]) || SDL_isnan(vPos[1]) || SDL_isnan(vPos[2]) || SDL_isinf(vPos[0]) || SDL_isinf(vPos[1]) ||
            SDL_isinf(vPos[2]))
            return false;
    }
    const EJsonField eNorm = ResolveMember(Doc, pAttrs, "NORMAL", &pOut->Norm);
    const EJsonField eUv = ResolveMember(Doc, pAttrs, "TEXCOORD_0", &pOut->Uv);
    const EJsonField eCol = ResolveMember(Doc, pAttrs, "COLOR_0", &pOut->Col);
    const EJsonField eJoints = ResolveMember(Doc, pAttrs, "JOINTS_0", &pOut->Joints);
    const EJsonField eWeights = ResolveMember(Doc, pAttrs, "WEIGHTS_0", &pOut->Weights);
    if (eNorm == JSON_FIELD_BAD || eUv == JSON_FIELD_BAD || eCol == JSON_FIELD_BAD || eJoints == JSON_FIELD_BAD ||
        eWeights == JSON_FIELD_BAD) {
        return false;
    }
    pOut->bHasNorm = eNorm == JSON_FIELD_OK && pOut->Norm.lCompType == GLTF_COMP_FLOAT && pOut->Norm.lComponents >= 3 &&
        pOut->Norm.lCount == lCount;
    pOut->bHasUv = eUv == JSON_FIELD_OK && pOut->Uv.lCompType == GLTF_COMP_FLOAT && pOut->Uv.lComponents >= 2 &&
        pOut->Uv.lCount == lCount;
    pOut->bHasCol = eCol == JSON_FIELD_OK && pOut->Col.lComponents >= 3 && pOut->Col.lCount == lCount &&
        (pOut->Col.lCompType == GLTF_COMP_FLOAT || pOut->Col.lCompType == GLTF_COMP_UBYTE);
    pOut->bHasSkin = eJoints == JSON_FIELD_OK && eWeights == JSON_FIELD_OK && pOut->Joints.lComponents == 4 &&
        pOut->Joints.lCount == lCount &&
        (pOut->Joints.lCompType == GLTF_COMP_UBYTE || pOut->Joints.lCompType == GLTF_COMP_USHORT) &&
        pOut->Weights.lComponents == 4 && pOut->Weights.lCount == lCount &&
        (pOut->Weights.lCompType == GLTF_COMP_FLOAT || pOut->Weights.lCompType == GLTF_COMP_UBYTE);
    const EJsonField eIdx = ResolveMember(Doc, pPrim, "indices", &pOut->Idx);
    if (eIdx == JSON_FIELD_BAD)
        return false;
    if (eIdx == JSON_FIELD_OK) {
        const uint32 lType = pOut->Idx.lCompType;
        if (pOut->Idx.lComponents != 1 || (lType != GLTF_COMP_UBYTE && lType != GLTF_COMP_USHORT && lType != GLTF_COMP_UINT) ||
            pOut->Idx.lCount > MOD_GLB_MAX_INDICES)
            return false;
        for (uint32 k = 0; k < pOut->Idx.lCount; k++) {
            if (ReadIndex(pOut->Idx, k) >= lCount)
                return false;
        }
        pOut->bHasIdx = true;
    }
    *pbUse = true;
    return true;
}

static void FillVertex(const SGlbPrimitive &P, uint32 v, SPrimDecodeVertex &Dst, float *vMin, float *vMax)
{
    const size_t lVert = v;
    SDL_memcpy(Dst.vPosition, P.Pos.pData + lVert * P.Pos.lStride, 12);
    for (int a = 0; a < 3; a++) {
        if (Dst.vPosition[a] < vMin[a])
            vMin[a] = Dst.vPosition[a];
        if (Dst.vPosition[a] > vMax[a])
            vMax[a] = Dst.vPosition[a];
    }
    if (P.bHasNorm) {
        SDL_memcpy(Dst.vNormal, P.Norm.pData + lVert * P.Norm.lStride, 12);
    } else {
        Dst.vNormal[0] = 0.0f;
        Dst.vNormal[1] = 1.0f;
        Dst.vNormal[2] = 0.0f;
    }
    if (P.bHasUv)
        SDL_memcpy(Dst.vUV, P.Uv.pData + lVert * P.Uv.lStride, 8);
    if (P.bHasCol && P.Col.lCompType == GLTF_COMP_FLOAT) {
        float af[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        SDL_memcpy(af, P.Col.pData + lVert * P.Col.lStride, P.Col.lComponents * 4);
        for (int c = 0; c < 4; c++)
            Dst.aColor[c] = UnitToByte(af[c], 128.0f, 0.0f);
    } else if (P.bHasCol) {
        const uint8 *pSrc = P.Col.pData + lVert * P.Col.lStride;
        Dst.aColor[0] = static_cast<uint8>(pSrc[0] >> 1);
        Dst.aColor[1] = static_cast<uint8>(pSrc[1] >> 1);
        Dst.aColor[2] = static_cast<uint8>(pSrc[2] >> 1);
        Dst.aColor[3] = P.Col.lComponents >= 4 ? static_cast<uint8>(pSrc[3] >> 1) : 128;
    } else {
        Dst.aColor[0] = 128;
        Dst.aColor[1] = 128;
        Dst.aColor[2] = 128;
        Dst.aColor[3] = 128;
    }
    if (P.bHasSkin) {
        const uint8 *pJ = P.Joints.pData + lVert * P.Joints.lStride;
        for (int b = 0; b < 4; b++) {
            const uint32 j = P.Joints.lCompType == GLTF_COMP_USHORT ? PortReadU16LE(pJ + b * 2) : pJ[b];
            Dst.aBoneIndex[b] = static_cast<uint8>(j < 255 ? j : 0);
        }
        const uint8 *pW = P.Weights.pData + lVert * P.Weights.lStride;
        if (P.Weights.lCompType == GLTF_COMP_FLOAT) {
            float aw[4];
            SDL_memcpy(aw, pW, 16);
            for (int b = 0; b < 4; b++)
                Dst.aBoneWeight[b] = UnitToByte(aw[b], 255.0f, 0.5f);
        } else {
            SDL_memcpy(Dst.aBoneWeight, pW, 4);
        }
    } else {
        Dst.aBoneIndex[0] = 0;
        Dst.aBoneWeight[0] = 255;
    }
}

bool ModGlbParseMesh(const uint8 *pBytes, size_t lSize, const SPrimDecodeSubMesh *pFallbackSub,
    SPrimDecodeMesh *pOut, float *pBoundsMin, float *pBoundsMax)
{
    if (!pOut)
        return false;
    SDL_zero(*pOut);
    const uint8 *pJsonData = 0;
    const uint8 *pBinData = 0;
    uint32 lJsonLen = 0;
    uint32 lBinLen = 0;
    if (!ModGlbSplitChunks(pBytes, lSize, &pJsonData, &lJsonLen, &pBinData, &lBinLen))
        return false;
    SModJson *pRoot = ModJsonParse(reinterpret_cast<const char *>(pJsonData), lJsonLen);
    if (!pRoot || pRoot->eType != MOD_JSON_OBJECT) {
        ModJsonFree(pRoot);
        return false;
    }
    SGlbDocument Doc;
    Doc.pRoot = pRoot;
    Doc.pAccessors = ModJsonGet(pRoot, "accessors");
    Doc.pViews = ModJsonGet(pRoot, "bufferViews");
    Doc.pBin = pBinData;
    Doc.lBinSize = lBinLen;
    const SModJson *pMeshes = ModJsonGet(pRoot, "meshes");
    const SModJson *pPrims = 0;
    if (pMeshes && pMeshes->eType == MOD_JSON_ARRAY && pMeshes->lCount > 0)
        pPrims = ModJsonGet(pMeshes->ppItems[0], "primitives");
    if (!pPrims || pPrims->eType != MOD_JSON_ARRAY || pPrims->lCount == 0 || pPrims->lCount > MOD_GLB_MAX_PRIMITIVES) {
        ModJsonFree(pRoot);
        return false;
    }

    SGlbPrimitive *pChecked = static_cast<SGlbPrimitive *>(SDL_calloc(pPrims->lCount, sizeof(SGlbPrimitive)));
    if (!pChecked) {
        ModJsonFree(pRoot);
        return false;
    }
    uint32 lUsed = 0;
    uint64 lTotalVerts = 0;
    uint64 lTotalIndices = 0;
    bool bValid = true;
    for (uint32 i = 0; i < pPrims->lCount && bValid; i++) {
        bool bUse = false;
        SGlbPrimitive &P = pChecked[lUsed];
        bValid = CheckPrimitive(Doc, pPrims->ppItems[i], &P, &bUse);
        if (!bValid || !bUse)
            continue;
        lTotalVerts += P.Pos.lCount;
        lTotalIndices += P.bHasIdx ? P.Idx.lCount : P.Pos.lCount;
        bValid = lTotalVerts <= MOD_GLB_MAX_VERTICES && lTotalIndices <= MOD_GLB_MAX_INDICES;
        lUsed++;
    }
    if (!bValid || !lUsed || !lTotalVerts || !lTotalIndices) {
        SDL_free(pChecked);
        ModJsonFree(pRoot);
        return false;
    }

    pOut->pSubMeshes = static_cast<SPrimDecodeSubMesh *>(SDL_calloc(lUsed, sizeof(SPrimDecodeSubMesh)));
    pOut->pVertices = static_cast<SPrimDecodeVertex *>(SDL_calloc(static_cast<size_t>(lTotalVerts), sizeof(SPrimDecodeVertex)));
    pOut->pIndices = static_cast<uint16 *>(SDL_calloc(static_cast<size_t>(lTotalIndices), sizeof(uint16)));
    pOut->pKeyVertices = static_cast<SPrimDecodeVertex *>(SDL_calloc(1, sizeof(SPrimDecodeVertex)));
    if (!pOut->pSubMeshes || !pOut->pVertices || !pOut->pIndices || !pOut->pKeyVertices) {
        ModGlbFreeMesh(pOut);
        SDL_free(pChecked);
        ModJsonFree(pRoot);
        return false;
    }

    float vMin[3] = { 1e9f, 1e9f, 1e9f };
    float vMax[3] = { -1e9f, -1e9f, -1e9f };
    uint32 lVertCursor = 0;
    uint32 lIdxCursor = 0;
    for (uint32 i = 0; i < lUsed; i++) {
        const SGlbPrimitive &P = pChecked[i];
        SPrimDecodeSubMesh &Sub = pOut->pSubMeshes[i];
        if (pFallbackSub)
            Sub = *pFallbackSub;
        else
            SDL_zero(Sub);
        Sub.lFirstVertex = lVertCursor;
        Sub.lNrVertices = P.Pos.lCount;
        Sub.lFirstIndex = lIdxCursor;
        Sub.lFlags = (P.bHasNorm ? PRIMDECODE_NORMALS : 0) | (P.bHasUv ? PRIMDECODE_UVS : 0) |
            (P.bHasSkin ? PRIMDECODE_BONES : 0) | PRIMDECODE_COLORS;
        if (Sub.fUVScale == 0.0f)
            Sub.fUVScale = 1.0f;
        for (uint32 v = 0; v < P.Pos.lCount; v++)
            FillVertex(P, v, pOut->pVertices[lVertCursor + v], vMin, vMax);
        // Every index was checked against the primitive's vertex count, and
        // the vertex total is at most MOD_GLB_MAX_VERTICES, so the sums fit.
        if (P.bHasIdx) {
            Sub.lNrIndices = P.Idx.lCount;
            for (uint32 k = 0; k < P.Idx.lCount; k++)
                pOut->pIndices[lIdxCursor + k] = static_cast<uint16>(lVertCursor + ReadIndex(P.Idx, k));
        } else {
            Sub.lNrIndices = P.Pos.lCount;
            for (uint32 k = 0; k < P.Pos.lCount; k++)
                pOut->pIndices[lIdxCursor + k] = static_cast<uint16>(lVertCursor + k);
        }
        lIdxCursor += Sub.lNrIndices;
        lVertCursor += P.Pos.lCount;
    }
    SDL_free(pChecked);
    ModJsonFree(pRoot);
    pOut->Used.lNrSubMeshes = lUsed;
    pOut->Used.lNrVertices = lVertCursor;
    pOut->Used.lNrIndices = lIdxCursor;
    pOut->Capacity = pOut->Used;
    if (pBoundsMin)
        SDL_memcpy(pBoundsMin, vMin, 12);
    if (pBoundsMax)
        SDL_memcpy(pBoundsMax, vMax, 12);
    return true;
}

bool ModGlbFindEmbeddedImage(const uint8 *pBytes, size_t lSize, const uint8 **ppImage, size_t *plImageSize)
{
    *ppImage = 0;
    *plImageSize = 0;
    const uint8 *pJsonData = 0;
    const uint8 *pBinData = 0;
    uint32 lJsonLen = 0;
    uint32 lBinLen = 0;
    if (!ModGlbSplitChunks(pBytes, lSize, &pJsonData, &lJsonLen, &pBinData, &lBinLen))
        return false;
    SModJson *pRoot = ModJsonParse(reinterpret_cast<const char *>(pJsonData), lJsonLen);
    if (!pRoot || pRoot->eType != MOD_JSON_OBJECT) {
        ModJsonFree(pRoot);
        return false;
    }
    SGlbDocument Doc;
    SDL_zero(Doc);
    Doc.pRoot = pRoot;
    Doc.pViews = ModJsonGet(pRoot, "bufferViews");
    Doc.pBin = pBinData;
    Doc.lBinSize = lBinLen;
    const SModJson *pImages = ModJsonGet(pRoot, "images");
    bool bFound = false;
    if (pImages && pImages->eType == MOD_JSON_ARRAY && pImages->lCount > 0) {
        uint32 lViewIndex = 0;
        uint32 lOffset = 0;
        uint32 lLength = 0;
        uint32 lStride = 0;
        if (JsonUInt(pImages->ppItems[0], "bufferView", &lViewIndex) == JSON_FIELD_OK &&
            ResolveView(Doc, lViewIndex, &lOffset, &lLength, &lStride)) {
            *ppImage = pBinData + lOffset;
            *plImageSize = lLength;
            bFound = true;
        }
    }
    ModJsonFree(pRoot);
    return bFound;
}

bool ModGlbPngSizeAllowed(const uint8 *pPng, size_t lSize, uint32 *plWidth, uint32 *plHeight)
{
    static const uint8 s_aSignature[8] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n' };
    if (!pPng || lSize < PNG_IHDR_END || SDL_memcmp(pPng, s_aSignature, sizeof(s_aSignature)) != 0 ||
        SDL_memcmp(pPng + 12, "IHDR", 4) != 0) {
        return false;
    }
    const uint32 lWidth = PortReadU32BE(pPng + 16);
    const uint32 lHeight = PortReadU32BE(pPng + 20);
    if (plWidth)
        *plWidth = lWidth;
    if (plHeight)
        *plHeight = lHeight;
    return lWidth > 0 && lHeight > 0 && lWidth <= MOD_GLB_MAX_TEXTURE_SIZE && lHeight <= MOD_GLB_MAX_TEXTURE_SIZE;
}
