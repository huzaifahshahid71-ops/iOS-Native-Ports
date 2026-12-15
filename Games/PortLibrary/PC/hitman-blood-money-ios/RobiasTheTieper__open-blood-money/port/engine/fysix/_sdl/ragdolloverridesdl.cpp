// The ragdolls' port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md):
// - above 30 frames a second, CRagdoll2::Move holds the simulation to steps of at
//   least 1/40 s with the PC version's frame guard, so ragdolls fall in real time
//   and their per-step counters do not run faster (docs/guide/frame-rate.md);
// - with the launcher's PC physics, ConstrainedParticleSystem::MoveRagdoll takes
//   the PC version's 4 sub-steps (3 while dragged) instead of 2
//   (docs/guide/enhancements.md);
// - the container holds RAGDOLL_LIMIT_MAX ragdolls and lends out as many at once
//   as the launcher's ragdoll limit allows (4 in the game).
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/fysix/ragdoll.h"
#include "engine/fysix/particle.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/fysix/fysix_collision.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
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
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/fysix/_sdl/physicsportsdl.h"

extern int g_lGravity;

// The PC version's frame guard (CRagdoll2::Move, PC 0x571d30) keeps a counter
// in a field the PS2 class does not have (+0x218 on the PC). The port keeps one
// per ragdoll here; the container makes up to RAGDOLL_LIMIT_MAX ragdolls and one
// dragdoll.
// Each scene makes its own container (ZRenderBaseDll::PushScene) and nothing
// removes the old ragdolls' entries, so a new ragdoll takes the entry used
// longest ago; the ragdolls in use touch theirs every frame. (The table used to
// give every ragdoll after the eighth address entry 0, reset to 0 on each call:
// two such ragdolls active at once took it from each other and the guard never
// skipped a frame.)
namespace {
struct SRagdollGuard {
    const CRagdoll2 *pRagdoll;
    uint32 lCounter;
    uint32 lLastUse;
};
// Room for every ragdoll of the largest limit and the dragdoll, and a few of
// the scenes before.
const int RAGDOLL_GUARDS = RAGDOLL_LIMIT_MAX + 8;
SRagdollGuard s_aGuards[RAGDOLL_GUARDS];
uint32 s_lGuardUses;

uint32 &GuardCounter(const CRagdoll2 *pRagdoll)
{
    SRagdollGuard *pOldest = &s_aGuards[0];
    s_lGuardUses++;
    for (int i = 0; i < RAGDOLL_GUARDS; i++) {
        if (s_aGuards[i].pRagdoll == pRagdoll) {
            s_aGuards[i].lLastUse = s_lGuardUses;
            return s_aGuards[i].lCounter;
        }
        if (s_aGuards[i].lLastUse < pOldest->lLastUse)
            pOldest = &s_aGuards[i];
    }
    pOldest->pRagdoll = pRagdoll;
    pOldest->lCounter = 0;
    pOldest->lLastUse = s_lGuardUses;
    return pOldest->lCounter;
}
} // namespace

// Port copy of ZRagdollContainer::ZRagdollContainer (src/engine/fysix/ragdoll.cpp, 0x00248a18).
// Port: RAGDOLL_LIMIT_MAX ragdolls rather than 4, so the limit can change at any
// time; MaxNumberOfRagdolls says how many are lent out.
ZRagdollContainer::ZRagdollContainer()
{
    m_pRagdolls = new CRagdoll2[RAGDOLL_LIMIT_MAX];
    m_pDragRagdoll = new CRagdoll2(true);
    m_pUsed = new bool[RAGDOLL_LIMIT_MAX];
    for (int i = 0; i < RAGDOLL_LIMIT_MAX; i++)
        m_pUsed[i] = false;
}

