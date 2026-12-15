#include "openblood/refcast.h"
#include "openblood/replaceable.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/fysix/ragdoll.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/waterbox.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

float g_fNailGun = 0.0f;
int g_lMaxRagdolls = 4;
template <> ZLNKOBJ *ref_cast<ZLNKOBJ>(REF ref);
template <> ZLNKOBJ *geom_cast<ZLNKOBJ>(ZGEOM *pObj);

int g_lTimeOut = 1000;
float g_fFlymo = 1.0f;
float g_fForceMult = 0.3f;

// 0x00244ae4: CRagdoll2::CRagdoll2 (172 bytes)
CRagdoll2::CRagdoll2(bool bDragdoll)
    : m_nFixedPars(0), m_pParticles(0) {
    m_bDragdoll = bDragdoll;
    m_fLastDeltaTime = 0.0f;
    m_bTimeOutEnabled = false;
    m_bActive = false;
    m_fStartTime.secs = 0;
    m_pLnkObj = 0;
    for (int i = 0; i < 16; i++) {
        ParticleProperty *property = &m_aParticleProperty[i];
        property->fixed = false;
        property->timeout = 0;
        vset(property->fixed_pos, 0.0f, 0.0f, 0.0f);
    }
}

// 0x00244b90: CRagdoll2::~CRagdoll2 (36 bytes)
CRagdoll2::~CRagdoll2() {
    End();
}

// 0x00244be8: CRagdoll2::Activate (212 bytes)
OBM_FN void CRagdoll2::Activate(const ZBone *bones, bool bFromAnim) {
    if (bFromAnim) {
        ComputeParticlePositionsSub(bones, true);
        m_pParticles->InitOkX();
        m_pParticles->FindFaces();
        m_pParticles->ZeroOut(5);
        V3 vBackward;
        GetLocalPelvis(vBackward, m_vGroundToPelvis);
    }
    m_nTimeOut = g_pRenderDll->GetRagdollContainer()->GetTimeOutValue();
    m_bTimeOutEnabled = m_nTimeOut > 0;
    m_nNoMove = 0;
    m_fThreshold = 50.0f;
    m_fWeightedSpeed = 2500.0f;
    m_bActive = true;
    m_pLnkObj->GetWorldPosition(m_vOldPos);
}

// 0x00244cbc: CRagdoll2::EnableTimeOut (156 bytes)
void CRagdoll2::EnableTimeOut(bool bTimeOutEnabled) {
    const int tmp = g_pRenderDll->GetRagdollContainer()->GetTimeOutValue();
    if (!m_bTimeOutEnabled && bTimeOutEnabled && tmp != 0) {
        m_nTimeOut = tmp;
        m_nNoMove = 0;
        m_fThreshold = 50.0f;
        m_fWeightedSpeed = 2500.0f;
    }
    m_bTimeOutEnabled = bTimeOutEnabled && tmp != 0;
}

// 0x00244d58: CRagdoll2::FixParticle (296 bytes)
bool CRagdoll2::FixParticle(int32 lParticle, const float *vPos) {
    ParticleProperty &pp = m_aParticleProperty[lParticle];
    if (!pp.fixed) {
        pp.timeout = 0;
        m_nFixedPars++;
        pp.fixed = true;
    } else {
        V3 vPos2;
        m_pParticles->GetParticlePos(lParticle, vPos2);
        if (g_pRenderDll->GetRagdollContainer()->GetNailGunValue() < 0.1f && vdist(vPos, vPos2) > 50.0f) {
            pp.timeout++;
            if (pp.timeout >= 20) {
                m_nFixedPars--;
                pp.fixed = false;
                return false;
            }
        } else {
            pp.timeout = 0;
        }
    }
    vcopy(pp.fixed_pos, vPos);
    return true;
}

// 0x00244e80: CRagdoll2::UnfixParticle (52 bytes)
void CRagdoll2::UnfixParticle(int32 lParticle) {
    ParticleProperty *pProperty = &m_aParticleProperty[lParticle];
    if (pProperty->fixed) {
        pProperty->fixed = false;
        m_nFixedPars--;
    }
}

// 0x00244eb4: CRagdoll2::GetParticlePos (36 bytes)
void CRagdoll2::GetParticlePos(float *vPos, int32 lParticle) const {
    m_pParticles->GetParticlePos(lParticle, vPos);
}

// 0x00244ed8: CRagdoll2::GetParticleVel (36 bytes)
void CRagdoll2::GetParticleVel(float *vVel, int32 lParticle) const {
    m_pParticles->GetParticleVel(lParticle, vVel);
}

// 0x00244efc: CRagdoll2::SetDamping (36 bytes)
void CRagdoll2::SetDamping(float fDamping) {
    m_pParticles->SetDamping(ZMIN(ZMAX(fDamping, 0.0f), 1.0f));
}

// 0x00244f20: CRagdoll2::ReinitializeSpecialConstraint (24 bytes)
void CRagdoll2::ReinitializeSpecialConstraint(int32 lConstraint, int32 lParticle1, int32 lParticle2, float fDist) {
    m_pParticles->InitSpecialConstraint(lConstraint, lParticle1, lParticle2, fDist);
}

