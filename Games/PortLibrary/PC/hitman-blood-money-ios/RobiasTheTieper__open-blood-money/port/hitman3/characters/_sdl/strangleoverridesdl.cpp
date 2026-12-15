// 47's fibre wire's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): SIMPLIFY STRANGLE
// picks and checks the wire's target as Reprisal does (below).
#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/_sdl/frontenemysdl.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/zmath.h"
#include "engine/globals/globals.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "openblood/crt.h"
#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"
#include "hitman3/hitman3/_sdl/reprisalrulessdl.h"

// SIMPLIFY STRANGLE (openblood.reprisal_weapons simple_wire), Reprisal's
// AutoCrouchWhenTighteningFiberWire: Disabled (0) and Classic (1) take the
// game's front enemy, Enhanced (2) the person in a wider box nearest the way
// the camera looks; in every mode the target must lie within the facing angle
// of the camera's heading rather than of 47's (0x168ce4c, 0x168b41c).
//
// Reprisal's preferences, at their registered defaults:
// SkipOdevStrangleChecks: skip the level's veto and both angle tests.
static const bool SKIP_ODEV_STRANGLE_CHECKS = false;
// StrangleMaxDistance, StrangleBackwardsOffset and StrangleBoxWidth: Enhanced's
// box, 140 to each side, 60 up and down and 40 + 140 along 47's facing, its
// centre 30 ahead (the game's box is 30 by 80, its centre 70 ahead).
static const float STRANGLE_MAX_DISTANCE = 40.0f;
static const float STRANGLE_BACKWARDS_OFFSET = 140.0f;
static const float STRANGLE_BOX_WIDTH = 140.0f;
static const float STRANGLE_RANGE[3] = { STRANGLE_BOX_WIDTH, 60.0f, STRANGLE_MAX_DISTANCE + STRANGLE_BACKWARDS_OFFSET };
static const float STRANGLE_OFFSET[3] = { 0.0f, 0.0f, STRANGLE_BACKWARDS_OFFSET + 10.0f - (STRANGLE_MAX_DISTANCE + STRANGLE_BACKWARDS_OFFSET) };
// StrangleMaxFacingDelta and StrangleSectorAngle: in Enhanced, the target
// within 90 degrees of the camera's heading and 47 within the target's rear
// 120 degrees. Disabled and Classic keep the game's 45 and 120.
static const float STRANGLE_MAX_FACING_DELTA = 90.0f;
static const float STRANGLE_SECTOR_ANGLE = 120.0f;
static const float STRANGLE_CLASSIC_FACING = 45.0f;
static const float STRANGLE_CLASSIC_SECTOR = 120.0f;

// Whether the wire may take the target in SIMPLIFY STRANGLE's lMode, and how
// far (in degrees) it lies from the camera's heading (Reprisal's 0x168ce4c,
// which replaces ZHitmanActionStrangulate::TargetInFront).
static bool StrangleTargetInFront(ZHitman3 *pHitman, ZHM3Actor *pTarget, int32 lMode, float *pfFacing)
{
    if (!pTarget)
        return false;
    if (SKIP_ODEV_STRANGLE_CHECKS)
        return true;
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl && !pLevelControl->OnHitmanMayStrangulateTarget(pTarget))
        return false;
    const float fMaxFacing = lMode == 2 ? STRANGLE_MAX_FACING_DELTA : STRANGLE_CLASSIC_FACING;
    const float fSector = lMode == 2 ? STRANGLE_SECTOR_ANGLE : STRANGLE_CLASSIC_SECTOR;
    if (!ReprisalInRearSector(pTarget->GetAngleToObject(pHitman->GetRef()), fSector))
        return false;
    V3 vHitman;
    V3 vTarget;
    M33 m0;
    pHitman->GetRootTM(m0, vHitman);
    pTarget->GetRootTM(m0, vTarget);
    vsub(vTarget, vHitman);
    // The camera's heading: the first row of the main camera's own matrix,
    // which is its local Z axis (vmmul takes row 0 for Z), the way it looks
    // (ZHitman3::IsItemActionInFront in first person), flattened.
    M33 mCamera;
    zmath::vset(mCamera, 0.0f, 0.0f, 0.0f);
    ZHM3CameraClass *pCamera = GetHM3GameData()->GetMainCamera();
    if (pCamera)
        pCamera->GetMat(mCamera);
    const float fFacing = ReprisalFacingAngle(vTarget[0], vTarget[2], mCamera[0], mCamera[2]);
    if (pfFacing)
        *pfFacing = fFacing;
    return ZAbs(fFacing) <= fMaxFacing;
}

