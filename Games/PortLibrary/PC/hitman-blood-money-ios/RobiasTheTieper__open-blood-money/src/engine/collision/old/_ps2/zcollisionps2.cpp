#include "engine/collision/old/_ps2/zcollisionps2.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/_ps2/packedstrip.h"
#include "engine/system/debugbreak.h"
#include "engine/fysix/rigidbody.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"

// Original assembly in engine/drawing/old/_ps2/coliasmps2.s. Each one walks a
// packed vertex block: three base values, lNrDeltas packed deltas to skip, then
// lNrEntries unpacked vertices scaled by fScale.
extern "C" void UnpackVerticesFromStrip8Asm(const char *pPackedVertices, float *pDest, uint32 lNrDeltas, uint32 lNrEntries, float fScale);
extern "C" void UnpackVerticesFromStrip16Asm(const char *pPackedVertices, float *pDest, uint32 lNrDeltas, uint32 lNrEntries, float fScale);

// 0x001553f0: ZCollisionPS2::ZCollisionPS2 (52 bytes)
ZCollisionPS2::ZCollisionPS2(bool bPackEnabled) : ZCollisionBase(bPackEnabled) {}

// 0x00155424: ZCollisionPS2::~ZCollisionPS2 (36 bytes)
ZCollisionPS2::~ZCollisionPS2() {}

// 0x00155448: ZCollisionPS2::~ZCollisionPS2 (52 bytes)

enum {
    STRIP_ID_ENTRY_COUNT_MASK = 0xffff,
    STRIP_ID_ENTRY_OFFSET_SHIFT = 16,
    STRIP_ID_CHUNK_SHIFT = 24,
    STRIP_ID_CHUNK_MASK = 0x7f,
    STRIP_ID_WINDING_SHIFT = 31
};

static const uint32 STRIP_ID_REVERSED = 0x80000000;
static const uint32 FLOAT_MAGNITUDE_MASK = 0x7fffffff;
static const uint32 FLOAT_ONE_BITS = 0x3f800000;
static const uint32 FLOAT_SIGN_SHIFT = 31;

// 0x0015547c: ZCollisionPS2::GetColiBits (52 bytes)
uint32 ZCollisionPS2::GetColiBits(const STempStripsUniqueId *pId) const {
    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(ResolvePrim(pId->lIdHi));
    return pStrips->lColiBits;
}

static inline uint32 FloatBits(float fValue) {
    return *reinterpret_cast<uint32 *>(&fValue);
}

