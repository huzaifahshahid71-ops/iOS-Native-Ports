#include "engine/collision/old/zcollisionboxold.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/system/sysinterface.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/debugbreak.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

enum ETriangleColiFeature {
    TRICOLI_Edge01 = 1,
    TRICOLI_Edge12 = 2,
    TRICOLI_Edge20 = 4,
    TRICOLI_Vertex0 = 8,
    TRICOLI_Vertex1 = 16,
    TRICOLI_Vertex2 = 32,
    TRICOLI_Face = 64
};

static inline void DivideScalarByVector(float *vDestination, const float *vSource, float fScalar) {
    float x = fScalar / vSource[0];
    float y = fScalar / vSource[1];
    float z = fScalar / vSource[2];
    vDestination[0] = x;
    vDestination[1] = y;
    vDestination[2] = z;
}

// Magnitude below which a length counts as degenerate. For non-negative floats
// the IEEE-754 bit pattern orders exactly like the value, and zmath's inline
// magnitude test compares those patterns directly.
static const float MIN_VECTOR_LENGTH = 0.000001f;

static inline int32 IsShorterThan(float fValue, float fLimit) {
    return *reinterpret_cast<const int32 *>(&fValue) < *reinterpret_cast<const int32 *>(&fLimit);
}

// 0x00152010: CheckCutInside1 (284 bytes)
bool CheckCutInside1(const float *vertexptr, const float *pn, const float *cp) {
    float fEdgeNormal1 = ZAbs(pn[0]);
    float fAbsAxis = ZAbs(pn[1]);
    int32 cds1 = 1;
    int32 cds2 = 2;
    if (fEdgeNormal1 < fAbsAxis) {
        fEdgeNormal1 = fAbsAxis;
        cds1 = 2;
        cds2 = 0;
    }
    if (fEdgeNormal1 < ZAbs(pn[2])) {
        cds1 = 0;
        cds2 = 1;
    }

    float fEdgeNormal2;
    float fRel1;
    float fTriArea2;

    fEdgeNormal1 = vertexptr[cds2];
    fEdgeNormal1 -= vertexptr[cds2 + 3];
    fEdgeNormal2 = vertexptr[cds1 + 3];
    fEdgeNormal2 -= vertexptr[cds1];
    fAbsAxis = vertexptr[cds1 + 6];
    fAbsAxis -= vertexptr[cds1 + 3];
    fRel1 = vertexptr[cds2 + 6];
    fRel1 -= vertexptr[cds2 + 3];

    fTriArea2 = fAbsAxis * fEdgeNormal1
        + fRel1 * fEdgeNormal2;

    fRel1 = cp[cds1] - vertexptr[cds1 + 3];
    fAbsAxis = cp[cds2] - vertexptr[cds2 + 3];

    fEdgeNormal2 = fEdgeNormal1 * fRel1
        + fEdgeNormal2 * fAbsAxis;
    if (fEdgeNormal2 * fTriArea2 < 0.0f)
        return false;

    fEdgeNormal1 = vertexptr[cds2 + 3] - vertexptr[cds2 + 6];
    fEdgeNormal2 = vertexptr[cds1 + 6] - vertexptr[cds1 + 3];

    fEdgeNormal2 = fEdgeNormal1 * fRel1
        + fEdgeNormal2 * fAbsAxis;
    if (fEdgeNormal2 * fTriArea2 < 0.0f)
        return false;

    fEdgeNormal1 = vertexptr[cds2 + 6] - vertexptr[cds2];
    fEdgeNormal2 = vertexptr[cds1] - vertexptr[cds1 + 6];
    fRel1 = cp[cds1] - vertexptr[cds1];
    fAbsAxis = cp[cds2] - vertexptr[cds2];

    fEdgeNormal2 = fEdgeNormal1 * fRel1
        + fEdgeNormal2 * fAbsAxis;
    if (fEdgeNormal2 * fTriArea2 < 0.0f)
        return false;
    return true;
}

// 0x0015212c: ZCollisionBox::ZCollisionBox (40 bytes)
ZCollisionBox::ZCollisionBox() {
    m_bPushBoxEnabled = false;
    m_fFrameTime = 0;
    m_fDeltaFrameTime = 0.0f;
    m_pMemBuffer = 0;
    m_lMemBufferSize = 0;
    m_bLocked = false;
}

// 0x00152154: ZCollisionBox::SetMemBuffer (12 bytes)
void ZCollisionBox::SetMemBuffer(char *pMemBuffer, uint32 lMemBufferSize) {
    m_pMemBuffer = pMemBuffer;
    m_lMemBufferSize = lMemBufferSize;
}

// 0x00152160: ZCollisionBox::Lock (16 bytes)
void ZCollisionBox::Lock() {
    m_bPushBoxEnabled = false;
    m_bLocked = true;
}

// 0x00152170: ZCollisionBox::Unlock (8 bytes)
void ZCollisionBox::Unlock() {
    m_bLocked = false;
}

// 0x00152178: ZCollisionBox::SetPushBox (132 bytes)
void ZCollisionBox::SetPushBox(const float *mBoxMatrix, const float *vBoxPosition, const float *vBoxDimensions) {
    v3copy(m_vPushBoxDimensions, vBoxDimensions);
    m_bPushBoxEnabled = true;
    GetLocalPoint(m_vPushBoxPosition, vBoxPosition);
    GetLocalVect(&m_mPushBoxMatrix[6], &mBoxMatrix[6]);
    GetLocalVect(&m_mPushBoxMatrix[3], &mBoxMatrix[3]);
    GetLocalVect(&m_mPushBoxMatrix[0], &mBoxMatrix[0]);
}

// 0x001521fc: ZCollisionBox::SetBox (120 bytes)
void ZCollisionBox::SetBox(const float *mBoxMatrix, const float *vBoxPosition, const float *vBoxDimensions) {
    mcpy(m_mBoxMatrix, mBoxMatrix);
    v3copy(m_vBoxPosition, vBoxPosition);
    v3copy(m_vBoxDimensions, vBoxDimensions);
}

// 0x00152274: ZCollisionBox::OverrideFrameTime (28 bytes)
void ZCollisionBox::OverrideFrameTime(TIMETYPE fFrameTime, float fDeltaFrameTime) {
    m_fFrameTime = fFrameTime;
    m_fDeltaFrameTime = fDeltaFrameTime;
}

// 0x00152290: ZCollisionBox::DeltaTime (40 bytes)
float ZCollisionBox::DeltaTime() const {
    if (m_fDeltaFrameTime != 0.0f)
        return m_fDeltaFrameTime;
    return g_pSysInterface->DeltaFrameTime;
}

// 0x001522b8: ZCollisionBox::GetStrips (92 bytes)
void ZCollisionBox::GetStrips(uint32 lColiMask) {
    ZCollisionBase::s_pCollisionBase->GetStripsInsideBox(&m_lNrStrips, m_pMemBuffer, m_lMemBufferSize,
        m_mBoxMatrix, m_vBoxPosition, m_vBoxDimensions,
        lColiMask, 1, 1, GT_StdObjs);
}

