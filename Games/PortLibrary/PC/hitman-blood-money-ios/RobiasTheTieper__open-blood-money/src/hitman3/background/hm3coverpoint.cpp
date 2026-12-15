#include "engine/shared/v3copy.h"
#include "hitman3/background/hm3coverpoint.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/eventsbase/scriptc.h"

const float ZHM3CoverCorner::m_sfCornerDist = 70.0f;

const float ZHM3CylindricalCover::m_sfCylCoverDist = 70.0f;

// Message payload from J://jamout_hitman3/scriptc/headers/messages/coverupdatepos.h.
// The sender's object is built from the cover's position, facing, direction and distance.
struct _zmsg_coverupdatepos {
    v3 position;
    v3 facing;
    eDirection dir;
    float distance;
    _zmsg_coverupdatepos() {}
    _zmsg_coverupdatepos(const v3 &position, const v3 &facing, eDirection dir, float distance) {
        this->position = position;
        this->facing = facing;
        this->dir = dir;
        this->distance = distance;
    }
};
typedef _zmsg_coverupdatepos zmsg_coverupdatepos;

// 0x002eb698: ZHM3CoverPoint::ZHM3CoverPoint (20 bytes)
ZHM3CoverPoint::ZHM3CoverPoint() : m_eCovertype(eCOVERBOX) {}

// 0x002eb6ac: ZHM3CoverPoint::ZHM3CoverPoint (20 bytes)

// 0x002eb6c0: ZHM3CoverPoint::Init (96 bytes)
void ZHM3CoverPoint::Init(float *_pos, float *_n1, float *_n2) {
    m_pThreat = 0;
    m_pOwner = 0;
    CopyV3(m_vPos, _pos);
    CopyV3(m_vN1, _n1);
    CopyV3(m_vN2, _n2);
}

// 0x002eb720: ZHM3CoverPoint::InPositiveHalfPlane (152 bytes)
bool ZHM3CoverPoint::InPositiveHalfPlane(float *point, float *planePoint, float *normal) {
    V3 temp;
    vsub(temp, point, planePoint);
    vnorm(temp);
    float fResult = ZDot(normal, temp);
    return fResult >= -0.05f;
}

// 0x002eb7b8: ZHM3CoverPoint::IsCover (108 bytes)
bool ZHM3CoverPoint::IsCover(float *TargetPos) {
    bool bInsideFirst = InPositiveHalfPlane(TargetPos, m_vPos, m_vN1);
    bool bInsideSecond = InPositiveHalfPlane(TargetPos, m_vPos, m_vN2);
    return bInsideFirst && bInsideSecond;
}

// 0x002eb824: ZHM3CoverPoint::IsCoverBetween (304 bytes)
bool ZHM3CoverPoint::IsCoverBetween(float *me, float *threat) {
    V3 vMeCoverDir;
    V3 vThreatCoverDir;
    V3 vMeThreatDir;
    vsub(vMeCoverDir, m_vPos, me);
    vsub(vThreatCoverDir, m_vPos, threat);
    vsub(vMeThreatDir, threat, me);
    float d1 = vnorm(vMeCoverDir);
    float d2 = vnorm(vMeThreatDir);
    if (d2 < d1) {
        return false;
    }
    if (ZDot(vMeThreatDir, vMeCoverDir) <= 0.2f) {
        return false;
    }
    vnorm(vThreatCoverDir);
    if (ZDot(vMeThreatDir, vThreatCoverDir) > -0.1f) {
        return false;
    }
    return true;
}

// 0x002eb954: ZHM3CoverPoint::IsCoverAwayFromThreat (132 bytes)
bool ZHM3CoverPoint::IsCoverAwayFromThreat(float *me, float *threat) {
    V3 vMeCoverDir;
    V3 vMeThreatDir;
    vsub(vMeCoverDir, m_vPos, me);
    vsub(vMeThreatDir, threat, me);
    float fResult = ZDot(vMeThreatDir, vMeCoverDir);
    if (fResult > 0.0f) {
        return false;
    }
    return true;
}