// 0x001554b0: ZCollisionPS2::GetStripVerticesFromId (764 bytes)
char *ZCollisionPS2::GetStripVerticesFromId(ZRawStrip *pRawStrips, const STempStripsUniqueId *pId, uint32 lColiMask, const float *m0, const float *p0, const float *s0) const {
    uint32 lSubPrim = pId->lIdHi;
    if ((static_cast<const SPrimStrips *>(ResolvePrim(lSubPrim))->lColiBits & lColiMask) == 0) {
        return reinterpret_cast<char *>(pRawStrips);
    }
    uint32 lNrEntries;
    bool bDirection;
    float VerticesUnpack[VERTEXUNPACK_NR_FLOATS];
    uint32 aRejected[STRIP_MAX_NR_VERTICES];
    GetVerticesFromId(VerticesUnpack, pId, &lNrEntries, &bDirection);
    float *pVertices = VerticesUnpack;
    uint32 lStripLength = lNrEntries + 2;
    uint32 a;
    for (a = 0; a != lStripLength; a++) {
        vsub(pVertices, p0);
        vmtmul(pVertices, m0);
        aRejected[a] = 0;
        uint32 d = FloatBits(pVertices[0] / s0[0]);
        aRejected[a] |= (d & FLOAT_MAGNITUDE_MASK) > FLOAT_ONE_BITS ? 1 << (d >> FLOAT_SIGN_SHIFT) : 0;
        d = FloatBits(pVertices[1] / s0[1]);
        aRejected[a] |= (d & FLOAT_MAGNITUDE_MASK) > FLOAT_ONE_BITS ? 1 << ((d >> FLOAT_SIGN_SHIFT) + 2) : 0;
        d = FloatBits(pVertices[2] / s0[2]);
        aRejected[a] |= (d & FLOAT_MAGNITUDE_MASK) > FLOAT_ONE_BITS ? 1 << ((d >> FLOAT_SIGN_SHIFT) + 4) : 0;
        pVertices += 4;
    }
    float *pVerticesDest = reinterpret_cast<float *>(pRawStrips + 1);
    lStripLength = 0;
    pVertices = VerticesUnpack;
    for (a = 0; a < lNrEntries; a++) {
        uint32 iRejected = aRejected[a] & aRejected[a + 1] & aRejected[a + 2];
        if (!iRejected) {
            if (a & 1) {
                v3copy(pVerticesDest, pVertices);
                v3copy(pVerticesDest + 3, pVertices + 8);
                v3copy(pVerticesDest + 6, pVertices + 4);
            } else {
                v3copy(pVerticesDest, pVertices);
                v3copy(pVerticesDest + 3, pVertices + 4);
                v3copy(pVerticesDest + 6, pVertices + 8);
            }
            pVerticesDest += 9;
            lStripLength++;
        }
        pVertices += 4;
    }
    pRawStrips->m_lTriangleStartNr = 0;
    pRawStrips->m_HitCache.lIdHi = pId->lIdHi;
    pRawStrips->m_HitCache.lIdLo = pId->lIdLo;
    pRawStrips->m_lLength = lStripLength | ZRAWSTRIP_TRIANGLE_LIST;
    return reinterpret_cast<char *>(pVerticesDest);
}

// 0x001557ac: ZCollisionPS2::CheckLineCollision (216 bytes)
bool ZCollisionPS2::CheckLineCollision(const STempStripsUniqueId *pStripId, const float *vLineStart, const float *vLineDirection, bool bTwoSided, uint32 lColiMask) const {
    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(ResolvePrim(pStripId->lIdHi));
    if ((pStrips->lColiBits & lColiMask) == 0) {
        return false;
    }
    bool bDirection;
    float VerticesUnpack[VERTEXUNPACK_NR_FLOATS];
    uint32 lNrEntries;
    GetVerticesFromId(VerticesUnpack, pStripId, &lNrEntries, &bDirection);
    if (lNrEntries + 2 >= STRIP_MAX_NR_VERTICES) {
        ZDebugBreak();
    }
    return CheckSubStripLineCollision(VerticesUnpack, lNrEntries, bDirection, vLineStart, vLineDirection, bTwoSided);
}

// 0x00155884: ZCollisionPS2::CalcLineCollision (100 bytes)
bool ZCollisionPS2::CalcLineCollision(SExtendedImpactInfo *pImpact, uint32 lPrim, const float *vLineStart, const float *vLineDirection, bool bTwoSided, uint32 lColiMask) const {
    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(ResolvePrim(lPrim));
    STempStripsUniqueId StripId;
    StripId.lIdHi = lPrim;
    StripId.lIdLo = pStrips->lNrEntries;
    return CalcLineCollision(pImpact, &StripId, vLineStart, vLineDirection, bTwoSided, lColiMask);
}

// 0x001558e8: ZCollisionPS2::CalcLineCollision (288 bytes)
bool ZCollisionPS2::CalcLineCollision(SExtendedImpactInfo *pImpact, const STempStripsUniqueId *pStripId, const float *vLineStart, const float *vLineDirection, bool bTwoSided, uint32 lColiMask) const {
    const SPrimStrips *pStrips = static_cast<const SPrimStrips *>(ResolvePrim(pStripId->lIdHi));
    if ((pStrips->lColiBits & lColiMask) == 0) {
        return false;
    }
    bool bDirection;
    float VerticesUnpack[VERTEXUNPACK_NR_FLOATS];
    uint32 lNrEntries;
    GetVerticesFromId(VerticesUnpack, pStripId, &lNrEntries, &bDirection);
    if (lNrEntries + 2 >= STRIP_MAX_NR_VERTICES) {
        ZDebugBreak();
    }
    if (CalcSubStripLineCollision(pImpact, VerticesUnpack, lNrEntries, bDirection, vLineStart, vLineDirection, bTwoSided)) {
        // The hit cache names the triangle as a three-entry sub-strip of the prim.
        pImpact->m_HitCache.lIdHi = pStripId->lIdHi;
        pImpact->m_HitCache.lIdLo = (pImpact->lTriangleNr << STRIP_ID_ENTRY_OFFSET_SHIFT) | 3;
        return true;
    }
    return false;
}