// 0x00244f38: CRagdoll2::IsMoving (272 bytes)
bool CRagdoll2::IsMoving() const {
    if (!m_bActive) {
        return false;
    }
    if (!m_ColiInfo.bCollision && !m_ColiInfo.bInWater) {
        return true;
    }
    if (!m_ColiInfo.sPartColi[0].bCollision) {
        return true;
    }
    if (m_bDragdoll && m_nFixedPars != 0) {
        return true;
    }
    if (m_fLastDeltaTime > 0.0f) {
        V3 pos;
        V3 diff;
        m_pLnkObj->GetWorldPosition(pos);
        vsub(diff, pos, m_vOldPos);
        const float velLen = vlen(diff) / m_fLastDeltaTime;
        if (velLen > 10.0f) {
            return true;
        }
    }
    if (m_ColiInfo.sPartColi[1].bCollision ? m_ColiInfo.nCollides < 5 : m_ColiInfo.nCollides < 4) {
        return true;
    }
    return false;
}

// 0x00245048: CRagdoll2::Move (1952 bytes)
OBM_FN bool CRagdoll2::Move(float *mGroundOffset, float *vGroundOffset, float fTimeStep) {
    if (!m_bActive) {
        return false;
    }
    const float flymo = g_pRenderDll->GetRagdollContainer()->GetFlymoValue();
    if (flymo == 0.0f) {
        return true;
    }
    m_pLnkObj->GetWorldPosition(m_vOldPos);
    const float fDeltaY = m_pLnkObj && m_pLnkObj->IsInElevator()
        ? m_pLnkObj->GetElevatorDeltaY()
        : 0.0f;
    if (ZAbs(fDeltaY) > 0.05f) {
        for (int32 i = 0; i < 16; i++) {
            V3 v0;
            m_pParticles->GetParticlePos(i, v0);
            v0[1] += fDeltaY;
            m_pParticles->SetParticlePos(i, v0);
            m_pParticles->GetParticleOKPos(i, v0);
            v0[1] += fDeltaY;
            m_pParticles->SetParticleOKPos(i, v0);
            m_pParticles->GetParticleOldPos(i, v0);
            v0[1] += fDeltaY;
            m_pParticles->SetParticleOldPos(i, v0);
        }
    }

    if (fTimeStep > 0.1f) {
        fTimeStep = 0.1f;
    }
    if (fTimeStep < 0.01f) {
        fTimeStep = 0.01f;
    }
    float fDeltaTimeStep = flymo * fTimeStep;
    uint16 nSteps = 1;
    float fSpeed;
    const REF rLastWaterBox = m_ColiInfo.rWaterBox;
    bool bDragged = false;
    do {
        uint16 steps = 0;
        for (int32 i = 0; i < 16; i++) {
            ParticleProperty &particleProperty = m_aParticleProperty[i];
            if (particleProperty.fixed) {
                V3 vCurPos;
                V3 vDiff;
                m_pParticles->SetParticleMass(i, 10000.0f);
                m_pParticles->GetParticlePos(i, vCurPos);
                vsub(vDiff, particleProperty.fixed_pos, vCurPos);
                const float fLength = vlen(vDiff);
                const float fMaxLen = g_pRenderDll->GetRagdollContainer()->GetNailGunValue() < 0.1f
                    ? 20.0f
                    : 50.0f;
                if (fLength > fMaxLen) {
                    vscalar(vDiff, fMaxLen / fLength);
                    steps = steps > static_cast<uint16>(FCeil(fLength / fMaxLen))
                        ? steps
                        : static_cast<uint16>(FCeil(fLength / fMaxLen));
                }
                vadd(vCurPos, vCurPos, vDiff);
                m_pParticles->SetParticlePos(i, vCurPos);
                bDragged = true;
            } else {
                m_pParticles->SetParticleMass(i, 1.0f);
            }
        }
        if (steps != 0 && ZAbs(fDeltaTimeStep - fTimeStep) < 0.000001f) {
            nSteps = steps;
            fDeltaTimeStep = fDeltaTimeStep / static_cast<float>(steps);
        }
        nSteps--;
        SRagdollCollisionInfo ColiInfo;
        fSpeed = m_pParticles->MoveRagdoll(ColiInfo, fDeltaTimeStep, bDragged);
        if (nSteps == 0) {
            m_fLastDeltaTime = fDeltaTimeStep;
            m_ColiInfo.bCollision = false;
            m_ColiInfo.bWaterImpact = !m_ColiInfo.bInWater && ColiInfo.bInWater && !m_ColiInfo.bWaterImpact;
            m_ColiInfo.bInWater = ColiInfo.bInWater;
            m_ColiInfo.rWaterBox = ColiInfo.bInWater ? ColiInfo.rWaterBox : 0;
            m_ColiInfo.nCollides = 0;
            for (uint32 n = 0; n < 6; n++) {
                SPartColi &tmp = ColiInfo.sPartColi[n];
                SPartColi &part = m_ColiInfo.sPartColi[n];
                tmp.bImpact = !part.bCollision && tmp.bCollision && !part.bImpact;
                part = tmp;
                if (part.bCollision) {
                    m_ColiInfo.bCollision = true;
                    m_ColiInfo.nCollides++;
                    int idx;
                    switch (n) {
                    case 0:
                        idx = 5;
                        break;
                    case 1:
                        idx = 0;
                        break;
                    case 2:
                        idx = 11;
                        break;
                    case 3:
                        idx = 10;
                        break;
                    case 4:
                        idx = 15;
                        break;
                    case 5:
                        idx = 14;
                        break;
                    }
                    m_pParticles->GetParticleVel(idx, part.vel);
                }
            }
        }
    } while (nSteps != 0);

    if (rLastWaterBox != m_ColiInfo.rWaterBox) {
        ZWaterBox *pLastWB = ref_cast<ZWaterBox>(rLastWaterBox);
        ZWaterBox *pCurWB = ref_cast<ZWaterBox>(m_ColiInfo.rWaterBox);
        const REF lobj = m_pLnkObj->GetRef();
        if (pLastWB) {
            pLastWB->Remove(lobj);
        }
        if (pCurWB) {
            pCurWB->Add(lobj);
        }
    }
    if (m_ColiInfo.bCollision || m_ColiInfo.bInWater) {
        if (m_ColiInfo.bWaterImpact) {
            m_nTimeOut = g_pRenderDll->GetRagdollContainer()->GetTimeOutValue();
            m_nNoMove = 0;
        }
        if (m_nTimeOut > 0) {
            m_nTimeOut--;
        }
        m_fWeightedSpeed = m_fWeightedSpeed * 0.9f + fSpeed;
        if (m_fWeightedSpeed < m_fThreshold * 50.0f) {
            m_nNoMove++;
        } else {
            m_nNoMove = 0;
        }
        m_fThreshold = m_fThreshold * 1.002f;
        if (m_fThreshold > 300.0f) {
            m_fThreshold = 300.0f;
        }
    }
    if (m_bTimeOutEnabled && (m_nNoMove >= 251 || m_nTimeOut == 0)) {
        m_bActive = false;
        return false;
    }
    V3 vCurPos;
    m_pParticles->GetParticlePos(5, vCurPos);
    if (vCurPos[1] < -10000.0f) {
        m_bActive = false;
        return false;
    }
    CalcGroundOffset(mGroundOffset, vGroundOffset);
    return true;
}