// Port copy of ZRagdollContainer::MaxNumberOfRagdolls (src/engine/fysix/ragdoll.cpp, 0x00248b64).
// Port: the launcher's ragdoll limit (4, as the game, by default).
int ZRagdollContainer::MaxNumberOfRagdolls() const
{
    return SDL_clamp(Settings().lRagdollLimit, static_cast<int>(RAGDOLL_LIMIT_ORIGINAL), static_cast<int>(RAGDOLL_LIMIT_MAX));
}

// Port copy of ZRagdollContainer::DeactivateRagdoll (src/engine/fysix/ragdoll.cpp, 0x00248ce8).
// Port: frees any of the container's ragdolls, not only those below the current
// limit, so one lent out before the limit was lowered comes back.
void ZRagdollContainer::DeactivateRagdoll(CRagdoll2 *pRagdoll)
{
    if (pRagdoll == m_pDragRagdoll) {
        pRagdoll->Deactivate();
        return;
    }
    int index = pRagdoll - m_pRagdolls;
    if (index >= 0 && index < RAGDOLL_LIMIT_MAX)
        m_pUsed[index] = false;
}

// Port copy of CRagdoll2::Activate (src/engine/fysix/ragdoll.cpp, 0x00244be8).
void CRagdoll2::Activate(const ZBone *bones, bool bFromAnim)
{
    if (Settings().bPcPhysics) {
        // Port: PC CRagdoll2::Activate (PC 0x571c50) always runs ZeroOut,
        // FindFaces, InitOkX and GetLocalPelvis, and when !bFromAnim resolves
        // initial collisions and zeroes particle velocities (PC 0x56bd30).
        if (bFromAnim)
            ComputeParticlePositionsSub(bones, true);
        m_pParticles->ZeroOut(5);
        m_pParticles->FindFaces();
        if (!bFromAnim) {
            m_pParticles->HandleCollision(m_ColiInfo);
            Particle *pParticles = m_pParticles->GetParticles();
            for (int32 i = 0; i < 16; i++) {
                vzero(pParticles[i].v);
                vcopy(pParticles[i].oldx, pParticles[i].x);
            }
        }
        m_pParticles->InitOkX();
        V3 vBackward;
        GetLocalPelvis(vBackward, m_vGroundToPelvis);
    } else if (bFromAnim) {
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
    // Port: the PC version zeroes its frame guard's counter here (PC 0x571c50).
    GuardCounter(this) = 0;
    PhysicsTraceCount(PHYSICS_TRACE_RAGDOLL_ACTIVATE);
}

// Port copy of CRagdoll2::Move (src/engine/fysix/ragdoll.cpp, 0x00245048).
bool CRagdoll2::Move(float *mGroundOffset, float *vGroundOffset, float fTimeStep)
{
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

    // Port: the PS2 clamps the step to [0.01, 0.1] and simulates every frame. At
    // 144 frames a second a frame is 0.007 s, so the clamp made ragdolls fall 1.44
    // times too fast (2.4 times at 240), and the counters below (the timeout, the
    // no-move count that puts a ragdoll to rest after 251 steps) ran once a frame.
    // Above 30 frames a second the port uses the PC version's guard (PC 0x571d30):
    // a step is at least 0.025 s, and a counter adds 100 * (0.025 / dt - 1) each
    // simulated frame and skips a frame for every 100, so the ragdoll moves in real
    // time at up to 40 steps a second. Like the PC, a ragdoll with fixed particles
    // (dragged or nailed) simulates every frame, and so does one in slow motion;
    // there the PC keeps the PS2's 0.01 s floor, which at 144 frames a second ran
    // them 1.44 times too fast, so the port takes the PS2's floor per 1/30 s
    // instead, and steps their counters once per 1/30 s.
    bool bEveryFrame = true;
    if (!PS2FrameRate()) {
        uint32 &lCounter = GuardCounter(this);
        if (lCounter > 99) {
            lCounter -= 100;
            PhysicsTraceCount(PHYSICS_TRACE_RAGDOLL_SKIP);
            CalcGroundOffset(mGroundOffset, vGroundOffset);
            return true;
        }
        if (fTimeStep > 0.0f && 0.025f / fTimeStep - 1.0f > 0.0f)
            lCounter += static_cast<uint32>((0.025f / fTimeStep - 1.0f) * 100.0f);
        float fMinStep = 0.025f;
        if (m_nFixedPars != 0 || g_pSysInterface->Get_TimeMultiplier() < 1.0f) {
            lCounter = 0;
            fMinStep = 0.01f * PS2FrameFraction();
        } else {
            bEveryFrame = false;
        }
        if (fTimeStep > 0.1f)
            fTimeStep = 0.1f;
        if (fTimeStep < fMinStep)
            fTimeStep = fMinStep;
    } else {
        if (fTimeStep > 0.1f) {
            fTimeStep = 0.1f;
        }
        if (fTimeStep < 0.01f) {
            fTimeStep = 0.01f;
        }
    }
    float fDeltaTimeStep = flymo * fTimeStep;
    uint16 nSteps = 1;
    float fSpeed;
    const REF rLastWaterBox = m_ColiInfo.rWaterBox;
    bool bDragged = false;
    const unsigned long long lTraceStart = PhysicsTraceBegin();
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
    PhysicsTraceEnd(PHYSICS_TRACE_RAGDOLL, lTraceStart);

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
    // Port: a ragdoll that simulates every frame above 30 frames a second steps
    // its rest counters once per 1/30 s, as the PS2 steps them once a frame.
    if ((m_ColiInfo.bCollision || m_ColiInfo.bInWater) && (!bEveryFrame || PS2FrameTick())) {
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
        PhysicsTraceCount(PHYSICS_TRACE_RAGDOLL_REST);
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

// Port copy of ConstrainedParticleSystem::MoveRagdoll (src/engine/fysix/particle.cpp, 0x00243df0).
float ConstrainedParticleSystem::MoveRagdoll(SRagdollCollisionInfo &rColiInfo, float fTimeStep, bool bDragged)
{
    // Port: with PC physics, the PC version's 4 sub-steps, 3 while dragged
    // (PC 0x56f120: iSubSteps = 4 - (bDragged != 0)).
    int iSubSteps = Settings().bPcPhysics ? 4 - (bDragged ? 1 : 0) : 2;
    m_fPrevTimeStep = fTimeStep;
    {
        Particle *pCur = m_pParticles;
        for (int i = 0; i < m_iNumParticles; i++) {
            vaddscalar(pCur->oldx, pCur->x, pCur->v, fTimeStep * (-1.0f / iSubSteps) * 50.0f);
            pCur++;
        }
    }

    float coeff = powf(1.0f - m_fDamping, fTimeStep * 50.0f / iSubSteps);
    // Port: the PC version's form, 2 dt^2 / n^2 (PC 0x56f120,
    // ((dt * dt + dt * dt) / n) / n). The PS2 build folds its constant 2 sub-steps
    // into dt * dt * 2 / 4, which the game source writes as dt * dt * n / (n * n);
    // for 2 sub-steps both are the same number, but only the PC form keeps the
    // gravity per second the same for other counts.
    const float factoracc = (fTimeStep * fTimeStep + fTimeStep * fTimeStep) / iSubSteps / iSubSteps;
    const float factorvel = fTimeStep / iSubSteps;
    const float fGravity = g_lGravity * factoracc * 0.666667f;

    for (int a = 0; a < iSubSteps; a++) {
        Particle *pCur;
        int i;
        ZeroOut(3);
        if (!m_bInWater) {
            pCur = m_pParticles;
            for (i = 0; i < m_iNumParticles; i++) {
                V3 diff;
                vsub(diff, pCur->x, pCur->oldx);
                vcopy(pCur->oldx, pCur->x);
                if (pCur->mass < 10000.0f) {
                    vaddscalar(pCur->x, diff, coeff);
                    pCur->x[1] -= fGravity;
                }
                pCur++;
            }
        } else {
            m_bReallyInWater = false;
            Particle *pCur = m_pParticles;
            V3 diff;
            V3 remember;
            for (int i = 0; i < m_iNumParticles; i++) {
                vcopy(remember, pCur->x);
                if (pCur->mass < 10000.0f) {
                    bool bParticleInWater = false;
                    float fGrace = 25.0f;
                    const ZWaterBox *pBox = 0;
                    V3 vPosBox;
                    V3 vSizeBox;
                    V3 vMinBox;
                    V3 vMaxBox;
                    if (m_pWaterBoxManager) {
                        const uint32 tot = m_pWaterBoxManager->Count();
                        for (uint32 n = 0; n < tot; n++) {
                            pBox = (*m_pWaterBoxManager)[n];
                            pBox->GetCen(vPosBox);
                            pBox->GetRootPoint(vPosBox);
                            pBox->GetSize(vSizeBox);
                            vsub(vMinBox, vPosBox, vSizeBox);
                            vadd(vMaxBox, vPosBox, vSizeBox);
                            vMaxBox[1] -= fast_sin(g_pSysInterface->FrameTime + (pCur->x[0] + pCur->x[2]) * 0.02f) * 7.0f + 3.0f;
                            if (vMinBox[0] <= pCur->x[0] && pCur->x[0] <= vMaxBox[0] && vMinBox[1] <= pCur->x[1] && pCur->x[1] <= vMaxBox[1] + fGrace && vMinBox[2] <= pCur->x[2] && pCur->x[2] <= vMaxBox[2]) {
                                bParticleInWater = true;
                                m_bReallyInWater = true;
                                rColiInfo.bInWater = true;
                                rColiInfo.rWaterBox = pBox->GetRef();
                                break;
                            }
                        }
                    }
                    if (!bParticleInWater || !pBox) {
                        vsub(diff, pCur->x, pCur->oldx);
                        vscalar(pCur->v, diff, coeff);
                        if (pCur->mass < 10000.0f) {
                            vadd(pCur->x, pCur->v);
                            pCur->x[1] -= fGravity;
                        }
                    } else {
                        vsub(diff, pCur->x, pCur->oldx);
                        vscalar(pCur->v, diff, 0.9f);
                        if (pCur->mass < 10000.0f) {
                            vadd(pCur->x, pCur->v);
                            float fRatio = (pCur->x[1] - vMaxBox[1]) / fGrace;
                            if (fRatio < -0.5f)
                                fRatio = -0.5f;
                            if (fRatio > 1.0f)
                                fRatio = 1.0f;
                            bool useCurrent = false;
                            if (fRatio <= 0.0f) {
                                V3 current;
                                vcopy(current, pBox->m_vCurrent);
                                if (vlen2(current) > 0.0f) {
                                    useCurrent = true;
                                    pBox->GetRootVect(current);
                                    vaddscalar(pCur->x, current, factorvel);
                                }
                            }
                            if (!useCurrent)
                                pCur->x[1] -= fRatio * fGravity;
                        }
                    }
                }
                vcopy(pCur->oldx, remember);
                pCur++;
            }
        }
        pCur = m_pParticles;
        for (i = 0; i < m_iNumParticles; i++) {
            vsub(pCur->v, pCur->x, pCur->oldx);
            pCur++;
        }
        FindFaces();
        HandleCollision(rColiInfo);
        pCur = m_pParticles;
        for (i = 0; i < m_iNumParticles; i++) {
            vsub(pCur->oldx, pCur->x, pCur->v);
            vcopy(pCur->ok_x, pCur->x);
            pCur++;
        }
    }

    V3 vSum;
    vzero(vSum);
    Particle *pCur = m_pParticles;
    for (int i = 0; i < m_iNumParticles; i++) {
        vsub(pCur->v, pCur->x, pCur->oldx);
        vscalar(pCur->v, iSubSteps / (fTimeStep * 50.0f));
        vadd(vSum, pCur->v);
        pCur++;
    }
    return vlen(vSum) / fTimeStep;
}