// 0x00152314: ZCollisionBox::PushSphereOut (112 bytes)
bool ZCollisionBox::PushSphereOut(float *p0, float *s0) const {
    if (!m_bPushBoxEnabled)
        return false;
    GetLocalPoint(p0);
    bool bPushed = PushLocalSphereOut(p0, s0);
    GetRootPoint(p0);
    return bPushed;
}

// 0x00152384: ZCollisionBox::PushLocalSphereOut (488 bytes)
bool ZCollisionBox::PushLocalSphereOut(float *p0, float *s0) const {
    if (!m_bPushBoxEnabled)
        return false;
    V3 v0;
    vsub(v0, p0, m_vPushBoxPosition);
    vmtmul(v0, m_mPushBoxMatrix);
    V3 s1;
    vadd(s1, s0, m_vPushBoxDimensions);
    if (ZAbs(v0[0]) < s1[0] && ZAbs(v0[1]) < s1[1] && ZAbs(v0[2]) < s1[2]) {
        float fDistX = s1[0] - v0[0];
        if (v0[0] < 0.0f)
            fDistX = -s1[0] - v0[0];
        float fDistZ = s1[2] - v0[2];
        if (v0[2] < 0.0f)
            fDistZ = -s1[2] - v0[2];
        if (ZAbs(fDistX) < ZAbs(fDistZ)) {
            if (fDistX < 0.0f)
                fDistX -= 0.01f;
            else
                fDistX += 0.01f;
            v0[0] += fDistX;
        } else {
            if (fDistZ < 0.0f)
                fDistZ -= 0.01f;
            else
                fDistZ += 0.01f;
            v0[2] += fDistZ;
        }
        vmmul(p0, v0, m_mPushBoxMatrix);
        vadd(p0, p0, m_vPushBoxPosition);
        return true;
    }
    return false;
}

// 0x0015256c: ZCollisionBox::CheckBoxCollision (140 bytes)
bool ZCollisionBox::CheckBoxCollision(const float *mBoxMatrix, const float *vBoxPosition, const float *vBoxDimensions) const {
    M33 mLocalMatrix;
    mmtmul(mLocalMatrix, mBoxMatrix, m_mBoxMatrix);
    V3 vLocalPosition;
    GetLocalPoint(vLocalPosition, vBoxPosition);
    V3 vLocalDimensions;
    v3copy(vLocalDimensions, vBoxDimensions);
    return CheckSphereCollisionLocal(mLocalMatrix, vLocalPosition, vLocalDimensions);
}

// 0x001525f8: ZCollisionBox::CheckSphereCollision (140 bytes)
bool ZCollisionBox::CheckSphereCollision(const float *mSphereMatrix, const float *vSpherePosition, const float *vSphereDimensions) const {
    M33 mLocalMatrix;
    mmtmul(mLocalMatrix, mSphereMatrix, m_mBoxMatrix);
    V3 vLocalPosition;
    GetLocalPoint(vLocalPosition, vSpherePosition);
    V3 vLocalDimensions;
    v3copy(vLocalDimensions, vSphereDimensions);
    return CheckSphereCollisionLocal(mLocalMatrix, vLocalPosition, vLocalDimensions);
}

// 0x00152684: ZCollisionBox::CalcLineCollision (240 bytes)
bool ZCollisionBox::CalcLineCollision(SExtendedImpactInfo *pImpact, const float *vLineStart, const float *vLineDirection, bool bTwoSided) const {
    V3 vLocalStart;
    const float *vOrigin = m_vBoxPosition;
    vsub(vLocalStart, vLineStart, vOrigin);
    vmtmul(vLocalStart, m_mBoxMatrix);
    V3 vLocalDirection;
    vmtmul(vLocalDirection, vLineDirection, m_mBoxMatrix);
    bool bHit = CalcLineCollisionLocal(pImpact, vLocalStart, vLocalDirection, bTwoSided);
    if (bHit)
        vaddscalar(pImpact->vPosition, vLineStart, vLineDirection, pImpact->fPercent);
    return bHit;
}

// 0x00152774: ZCollisionBox::AddActiveImpact (472 bytes)
void ZCollisionBox::AddActiveImpact(ZSphereImpact *pSphereImpact, ZRawStrip *pRawStrip, uint32 lColiType, uint32 lTriangleNr) const {
    ZActiveImpactPrim *pActiveImpact = pSphereImpact->m_ActiveImpacts;
    if (pSphereImpact->m_lNrActiveImpacts != 3) {
        pActiveImpact += pSphereImpact->m_lNrActiveImpacts;
        pSphereImpact->m_lNrActiveImpacts++;
    }
    float *pStripVertices = reinterpret_cast<float *>(pRawStrip + 1);
    memset(pActiveImpact, 0, sizeof(ZActiveImpactPrim));
    pActiveImpact->m_pBaseGeom = pRawStrip->m_pBaseGeom;
    pActiveImpact->m_lType = lColiType;
    pActiveImpact->m_StripId.lIdHi = pRawStrip->m_HitCache.lIdHi;
    pActiveImpact->m_StripId.lIdLo = pRawStrip->m_HitCache.lIdLo;
    pActiveImpact->m_lImpactTriangleNr = pRawStrip->m_lTriangleStartNr + lTriangleNr;
    pActiveImpact->m_bInvalid = false;
    float *pTriangle = pStripVertices + lTriangleNr * ((pRawStrip->m_lLength & ZRAWSTRIP_TRIANGLE_LIST) ? 9 : 3);
    v3copy(pActiveImpact->m_vCorner1, pTriangle);
    v3copy(pActiveImpact->m_vCorner2, pTriangle + 3);
    v3copy(pActiveImpact->m_vCorner3, pTriangle + 6);
    switch (lColiType) {
    case TRICOLI_Edge01:
    case TRICOLI_Vertex0:
    case TRICOLI_Face:
        return;
    case TRICOLI_Vertex1:
        v3copy(pActiveImpact->m_vCorner1, pActiveImpact->m_vCorner2);
        return;
    case TRICOLI_Edge12:
        v3copy(pActiveImpact->m_vCorner1, pActiveImpact->m_vCorner2);
        v3copy(pActiveImpact->m_vCorner2, pActiveImpact->m_vCorner3);
        return;
    case TRICOLI_Edge20:
        v3copy(pActiveImpact->m_vCorner2, pActiveImpact->m_vCorner1);
        v3copy(pActiveImpact->m_vCorner1, pActiveImpact->m_vCorner3);
        return;
    case TRICOLI_Vertex2:
        v3copy(pActiveImpact->m_vCorner1, pActiveImpact->m_vCorner3);
        return;
    }
}