// 0x00155a08: ZCollisionPS2::CalcLineColi (44 bytes)
bool ZCollisionPS2::CalcLineColi(SExtendedImpactInfo *pImpact, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask, bool bCheckStatic, bool bCheckDynamic) const {
    return CalcLineColi_(pImpact, eGTT, vPos, vVect, bBothSides, GeomConMask, bCheckStatic, bCheckDynamic);
}

// 0x00155a34: ZCollisionPS2::CheckSphereCollision (600 bytes)
bool ZCollisionPS2::CheckSphereCollision(uint32 lPrim, uint8 lColiMask, const float *vSpherePosition, const float *vSphereMatrix, const float *vSphereDimensions) const {
    M33 vScaledSphereMatrix;
    vscalar(&vScaledSphereMatrix[6], &vSphereMatrix[6], 1.0f / vSphereDimensions[0]);
    vscalar(&vScaledSphereMatrix[3], &vSphereMatrix[3], 1.0f / vSphereDimensions[1]);
    vscalar(&vScaledSphereMatrix[0], &vSphereMatrix[0], 1.0f / vSphereDimensions[2]);
    while (lPrim) {
        const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(ResolvePrim(lPrim));
        lPrim = pStrips->lNextPrim;
        if ((pStrips->lColiBits & lColiMask) != 0) {
            const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
            float VerticesUnpack[2048];
            static_cast<ZPrimControlPS2 *>(g_pRenderDll->m_pPrimControl)->UnpackVertices(VerticesUnpack, pStrips);
            float *pVertices = VerticesUnpack;
            uint32 c;
            for (c = 0; c != pStrips->lNrChunks; c++) {
                uint32 lNrStrips = pPrimChunks->m_lNrStrips;
                uint32 lElems = pPrimChunks->m_lNrElems;
                const uint8 *pLengths = reinterpret_cast<const uint8 *>(ResolvePrim(pPrimChunks->m_lLengths));
                float *pCurrentVertice = pVertices;
                for (uint32 a = 0; a != lNrStrips; a++) {
                    uint32 lStripLength = pLengths[a];
                    for (uint32 b = 0; b != lStripLength - 2; b++) {
                        if (PolySphColl(vSpherePosition, vScaledSphereMatrix, pCurrentVertice, pCurrentVertice + 4, pCurrentVertice + 8)) {
                            return true;
                        }
                        pCurrentVertice += 4;
                    }
                    pCurrentVertice += 8;
                }
                pVertices += lElems * 4;
                pPrimChunks++;
            }
        }
    }
    return false;
}

// 0x00155c8c: ZCollisionPS2::GetPrimFromStripUniqueId (8 bytes)
uint32 ZCollisionPS2::GetPrimFromStripUniqueId(const STempStripsUniqueId *pStrips) const {
    return pStrips->lIdHi;
}