// 0x002457e8: CRagdoll2::CalcGroundOffset (380 bytes)
void CRagdoll2::CalcGroundOffset(float *mGroundOffset, float *vGroundOffset) {
    V3 vBackward;
    GetLocalPelvis(vBackward, vGroundOffset);
    float t = g_pSysInterface->FrameTime - m_fStartTime;
    V3 vZAxis = { 0.0f, 0.0f, 1.0f };
    V3 v0;
    if (t < 1.0f) {
        t = 1.0f - t;
        vpul(vBackward, mGroundOffset, vZAxis, t);
        vscalar(v0, m_vGroundToPelvis, t);
        vsub(vGroundOffset, v0);
    }
    vangpul(v0, vZAxis, vBackward, g_pSysInterface->DeltaFrameTime * DegToRad(20.0f));
    createmat(mGroundOffset, v0, 0);
    float fLength = vnorm(vGroundOffset);
    float fMaxLength = g_pSysInterface->DeltaFrameTime * 2000.0f;
    vscalar(vGroundOffset, ZMIN(fLength, fMaxLength));
}

// 0x00245964: CRagdoll2::CreateParticles (76 bytes)
void CRagdoll2::CreateParticles() {
    End();
    m_pParticles = new ConstrainedParticleSystem;
    m_pParticles->SetLnkObj(m_pLnkObj);
}

// 0x002459b0: CRagdoll2::LoadSave (220 bytes)
void CRagdoll2::LoadSave(ISerializerStream &stream, const bool isSaving) {
    REF rLnkObj = m_pLnkObj->GetRef();
    stream.Exchange("rLnkObj", rLnkObj);
    stream.ExchangeArray("m_vGroundToPelvis", m_vGroundToPelvis, 3);
    stream.Exchange("m_bActive", m_bActive);
    if (!isSaving) {
        Setup(ref_cast<ZLNKOBJ>(rLnkObj));
        if (m_bActive) {
            Activate(m_pLnkObj->m_pBoneModify->GetBones(m_pLnkObj), false);
        }
    }
    m_pParticles->LoadSave(stream, isSaving);
}

// 0x00245a8c: CRagdoll2::Setup (192 bytes)
bool CRagdoll2::Setup(const ZLNKOBJ *pLnkObj) {
    if (!pLnkObj) {
        return false;
    }
    for (int i = 0; i < 16; i++) {
        ParticleProperty *pProperty = &m_aParticleProperty[i];
        pProperty->fixed = false;
        pProperty->timeout = 0;
    }
    m_nFixedPars = 0;
    m_pJesusLocalBones = reinterpret_cast<const ZBone *>(
        g_pRenderDll->m_pPrimControl->GetLocalPrimBones(pLnkObj->PrimHandle()));
    m_pLnkObj = pLnkObj;
    m_fStartTime = g_pSysInterface->FrameTime;
    InitIndices();
    CreateParticles();
    m_ColiInfo.bInWater = false;
    m_ColiInfo.bCollision = false;
    return true;
}

// 0x00245b4c: CRagdoll2::Init (160 bytes)
bool CRagdoll2::Init(const ZLNKOBJ *pLnkObj, const ZBone *pGlobalBones, int m_lNumBones) {
    if (!Setup(pLnkObj)) {
        return false;
    }
    if (pLnkObj->GetAnimationModel()->m_Valid) {
        ComputeParticlePositions(m_lNumBones, pGlobalBones);
    } else {
        ComputeParticlePositions(g_pRenderDll->m_pPrimControl->GetNrBones(pLnkObj->PrimHandle()), pGlobalBones);
    }
    return true;
}

// 0x00245bec: CRagdoll2::End (64 bytes)
void CRagdoll2::End() {
    if (m_pParticles)
        delete m_pParticles;
    m_pParticles = 0;
}

// 0x00245c2c: CRagdoll2::GetLinkMatPos_global (268 bytes)
bool CRagdoll2::GetLinkMatPos_global(long int lLinkNum, float *m0, float *p0, float *c0, float *s0, const ZBone *bones) const {
    const SBoneDefinition *pBoneDefinition = m_pLnkObj->GetBoneDefinitions();
    pBoneDefinition += lLinkNum;
    if (c0) {
        vcopy(c0, pBoneDefinition->Center);
    }
    if (s0) {
        vcopy(s0, pBoneDefinition->Size);
    }
    const ZBone *pBone = &bones[lLinkNum];
    mcpy(m0, pBone->_Mat);
    vcopy(p0, pBone->_Pos);
    m_pLnkObj->GetRootMatPos(m0, p0);
    return true;
}