// 0x002eb9d8: ZHM3CoverPoint::IsCoverFlankingThreat (256 bytes)
bool ZHM3CoverPoint::IsCoverFlankingThreat(float *me, float *threat, ZGEOM *pThreat) {
    V3 vThreatFacingDir;
    V3 vThreatCoverDir;
    vsub(vThreatCoverDir, m_vPos, threat);
    if (!pThreat) {
        vsub(vThreatFacingDir, me, threat);
        vnorm(vThreatFacingDir);
    } else {
        V3 p;
        M33 m;
        pThreat->GetRootTM(m, p);
        CopyV3(vThreatFacingDir, m);
    }
    vnorm(vThreatCoverDir);
    float fResult = ZDot(vThreatFacingDir, vThreatCoverDir);
    return fResult > -0.4f && fResult < 0.4f;
}

// 0x002ebad8: ZHM3CoverPoint::GetCoverPosDir (208 bytes)
void ZHM3CoverPoint::GetCoverPosDir(sCover &cover, const float *_pos) {
    V3 vThreatPos;
    if (m_pThreat) {
        m_pThreat->GetWorldPosition(vThreatPos);
    } else if (_pos) {
        CopyV3(vThreatPos, _pos);
    }
    const float *pPos = m_vPos;
    float *pFacing = &cover.facing.x;
    float x = m_vPos[0];
    float y = pPos[1];
    float z = pPos[2];
    cover.position.x = x;
    cover.position.y = y;
    cover.position.z = z;
    cover.facing.x = vThreatPos[0] - m_vPos[0];
    pFacing[1] = vThreatPos[1] - pPos[1];
    pFacing[2] = vThreatPos[2] - pPos[2];
    cover.facing.y = 0.0f;
    vnorm(&cover.facing.x);
    cover.distance = 0.0f;
    cover.movedirection = eDirection_DOWN;
}

// 0x002ebba8: ZHM3CoverPoint::GetShootPosDir (208 bytes)
void ZHM3CoverPoint::GetShootPosDir(sCover &cover, const float *_pos, bool bDefensive) {
    V3 vThreatPos;
    if (m_pThreat) {
        m_pThreat->GetWorldPosition(vThreatPos);
    } else if (_pos) {
        CopyV3(vThreatPos, _pos);
    }
    const float *pPos = m_vPos;
    float *pFacing = &cover.facing.x;
    float x = m_vPos[0];
    float y = pPos[1];
    float z = pPos[2];
    cover.position.x = x;
    cover.position.y = y;
    cover.position.z = z;
    cover.facing.x = vThreatPos[0] - m_vPos[0];
    pFacing[1] = vThreatPos[1] - pPos[1];
    pFacing[2] = vThreatPos[2] - pPos[2];
    cover.facing.y = 0.0f;
    vnorm(&cover.facing.x);
    cover.distance = 0.0f;
    cover.movedirection = eDirection_UP;
}

// 0x002ebc78: ZHM3CoverPoint::GetQuality (328 bytes)
float ZHM3CoverPoint::GetQuality(float *targetPos) {
    bool bInside1 = InPositiveHalfPlane(targetPos, m_vPos, m_vN1);
    bool bInside2 = InPositiveHalfPlane(targetPos, m_vPos, m_vN2);
    if (!bInside1 || !bInside2) {
        return -1.0f;
    }
    V3 dir;
    vsub(dir, targetPos, m_vPos);
    float d1 = ZDot(m_vN1, dir);
    float d2 = ZDot(m_vN2, dir);
    float heightPenalty = ZAbs(m_vPos[1] - targetPos[1]);
    if (heightPenalty < 200.0f) {
        heightPenalty = 1.0f;
    }
    return 1.0f - ZAbs(d1 - d2) / ((d1 + d2) * heightPenalty);
}