// 0x0015294c: ZCollisionBox::CalcImpactNormal (1188 bytes)
void ZCollisionBox::CalcImpactNormal(ZActiveImpactPrim *pActiveImpact, const float *vPosition, const float *vSphereDimensions) const {
    V3 v0;
    V3 v1;
    V3 vInversDimensions = { 1.0f / vSphereDimensions[0], 1.0f / vSphereDimensions[1], 1.0f / vSphereDimensions[2] };
    uint32 lType = pActiveImpact->m_lType;
    V3 vImpactNormal;
    V3 vLocalSphereNormal;
    switch (lType) {
    case TRICOLI_Face:
        vsub(v0, pActiveImpact->m_vCorner2, pActiveImpact->m_vCorner1);
        vsub(v1, pActiveImpact->m_vCorner3, pActiveImpact->m_vCorner1);
        vcross(vImpactNormal, v1, v0);
        vmul(vLocalSphereNormal, vImpactNormal, vInversDimensions);
        vnorm(vLocalSphereNormal, vImpactNormal);
        vsub(v0, vPosition, pActiveImpact->m_vCorner1);
        if (ZDot(v0, vImpactNormal) < 0.0f) {
            vneg(vLocalSphereNormal);
            vneg(vImpactNormal);
        }
        break;
    case TRICOLI_Edge01:
    case TRICOLI_Edge12:
    case TRICOLI_Edge20: {
        V3 vEdgeFrom;
        V3 vEdgeTo;
        V3 vEdge;
        vmul(vEdgeFrom, pActiveImpact->m_vCorner1, vInversDimensions);
        vmul(vEdgeTo, pActiveImpact->m_vCorner2, vInversDimensions);
        vmul(v1, vPosition, vInversDimensions);
        vsub(vEdge, vEdgeTo, vEdgeFrom);
        vnorm(vEdge);
        vsub(v0, v1, vEdgeFrom);
        vaddscalar(v0, vEdgeFrom, vEdge, ZDot(vEdge, v0));
        vsub(v0, v0, v1);
        vnorm(vLocalSphereNormal, v0);
        vneg(vLocalSphereNormal);
        vmul(v0, vSphereDimensions);
        vImpactNormal[0] = (vSphereDimensions[1] * vSphereDimensions[1]) * (vSphereDimensions[2] * vSphereDimensions[2]) * -v0[0];
        vImpactNormal[1] = (vSphereDimensions[0] * vSphereDimensions[0]) * (vSphereDimensions[2] * vSphereDimensions[2]) * -v0[1];
        vImpactNormal[2] = (vSphereDimensions[0] * vSphereDimensions[0]) * (vSphereDimensions[1] * vSphereDimensions[1]) * -v0[2];
    } break;
    case TRICOLI_Vertex0:
    case TRICOLI_Vertex1:
    case TRICOLI_Vertex2:
        vsub(v0, vPosition, pActiveImpact->m_vCorner1);
        vmul(v0, vInversDimensions);
        vnorm(v0);
        vneg(vLocalSphereNormal, v0);
        vmul(v0, vSphereDimensions);
        vImpactNormal[0] = (vSphereDimensions[1] * vSphereDimensions[1]) * (vSphereDimensions[2] * vSphereDimensions[2]) * v0[0];
        vImpactNormal[1] = (vSphereDimensions[0] * vSphereDimensions[0]) * (vSphereDimensions[2] * vSphereDimensions[2]) * v0[1];
        vImpactNormal[2] = (vSphereDimensions[0] * vSphereDimensions[0]) * (vSphereDimensions[1] * vSphereDimensions[1]) * v0[2];
        break;
    }
    vnorm(vImpactNormal);
    v3copy(pActiveImpact->m_vNormal, vImpactNormal);
    float fAngle = safe_acos(vLocalSphereNormal[1]);
    if (fAngle > 0.959931f)
        pActiveImpact->m_bNoEnter = true;
    else
        pActiveImpact->m_bNoEnter = false;
}

// 0x00152df0: ZCollisionBox::CalcOutFromImpact (172 bytes)
void ZCollisionBox::CalcOutFromImpact(float *vSpeed, const ZSphereImpact *pSphereImpact, uint32 lNr) const {
    const ZActiveImpactPrim *pImpact = pSphereImpact->m_ActiveImpacts + lNr;
    float fDot = ZDot(vSpeed, pImpact->m_vNormal);
    if (fDot < 0.0001220703125f) {
        vaddscalar(vSpeed, pImpact->m_vNormal, -fDot);
        vaddscalar(vSpeed, pImpact->m_vNormal, 0.000244140625f);
    }
}

// 0x00152e9c: ZCollisionBox::CalcOutFromImpact (248 bytes)
void ZCollisionBox::CalcOutFromImpact(float *vSpeed, const ZSphereImpact *pSphereImpact, uint32 lNr1, uint32 lNr2) const {
    const ZActiveImpactPrim *pImpact1 = pSphereImpact->m_ActiveImpacts + lNr1;
    const ZActiveImpactPrim *pImpact2 = pSphereImpact->m_ActiveImpacts + lNr2;
    V3 v0;
    vcross(v0, pImpact1->m_vNormal, pImpact2->m_vNormal);
    vnorm(v0);
    vscalar(vSpeed, v0, ZDot(vSpeed, v0));
    vadd(v0, pImpact1->m_vNormal, pImpact2->m_vNormal);
    vnorm(v0);
    vaddscalar(vSpeed, v0, 0.000244140625f);
}

// 0x00152f94: ZCollisionBox::CheckSpeedAllowed (88 bytes)
bool ZCollisionBox::CheckSpeedAllowed(const float *vSpeed, const ZSphereImpact *pSphereImpact, uint32 lNr) const {
    float fDot = ZDot(vSpeed, pSphereImpact->m_ActiveImpacts[lNr].m_vNormal);
    if (fDot < 0.0001220703125f)
        return false;
    return true;
}

// 0x00152fec: ZCollisionBox::CalcAllowedOutSpeed (292 bytes)
void ZCollisionBox::CalcAllowedOutSpeed(float *vSpeed, ZSphereImpact *pSphereImpact, uint32 lNr1, uint32 lNr2) const {
    V3 vOutSpeed;
    v3copy(vOutSpeed, vSpeed);
    CalcOutFromImpact(vOutSpeed, pSphereImpact, lNr1);
    if (CheckSpeedAllowed(vOutSpeed, pSphereImpact, lNr2)) {
        pSphereImpact->m_ActiveImpacts[lNr2].m_bInvalid = true;
        v3copy(vSpeed, vOutSpeed);
        return;
    }
    v3copy(vOutSpeed, vSpeed);
    CalcOutFromImpact(vOutSpeed, pSphereImpact, lNr2);
    if (CheckSpeedAllowed(vOutSpeed, pSphereImpact, lNr1)) {
        pSphereImpact->m_ActiveImpacts[lNr1].m_bInvalid = true;
        v3copy(vSpeed, vOutSpeed);
        return;
    }
    CalcOutFromImpact(vSpeed, pSphereImpact, lNr1, lNr2);
}