// 0x00245d38: CRagdoll2::Hit (476 bytes)
void CRagdoll2::Hit(const float *p0, const float *vDir, const float fForce) {
    V3 vDir1;
    vcopy(vDir1, vDir);
    vDir1[1] += vlen(vDir) * 0.3f;
    m_pParticles->BlowDirBomb(p0, g_pRenderDll->GetRagdollContainer()->GetForceMultValue() * fForce, vDir1);
    if (g_pRenderDll->GetRagdollContainer()->GetNailGunValue() >= 0.1f) {
        V3 vDir2;
        V3 vPos;
        vnorm(vDir2, vDir);
        vDir2[1] += 0.4f;
        m_pParticles->GetParticlePos(0, vPos);
        COLI coli;
        vcopy(coli.lp, vPos);
        vscalar(coli.ln, vDir2, 4000.0f);
        coli.m_bBothSides = false;
        if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObjMask, true, false)) {
            vcopy(vPos, coli.cp);
            vaddscalar(vPos, vDir2, -20.0f);
            FixParticle(10, vPos);
        }
    }
}

// 0x00245f14: CRagdoll2::ComputeParticlePositionsSub (4700 bytes)
void CRagdoll2::ComputeParticlePositionsSub(const ZBone *bones, bool bInMotion) {
    struct ZHelper {
        static void SetStuff(ConstrainedParticleSystem *psys, uint16 index, const float (&v)[3], bool bInMotion) {
            static const float zero[3] = { 0.0f, 0.0f, 0.0f };
            if (!bInMotion) {
                psys->SetParticlePos(index, v);
                psys->SetParticleOldPos(index, v);
                psys->SetParticleVel(index, zero);
            } else {
                V3 vel;
                V3 old;
                psys->GetParticleOldPos(index, old);
                vsub(vel, v, old);
                const float dt = g_pSysInterface->DeltaFrameTime > 0.0f ? g_pSysInterface->DeltaFrameTime : 1.0f;
                vscalar(vel, 0.02f / dt);
                psys->SetParticleVel(index, vel);
            }
        }
    };

    M33 m0;
    V3 p0;
    V3 c0;
    V3 s0;

    if (GetLinkMatPos_global(m_nHeadIx, m0, p0, c0, s0, bones)) {
        vsetzero(c0);
        vmmul(c0, m0);
        vadd(p0, c0);
        ZHelper::SetStuff(m_pParticles, 0, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nNeckIx, m0, p0, c0, s0, bones)) {
        vsetzero(c0);
        vmmul(c0, m0);
        vadd(p0, c0);
        ZHelper::SetStuff(m_pParticles, 1, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nRUpperArmIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 2, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nLUpperArmIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 3, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nRLowerArmIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 4, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nLLowerArmIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 7, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nRHandIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 10, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nLHandIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 11, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nSpineIx, m0, p0, c0, s0, bones)) {
        if (s0[1] < 10.0f)
            s0[1] = 10.0f;
        c0[0] = 0.0f;
        c0[2] = 0.0f;
        c0[1] = c0[0] - s0[1] * 0.8f;
        vmmul(c0, m0);
        vadd(p0, c0);
        ZHelper::SetStuff(m_pParticles, 5, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nSpineIx, m0, p0, c0, s0, bones)) {
        if (s0[1] < 10.0f)
            s0[1] = 10.0f;
        c0[0] = 0.0f;
        c0[2] = 0.0f;
        c0[1] = c0[0] + s0[1] * 0.8f;
        vmmul(c0, m0);
        vadd(p0, c0);
        ZHelper::SetStuff(m_pParticles, 6, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nRThighIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 8, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nLThighIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 9, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nRCalfIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 12, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nLCalfIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 13, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nRFootIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 14, p0, bInMotion);
    }
    if (GetLinkMatPos_global(m_nLFootIx, m0, p0, c0, s0, bones)) {
        ZHelper::SetStuff(m_pParticles, 15, p0, bInMotion);
    }
}

inline uint16 CRagdoll2::GetBoneIndex(uint8 lBoneId) const {
    int32 nr = m_pLnkObj->GetBoneNrFromId(lBoneId);
    if (nr > 0) {
        return nr;
    }
    return 0;
}

// 0x00247170: CRagdoll2::InitIndices (784 bytes)
void CRagdoll2::InitIndices() {
    m_nPelvisIx = GetBoneIndex(PELVIS);
    m_nSpineIx = GetBoneIndex(SPINE);
    m_nSpine1Ix = GetBoneIndex(SPINE_1);
    m_nNeckIx = GetBoneIndex(NECK);
    m_nHeadIx = GetBoneIndex(HEAD);
    m_nLClavicleIx = GetBoneIndex(LEFT_CLAVICLE);
    m_nLUpperArmIx = GetBoneIndex(LEFT_UPPER_ARM);
    m_nLLowerArmIx = GetBoneIndex(LEFT_FOREARM);
    m_nLHandIx = GetBoneIndex(LEFT_HAND);
    m_nRClavicleIx = GetBoneIndex(RIGHT_CLAVICLE);
    m_nRUpperArmIx = GetBoneIndex(RIGHT_UPPER_ARM);
    m_nRLowerArmIx = GetBoneIndex(RIGHT_FOREARM);
    m_nRHandIx = GetBoneIndex(RIGHT_HAND);
    m_nLThighIx = GetBoneIndex(LEFT_THIGH);
    m_nLCalfIx = GetBoneIndex(LEFT_CALF);
    m_nLFootIx = GetBoneIndex(LEFT_FOOT);
    m_nRThighIx = GetBoneIndex(RIGHT_THIGH);
    m_nRCalfIx = GetBoneIndex(RIGHT_CALF);
    m_nRFootIx = GetBoneIndex(RIGHT_FOOT);
    m_nLForeTwistIx = m_pLnkObj->GetBoneNrFromName("LEFT_FORETWIST");
    m_nRForeTwistIx = m_pLnkObj->GetBoneNrFromName("RIGHT_FORETWIST");
}