struct SStrangleTarget {
    ZHitman3 *pHitman;
    ZHM3Actor *pBest;
    float fBest;
};

static void StrangleTargetVisit(ZActor *pEnemy, const float *, const float *, void *pContext)
{
    SStrangleTarget *pTarget = static_cast<SStrangleTarget *>(pContext);
    if (!IsGeomType<ZHM3Actor>(pEnemy))
        return;
    float fFacing = 0.0f;
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pEnemy);
    if (!StrangleTargetInFront(pTarget->pHitman, pActor, 2, &fFacing) || fFacing >= pTarget->fBest)
        return;
    pTarget->pBest = pActor;
    pTarget->fBest = fFacing;
}

// The person Enhanced takes (Reprisal's 0x168b41c), as ZPlayer::GetNearestEnemy
// finds the game's front enemy (seen head to head) but in the wider box,
// choosing the one nearest the camera's heading.
static ZHM3Actor *StrangleEnhancedTarget(ZHitman3 *pHitman)
{
    SStrangleTarget Target;
    Target.pHitman = pHitman;
    Target.pBest = 0;
    Target.fBest = 360.0f;
    PortVisitFrontEnemies(pHitman, STRANGLE_OFFSET, STRANGLE_RANGE, StrangleTargetVisit, &Target);
    return Target.pBest;
}