// 0x00153110: ZCollisionBox::CleanupActiveImpacts (896 bytes)
void ZCollisionBox::CleanupActiveImpacts(const float *vPosition, const float *vDimensions, ZSphereImpact *pSphereImpact) const {
    ZActiveImpactPrim *pActiveImpactRead = pSphereImpact->m_ActiveImpacts;
    ZActiveImpactPrim *pActiveImpactWrite = pActiveImpactRead;
    uint32 lNrActiveImpacts = pSphereImpact->m_lNrActiveImpacts;
    V3 vInversDimensions = { 1.0f / vDimensions[0], 1.0f / vDimensions[1], 1.0f / vDimensions[2] };
    float fDistLimit = vlen(vInversDimensions) + 1.0f;
    V3 vLocalPosition;
    vmul(vLocalPosition, vPosition, vInversDimensions);
    for (uint32 a = 0; a != lNrActiveImpacts; a++, pActiveImpactRead++) {
        bool bRemove = false;
        uint32 lType = pActiveImpactRead->m_lType;
        float Triangle[9];
        vmul(Triangle, pActiveImpactRead->m_vCorner1, vInversDimensions);
        V3 v0;
        V3 v1;
        V3 vNormal;
        switch (lType) {
        case TRICOLI_Vertex0:
        case TRICOLI_Vertex1:
        case TRICOLI_Vertex2:
            if (fDistLimit < vdist(Triangle, vPosition))
                bRemove = true;
            break;
        case TRICOLI_Edge01:
        case TRICOLI_Edge12:
        case TRICOLI_Edge20: {
            vmul(&Triangle[3], pActiveImpactRead->m_vCorner2, vInversDimensions);
            vsub(vNormal, &Triangle[3], Triangle);
            vsub(v0, vLocalPosition, Triangle);
            float fEdgeLength = vnorm(vNormal);
            float fDist = ZDot(vNormal, v0);
            if (fDist > 0.0f && fDist < fEdgeLength) {
                vaddscalar(v0, vNormal, -fDist);
                if (fDistLimit < vlen(v0))
                    bRemove = true;
            } else {
                bRemove = true;
            }
            break;
        }
        case TRICOLI_Face: {
            vmul(&Triangle[3], pActiveImpactRead->m_vCorner2, vInversDimensions);
            vmul(&Triangle[6], pActiveImpactRead->m_vCorner3, vInversDimensions);
            bRemove = true;
            vsub(v0, &Triangle[3], Triangle);
            vsub(v1, &Triangle[6], Triangle);
            vcross(vNormal, v0, v1);
            vnorm(vNormal);
            vsub(v0, vLocalPosition, Triangle);
            float fDist = ZDot(v0, vNormal);
            vaddscalar(v0, vLocalPosition, vNormal, -fDist);
            if (fDistLimit < ZAbs(fDist))
                break;
            bRemove = CheckCutInside1(Triangle, vNormal, v0) == false;
            break;
        }
        }
        if (!bRemove) {
            memcpy(pActiveImpactWrite, pActiveImpactRead, sizeof(ZActiveImpactPrim));
            pActiveImpactWrite++;
        } else {
            pSphereImpact->m_lNrActiveImpacts--;
        }
    }
}

// 0x00153490: ZCollisionBox::CalcSpeedAndActiveImpacts (680 bytes)
void ZCollisionBox::CalcSpeedAndActiveImpacts(float *vSpeed, const float *vPosition, const float *vSphereDimensions, ZSphereImpact *pSphereImpact) const {
    uint32 lNrImpacts = pSphereImpact->m_lNrActiveImpacts;
    ZActiveImpactPrim *pActiveImpacts = pSphereImpact->m_ActiveImpacts;
    uint32 a;
    for (a = 0; a != lNrImpacts; a++) {
        ZActiveImpactPrim *pActiveImpact = pActiveImpacts + a;
        CalcImpactNormal(pActiveImpact, vPosition, vSphereDimensions);
    }
    switch (pSphereImpact->m_lNrActiveImpacts) {
    case 0:
        return;
    case 1:
        CalcOutFromImpact(vSpeed, pSphereImpact, 0);
        return;
    case 2:
        CalcAllowedOutSpeed(vSpeed, pSphereImpact, 0, 1);
        break;
    case 3:
        V3 vOutSpeed;
        v3copy(vOutSpeed, vSpeed);
        CalcAllowedOutSpeed(vOutSpeed, pSphereImpact, 0, 1);
        if (CheckSpeedAllowed(vOutSpeed, pSphereImpact, 2)) {
            pSphereImpact->m_ActiveImpacts[2].m_bInvalid = true;
            v3copy(vSpeed, vOutSpeed);
            break;
        }
        pSphereImpact->m_ActiveImpacts[0].m_bInvalid = false;
        pSphereImpact->m_ActiveImpacts[1].m_bInvalid = false;
        v3copy(vOutSpeed, vSpeed);
        CalcAllowedOutSpeed(vOutSpeed, pSphereImpact, 0, 2);
        if (CheckSpeedAllowed(vOutSpeed, pSphereImpact, 1)) {
            pSphereImpact->m_ActiveImpacts[1].m_bInvalid = true;
            v3copy(vSpeed, vOutSpeed);
            break;
        }
        pSphereImpact->m_ActiveImpacts[0].m_bInvalid = false;
        pSphereImpact->m_ActiveImpacts[2].m_bInvalid = false;
        v3copy(vOutSpeed, vSpeed);
        CalcAllowedOutSpeed(vOutSpeed, pSphereImpact, 1, 2);
        if (CheckSpeedAllowed(vOutSpeed, pSphereImpact, 0)) {
            pSphereImpact->m_ActiveImpacts[0].m_bInvalid = true;
            v3copy(vSpeed, vOutSpeed);
            break;
        }
        pSphereImpact->m_ActiveImpacts[1].m_bInvalid = false;
        pSphereImpact->m_ActiveImpacts[2].m_bInvalid = false;
        vsetzero(vSpeed);
        break;
    case 4:
        ZDebugBreak();
        break;
    }
    ZActiveImpactPrim *pActiveImpactRead = pSphereImpact->m_ActiveImpacts;
    ZActiveImpactPrim *pActiveImpactWrite = pSphereImpact->m_ActiveImpacts;
    for (a = 0; a != lNrImpacts; a++) {
        if (pActiveImpactRead->m_bInvalid) {
            pSphereImpact->m_lNrActiveImpacts--;
        } else {
            memcpy(pActiveImpactWrite, pActiveImpactRead, sizeof(ZActiveImpactPrim));
            pActiveImpactWrite++;
        }
        pActiveImpactRead++;
    }
}