// 0x002ebdc0: ZHM3CoverPoint::CheckCover (148 bytes)
void ZHM3CoverPoint::CheckCover() {
    if (m_pThreat) {
        V3 vThreatPos;
        m_pThreat->GetWorldPosition(vThreatPos);
        bool bCover = IsCover(vThreatPos);
        if (GetQuality(vThreatPos) < 0.1f || !bCover) {
            ScriptSendCommand(m_pOwner, MSG_CoverCompromised, 0);
        }
    }
}

// 0x002ebe54: ZHM3LowCover::ZHM3LowCover (56 bytes)
ZHM3LowCover::ZHM3LowCover() {
    m_eCovertype = eCOVERBOXLOW;
}

// 0x002ebe8c: ZHM3LowCover::GetShootPosDir (48 bytes)
void ZHM3LowCover::GetShootPosDir(sCover &cover, const float *pos, bool bDefensive) {
    ZHM3CoverPoint::GetShootPosDir(cover, pos, bDefensive);
    cover.movedirection = eDirection_DOWN;
}

// 0x002ebebc: ZHM3CoverCorner::ZHM3CoverCorner (56 bytes)
ZHM3CoverCorner::ZHM3CoverCorner() {
    m_eCovertype = eCOVERCORNER;
}

// 0x002ebef4: ZHM3CoverCorner::Init (52 bytes)
void ZHM3CoverCorner::Init(float *_pos, float *_n1, float *_n2, eCornerType type) {
    ZHM3CoverPoint::Init(_pos, _n1, _n2);
    m_eCornerType = type;
}

// 0x002ebf28: ZHM3CoverCorner::GetQuality (304 bytes)
float ZHM3CoverCorner::GetQuality(float *targetPos) {
    V3 dir;
    vsub(dir, targetPos, m_vPos);
    vnorm(dir);
    V3 n;
    if (InPositiveHalfPlane(targetPos, m_vPos, m_vN1)) {
        CopyV3(n, m_vN1);
    } else {
        CopyV3(n, m_vN2);
    }
    float heightPenalty = ZAbs(m_vPos[1] - targetPos[1]);
    if (heightPenalty < 200.0f) {
        heightPenalty = 1.0f;
    }
    return (1.0f - ZDot(n, dir)) / heightPenalty;
}

// 0x002ec058: ZHM3CoverCorner::IsCover (140 bytes)
bool ZHM3CoverCorner::IsCover(float *TargetPos) {
    bool bInsideFirst = InPositiveHalfPlane(TargetPos, m_vPos, m_vN1);
    bool bInsideSecond = InPositiveHalfPlane(TargetPos, m_vPos, m_vN2);
    bool bCover = bInsideFirst != bInsideSecond;
    if (m_eCornerType != CORNER) {
        if (m_eCornerType == N1) {
            bCover = !bInsideFirst;
        } else {
            bCover = !bInsideSecond;
        }
    }
    return bCover;
}

// 0x002ec0e4: ZHM3CoverCorner::CheckCover (372 bytes)
void ZHM3CoverCorner::CheckCover() {
    if (!m_pThreat) {
        return;
    }
    V3 ThreatPos;
    m_pThreat->GetWorldPosition(ThreatPos);
    bool bCover = IsCover(ThreatPos);
    float qual = GetQuality(ThreatPos);
    if (qual < 0.1f || !bCover) {
        ScriptSendCommand(m_pOwner, MSG_CoverCompromised, 0);
    } else if (qual > 1.2f) {
        ScriptSendCommand(m_pOwner, MSG_CoverFlanking, 0);
    } else {
        sCover cover;
        GetCoverPosDir(cover, 0);
        V3 ownerPos;
        m_pOwner->GetWorldPosition(ownerPos);
        float d = vdist(ownerPos, &cover.position.x);
        if (d > 10.0f) {
            v3 position = cover.position;
            v3 facing = cover.facing;
            zmsg_coverupdatepos _xmit_data(position, facing, cover.movedirection, cover.distance);
            ScriptSendCommand(m_pOwner, MSG_CoverUpdatePos, &_xmit_data);
        }
    }
}