// 0x00247480: CRagdoll2::PrimChanged (80 bytes)
void CRagdoll2::PrimChanged(uint32 lNewPrim) {
    InitIndices();
    m_pJesusLocalBones = reinterpret_cast<const ZBone *>(
        g_pRenderDll->m_pPrimControl->GetLocalPrimBones(lNewPrim));
}

// 0x002474d0: CRagdoll2::GetLocalPelvis (648 bytes)
void CRagdoll2::GetLocalPelvis(float *vBackward, float *vPelvis) {
    V3 p0;
    V3 v0;
    V3 v1;
    V3 v2;
    V3 vBetweenFeets;
    m_pParticles->GetParticlePos(8, p0);
    m_pParticles->GetParticlePos(9, vPelvis);
    vsub(v0, vPelvis, p0);
    vadd(vPelvis, p0);
    vscalar(vPelvis, 0.5f);
    m_pParticles->GetParticlePos(14, p0);
    m_pParticles->GetParticlePos(15, vBetweenFeets);
    vadd(vBetweenFeets, p0);
    vscalar(vBetweenFeets, 0.5f);
    vsub(v1, vBetweenFeets, vPelvis);
    vcross(v2, v0, v1);
    vpul(vPelvis, vPelvis, vBetweenFeets, 0.1f);
    vsub(vBackward, vPelvis, vBetweenFeets);
    vBackward[1] = 0.0f;
    if (v2[1] < vBackward[1]) {
        vneg(vBackward);
    }
    float fPercentStanding = 1.0f;
    float fLength = vlen(vBackward);
    if (fLength > 20.0f) {
        if (fLength < 40.0f) {
            fPercentStanding -= (fLength - 20.0f) / 20.0f;
        } else {
            fPercentStanding = 0.0f;
        }
    }
    m_pLnkObj->GetLocalPoint(vPelvis);
    m_pLnkObj->GetLocalVect(vBackward);
    zmath::vset(v0, 0.0f, 0.0f, 1.0f);
    vpul(vBackward, vBackward, v0, fPercentStanding);
}

// 0x00247758: CRagdoll2::ComputeParticlePositions (480 bytes)
void CRagdoll2::ComputeParticlePositions(int m_lNumBones, const ZBone *bones) {
    ZBone JesusBones[256];
    if (m_nRHandIx != GetBoneIndex(RIGHT_HAND) || m_nLFootIx != GetBoneIndex(LEFT_FOOT)) {
        InitIndices();
    }
    memcpy(JesusBones, m_pJesusLocalBones, m_lNumBones * sizeof(ZBone));
    const SBoneDefinition *pBoneDefinition = g_pRenderDll->m_pPrimControl->GetBoneDefinitions(m_pLnkObj->PrimHandle());
    ZBone *pCurrentBone = JesusBones;
    for (uint32 a = 1; a != m_lNumBones; a++) {
        pBoneDefinition++;
        pCurrentBone++;
        const ZBone *PreUseMatsPtr = &JesusBones[pBoneDefinition->lPrevBoneNr];
        mmmul(pCurrentBone->_Mat, PreUseMatsPtr->_Mat);
        vmmul(pCurrentBone->_Pos, PreUseMatsPtr->_Mat);
        vadd(pCurrentBone->_Pos, PreUseMatsPtr->_Pos);
    }
    ComputeParticlePositionsSub(JesusBones, false);
    m_pParticles->ComputeDistances();
    ComputeParticlePositionsSub(bones, false);
    m_pParticles->InitOkX();
    m_pParticles->FindFaces();
    m_pParticles->ZeroOut(10);
    V3 vBackward;
    GetLocalPelvis(vBackward, m_vGroundToPelvis);
}

// 0x00247938: CRagdoll2::SetLinkMatPosByIx (200 bytes)
void CRagdoll2::SetLinkMatPosByIx(int32 lLinkNr, float *m0, float *p0, ZBone *pGlobalBones) const {
    const float *pConvBones = g_pRenderDll->m_pPrimControl->GetConvBones(m_pLnkObj->PrimHandle());
    ZBone *pUseMat = &pGlobalBones[lLinkNr];
    vcopy(pUseMat->_Pos, p0);
    mcpy(pUseMat->_Mat, &pConvBones[lLinkNr * 9]);
    mmmul(pUseMat->_Mat, m0);
    m_pLnkObj->GetLocalMatPos(pUseMat->_Mat, pUseMat->_Pos);
}