// 0x00153738: ZCollisionBox::PushSphereOutOfMesh (764 bytes)
bool ZCollisionBox::PushSphereOutOfMesh(ZSphereImpact *pSphereImpact, float *vSpherePosition, const float *vSphereDimensions, SPushWork *pWork) const {
    V3 vInversDimensions;
    float fCutoff = (vSphereDimensions[1] - 30.0f) / vSphereDimensions[1];
    DivideScalarByVector(vInversDimensions, vSphereDimensions, 1.0f);
    if (fCutoff < 0.0f)
        fCutoff = 0.0001220703125f;
    V3 vPosition;
    vmul(vPosition, vSpherePosition, vInversDimensions);
    ZRawStrip *pRawStrips = reinterpret_cast<ZRawStrip *>(m_pMemBuffer);
    ZRawStrip *pRawStrip = 0;
    uint32 lColiType = 0;
    uint32 a;
    for (a = 0; a < m_lNrStrips; a++) {
        uint32 lStripLength = pRawStrips->m_lLength & ZRAWSTRIP_COUNT_MASK;
        float *pStripVertices = reinterpret_cast<float *>(pRawStrips + 1);
        uint32 b;
        for (b = 0; b < lStripLength; b++, pStripVertices += 9) {
            if (vIsEqual(pStripVertices, pStripVertices + 3)
                || vIsEqual(pStripVertices, pStripVertices + 6)
                || vIsEqual(pStripVertices + 3, pStripVertices + 6))
                continue;
            V3 vTriangle[3];
            vmul(vTriangle[0], pStripVertices, vInversDimensions);
            vmul(vTriangle[1], pStripVertices + 3, vInversDimensions);
            vmul(vTriangle[2], pStripVertices + 6, vInversDimensions);
            uint32 lHitColiType = PushSphereOutOfTriangle(pSphereImpact, vTriangle, vPosition, 1.0f, pWork, pRawStrips->m_HitCache.lIdHi, fCutoff);
            if (lHitColiType) {
                lColiType = lHitColiType;
                pRawStrip = pRawStrips;
                AddActiveImpact(pSphereImpact, pRawStrip, lColiType, b);
            }
        }
        pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices);
    }
    if (!pRawStrip)
        return false;
    vmul(vSpherePosition, vPosition, vSphereDimensions);
    pSphereImpact->m_iGroundMaterial = ZCollisionBase::s_pCollisionBase->FindMaterialDescriptor(pRawStrip->m_HitCache.lIdHi);
    return true;
}

// 0x00153a34: ZCollisionBox::PushSphereOutOfStrips (844 bytes)
bool ZCollisionBox::PushSphereOutOfStrips(ZSphereImpact *pSphereImpact, float *vSpherePosition, const float *vSphereDimensions, SPushWork *pWork) const {
    V3 vSpherePosRoot;
    V3 vSphereDimRoot;
    M33 mr;
    GetRootPoint(vSpherePosRoot, vSpherePosition);
    GetRootVect(vSphereDimRoot, vSphereDimensions);
    mreset(mr);
    ZRawStrip *pRawStrips = reinterpret_cast<ZRawStrip *>(m_pMemBuffer);
    if (pRawStrips->m_lLength & ZRAWSTRIP_TRIANGLE_LIST)
        return PushSphereOutOfMesh(pSphereImpact, vSpherePosition, vSphereDimensions, pWork);
    V3 vInversDimensions = { 1.0f / vSphereDimensions[0], 1.0f / vSphereDimensions[1], 1.0f / vSphereDimensions[2] };
    float fCutoff = (vSphereDimensions[1] - 30.0f) / vSphereDimensions[1];
    if (fCutoff < 0.0f)
        fCutoff = 0.0001220703125f;
    V3 vPosition;
    vmul(vPosition, vSpherePosition, vInversDimensions);
    ZRawStrip *pRawStrip = 0;
    uint32 lTriangleNr = 0;
    uint32 lColiType = 0;
    for (uint32 a = 0; a != m_lNrStrips; a++) {
        uint32 lStripLength = pRawStrips->m_lLength;
        float *pStripVertices = reinterpret_cast<float *>(pRawStrips + 1);
        for (uint32 b = 0; b != lStripLength - 2; b++) {
            if (!vIsEqual(pStripVertices, pStripVertices + 3) && !vIsEqual(pStripVertices, pStripVertices + 6)
                && !vIsEqual(pStripVertices + 3, pStripVertices + 6)) {
                V3 vTriangle[3];
                vmul(vTriangle[0], pStripVertices, vInversDimensions);
                vmul(vTriangle[1], pStripVertices + 3, vInversDimensions);
                vmul(vTriangle[2], pStripVertices + 6, vInversDimensions);
                uint32 lHitColiType = PushSphereOutOfTriangle(pSphereImpact, vTriangle, vPosition, 1.0f, pWork, pRawStrips->m_HitCache.lIdHi, fCutoff);
                if (lHitColiType) {
                    lColiType = lHitColiType;
                    lTriangleNr = b;
                    pRawStrip = pRawStrips;
                }
            }
            pStripVertices += 3;
        }
        pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices + 6);
    }
    if (!pRawStrip)
        return false;
    vmul(vSpherePosition, vPosition, vSphereDimensions);
    if (pSphereImpact)
        AddActiveImpact(pSphereImpact, pRawStrip, lColiType, lTriangleNr);
    return true;
}

// 0x00153d80: ZCollisionBox::PushSphereOutOfTriangle (440 bytes)
uint32 ZCollisionBox::PushSphereOutOfTriangle(ZSphereImpact *pSphereImpact, V3 *triverts, float *spherepos, float radius, SPushWork *pWork, uint32 lPrim, float fCutoff) const {
    float fScaledDist;
    V3 vDir;
    uint32 lColiType;
    lColiType = CollideSphereAndTriangle(triverts, spherepos, radius, vDir, fScaledDist);
    if (lColiType) {
        if (vDir[1] < -fCutoff) {
            pSphereImpact->m_bGroundContact = true;
            pSphereImpact->m_iGroundMaterial = ZCollisionBase::s_pCollisionBase->FindMaterialDescriptor(lPrim);
        }
        if (vDir[1] < -fCutoff) {
            V3 vNyDir = { 0.0f, -1.0f, 0.0f };
            fScaledDist /= ZDot(vNyDir, vDir);
            v3copy(vDir, vNyDir);
        } else if (vDir[1] < fCutoff) {
            V3 vNyDir;
            vNyDir[0] = vDir[0];
            vNyDir[1] = 0.0f;
            vNyDir[2] = vDir[2];
            vnorm(vNyDir);
            fScaledDist /= ZDot(vNyDir, vDir);
            v3copy(vDir, vNyDir);
        }
        if (ZAbs(pWork->fScaledDist) < ZAbs(fScaledDist)) {
            pWork->fScaledDist = fScaledDist;
            v3copy(pWork->vDir, vDir);
        }
    }
    return lColiType;
}

