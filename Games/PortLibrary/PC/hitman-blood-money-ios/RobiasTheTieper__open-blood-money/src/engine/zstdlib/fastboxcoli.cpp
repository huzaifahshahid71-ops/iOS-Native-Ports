#include "engine/zstdlib/fastboxcoli.h"
#include "engine/system/abs.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/collision/old/zcollisionbaseold.h"

// 0x00111bf8: CalcDeterminant (88 bytes)
float CalcDeterminant(const float *v1, const float *v2, const float *v3) {
    return v1[0] * v2[1] * v3[2] + v1[1] * v2[2] * v3[0] + v1[2] * v2[0] * v3[1]
        - v1[2] * v2[1] * v3[0] - v1[1] * v2[0] * v3[2] - v1[0] * v2[2] * v3[1];
}

// 0x00111c50: Invert3x3System (408 bytes)
bool Invert3x3System(M33 &inv, const M33 &m) {
    float det = CalcDeterminant(m, m + 3, m + 6);
    if (ZAbs(det) < 0.000001f) {
        return false;
    }
    float invdet = 1.0f / det;
    inv[0] = (m[4] * m[8] - m[5] * m[7]) * invdet;
    inv[1] = (m[2] * m[7] - m[1] * m[8]) * invdet;
    inv[2] = (m[1] * m[5] - m[2] * m[4]) * invdet;
    inv[3] = (m[5] * m[6] - m[3] * m[8]) * invdet;
    inv[4] = (m[0] * m[8] - m[2] * m[6]) * invdet;
    inv[5] = (m[2] * m[3] - m[0] * m[5]) * invdet;
    inv[6] = (m[3] * m[7] - m[4] * m[6]) * invdet;
    inv[7] = (m[1] * m[6] - m[0] * m[7]) * invdet;
    inv[8] = (m[0] * m[4] - m[1] * m[3]) * invdet;
    return true;
}

// 0x00111de8: ZFastBoxColi::ZFastBoxColi (140 bytes)
ZFastBoxColi::ZFastBoxColi(float fExtraSpace, int32 lGeomConMask)
    : m_fExtraSpace(fExtraSpace), m_lGeomConMask(lGeomConMask) {
    vreset(m_vCen);
    zmath::vset(m_vSize, -1.0f, -1.0f, -1.0f);
    m_bBoxSet = false;
    m_bExtendedMode = false;
    m_bIgnoreMovingObjects = false;
    m_pFaceList = new REFTAB(0x40, 0x1e);
}

// 0x00111e74: ZFastBoxColi::~ZFastBoxColi (48 bytes)
ZFastBoxColi::~ZFastBoxColi() {
    delete m_pFaceList;
}

// 0x00111ea4: ZFastBoxColi::SetBox (520 bytes)
void ZFastBoxColi::SetBox(const float (&vCen)[3], const float (&m)[9], const float (&vSize)[3], bool bRefresh) {
    m_bBoxSet = true;
    if (!bRefresh) {
        M33 m_local;
        mmtmul(m_local, m, m_m);
        V3 vNewSize_local;
        v3copy(vNewSize_local, vSize);
        TransformBox(m_local, vNewSize_local);
        V3 vNewCen_local;
        v3sub(vNewCen_local, vCen, m_vCen);
        vmtmul(vNewCen_local, m_local);
        V3 vNewMin;
        V3 vNewMax;
        v3sub(vNewMin, vNewCen_local, vNewSize_local);
        v3add(vNewMax, vNewCen_local, vNewSize_local);
        if (-m_vSize[0] <= vNewMin[0] && vNewMax[0] <= m_vSize[0] && -m_vSize[1] <= vNewMin[1] && vNewMax[1] <= m_vSize[1] && -m_vSize[2] <= vNewMin[2] && vNewMax[2] <= m_vSize[2]) {
            return;
        }
    }
    v3copy(m_vCen, vCen);
    mcpy(m_m, m);
    v3copy(m_vSize, vSize);
    V3 vExtra = { m_fExtraSpace, m_fExtraSpace, m_fExtraSpace };
    vadd(m_vSize, vExtra);
    Update();
}

// 0x001120ac: TriangleAABBOverlap (244 bytes)
bool TriangleAABBOverlap(float *pCenter, float *pSize, const float *mat,
    const float *v0_0, const float *v1_0, const float *v2_0) {
    V3 v0;
    V3 v1;
    V3 v2;
    v3sub(v0, v0_0, pCenter);
    v3sub(v1, v1_0, pCenter);
    v3sub(v2, v2_0, pCenter);
    vmtmul(v0, mat);
    vmtmul(v1, mat);
    vmtmul(v2, mat);
    return TriangleAABBOverlap(pSize, v0, v1, v2);
}