// 0x00247a00: CRagdoll2::LinkMats (260 bytes)
void CRagdoll2::LinkMats(int ix, ZBone *pGlobalBones) const {
    if (ix == -1) {
        return;
    }
    const SBoneDefinition *pBoneDefinition = g_pRenderDll->m_pPrimControl->GetBoneDefinitions(m_pLnkObj->PrimHandle());
    pBoneDefinition += ix;
    int lParent = pBoneDefinition->lPrevBoneNr;
    ZBone *pCurrentGlobalBones = &pGlobalBones[ix];
    if (lParent == -1) {
        return;
    }
    const ZBone *pJesusBone = &m_pJesusLocalBones[ix];
    ZBone *PreUseMatsPtr = &pGlobalBones[lParent];
    mmmul(pCurrentGlobalBones->_Mat, pJesusBone->_Mat, PreUseMatsPtr->_Mat);
    vmmul(pCurrentGlobalBones->_Pos, pJesusBone->_Pos, PreUseMatsPtr->_Mat);
    vadd(pCurrentGlobalBones->_Pos, PreUseMatsPtr->_Pos);
}

// 0x00247b04: CRagdoll2::CopyBone (116 bytes)
void CRagdoll2::CopyBone(int ix1, int ix2, ZBone *pGlobalBones) const {
    if (ix1 != -1 && ix2 != -1) {
        ZBone *destination = &pGlobalBones[ix1];
        const ZBone *source = &pGlobalBones[ix2];
        mcpy(destination->_Mat, source->_Mat);
        vcopy(destination->_Pos, source->_Pos);
    }
}