// 0x00153f38: ZCollisionBox::MovingSphereCollision (1424 bytes)
bool ZCollisionBox::MovingSphereCollision(ZSphereImpact *pSphereImpact, const float *vFrom, float *vTo, const float *vDimensions, float *vSpeed) const {
    V3 vStartSpeed;
    V3 vLocalTo2;
    V3 vLocalFrom;
    V3 vLocalTo;
    V3 vLocalDimensions;
    V3 vLocalSpeed;
    uint32 lRecursion;
    SPushWork sWork;
    bool bLorteJord;
    vsub(vTo, vTo, m_vBoxPosition);
    for (uint32 a = 0; a != 3; a++) {
        if (m_vBoxDimensions[a] < vTo[a] + vDimensions[a])
            vTo[a] = m_vBoxDimensions[a] - vDimensions[a];
        if (-m_vBoxDimensions[a] > vTo[a] - vDimensions[a])
            vTo[a] = vDimensions[a] - m_vBoxDimensions[a];
    }
    vadd(vTo, vTo, m_vBoxPosition);
    vsub(vStartSpeed, vTo, vFrom);
    GetLocalPoint(vLocalTo2, vTo);
    bLorteJord = pSphereImpact->m_bGroundContact;
    GetLocalPoint(vLocalFrom, vFrom);
    GetLocalPoint(vLocalTo, vTo);
    GetLocalVect(vLocalSpeed, vSpeed);
    GetLocalVect(vLocalDimensions, vDimensions);
    if (!pSphereImpact->m_bLocal)
        pSphereImpact->m_lNrActiveImpacts = 0;
    if (vSpeed[1] != 0.0f)
        pSphereImpact->m_bGroundContact = false;
    for (lRecursion = 0; lRecursion < 10; lRecursion++) {
        bool bPushed = PushLocalSphereOut(vLocalTo, vLocalDimensions);
        sWork.fScaledDist = 0.0f;
        bPushed |= PushSphereOutOfStrips(pSphereImpact, vLocalTo, vLocalDimensions, &sWork);
        if (!bPushed)
            break;
        if (sWork.fScaledDist != 0.0f) {
            if (sWork.vDir[1] < -0.7f) {
                V3 vNyDir = { 0.0f, -1.0f, 0.0f };
                sWork.fScaledDist /= ZDot(vNyDir, sWork.vDir);
                v3copy(sWork.vDir, vNyDir);
            } else if (sWork.vDir[1] < 0.7f) {
                V3 vNyDir;
                vNyDir[0] = sWork.vDir[0];
                vNyDir[1] = 0.0f;
                vNyDir[2] = sWork.vDir[2];
                vnorm(vNyDir);
                sWork.fScaledDist /= ZDot(vNyDir, sWork.vDir);
                v3copy(sWork.vDir, vNyDir);
            }
            if (sWork.fScaledDist > 0.0f)
                sWork.fScaledDist += 0.0001220703125f;
            else
                sWork.fScaledDist -= 0.0001220703125f;
            vmul(sWork.vDir, vDimensions);
            vaddscalar(vLocalTo, sWork.vDir, -sWork.fScaledDist);
        }
        if (bLorteJord)
            continue;
        V3 vNyDir;
        vsub(vNyDir, vLocalTo, vLocalFrom);
        if (vNyDir[1] < 0.0f) {
            if (vLocalTo[1] < vLocalTo2[1])
                vLocalTo[1] = vLocalTo2[1];
        } else if (vLocalTo2[1] < vLocalTo[1]) {
            vLocalTo[1] = vLocalTo2[1];
        }
    }
    CleanupActiveImpacts(vLocalFrom, vLocalDimensions, pSphereImpact);
    if (lRecursion) {
        vsub(vLocalSpeed, vLocalTo, vLocalFrom);
        float fDeltaTime = DeltaTime() * g_pSysInterface->m_fFramesPerSecond;
        float fScale = 0.0f;
        if (fDeltaTime != 0.0f)
            fScale = 1.0f / fDeltaTime;
        vscalar(vLocalSpeed, fScale);
    }
    GetRootPoint(vTo, vLocalTo);
    GetRootVect(vSpeed, vLocalSpeed);
    if (lRecursion) {
        float fDeltaTime = DeltaTime() * g_pSysInterface->m_fFramesPerSecond;
        float fScale = 0.0f;
        if (fDeltaTime != 0.0f)
            fScale = 1.0f / fDeltaTime;
        vscalar(vStartSpeed, fScale);
        if (vStartSpeed[1] < 0.0f) {
            if (vSpeed[1] < vStartSpeed[1])
                vSpeed[1] = vStartSpeed[1];
            else if (vSpeed[1] > 0.0f)
                vSpeed[1] = 0.0f;
        } else {
            if (vSpeed[1] > vStartSpeed[1])
                vSpeed[1] = vStartSpeed[1];
            else if (vSpeed[1] < 0.0f)
                vSpeed[1] = 0.0f;
        }
        V3 v;
        v3copy(v, vSpeed);
        v[1] = 0.0f;
        vStartSpeed[1] = 0.0f;
        float l1 = vlen(vStartSpeed);
        float l2 = vlen(v);
        if (l1 < l2) {
            vscalar(v, l1 / l2);
            vSpeed[0] = v[0];
            vSpeed[2] = v[2];
        }
    }
    return pSphereImpact->m_bGroundContact;
}

// 0x001544c8: ZCollisionBox::GetDynamicContactGeom (60 bytes)
ZBaseGeom *ZCollisionBox::GetDynamicContactGeom(ZSphereImpact *pSphereImpact, const ZBaseGeom *pOldContact) const {
    ZBaseGeom *pGeom = const_cast<ZBaseGeom *>(pOldContact);
    for (uint32 i = 0; i != pSphereImpact->m_lNrActiveImpacts; i++) {
        const ZActiveImpactPrim *pImpact = pSphereImpact->m_ActiveImpacts + i;
        pGeom = pImpact->m_pBaseGeom;
        if (pGeom == pOldContact)
            break;
    }
    return pGeom;
}