// 0x002ec258: ZHM3CoverCorner::GetPissPosDir (192 bytes)
void ZHM3CoverCorner::GetPissPosDir(REF rPisser, sCover &cover) {
    V3 vDir;
    const float *pN1 = m_vN1;
    const float *pN2 = m_vN2;
    vDir[0] = m_vN1[0] + m_vN2[0];
    vDir[1] = pN1[1] + pN2[1];
    vDir[2] = pN1[2] + pN2[2];
    vnorm(vDir);
    vaddscalar(&cover.position.x, m_vPos, vDir, 35.0f);
    V3 vUp = { 0.0f, 1.0f, 0.0f };
    vcross(&cover.facing.x, vUp, vDir);
}

// 0x002ec318: ZHM3CoverCorner::GetCoverPosDir (828 bytes)
void ZHM3CoverCorner::GetCoverPosDir(sCover &cover, const float *_pos) {
    V3 ThreatPos;
    if (m_pThreat) {
        m_pThreat->GetWorldPosition(ThreatPos);
    } else if (_pos) {
        CopyV3(ThreatPos, _pos);
    }
    const float *pPos = m_vPos;
    bool bInside1 = InPositiveHalfPlane(ThreatPos, m_vPos, m_vN1);
    V3 ThreatDir;
    ThreatDir[1] = 0.0f;
    ThreatDir[0] = ThreatPos[0] - pPos[0];
    ThreatDir[2] = ThreatPos[2] - pPos[2];
    vnorm(ThreatDir);
    V3 n;
    V3 nOther;
    if (bInside1) {
        CopyV3(n, m_vN1);
        CopyV3(nOther, m_vN2);
    } else {
        CopyV3(n, m_vN2);
        CopyV3(nOther, m_vN1);
    }
    V3 up;
    vcross(up, n, ThreatDir);
    vcross(n, ThreatDir, up);
    vnorm(n);
    vsub(&cover.position.x, nOther, n);
    vnorm(&cover.position.x);
    vaddscalar(&cover.position.x, m_vPos, &cover.position.x, 70.0f);
    {
        V3 normalDir;
        if (bInside1) {
            CopyV3(normalDir, m_vN2);
        } else {
            CopyV3(normalDir, m_vN1);
        }
        V3 vDir;
        vsub(vDir, &cover.position.x, m_vPos);
        float fDot = ZDot(vDir, normalDir);
        if (fDot < 30.0f) {
            vaddscalar(&cover.position.x, normalDir, 30.0f - fDot);
        }
    }
    vsub(&cover.facing.x, m_vPos, &cover.position.x);
    cover.facing.y = 0.0f;
    vnorm(&cover.facing.x);
    if (m_pOwner) {
        V3 OwnerPos;
        m_pOwner->GetWorldPosition(OwnerPos);
        V3 moveDir;
        vsub(moveDir, &cover.position.x, OwnerPos);
        vcross(up, moveDir, &cover.facing.x);
        if (up[1] < 0.0f) {
            cover.movedirection = eDirection_RIGHT;
        } else {
            cover.movedirection = eDirection_LEFT;
        }
        cover.distance = vlen(moveDir);
    }
}