// 0x00155c94: ZCollisionPS2::GetStripsFromPrim (728 bytes)
STempStrips *ZCollisionPS2::GetStripsFromPrim(uint32 lPrimId) {
    SPrimStripsPS2 *pStrips = static_cast<SPrimStripsPS2 *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(lPrimId)));
    if (pStrips->lType != PRIMTYPE_STRIPS && pStrips->lType != PRIMTYPE_STRIPS_DOT3) {
        return 0;
    }
    STempStrips *pTopStrip = 0;
    uint32 lSubPrimId = lPrimId;
    while (pStrips) {
        STempStrips *pNewStrips = new STempStrips;
        memset(pNewStrips, 0, sizeof(STempStrips));
        pNewStrips->pNext = pTopStrip;
        pTopStrip = pNewStrips;
        pNewStrips->lNrEntries = pStrips->lNrEntries;
        ZPrimChunk *pPrimChunks = static_cast<ZPrimChunk *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(pStrips->lPrimChunks)));
        uint32 lTotalNrStrips = 0;
        uint32 a;
        for (a = 0; a != pStrips->lNrChunks; a++) {
            lTotalNrStrips += pPrimChunks[a].m_lNrStrips;
        }
        pNewStrips->pVertices = new float[pStrips->lNrEntries * 3];
        pNewStrips->pUniqueId = new STempStripsUniqueId[pStrips->lNrEntries];
        pNewStrips->lNrStrips = lTotalNrStrips;
        pNewStrips->pLengths = new uint32[lTotalNrStrips];
        pNewStrips->lColiBits = pStrips->lColiBits;
        float *pDstVertices = pNewStrips->pVertices;
        float VerticesUnpack[2048];
        static_cast<ZPrimControlPS2 *>(g_pRenderDll->m_pPrimControl)->UnpackVertices(VerticesUnpack, pStrips);
        float *pSrcVertices = VerticesUnpack;
        uint32 lStripNr = 0;
        uint32 lEntryNr = 0;
        if (pStrips->lNrChunks > STRIP_ID_CHUNK_MASK) {
            return 0;
        }
        for (a = 0; a != pStrips->lNrChunks; a++) {
            uint32 lNrStrips = pPrimChunks->m_lNrStrips;
            const uint8 *pLengths = static_cast<const uint8 *>(g_pRenderDll->m_pPrimControl->GetPrimData(pPrimChunks->m_lLengths));
            uint32 lIndexNr = 0;
            for (uint32 b = 0; b != lNrStrips; b++) {
                uint32 lStripIndices = pLengths[b];
                pNewStrips->pLengths[lStripNr++] = lStripIndices;
                for (uint32 d = 0; d != lStripIndices; d++) {
                    pNewStrips->pUniqueId[lEntryNr].lIdHi = lSubPrimId;
                    pNewStrips->pUniqueId[lEntryNr].lIdLo = (a << STRIP_ID_CHUNK_SHIFT) | (lIndexNr << STRIP_ID_ENTRY_OFFSET_SHIFT) | (d << STRIP_ID_WINDING_SHIFT);
                    v3copy(pDstVertices, pSrcVertices);
                    pSrcVertices += 4;
                    pDstVertices += 3;
                    lEntryNr++;
                    lIndexNr++;
                }
            }
            pPrimChunks++;
        }
        lSubPrimId = pStrips->lNextPrim;
        if (lSubPrimId) {
            pStrips = static_cast<SPrimStripsPS2 *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(lSubPrimId)));
        } else {
            pStrips = 0;
        }
    }
    return pTopStrip;
}

// 0x00155f6c: ZCollisionPS2::CreateSubStripId (24 bytes)
void ZCollisionPS2::CreateSubStripId(STempStripsUniqueId *pDest, const STempStripsUniqueId *pSource, uint32 lSubStrip) const {
    uint32 lIdLo = pSource->lIdLo;
    uint32 lIdHi = pSource->lIdHi;
    pDest->lIdLo = lIdLo | lSubStrip;
    pDest->lIdHi = lIdHi;
}