// 0x001121a0: ZFastBoxColi::GetFaces (1112 bytes)
void ZFastBoxColi::GetFaces() {
    char pMemBuffer[204800];
    uint32 lNrStrips = 0;
    ZRawStrip *pRawStrips;
    ZCollisionBase::s_pCollisionBase->GetStripsInsideBox(&lNrStrips, pMemBuffer, sizeof(pMemBuffer), m_m, m_vCen, m_vSize,
        m_lGeomConMask, 1, 1, GT_StdObjs);
    m_lNrTrisInAll = 0;
    pRawStrips = reinterpret_cast<ZRawStrip *>(pMemBuffer);
    for (uint32 a = 0; a != lNrStrips; a++) {
        ZBaseGeom *pBaseGeom = pRawStrips->m_pBaseGeom;
        float *pStripVertices = reinterpret_cast<float *>(pRawStrips + 1);
        uint32 lStripLength = pRawStrips->m_lLength;
        bool bIsMesh = false;
        uint32 c;
        if (lStripLength & ZRAWSTRIP_TRIANGLE_LIST) {
            bIsMesh = true;
            lStripLength &= ZRAWSTRIP_COUNT_MASK;
        }
        if (pBaseGeom->GetGeom() && m_bIgnoreMovingObjects && pBaseGeom->GetGeom()->pExData
            && (pBaseGeom->GetGeom()->pExData->_lControl & EXGEOM_MovingObject)) {
            if (bIsMesh) {
                pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices + lStripLength * 9);
            } else {
                pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices + lStripLength * 3);
            }
            continue;
        }
        if (bIsMesh) {
            c = lStripLength * 3;
        } else {
            c = lStripLength;
        }
        for (; c != 0; c--) {
            vmmul(pStripVertices, m_m);
            vadd(pStripVertices, m_vCen);
            pStripVertices += 3;
        }
        pStripVertices = reinterpret_cast<float *>(pRawStrips + 1);
        if (bIsMesh) {
            for (c = 0; c != lStripLength; c++, pStripVertices += 9) {
                if (!vIsEqual(pStripVertices, pStripVertices + 3)
                    && !vIsEqual(pStripVertices, pStripVertices + 6)
                    && !vIsEqual(pStripVertices + 3, pStripVertices + 6)) {
                    AddFace(pBaseGeom, pStripVertices, pStripVertices + 3, pStripVertices + 6);
                }
            }
            pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices);
        } else {
            for (c = 0; c != lStripLength - 2; c++, pStripVertices += 3) {
                if (!vIsEqual(pStripVertices, pStripVertices + 3)
                    && !vIsEqual(pStripVertices, pStripVertices + 6)
                    && !vIsEqual(pStripVertices + 3, pStripVertices + 6)) {
                    if (c & 1) {
                        AddFace(pBaseGeom, pStripVertices + 6, pStripVertices + 3, pStripVertices);
                    } else {
                        AddFace(pBaseGeom, pStripVertices, pStripVertices + 3, pStripVertices + 6);
                    }
                }
            }
            pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices + 6);
        }
    }
}

// 0x001125f8: ZFastBoxColi::AddFace (904 bytes)
void ZFastBoxColi::AddFace(const ZBaseGeom *pBaseGeom, const float *pVert0, const float *pVert1, const float *pVert2) {
    if (!TriangleAABBOverlap(m_vCen, m_vSize, m_m, pVert0, pVert1, pVert2)) {
        return;
    }
    V3 n;
    {
        float edge1[3];
        float edge2[3];
        v3sub(edge1, pVert1, pVert0);
        v3sub(edge2, pVert2, pVert0);
        vcross(n, edge2, edge1);
        if (vnorm(n) < 0.99999f) {
            n[0] = 0.0f;
            n[2] = 0.0f;
            n[1] = 1.0f;
        }
    }
    M33 m;
    M33 m2;
    SFastBoxColiTri sTri;
    bool bOK;
    REF rGeom = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
    v3sub(&m[0], pVert1, pVert0);
    v3sub(&m[3], pVert2, pVert0);
    m[6] = n[0];
    m[7] = n[1];
    m[8] = n[2];
    if (!Invert3x3System(m2, m)) {
        return;
    }
    sTri.m_rGeom = rGeom;
    mcpy(sTri.m_mTri, m2);
    bOK = true;
    v3copy(sTri.m_vTriNorm, n);
    v3copy(sTri.m_avVerts[0], pVert0);
    if (m_bExtendedMode) {
        V3 w1;
        V3 w2;
        v3copy(sTri.m_avVerts[1], pVert1);
        v3copy(sTri.m_avVerts[2], pVert2);
        v3sub(w1, pVert1, pVert0);
        v3sub(w2, pVert2, pVert0);
        vcross(sTri.m_avEdgePerps[1], n, w1);
        vcross(sTri.m_avEdgePerps[2], w2, n);
        v3add(sTri.m_avEdgePerps[0], sTri.m_avEdgePerps[1], sTri.m_avEdgePerps[2]);
        if (vlen2(sTri.m_avEdgePerps[1]) > 0.000000001f) {
            vnorm(sTri.m_avEdgePerps[1]);
        } else {
            bOK = false;
        }
        if (vlen2(sTri.m_avEdgePerps[2]) > 0.000000001f) {
            vnorm(sTri.m_avEdgePerps[2]);
        } else {
            bOK = false;
        }
        vscalar(sTri.m_avEdgePerps[0], -1.0f);
        if (vlen2(sTri.m_avEdgePerps[0]) > 0.000000001f) {
            vnorm(sTri.m_avEdgePerps[0]);
        } else {
            bOK = false;
        }
    }
    if (bOK) {
        SFastBoxColiTri *pTri = reinterpret_cast<SFastBoxColiTri *>(m_pFaceList->Add(0) - 1);
        memcpy(pTri, &sTri, sizeof(SFastBoxColiTri));
        m_lNrTrisInAll++;
    }
}

// 0x00112980: ZFastBoxColi::Update (84 bytes)
void ZFastBoxColi::Update() {
    if (m_bBoxSet) {
        m_pFaceList->Clear();
        GetFaces();
    }
}