// 0x002ec654: ZHM3CoverCorner::GetShootPosDir (664 bytes)
void ZHM3CoverCorner::GetShootPosDir(sCover &cover, const float *_pos, bool bDefensive) {
    V3 ThreatPos;
    if (m_pThreat) {
        m_pThreat->GetWorldPosition(ThreatPos);
    } else if (_pos) {
        CopyV3(ThreatPos, _pos);
    }
    V3 OwnerPos;
    m_pOwner->GetWorldPosition(OwnerPos);
    const float *pPos = m_vPos;
    bool bInside1 = InPositiveHalfPlane(ThreatPos, m_vPos, m_vN1);
    V3 ThreatDir;
    ThreatDir[1] = 0.0f;
    ThreatDir[0] = ThreatPos[0] - pPos[0];
    ThreatDir[2] = ThreatPos[2] - pPos[2];
    vnorm(ThreatDir);
    V3 n;
    V3 nOther;
    if (bInside1) {
        CopyV3(n, m_vN1);
        CopyV3(nOther, m_vN2);
    } else {
        CopyV3(n, m_vN2);
        CopyV3(nOther, m_vN1);
    }
    V3 up;
    vcross(up, n, ThreatDir);
    vcross(n, ThreatDir, up);
    vnorm(n);
    vaddscalar(&cover.position.x, pPos, ThreatDir, -70.0f);
    vaddscalar(&cover.position.x, &cover.position.x, n, 10.0f);
    vsub(&cover.facing.x, ThreatPos, &cover.position.x);
    cover.facing.y = 0.0f;
    vnorm(&cover.facing.x);
    V3 moveDir;
    vsub(moveDir, &cover.position.x, OwnerPos);
    vcross(up, moveDir, &cover.facing.x);
    cover.distance = vlen(moveDir);
    if (up[1] < 0.0f) {
        cover.movedirection = eDirection_RIGHT;
        if (bDefensive) {
            vaddscalar(&cover.position.x, &cover.position.x, n, -10.0f);
        }
    } else {
        vaddscalar(&cover.position.x, &cover.position.x, n, 40.0f);
        cover.movedirection = eDirection_LEFT;
    }
}

// 0x002ec8ec: ZHM3CoverCorner::GetIntermediatePos (432 bytes)
void ZHM3CoverCorner::GetIntermediatePos(float *myPos, float *targetPos, float stepLength, float *intermediatePos) {
    float d = vdist(myPos, targetPos);
    if (d < stepLength) {
        CopyV3(intermediatePos, targetPos);
        return;
    }
    int iter = 0;
    while (d > stepLength + 1.0f && iter < 5) {
        V3 tempTarget;
        vsub(intermediatePos, targetPos, myPos);
        vaddscalar(intermediatePos, myPos, intermediatePos, stepLength / d);
        vsub(tempTarget, intermediatePos, m_vPos);
        vsetlen(tempTarget, 70.0f);
        vadd(intermediatePos, m_vPos, tempTarget);
        d = vdist(intermediatePos, myPos);
        iter++;
    }
}

// 0x002eca9c: ZHM3CylindricalCover::ZHM3CylindricalCover (56 bytes)
ZHM3CylindricalCover::ZHM3CylindricalCover() {
    m_eCovertype = eCOVERCYLINDER;
}

// 0x002ecad4: ZHM3CylindricalCover::Init (44 bytes)
void ZHM3CylindricalCover::Init(float *pos, float radius) {
    m_pThreat = 0;
    m_pOwner = 0;
    CopyV3(m_vPos, pos);
    this->radius = radius;
}

// 0x002ecb00: ZHM3CylindricalCover::IsCover (8 bytes)
bool ZHM3CylindricalCover::IsCover(float *ThreatPos) { return true; }

// 0x002ecb08: ZHM3CylindricalCover::GetQuality (80 bytes)
float ZHM3CylindricalCover::GetQuality(float *ThreatPos) {
    float fHeightDiff = __builtin_fabsf(m_vPos[1] - ThreatPos[1]);
    if (fHeightDiff < 200.0f) {
        fHeightDiff = 1.0f;
    }
    return 1.0f / fHeightDiff;
}

// 0x002ecb58: ZHM3CylindricalCover::CheckCover (224 bytes)
void ZHM3CylindricalCover::CheckCover() {
    if (!m_pThreat) {
        return;
    }
    V3 ownerPos;
    m_pOwner->GetWorldPosition(ownerPos);
    sCover cover;
    GetCoverPosDir(cover, 0);
    float d = vdist(ownerPos, &cover.position.x);
    if (d > 10.0f) {
        v3 position = cover.position;
        v3 facing = cover.facing;
        zmsg_coverupdatepos _xmit_data(position, facing, cover.movedirection, cover.distance);
        ScriptSendCommand(m_pOwner, MSG_CoverUpdatePos, &_xmit_data);
    }
}