// 0x00154504: ZCollisionBox::CalcLineCollisionLocal (796 bytes)
bool ZCollisionBox::CalcLineCollisionLocal(SExtendedImpactInfo *pImpact, const float *vLineStart, const float *vLineDirection, bool bTwoSided) const {
    V3 v0;
    V3 v1;
    v3copy(v0, vLineStart);
    v3copy(v1, vLineDirection);
    float fImpactPercent;
    float t;
    uint32 lTriangleNr;
    float *pTriangle;
    ZRawStrip *pRawStrips;
    ZRawStrip *pHitRawStrips;
    fImpactPercent = pImpact->fPercent = 1.0f;
    lTriangleNr = 0;
    pTriangle = 0;
    pRawStrips = reinterpret_cast<ZRawStrip *>(m_pMemBuffer);
    for (uint32 a = 0; a != m_lNrStrips; a++) {
        uint32 lStripLength = pRawStrips->m_lLength;
        float *pStripVertices = pRawStrips->Verts();
        if (lStripLength & ZRAWSTRIP_TRIANGLE_LIST) {
            lStripLength &= ZRAWSTRIP_COUNT_MASK;
            for (uint32 b = 0; b < lStripLength; b++, pStripVertices += 9) {
                if (IntersectTriangleAndLine(v0, v1, pStripVertices, pStripVertices + 3, pStripVertices + 6, t, bTwoSided)) {
                    if (t >= 0.0f && t < fImpactPercent) {
                        pHitRawStrips = pRawStrips;
                        fImpactPercent = t;
                        pTriangle = pStripVertices;
                        lTriangleNr = b;
                    }
                }
            }
            pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices);
        } else {
            for (uint32 b = 0; b != lStripLength - 2; b++, pStripVertices += 3) {
                if (b & 1) {
                    if (IntersectTriangleAndLine(v0, v1, pStripVertices + 6, pStripVertices + 3, pStripVertices, t, bTwoSided)) {
                        if (t >= 0.0f && t < fImpactPercent) {
                            pHitRawStrips = pRawStrips;
                            fImpactPercent = t;
                            pTriangle = pStripVertices;
                            lTriangleNr = b;
                        }
                    }
                } else {
                    if (IntersectTriangleAndLine(v0, v1, pStripVertices, pStripVertices + 3, pStripVertices + 6, t, bTwoSided)) {
                        if (t >= 0.0f && t < fImpactPercent) {
                            pHitRawStrips = pRawStrips;
                            fImpactPercent = t;
                            pTriangle = pStripVertices;
                            lTriangleNr = b;
                        }
                    }
                }
            }
            pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices + 6);
        }
    }
    if (!pTriangle)
        return false;
    pImpact->m_HitCache.lIdHi = pHitRawStrips->m_HitCache.lIdHi;
    pImpact->m_HitCache.lIdLo = pHitRawStrips->m_HitCache.lIdLo;
    vaddscalar(pImpact->vPosition, vLineStart, vLineDirection, fImpactPercent);
    pImpact->fPercent = fImpactPercent;
    pImpact->pBaseGeom = pHitRawStrips->m_pBaseGeom;
    pImpact->lTriangleNr = -1;
    v3copy(pImpact->vP2, pTriangle + 3);
    if (lTriangleNr & 1) {
        v3copy(pImpact->vP3, pTriangle);
        v3copy(pImpact->vP1, pTriangle + 6);
    } else {
        v3copy(pImpact->vP1, pTriangle);
        v3copy(pImpact->vP3, pTriangle + 6);
    }
    pImpact->m_iColiMaterialDescId = ZCollisionBase::s_pCollisionBase->FindMaterialDescriptor(pImpact->m_HitCache.lIdHi);
    return true;
}

// 0x00154820: ZCollisionBox::CheckSphereCollisionLocal (456 bytes)
bool ZCollisionBox::CheckSphereCollisionLocal(const float *mSphereMatrix, const float *vSpherePosition, const float *vSphereDimensions) const {
    M33 mScaledSphereMatrix;
    if (vSphereDimensions[0] != 0.0f)
        vscalar(&mScaledSphereMatrix[6], &mSphereMatrix[6], 1.0f / vSphereDimensions[0]);
    if (vSphereDimensions[1] != 0.0f)
        vscalar(&mScaledSphereMatrix[3], &mSphereMatrix[3], 1.0f / vSphereDimensions[1]);
    if (vSphereDimensions[2] != 0.0f)
        vscalar(&mScaledSphereMatrix[0], mSphereMatrix, 1.0f / vSphereDimensions[2]);
    ZRawStrip *pRawStrips = reinterpret_cast<ZRawStrip *>(m_pMemBuffer);
    for (uint32 a = 0; a != m_lNrStrips; a++) {
        uint32 lStripLength = pRawStrips->m_lLength;
        float *pStripVertices = pRawStrips->Verts();
        if (lStripLength & ZRAWSTRIP_TRIANGLE_LIST) {
            lStripLength &= ZRAWSTRIP_COUNT_MASK;
            for (uint32 b = 0; b < lStripLength; b++) {
                if (PolySphColl(vSpherePosition, mScaledSphereMatrix, pStripVertices, pStripVertices + 3, pStripVertices + 6))
                    return true;
                pStripVertices += 9;
            }
            pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices);
        } else {
            for (uint32 b = 0; b != lStripLength - 2; b++) {
                if (PolySphColl(vSpherePosition, mScaledSphereMatrix, pStripVertices, pStripVertices + 3, pStripVertices + 6))
                    return true;
                pStripVertices += 3;
            }
            pRawStrips = reinterpret_cast<ZRawStrip *>(pStripVertices + 6);
        }
    }
    return false;
}

// 0x001549e8: ZCollisionBox::GetRootPoint (108 bytes)
void ZCollisionBox::GetRootPoint(float *vPosition) const {
    vmmul(vPosition, m_mBoxMatrix);
    const float *vOrigin = m_vBoxPosition;
    vadd(vPosition, vOrigin);
}

// 0x00154a54: ZCollisionBox::GetLocalPoint (84 bytes)
void ZCollisionBox::GetLocalPoint(float *vPosition) const {
    const float *vOrigin = m_vBoxPosition;
    vsub(vPosition, vOrigin);
    vmtmul(vPosition, m_mBoxMatrix);
}

// 0x00154aa8: ZCollisionBox::GetRootPoint (112 bytes)
void ZCollisionBox::GetRootPoint(float *vPosition, const float *vPositionSource) const {
    vmmul(vPosition, vPositionSource, m_mBoxMatrix);
    const float *vOrigin = m_vBoxPosition;
    vadd(vPosition, vOrigin);
}

// 0x00154b18: ZCollisionBox::GetLocalPoint (88 bytes)
void ZCollisionBox::GetLocalPoint(float *vPosition, const float *vPositionSource) const {
    const float *vOrigin = m_vBoxPosition;
    vsub(vPosition, vPositionSource, vOrigin);
    vmtmul(vPosition, m_mBoxMatrix);
}

// 0x00154b70: ZCollisionBox::GetRootVect (32 bytes)
void ZCollisionBox::GetRootVect(float *vVector) const {
    vmmul(vVector, m_mBoxMatrix);
}

// 0x00154b90: ZCollisionBox::GetRootVect (36 bytes)
void ZCollisionBox::GetRootVect(float *vVector, const float *vVectorSource) const {
    vmmul(vVector, vVectorSource, m_mBoxMatrix);
}

// 0x00154bb4: ZCollisionBox::GetLocalVect (36 bytes)
void ZCollisionBox::GetLocalVect(float *vVector, const float *vVectorSource) const {
    vmtmul(vVector, vVectorSource, m_mBoxMatrix);
}