// 0x00247b78: CRagdoll2::HandleCalcMatsMsg (3744 bytes)
void CRagdoll2::HandleCalcMatsMsg(ZBone *pGlobalBones, bool doLocal, int m_lNumBones) {
    bool aBoneHandled[256];
    memset(aBoneHandled, 0, sizeof(aBoneHandled));
    Particle *pParticles = m_pParticles->GetParticles();
    V3 headpos;
    vcopy(headpos, pParticles[0].x);
    M33 m0;
    V3 bx;
    V3 by;
    V3 bz;
    V3 p1;
    V3 p2;
    vadd(p1, pParticles[5].x, pParticles[6].x);
    vscalar(p1, 0.5f);
    vadd(p2, pParticles[8].x, pParticles[9].x);
    vscalar(p2, 0.5f);
    vsub(bz, p1, p2);
    vnorm(bz);
    vsub(by, pParticles[8].x, pParticles[9].x);
    vnorm(by);
    vcross(bx, by, bz);
    vnorm(bx);
    vcross(by, bz, bx);
    M33 mPelvis;
    vcopy(&mPelvis[6], bx);
    vcopy(&mPelvis[3], by);
    vcopy(mPelvis, bz);
    SetLinkMatPosByIx(m_nPelvisIx, mPelvis, p2, pGlobalBones);
    aBoneHandled[m_nPelvisIx] = true;

    vsub(bz, pParticles[1].x, p1);
    vnorm(bz);
    vsub(by, pParticles[5].x, pParticles[6].x);
    vnorm(by);
    vcross(bx, by, bz);
    vnorm(bx);
    vcross(by, bz, bx);
    vcopy(&m0[6], bx);
    vcopy(&m0[3], by);
    vcopy(m0, bz);
    SetLinkMatPosByIx(m_nSpineIx, m0, p1, pGlobalBones);
    aBoneHandled[m_nSpineIx] = true;
    M33 mSpine;
    mcpy(mSpine, m0);

    g_pRenderDll->m_pPrimControl->GetConvBones(m_pLnkObj->PrimHandle());

    V3 vAxis;
    V3 vDirUpper;
    V3 vDirLower;
    V3 vTmp;
    V3 vCross;
    M33 mRot;
    M33 mLUpperArm;
    M33 mLLowerArm;
    M33 mRUpperArm;
    M33 mRLowerArm;
    float fCos;
    float fSin;
    float fArg;
    float fCos2;
    float fSin2;

    vsub(mLUpperArm, pParticles[7].x, pParticles[3].x);
    vnorm(mLUpperArm);
    vsub(vTmp, pParticles[11].x, pParticles[7].x);
    vnorm(vTmp);
    fCos2 = ZAbs(ZDot(mLUpperArm, vTmp));
    fSin2 = 1.0f - fCos2;
    vcross(vCross, mLUpperArm, vTmp);
    vscalar(&mLUpperArm[3], vCross, fSin2);
    vaddscalar(&mLUpperArm[3], mSpine, fCos2);
    vcross(&mLUpperArm[6], &mLUpperArm[3], mLUpperArm);
    vnorm(&mLUpperArm[6]);
    vcross(&mLUpperArm[3], mLUpperArm, &mLUpperArm[6]);
    SetLinkMatPosByIx(m_nLUpperArmIx, mLUpperArm, pParticles[3].x, pGlobalBones);
    aBoneHandled[m_nLUpperArmIx] = true;

    V3 c;
    M33 rot;
    float fast_sin;
    vsub(mLLowerArm, pParticles[11].x, pParticles[7].x);
    vnorm(mLLowerArm);
    vcross(c, mLLowerArm, mLUpperArm);
    fast_sin = vnorm(c);
    mrotaxis2(ZDot(mLLowerArm, mLUpperArm), fast_sin, c, rot);
    mmmul(mLLowerArm, mLUpperArm, rot);
    SetLinkMatPosByIx(m_nLLowerArmIx, mLLowerArm, pParticles[7].x, pGlobalBones);
    aBoneHandled[m_nLLowerArmIx] = true;

    vsub(mRUpperArm, pParticles[4].x, pParticles[2].x);
    vnorm(mRUpperArm);
    vsub(vTmp, pParticles[10].x, pParticles[4].x);
    vnorm(vTmp);
    fCos2 = ZAbs(ZDot(mRUpperArm, vTmp));
    fSin2 = 1.0f - fCos2;
    vcross(vCross, mRUpperArm, vTmp);
    vscalar(&mRUpperArm[3], vCross, fSin2);
    vaddscalar(&mRUpperArm[3], mSpine, -fCos2);
    vcross(&mRUpperArm[6], &mRUpperArm[3], mRUpperArm);
    vnorm(&mRUpperArm[6]);
    vcross(&mRUpperArm[3], mRUpperArm, &mRUpperArm[6]);
    SetLinkMatPosByIx(m_nRUpperArmIx, mRUpperArm, pParticles[2].x, pGlobalBones);
    aBoneHandled[m_nRUpperArmIx] = true;

    vsub(mRLowerArm, pParticles[10].x, pParticles[4].x);
    vnorm(mRLowerArm);
    vcross(c, mRLowerArm, mRUpperArm);
    fast_sin = vnorm(c);
    mrotaxis2(ZDot(mRLowerArm, mRUpperArm), fast_sin, c, rot);
    mmmul(mRLowerArm, mRUpperArm, rot);
    SetLinkMatPosByIx(m_nRLowerArmIx, mRLowerArm, pParticles[4].x, pGlobalBones);
    aBoneHandled[m_nRLowerArmIx] = true;

    M33 mLUpperLeg;
    M33 mLLowerLeg;
    vscalar(mPelvis, -1.0f);
    vscalar(&mPelvis[3], -1.0f);
    vcopy(vDirUpper, mPelvis);
    vnorm(vDirUpper);
    vsub(vDirLower, pParticles[13].x, pParticles[9].x);
    vnorm(vDirLower);
    vcross(vAxis, vDirUpper, vDirLower);
    vnorm(vAxis);
    fCos = ZDot(vDirUpper, vDirLower);
    fArg = 1.0f - fCos * fCos;
    fSin = fArg >= 0.0f ? ZSqrt(fArg) : 0.0f;
    mrotaxis2(fCos, fSin, vAxis, mRot);
    mmtmul(mLUpperLeg, mPelvis, mRot);
    vcopy(p1, pParticles[9].x);
    SetLinkMatPosByIx(m_nLThighIx, mLUpperLeg, p1, pGlobalBones);
    aBoneHandled[m_nLThighIx] = true;

    vsub(mLLowerLeg, pParticles[15].x, pParticles[13].x);
    vnorm(mLLowerLeg);
    fCos2 = ZDot(mLLowerLeg, mLUpperLeg);
    fCos2 *= fCos;
    fSin2 = 1.0f - fCos2;
    vscalar(&mLLowerLeg[6], &mLUpperLeg[6], fCos2);
    vaddscalar(&mLLowerLeg[6], mLUpperLeg, fSin2);
    vcross(&mLLowerLeg[3], mLLowerLeg, &mLLowerLeg[6]);
    vnorm(&mLLowerLeg[3]);
    vcross(&mLLowerLeg[6], &mLLowerLeg[3], mLLowerLeg);
    SetLinkMatPosByIx(m_nLCalfIx, mLLowerLeg, pParticles[13].x, pGlobalBones);
    aBoneHandled[m_nLCalfIx] = true;

    M33 mRUpperLeg;
    M33 mRLowerLeg;
    vcopy(vDirUpper, mPelvis);
    vnorm(vDirUpper);
    vsub(vDirLower, pParticles[12].x, pParticles[8].x);
    vnorm(vDirLower);
    vcross(vAxis, vDirUpper, vDirLower);
    vnorm(vAxis);
    fCos = ZDot(vDirUpper, vDirLower);
    fArg = 1.0f - fCos * fCos;
    fSin = fArg >= 0.0f ? ZSqrt(fArg) : 0.0f;
    mrotaxis2(fCos, fSin, vAxis, mRot);
    mmtmul(mRUpperLeg, mPelvis, mRot);
    vcopy(p1, pParticles[8].x);
    SetLinkMatPosByIx(m_nRThighIx, mRUpperLeg, p1, pGlobalBones);
    aBoneHandled[m_nRThighIx] = true;

    vsub(mRLowerLeg, pParticles[14].x, pParticles[12].x);
    vnorm(mRLowerLeg);
    fCos2 = ZDot(mRLowerLeg, mRUpperLeg);
    fCos2 *= fCos2;
    fSin2 = 1.0f - fCos2;
    vscalar(&mRLowerLeg[6], &mRUpperLeg[6], fCos2);
    vaddscalar(&mRLowerLeg[6], mRUpperLeg, fSin2);
    vcross(&mRLowerLeg[3], mRLowerLeg, &mRLowerLeg[6]);
    vnorm(&mRLowerLeg[3]);
    vcross(&mRLowerLeg[6], &mRLowerLeg[3], mRLowerLeg);
    SetLinkMatPosByIx(m_nRCalfIx, mRLowerLeg, pParticles[12].x, pGlobalBones);
    aBoneHandled[m_nRCalfIx] = true;

    if (m_nLForeTwistIx < m_lNumBones) {
        CopyBone(m_nLForeTwistIx, m_nLLowerArmIx, pGlobalBones);
        aBoneHandled[m_nLForeTwistIx] = true;
    }
    if (m_nRForeTwistIx < m_lNumBones) {
        CopyBone(m_nRForeTwistIx, m_nRLowerArmIx, pGlobalBones);
        aBoneHandled[m_nRForeTwistIx] = true;
    }

    if (doLocal) {
        int c;
        Animation::ZAngelBone *angel = m_pLnkObj->GetAnimationModel()->m_AngelPose;
        const SBoneDefinition *pBoneDefinition = g_pRenderDll->m_pPrimControl->GetBoneDefinitions(m_pLnkObj->PrimHandle());
        mreset(pGlobalBones[0]._Mat);
        vreset(pGlobalBones[0]._Pos);
        for (uint32 i = 1; i < (m_lNumBones < 31 ? m_lNumBones : 30); i++) {
            if (!aBoneHandled[i]) {
                LinkMats(i, pGlobalBones);
                aBoneHandled[i] = true;
            }
        }
        for (c = m_lNumBones - 1; c > 0; c--) {
            if (!aBoneHandled[c]) {
                v4copy(pGlobalBones[c]._Mat, angel[c].m_Quat);
            } else {
                int p = pBoneDefinition[c].lPrevBoneNr;
                M33 t;
                tmat(t, pGlobalBones[p]._Mat);
                mmmul(pGlobalBones[c]._Mat, t);
                mattoquat(pGlobalBones[c]._Mat, pGlobalBones[c]._Mat);
            }
            if (c >= 2) {
                vcopy(&pGlobalBones[c]._Mat[4], angel[c].m_Pos);
            } else {
                vcopy(&pGlobalBones[c]._Mat[4], pGlobalBones[c]._Pos);
            }
        }
    } else {
        for (uint32 i = 1; i < m_lNumBones; i++) {
            if (!aBoneHandled[i]) {
                LinkMats(i, pGlobalBones);
            }
        }
    }
}