// 0x002ecc38: ZHM3CylindricalCover::ShootIntoGround (212 bytes)
bool ZHM3CylindricalCover::ShootIntoGround(float *pos) {
    // The probe starts 100 units above pos and shoots 300 units straight down.
    float fDown = -100.0f;
    COLI rColi;
    rColi.lp[0] = pos[0];
    rColi.lp[2] = pos[2];
    rColi.lp[1] = pos[1] - fDown;
    rColi.m_bBothSides = true;
    zmath::vset(rColi.ln, 0.0f, fDown, 0.0f);
    vscalar(rColi.ln, 3.0f);
    if (g_pEngineData->m_pRoot->ChkLineColi(&rColi, GT_StdObjs, COLIMASK_Background, -1, true, false)) {
        v3copy(pos, rColi.cp);
        return true;
    }
    return false;
}

// 0x002ecd0c: ZHM3CylindricalCover::GetCoverPlanes (484 bytes)
void ZHM3CylindricalCover::GetCoverPlanes(float *pos, V3 *planePoint, V3 *planeNormal) {
    V3 dir;
    vsub(dir, m_vPos, pos);
    dir[1] = 0.0f;
    float d = vnorm(dir);
    float value = ZSqrt(d * d - radius * radius);
    float dn = radius * d / value;
    V3 up;
    zmath::vset(up, 0.0f, 1.0f, 0.0f);
    V3 n;
    vcross(n, up, dir);
    vnorm(n);
    vscalar(n, dn);
    vadd(planePoint[0], m_vPos, n);
    vaddscalar(planePoint[1], m_vPos, n, -1.0f);
    planePoint[0][1] = 0.0f;
    planePoint[1][1] = 0.0f;
    V3 d1;
    V3 d2;
    vsub(d1, planePoint[0], pos);
    vsub(d2, planePoint[1], pos);
    d1[1] = -pos[1];
    vcross(planeNormal[0], d1, up);
    vcross(planeNormal[1], up, d2);
    vnorm(planeNormal[0]);
    vnorm(planeNormal[1]);
}

// 0x002ecef0: ZHM3CylindricalCover::GetPissPosDir (240 bytes)
void ZHM3CylindricalCover::GetPissPosDir(REF rPisser, sCover &cover) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rPisser);
    V3 vGeomPos;
    vreset(vGeomPos);
    pGeom->GetRootPoint(vGeomPos);
    V3 dir;
    vsub(dir, vGeomPos, m_vPos);
    vnorm(dir);
    vaddscalar(&cover.position.x, m_vPos, dir, 35.0f);
    V3 up = { 0.0f, 1.0f, 0.0f };
    vcross(&cover.facing.x, up, dir);
}

// 0x002ecfe0: ZHM3CylindricalCover::GetCoverPosDir (392 bytes)
void ZHM3CylindricalCover::GetCoverPosDir(sCover &cover, const float *_pos) {
    V3 ThreatPos;
    if (m_pThreat) {
        m_pThreat->GetWorldPosition(ThreatPos);
    } else if (_pos) {
        CopyV3(ThreatPos, _pos);
    }
    const float *pPos = m_vPos;
    float *pFacing = &cover.facing.x;
    V3 coverDir;
    coverDir[1] = 0.0f;
    coverDir[0] = pPos[0] - ThreatPos[0];
    coverDir[2] = pPos[2] - ThreatPos[2];
    vnorm(coverDir);
    vscalar(pFacing, coverDir, -1.0f);
    vaddscalar(&cover.position.x, pPos, coverDir, radius + 70.0f);
    ShootIntoGround(&cover.position.x);
    if (m_pOwner) {
        V3 OwnerPos;
        m_pOwner->GetWorldPosition(OwnerPos);
        V3 moveDir;
        vsub(moveDir, &cover.position.x, OwnerPos);
        cover.distance = vdist(&cover.position.x, OwnerPos);
        vcross(moveDir, moveDir, &cover.facing.x);
        if (moveDir[1] < 0.0f) {
            cover.movedirection = eDirection_RIGHT;
        } else {
            cover.movedirection = eDirection_LEFT;
        }
    }
}

