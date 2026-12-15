#include "engine/shared/dynamics1d/damper.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/abs.h"

// 0x0025f69c: CDamper::CDamper (236 bytes)
CDamper::CDamper(uint8 iBoneWheelID, ECarEnd eCarEnd, ECarSide eCarSide, float fDamperLen)
    : m_Spring(), m_Wy0(), m_Wy1(), m_Coli() {
    m_iBoneWheelID = iBoneWheelID;
    m_eCarEnd = eCarEnd;
    m_eCarSide = eCarSide;
    m_Wy0.SetMass(20.0f);
    m_Wy1.SetMass(200.0f);
    SetParamsHeavyCar(fDamperLen);
    m_Coli.ColiRef = 0;
    m_Coli.m_bBothSides = false;
    m_fGravityFac = 1.0f;
}

// 0x0025f788: CDamper::LoadSave (372 bytes)
void CDamper::LoadSave(ISerializerStream &stream, const bool bSaving) {
    stream.Exchange("m_vPos", m_vPos);
    stream.Exchange("m_bDamperAtMinLen", m_bDamperAtMinLen);
    stream.Exchange("m_fGravity", m_fGravity);
    stream.Exchange("m_fMinLen", m_fMinLen);
    stream.Exchange("m_fMaxLen", m_fMaxLen);
    stream.Exchange("m_fMinLenForSound", m_fMinLenForSound);
    m_Spring.CSpring1D::LoadSave(stream, bSaving);
    m_Wy0.CParticle1D::LoadSave(stream, bSaving);
    m_Wy1.CParticle1D::LoadSave(stream, bSaving);
    stream.Exchange("m_iBoneWheelID", m_iBoneWheelID);
    uint32 enumValue;
    if (!bSaving) {
        stream.Exchange("m_eCarEnd", enumValue);
        m_eCarEnd = static_cast<ECarEnd>(enumValue);
        stream.Exchange("m_eCarSide", enumValue);
        m_eCarSide = static_cast<ECarSide>(enumValue);
    } else {
        enumValue = m_eCarEnd;
        stream.Exchange("m_eCarEnd", enumValue);
        enumValue = m_eCarSide;
        stream.Exchange("m_eCarSide", enumValue);
    }
}

// 0x0025f8fc: CDamper::~CDamper (16 bytes)
CDamper::~CDamper() {}

// 0x0025f90c: CDamper::SetParamsHeavyCar (120 bytes)
void CDamper::SetParamsHeavyCar(float fDamperLen) {
    m_fGravity = -1000.0f;
    float halfLen = fDamperLen * 0.5f;
    m_fMinLenForSound = halfLen;
    m_fMinLen = halfLen;
    m_fMaxLen = fDamperLen + halfLen;
    m_Wy0.SetParamsHeavyCar();
    m_Wy1.SetParamsHeavyCar();
    m_Spring.SetParamsHeavyCar(fDamperLen);
}

// 0x0025f984: CDamper::InitAtGround (292 bytes)
// The reference clamps the sag distance with a min.s instruction, which the
// pinned compiler emits only under -funsafe-math-optimizations. With that unit
// flag the body below is byte-exact; without it the clamp becomes a branch.
void CDamper::InitAtGround(const float *vPos) {
    vcopy(m_vPos, vPos);
    m_Wy0.InitPos(0.0f);
    m_Wy0.InitGroundPos(0.0f);
    float fGround = FindGround(m_vPos[1]);
    m_Wy0.InitPos(fGround);
    m_Wy0.InitGroundPos(fGround);
    float fDeltaY = m_Wy1.GetMass() * ZAbs(m_fGravity) / m_Spring.GetK();
    fDeltaY = fDeltaY < 0.0f ? 0.0f : (fDeltaY < m_Spring.GetRestLen() ? fDeltaY : m_Spring.GetRestLen());
    float fY = fGround + (m_Spring.GetRestLen() - fDeltaY);
    m_vPos[1] = fY;
    m_Wy1.InitPos(fY);
    m_Spring.SetParticles(&m_Wy0, &m_Wy1);
    m_Spring.Reset();
}

// 0x0025faa8: CDamper::SetHorizontalPos (20 bytes)
void CDamper::SetHorizontalPos(const float *vHorPos) {
    m_vPos[0] = vHorPos[0];
    m_vPos[2] = vHorPos[2];
}

// 0x0025fabc: CDamper::SetGroundAndHorSpeed (92 bytes)
void CDamper::SetGroundAndHorSpeed(float fHorSpd, bool bFindGround) {
    float groundY = -1.0e38f;
    if (bFindGround)
        groundY = FindGround(GetUpperYPos());
    m_Wy0.SetGroundAndHorSpeed(groundY, fHorSpd);
}

// 0x0025fb18: CDamper::DoBump (48 bytes)
void CDamper::DoBump(float fBumpFac) {
    fBumpFac *= 5.0f;
    m_Wy0.m_fPos += fBumpFac + fBumpFac;
    m_Wy1.m_fPos += fBumpFac;
}

// 0x0025fb48: CDamper::DynamicsTimeStep (184 bytes)
void CDamper::DynamicsTimeStep(float fTimeStep) {
    float gravityForce = m_fGravity * m_fGravityFac;
    m_Wy0.m_fForce = gravityForce * m_Wy0.GetMass();
    m_Wy1.m_fForce = gravityForce * m_Wy1.GetMass();
    m_Spring.ApplyForce(fTimeStep);
    m_Wy0.VerletG(fTimeStep);
    m_Wy1.m_fMinPos = m_Wy0.m_fPos + 1.0f;
    m_Wy1.VerletG(fTimeStep);
    SatisfyConstraints();
}

// 0x0025fc00: CDamper::SatisfyConstraints (116 bytes)
void CDamper::SatisfyConstraints() {
    float fDeltaDist = m_Wy1.m_fPos - m_Wy0.m_fPos;
    m_bDamperAtMinLen = false;
    if (fDeltaDist <= m_fMinLenForSound)
        m_bDamperAtMinLen = true;
    float fTargetLen;
    if (fDeltaDist < m_fMinLen)
        fTargetLen = m_fMinLen;
    else if (fDeltaDist > m_fMaxLen)
        fTargetLen = m_fMaxLen;
    else
        return;
    float fDistToMove = fDeltaDist - fTargetLen;
    // The original keeps the particle result in a local that the release build
    // discards; assigning it is what keeps the call out of tail position.
    bool bAtMinPos;
    if (fDistToMove < 0.0f)
        bAtMinPos = m_Wy0.AtMinPos();
}

// 0x0025fc74: CDamper::GetUpperYPos (8 bytes)
float CDamper::GetUpperYPos() {
    return m_Wy1.m_fPos;
}

// 0x0025fc7c: CDamper::FindGround (208 bytes)
float CDamper::FindGround(float fYStartCheckVal) {
    m_Coli.t = 1.0f;
    vcopy(m_Coli.lp, m_vPos);
    // The probe starts 100 units above the given height.
    m_Coli.lp[1] = fYStartCheckVal + 100.0f;
    // It points straight down for 5000 units.
    V3 &ln = m_Coli.ln;
    zmath::vset(ln, 0.0f, -5000.0f, 0.0f);
    if (g_pEngineData->m_pRoot->ChkLineColi(&m_Coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObjMask, true, false))
        return m_Coli.cp[1];
    return m_Wy0.GetGroundPos();
}