// 0x00154bd8: ZCollisionBox::Solve3x3System (400 bytes)
bool ZCollisionBox::Solve3x3System(float *base2, float *target2_global, float *lincomb) const {
    float d = base2[0] * base2[4] * base2[8] + base2[1] * base2[5] * base2[6] + base2[2] * base2[3] * base2[7]
        - base2[2] * base2[4] * base2[6] - base2[1] * base2[3] * base2[8] - base2[0] * base2[5] * base2[7];
    float fAbsD = ZAbs(d);
    if (IsShorterThan(fAbsD, MIN_VECTOR_LENGTH))
        return false;
    float invd = 1.0f / d;
    lincomb[0] = (target2_global[0] * base2[4] * base2[8] + target2_global[1] * base2[5] * base2[6]
                     + target2_global[2] * base2[3] * base2[7] - target2_global[2] * base2[4] * base2[6]
                     - target2_global[1] * base2[3] * base2[8] - target2_global[0] * base2[5] * base2[7])
        * invd;
    lincomb[1] = (base2[0] * target2_global[1] * base2[8] + base2[1] * target2_global[2] * base2[6]
                     + base2[2] * target2_global[0] * base2[7] - base2[2] * target2_global[1] * base2[6]
                     - base2[1] * target2_global[0] * base2[8] - base2[0] * target2_global[2] * base2[7])
        * invd;
    lincomb[2] = (base2[0] * base2[4] * target2_global[2] + base2[1] * base2[5] * target2_global[0]
                     + base2[2] * base2[3] * target2_global[1] - base2[2] * base2[4] * target2_global[0]
                     - base2[1] * base2[3] * target2_global[2] - base2[0] * base2[5] * target2_global[1])
        * invd;
    return true;
}

// 0x00154d68: ZCollisionBox::RandomUnitVector (236 bytes)
void ZCollisionBox::RandomUnitVector(float *v) const {
    float fLength;
    do {
        float fX = -0.5f + g_pSysInterface->FRand(0, 0);
        float fY = -0.5f + g_pSysInterface->FRand(0, 0);
        float fZ = -0.5f + g_pSysInterface->FRand(0, 0);
        zmath::vset(v, fX, fY, fZ);
        fLength = vlen(v);
    } while (IsShorterThan(fLength, MIN_VECTOR_LENGTH));
    vscalar(v, 1.0f / fLength);
}

// 0x00154e54: ZCollisionBox::DistPointLineVar2 (552 bytes)
uint32 ZCollisionBox::DistPointLineVar2(const float *a1, const float *b1, const float *b2, float &t, float &fMinDist, float &fDist, float *vDir, uint32 lColiPoint1, uint32 lColiPoint2, uint32 lColiEdge) const {
    V3 v0;
    V3 v1;
    uint32 lColiType;
    float fDistSq;
    float fMinDistSq;
    V3 p2;
    vsub(v0, a1, b1);
    vsub(v1, b2, b1);
    float fLenSq = ZDot(v1, v1);
    float fDot = ZDot(v0, v1);
    t = fDot;
    if (IsShorterThan(fDot, 0.0f)) {
        t = 0.0f;
        lColiType = lColiPoint1;
        vsub(vDir, a1, b1);
    } else if (IsShorterThan(fLenSq, fDot)) {
        t = 1.0f;
        lColiType = lColiPoint2;
        vsub(vDir, a1, b2);
    } else {
        t = fDot / fLenSq;
        vaddscalar(p2, b1, v1, t);
        lColiType = lColiEdge;
        vsub(vDir, a1, p2);
    }
    fDistSq = vlen2(vDir);
    fMinDistSq = fMinDist * fMinDist;
    if (IsShorterThan(fMinDistSq, fDistSq))
        return 0;
    fDistSq = ZSqrt(fDistSq);
    fDist = fDistSq;
    if (IsShorterThan(MIN_VECTOR_LENGTH, fDistSq))
        vscalar(vDir, 1.0f / fDistSq);
    else
        RandomUnitVector(vDir);
    return lColiType;
}

// 0x0015507c: ZCollisionBox::CollideSphereAndTriangle (884 bytes)
uint32 ZCollisionBox::CollideSphereAndTriangle(V3 *triverts, float *spherepos, float fRadius, float *vDir0, float &fScaledDist) const {
    V3 w[3];
    V3 vDiff;
    V3 lincomb;
    float t;
    float u;
    float v;
    float fDist;
    float fMinCapDist = fRadius;
    bool bFoundCap = false;
    float fMinDist;
    V3 vDir;
    uint32 lColiType;
    uint32 lColiTypeHit;
    vsub(w[1], triverts[1], triverts[0]);
    vsub(w[2], triverts[2], triverts[0]);
    vcross(w[0], w[2], w[1]);
    if (vnorm(w[0]) < 0.0001220703125f)
        return 0;
    vsub(vDiff, spherepos, triverts[0]);
    if (Solve3x3System(w[0], vDiff, lincomb)) {
        u = lincomb[1];
        fDist = lincomb[0];
        v = lincomb[2];
        if (u >= 0.0f && u < 1.0f && v >= 0.0f && u + v >= 0.0f && u + v < 1.0f) {
            if (lincomb[0] >= 0.0f && fDist <= fRadius) {
                vscalar(vDir0, w[0], -1.0f);
                fScaledDist = fRadius - fDist;
                bFoundCap = true;
                fMinCapDist = fDist;
            }
            if (fDist < 0.0f && fDist >= -fMinCapDist) {
                v3copy(vDir0, w[0]);
                fScaledDist = fRadius + fDist;
                bFoundCap = true;
            }
        }
    }
    if (bFoundCap)
        return TRICOLI_Face;
    fMinDist = fRadius;
    lColiType = 0;
    lColiTypeHit = DistPointLineVar2(spherepos, triverts[1], triverts[2], t, fMinDist, fDist, vDir, TRICOLI_Vertex1, TRICOLI_Vertex2, TRICOLI_Edge12);
    if (lColiTypeHit) {
        lColiType = lColiTypeHit;
        fMinDist = fDist;
        fScaledDist = fRadius - fDist;
        vneg(vDir0, vDir);
    }
    lColiTypeHit = DistPointLineVar2(spherepos, triverts[0], triverts[1], t, fMinDist, fDist, vDir, TRICOLI_Vertex0, TRICOLI_Vertex1, TRICOLI_Edge01);
    if (lColiTypeHit) {
        lColiType = lColiTypeHit;
        fMinDist = fDist;
        fScaledDist = fRadius - fDist;
        vneg(vDir0, vDir);
    }
    lColiTypeHit = DistPointLineVar2(spherepos, triverts[2], triverts[0], t, fMinDist, fDist, vDir, TRICOLI_Vertex2, TRICOLI_Vertex0, TRICOLI_Edge20);
    if (lColiTypeHit) {
        lColiType = lColiTypeHit;
        fMinDist = fDist;
        fScaledDist = fRadius - fDist;
        vneg(vDir0, vDir);
    }
    return lColiType;
}