// 0x002ed168: ZHM3CylindricalCover::GetShootPosDir (644 bytes)
void ZHM3CylindricalCover::GetShootPosDir(sCover &cover, const float *_pos, bool bDefensive) {
    V3 ThreatPos;
    if (m_pThreat) {
        m_pThreat->GetWorldPosition(ThreatPos);
    } else if (_pos) {
        CopyV3(ThreatPos, _pos);
    }
    V3 OwnerPos;
    m_pOwner->GetWorldPosition(OwnerPos);
    V3 normals[2];
    V3 points[2];
    GetCoverPlanes(ThreatPos, points, normals);
    V3 d1;
    V3 d2;
    vsub(d1, OwnerPos, points[0]);
    vsub(d2, OwnerPos, points[1]);
    float dist1 = ZDot(d1, normals[0]);
    float dist2 = ZDot(d2, normals[1]);
    if (dist1 < dist2) {
        dist1 += 50.0f;
        vscalar(normals[0], -dist1);
        vadd(&cover.position.x, OwnerPos, normals[0]);
        cover.movedirection = eDirection_LEFT;
    } else {
        if (!bDefensive) {
            dist2 += 30.0f;
        }
        vscalar(normals[1], -dist2);
        vadd(&cover.position.x, OwnerPos, normals[1]);
        cover.movedirection = eDirection_RIGHT;
    }
    vsub(d1, m_vPos, &cover.position.x);
    d1[1] = 0.0f;
    float dist = vlen(d1);
    vaddscalar(&cover.position.x, &cover.position.x, d1, (dist - (radius + 70.0f)) / dist);
    cover.distance = vdist(OwnerPos, &cover.position.x);
    vsub(&cover.facing.x, ThreatPos, &cover.position.x);
    cover.facing.y = 0.0f;
    vnorm(&cover.facing.x);
}

// 0x002ed3ec: ZHM3CylindricalCover::GetIntermediatePos (456 bytes)
void ZHM3CylindricalCover::GetIntermediatePos(float *myPos, float *targetPos, float stepLength, float *intermediatePos) {
    float d = vdist(myPos, targetPos);
    CopyV3(intermediatePos, targetPos);
    if (d < stepLength) {
        return;
    }
    V3 tempTarget;
    V3 pos;
    pos[0] = m_vPos[0];
    pos[2] = m_vPos[2];
    pos[1] = myPos[1];
    int iTries = 0;
    if (d > stepLength + 5.0f) {
        do {
            vsub(intermediatePos, intermediatePos, myPos);
            vaddscalar(intermediatePos, myPos, intermediatePos, stepLength / d);
            vsub(tempTarget, intermediatePos, pos);
            if (vlen(tempTarget) < radius + 70.0f) {
                vsetlen(tempTarget, radius + 70.0f);
            }
            vadd(intermediatePos, pos, tempTarget);
            d = vdist(intermediatePos, myPos);
            iTries++;
        } while (d > stepLength + 5.0f && iTries < 10);
    }
}

// 0x0045edc0: ZHM3CoverPoint::GetPissPosDir (8 bytes)
void ZHM3CoverPoint::GetPissPosDir(REF rPisser, sCover &cover) {}

// 0x0045edc8: ZHM3CoverPoint::GetIntermediatePos (8 bytes)
void ZHM3CoverPoint::GetIntermediatePos(float *myPos, float *targetPos, float stepLength, float *intermediatePos) {}