// 0x0043d348: ZCollisionPS2::GetVerticesFromId (348 bytes)
void ZCollisionPS2::GetVerticesFromId(float *pUnpackBuffer, const STempStripsUniqueId *pId, uint32 *pNrEntries, bool *pDirection) const {
    uint32 lSubPrim = pId->lIdHi;
    *pDirection = (pId->lIdLo & STRIP_ID_REVERSED) != 0;
    uint32 lEntryCount = pId->lIdLo & STRIP_ID_ENTRY_COUNT_MASK;
    uint32 lChunkNr = (pId->lIdLo >> STRIP_ID_CHUNK_SHIFT) & STRIP_ID_CHUNK_MASK;
    uint32 lEntryOffset = pId->lEntryOffset;
    const SPrimStripsPS2 *pStrips = static_cast<const SPrimStripsPS2 *>(ResolvePrim(lSubPrim));
    const char *pPackedVertices = reinterpret_cast<const char *>(ResolvePrim(pStrips->lVertices));
    const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(pStrips->lPrimChunks));
    for (uint32 lIndexNr = 0; lIndexNr != lChunkNr; lIndexNr++) {
        pPackedVertices += pPrimChunks->m_lDMAVertexSize * 16;
        pPrimChunks++;
    }
    uint32 lElems = pPrimChunks->m_lNrElems;
    const SPackedStreamHeader *pHeader = reinterpret_cast<const SPackedStreamHeader *>(pPackedVertices);
    int32 lCurrentDelta[4];
    lCurrentDelta[0] = pHeader->initial.x;
    lCurrentDelta[1] = pHeader->initial.y;
    lCurrentDelta[2] = pHeader->initial.z;
    uint64 lStart = pHeader->lUnpackCode;
    uint32 lTag = (lElems << 16) | (lElems + 3) | VIFCODE_UNPACK_V4_8 | VIFCODE_UNPACK_FLG;
    if (lStart == static_cast<uint64>(lTag)) {
        UnpackVerticesFromStrip8Asm(pPackedVertices, pUnpackBuffer, lEntryOffset, lEntryCount, pPrimChunks->m_fVertexScale);
    } else {
        UnpackVerticesFromStrip16Asm(pPackedVertices, pUnpackBuffer, lEntryOffset, lEntryCount, pPrimChunks->m_fVertexScale);
    }
    *pNrEntries = lEntryCount - 2;
}

// 0x0043d4a4: ZCollisionPS2::CalcSubStripLineCollision (400 bytes)
bool ZCollisionPS2::CalcSubStripLineCollision(SExtendedImpactInfo *pImpact, float *pVertices, uint32 lTriangles, bool bDirection, const float *vLineStart, const float *vLineDirection, bool bTwoSided) const {
    float t;
    bool bHit = false;
    for (uint32 a = 0; a < lTriangles; a++) {
        float *pB = bDirection ? pVertices + 8 : pVertices + 4;
        float *pC = bDirection ? pVertices + 4 : pVertices + 8;
        if (IntersectTriangleAndLine(vLineStart, vLineDirection, pVertices, pB, pC, t, bTwoSided)) {
            if (t >= 0.0f && t < pImpact->fPercent && t <= 1.0f) {
                pImpact->fPercent = t;
                bHit = true;
                pImpact->lTriangleNr = a;
                pImpact->vP1[0] = pVertices[0];
                pImpact->vP1[1] = pVertices[1];
                pImpact->vP1[2] = pVertices[2];
                pImpact->vP2[0] = pB[0];
                pImpact->vP2[1] = pB[1];
                pImpact->vP2[2] = pB[2];
                pImpact->vP3[0] = pC[0];
                pImpact->vP3[1] = pC[1];
                pImpact->vP3[2] = pC[2];
            }
        }
        bDirection = !bDirection;
        pVertices += 4;
    }
    if (bHit) {
        vaddscalar(pImpact->vPosition, vLineStart, vLineDirection, pImpact->fPercent);
    }
    return bHit;
}

// 0x0043d634: ZCollisionPS2::CheckSubStripLineCollision (200 bytes)
bool ZCollisionPS2::CheckSubStripLineCollision(float *pVertices, uint32 lNrEntries, bool bDirection, const float *vLineStart, const float *vLineDirection, bool bTwoSided) const {
    float t;
    for (uint32 a = 0; a != lNrEntries; a++) {
        if (bDirection) {
            if (IntersectTriangleAndLine(vLineStart, vLineDirection, pVertices, pVertices + 8, pVertices + 4, t, bTwoSided)) {
                return true;
            }
        } else {
            if (IntersectTriangleAndLine(vLineStart, vLineDirection, pVertices, pVertices + 4, pVertices + 8, t, bTwoSided)) {
                return true;
            }
        }
        bDirection = !bDirection;
        pVertices += 4;
    }
    return false;
}