// 0x00248a18: ZRagdollContainer::ZRagdollContainer (192 bytes)
OBM_FN ZRagdollContainer::ZRagdollContainer() {
    m_pRagdolls = new CRagdoll2[4];
    m_pDragRagdoll = new CRagdoll2(true);
    m_pUsed = new bool[4];
    for (int i = 0; i < 4; i++)
        m_pUsed[i] = false;
}

// 0x00248ad8: ZRagdollContainer::~ZRagdollContainer (140 bytes)
ZRagdollContainer::~ZRagdollContainer() {
    delete[] m_pRagdolls;
    if (m_pDragRagdoll)
        delete m_pDragRagdoll;
    delete m_pUsed;
}

// 0x00248b64: ZRagdollContainer::MaxNumberOfRagdolls (24 bytes)
OBM_FN int ZRagdollContainer::MaxNumberOfRagdolls() const {
    return g_lMaxRagdolls < 5 ? g_lMaxRagdolls : 4;
}

// 0x00248b7c: ZRagdollContainer::NumberOfAvailableRagdolls (96 bytes)
int ZRagdollContainer::NumberOfAvailableRagdolls() const {
    int count = 0;
    int max = MaxNumberOfRagdolls();
    for (int i = 0; i < max; i++) {
        if (!m_pUsed[i])
            count++;
    }
    return count;
}

// 0x00248bdc: ZRagdollContainer::GetRagdoll (148 bytes)
CRagdoll2 *ZRagdollContainer::GetRagdoll(bool bDrag) {
    if (bDrag) {
        if (DeactivateDragdoll())
            return m_pDragRagdoll;
        return 0;
    }
    int max = MaxNumberOfRagdolls();
    for (int i = 0; i < max; i++) {
        if (!m_pUsed[i]) {
            m_pUsed[i] = true;
            return &m_pRagdolls[i];
        }
    }
    return 0;
}

// 0x00248c70: ZRagdollContainer::DeactivateDragdoll (84 bytes)
bool ZRagdollContainer::DeactivateDragdoll() {
    if (!IsDragdollAvailable())
        return false;
    if (m_pDragRagdoll->IsActive()) {
        ZLNKOBJ *link = m_pDragRagdoll->GetLinkObj();
        link->m_pBoneModify->ForceRagdollDeactivation(link);
    }
    return true;
}

// 0x00248cc4: ZRagdollContainer::IsDragdollAvailable (36 bytes)
bool ZRagdollContainer::IsDragdollAvailable() const {
    return !m_pDragRagdoll->IsMoving();
}

// 0x00248ce8: ZRagdollContainer::DeactivateRagdoll (120 bytes)
OBM_FN void ZRagdollContainer::DeactivateRagdoll(CRagdoll2 *pRagdoll) {
    if (pRagdoll == m_pDragRagdoll) {
        pRagdoll->Deactivate();
        return;
    }
    int index = pRagdoll - m_pRagdolls;
    if (index >= 0 && index < MaxNumberOfRagdolls())
        m_pUsed[index] = false;
}

// 0x00248d60: ZRagdollContainer::GetNailGunValue (12 bytes)
float ZRagdollContainer::GetNailGunValue() const {
    return g_fNailGun;
}

// 0x00248d6c: ZRagdollContainer::GetForceMultValue (12 bytes)
float ZRagdollContainer::GetForceMultValue() const {
    return g_fForceMult;
}

// 0x00248d78: ZRagdollContainer::GetFlymoValue (12 bytes)
float ZRagdollContainer::GetFlymoValue() const {
    return g_fFlymo;
}

// 0x00248d84: ZRagdollContainer::GetTimeOutValue (12 bytes)
int ZRagdollContainer::GetTimeOutValue() const {
    return g_lTimeOut;
}

// 0x0045176c: ref_cast<ZLNKOBJ> (32 bytes)
template <> ZLNKOBJ *ref_cast<ZLNKOBJ>(REF ref) {
    return geom_cast<ZLNKOBJ>(ZGEOM::RefToPtr(ref));
}

// 0x0045178c: geom_cast<ZLNKOBJ> (88 bytes)
template <> ZLNKOBJ *geom_cast<ZLNKOBJ>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZLNKOBJ>(pObj)) {
        return static_cast<ZLNKOBJ *>(pObj);
    }
    return 0;
}