// Port copy of 0x0033a2f4: ZHitmanActionStrangulate::Update (1612 bytes) (src/hitman3/characters/zhitman3actions.cpp)
bool ZHitmanActionStrangulate::Update()
{
    m_pHitman->m_bTighteningFiberWire = false;
    if (m_eState == eTighten) {
        m_pHitman->m_bTighteningFiberWire = true;
        if (m_pHitman->IsOnMovementGuide()) {
            m_eState = eMiss;
            return false;
        }
        if (m_pHitman->IsFiringWeapon()) {
            Header *pAnim = m_pAnimStrangulateTighten;
            if (m_pAnimStrangulateTightenCrouch && m_pHitman->IsCrouchingMode(true)) {
                pAnim = m_pAnimStrangulateTightenCrouch;
            }
            float fTimePrc = static_cast<float>(g_pSysInterface->FrameTime - m_ttTightenStart) / (m_iNumberFrames / 25.0f);
            fTimePrc = fTimePrc < 1.0f ? fTimePrc : 1.0f;
            m_pHitman->SetBoneFrameBlend(pAnim, fTimePrc, m_pAnimStrangulateTighten->m_BlendFrames * 0.04f, false, ANIMCON_Priority2);
            if (fTimePrc > 0.5f) {
                m_pHitman->m_ActionState.m_bStrangulating = true;
                m_pHitman->SetCurrentVictim(m_pTarget);
            }
            return true;
        } else {
            m_pHitman->UpdateLastAttackTime();
            // Port: SIMPLIFY STRANGLE chooses and checks its target as Reprisal
            // does: Enhanced in its own box, Disabled and Classic the game's front
            // enemy, all three against the camera's heading.
            const int32 lStrangleMode = ReprisalStrangleMode();
            // REPRISAL HANDLING widens only the close-combat box, as in Reprisal; the
            // wire keeps the game's.
            const REF rFront = ReprisalHandling() ? PortNearestFrontEnemyGameBox(m_pHitman) : m_pHitman->m_rNearestFrontEnemy;
            m_pTarget = lStrangleMode == 2 ? StrangleEnhancedTarget(m_pHitman) : static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rFront));
            m_ttAttackStart = g_pSysInterface->FrameTime;
            bool bOkFromCallback = true;
            if (GetHM3GameData()->GetLevelControl()) {
                bOkFromCallback = GetHM3GameData()->GetLevelControl()->CanHitmanFiberWireTarget(m_pTarget);
            }
            if (m_pTarget && (lStrangleMode >= 0 ? StrangleTargetInFront(m_pHitman, m_pTarget, lStrangleMode, 0) : TargetInFront()) && m_pTarget->m_eActorSpecies == eHuman && !m_pTarget->IsSleeping() && !m_pTarget->GetNearDeath() && !m_pTarget->IsUnconscious() && bOkFromCallback) {
                bool bOnStairs = m_pHitman->IsOnStairs() || (IsGeomType<ZHM3Actor>(m_pTarget) && m_pTarget->IsOnStairs());
                bool bGeometryInFront = m_pHitman->CheckGeometryInFront(false);
                bGeometryInFront |= m_pHitman->CheckGeometryInFront(true);
                bool bTargetInChair = m_pTarget->IsSittingDown();
                m_pTarget->SetLeaveBloodTrail(false);
                if (bTargetInChair) {
                    m_eState = eChairStrangle;
                    ZHM3MovementKillTargetAnimLineup::EKillType eStrangleType;
                    Header *pAnim;
                    Header *pAnimTarget = 0;
                    V3 p0;
                    vreset(p0);
                    if (m_pTarget->m_eBodyPosition == ZHM3Actor::eSittingDownBar) {
                        m_eState = eSafeStrangle;
                        eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickRagdoll;
                        pAnim = m_pHitman->m_pAnimStrangleQuick;
                    } else {
                        eStrangleType = ZHM3MovementKillTargetAnimLineup::eChair;
                        pAnim = m_pHitman->m_pAnimGarrot_Chair;
                        zmath::vset(p0, 0.0f, 0.0f, -85.0f);
                        pAnimTarget = m_pTarget->GetAnimDieStrangleChair();
                    }
                    ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
                    pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                    REF rWeaponTemplate = m_pWeaponTemplate->GetRef();
                    if (eStrangleType == ZHM3MovementKillTargetAnimLineup::eChair) {
                        pStrangulateMovement->SetAlignPos(p0);
                    }
                    pStrangulateMovement->SetKillTarget(true);
                    pStrangulateMovement->ActivateMovement(pAnim, m_pTarget, rWeaponTemplate, pAnimTarget, eStrangleType);
                    m_pHitman->m_ActionState.m_bStrangulating = true;
                    m_pHitman->SetCurrentVictim(m_pTarget);
                    return false;
                } else if (bOnStairs || bGeometryInFront) {
                    m_eState = eSafeStrangle;
                    ZHM3MovementKillTargetAnimLineup::EKillType eStrangleType;
                    Header *pAnim;
                    if (UseHighStrangle()) {
                        eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickHigh;
                        pAnim = m_pHitman->m_pAnimStrangleQuickHigh;
                    } else {
                        eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickRagdoll;
                        pAnim = m_pHitman->m_pAnimStrangleQuick;
                    }
                    V3 p0;
                    zmath::vset(p0, 0.0f, 0.0f, -40.0f);
                    ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
                    REF rWeaponTemplate = m_pWeaponTemplate->GetRef();
                    pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                    pStrangulateMovement->SetAlignPos(p0);
                    pStrangulateMovement->SetKillTarget(true);
                    pStrangulateMovement->ActivateMovement(pAnim, m_pTarget, rWeaponTemplate, static_cast<Header *>(0), eStrangleType);
                    m_pHitman->m_ActionState.m_bStrangulating = true;
                    m_pHitman->SetCurrentVictim(m_pTarget);
                    return false;
                } else {
                    m_pAnimStrangulate = m_pHitman->GetAnimStrangle(&m_szAnimStrangleVictim, m_pTarget);
                    m_eState = eStrangulate;
                    V3 p0;
                    zmath::vset(p0, 0.0f, 0.0f, -50.0f);
                    ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
                    REF rWeaponTemplate = m_pWeaponTemplate->GetRef();
                    pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                    pStrangulateMovement->SetAlignPos(p0);
                    if (pStrangulateMovement->ActivateMovement(m_pAnimStrangulate, m_pTarget, rWeaponTemplate, m_szAnimStrangleVictim,
                            ZHM3MovementKillTargetAnimLineup::eNormal)) {
                        m_pHitman->m_ActionState.m_bStrangulating = true;
                        m_pHitman->SetCurrentVictim(m_pTarget);
                        return false;
                    } else {
                        m_eState = eSafeStrangle;
                        ZHM3MovementKillTargetAnimLineup::EKillType eStrangleType;
                        Header *pAnim;
                        if (UseHighStrangle()) {
                            eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickHigh;
                            pAnim = m_pHitman->m_pAnimStrangleQuickHigh;
                        } else {
                            eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickRagdoll;
                            pAnim = m_pHitman->m_pAnimStrangleQuick;
                        }
                        V3 p0;
                        zmath::vset(p0, 0.0f, 0.0f, -40.0f);
                        pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                        pStrangulateMovement->SetAlignPos(p0);
                        pStrangulateMovement->SetKillTarget(true);
                        pStrangulateMovement->ActivateMovement(pAnim, m_pTarget, rWeaponTemplate, static_cast<Header *>(0), eStrangleType);
                        m_pHitman->m_ActionState.m_bStrangulating = true;
                        m_pHitman->SetCurrentVictim(m_pTarget);
                        return false;
                    }
                }
            } else {
                m_eState = eMiss;
                m_iNumberFrames = m_pAnimStrangulateMiss->m_Frames - 1;
            }
        }
    }
    return m_eState != eMiss;
}
