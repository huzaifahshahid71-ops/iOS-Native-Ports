#include "hitman3/characters/zhitman3movement.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/animation/animation.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/damagetype.h"
#include "hitman3/gui/osd.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "hitman3/interfaces/hm3actor.si.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/boids/clients/human.h"
#include "hitman3/gui/gui.h"
#include "common/basic/zvector2.h"
#include "engine/system/sqrt.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/geomsextend/zlnkwhandsactions.h"
#include "openblood/replaceable.h"

ZHM3HitmanMovementGuide *ZHM3MovementGuideTools::m_pActiveGuide = 0;
ZHM3HitmanMovementGuide *ZHM3MovementGuideTools::m_pPreviousGuide = 0;

int g_lHitmanDisableRunStart = 1;
float g_HumanShieldAS = 1.0f;
float g_HeroBank = 7.0f;
float g_HeroLookAtSpeed = 4.0f;

enum MotionStatusMask {
    STATUS_MASK_StandTurn = PLAYER_STATUS_TurnLeft | PLAYER_STATUS_TurnRight | PLAYER_STATUS_Turning,
    STATUS_MASK_TurnAround = PLAYER_STATUS_TurnAround | PLAYER_STATUS_Turning
};

static const float GROUND_COLI_START_HEIGHT = 50.0f;
static const float GROUND_COLI_LENGTH = -100.0f;
static const float LEAN_TO_FALL_MIN_HEIGHT = 70.0f;
static const float WINDOW_FRAME_CHECK_HEIGHT = 30.0f;
static const float WINDOW_FRAME_CHECK_MARGIN = 15.0f;
static const float PRIEST_BEHIND_MAX = -60.0f;
static const float PRIEST_BEHIND_MIN = -150.0f;
static const float PRIEST_SIDE_MIN = 70.0f;
static const float PRIEST_SIDE_MAX = 120.0f;
static const float PRIEST_FACING_MIN = 0.8f;
static const float MOUNT_ABOVE_MAX_HEIGHT_DIFF = 30.0f;
static const float MOUNT_FROM_WALL_BELOW_DEPTH = 50.0f;
static const float MOUNT_FROM_WALL_BELOW_HEIGHT = 185.0f;
static const float CAMERA_COLI_MARGIN = 10.0f;
static const float HUMAN_SHIELD_CAMERA_DIST = 100.0f;
static const float HUMAN_SHIELD_MOVE_POOL_WEIGHT = 2.0f;
static const float DEFAULT_MOVE_POOL_WEIGHT = 1.0f;

static inline void SetHumanShieldAimMode(ZHM3WeaponsControl &weaponsControl, bool bActive) {
    weaponsControl.m_bHumanShieldAimModeActive = bActive;
}

static inline void FillVector(V3 &vector, float value) {
    vector[0] = vector[1] = vector[2] = value;
}

static inline void ClampToBound(float &fValue, float fBound) {
    if (ZAbs(fValue) > fBound) {
        fValue = fValue < 0.0f ? -fBound : fBound;
    }
}

static inline SysInput::ZDevice *ActiveController() {
    return SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController);
}

enum OnTableLevel {
    LEVEL_Unknown = -1,
    LEVEL_Other = 0
};

static const float TWO_PI = 6.2831845f;
static const float FRAME_EPSILON = 0.0001220703125f;

static inline void StartGuideHaptic() {
    ActiveController()->StartHaptic(HE_BUMP_SMALL, 0.0f, 1.0f, false);
}

// 0x0034d068: ZAnimMoveBlend::InitAnims (12 bytes)
void ZAnimMoveBlend::InitAnims(ZAnimVariationDefs *pAnimSlow, ZAnimVariationDefs *pAnimFast) {
    m_pAnimDefs[0] = pAnimSlow;
    m_pAnimDefs[1] = pAnimFast;
}

// 0x0034d074: ZAnimMoveBlend::GetSpeed (32 bytes)
float ZAnimMoveBlend::GetSpeed(float fPrc) {
    float fSlowSpeed = m_pAnimDefs[0]->m_fSpeed;
    float fFastSpeed = m_pAnimDefs[1]->m_fSpeed;
    return (fFastSpeed - fSlowSpeed) * fPrc + fSlowSpeed;
}

// 0x0034d094: ZAnimMoveBlend::CalcAnims (24 bytes)
void ZAnimMoveBlend::CalcAnims(Animation::Header **pAnim, float fPrc, int32 iIdx) {
    *pAnim = m_pAnimDefs[iIdx]->m_pLastAnimHeader;
}

// 0x0034d0b4: ZAnimMoveBlend::GetCycleDirFromAnim (44 bytes)
void ZAnimMoveBlend::GetCycleDirFromAnim(V3 &v0, int32 iIdx) {
    const float *vCycleDir = m_pAnimDefs[iIdx]->m_vCycleDir;
    float x = vCycleDir[0];
    float y = vCycleDir[1];
    float z = vCycleDir[2];
    v0[0] = x;
    v0[1] = y;
    v0[2] = z;
}

// 0x0034d0e4: ZMoveBlendTypeList::ZMoveBlendTypeList (28 bytes)
ZMoveBlendTypeList::ZMoveBlendTypeList() {
    memset(m_pList, 0, sizeof(m_pList));
}

// 0x0034d100: ZMoveBlendTypeList::Add (16 bytes)
void ZMoveBlendTypeList::Add(ZAnimMoveBlend *pMovement, EMoveType eType) {
    m_pList[eType] = pMovement;
}

// 0x0034d110: ZMoveBlendTypeList::GetMove (96 bytes)
ZAnimMoveBlend *ZMoveBlendTypeList::GetMove() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman->IsDraggingBody()) {
        return m_pList[eDrag];
    }
    if (pHitman->IsCrouchSneakingMode(true)) {
        return m_pList[eSneak];
    }
    return m_pList[eNormal];
}

// 0x0034d170: ZHM3AnimationSoundEventTrigger::ZHM3AnimationSoundEventTrigger (8 bytes)
ZHM3AnimationSoundEventTrigger::ZHM3AnimationSoundEventTrigger() {
    m_SoundEvents.m_lNrEntries = 0;
}

// 0x0034d178: ZHM3AnimationSoundEventTrigger::AddSoundEvent (252 bytes)
void ZHM3AnimationSoundEventTrigger::AddSoundEvent(float fFramePrc, ZLNKWHANDS *pCharacter, uint32 eAudioType, uint32 eAudioEvent) {
    if (m_SoundEvents.Count() < 5) {
        SSoundEvent Event;
        Event.m_eAudioType = eAudioType;
        Event.m_eAudioEvent = eAudioEvent;
        Event.m_pCharacter = pCharacter;
        m_SoundEvents.Add(Event, fFramePrc);
    }
}

// 0x0034d274: ZHM3AnimationSoundEventTrigger::Update (144 bytes)
void ZHM3AnimationSoundEventTrigger::Update(float fAnimPrc) {
    if (!m_SoundEvents.Count())
        return;
    if (fAnimPrc < m_SoundEvents.GetSortValue(m_SoundEvents.Count() - 1))
        return;
    SSoundEvent Event = m_SoundEvents.Pop();
    TriggerSoundEvent(&Event);
}

// 0x0034d304: ZHM3AnimationSoundEventTrigger::TriggerSoundEvent (48 bytes)
void ZHM3AnimationSoundEventTrigger::TriggerSoundEvent(SSoundEvent *pEvent) {
    pEvent->m_pCharacter->PlaySpeech(pEvent->m_eAudioType, pEvent->m_eAudioEvent, true);
}

// 0x0034d334: ZChangeDimensionHelper::ZChangeDimensionHelper (12 bytes)
ZChangeDimensionHelper::ZChangeDimensionHelper() {
    m_eLastValidSphereDimensionStatus = eStand;
    m_bForcedSphereDimension = false;
}

// 0x0034d344: ZChangeDimensionHelper::ChangeDimensions (592 bytes)
bool ZChangeDimensionHelper::ChangeDimensions(ZHitman3 *pHitman, ZCollisionBox *pCollissionBox, float *vNewPosition, float *vNewDimensions, const float *vPosition, const float *vDimensions) const {
    m_bForcedSphereDimension = false;
    zmath::vset(vNewDimensions, 40.0f, 100.0f, 40.0f);
    if (pHitman->IsCrouchingMode(false))
        vNewDimensions[1] = 60.0f;
    else if (pHitman->IsSneakingMode(false))
        vNewDimensions[1] = 82.0f;
    if (vIsEqual(vNewDimensions, vDimensions)) {
        if (pHitman->IsCrouchingMode(false))
            m_eLastValidSphereDimensionStatus = eCrouch;
        else if (pHitman->IsSneakingMode(false))
            m_eLastValidSphereDimensionStatus = eSneak;
        else
            m_eLastValidSphereDimensionStatus = eStand;
        return false;
    }
    M33 mReset;
    v3copy(vNewPosition, vPosition);
    vNewPosition[1] += vNewDimensions[1] - vDimensions[1];
    mreset(mReset);
    bool bGotColi = pCollissionBox->CheckSphereCollision(mReset, vNewPosition, vNewDimensions);
    bool bIgnoredColi = false;
    if (bGotColi) {
        if (vNewDimensions[1] < vDimensions[1])
            bIgnoredColi = true;
        if (!bIgnoredColi) {
            m_bForcedSphereDimension = true;
            if (m_eLastValidSphereDimensionStatus == eCrouch) {
                pHitman->AddCurrentStatusExtended(STATUSEXT_ForceCrouch | STATUSEXT_Crouching);
            } else if (m_eLastValidSphereDimensionStatus == eSneak) {
                pHitman->AddCurrentStatus(PLAYER_STATUS_Sneaking);
                pHitman->AddCurrentStatusExtended(STATUSEXT_ForceSneak);
            }
        }
    } else {
        if (pHitman->IsCrouchingMode(false))
            m_eLastValidSphereDimensionStatus = eCrouch;
        else if (pHitman->IsSneakingMode(false))
            m_eLastValidSphereDimensionStatus = eSneak;
        else
            m_eLastValidSphereDimensionStatus = eStand;
    }
    return !bGotColi;
}

// 0x0034d594: NearestPointToGeom (264 bytes)
void NearestPointToGeom(ZGEOM *pGeom, V3 &vPoint) {
    vsub(vPoint, pGeom->m_pBaseGeom->Cen());
    V3 vBounds;
    vcopy(vBounds, pGeom->m_pBaseGeom->Size());
    ClampToBound(vPoint[0], vBounds[0]);
    ClampToBound(vPoint[1], vBounds[1]);
    ClampToBound(vPoint[2], vBounds[2]);
    vadd(vPoint, pGeom->m_pBaseGeom->Cen());
}

// 0x0034d69c: ZHM3MovementBaseMove::ZHM3MovementBaseMove (48 bytes)
ZHM3MovementBaseMove::ZHM3MovementBaseMove(ZHitman3 *pHitman, ZMOVEMENTS lType) : ZMovementBaseMove(pHitman, lType) {}

// 0x0034d6cc: ZHM3MovementBaseMove::GetContactFrame (120 bytes)
float ZHM3MovementBaseMove::GetContactFrame(Animation::Header *pAnim) {
    if (!pAnim) {
        return 0.0f;
    }
    float fStartFrame = Animation::manager->GetFrameFromMetaValue(pAnim->m_MetaDataOffset, eMetaStartFrame, 0);
    float fContactFrame = Animation::manager->GetFrameFromMetaValue(pAnim->m_MetaDataOffset, eMetaContactFrame, 0);
    return fContactFrame - fStartFrame;
}

// 0x0034d744: ZHM3MovementBaseMove::GetJumpContactFrame (120 bytes)
float ZHM3MovementBaseMove::GetJumpContactFrame(Animation::Header *pAnim) {
    if (!pAnim) {
        return 0.0f;
    }
    float fStartFrame = Animation::manager->GetFrameFromMetaValue(pAnim->m_MetaDataOffset, eMetaStartFrame, 0);
    float fContactFrame = Animation::manager->GetFrameFromMetaValue(pAnim->m_MetaDataOffset, eMetaJumpContactFrame, 0);
    return fContactFrame - fStartFrame;
}

// 0x0034d7bc: ZHM3MovementBaseMove::Hitman (8 bytes)
ZHitman3 *ZHM3MovementBaseMove::Hitman() const {
    return static_cast<ZHitman3 *>(m_pPlayer);
}

// 0x0034d7c4: ZHM3MovementBaseMove::GetNearestWorldPosToGeom (76 bytes)
void ZHM3MovementBaseMove::GetNearestWorldPosToGeom(ZGEOM *pGeom, V3 &p0) {
    pGeom->GetLocalPoint(p0);
    NearestPointToGeom(pGeom, p0);
    pGeom->GetRootPoint(p0);
}

// 0x0034d810: ZHM3MovementBaseMove::GetGroundMovement (60 bytes)
void ZHM3MovementBaseMove::GetGroundMovement(Animation::Header *pAnim, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bForward) {
    GetAnimGroundMovement(pAnim, m_fAnimPrc * (pAnim->m_Frames - 1), mFrom, vFrom, mTo, vTo, vSpeed, false);
}

// 0x0034d84c: ZHM3MovementBaseMove::AddCenterHeight (112 bytes)
void ZHM3MovementBaseMove::AddCenterHeight(V3 &p0) {
    M33 mRoot;
    mreset(mRoot);
    Hitman()->GetRootMat(mRoot);
    vaddscalar(p0, &mRoot[3], Hitman()->GetCenterHeight());
}

// 0x0034d8bc: ZHM3MovementBaseMove::SubCenterHeight (116 bytes)
void ZHM3MovementBaseMove::SubCenterHeight(V3 &p0) {
    M33 mRoot;
    mreset(mRoot);
    Hitman()->GetRootMat(mRoot);
    vaddscalar(p0, &mRoot[3], -Hitman()->GetCenterHeight());
}

// 0x0034d930: ZHM3MovementBaseMove::CheckColi (280 bytes)
bool ZHM3MovementBaseMove::CheckColi(V3 &vFrom, V3 &v0) {
    COLI coli;
    v3copy(coli.lp, vFrom);
    v3copy(coli.ln, v0);
    coli.m_bBothSides = false;
    bool bHit = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, 0xff, GEOMCLASS_StdObj, true, false);
    V3 vColiEnd;
    if (bHit) {
        vadd(vColiEnd, coli.lp, coli.ln);
        ZGEOM::RefToPtr(coli.ColiRef);
    } else {
        vadd(vColiEnd, coli.lp, coli.ln);
    }
    return bHit;
}

// 0x0034da4c: ZHM3MovementPrimaryMove::ZHM3MovementPrimaryMove (700 bytes)
ZHM3MovementPrimaryMove::ZHM3MovementPrimaryMove(ZHitman3 *pHitman, ZMOVEMENTS lType) : ZHM3MovementBaseMove(pHitman, lType) {
    Initialize(pHitman, lType);
}

// 0x0034dd08: ZHM3MovementPrimaryMove::Initialize (184 bytes)
void ZHM3MovementPrimaryMove::Initialize(ZHitman3 *pHitman, ZMOVEMENTS lType) {
    m_pCurrentBlendMove = 0;
    m_iGetActiveAnimIdx = 0;
    m_fAnimPrc2 = 0.0f;
    m_eMovementMode = eNormal;
    m_ttLastStandStillTime = 0;
    m_ttAlignStartTime = 0;
    m_ttLastNoMotion = 0;
    m_ttMoveNotBlocked = g_pSysInterface->FrameTime;
    m_ttTriggerMotionFromMotionless = g_pSysInterface->FrameTime;
    m_lCurrentStatus = 0;
    m_lCurrentStatusExtended = 0;
    m_bShootPoseActive = false;
    m_fBanking = 0.0f;
    FillVector(m_vMoveSpeed, m_fBanking);
    m_bSetZeroPrc = true;
}

// 0x0034ddc4: ZHM3MovementPrimaryMove::~ZHM3MovementPrimaryMove (36 bytes)
ZHM3MovementPrimaryMove::~ZHM3MovementPrimaryMove() {}

// 0x0034dde8: ZHM3MovementPrimaryMove::~ZHM3MovementPrimaryMove (52 bytes)

// 0x0034de1c: ZHM3MovementPrimaryMove::WantControl (2088 bytes)
bool ZHM3MovementPrimaryMove::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    uint32 lStatus = m_pPlayer->m_CurrentStatus;
    uint32 lStatusExtended = Hitman()->m_CurrentStatusExtended;
    uint32 lLastStatus = Hitman()->m_LastStatus;
    uint32 lLastStatusExtended = Hitman()->m_LastStatusExtended;
    if ((lStatus & STATUS_MASK_TurnAround) == PLAYER_STATUS_Turning) {
        m_ttLastStandStillTime = g_pSysInterface->FrameTime;
    }
    if (!(Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving)) {
        m_ttLastNoMotion = g_pSysInterface->FrameTime;
    }
    if (!Hitman()->IsFirstPersonCamera() && !Hitman()->IsDragging()) {
        bool bEnemyInFront = ZGEOM::RefToPtr(Hitman()->m_rNearestFrontEnemy) && Hitman()->m_fNearestEnemyFaceHitmanAngle > 135.0f;
        if (!bEnemyInFront && (m_eMovementMode == eNormal || m_eMovementMode == eCrouchToStandTransition) && (lStatusExtended & STATUSEXT_CrouchSneaking) && !(lLastStatusExtended & STATUSEXT_CrouchSneaking) && !(Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) && !IsForcedSphereDimension()) {
            if (m_eMovementMode == eCrouchToStandTransition) {
                m_fAnimPrc = 1.0f - m_fAnimPrc;
            } else {
                m_fAnimPrc = 0.0f;
            }
            m_eMovementMode = eStandToCrouchTransition;
        } else if ((m_eMovementMode == eNormal || m_eMovementMode == eStandToCrouchTransition) && !(lStatusExtended & STATUSEXT_CrouchSneaking) && (lLastStatusExtended & STATUSEXT_CrouchSneaking) && !(Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) && !IsForcedSphereDimension()) {
            if (m_eMovementMode == eStandToCrouchTransition) {
                m_fAnimPrc = 1.0f - m_fAnimPrc;
            } else {
                m_fAnimPrc = 0.0f;
            }
            m_eMovementMode = eCrouchToStandTransition;
        }
        if ((lStatus & PLAYER_STATUS_TurnAround) && !(lStatusExtended & STATUSEXT_CrouchSneaking) && !Hitman()->GetTurnHitmanFaceCameraDirection() && !IsForcedSphereDimension()) {
            float fTime = static_cast<float>(g_pSysInterface->FrameTime) - static_cast<float>(m_ttLastStandStillTime);
            if (fTime > 1.0f) {
                if (m_pPlayer) {
                    m_pPlayer->StopAllAnimSounds();
                }
                if (Hitman()->m_MovementLast.m_bIsRunning) {
                    bool bDoNot = Hitman()->CheckGeometryInFront(false) || Hitman()->CheckGeometryOnSide(true, true) || Hitman()->CheckGeometryOnSide(false, true);
                    if (ZGEOM::RefToPtr(Hitman()->m_rNearestFrontEnemy)) {
                        bDoNot = true;
                    }
                    if ((lLastStatus & PLAYER_STATUS_Walking) && !bDoNot) {
                        m_fAnimPrc = 0.0f;
                        m_eMovementMode = eRunStopForward;
                        InitAnimGroundMovement(0, 0.0f);
                        Hitman()->SetMovementSpeedPrcVal(0.0f);
                    }
                }
            }
        }
        Hitman()->IsCloseCombatActive();
        if (!Hitman()->IsCloseCombatActive() && !g_lHitmanDisableRunStart && !IsForcedSphereDimension()) {
            bool bTurnLeft90Status = (lStatusExtended & STATUSEXT_TurnLeft90) != 0;
            bool bTurnRight90Status = (lStatusExtended & STATUSEXT_TurnRight90) != 0;
            bool bTurn180Status = (lStatusExtended & STATUSEXT_Turn180) != 0;
            bool bAboveWalkLimit = Hitman()->GetMovementSpeedPrc() > 0.8f;
            bool bMotionlessToMotion = Hitman()->GetMotionlessToMotionStatus();
            if (m_eMovementMode == eNormal) {
                bool bTriggerMotionFromMotionless = bMotionlessToMotion && !(lStatusExtended & STATUSEXT_CrouchSneaking) && !Hitman()->IsAiming();
                if (bTriggerMotionFromMotionless) {
                    m_ttTriggerMotionFromMotionless = g_pSysInterface->FrameTime;
                }
                if (g_pSysInterface->FrameTime - m_ttTriggerMotionFromMotionless < 0.1f) {
                    if (bAboveWalkLimit) {
                        if (bTurn180Status && g_pSysInterface->FrameTime - m_ttTriggerMotionFromMotionless < 0.05f) {
                            m_fAnimPrc = 0.0f;
                            m_eMovementMode = eRunStartBackward;
                            m_bMirrorAnimation = (lStatusExtended & STATUSEXT_Turn180Right) != 0;
                            InitAnimGroundMovement(0, 0.0f);
                        } else if (bTurnLeft90Status) {
                            m_fAnimPrc = 0.0f;
                            m_eMovementMode = eRunStartLeft;
                            InitAnimGroundMovement(0, 0.0f);
                        } else if (bTurnRight90Status) {
                            m_fAnimPrc = 0.0f;
                            m_eMovementMode = eRunStartRight;
                            InitAnimGroundMovement(0, 0.0f);
                        } else if (Hitman()->IsRunning() && (lStatus & PLAYER_STATUS_Walking)) {
                            m_fAnimPrc = 0.0f;
                            m_eMovementMode = eRunStartForward;
                            InitAnimGroundMovement(0, 0.0f);
                        }
                    } else if (Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) {
                        m_eMovementMode = eNormal;
                    }
                } else {
                    Hitman()->m_CurrentStatusExtended &= ~STATUSEXT_MASK_Turn;
                    m_bMirrorAnimation = false;
                }
            }
        }
    } else if (!Hitman()->IsFirstPersonCamera() && Hitman()->IsDragging() && m_eMovementMode == eNormal) {
        bool bMotionlessToMotion = Hitman()->GetMotionlessToMotionStatus();
        bool bTriggerMotionFromMotionless = bMotionlessToMotion && !(lStatusExtended & STATUSEXT_CrouchSneaking) && !Hitman()->IsAiming();
        if (bTriggerMotionFromMotionless) {
            m_ttTriggerMotionFromMotionless = g_pSysInterface->FrameTime;
        }
        if (g_pSysInterface->FrameTime - m_ttTriggerMotionFromMotionless < 0.1f) {
            m_eMovementMode = eDragStartForward;
            m_fAnimPrc = 0.0f;
            InitAnimGroundMovement(0, 0.0f);
        }
    }
    switch (m_eMovementMode) {
    case eRunStartForward:
    case eRunStartLeft:
    case eRunStartRight:
    case eSneakStartForward:
    case eDragStartForward:
        if (!(Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving)) {
            m_eMovementMode = eNormal;
        }
        break;
    case eStandToCrouchTransition:
        if (Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) {
            m_eMovementMode = eNormal;
        }
        break;
    case eCrouchToStandTransition:
    case eRunStopForward:
        if (IsForcedSphereDimension()) {
            m_eMovementMode = eNormal;
        } else if (Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) {
            m_eMovementMode = eNormal;
        }
        break;
    case eRunStartBackward:
    case eSneakStartBackward:
        if (!(Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) && m_fAnimPrc > 0.1f) {
            m_eMovementMode = eNormal;
        }
        break;
    case eAlignForward:
    case eAlignLeft:
    case eAlignRight:
    case eAlignBack:
        if ((Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) && m_fAnimPrc > 0.25f) {
            m_eMovementMode = eNormal;
        }
        break;
    }
    return true;
}

// 0x0034e644: ZHM3MovementPrimaryMove::GotControl (16 bytes)
void ZHM3MovementPrimaryMove::GotControl() {
    m_bMoveBlocked = false;
    m_bMirrorAnimation = false;
    m_eMovementMode = eNormal;
}

// 0x0034e654: ZHM3MovementPrimaryMove::TerminateControl (32 bytes)
bool ZHM3MovementPrimaryMove::TerminateControl(bool bForce) {
    m_eMovementMode = eNormal;
    return ZMovementBase::TerminateControl(bForce);
}

// 0x0034e674: ZHM3MovementPrimaryMove::ChangeDimensions (120 bytes)
bool ZHM3MovementPrimaryMove::ChangeDimensions(float *vNewPosition, float *vNewDimensions, const float *vPosition, const float *vDimensions) const {
    return ZChangeDimensionHelper::ChangeDimensions(Hitman(), m_pCollisionBox, vNewPosition, vNewDimensions, vPosition, vDimensions);
}

// 0x0034e6ec: ZHM3MovementPrimaryMove::CalcNewSpeed (2036 bytes)
void ZHM3MovementPrimaryMove::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    float fUseSpeed = 1.0f;
    if (m_eMovementMode != eRunStopForward) {
        m_lCurrentStatus = Hitman()->m_CurrentStatus;
        m_lCurrentStatusExtended = Hitman()->m_CurrentStatusExtended;
        v3copy(m_vMoveSpeed, Hitman()->m_vMoveSpeed);
        m_fMovementSpeedPrc = Hitman()->GetMovementSpeedPrc();
    }
    uint32 lStatus = m_lCurrentStatus;
    V3 vSpeedStrafe;
    vreset(vSpeed);
    vreset(vAngleSpeed);
    vreset(vSpeedStrafe);
    float fTurnSpeed = ZAbs(DegToRad(Hitman()->GetTurnSpeed()));
    m_pCurrentSettings = 0;
    m_pCurrentBlendMove = 0;
    if (lStatus & PLAYER_STATUS_TurnLeft) {
        vAngleSpeed[1] = -fTurnSpeed;
        m_pCurrentBlendMove = m_BlendMoveTurnLeft.GetMove();
    } else if (lStatus & PLAYER_STATUS_TurnRight) {
        vAngleSpeed[1] = fTurnSpeed;
        m_pCurrentBlendMove = m_BlendMoveTurnRight.GetMove();
    }
    if (Hitman()->IsFirstPersonCamera()) {
        m_pCurrentBlendMove = m_BlendMoveForward.GetMove();
    }
    if (lStatus & PLAYER_STATUS_StrafeLeft) {
        m_pCurrentBlendMove = m_BlendMoveLeft.GetMove();
        vadd(vSpeedStrafe, &m0[6]);
    } else if (lStatus & PLAYER_STATUS_StrafeRight) {
        m_pCurrentBlendMove = m_BlendMoveRight.GetMove();
        vsub(vSpeedStrafe, &m0[6]);
    }
    bool bForward = lStatus & PLAYER_STATUS_Walking;
    if (bForward) {
        if (lStatus & PLAYER_STATUS_Backward) {
            if (lStatus & PLAYER_STATUS_StairsUp) {
                m_pCurrentBlendMove = m_BlendMoveStairsUp.GetMove();
                m_fMovementSpeedPrc = 0.8f < m_fMovementSpeedPrc ? 1.0f : 0.0f;
            } else if (lStatus & PLAYER_STATUS_StairsDown) {
                m_pCurrentBlendMove = m_BlendMoveStairsDown.GetMove();
                m_fMovementSpeedPrc = 0.8f < m_fMovementSpeedPrc ? 1.0f : 0.0f;
            } else if (lStatus & PLAYER_STATUS_StrafeRight) {
                m_pCurrentBlendMove = m_BlendMoveRight.GetMove();
            } else if (lStatus & PLAYER_STATUS_StrafeLeft) {
                m_pCurrentBlendMove = m_BlendMoveLeft.GetMove();
            } else {
                m_pCurrentBlendMove = m_BlendMoveBackward.GetMove();
            }
            vadd(vSpeedStrafe, m0);
        } else {
            if (lStatus & PLAYER_STATUS_StairsUp) {
                m_pCurrentBlendMove = m_BlendMoveStairsUp.GetMove();
                m_fMovementSpeedPrc = 0.8f < m_fMovementSpeedPrc ? 1.0f : 0.0f;
            } else if (lStatus & PLAYER_STATUS_StairsDown) {
                m_pCurrentBlendMove = m_BlendMoveStairsDown.GetMove();
                m_fMovementSpeedPrc = 0.8f < m_fMovementSpeedPrc ? 1.0f : 0.0f;
            } else if (lStatus & PLAYER_STATUS_StrafeRight) {
                m_pCurrentBlendMove = m_BlendMoveRight.GetMove();
            } else if (lStatus & PLAYER_STATUS_StrafeLeft) {
                m_pCurrentBlendMove = m_BlendMoveLeft.GetMove();
            } else {
                m_pCurrentBlendMove = m_BlendMoveForward.GetMove();
            }
            vsub(vSpeedStrafe, m0);
        }
    }
    if (!(lStatus & (PLAYER_STATUS_StrafeLeft | PLAYER_STATUS_StrafeRight | PLAYER_STATUS_TurnLeft | PLAYER_STATUS_TurnRight)) && !static_cast<bool>(lStatus & PLAYER_STATUS_Walking)) {
        m_pCurrentBlendMove = m_BlendMoveAmbient.GetMove();
    }
    if (Hitman()->IsFirstPersonCamera()) {
        v3copy(vSpeed, vSpeedStrafe);
    } else {
        v3copy(vSpeed, m_vMoveSpeed);
    }
    if (m_pCurrentBlendMove) {
        fUseSpeed = m_pCurrentBlendMove->GetSpeed(m_fMovementSpeedPrc);
    }
    vsetlen(vSpeed, fUseSpeed);
    if (Hitman()->IsFirstPersonCamera() || Hitman()->IsCrouchSneakingMode(true) || Hitman()->IsAiming() || Hitman()->IsDragging()) {
        return;
    }
    Animation::Model *pModel = Hitman()->GetAnimationModel();
    V3 v0;
    float m;
    float f;
    v0[0] = -vSpeed[2];
    v0[1] = 0.0f;
    v0[2] = vSpeed[0];
    m = Hitman()->GetActualSpeed() / 500.0f;
    if (lStatus & (PLAYER_STATUS_TurnLeft | PLAYER_STATUS_TurnRight)) {
        if (!Hitman()->IsWalking()) {
            if (Hitman()->IsRunning()) {
                PullToValue(m_fBanking, m * vAngleSpeed[1], DeltaTime() * 0.8f);
            }
        }
    }
    m = vlen(v0);
    if (m != 0.0f) {
        m = m_fBanking * -25.0f / m;
        vscalar(v0, m);
    }
    if (m != 0.0f) {
        pModel->m_Banking[0] = v0[0] * g_HeroBank;
        pModel->m_Banking[1] = v0[2] * g_HeroBank;
    }
    if (0.01f < ZAbs(m_fBanking)) {
        V3 lookAtTarget;
        V3 egg;
        v3copy(egg, Hitman()->m_vCenterSize);
        vscalar(lookAtTarget, Hitman()->m_vMoveSpeed, 500.0f);
        vadd(lookAtTarget, p0);
        lookAtTarget[1] -= egg[1];
        float dx = Hitman()->m_vMoveSpeed[2];
        float dy = -Hitman()->m_vMoveSpeed[0];
        if (dx == 0.0f && dy == 0.0f) {
            return;
        }
        M33 mat;
        V3 s = { 10.0f, 10.0f, 10.0f };
        mreset(mat);
        lookAtTarget[0] += dx * m_fBanking * 500.0f;
        lookAtTarget[2] += dy * m_fBanking * 500.0f;
        Hitman()->GetLocalPoint(lookAtTarget);
        float fLen = ZSqrt(lookAtTarget[0] * lookAtTarget[0] + lookAtTarget[2] * lookAtTarget[2]);
        float vh = GetAngle(lookAtTarget[2], lookAtTarget[0]) - 3.1415927f;
        float vv = GetAngle(-fLen, -lookAtTarget[1]) - 3.1415927f;
        zmath::vset(lookAtTarget, -vh, vv, 0.7f);
        PullToValue(pModel->m_Targets[Animation::eLookAt].m_Weight, 1, DeltaTime() * 10.0f);
        v3copy(pModel->m_Targets[Animation::eLookAt].m_Pos, lookAtTarget);
        pModel->m_Targets[Animation::eLookAt].m_LookAt.m_Mode = Animation::eLookAtHead | Animation::eLookAtAngles;
        pModel->m_Targets[Animation::eLookAt].m_LookAt.m_Speed = g_HeroLookAtSpeed;
    }
}

// 0x0034eee0: ZHM3MovementPrimaryMove::GetActiveAnim (552 bytes)
float ZHM3MovementPrimaryMove::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    if (m_bMoveBlocked) {
        *pAnim = GetAmbientAnim(&m_fAnimPrc);
        return m_fAnimPrc;
    }
    if (m_eMovementMode)
        return GetActiveAnimSpecial(pAnim, mFrom, vFrom, mTo, vTo, iControl);
    uint32 lStatus = Hitman()->m_CurrentStatus;
    if (!(lStatus & PLAYER_STATUS_Turning)) {
        if (Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Locomotion) {
            m_bShootPoseActive = false;
        } else if (!(lStatus & STATUS_MASK_StandTurn)) {
            m_bShootPoseActive = false;
        } else {
            return GetActiveAnimStand(pAnim, mFrom, vFrom, mTo, vTo, iControl);
        }
    } else {
        return GetActiveAnimStand(pAnim, mFrom, vFrom, mTo, vTo, iControl);
    }
    if (!m_pCurrentBlendMove)
        return 0.0f;
    V3 vCycleDir;
    int32 iIdx = 1;
    if (!Hitman()->IsSneakingMode(true))
        iIdx = Hitman()->IsRunning() != false;
    m_pCurrentBlendMove->GetCycleDirFromAnim(vCycleDir, iIdx);
    m_pCurrentBlendMove->CalcAnims(pAnim, Hitman()->GetMovementSpeedPrc(), iIdx);
    if (m_bSetZeroPrc) {
        m_fAnimPrc = 0.0f;
        m_bSetZeroPrc = false;
        return m_fAnimPrc;
    }
    if (!iIdx)
        vscalar(vCycleDir, m_fMovementSpeedPrc + 1.0f);
    if (Hitman()->IsDragging() && *pAnim)
        (*pAnim)->m_SoundIndex = 0;
    CalcMovementAnimPrc(m_fAnimPrc, *pAnim, vCycleDir, mFrom, vFrom, mTo, vTo);
    return m_fAnimPrc;
}

// 0x0034f108: ZHM3MovementPrimaryMove::CalcMovementAnimPrc (340 bytes)
void ZHM3MovementPrimaryMove::CalcMovementAnimPrc(float &fAnimPrc, Animation::Header *pAnim, float *vCycleDir, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo) {
    Hitman();
    Hitman();
    V3 v0;
    V3 v1;
    v1[0] = vCycleDir[0];
    v1[2] = vCycleDir[2];
    v1[1] = 0.0f;
    float fCycleLength = vnorm(v1);
    if (fCycleLength != 0.0f) {
        vsub(v0, vTo, vFrom);
        vmtmul(v0, mTo);
        v0[1] = 0.0f;
        float fMovedPrc = vlen(v0) / fCycleLength;
        CheckGroundContact(fAnimPrc, fMovedPrc + fAnimPrc);
        fAnimPrc += fMovedPrc;
    }
    fAnimPrc = fast_mod(fAnimPrc, 1.0f);
    if (fAnimPrc < 0.0f) {
        fAnimPrc += 1.0f;
    }
}

// 0x0034f25c: ZHM3MovementPrimaryMove::GetActiveAnimStand (1080 bytes)
float ZHM3MovementPrimaryMove::GetActiveAnimStand(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    int32 lStatus = m_pPlayer->m_CurrentStatus;
    Hitman();
    if (!Hitman()->IsFirstPersonCamera() && !Hitman()->IsCrouchSneakingMode(true) && (CheckShootPoseConditions() || m_bShootPoseActive)) {
        if (!m_bShootPoseActive)
            m_fAnimPrc = 0.0f;
        *pAnim = m_AnimStandShootPose.GetCurrentAnimHeader();
        float fNrFrames = static_cast<float>((*pAnim)->m_Frames - 1);
        m_fAnimPrc += DeltaTime() * (25.0f / fNrFrames);
        m_fAnimPrc = fast_mod(m_fAnimPrc, 1.0f);
        if (Hitman()->IsAiming()) {
            m_bShootPoseActive = true;
            m_ttShootPoseStopTime = g_pSysInterface->FrameTime + 0.2f;
        } else if (m_bShootPoseActive && Hitman()->IsReloadingOnProgress()) {
            m_bShootPoseActive = true;
            m_ttShootPoseStopTime = g_pSysInterface->FrameTime + 0.2f;
        } else if (g_pSysInterface->FrameTime > m_ttShootPoseStopTime) {
            m_bShootPoseActive = false;
        }
        if (m_bShootPoseActive) {
            if (Hitman()->GetRHandWeapon() && Hitman()->GetRHandWeapon()->GetItemTemplate()->GetItemHands() == IH_TWOHANDED)
                iControl |= ANIMCON_Mirror;
            return m_fAnimPrc;
        }
    }
    if (!Hitman()->GetDialog() && Hitman()->IsCrouchSneakingMode(true) && !Hitman()->IsDragging()) {
        if (Hitman()->IsSneakingMode(true)) {
            *pAnim = m_SneakStand.GetActiveAnimHeader(Hitman(), m_fAnimPrc);
            m_fAnimPrc = m_SneakStand.GetFramePrc(m_fAnimPrc);
        } else {
            *pAnim = m_CrouchStand.GetActiveAnimHeader(Hitman(), m_fAnimPrc);
            m_fAnimPrc = m_CrouchStand.GetFramePrc(m_fAnimPrc);
        }
    } else {
        if (Hitman()->IsFirstPersonCamera()) {
            if (!(lStatus & PLAYER_STATUS_DraggingBody) || Hitman()->GetDialog() || !(Hitman()->m_CurrentStatus & PLAYER_STATUS_Sneaking)) {
                *pAnim = m_AmbientStand.GetActiveAnimHeader(Hitman(), m_fAnimPrc);
                m_fAnimPrc = m_AmbientStand.GetFramePrc(m_fAnimPrc);
                return m_fAnimPrc;
            }
        }
        *pAnim = 0;
        if (m_pPlayer->m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
            *pAnim = m_DragStand.GetActiveAnimHeader(m_pPlayer, m_fAnimPrc);
            m_fAnimPrc = m_DragStand.GetFramePrc(m_fAnimPrc);
        } else if (!m_pPlayer->GetDialog() && (m_pPlayer->m_CurrentStatus & PLAYER_STATUS_Sneaking)) {
            *pAnim = m_SneakStand.GetActiveAnimHeader(m_pPlayer, m_fAnimPrc);
            m_fAnimPrc = m_SneakStand.GetFramePrc(m_fAnimPrc);
        } else {
            *pAnim = m_AmbientStand.GetActiveAnimHeader(m_pPlayer, m_fAnimPrc);
            m_fAnimPrc = m_AmbientStand.GetFramePrc(m_fAnimPrc);
        }
    }
    return m_fAnimPrc;
}

// 0x0034f694: ZHM3MovementPrimaryMove::GetActiveAnimSpecial (104 bytes)
float ZHM3MovementPrimaryMove::GetActiveAnimSpecial(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    Hitman();
    *pAnim = GetSpecialMovementAnim();
    if (m_bMirrorAnimation) {
        iControl = ANIMCON_Mirror;
    }
    return CalcSetAnimPrcFromDeltaTime(*pAnim);
}

// 0x0034f6fc: ZHM3MovementPrimaryMove::CalcSetAnimPrcFromDeltaTime (168 bytes)
float ZHM3MovementPrimaryMove::CalcSetAnimPrcFromDeltaTime(Animation::Header *pAnim) {
    float fAnimPrc = 0.0f;
    if (pAnim) {
        m_fAnimPrc += DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
        if (m_fAnimPrc >= 1.0f) {
            m_eMovementMode = eNormal;
            m_bSetZeroPrc = true;
            m_fAnimPrc = 0.99987793f;
        }
        fAnimPrc = m_fAnimPrc;
    }
    return fAnimPrc;
}

// 0x0034f7a4: ZHM3MovementPrimaryMove::Move (804 bytes)
void ZHM3MovementPrimaryMove::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    m_pCurrentSettings = 0;
    float fFramesPassed = DeltaTime() * 60.0f;
    switch (m_eMovementMode) {
    case eRunStopForward:
    case eRunStartForward:
    case eRunStartBackward:
    case eRunStartLeft:
    case eRunStartRight:
    case eSneakStartForward:
    case eSneakStartBackward: {
        GetGroundMovement(mFrom, vFrom, mTo, vTo, vSpeed, m_bMirrorAnimation);
        V3 vNewSpeed;
        vsub(vNewSpeed, vTo, vFrom);
        vreset(vSpeed);
        AddGravityToSpeed(vSpeed, fFramesPassed);
        vaddscalar(vTo, vSpeed, fFramesPassed);
        vadd(vSpeed, vNewSpeed);
        break;
    }
    case eAlignForward:
    case eAlignLeft:
    case eAlignRight:
    case eAlignBack:
        GetGroundMovement(mFrom, vFrom, mTo, vTo, vSpeed, false);
        MoveAlign(mFrom, vFrom, mTo, vTo, vSpeed);
        vreset(vSpeed);
        AddGravityToSpeed(vSpeed, fFramesPassed);
        vaddscalar(vTo, vSpeed, fFramesPassed);
        break;
    default:
        CalcNewPosAndSpeed(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    }
    if (m_eMovementMode >= eRunStartForward && m_eMovementMode <= eSneakStartBackward)
        AddCameraAngleRotation(mTo, vFrom, vTo);
    ActorCollision(mFrom, vFrom, mTo, vTo, vSpeed);
    V3 vToPreColi;
    V3 vToPostColi;
    vToPreColi[0] = vTo[0];
    vToPreColi[2] = vTo[2];
    vToPreColi[1] = 0.0f;
    CheckCollision(mFrom, vFrom, mTo, vTo, vSpeed);
    vToPostColi[0] = vTo[0];
    vToPostColi[2] = vTo[2];
    vToPostColi[1] = 0.0f;
    switch (m_eMovementMode) {
    case eRunStartForward:
    case eRunStartBackward:
    case eRunStartLeft:
    case eRunStartRight:
        break;
    case eAlignForward:
    case eAlignLeft:
    case eAlignRight:
    case eAlignBack:
        return;
    default:
        break;
    }
    m_bMoveBlocked = false;
    if (Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) {
        if (IsMoveBlocked(vToPreColi, vToPostColi, vFrom) && !IsForcedSphereDimension()) {
            m_bMoveBlocked = true;
            vTo[0] = vFrom[0];
            m_eMovementMode = eNormal;
            vTo[2] = vFrom[2];
        }
    }
}

// 0x0034fac8: ZHM3MovementPrimaryMove::ActorCollision (1804 bytes)
void ZHM3MovementPrimaryMove::ActorCollision(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (Hitman()->m_bHMIsOnTopOfElevator)
        return;
    static const float pushRadius = 50.0f;
    static const float pushForce = 50.0f;
    static const float slowdownFactorLowerBound = 0.4f;
    float deltaFrameTime = g_pSysInterface->DeltaFrameTime;
    if (deltaFrameTime <= 0.0f)
        return;
    const ZVector2f from = ZVector3f(vFrom);
    const ZVector2f to = ZVector3f(vTo);
    const ZVector2f movement = to - from;
    float speed = ZSqrt(movement.x * movement.x + movement.y * movement.y) / deltaFrameTime;
    if (movement.Length() <= 0.0f)
        return;
    ZVector2f dir = movement * (1.0f / movement.Length());
    PF4::ZInterface *pathfinder = g_pEngineData->m_pPathfinder4Data;
    PF4::ZLocation location;
    location = g_pGameData->GetPlayer(0)->m_pkBoid->m_pMetaNode->GetLocation();
    ZVector2f repellance = ZVector2f(0.0f, 0.0f);
    float slowdownFactor = 1.0f;
    PF4::ZInterface::ZResult hitlist[15];
    ZBoid *pResultHits[15];
    int hits = pathfinder->FindNodes(location, hitlist, 15, 100.0f, -1);
    for (int j = 0; j < hits; j++)
        pResultHits[j] = hitlist[j].pNode->m_pBoid;
    if (Hitman()->IsInElevator() && hits < 15) {
        ZActor *pActorList[20];
        ZGROUP *pElev = static_cast<ZGROUP *>(ZGEOM::RefToPtr(Hitman()->IsInElevator()));
        const ZBaseGeom *pBaseGeom = 0;
        int nCounter = 0;
        for (pBaseGeom = pElev->m_pBaseGeom; pBaseGeom; pElev->RecurGetNext(&pBaseGeom)) {
            if (IsGeomType<ZHM3Actor>(pBaseGeom)) {
                ZActor *pActor = static_cast<ZActor *>(pBaseGeom->GetGeom());
                if (nCounter < 20 && pActor->GetActorState() == ZActor::ACTORSTATE_AWAKE)
                    pActorList[nCounter++] = pActor;
            }
        }
        for (int i = 0; i < nCounter && hits < 15; i++) {
            bool bFound = false;
            for (int h = 0; h < hits; h++)
                if (pActorList[i]->GetBoid() == pResultHits[h])
                    bFound = true;
            if (!bFound) {
                pResultHits[hits] = pActorList[i]->GetBoid();
                hits++;
            }
        }
    }
    for (int i = 0; i < hits; i++) {
        ZBoid *boid = pResultHits[i];
        if (!boid)
            continue;
        if (boid->m_eState == eHero)
            continue;
        if (boid->m_eState == eInActive)
            continue;
        if (boid->m_eState == eSoftObstacle)
            continue;
        ZVector2f boidPos = ZVector2f(boid->m_Tracker.x, boid->m_Tracker.z);
        const ZVector2f boidDiff = boidPos - to;
        if (boidDiff * dir < 0.0f)
            continue;
        float boidDist = boidDiff.Length();
        ZVector2f forward = dir * (boidDiff * dir);
        ZVector2f sideways = boidDiff - forward;
        if (sideways.x == 0.0f && sideways.y == 0.0f)
            continue;
        float sidewaysDist = forward.Length();
        ZVector2f sidewaysDir = sideways * (1.0f / sideways.Length());
        float distFactor = (pushRadius - boidDist) / pushRadius;
        if (distFactor < 0.0f)
            distFactor = 0.0f;
        repellance.x += distFactor * -sidewaysDir.x * pushForce;
        repellance.y += distFactor * -sidewaysDir.y * pushForce;
        float thisBoidSlowdown = boidDist / pushRadius;
        if (thisBoidSlowdown > 1.0f)
            thisBoidSlowdown = 1.0f;
        slowdownFactor = slowdownFactor < thisBoidSlowdown ? slowdownFactor : thisBoidSlowdown;
        if (distFactor > 0.3f)
            ActiveController()->StartHaptic(HE_BUMP_EXTRASMALL, 0.0f, 1.0f, false);
    }
    if (slowdownFactor < 1.0f) {
        if (slowdownFactor < slowdownFactorLowerBound)
            slowdownFactor = slowdownFactorLowerBound;
        vTo[0] = vFrom[0] + slowdownFactor * (vTo[0] - vFrom[0]);
        vTo[2] = vFrom[2] + slowdownFactor * (vTo[2] - vFrom[2]);
    }
    if (ZAbs(repellance.x) > pushForce)
        repellance.x *= pushForce / ZAbs(repellance.x);
    if (ZAbs(repellance.y) > pushForce)
        repellance.y *= pushForce / ZAbs(repellance.y);
    vTo[0] += repellance.x / pushForce * speed * g_pSysInterface->DeltaFrameTime;
    vTo[2] += repellance.y / pushForce * speed * g_pSysInterface->DeltaFrameTime;
}

// 0x003501d4: ZHM3MovementPrimaryMove::MoveAlign (172 bytes)
void ZHM3MovementPrimaryMove::MoveAlign(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    mcpy(mTo, mFrom);
    Animation::Header *pAnim = GetSpecialMovementAnim();
    if (m_fAlignMoveFrame / (pAnim->m_Frames - 1) <= m_fAnimPrc) {
        return;
    }
    V3 vTurn;
    const float *vTurnSpeed = m_vAlignAngleTurnSpeed;
    v3copy(vTurn, vTurnSpeed);
    vscalar(vTurn, DeltaTime());
    mrot(mTo, vTurn);
}

// 0x00350280: ZHM3MovementPrimaryMove::AddCameraAngleRotation (580 bytes)
void ZHM3MovementPrimaryMove::AddCameraAngleRotation(float *mTo, const float *vFrom, float *vTo) {
    DeltaTime();
    V3 v0;
    V3 vMoveSpeed;
    v3copy(vMoveSpeed, Hitman()->m_vMoveSpeed);
    vsub(v0, vTo, vFrom);
    v0[1] = 0.0f;
    static const float fCos0_5 = 0.99996f;
    if (vlen2(v0) < 0.25f) {
        return;
    }
    vnorm(vMoveSpeed);
    vnorm(v0);
    float fResult = ZDot(v0, vMoveSpeed);
    if (vlen(v0) > 0.0001220703125f && vlen(vMoveSpeed) > 0.0001220703125f && fResult < fCos0_5) {
        float fAngle = safe_acos(fResult);
        static const float fMaxTurnAngle = 5.0f;
        float fTurnSpeed = fAngle > 0.0f ? ZMIN(fAngle, fMaxTurnAngle) : ZMAX(fAngle, -fMaxTurnAngle);
        if (DeltaTime() * 10.0f < 1.0f) {
            fTurnSpeed *= DeltaTime() * 10.0f;
        }
        V3 vUp;
        vcross(vUp, v0, vMoveSpeed);
        if (vUp[1] <= 0.0f) {
            fTurnSpeed = -fTurnSpeed;
        }
        V3 vAngleSpeed;
        vAngleSpeed[0] = vAngleSpeed[2] = 0.0f;
        vAngleSpeed[1] = fTurnSpeed;
        mrot(mTo, vAngleSpeed);
        NormalizeMat(mTo);
    }
}

// 0x003504c4: ZHM3MovementPrimaryMove::GetGroundMovement (188 bytes)
void ZHM3MovementPrimaryMove::GetGroundMovement(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bMirror) {
    Animation::Header *pAnim = GetSpecialMovementAnim();
    if (pAnim) {
        GetAnimGroundMovement(pAnim, m_fAnimPrc * (pAnim->m_Frames - 1), mFrom, vFrom, mTo, vTo, vSpeed, bMirror);
    }
}

// 0x00350580: ZHM3MovementPrimaryMove::GetSpecialMovementAnim (164 bytes)
Animation::Header *ZHM3MovementPrimaryMove::GetSpecialMovementAnim() {
    switch (m_eMovementMode) {
    case eStandToCrouchTransition:
        return m_AnimStandToCrouch.m_pLastAnimHeader;
    case eCrouchToStandTransition:
        return m_AnimCrouchToStand.m_pLastAnimHeader;
    case eRunStopForward:
        return m_AnimRunStopForward.m_pLastAnimHeader;
    case eRunStartForward:
        return m_AnimRunStartForward.m_pLastAnimHeader;
    case eRunStartBackward:
        return m_AnimRunStartBackwards.m_pLastAnimHeader;
    case eRunStartLeft:
        return m_AnimRunStartLeft.m_pLastAnimHeader;
    case eRunStartRight:
        return m_AnimRunStartRight.m_pLastAnimHeader;
    case eSneakStartForward:
        return m_AnimSneakStartForward.m_pLastAnimHeader;
    case eSneakStartBackward:
        return m_AnimSneakStartBackwards.m_pLastAnimHeader;
    case eAlignForward:
        return m_AnimShuffleForward.m_pLastAnimHeader;
    case eAlignLeft:
        return m_AnimShuffleLeft.m_pLastAnimHeader;
    case eAlignRight:
        return m_AnimShuffleRight.m_pLastAnimHeader;
    case eAlignBack:
        return m_AnimShuffleBackward.m_pLastAnimHeader;
    case eDragStartForward:
        return m_DragStartForward.m_pLastAnimHeader;
    default:
        return 0;
    }
}

// 0x00350624: ZHM3MovementPrimaryMove::GetAmbientAnim (304 bytes)
Animation::Header *ZHM3MovementPrimaryMove::GetAmbientAnim(float *pAnimPrc) {
    Animation::Header *pAnimHeader = m_AmbientStand.m_pLastAnimHeader;
    if (Hitman()->IsSneakingMode(true)) {
        pAnimHeader = m_SneakStand.GetCurrentAnimHeader();
    } else if (Hitman()->IsDraggingBody()) {
        pAnimHeader = m_DragStand.GetCurrentAnimHeader();
    } else if (Hitman()->IsCrouchingMode(true)) {
        pAnimHeader = m_CrouchStand.GetCurrentAnimHeader();
    }
    if (pAnimHeader) {
        uint32 lNrFrames = pAnimHeader->m_Frames;
        float fCycleTime = static_cast<float>(g_pSysInterface->FrameTime) * 25.0f;
        *pAnimPrc = fast_mod(fCycleTime / static_cast<float>(lNrFrames - 1), TIMETYPE(1.0f));
    }
    return pAnimHeader;
}

// 0x00350754: ZHM3MovementPrimaryMove::CheckShootPoseConditions (256 bytes)
bool ZHM3MovementPrimaryMove::CheckShootPoseConditions() {
    if (!Hitman()->IsAiming()) {
        return false;
    }
    if (Hitman()->IsInScopeMode()) {
        m_bShootPoseActive = false;
        return false;
    }
    if (!Hitman()->ZHM3WeaponsControl::IsFiringWeapon()) {
        return false;
    }
    ZItemWeapon *pWeapon = Hitman()->GetRHandWeapon();
    Hitman()->GetLHandItem();
    if (!pWeapon) {
        return false;
    }
    if (pWeapon->GetWeaponTemplate()->CanFireProjectiles()) {
        return true;
    }
    return false;
}

// 0x00350854: ZHM3MovementPrimaryMove::GetActiveWalkDefsList (128 bytes)
ZAnimVariationMoveset *ZHM3MovementPrimaryMove::GetActiveWalkDefsList() {
    ZAnimVariationMoveset *pMoveset = &m_NormalWalk;
    if (Hitman()->m_CurrentStatusExtended & STATUSEXT_CrouchSneaking) {
        pMoveset = &m_CrouchWalk;
    }
    if (!m_pPlayer->GetDialog()) {
        if (m_pPlayer->m_CurrentStatus & PLAYER_STATUS_Sneaking) {
            pMoveset = &m_SneakWalk;
        }
    }
    if (m_pPlayer->m_CurrentStatus & PLAYER_STATUS_DraggingBody) {
        pMoveset = &m_DragWalk;
    }
    return pMoveset;
}

// 0x003508d4: ZHM3MovementPrimaryMove::IsMoveBlocked (288 bytes)
bool ZHM3MovementPrimaryMove::IsMoveBlocked(const float *vToPreColi, const float *vToPostColi, const float *vFrom) {
    V3 p0;
    v3copy(p0, vFrom);
    p0[1] = 0.0f;
    V3 v0;
    vsub(v0, vToPreColi, p0);
    V3 v1;
    vsub(v1, vToPostColi, p0);
    float f0 = vlen(v0);
    float f1 = vlen(v1);
    if (f0 < 0.0001220703125f && f1 < 0.0001220703125f) {
        return false;
    }
    float fPrc = 0.0f;
    float fPrcMinForMovement = 0.2f;
    if (0.0001220703125f < f0) {
        fPrc = f1 / f0;
    }
    if (Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) {
        if (fPrc < fPrcMinForMovement) {
            return true;
        }
    }
    return false;
}

// 0x003509f4: ZHM3MovementPrimaryMove::GetAnims (2912 bytes)
void ZHM3MovementPrimaryMove::GetAnims() {
    ZMovementBaseMove::GetAnims();
    m_WalkForwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/ForwardLeft"));
    m_WalkForwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/ForwardRight"));
    m_WalkBackwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/BackwardsLeft"));
    m_WalkBackwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/BackwardsRight"));
    m_WalkBackward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Backwards"));
    m_WalkStairsUp.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Stairs_Up"));
    m_WalkStairsDown.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Stairs_Down"));
    m_WalkLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Left"));
    m_WalkRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Right"));
    m_WalkTurnLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Turn/Left_90"));
    m_WalkTurnRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Turn/Right_90"));
    m_NormalWalk.Add(&m_WalkForwardLeft, AT_FORWARDLEFT);
    m_NormalWalk.Add(&m_WalkForwardRight, AT_FORWARDRIGHT);
    m_NormalWalk.Add(&m_WalkBackwardLeft, AT_BACKWARDLEFT);
    m_NormalWalk.Add(&m_WalkBackwardRight, AT_BACKWARDRIGHT);
    m_RunForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Forward"));
    m_RunStrafeLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Left"));
    m_RunStrafeRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Right"));
    m_RunForwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Forward45Left"));
    m_RunForwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Forward45Right"));
    m_RunStop.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Stop"));
    m_RunBackwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Backward45Left"));
    m_RunBackwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Backward45Right"));
    m_RunBackward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Backwards"));
    m_RunTurnLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Turn/Left_90"));
    m_RunTurnRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Turn/Right_90"));
    m_RunStairsUp.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Stairs_Up"));
    m_RunStairsDown.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Stairs_Down"));
    m_SneakForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Forward"));
    m_SneakBackward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Backward"));
    m_SneakLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Left"));
    m_SneakRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Right"));
    m_SneakTurnLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("Sneak_Turn_Left"));
    m_SneakTurnRight.SetAnimHandle(m_pPlayer, FindAnimHandle("Sneak_Turn_Right"));
    m_SneakForwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Forward45Left"));
    m_SneakForwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Forward45Right"));
    m_SneakBackwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Backward45Right"));
    m_SneakBackwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Backward45Left"));
    m_SneakTurnRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Forward45Left"));
    m_SneakTurnLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Forward45Left"));
    m_SneakWalk.Add(&m_SneakForwardLeft, AT_FORWARDLEFT);
    m_SneakWalk.Add(&m_SneakForwardRight, AT_FORWARDRIGHT);
    m_SneakWalk.Add(&m_SneakBackwardRight, AT_BACKWARDRIGHT);
    m_SneakWalk.Add(&m_SneakBackwardLeft, AT_BACKWARDLEFT);
    FindAnimHandle("/Crouch/Forward");
    m_CrouchForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Forward"));
    m_CrouchTurnLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Forward"));
    m_CrouchTurnRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Forward"));
    m_CrouchStrafeLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Left"));
    m_CrouchStrafeRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Right"));
    m_CrouchBackwards.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Backward"));
    m_CrouchForwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Forward45Left"));
    m_CrouchForwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Forward45Right"));
    m_CrouchBackwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Backward45Right"));
    m_CrouchBackwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Backward45Left"));
    m_CrouchWalk.Add(&m_CrouchForward, AT_FORWARD);
    m_CrouchWalk.Add(&m_CrouchForwardLeft, AT_FORWARDLEFT);
    m_CrouchWalk.Add(&m_CrouchForwardRight, AT_FORWARDRIGHT);
    m_CrouchWalk.Add(&m_CrouchStrafeLeft, AT_LEFT);
    m_CrouchWalk.Add(&m_CrouchStrafeRight, AT_RIGHT);
    m_CrouchWalk.Add(&m_CrouchBackwards, AT_BACKWARD);
    m_CrouchWalk.Add(&m_CrouchBackwardRight, AT_BACKWARDRIGHT);
    m_CrouchWalk.Add(&m_CrouchBackwardLeft, AT_BACKWARDLEFT);
    m_DragForwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Forward45Left"));
    m_DragForwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Forward45Right"));
    m_DragBackwardRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Backward45Right"));
    m_DragBackwardLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Backward45Left"));
    m_DragTurnLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Forward45Left"));
    m_DragTurnRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Forward45Left"));
    ZAnimVariationHandle hDragStartForward = FindAnimHandle("/Drag/DragStartForward");
    m_DragStartForward.SetAnimHandle(m_pPlayer, hDragStartForward);
    m_DragWalk.Add(&m_DragForwardLeft, AT_FORWARDLEFT);
    m_DragWalk.Add(&m_DragForwardRight, AT_FORWARDRIGHT);
    m_DragWalk.Add(&m_DragBackwardRight, AT_BACKWARDRIGHT);
    m_DragWalk.Add(&m_DragBackwardLeft, AT_BACKWARDLEFT);
    m_NormalStand.SetAnimHandle(m_pPlayer, FindAnimHandle("Std_Pose"));
    m_AmbientStand.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Ambient/Do_Nothing"));
    m_DragStand.SetAnimHandle(m_pPlayer, FindAnimHandle("/Drag/Ambient"));
    m_CrouchStand.SetAnimHandle(m_pPlayer, FindAnimHandle("/Crouch/Ambient"));
    m_SneakStand.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Ambient"));
    m_AnimStandToCrouch.SetAnimHandle(m_pPlayer, FindAnimHandle("/Transitions/Crouch_to_stand"));
    m_AnimCrouchToStand.SetAnimHandle(m_pPlayer, FindAnimHandle("/Transitions/Stand_To_Crouch"));
    m_AnimRunStopForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Stop"));
    m_AnimRunStartForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Start_Forward"));
    m_AnimRunStartBackwards.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Start_Backward"));
    m_AnimRunStartLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Start_Left"));
    m_AnimRunStartRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Run/Start_Right"));
    m_AnimSneakStartForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Start_Forward"));
    m_AnimSneakStartBackwards.SetAnimHandle(m_pPlayer, FindAnimHandle("/Sneak/Start_Backward"));
    m_AnimShuffleForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Shuffle_Forward"));
    m_AnimShuffleLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Turn/Left_90"));
    m_AnimShuffleRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Turn/Right_90"));
    m_AnimShuffleBackward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Turn/Turn_Left_180"));
    m_AnimStandShootPose.SetAnimHandle(m_pPlayer, FindAnimHandle("/Weapon/ShootPoseGun"));
    SetupMovementBlends();
}

// 0x00351554: ZHM3MovementPrimaryMove::SetupMovementBlends (1632 bytes)
void ZHM3MovementPrimaryMove::SetupMovementBlends() {
    m_BlendNormalForward.InitAnims(&m_WalkForward, &m_RunForward);
    m_BlendNormalBackwards.InitAnims(&m_WalkBackward, &m_RunBackward);
    m_BlendNormalRight.InitAnims(&m_WalkRight, &m_RunStrafeRight);
    m_BlendNormalLeft.InitAnims(&m_WalkLeft, &m_RunStrafeLeft);
    m_BlendNormalTurnRight.InitAnims(&m_WalkTurnRight, &m_RunTurnRight);
    m_BlendNormalTurnLeft.InitAnims(&m_WalkTurnLeft, &m_RunTurnLeft);
    m_BlendNormalForwardRight.InitAnims(&m_WalkForwardRight, &m_RunForwardRight);
    m_BlendNormalForwardLeft.InitAnims(&m_WalkForwardLeft, &m_RunForwardLeft);
    m_BlendNormalBackwardRight.InitAnims(&m_WalkBackwardRight, &m_RunBackwardRight);
    m_BlendNormalBackwardLeft.InitAnims(&m_WalkBackwardLeft, &m_RunBackwardLeft);
    m_BlendNormalAmbient.InitAnims(&m_NormalStand, &m_NormalStand);
    m_BlendNormalStairsUp.InitAnims(&m_WalkStairsUp, &m_RunStairsUp);
    m_BlendNormalStairsDown.InitAnims(&m_WalkStairsDown, &m_RunStairsDown);
    m_BlendSneakForward.InitAnims(&m_CrouchForward, &m_SneakForward);
    m_BlendSneakBackward.InitAnims(&m_CrouchBackwards, &m_SneakBackward);
    m_BlendSneakRight.InitAnims(&m_CrouchStrafeRight, &m_SneakRight);
    m_BlendSneakLeft.InitAnims(&m_CrouchStrafeLeft, &m_SneakLeft);
    m_BlendSneakTurnRight.InitAnims(&m_CrouchTurnRight, &m_SneakTurnRight);
    m_BlendSneakTurnLeft.InitAnims(&m_CrouchTurnLeft, &m_SneakTurnLeft);
    m_BlendSneakForwardRight.InitAnims(&m_CrouchForwardRight, &m_SneakForwardRight);
    m_BlendSneakForwardLeft.InitAnims(&m_CrouchForwardLeft, &m_SneakForwardLeft);
    m_BlendSneakBackwardRight.InitAnims(&m_CrouchBackwardRight, &m_SneakBackwardRight);
    m_BlendSneakBackwardLeft.InitAnims(&m_CrouchBackwardLeft, &m_SneakBackwardLeft);
    m_BlendSneakAmbient.InitAnims(&m_CrouchStand, &m_SneakStand);
    m_BlendDragForward.InitAnims(&m_DragForward, &m_DragForward);
    m_BlendDragBackward.InitAnims(&m_DragBackward, &m_DragBackward);
    m_BlendDragRight.InitAnims(&m_DragRight, &m_DragRight);
    m_BlendDragLeft.InitAnims(&m_DragLeft, &m_DragLeft);
    m_BlendDragTurnRight.InitAnims(&m_DragTurnRight, &m_DragTurnRight);
    m_BlendDragTurnLeft.InitAnims(&m_DragTurnLeft, &m_DragTurnLeft);
    m_BlendDragForwardRight.InitAnims(&m_DragForwardRight, &m_DragForwardRight);
    m_BlendDragForwardLeft.InitAnims(&m_DragForwardLeft, &m_DragForwardLeft);
    m_BlendDragBackwardRight.InitAnims(&m_DragBackwardRight, &m_DragBackwardRight);
    m_BlendDragBackwardLeft.InitAnims(&m_DragBackwardLeft, &m_DragBackwardLeft);
    m_BlendDragAmbient.InitAnims(&m_DragStand, &m_DragStand);
    m_BlendMoveForward.Add(&m_BlendNormalForward, ZMoveBlendTypeList::eNormal);
    m_BlendMoveForward.Add(&m_BlendSneakForward, ZMoveBlendTypeList::eSneak);
    m_BlendMoveForward.Add(&m_BlendDragForward, ZMoveBlendTypeList::eDrag);
    m_BlendMoveBackward.Add(&m_BlendNormalBackwards, ZMoveBlendTypeList::eNormal);
    m_BlendMoveBackward.Add(&m_BlendSneakBackward, ZMoveBlendTypeList::eSneak);
    m_BlendMoveBackward.Add(&m_BlendDragBackward, ZMoveBlendTypeList::eDrag);
    m_BlendMoveRight.Add(&m_BlendNormalRight, ZMoveBlendTypeList::eNormal);
    m_BlendMoveRight.Add(&m_BlendSneakRight, ZMoveBlendTypeList::eSneak);
    m_BlendMoveRight.Add(&m_BlendDragRight, ZMoveBlendTypeList::eDrag);
    m_BlendMoveLeft.Add(&m_BlendNormalLeft, ZMoveBlendTypeList::eNormal);
    m_BlendMoveLeft.Add(&m_BlendSneakLeft, ZMoveBlendTypeList::eSneak);
    m_BlendMoveLeft.Add(&m_BlendDragLeft, ZMoveBlendTypeList::eDrag);
    m_BlendMoveTurnRight.Add(&m_BlendNormalTurnRight, ZMoveBlendTypeList::eNormal);
    m_BlendMoveTurnRight.Add(&m_BlendSneakTurnRight, ZMoveBlendTypeList::eSneak);
    m_BlendMoveTurnRight.Add(&m_BlendDragTurnRight, ZMoveBlendTypeList::eDrag);
    m_BlendMoveTurnLeft.Add(&m_BlendNormalTurnLeft, ZMoveBlendTypeList::eNormal);
    m_BlendMoveTurnLeft.Add(&m_BlendSneakTurnLeft, ZMoveBlendTypeList::eSneak);
    m_BlendMoveTurnLeft.Add(&m_BlendDragTurnLeft, ZMoveBlendTypeList::eDrag);
    m_BlendMoveForwardRight.Add(&m_BlendNormalForwardRight, ZMoveBlendTypeList::eNormal);
    m_BlendMoveForwardRight.Add(&m_BlendSneakForwardRight, ZMoveBlendTypeList::eSneak);
    m_BlendMoveForwardRight.Add(&m_BlendDragForwardRight, ZMoveBlendTypeList::eDrag);
    m_BlendMoveForwardLeft.Add(&m_BlendNormalForwardLeft, ZMoveBlendTypeList::eNormal);
    m_BlendMoveForwardLeft.Add(&m_BlendSneakForwardLeft, ZMoveBlendTypeList::eSneak);
    m_BlendMoveForwardLeft.Add(&m_BlendDragForwardLeft, ZMoveBlendTypeList::eDrag);
    m_BlendMoveBackwardRight.Add(&m_BlendNormalBackwardRight, ZMoveBlendTypeList::eNormal);
    m_BlendMoveBackwardRight.Add(&m_BlendSneakBackwardRight, ZMoveBlendTypeList::eSneak);
    m_BlendMoveBackwardRight.Add(&m_BlendDragBackwardRight, ZMoveBlendTypeList::eDrag);
    m_BlendMoveBackwardLeft.Add(&m_BlendNormalBackwardLeft, ZMoveBlendTypeList::eNormal);
    m_BlendMoveBackwardLeft.Add(&m_BlendSneakBackwardLeft, ZMoveBlendTypeList::eSneak);
    m_BlendMoveBackwardLeft.Add(&m_BlendDragBackwardLeft, ZMoveBlendTypeList::eDrag);
    m_BlendMoveAmbient.Add(&m_BlendNormalAmbient, ZMoveBlendTypeList::eNormal);
    m_BlendMoveAmbient.Add(&m_BlendSneakAmbient, ZMoveBlendTypeList::eSneak);
    m_BlendMoveAmbient.Add(&m_BlendDragAmbient, ZMoveBlendTypeList::eDrag);
    m_BlendMoveStairsUp.Add(&m_BlendNormalStairsUp, ZMoveBlendTypeList::eNormal);
    m_BlendMoveStairsUp.Add(&m_BlendSneakForward, ZMoveBlendTypeList::eSneak);
    m_BlendMoveStairsUp.Add(&m_BlendDragForward, ZMoveBlendTypeList::eDrag);
    m_BlendMoveStairsDown.Add(&m_BlendNormalStairsDown, ZMoveBlendTypeList::eNormal);
    m_BlendMoveStairsDown.Add(&m_BlendSneakForward, ZMoveBlendTypeList::eSneak);
    m_BlendMoveStairsDown.Add(&m_BlendDragForward, ZMoveBlendTypeList::eDrag);
}

// 0x00351bb4: ZHM3MovementFall::ZHM3MovementFall (88 bytes)
ZHM3MovementFall::ZHM3MovementFall(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_fHeight = 0.0f;
    m_bHasControl = false;
    m_bFalling = false;
    m_fFallingTime.secs = 0;
    m_fLandingTime.secs = 0;
    float *vMomentum = m_vInitialMomentum;
    vMomentum[0] = vMomentum[1] = vMomentum[2] = m_fHeight;
}

// 0x00351c10: ZHM3MovementFall::~ZHM3MovementFall (36 bytes)
ZHM3MovementFall::~ZHM3MovementFall() {}

// 0x00351c34: ZHM3MovementFall::~ZHM3MovementFall (52 bytes)

// 0x00351c68: ZHM3MovementFall::ClassInit2 (8 bytes)
void ZHM3MovementFall::ClassInit2() {}

// 0x00351c70: ZHM3MovementFall::GetAnims (156 bytes)
void ZHM3MovementFall::GetAnims() {
    ZMovementBase::GetAnims();
    m_pFallAnim = GetAnimHeaderFromVariation(FindAnimHandle("/Hero_Generic/Fall"));
    m_pLandAnim = GetAnimHeaderFromVariation(FindAnimHandle("/Hero_Generic/JumpLand"));
    m_pLandSoftAnim = GetAnimHeaderFromVariation(FindAnimHandle("/Hero_Generic/JumpLandSoft"));
}

// 0x00351d0c: ZHM3MovementFall::WantControl (388 bytes)
bool ZHM3MovementFall::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_bHasControl) {
        return true;
    }
    if (!Hitman()->GetGroundContact() && !Hitman()->IsOnGuide()) {
        if (!m_bFalling) {
            m_fHeight = p0[1];
            m_bFalling = true;
            vcopy(m_vInitialMomentum, vSpeed);
            m_vInitialMomentum[1] = 0.0f;
        } else if (m_fHeight < p0[1]) {
            m_fHeight = p0[1];
        }
        Hitman()->m_CurrentStatusExtended |= STATUSEXT_Falling;
        if (Hitman()->IsFiringWeapon()) {
            Hitman()->ResetFireWeapon();
        }
        if (Hitman()->IsAiming()) {
            Hitman()->RemoveAimTarget(0.0f, 0);
        }
        return true;
    }
    m_bFalling = false;
    Hitman()->m_CurrentStatusExtended &= ~STATUSEXT_Falling;
    return false;
}

// 0x00351e90: ZHM3MovementFall::GotControl (160 bytes)
void ZHM3MovementFall::GotControl() {
    float fDamageMultiplier = Hitman()->m_fFallingDamageMultiplier;
    m_fDamagePerMeter = fDamageMultiplier * Hitman()->m_fHitpointsMax / 230.0f;
    m_fFallingTime = FrameTime();
    m_bHMisGoingToDie = false;
    m_bLanding = false;
    m_fDamage = 0.0f;
    m_bHasControl = true;
}

// 0x00351f30: ZHM3MovementFall::TerminateControl (76 bytes)
bool ZHM3MovementFall::TerminateControl(bool bForce) {
    bool bCanTerminate = false;
    if (!m_bHasControl || (Hitman()->m_CurrentStatus & PLAYER_STATUS_Dead)) {
        bCanTerminate = true;
    }
    return bCanTerminate;
}

// 0x00351f7c: ZHM3MovementFall::CalcNewSpeed (524 bytes)
void ZHM3MovementFall::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    uint32 lStatus = Hitman()->m_CurrentStatus;
    Hitman();
    float fTurnSpeed = ZAbs(DegToRad(Hitman()->GetTurnSpeed()));
    vreset(vSpeed);
    vreset(vAngleSpeed);
    if (m_bFalling) {
        if (lStatus & PLAYER_STATUS_TurnLeft) {
            vAngleSpeed[1] = -fTurnSpeed;
        } else if (lStatus & PLAYER_STATUS_TurnRight) {
            vAngleSpeed[1] = fTurnSpeed;
        }
        if (lStatus & PLAYER_STATUS_StrafeLeft) {
            vadd(vSpeed, &m0[6]);
        } else if (lStatus & PLAYER_STATUS_StrafeRight) {
            vsub(vSpeed, &m0[6]);
        }
        bool bForward = lStatus & PLAYER_STATUS_Walking;
        if (bForward) {
            if (lStatus & PLAYER_STATUS_Backward) {
                vadd(vSpeed, m0);
            } else {
                vsub(vSpeed, m0);
            }
        }
        if (m_bLanding && (m_eLanding == ELANDHARD || m_eLanding == ELANDSOFT)) {
            vsetlen(vSpeed, 1.5f);
        } else {
            vsetlen(vSpeed, 4.0f);
        }
    }
}

// 0x00352188: ZHM3MovementFall::GetActiveAnim (1244 bytes)
float ZHM3MovementFall::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    if (m_bFalling) {
        if (Hitman()->GetGroundContact()) {
            m_bFalling = false;
            m_bLanding = true;
            m_fLandingTime = FrameTime();
            float fFallHeight = m_fHeight - vTo[1];
            float fFallDist = fFallHeight - 400.0f;
            if (fFallDist < 0.0f) {
                fFallDist = 0.0f;
            }
            float fDamage = m_fDamagePerMeter * fFallDist;
            if (0.0f < fDamage) {
                if (0.0f < Hitman()->m_fHitpoints - fDamage) {
                    Hitman()->TakeDamageBase(fDamage);
                } else {
                    m_bHMisGoingToDie = true;
                    m_fDamage = fDamage;
                }
                m_eLanding = ELANDHARD;
            } else {
                m_eLanding = fFallHeight >= 150.0f ? ELANDSOFT : ELANDNORMAL;
            }
            if (25.0f < fFallHeight) {
                if (fFallHeight < 100.0f) {
                    ActiveController()->StartHaptic(HE_BUMP_SMALL, 0.0f, 1.0f, false);
                } else if (fFallHeight < 300.0f) {
                    ActiveController()->StartHaptic(HE_BUMP_MEDIUM, 0.0f, 1.0f, false);
                } else {
                    ActiveController()->StartHaptic(HE_BUMP_LARGE, 0.0f, 1.0f, false);
                }
            }
            if (1.0f < fFallHeight) {
                Hitman()->PlayFootStep(ZLNKWHANDS::RIGHT);
            }
        }
    }
    if (m_bFalling) {
        if (m_fHeight < vTo[1]) {
            m_fHeight = vTo[1];
        }
        float fElapsed = FrameTime() - m_fFallingTime;
        *pAnim = m_pFallAnim;
        float FPS = 25.0f;
        float fNrFrames = 1.0f;
        if (m_pFallAnim) {
            fNrFrames = m_pFallAnim->m_Frames;
        }
        float fFrameNr = fNrFrames;
        if (fElapsed * FPS < fFrameNr) {
            fFrameNr = fElapsed * FPS;
        }
        return fFrameNr / FPS;
    } else {
        if (!m_bLanding) {
            return 0.0f;
        }
        if (m_eLanding == ELANDHARD) {
            *pAnim = m_pLandAnim;
        } else if (m_eLanding == ELANDSOFT) {
            *pAnim = m_pLandSoftAnim;
        } else if (m_eLanding == ELANDSTANDUP) {
            *pAnim = Hitman()->GetAnimHeaderFromHandleName("/Die/Die");
        } else {
            m_bHasControl = false;
            return Hitman()->GetLastAnimPrc();
        }
        float fElapsed = FrameTime() - m_fLandingTime;
        float FPS = 25.0f;
        float fNrFrames = 1.0f;
        if (*pAnim) {
            fNrFrames = (*pAnim)->m_Frames - 1;
        }
        if (fNrFrames < fElapsed * FPS && m_eLanding != ELANDSTANDUP) {
            if (m_bHMisGoingToDie) {
                m_eLanding = ELANDSTANDUP;
                m_fLandingTime = FrameTime();
            } else {
                m_bHasControl = false;
            }
        } else if (m_eLanding == ELANDSTANDUP) {
            if (4.0f < fElapsed * FPS) {
                Hitman()->TakeDamageBase(m_fDamage);
                m_bHasControl = false;
            }
        }
        float fPrc = (FPS / fNrFrames) * fElapsed;
        if (1.0f < fPrc) {
            fPrc = 1.0f;
        }
        return fPrc;
    }
}

// 0x00352664: ZHM3MovementFall::Move (216 bytes)
void ZHM3MovementFall::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    vscalar(vSpeed, powf(0.8f, DeltaTime() * 60.0f));
    CalcNewPosAndSpeed(mFrom, vFrom, mTo, vTo, vSpeed);
    CheckCollision(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x0035273c: ZHM3MovementFall::LoadSave (68 bytes)
void ZHM3MovementFall::LoadSave(ISerializerStream &stream, const bool bSaving) {
    int32 iLanding = m_eLanding;
    stream.Exchange("m_eLanding", iLanding);
    m_eLanding = static_cast<ELanding>(iLanding);
}

// 0x00352784: ZHM3MovementGuide::ZHM3MovementGuide (52 bytes)
ZHM3MovementGuide::ZHM3MovementGuide(ZHitman3 *pHitman, uint32 lType) : ZMovementGuide(pHitman, lType) {
    m_bLastWantControl = false;
}

// 0x003527b8: ZHM3MovementGuide::GotControl (36 bytes)
void ZHM3MovementGuide::GotControl() {
    static_cast<ZHitman3 *>(m_pPlayer)->SetStrafeModeActive(true);
    ZMovementGuide::GotControl();
}

// 0x003527dc: ZHM3MovementGuide::TerminateControl (36 bytes)
bool ZHM3MovementGuide::TerminateControl(bool bForce) {
    static_cast<ZHitman3 *>(m_pPlayer)->m_bStrafeModeActive = false;
    return ZMovementGuide::TerminateControl(bForce);
}

// 0x00352800: ZHM3MovementGuide::WantControl (40 bytes)
bool ZHM3MovementGuide::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    m_bLastWantControl = ZMovementGuide::WantControl(m0, p0, vSpeed);
    return m_bLastWantControl;
}

// 0x00352828: ZHM3MovementGuide::Move (40 bytes)
void ZHM3MovementGuide::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    static_cast<ZHitman3 *>(m_pPlayer)->m_CurrentStatus &= ~PLAYER_STATUS_Running;
    ZMovementGuide::Move(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x00352850: ZHM3MovementGuideToMatPos::ZHM3MovementGuideToMatPos (64 bytes)
ZHM3MovementGuideToMatPos::ZHM3MovementGuideToMatPos(ZHitman3 *pHitman, uint32 lType) : ZMovementBase(pHitman, lType) {
    m_bGuideActive = false;
    m_bUseSphereColi = true;
    m_bPosReached = false;
}

// 0x00352894: ZHM3MovementGuideToMatPos::~ZHM3MovementGuideToMatPos (36 bytes)
ZHM3MovementGuideToMatPos::~ZHM3MovementGuideToMatPos() {}

// 0x003528b8: ZHM3MovementGuideToMatPos::~ZHM3MovementGuideToMatPos (52 bytes)

// 0x003528ec: ZHM3MovementGuideToMatPos::WantControl (12 bytes)
bool ZHM3MovementGuideToMatPos::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    return m_bGuideActive != 0;
}

// 0x003528f8: ZHM3MovementGuideToMatPos::Move (200 bytes)
void ZHM3MovementGuideToMatPos::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    GetActiveAnimMovement(mFrom, vFrom, mTo, vTo);
    vsub(vSpeed, vTo, vFrom);
    if (m_bUseSphereColi) {
        CheckCollision(mFrom, vFrom, mTo, vTo, vSpeed);
    }
}

// 0x003529c0: ZHM3MovementGuideToMatPos::RemoveControl (16 bytes)
void ZHM3MovementGuideToMatPos::RemoveControl() {
    m_bGuideActive = false;
    m_bPosReached = true;
}

// 0x003529d0: ZHM3MovementGuideToMatPos::AnimEnd (32 bytes)
void ZHM3MovementGuideToMatPos::AnimEnd(Animation::ActiveAnimation *pBoneAnim) {
    if (m_pGuideAnim && pBoneAnim->header == m_pGuideAnim) {
        m_bGuideActive = false;
    }
}

// 0x003529f0: ZHM3MovementGuideToMatPos::LoadSave (408 bytes)
void ZHM3MovementGuideToMatPos::LoadSave(ISerializerStream &stream, const bool saving) {
    stream.Exchange("m_bGuideActive", m_bGuideActive);
    stream.Exchange("m_bUseSphereColi", m_bUseSphereColi);
    stream.Exchange("m_mTo", m_mTo);
    stream.Exchange("m_vTo", m_vTo);
    stream.Exchange("m_bPosReached", m_bPosReached);
    if (saving) {
        int32 i = 0;
        bool bFound = false;
        for (; i < 4; i++) {
            if (m_pPlayer->GetAnimationModel()->m_ActiveAnims[i].header == m_pGuideAnim) {
                stream.Exchange("GuideAnim", i);
                bFound = true;
                break;
            }
        }
        if (!bFound) {
            i = -1;
            stream.Exchange("GuideAnim", i);
        }
        stream.Exchange("n", i);
    } else {
        int32 i = 0;
        stream.Exchange("GuideAnim", i);
        if (i >= 0) {
            m_pGuideAnim = m_pPlayer->GetAnimationModel()->m_ActiveAnims[i].header;
        } else {
            m_pGuideAnim = 0;
        }
        int32 n = 0;
        stream.Exchange("n", n);
    }
}

// 0x00352b88: ZHM3MovementGuideToMatPos::GuideToMatPos (288 bytes)
bool ZHM3MovementGuideToMatPos::GuideToMatPos(float *mTo, float *vTo, Animation::Header *pAnimHeader, float fFrames) {
    m_bGuideActive = true;
    mcpy(m_mTo, mTo);
    v3copy(m_vTo, vTo);
    m_pGuideAnim = pAnimHeader;
    m_bPosReached = false;
    float fAnimFrames;
    if (fFrames <= 0.0f) {
        fAnimFrames = pAnimHeader->m_Frames - 1;
    } else {
        fAnimFrames = fFrames;
    }
    if (m_pPlayer->ActivateAnimSegment(m_pGuideAnim, ANIMCON_StopMatching | ANIMCON_Controlled | ANIMCON_NotifyMovement, 0.0f, fAnimFrames, 1.0f)) {
        m_pPlayer->SetActiveAnimDestination(m_mTo, m_vTo, fAnimFrames - 1.0f);
        return true;
    }
    m_bPosReached = true;
    m_bGuideActive = false;
    return false;
}

// 0x00352ca8: ZHM3MovementHumanShield::ZHM3MovementHumanShield (104 bytes)
ZHM3MovementHumanShield::ZHM3MovementHumanShield(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    GetAnims();
    m_bCenterHitmanToCamera = false;
    m_pTarget = 0;
}

// 0x00352d10: ZHM3MovementHumanShield::WantControl (392 bytes)
bool ZHM3MovementHumanShield::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (Hitman()->GetCurrentStatusExtended() & STATUSEXT_HumanShield) {
        bool bGroundContact = Hitman()->GetGroundContact();
        if (!bGroundContact) {
            V3 v0;
            M33 m0;
            vreset(v0);
            Hitman()->GetRootCenter(m0, v0);
            COLI coli;
            v3copy(coli.lp, v0);
            coli.m_bBothSides = true;
            zmath::vset(coli.ln, 0.0f, -180.0f, 0.0f);
            bGroundContact = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, true);
        }
        ZHM3Actor *pTarget = Hitman()->GetHumanShieldTarget();
        if (bGroundContact) {
            if (pTarget->GetActorState() == ZActor::ACTORSTATE_AWAKE) {
                return true;
            }
        } else {
            V3 v0;
            vreset(v0);
            Hitman()->GetRootPoint(v0);
            Hitman()->GetHumanShieldTarget()->OnPushed(v0, true, true);
        }
        return false;
    }
    return false;
}

// 0x00352e98: ZHM3MovementHumanShield::GotControl (184 bytes)
void ZHM3MovementHumanShield::GotControl() {
    m_pTarget = Hitman()->m_pHumanShieldTarget;
    m_fTargetAnimPrc = 0.0f;
    m_fAmbientAnimPrc = 0.0f;
    Hitman()->m_pCameraControl->PushDesiredCameraDist(HUMAN_SHIELD_CAMERA_DIST);
    Hitman()->SetMovePoolWeight(HUMAN_SHIELD_MOVE_POOL_WEIGHT);
    m_eStatus = eNormal;
    m_bTerminateResumeFromZombieState = true;
    ZHM3WeaponsControl &weaponsControl = *Hitman();
    SetHumanShieldAimMode(weaponsControl, true);
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
    bReloadActive = false;
}

// 0x00352f50: ZHM3MovementHumanShield::RemoveControl (248 bytes)
void ZHM3MovementHumanShield::RemoveControl() {
    Hitman()->m_pCameraControl->PopDesiredCameraDist();
    if (bReloadActive) {
        Hitman()->m_pCameraControl->PopDesiredCameraDist();
    }
    Hitman()->OnFirstPersonModeForceThirdPersonModeLeave();
    if (m_bTerminateResumeFromZombieState) {
        m_pTarget->SendCommand(ZMSG_ResumeFromZombie, 0, static_cast<ZGEOM *>(0));
    }
    Hitman()->SetMovePoolWeight(DEFAULT_MOVE_POOL_WEIGHT);
    ZHM3WeaponsControl &weaponsControl = *Hitman();
    weaponsControl.m_bHumanShieldAimModeActive = false;
    Hitman()->m_ttLastAttackTime = g_pSysInterface->FrameTime;
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
}

// 0x00353048: ZHM3MovementHumanShield::TerminateControl (124 bytes)
bool ZHM3MovementHumanShield::TerminateControl(bool bForce) {
    Hitman()->m_CurrentStatusExtended &= ~STATUSEXT_HumanShield;
    Hitman()->SetHumanShieldTarget(0);
    ZHM3WeaponsControl &weaponsControl = *Hitman();
    weaponsControl.m_bHumanShieldAimModeActive = false;
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
    return true;
}

// 0x003530c4: ZHM3MovementHumanShield::CalcNewSpeed (684 bytes)
void ZHM3MovementHumanShield::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    uint32 lStatus = Hitman()->m_CurrentStatus;
    Hitman();
    V3 vSpeedStrafe;
    vreset(vSpeed);
    vreset(vAngleSpeed);
    vreset(vSpeedStrafe);
    float fTurnSpeed = ZAbs(DegToRad(Hitman()->GetTurnSpeed()));
    m_pCurrentSettings = 0;
    if (lStatus & PLAYER_STATUS_TurnLeft) {
        m_pCurrentSettings = &m_TurnLeft;
        vAngleSpeed[1] = -fTurnSpeed;
    } else if (lStatus & PLAYER_STATUS_TurnRight) {
        vAngleSpeed[1] = fTurnSpeed;
        m_pCurrentSettings = &m_TurnRight;
    }
    if (lStatus & PLAYER_STATUS_StrafeLeft) {
        m_pCurrentSettings = &m_WalkLeft;
        vadd(vSpeedStrafe, &m0[6]);
    } else if (lStatus & PLAYER_STATUS_StrafeRight) {
        m_pCurrentSettings = &m_WalkRight;
        vsub(vSpeedStrafe, &m0[6]);
    }
    bool bForward = lStatus & PLAYER_STATUS_Walking;
    if (bForward) {
        if (lStatus & PLAYER_STATUS_Backward) {
            m_pCurrentSettings = &m_WalkBackward;
            vadd(vSpeedStrafe, m0);
        } else {
            m_pCurrentSettings = Hitman()->IsAiming() ? &m_AnimAimWalkForward : &m_WalkForward;
            vsub(vSpeedStrafe, m0);
        }
    }
    if (!(lStatus & (PLAYER_STATUS_StrafeLeft | PLAYER_STATUS_StrafeRight | PLAYER_STATUS_TurnLeft | PLAYER_STATUS_TurnRight)) && !static_cast<bool>(lStatus & PLAYER_STATUS_Walking)) {
        m_pCurrentSettings = &m_StandAmbient;
    }
    if (Hitman()->IsFirstPersonCamera()) {
        v3copy(vSpeed, vSpeedStrafe);
    } else {
        v3copy(vSpeed, Hitman()->m_vMoveSpeed);
    }
    float fUseSpeed = 1.0f;
    if (m_pCurrentSettings) {
        fUseSpeed = m_pCurrentSettings->m_fSpeed * 1.1999999f;
    }
    vsetlen(vSpeed, fUseSpeed);
}

// 0x00353370: ZHM3MovementHumanShield::GetActiveAnim (1000 bytes)
float ZHM3MovementHumanShield::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo,
    const float *vTo, int32 &iControl) {
    float fAnimPrc;
    Animation::Header *pAnimTarget;
    switch (m_eStatus) {
    case eKnockout:
        Hitman()->SetHumanShieldAimModeActive(false);
        *pAnim = m_AnimKnockoutTarget.GetCurrentAnimHeader();
        m_fAnimPrc += DeltaTime() * 25.0f / ((*pAnim)->m_Frames - 1.0f);
        if (m_fAnimPrc >= 1.0f) {
            m_eStatus = eNormal;
            Hitman()->m_CurrentStatusExtended &= ~STATUSEXT_HumanShield;
            Hitman()->SetHumanShieldTarget(0);
            m_pTarget->SendCommand(ZMSG_ActorUnconscious, 0, static_cast<ZGEOM *>(0));
        }
        pAnimTarget = m_pTarget->GetAnimHumanShieldKnockout();
        m_pTarget->ResetFrameAnims();
        m_pTarget->SetBoneFrameBlend(pAnimTarget, m_fAnimPrc, pAnimTarget->m_BlendFrames * 0.04f, false, 0);
        return m_fAnimPrc;
    case eEnterAim:
    case eExitAim:
    case eStandAim:
    case eTurnLeftAim:
    case eTurnRightAim:
        return GetActiveAnimAimMode(pAnim, mFrom, vFrom, mTo, vTo, iControl);
    case eReloadDown:
    case eReload:
    case eReloadUp:
        return GetActiveAnimReload(pAnim, mFrom, vFrom, mTo, vTo, iControl);
    default:
        break;
    }
    if (!m_pCurrentSettings) {
        return 0.0f;
    }
    *pAnim = m_pCurrentSettings->GetCurrentAnimHeader();
    if (*pAnim == m_TurnLeft.GetCurrentAnimHeader() || *pAnim == m_TurnRight.GetCurrentAnimHeader()) {
        m_fAnimPrc += ZAbs(DegToRad(Hitman()->GetTurnSpeed())) * g_HumanShieldAS;
        m_fAnimPrc = fast_mod(m_fAnimPrc, 1.0f);
        if (m_fAnimPrc < 0.0f) {
            m_fAnimPrc += 1.0f;
        }
    } else {
        CalcMovementAnimPrc(*pAnim, m_pCurrentSettings->m_vCycleDir, mFrom, vFrom, mTo, vTo);
    }
    fAnimPrc = m_fAnimPrc;
    if (*pAnim == m_WalkForward.GetCurrentAnimHeader() || *pAnim == m_AnimAimWalkForward.GetCurrentAnimHeader()) {
        pAnimTarget = m_pTarget->GetAnimHumanShieldWalkForward();
    } else if (*pAnim == m_WalkBackward.GetCurrentAnimHeader()) {
        pAnimTarget = m_pTarget->GetAnimHumanShieldWalkBackward();
    } else if (*pAnim == m_TurnLeft.GetCurrentAnimHeader()) {
        pAnimTarget = m_pTarget->GetAnimHumanShieldTurnLeft();
    } else if (*pAnim == m_TurnRight.GetCurrentAnimHeader()) {
        pAnimTarget = m_pTarget->GetAnimHumanShieldTurnRight();
    } else if (*pAnim == m_WalkRight.GetCurrentAnimHeader()) {
        pAnimTarget = m_pTarget->GetAnimHumanShieldWalkRight();
    } else if (*pAnim == m_WalkLeft.GetCurrentAnimHeader()) {
        pAnimTarget = m_pTarget->GetAnimHumanShieldWalkLeft();
    } else {
        m_fAmbientAnimPrc += DeltaTime() * 25.0f / ((*pAnim)->m_Frames - 1.0f);
        m_fAmbientAnimPrc = fast_mod(m_fAmbientAnimPrc, 1.0f);
        pAnimTarget = m_pTarget->GetAnimHumanShieldAmbient();
        fAnimPrc = m_fAmbientAnimPrc;
    }
    m_pTarget->ResetFrameAnims();
    if (pAnimTarget) {
        m_pTarget->SetBoneFrameBlend(pAnimTarget, fAnimPrc, pAnimTarget->m_BlendFrames * 0.04f, false, 0);
    }
    return fAnimPrc;
}

// 0x00353758: ZHM3MovementHumanShield::GetActiveAnimAimMode (796 bytes)
float ZHM3MovementHumanShield::GetActiveAnimAimMode(Animation::Header **pAnim, const float *, const float *, const float *,
    const float *, int32 &) {
    Animation::Header *pAnimTarget = 0;
    float fFramesPassed = DeltaTime() * 25.0f;
    bool bMoving = (Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_RunMovement) != 0;
    switch (m_eStatus) {
    case eEnterAim:
        *pAnim = m_pAnimEnterAimMode;
        pAnimTarget = m_pTarget->GetAnimHumanShieldAimEnter();
        m_fAnimPrc += fFramesPassed / ((*pAnim)->m_Frames - 1.0f);
        if (m_fAnimPrc >= 1.0f) {
            m_fAnimPrc = 1.0f;
            m_eStatus = eStandAim;
            Hitman()->SetHumanShieldAimModeActive(true);
        }
        break;
    case eExitAim: {
        *pAnim = m_pAnimEnterAimMode;
        float fDeltaPrc = fFramesPassed / ((*pAnim)->m_Frames - 1.0f);
        if (bMoving) {
            m_fAnimPrc -= fDeltaPrc;
        } else {
            m_fAnimPrc += fDeltaPrc;
        }
        pAnimTarget = m_pTarget->GetAnimHumanShieldAimEnter();
        if (m_fAnimPrc >= 1.0f) {
            m_fAnimPrc = 1.0f;
            m_eStatus = eStandAim;
            Hitman()->SetHumanShieldAimModeActive(true);
        } else if (m_fAnimPrc <= 0.0f) {
            m_fAnimPrc = 0.0f;
            m_eStatus = eNormal;
            Hitman()->SetHumanShieldAimModeActive(false);
        }
        break;
    }
    case eStandAim:
        m_fAnimPrc = 1.0f;
        *pAnim = m_pAnimExitAimMode;
        pAnimTarget = m_pTarget->GetAnimHumanShieldAimEnter();
        break;
    case eTurnLeftAim:
    case eTurnRightAim:
        *pAnim = m_eStatus == eTurnLeftAim ? m_AnimAimTurnLeft.GetCurrentAnimHeader() : m_AnimAimTurnRight.GetCurrentAnimHeader();
        pAnimTarget = m_eStatus == eTurnLeftAim ? m_pTarget->GetAnimHumanShieldTurnLeft() : m_pTarget->GetAnimHumanShieldTurnRight();
        m_fAnimPrc += ZAbs(DegToRad(Hitman()->GetTurnSpeed())) * g_HumanShieldAS;
        if (m_fAnimPrc > (*pAnim)->m_Frames - 1) {
            m_fAnimPrc = (*pAnim)->m_Frames - 1;
        }
        if (m_fAnimPrc >= 1.0f) {
            m_fAnimPrc = 1.0f;
            m_eStatus = eStandAim;
        }
        break;
    }
    if (m_eStatus != eStandAim) {
        m_pTarget->ResetFrameAnims();
        m_pTarget->SetBoneFrameBlend(pAnimTarget, m_fAnimPrc, pAnimTarget->m_BlendFrames * 0.04f, false, 0);
    }
    return m_fAnimPrc;
}

// 0x00353a74: ZHM3MovementHumanShield::ActivateReload (136 bytes)
void ZHM3MovementHumanShield::ActivateReload() {
    switch (m_eStatus) {
    case eNormal:
    case eStandAim:
    case eTurnLeftAim:
    case eTurnRightAim:
        m_fAnimPrc = 0.0f;
        m_eStatus = eReloadDown;
        ZHM3WeaponsControl &weapons = *Hitman();
        weapons.m_bHumanShieldAimModeActive = false;
        Hitman()->m_pCameraControl->PushDesiredCameraDist(150.0f);
        bReloadActive = true;
        break;
    }
}

// 0x00353afc: ZHM3MovementHumanShield::GetActiveAnimReload (692 bytes)
float ZHM3MovementHumanShield::GetActiveAnimReload(Animation::Header **pAnim, const float *, const float *, const float *,
    const float *, int32 &) {
    Animation::Header *pAnimTarget;
    switch (m_eStatus) {
    case eReloadDown:
        *pAnim = m_pAnimReloadDown;
        pAnimTarget = m_pTarget->GetAnimHumanShieldReloadDown();
        break;
    case eReload:
        pAnimTarget = m_pTarget->GetAnimHumanShieldReloadDown();
        m_pTarget->ResetFrameAnims();
        m_pTarget->SetBoneFrameBlend(pAnimTarget, 0.99987793f, pAnimTarget->m_BlendFrames * 0.04f, false, 0);
        if (Hitman()->CurrentLnkActionId() != LNKACTION_ReloadItem) {
            m_eStatus = eReloadUp;
            m_fAnimPrc = 0.0f;
            return 0.99987793f;
        }
        *pAnim = m_pAnimReloadAmbient;
        break;
    case eReloadUp:
        *pAnim = m_pAnimReloadUp;
        pAnimTarget = m_pTarget->GetAnimHumanShieldReloadUp();
        break;
    }
    m_fAnimPrc += DeltaTime() * 25.0f / ((*pAnim)->m_Frames - 1.0f);
    if (m_fAnimPrc >= 1.0f) {
        switch (m_eStatus) {
        case eReloadDown: {
            m_eStatus = eReload;
            ZItemWeapon *pWeapon = Hitman()->GetRHandWeapon();
            Hitman()->CheckReloadWeapon(pWeapon, true);
            m_fAnimPrc = 0.99987793f;
            break;
        }
        case eReload:
            m_fAnimPrc = fast_mod(m_fAnimPrc, 1.0f);
            break;
        case eReloadUp: {
            m_eStatus = eNormal;
            m_fAnimPrc = 0.99987793f;
            Hitman()->m_pCameraControl->PopDesiredCameraDist();
            ZHM3WeaponsControl &weaponsControl = *Hitman();
            SetHumanShieldAimMode(weaponsControl, true);
            bReloadActive = false;
            break;
        }
        }
    }
    if (m_eStatus != eReload) {
        m_pTarget->ResetFrameAnims();
        m_pTarget->SetBoneFrameBlend(pAnimTarget, m_fAnimPrc, pAnimTarget->m_BlendFrames * 0.04f, false, 0);
    }
    return m_fAnimPrc;
}

// 0x00353db0: ZHM3MovementHumanShield::UpdateCrossHairStatus (128 bytes)
void ZHM3MovementHumanShield::UpdateCrossHairStatus() {
    switch (m_eStatus) {
    case eExitAim:
    case eKnockout:
    case eReloadDown:
    case eReload:
    case eReloadUp: {
        GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
        ZHM3WeaponsControl &weaponsControl = *Hitman();
        weaponsControl.m_bHumanShieldAimModeActive = false;
        break;
    }
    case eNormal:
    case eEnterAim:
    case eStandAim:
    case eTurnLeftAim:
    case eTurnRightAim:
        GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
        break;
    }
}

// 0x00353e30: ZHM3MovementHumanShield::Move (448 bytes)
void ZHM3MovementHumanShield::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    UpdateCrossHairStatus();
    switch (m_eStatus) {
    case eNormal:
        ZMovementBaseMove::Move(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    case eStandAim:
    case eTurnLeftAim:
    case eTurnRightAim:
        MoveHumanShieldAim(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    case eKnockout:
        MoveHumanShieldKnockout(mFrom, vFrom, mTo, vTo, vSpeed);
        return;
    case eEnterAim:
    case eExitAim:
    case eReloadDown:
    case eReload:
    case eReloadUp:
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        break;
    }
    ZHM3Actor *pTarget = Hitman()->GetHumanShieldTarget();
    M33 m0;
    V3 p0;
    mreset(m0);
    mcpy(m0, mTo);
    v3copy(p0, vTo);
    vaddscalar(p0, mTo, -0.0f);
    SubCenterHeight(p0);
    pTarget->MoveToMatPos(m0, p0);
    pTarget->GetBoid()->m_Tracker = ZVector3f(p0);
}

// 0x00353ff4: ZHM3MovementHumanShield::MoveHumanShieldAim (844 bytes)
void ZHM3MovementHumanShield::MoveHumanShieldAim(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    float fFramesPassed = DeltaTime() * 25.0f;
    V3 vCamera;
    if (((Hitman()->m_CurrentStatus & PLAYER_STATUS_MASK_RunMovement) != 0 && m_eStatus == eStandAim) || m_eStatus == eExitAim) {
        ZHM3WeaponsControl &weapons = *Hitman();
        weapons.m_bHumanShieldAimModeActive = false;
        m_eStatus = eExitAim;
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        return;
    }
    ZHM3CameraBase *pCurrentCamera = Hitman()->m_pCameraControl->GetCurrentCamera();
    if (!pCurrentCamera) {
        return;
    }
    pCurrentCamera->GetCameraRotVector(vCamera);
    vCamera[1] = 0.0f;
    switch (m_eStatus) {
    case eStandAim:
        if (!m_bCenterHitmanToCamera) {
            V3 vHitman;
            v3copy(vHitman, mFrom);
            vHitman[1] = 0.0f;
            float fAngle = RadToDeg(safe_acos(ZDot(vCamera, vHitman)));
            if (fAngle > 90.0f) {
                m_bCenterHitmanToCamera = true;
            }
            mcpy(mTo, mFrom);
        }
        break;
    case eTurnLeftAim:
    case eTurnRightAim: {
        AnimHeader *pTurnAnim = m_eStatus == eTurnLeftAim ? m_AnimAimTurnLeft.m_pLastAnimHeader : m_AnimAimTurnRight.m_pLastAnimHeader;
        GetGroundMovement(pTurnAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
        break;
    }
    }
    if (m_bCenterHitmanToCamera) {
        V3 v0;
        V3 v1;
        V3 v2;
        float fMaxTurnAngle = fFramesPassed * 0.34906581f;
        v3copy(v1, mFrom);
        v3copy(v2, vCamera);
        vangpul(v0, v1, v2, fMaxTurnAngle);
        v0[1] = 0.0f;
        createmat(mTo, v0, 0);
        NormalizeMat(mTo);
        float fAngle = RadToDeg(safe_acos(ZDot(vCamera, mTo)));
        if (fAngle < 5.0f) {
            m_bCenterHitmanToCamera = false;
        }
    }
    v3copy(vTo, vFrom);
}

// 0x00354340: ZHM3MovementHumanShield::MoveHumanShieldKnockout (76 bytes)
void ZHM3MovementHumanShield::MoveHumanShieldKnockout(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    Animation::Header *pAnim = m_AnimKnockoutTarget.m_pLastAnimHeader;
    GetGroundMovement(pAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
}

// 0x0035438c: ZHM3MovementHumanShield::GetAnims (544 bytes)
void ZHM3MovementHumanShield::GetAnims() {
    m_WalkForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Walk_Forward"));
    m_WalkBackward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Walk_Backwards"));
    m_WalkLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Walk_Left"));
    m_WalkRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Walk_Right"));
    m_TurnLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Turn_Left_90"));
    m_TurnRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Turn_Right_90"));
    m_StandAmbient.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Ambient"));
    m_AnimAimWalkForward.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Walk_Forward"));
    m_AnimAimTurnRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Turn_Right_90"));
    m_AnimAimTurnLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/Turn_Left_90"));
    m_AnimKnockoutTarget.SetAnimHandle(m_pPlayer, FindAnimHandle("/Human_Shield/KnockOut"));
    m_pAnimEnterAimMode = Hitman()->GetAnimHeaderFromHandleName("/Human_Shield/Aim_Start");
    m_pAnimExitAimMode = Hitman()->GetAnimHeaderFromHandleName("/Human_Shield/Aim_Start");
    m_pAnimReloadDown = Hitman()->GetAnimHeaderFromHandleName("/Human_Shield/Reload_Down");
    m_pAnimReloadUp = Hitman()->GetAnimHeaderFromHandleName("/Human_Shield/Reload_Up");
    m_pAnimReloadAmbient = Hitman()->GetAnimHeaderFromHandleName("/Human_Shield/Reload_Ambient");
}

// 0x003545ac: ZHM3MovementHumanShield::LoadSave (68 bytes)
void ZHM3MovementHumanShield::LoadSave(ISerializerStream &stream, const bool bSaving) {
    int32 iStatus = m_eStatus;
    stream.Exchange("m_eStatus", iStatus);
    m_eStatus = static_cast<EStatus>(iStatus);
}

// 0x003545f0: ZHM3MovementGuideTools::ZHM3MovementGuideTools (68 bytes)
ZHM3MovementGuideTools::ZHM3MovementGuideTools() {
    m_pHitman = GetHM3GameData()->GetHitman();
    vreset(m_vHitmanLastSpeed);
    m_pActiveGuide = 0;
    m_pPreviousGuide = 0;
}

// 0x00354638: ZHM3MovementGuideTools::GetNearbyGuide (28 bytes)
ZHM3HitmanMovementGuide *ZHM3MovementGuideTools::GetNearbyGuide(V3 &vPosition, ZHM3HitmanMovementGuide::EHM3GuideType eType, float fMaxDistance, float fMaxAngle, V3 &p0, ZHM3HitmanMovementGuide *pNotCurrentGuide) {
    return m_pHitman->m_pMovementGuideList->GetNearbyGuide(vPosition, eType, fMaxDistance, fMaxAngle, p0, pNotCurrentGuide);
}

// 0x00354658: ZHM3MovementGuideTools::IsPlayerMovingStoodStill (152 bytes)
bool ZHM3MovementGuideTools::IsPlayerMovingStoodStill(ZHitman3 *pHitman, const float *vSpeed) {
    float *vLastSpeed = m_vHitmanLastSpeed;
    if (vlen2(vLastSpeed) > 0.0001220703125f) {
        float x = vSpeed[0];
        float y = vSpeed[1];
        float z = vSpeed[2];
        vLastSpeed[0] = x;
        vLastSpeed[1] = y;
        vLastSpeed[2] = z;
        return false;
    }
    return IsPlayerMoving(pHitman, vSpeed);
}

// 0x003546f0: ZHM3MovementGuideTools::IsPlayerMoving (100 bytes)
bool ZHM3MovementGuideTools::IsPlayerMoving(ZHitman3 *pHitman, const float *vSpeed) {
    float *vLastSpeed = m_vHitmanLastSpeed;
    float x = vSpeed[0];
    float y = vSpeed[1];
    float z = vSpeed[2];
    V3 vHorizontalSpeed;
    vHorizontalSpeed[0] = x;
    vLastSpeed[0] = x;
    vHorizontalSpeed[2] = z;
    vLastSpeed[1] = y;
    vLastSpeed[2] = z;
    vHorizontalSpeed[1] = 0.0f;
    if (vlen2(vHorizontalSpeed) < 0.0001220703125f) {
        return false;
    }
    return true;
}

// 0x00354758: ZHM3MovementGuideTools::IsPlayerMovingTowardsGuide (472 bytes)
bool ZHM3MovementGuideTools::IsPlayerMovingTowardsGuide(V3 &vNearestGuidePos, float fCosAngleMax, bool bCanMountIn1stPersonBacking) {
    V3 vMoveSpeed;
    if (!m_pHitman->GetGroundContact()) {
        return false;
    }
    vcopy(vMoveSpeed, m_pHitman->GetMoveSpeed());
    if (vlen(vMoveSpeed) < FRAME_EPSILON) {
        return false;
    }
    if ((m_pHitman->IsFirstPersonCamera() || m_pHitman->IsInScopeMode()) && !bCanMountIn1stPersonBacking) {
        static const float fCosAngle45 = 0.70710677f;
        static const float fCosAngle85 = 0.0871557f;
        V3 v0;
        zmath::vset(v0, 0.0f, 0.0f, 1.0f);
        m_pHitman->CameraControl()->m_pBaseGeom->GetRootVect(v0);
        v0[1] = 0.0f;
        if (ZDot(v0, vMoveSpeed) < fCosAngle85) {
            return false;
        }
    }
    V3 p3;
    vset(p3, 0.0f, 0.0f, 0.0f);
    m_pHitman->GetRootPoint(p3);
    vsub(p3, p3, vNearestGuidePos);
    p3[1] = 0.0f;
    vneg(p3);
    vnorm(p3);
    if (ZDot(p3, vMoveSpeed) < fCosAngleMax) {
        return false;
    }
    return true;
}

// 0x00354934: ZHM3MovementGuideTools::CheckMoveToNewGuide (224 bytes)
ZHM3HitmanMovementGuide *ZHM3MovementGuideTools::CheckMoveToNewGuide(V3 &vOffset, float fTriggerDist) {
    V3 vPosition;
    V3 vLocalPosition;
    float x = vOffset[0];
    float y = vOffset[1];
    float z = vOffset[2];
    vPosition[0] = x;
    vPosition[1] = y;
    vPosition[2] = z;
    m_pHitman->GetRootPoint(vPosition);
    ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vPosition, ZHM3HitmanMovementGuide::eAnyGuide, fTriggerDist, 45.0f, vLocalPosition, m_pActiveGuide);
    if (pGuide) {
        v3copy(vLocalPosition, vPosition);
        pGuide->WorldToGuidePos(vLocalPosition);
        if (pGuide->IsLocalGuidePosValid(vLocalPosition, 5.0f)) {
            return pGuide;
        }
    }
    return 0;
}

// 0x00354a14: ZHM3MovementGuideTools::SetActiveGuide (24 bytes)
void ZHM3MovementGuideTools::SetActiveGuide(ZHM3HitmanMovementGuide *pGuide) {
    m_pPreviousGuide = m_pActiveGuide;
    m_pActiveGuide = pGuide;
}

// 0x00354a2c: ZHM3MovementGuideTools::SetActiveGuideFromTo (108 bytes)
void ZHM3MovementGuideTools::SetActiveGuideFromTo(ZHM3HitmanMovementGuide *pGuide, float *mTo, float *vTo, const float *mFrom, const float *vFrom) {
    SetActiveGuide(pGuide);
    mcpy(mTo, mFrom);
    float x = vFrom[0];
    float y = vFrom[1];
    float z = vFrom[2];
    vTo[0] = x;
    vTo[1] = y;
    vTo[2] = z;
}

// 0x00354a98: ZHM3MovementGuideTools::AttachToGuidePlayAnimMatPos (112 bytes)
void ZHM3MovementGuideTools::AttachToGuidePlayAnimMatPos(ZHM3HitmanMovementGuide *pGuide, Animation::Header *pAnim, float *mTo, float *vTo, const float *mFrom, const float *vFrom, float *mDest, float *vDest) {
    V3 s0;
    AttachToGuidePlayAnim(pGuide, pAnim, mTo, vTo, mFrom, vFrom);
    m_pHitman->SetActiveAnimDestination(mDest, vDest, pAnim->m_Frames - 1);
}

// 0x00354b08: ZHM3MovementGuideTools::AttachToGuidePlayAnim (140 bytes)
void ZHM3MovementGuideTools::AttachToGuidePlayAnim(ZHM3HitmanMovementGuide *pGuide, Animation::Header *pAnim, float *mTo, float *vTo, const float *mFrom, const float *vFrom) {
    m_pHitman->ActivateAnim(pAnim, ANIMCON_StopMatching);
    SetActiveGuideFromTo(pGuide, mTo, vTo, mFrom, vFrom);
}

// 0x00354b94: ZHM3MovementGuideTools::IsPlayerMovingInDirection (200 bytes)
bool ZHM3MovementGuideTools::IsPlayerMovingInDirection(V3 &v0, float fCosAngleMax) {
    V3 vMoveSpeed;
    vcopy(vMoveSpeed, m_pHitman->GetMoveSpeed());
    if (vlen(vMoveSpeed) < FRAME_EPSILON) {
        return false;
    }
    V3 v1;
    vcopy(v1, v0);
    vnorm(v1);
    vnorm(vMoveSpeed);
    return fCosAngleMax <= ZDot(v1, vMoveSpeed);
}

// 0x00354c5c: ZHM3MovementGuideTools::InitGuideEnter (36 bytes)
void ZHM3MovementGuideTools::InitGuideEnter() {
    m_pHitman->SetMovePoolWeight(2.0f);
}

// 0x00354c80: ZHM3MovementGuideTools::InitGuideLeave (36 bytes)
void ZHM3MovementGuideTools::InitGuideLeave() {
    m_pHitman->SetMovePoolWeight(1.0f);
}

// 0x00354ca4: ZHM3MovementGuideTools::LoadObject (164 bytes)
void ZHM3MovementGuideTools::LoadObject(IInputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        uint32 ref;
        stream.Exchange("m_pActiveGuide", ref);
        m_pActiveGuide = static_cast<ZHM3HitmanMovementGuide *>(ZGEOM::RefToPtr(ref));
        stream.Exchange("m_pPreviousGuide", ref);
        m_pPreviousGuide = static_cast<ZHM3HitmanMovementGuide *>(ZGEOM::RefToPtr(ref));
        stream.Exchange("m_vHitmanLastSpeed", m_vHitmanLastSpeed);
    }
}

// 0x00354d48: ZHM3MovementGuideTools::SaveObject (228 bytes)
void ZHM3MovementGuideTools::SaveObject(IOutputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        float *vLastSpeed = m_vHitmanLastSpeed;
        uint32 activeGuideRef = m_pActiveGuide->GetRef();
        stream.Exchange(stream.GetToken("m_pActiveGuide"), activeGuideRef);
        uint32 previousGuideRef = m_pPreviousGuide->GetRef();
        stream.Exchange(stream.GetToken("m_pPreviousGuide"), previousGuideRef);
        stream.ExchangeArray(stream.GetToken("m_vHitmanLastSpeed"), vLastSpeed, 3);
    }
}

// 0x00354e2c: ZHM3MovementClimbWall::ZHM3MovementClimbWall (216 bytes)
ZHM3MovementClimbWall::ZHM3MovementClimbWall(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    float *vGuidePos = m_vCurrentGuidePos;
    vreset(vGuidePos);
    m_pCurrentSettings = 0;
    m_eClimbStatus = eOffGuide;
    m_eMovementStatus = eIdle;
}

// 0x00354f04: ZHM3MovementClimbWall::ClassInit2 (8 bytes)
void ZHM3MovementClimbWall::ClassInit2() {}

// 0x00354f0c: ZHM3MovementClimbWall::GotControl (392 bytes)
void ZHM3MovementClimbWall::GotControl() {
    StartGuideHaptic();
    m_pPlayer->m_CurrentStatus |= PLAYER_STATUS_AttachedToGuide;
    Hitman()->DisableCollision();
    Hitman()->SetStrafeModeActive(true);
    Hitman()->m_pCameraControl->SetVerticalSpringActive(true);
    Hitman()->DragBody(0);
    Hitman()->OnClimbGuideEnter();
    Hitman()->m_bMountingWallFromBelow = false;
    InitGuideEnter();
    if (m_eClimbStatus == eFirstFrameMounting || m_eClimbStatus == eMountFromLedge) {
        m_fAnimPrc = 0.0f;
        InitAnimGroundMovement(0, 0.0f);
        m_eMovementStatus = eIdle;
        m_pCurrentSettings = &m_pClimbDown;
        if (m_eClimbStatus == eMountFromLedge) {
            Hitman()->m_pCameraControl->PushCameraMode(ZHM3Camera::e3rdPersonCamera);
            Hitman()->m_bCameraToggleAllowed = false;
            m_eClimbStatus = eFirstFrameMounting;
            m_fAnimPrc = 0.3f;
        }
    }
}

// 0x00355094: ZHM3MovementClimbWall::TerminateControl (192 bytes)
bool ZHM3MovementClimbWall::TerminateControl(bool bForce) {
    StartGuideHaptic();
    m_pPlayer->m_CurrentStatus &= ~PLAYER_STATUS_AttachedToGuide;
    Hitman()->EnableCollision();
    Hitman()->m_bStrafeModeActive = false;
    m_eClimbStatus = eOffGuide;
    m_eMovementStatus = eIdle;
    m_pCurrentSettings = 0;
    Hitman()->OnClimbGuideLeave();
    return true;
}

// 0x00355154: ZHM3MovementClimbWall::RemoveControl (92 bytes)
void ZHM3MovementClimbWall::RemoveControl() {
    Hitman()->m_pCameraControl->SetVerticalSpringActive(false);
    Hitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    Hitman()->m_bCameraToggleAllowed = true;
    InitGuideLeave();
}

// 0x003551b0: ZHM3MovementClimbWall::WantControl (1072 bytes)
bool ZHM3MovementClimbWall::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_pActiveGuide != 0) {
        if (m_pActiveGuide->m_eGuideType == ZHM3HitmanMovementGuide::eClimbWall) {
            return true;
        }
    }
    if (!Hitman()->IsMovementGuideAllowed()) {
        if (!Hitman()->IsInScopeMode()) {
            return false;
        }
    }
    if (Hitman()->IsReloadingOnProgress()) {
        return false;
    }
    V3 vHitman;
    vreset(vHitman);
    Hitman()->GetRootPoint(vHitman);
    V3 p1;
    ZHM3HitmanMovementGuide *pG = GetNearbyGuide(vHitman, ZHM3HitmanMovementGuide::eClimbWall, 51.0f, 45.0f, p1, 0);
    if (!pG) {
        return false;
    }
    V3 p2;
    v3copy(p2, vHitman);
    pG->WorldToGuidePos(p2);
    bool bMountAbove = false;
    if (p2[2] < 0.0f) {
        bMountAbove = CanMountAbove(pG);
        if (!bMountAbove) {
            return false;
        }
    } else {
        if (40.0f < ZAbs(p2[1])) {
            return false;
        }
        if (Hitman()->IsRunning()) {
            if (!IsPlayerMoving(Hitman(), vSpeed)) {
                return false;
            }
        }
        if (!Hitman()->IsRunning()) {
            if (!IsPlayerMovingStoodStill(Hitman(), vSpeed)) {
                return false;
            }
        }
    }
    if (bMountAbove && p2[2] < -30.0f) {
        return false;
    }
    if (!pG) {
        return false;
    } else {
        static const float fCosAngle45 = 0.70710677f;
        static const float fCosAngle75 = 0.25881904f;
        if (!bMountAbove) {
            if (Hitman()->IsInScopeMode()) {
                return false;
            }
            if (Hitman()->IsDoingItemActions()) {
                return false;
            }
            if (!IsPlayerMovingTowardsGuide(p1, fCosAngle45, false)) {
                return false;
            }
        } else {
            if (!IsPlayerMovingTowardsGuide(p1, fCosAngle75, true)) {
                return false;
            }
        }
        InitActiveGuide(pG, true);
        m_fAnimPrc = 0.0f;
        if (m_eClimbStatus != eOffGuide) {
            return true;
        }
        if (!bMountAbove) {
            m_eClimbStatus = eClimbingGuide;
            Hitman()->ActivateAnim(m_pClimbMountBottom.GetCurrentAnimHeader(), ANIMCON_StopMatching | ANIMCON_NotifyMovement);
            Hitman()->SetActiveAnimDestination(m_mMountDismountMat, m_vMountDismountPos, m_pClimbMountBottom.GetCurrentAnimHeader()->m_Frames - 1);
            Hitman()->OnClimbGuideEnter();
            if (Hitman()->IsCarryingSuitcase(false)) {
                Hitman()->ActivateAnim(m_pClimbMountBottomSuitcase.GetCurrentAnimHeader(), 0x1801);
            }
        } else {
            m_eClimbStatus = eFirstFrameMounting;
            CalcAboveMountMatPos();
            Hitman()->ActivateAnim(m_pAnimMountFromRoof.GetCurrentAnimHeader(), ANIMCON_StopMatching);
            Hitman()->SetActiveAnimDestination(m_mMountDismountMat, m_vMountDismountPos, 3.0f);
        }
        Hitman()->m_pCameraControl->PushCameraMode(ZHM3Camera::e3rdPersonCamera);
        Hitman()->m_bCameraToggleAllowed = false;
        if (m_eClimbStatus == eFirstFrameMounting) {
            return true;
        }
        Hitman()->m_bMountingWallFromBelow = true;
        return false;
    }
}

// 0x003555e0: ZHM3MovementClimbWall::CanMountAbove (340 bytes)
bool ZHM3MovementClimbWall::CanMountAbove(ZHM3HitmanMovementGuide *pGuide) {
    V3 v0;
    vreset(v0);
    Hitman()->GetRootPoint(v0);
    pGuide->WorldToGuidePos(v0);
    if (v0[2] > 0.0f) {
        return false;
    }
    if (v0[0] >= 0.0f && v0[0] <= pGuide->m_vGuideSize[0] && ZAbs(v0[1] - pGuide->m_vGuideSize[1]) <= MOUNT_ABOVE_MAX_HEIGHT_DIFF) {
        V3 v1;
        zmath::vset(v1, v0[0], v0[1]);
        pGuide->GuideToWorldPos(v0);
        pGuide->GuideToWorldPos(v1);
        COLI coli;
        v3copy(coli.lp, v0);
        vsub(coli.ln, v1, v0);
        coli.m_bBothSides = true;
        return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, false) == false;
    }
    return false;
}

// 0x00355734: ZHM3MovementClimbWall::CalcAboveMountMatPos (276 bytes)
void ZHM3MovementClimbWall::CalcAboveMountMatPos() {
    V3 vPosition;
    vreset(vPosition);
    Hitman()->GetRootPoint(vPosition);
    m_pActiveGuide->WorldToGuidePos(vPosition);
    vPosition[2] = -15.0f;
    vPosition[1] = m_pActiveGuide->m_vGuideSize[1] + 25.0f;
    if (vPosition[0] < m_pActiveGuide->m_vGuideMoveMin[0]) {
        vPosition[0] = m_pActiveGuide->m_vGuideMoveMin[0];
    }
    if (m_pActiveGuide->m_vGuideMoveMax[0] < vPosition[0]) {
        vPosition[0] = m_pActiveGuide->m_vGuideMoveMax[0];
    }
    m_pActiveGuide->GuideToWorldPos(vPosition);
    V3 &vMountPosition = m_vMountDismountPos;
    float x = vPosition[0];
    float y = vPosition[1];
    float z = vPosition[2];
    vMountPosition[0] = x;
    vMountPosition[1] = y;
    vMountPosition[2] = z;
    zmath::vset(vPosition, 0.0f, 0.0f, -1.0f);
    m_pActiveGuide->GuideToWorldVect(vPosition);
    createmat(m_mMountDismountMat, vPosition, 0);
}

// 0x00355848: ZHM3MovementClimbWall::MountWallFromLedgeAbove (368 bytes)
void ZHM3MovementClimbWall::MountWallFromLedgeAbove(ZHM3HitmanMovementGuide *pGuide, const float *vFrom, const float *mFrom, float *vTo, float *mTo) {
    M33 m0;
    V3 p0;
    V3 p1;
    Animation::Header *pAnim = m_pAnimMountFromRoof.GetCurrentAnimHeader();
    vset(p1, 0.0f, 0.0f, 0.0f);
    Hitman()->GetRootPoint(p1);
    pGuide->WorldToGuidePos(p1);
    p1[2] = 0.0f;
    p1[1] = pGuide->m_vGuideSize[1] + 25.0f;
    pGuide->GuideToWorldPos(p1);
    zmath::vset(p0, 0.0f, 0.0f, -1.0f);
    pGuide->GuideToWorldVect(p0);
    createmat(m0, p0, 0);
    AttachToGuidePlayAnim(pGuide, pAnim, mTo, vTo, mFrom, vFrom);
    Hitman()->SetActiveAnimDestination(m0, p1, 3.0f);
    m_eMovementStatus = eIdle;
    m_eClimbStatus = eMountFromLedge;
}

// 0x003559b8: ZHM3MovementClimbWall::InitActiveGuide (192 bytes)
void ZHM3MovementClimbWall::InitActiveGuide(ZGEOM *pGuide, bool bCalcMountDismountPos) {
    SetActiveGuide(static_cast<ZHM3HitmanMovementGuide *>(pGuide));
    V3 &vCurrent = m_vCurrentGuidePos;
    vreset(vCurrent);
    Hitman()->GetRootPoint(vCurrent);
    V3 vHitmanPosition;
    float x = vCurrent[0];
    float y = vCurrent[1];
    float z = vCurrent[2];
    vHitmanPosition[0] = x;
    vHitmanPosition[1] = y;
    vHitmanPosition[2] = z;
    GetNearestWorldPosToGeom(m_pActiveGuide, vCurrent);
    m_pActiveGuide->WorldToGuidePos(vCurrent);
    m_vCurrentGuidePos[2] = 0.0f;
    if (bCalcMountDismountPos) {
        CalcMountDismountMatPos();
    }
}

// 0x00355a78: ZHM3MovementClimbWall::CalcMountDismountMatPos (428 bytes)
void ZHM3MovementClimbWall::CalcMountDismountMatPos() {
    V3 p0;
    V3 p1;
    V3 p2;
    V3 v0;
    M33 mh;
    vreset(p0);
    Hitman()->GetRootPoint(p0);
    v3copy(p1, p0);
    vreset(p2);
    p2[1] = m_pActiveGuide->GetMoveMin()[1] + 1.0f;
    p2[2] = m_pActiveGuide->GetAttachDist();
    m_pActiveGuide->GuideToWorldVect(p2);
    GetNearestWorldPosToGeom(m_pActiveGuide, p0);
    m_pActiveGuide->WorldToGuidePos(p0);
    p0[0] = (m_pActiveGuide->GetMoveMax()[0] < p0[0] ? m_pActiveGuide->GetMoveMax()[0] : p0[0]) < m_pActiveGuide->GetMoveMin()[0]
        ? m_pActiveGuide->GetMoveMin()[0]
        : (m_pActiveGuide->GetMoveMax()[0] < p0[0] ? m_pActiveGuide->GetMoveMax()[0] : p0[0]);
    m_pActiveGuide->GuideToWorldPos(p0);
    vadd(p0, p2);
    v3copy(m_vMountDismountPos, p0);
    v3copy(v0, m_pActiveGuide->GetXAxis());
    v0[1] = 0.0f;
    createmat(m_mMountDismountMat, v0, 0);
    mreset(mh);
    Hitman()->GetRootMat(mh);
}

// 0x00355c24: ZHM3MovementClimbWall::Move (600 bytes)
void ZHM3MovementClimbWall::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (!m_pActiveGuide) {
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        vsub(vSpeed, vTo, vFrom);
        return;
    }
    if (m_eClimbStatus == eFirstFrameMounting) {
        mcpy(mTo, mFrom);
        m_eClimbStatus = eClimbingGuide;
        v3copy(vTo, vFrom);
        return;
    }
    uint32 lStatusExtended = Hitman()->m_CurrentStatusExtended;
    uint32 lStatus = m_pPlayer->m_CurrentStatus;
    bool bMoveUp = (lStatus & PLAYER_STATUS_Walking) && !(lStatus & PLAYER_STATUS_Backward);
    bool bMoveDown = (lStatus & PLAYER_STATUS_Walking) && (lStatus & PLAYER_STATUS_Backward);
    bool bMoveLeftRight = (lStatus & (PLAYER_STATUS_StrafeLeft | PLAYER_STATUS_StrafeRight)) != 0;
    if (!bMoveUp) {
        bMoveLeftRight = false;
    }
    if (bMoveDown) {
        bMoveLeftRight = false;
    }
    bool bLean = (lStatusExtended & STATUSEXT_CrouchSneaking) && !bMoveUp && !bMoveLeftRight;
    if (bLean && m_eClimbStatus == eClimbingGuide) {
        m_eClimbStatus = eLean;
        InitAnimGroundMovement(0, 0.0f);
        m_fAnimPrc = 0.0f;
    }
    switch (m_eClimbStatus) {
    case eDismountTop:
        MoveDismountTop(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    case eLean:
    case eFall:
        MoveLeanFall(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    case eClimbingGuide:
    default:
        MoveClimbingOnGuide(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    }
}

// 0x00355e7c: ZHM3MovementClimbWall::MoveClimbingOnGuide (1764 bytes)
void ZHM3MovementClimbWall::MoveClimbingOnGuide(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    V3 p0;
    V3 vHitmanGround;
    V3 vNewSpeed;
    V3 vAngleSpeed;
    float fFramesPassed;
    CalcNewSpeed(mFrom, vFrom, vNewSpeed, vAngleSpeed);
    v3copy(vSpeed, vNewSpeed);
    fFramesPassed = DeltaTime() * 25.0f;
    vscalar(vNewSpeed, fFramesPassed);
    vadd(vTo, vFrom, vNewSpeed);
    mcpy(mTo, mFrom);
    vreset(p0);
    Hitman()->GetRootPoint(p0);
    v3copy(vHitmanGround, p0);
    GetNearestWorldPosToGeom(m_pActiveGuide, p0);
    v3copy(p0, vTo);
    SubCenterHeight(p0);
    m_pActiveGuide->WorldToGuidePos(p0);
    if ((m_eMovementStatus == eDismountBottom || m_eMovementStatus == eDismountRight || m_eMovementStatus == eDismountLeft) && p0[0] < m_pActiveGuide->m_vGuideMoveMin[0]) {
        V3 vOffset = { -30.0f, 0.0f, 0.0f };
        ZHM3HitmanMovementGuide *pGuide = ZHM3MovementGuideTools::CheckMoveToNewGuide(vOffset, 60.0f);
        if (pGuide) {
            if (p0[0] < m_pActiveGuide->m_vGuideMin[0]) {
                if (pGuide->m_eGuideType != ZHM3HitmanMovementGuide::eClimbWall) {
                    SetActiveGuideFromTo(pGuide, mTo, vTo, mFrom, vFrom);
                    return;
                }
                InitActiveGuide(pGuide, false);
                MoveClimbingOnGuide(mFrom, vFrom, mTo, vTo, vSpeed);
                return;
            }
        } else {
            p0[0] = m_pActiveGuide->m_vGuideMoveMin[0];
        }
    } else if ((m_eMovementStatus == eMountFromRight || m_eMovementStatus == eMountFromLeft || m_eMovementStatus == eDismountTop) && m_pActiveGuide->m_vGuideMoveMax[0] < p0[0]) {
        V3 vOffset = { 30.0f, 0.0f, 0.0f };
        ZHM3HitmanMovementGuide *pGuide = ZHM3MovementGuideTools::CheckMoveToNewGuide(vOffset, 60.0f);
        if (pGuide) {
            if (m_pActiveGuide->m_vGuideMax[0] < p0[0]) {
                if (pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eClimbWall) {
                    InitActiveGuide(pGuide, false);
                } else {
                    SetActiveGuide(pGuide);
                }
                MoveClimbingOnGuide(mFrom, vFrom, mTo, vTo, vSpeed);
                return;
            }
        } else {
            p0[0] = m_pActiveGuide->m_vGuideMoveMax[0];
        }
    }
    if ((m_eMovementStatus == eDown || m_eMovementStatus == eLeftDown || m_eMovementStatus == eRightDown) && p0[1] < m_pActiveGuide->m_vGuideMoveMin[1]) {
        V3 p1;
        V3 p2;
        ZHM3HitmanMovementGuide *pGuide;
        zmath::vset(p1, 0.0f, -30.0f, 0.0f);
        Hitman()->GetRootPoint(p1);
        pGuide = GetNearbyGuide(p1, ZHM3HitmanMovementGuide::eAnyGuide, 51.0f, 45.0f, p2, m_pActiveGuide);
        if (pGuide && pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eClimbWall) {
            if (p0[1] < m_pActiveGuide->m_vGuideMin[1]) {
                SetActiveGuideFromTo(pGuide, mTo, vTo, mFrom, vFrom);
                return;
            }
        } else {
            p0[1] = m_pActiveGuide->m_vGuideMoveMin[1];
            m_eClimbStatus = eDismountBottom;
            Hitman()->ActivateAnim(m_pClimbDismountBottom.GetCurrentAnimHeader(), ANIMCON_StopMatching | ANIMCON_NotifyMovement);
            m_eClimbStatus = eOffGuide;
            m_fAnimPrc = 0.0f;
            SetActiveGuideFromTo(0, mTo, vTo, mFrom, vFrom);
            return;
        }
    } else if ((m_eMovementStatus == eUp || m_eMovementStatus == eRightUp || m_eMovementStatus == eLeftUp) && m_pActiveGuide->m_vGuideMoveMax[1] < p0[1]) {
        static const float fHeightThing = 215.0f;
        V3 vOffset = { 0.0f, fHeightThing, 0.0f };
        V3 p1;
        V3 p2;
        ZHM3HitmanMovementGuide *pGuide;
        v3copy(p1, vOffset);
        Hitman()->GetRootPoint(p1);
        float fMaxAngle = 45.0f;
        float fMaxDistance = 51.0f;
        pGuide = GetNearbyGuide(p1, ZHM3HitmanMovementGuide::eAnyGuide, fMaxDistance, fMaxAngle, p2, m_pActiveGuide);
        if (pGuide) {
            if (pGuide->m_eGuideType != ZHM3HitmanMovementGuide::eClimbWall) {
                v3copy(p2, p1);
                pGuide->WorldToGuidePos(p2);
                if (!pGuide->IsLocalGuidePosValid(p2, 5.0f)) {
                    pGuide = 0;
                }
            }
        }
        if (pGuide) {
            if (pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eLedge) {
                m_eClimbStatus = eOffGuide;
                m_fAnimPrc = 0.0f;
                SetActiveGuideFromTo(0, mTo, vTo, mFrom, vFrom);
                Hitman()->GetMovementHugWall()->MountLedgeFromWallBelow(pGuide);
                return;
            }
            if (pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eClimbWall && m_pActiveGuide->m_vGuideMax[1] <= p0[1]) {
                SetActiveGuideFromTo(pGuide, mTo, vTo, mFrom, vFrom);
                return;
            }
        } else {
            if (CanDismountTop()) {
                m_eClimbStatus = eDismountTop;
                p0[1] = m_pActiveGuide->m_vGuideMoveMax[1];
                InitAnimGroundMovement(0, 0.0f);
                m_fAnimPrc = 0.0f;
            } else {
                p0[1] = m_pActiveGuide->m_vGuideMoveMax[1];
            }
        }
    }
    {
        V3 p1;
        v3copy(p1, p0);
        float fAttachDist = m_pActiveGuide->GetAttachDist();
        float fZ = p1[2];
        float fDeltaZ = fAttachDist - fZ;
        p1[2] = DeltaTime() * 10.0f < 1.0f ? fZ + DeltaTime() * fDeltaZ * 10.0f : fZ + fDeltaZ;
        v3copy(p0, p1);
        m_pActiveGuide->GuideToWorldPos(p0);
        AddCenterHeight(p0);
        v3copy(vTo, p0);
    }
}

// 0x00356560: ZHM3MovementClimbWall::MoveLeanFall (624 bytes)
void ZHM3MovementClimbWall::MoveLeanFall(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    Animation::Header *pAnim;
    if (m_eClimbStatus == eLean)
        pAnim = m_pClimbLean.GetCurrentAnimHeader();
    else
        pAnim = m_pClimbFall.GetCurrentAnimHeader();
    float fDeltaAnimPrc = DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
    int32 lStatusExtended = Hitman()->m_CurrentStatusExtended;
    int32 iCrouchSneaking = (lStatusExtended >> 11) & 1;
    if (m_eClimbStatus == eLean) {
        if (iCrouchSneaking || m_fAnimPrc >= 0.8f)
            m_fAnimPrc += fDeltaAnimPrc;
        else
            m_fAnimPrc -= fDeltaAnimPrc;
        if (m_fAnimPrc >= 0.5f) {
            if (!CanPlayFromLeanToFallAnim()) {
                m_fAnimPrc = 0.0f;
                m_eClimbStatus = eOffGuide;
                SetActiveGuideFromTo(0, mTo, vTo, mFrom, vFrom);
                return;
            }
            pAnim = m_pClimbFall.GetCurrentAnimHeader();
            m_eClimbStatus = eFall;
            m_fAnimPrc = 0.0f;
            fDeltaAnimPrc = DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
        } else if (m_fAnimPrc <= 0.0f) {
            m_eClimbStatus = eClimbingGuide;
            mcpy(mTo, mFrom);
            v3copy(vTo, vFrom);
            return;
        }
    }
    if (m_eClimbStatus == eFall) {
        m_fAnimPrc += fDeltaAnimPrc;
        if (m_fAnimPrc >= 1.0f) {
            m_fAnimPrc = 0.0f;
            m_eClimbStatus = eOffGuide;
            SetActiveGuideFromTo(0, mTo, vTo, mFrom, vFrom);
            return;
        }
    }
    GetGroundMovement(pAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
}

// 0x003567d0: ZHM3MovementClimbWall::MoveDismountTop (264 bytes)
void ZHM3MovementClimbWall::MoveDismountTop(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    m_fAnimPrc += DeltaTime() * 25.0f / (m_pAnimDismountTopToRoof->m_Frames - 1.0f);
    if (m_fAnimPrc >= 1.0f) {
        m_fAnimPrc = 1.0f;
        m_pActiveGuide = 0;
        m_eClimbStatus = eOffGuide;
        m_eMovementStatus = eIdle;
    }
    GetGroundMovement(m_pAnimDismountTopToRoof, mFrom, vFrom, mTo, vTo, vSpeed, true);
    SnapToDismountTop(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x003568d8: ZHM3MovementClimbWall::SnapToDismountTop (520 bytes)
void ZHM3MovementClimbWall::SnapToDismountTop(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (m_fAnimPrc * (m_pAnimDismountTopToRoof->m_Frames - 1) >= 63.0f) {
        V3 v0;
        M33 m0;
        Hitman()->GetCenterMatPos(m0, v0);
        COLI coli;
        v3copy(coli.lp, v0);
        zmath::vset(coli.ln, 0.0f, -200.0f, 0.0f);
        vadd(v0, coli.ln);
        coli.m_bBothSides = false;
        if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, 0xff, GEOMCLASS_StdObj, true, false)) {
            vreset(v0);
            Hitman()->GetRootPoint(v0);
            float fY = coli.cp[1] - v0[1];
            if (ZAbs(fY) > 0.0001220703125f) {
                float fRemAnimFrames = (m_pAnimDismountTopToRoof->m_Frames - 1) - m_fAnimPrc * (m_pAnimDismountTopToRoof->m_Frames - 1);
                if (fRemAnimFrames > 0.0f)
                    fY /= fRemAnimFrames;
                vTo[1] += fY;
                if (fRemAnimFrames == 0.0f)
                    Hitman()->SetGroundContact(true);
            } else {
                Hitman()->SetGroundContact(true);
            }
            vsub(vSpeed, vTo, vFrom);
        }
    }
}

// 0x00356ae0: ZHM3MovementClimbWall::CanDismountTop (412 bytes)
bool ZHM3MovementClimbWall::CanDismountTop() {
    COLI coli;
    static const float fHeightThing = 180.0f;
    V3 vOffset = { 0.0f, fHeightThing, 0.0f };
    V3 p0;
    v3copy(p0, vOffset);
    Hitman()->GetRootPoint(p0);
    V3 v0;
    zmath::vset(v0, 0.0f, 50.0f, 0.0f);
    if (CheckColi(p0, v0)) {
        return false;
    }
    vadd(p0, v0);
    zmath::vset(v0, m_pActiveGuide->GetXAxis()[0], m_pActiveGuide->GetXAxis()[1], m_pActiveGuide->GetXAxis()[2]);
    vsetlen(v0, -50.0f);
    if (CheckColi(p0, v0)) {
        return false;
    }
    vadd(p0, v0);
    zmath::vset(v0, 0.0f, -50.0f, 0.0f);
    return CheckColi(p0, v0) != 0;
}

// 0x00356c7c: ZHM3MovementClimbWall::CanPlayFromLeanToFallAnim (284 bytes)
bool ZHM3MovementClimbWall::CanPlayFromLeanToFallAnim() {
    V3 v0;
    vreset(v0);
    Hitman()->GetRootPoint(v0);
    COLI coli;
    vcopy(coli.lp, v0);
    coli.m_bBothSides = true;
    zmath::vset(coli.ln, 0.0f, GROUND_COLI_LENGTH, 0.0f);
    if (!g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false)) {
        return true;
    }
    vsub(v0, coli.cp);
    if (vlen(v0) <= LEAN_TO_FALL_MIN_HEIGHT) {
        return false;
    }
    return true;
}

// 0x00356d98: ZHM3MovementClimbWall::CalcNewSpeed (544 bytes)
void ZHM3MovementClimbWall::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    vreset(vSpeed);
    vreset(vAngleSpeed);
    uint32 lStatus = static_cast<ZHitman3 *>(m_pPlayer)->m_CurrentStatus;
    if (lStatus & PLAYER_STATUS_StrafeLeft) {
        const float *vGuideSide = &m_pActiveGuide->m_mGuide[6];
        vadd(vSpeed, vGuideSide);
        m_pCurrentSettings = &m_pClimbLeft;
        m_eMovementStatus = eLeft;
    } else if (lStatus & PLAYER_STATUS_StrafeRight) {
        const float *vGuideSide = &m_pActiveGuide->m_mGuide[6];
        vsub(vSpeed, vGuideSide);
        m_pCurrentSettings = &m_pClimbRight;
        m_eMovementStatus = eRight;
    }
    if (lStatus & PLAYER_STATUS_Walking) {
        if (lStatus & PLAYER_STATUS_Backward) {
            const float *vGuideUp = &m_pActiveGuide->m_mGuide[3];
            vsub(vSpeed, vGuideUp);
            m_pCurrentSettings = &m_pClimbDown;
            m_eMovementStatus = eDown;
            if (lStatus & PLAYER_STATUS_StrafeRight) {
                m_pCurrentSettings = &m_pClimbRightDown;
                m_eMovementStatus = eRightDown;
            } else if (lStatus & PLAYER_STATUS_StrafeLeft) {
                m_pCurrentSettings = &m_pClimbLeftDown;
                m_eMovementStatus = eLeftDown;
            }
        } else {
            const float *vGuideUp = &m_pActiveGuide->m_mGuide[3];
            vadd(vSpeed, vGuideUp);
            m_pCurrentSettings = &m_pClimbUp;
            m_eMovementStatus = eUp;
            if (lStatus & PLAYER_STATUS_StrafeRight) {
                m_pCurrentSettings = &m_pClimbRightUp;
                m_eMovementStatus = eRightUp;
            } else if (lStatus & PLAYER_STATUS_StrafeLeft) {
                m_pCurrentSettings = &m_pClimbLeftUp;
                m_eMovementStatus = eLeftUp;
            }
        }
    }
    if (!m_pCurrentSettings) {
        m_pCurrentSettings = &m_pClimbUp;
    }
    float fSpeed = 1.0f;
    if (m_pCurrentSettings) {
        fSpeed = m_pCurrentSettings->m_fSpeed * 2.3999999f;
    }
    vsetlen(vSpeed, fSpeed);
}

// 0x00356fb8: ZHM3MovementClimbWall::GetActiveAnim (140 bytes)
float ZHM3MovementClimbWall::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    switch (m_eClimbStatus) {
    case eDismountTop:
        *pAnim = m_pAnimDismountTopToRoof;
        return m_fAnimPrc;
    case eClimbingGuide:
        if (m_pCurrentSettings) {
            return GetActiveAnimClimbing(pAnim, mFrom, vFrom, mTo, vTo, iControl);
        }
        return 0.0f;
    case eLean:
        *pAnim = m_pClimbLean.m_pLastAnimHeader;
        return m_fAnimPrc;
    case eFall:
        *pAnim = m_pClimbFall.m_pLastAnimHeader;
        return m_fAnimPrc;
    default:
        return 1.0f;
    }
}

// 0x00357044: ZHM3MovementClimbWall::GetActiveAnimClimbing (88 bytes)
float ZHM3MovementClimbWall::GetActiveAnimClimbing(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    *pAnim = m_pCurrentSettings->m_pLastAnimHeader;
    return CalcMovementAnimPrc(*pAnim, m_pCurrentSettings->m_vCycleDir, mFrom, vFrom, mTo, vTo, true);
}

// 0x0035709c: ZHM3MovementClimbWall::CalcMovementAnimPrc (324 bytes)
float ZHM3MovementClimbWall::CalcMovementAnimPrc(Animation::Header *pAnim, float *vCycleDir, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, bool bLimitPrc) {
    V3 displacement;
    V3 cycleDirection;
    vcopy(cycleDirection, vCycleDir);
    float cycleLength = vnorm(cycleDirection);
    if (cycleLength != 0.0f) {
        float x = vTo[0] - vFrom[0];
        float y = vTo[1] - vFrom[1];
        float z = vTo[2] - vFrom[2];
        displacement[0] = x;
        displacement[1] = y;
        displacement[2] = z;
        vmtmul(displacement, mTo);
        float advance = vlen(displacement) / cycleLength;
        CheckGroundContact(m_fAnimPrc, advance + m_fAnimPrc);
        m_fAnimPrc += advance;
    }
    if (bLimitPrc) {
        m_fAnimPrc = fast_mod(m_fAnimPrc, 1.0f);
        if (m_fAnimPrc < 0.0f)
            m_fAnimPrc += 1.0f;
    }
    return m_fAnimPrc;
}

// 0x003571e0: ZHM3MovementClimbWall::GetCurrentUBAnim (180 bytes)
Animation::Header *ZHM3MovementClimbWall::GetCurrentUBAnim(uint32 *pFrameControl) {
    if (Hitman()->IsCarryingSuitcase(false)) {
        if (m_eClimbStatus == eDismountTop) {
            return 0;
        }
        switch (m_eMovementStatus) {
        case eUp:
            return m_pAnimUBSuitcaseUp;
        case eDown:
            return m_pAnimUBSuitcaseDown;
        case eLeft:
            return m_pAnimUBSuitcaseLeft;
        case eLeftUp:
            return m_pAnimUBSuitcaseLeftUp;
        case eLeftDown:
            return m_pAnimUBSuitcaseLeftDown;
        case eRight:
            return m_pAnimUBSuitcaseRight;
        case eRightUp:
            return m_pAnimUBSuitcaseRightUp;
        case eRightDown:
            return m_pAnimUBSuitcaseRightDown;
        }
    }
    return 0;
}

// 0x00357294: ZHM3MovementClimbWall::GetAnims (772 bytes)
void ZHM3MovementClimbWall::GetAnims() {
    m_pClimbUp.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceUp"));
    m_pClimbDown.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceDown"));
    m_pClimbLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceLeft"));
    m_pClimbLeftDown.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceLeftDown"));
    m_pClimbLeftUp.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceLeftUp"));
    m_pClimbRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceRight"));
    m_pClimbRightDown.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceRightDown"));
    m_pClimbRightUp.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceRightUp"));
    m_pClimbMountBottom.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/Mount"));
    m_pClimbMountBottomSuitcase.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/UB_Mount"));
    m_pClimbDismountBottom.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/UnMount"));
    m_pClimbDismountTop.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/LedgeUp"));
    m_pClimbLean.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceLean"));
    m_pClimbFall.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/FenceToFall"));
    m_pAnimMountFromRoof.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/Roof_To_Fence"));
    m_pAnimDismountTopToRoof = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/FenceToRoof"));
    m_pAnimUBSuitcaseUp = Hitman()->GetAnimHeaderFromHandleName("/Climb/UB_FenceUp");
    m_pAnimUBSuitcaseDown = Hitman()->GetAnimHeaderFromHandleName("/Climb/UB_FenceDown");
    m_pAnimUBSuitcaseLeft = Hitman()->GetAnimHeaderFromHandleName("/Climb/UB_FenceLeft");
    m_pAnimUBSuitcaseLeftUp = Hitman()->GetAnimHeaderFromHandleName("/Climb/UB_FenceLeftUp");
    m_pAnimUBSuitcaseLeftDown = Hitman()->GetAnimHeaderFromHandleName("/Climb/UB_FenceLeftDown");
    m_pAnimUBSuitcaseRight = Hitman()->GetAnimHeaderFromHandleName("/Climb/UB_FenceRight");
    m_pAnimUBSuitcaseRightUp = Hitman()->GetAnimHeaderFromHandleName("/Climb/UB_FenceRightUp");
    m_pAnimUBSuitcaseRightDown = Hitman()->GetAnimHeaderFromHandleName("/Climb/UB_FenceRightDown");
}

// 0x00357598: ZHM3MovementClimbWall::LoadSave (116 bytes)
void ZHM3MovementClimbWall::LoadSave(ISerializerStream &stream, const bool bSaving) {
    int32 iValue = m_eClimbStatus;
    stream.Exchange("m_eClimbStatus", iValue);
    m_eClimbStatus = static_cast<EClimbStatus>(iValue);
    iValue = m_eMovementStatus;
    stream.Exchange("m_eMovementStatus", iValue);
    m_eMovementStatus = static_cast<EMovementStatus>(iValue);
}

// 0x00357610: ZHM3MovementHugWall::ZHM3MovementHugWall (156 bytes)
ZHM3MovementHugWall::ZHM3MovementHugWall(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_pCurrentSettings = 0;
    m_eStatus = eInactive;
    m_bIsMoving = false;
}

// 0x003576ac: ZHM3MovementHugWall::ClassInit2 (8 bytes)
void ZHM3MovementHugWall::ClassInit2() {}

// 0x003576b4: ZHM3MovementHugWall::GotControl (284 bytes)
void ZHM3MovementHugWall::GotControl() {
    StartGuideHaptic();
    m_pPlayer->m_CurrentStatus |= PLAYER_STATUS_AttachedToGuide;
    Hitman()->SetNoTurnStrafeModeActive(true);
    Hitman()->DisableCollision();
    Hitman()->m_pCameraControl->PushCameraMode(ZHM3Camera::e3rdPersonCamera);
    Hitman()->m_bCameraToggleAllowed = false;
    Hitman()->m_pCameraControl->PushDesiredFocalDistPrc(0.0f);
    Hitman()->DragBody(0);
    Hitman()->OnGenericGuideEnter();
    m_fAnimPrc = 0.0f;
    m_fAnimPrcAmbient = 0.0f;
    InitGuideEnter();
}

// 0x003577d0: ZHM3MovementHugWall::TerminateControl (184 bytes)
bool ZHM3MovementHugWall::TerminateControl(bool bForce) {
    StartGuideHaptic();
    m_pPlayer->m_CurrentStatus &= ~PLAYER_STATUS_AttachedToGuide;
    Hitman()->m_bNoTurnStrafeMode = false;
    Hitman()->EnableCollision();
    m_eStatus = eInactive;
    Hitman()->OnGenericGuideLeave();
    return true;
}

// 0x00357888: ZHM3MovementHugWall::RemoveControl (88 bytes)
void ZHM3MovementHugWall::RemoveControl() {
    Hitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::e3rdPersonCamera);
    Hitman()->m_bCameraToggleAllowed = true;
    Hitman()->m_pCameraControl->PopDesiredFocalDistPrc();
    InitGuideLeave();
}

// 0x003578e0: ZHM3MovementHugWall::WantControl (332 bytes)
bool ZHM3MovementHugWall::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_pActiveGuide && m_pActiveGuide->m_eGuideType == ZHM3HitmanMovementGuide::eLedge) {
        return true;
    }
    if (Hitman()->m_CurrentStatus & PLAYER_STATUS_AttachedToGuide) {
        return false;
    }
    if (!Hitman()->IsMovementGuideAllowed()) {
        return false;
    }
    V3 p1;
    V3 vHitman;
    vreset(vHitman);
    Hitman()->GetRootPoint(vHitman);
    ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vHitman, ZHM3HitmanMovementGuide::eAnyGuide, 80.0f, 45.0f, p1, 0);
    if (pGuide) {
        ZHM3HitmanMovementGuide::EHM3GuideType eGuideType = pGuide->m_eGuideType;
        if (eGuideType == ZHM3HitmanMovementGuide::eLedge) {
            static const float fCosAngle45 = 0.70710677f;
            if (!IsPlayerMovingTowardsGuide(p1, fCosAngle45, false))
                return false;
            m_eStatus = static_cast<ELedgeStatus>(eGuideType);
            SetActiveGuide(pGuide);
            m_pCurrentSettings = &m_pMoveAmbient;
            return true;
        }
    }
    return false;
}

// 0x00357a2c: ZHM3MovementHugWall::Move (3012 bytes)
void ZHM3MovementHugWall::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (!m_pActiveGuide) {
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        vsub(vSpeed, vTo, vFrom);
        return;
    }
    float fFramesPassed;
    V3 vAngleSpeed;
    V3 vPullWall;
    V3 p0;
    V3 vHitmanGround;
    uint32 lStatus;
    float fMaxTurnAngle;
    fFramesPassed = DeltaTime() * 25.0f;
    CalcNewSpeed(mFrom, vFrom, vSpeed, vAngleSpeed);
    vaddscalar(vTo, vFrom, vSpeed, fFramesPassed);
    switch (m_eStatus) {
    case eDismountForward:
    case eDismountForwardFall:
        MoveDismountForward(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    case eDismountRight:
    case eDismountLeft:
        MoveDismountLeftRight(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    case eMountLedge90DegLeft:
    case eMountLedge90DegRight:
        MoveMount90DegWall(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    default:
        vreset(p0);
        Hitman()->GetRootPoint(p0);
        v3copy(vHitmanGround, p0);
        GetNearestWorldPosToGeom(m_pActiveGuide, p0);
        vsub(vPullWall, p0, vHitmanGround);
        vlen(vPullWall);
        v3copy(p0, vTo);
        SubCenterHeight(p0);
        m_pActiveGuide->WorldToGuidePos(p0);
        lStatus = m_pPlayer->m_CurrentStatus;
        bool bStoodStill = vIsZero(vSpeed);
        if (!bStoodStill) {
            if (p0[0] < m_pActiveGuide->GetMoveMin()[0] && (lStatus & PLAYER_STATUS_StrafeLeft)) {
                V3 vOffset = { 60.0f, 0.0f, 0.0f };
                ZHM3HitmanMovementGuide *pGuide = ZHM3MovementGuideTools::CheckMoveToNewGuide(vOffset, 60.0f);
                if (pGuide && pGuide->m_eGuideType != ZHM3HitmanMovementGuide::eLedge) {
                    if (pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eDrainPipe) {
                        V3 p1;
                        V3 p2;
                        V3 v0;
                        M33 m0;
                        v3copy(p1, vOffset);
                        Hitman()->GetRootPoint(p1);
                        pGuide->GetNearestMountPos(p1, true);
                        vreset(p2);
                        Hitman()->GetRootPoint(p2);
                        vsub(v0, p1, p2);
                        v0[1] = 0.0f;
                        if (vlen2(v0) < 3600.0f) {
                            createmat(m0, pGuide->GetXAxis(), 0);
                            AttachToGuidePlayAnimMatPos(pGuide, m_pAnimLedgeToPipeRight, mTo, vTo, mFrom, vFrom, m0, p1);
                            m_eStatus = eDismountToDrainPipe;
                            return;
                        }
                    } else if (p0[0] < m_pActiveGuide->GuideMin()[0]) {
                        p0[0] = m_pActiveGuide->GuideMin()[0];
                        SetActiveGuideFromTo(pGuide, mTo, vTo, mFrom, vFrom);
                        return;
                    }
                } else {
                    V3 v0;
                    V3 p2;
                    v0[0] = m_pActiveGuide->GuideMin()[0];
                    v0[1] = m_pActiveGuide->GuideMin()[1];
                    v0[2] = 0.0f;
                    m_pActiveGuide->GuideToWorldPos(v0);
                    ZHM3HitmanMovementGuide *pNearbyGuide = GetNearbyGuide(v0, ZHM3HitmanMovementGuide::eLedge, 51.0f, 180.0f, p2, m_pActiveGuide);
                    if (pNearbyGuide) {
                        V3 vUp;
                        vcross(vUp, m_pActiveGuide->GetXAxis(), pNearbyGuide->GetXAxis());
                        if (vUp[1] <= 0.0f) {
                            m_eStatus = eMountLedge90DegRight;
                            InitAnimGroundMovement(0, 0.0f);
                        } else {
                            v0[0] = pNearbyGuide->GuideMin()[0];
                            v0[1] = pNearbyGuide->GuideMin()[1];
                            v0[2] = 0.0f;
                            pNearbyGuide->GuideToWorldPos(v0);
                            AddCenterHeight(v0);
                            v3copy(vTo, v0);
                        }
                        m_fAnimPrc = 0.0f;
                        m_fDismountNoReturn = 0.45f;
                        SetActiveGuideFromTo(pNearbyGuide, mTo, vTo, mFrom, vFrom);
                        return;
                    }
                    if (m_pActiveGuide->CheckMountDismountMask(ZHM3HitmanMovementGuide::eDismountRight)) {
                        m_eStatus = eDismountRight;
                        InitAnimGroundMovement(m_pAnimDismountLedgeLeft.GetCurrentAnimHeader(), 0.0f);
                        m_fAnimPrc = 0.0f;
                        m_bDismountHalfway = m_pActiveGuide->CheckMountDismountMask(ZHM3HitmanMovementGuide::eDismountRightHalfway);
                        m_fDismountNoReturn = 0.45f;
                        MoveDismountLeftRight(mFrom, vFrom, mTo, vTo, vSpeed);
                        return;
                    }
                    p0[0] = m_pActiveGuide->GetMoveMin()[0];
                }
            } else if (m_pActiveGuide->GetMoveMax()[0] < p0[0] && (lStatus & PLAYER_STATUS_StrafeRight)) {
                V3 vOffset = { -60.0f, 0.0f, -25.0f };
                ZHM3HitmanMovementGuide *pGuide = ZHM3MovementGuideTools::CheckMoveToNewGuide(vOffset, 60.0f);
                if (pGuide && pGuide->m_eGuideType != ZHM3HitmanMovementGuide::eLedge) {
                    if (pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eDrainPipe) {
                        V3 p0;
                        M33 m0;
                        v3copy(p0, vOffset);
                        Hitman()->GetRootPoint(p0);
                        pGuide->GetNearestMountPos(p0, true);
                        createmat(m0, pGuide->GetXAxis(), 0);
                        AttachToGuidePlayAnimMatPos(pGuide, m_pAnimLedgeToPipeLeft, mTo, vTo, mFrom, vFrom, m0, p0);
                        m_eStatus = eDismountToDrainPipe;
                        return;
                    } else if (m_pActiveGuide->GuideMax()[0] < p0[0]) {
                        p0[0] = m_pActiveGuide->GuideMax()[0];
                        SetActiveGuideFromTo(pGuide, mTo, vTo, mFrom, vFrom);
                        return;
                    }
                } else {
                    V3 v0;
                    V3 p2;
                    v0[0] = m_pActiveGuide->GuideMax()[0];
                    v0[1] = m_pActiveGuide->GuideMin()[1];
                    v0[2] = 0.0f;
                    m_pActiveGuide->GuideToWorldPos(v0);
                    ZHM3HitmanMovementGuide *pNearbyGuide = GetNearbyGuide(v0, ZHM3HitmanMovementGuide::eLedge, 51.0f, 180.0f, p2, m_pActiveGuide);
                    if (pNearbyGuide) {
                        V3 vUp;
                        vcross(vUp, m_pActiveGuide->GetXAxis(), pNearbyGuide->GetXAxis());
                        if (0.0f <= vUp[1]) {
                            m_eStatus = eMountLedge90DegLeft;
                            InitAnimGroundMovement(0, 0.0f);
                        } else {
                            v0[0] = pNearbyGuide->GetMax()[0];
                            v0[1] = pNearbyGuide->GuideMin()[1];
                            v0[2] = 0.0f;
                            pNearbyGuide->GuideToWorldPos(v0);
                            AddCenterHeight(v0);
                            v3copy(vTo, v0);
                        }
                        m_fAnimPrc = 0.0f;
                        m_fDismountNoReturn = 0.45f;
                        SetActiveGuideFromTo(pNearbyGuide, mTo, vTo, mFrom, vFrom);
                        return;
                    }
                    if (m_pActiveGuide->CheckMountDismountMask(ZHM3HitmanMovementGuide::eDismountLeft)) {
                        m_eStatus = eDismountLeft;
                        InitAnimGroundMovement(m_pAnimDismountLedgeRight.GetCurrentAnimHeader(), 0.0f);
                        m_fAnimPrc = 0.0f;
                        m_bDismountHalfway = m_pActiveGuide->CheckMountDismountMask(ZHM3HitmanMovementGuide::eDismountLeftHalfway);
                        m_fDismountNoReturn = 0.45f;
                        MoveDismountLeftRight(mFrom, vFrom, mTo, vTo, vSpeed);
                        return;
                    }
                    p0[0] = m_pActiveGuide->GetMoveMax()[0];
                }
            }
            if (!m_bIsMoving) {
                m_bIsMoving = true;
                Animation::Header *pAnim = m_pCurrentSettings->GetCurrentAnimHeader();
                if (pAnim) {
                    bool bUpperBody = pAnim->IsUpperBody();
                    m_pPlayer->StartAnimSound(pAnim->m_SoundIndex, !bUpperBody, 0, (pAnim->m_Frames - 1) * m_fAnimPrc, false, 0);
                }
            }
        } else {
            if (bStoodStill && (lStatus & PLAYER_STATUS_Walking) && !(lStatus & PLAYER_STATUS_Backward)) {
                V3 vOffset = { 0.0f, -50.0f, 0.0f };
                V3 p1;
                m_pPlayer->GetRootPoint(vOffset);
                ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vOffset, ZHM3HitmanMovementGuide::eClimbWall, 60.0f, 45.0f, p1, m_pActiveGuide);
                if (pGuide) {
                    if (pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eClimbWall) {
                        vreset(p1);
                        m_pPlayer->GetRootPoint(p1);
                        pGuide->WorldToGuidePos(p1);
                        if (p1[0] >= pGuide->GetMoveMin()[0] && p1[0] <= pGuide->GetMoveMax()[0]) {
                            Hitman()->GetMovementClimbWall()->MountWallFromLedgeAbove(pGuide, vFrom, mFrom, vTo, mTo);
                            return;
                        }
                    }
                }
            }
            if (m_bIsMoving) {
                m_bIsMoving = false;
                Animation::Header *pAnim = m_pCurrentSettings->GetCurrentAnimHeader();
                if (pAnim && m_pPlayer) {
                    bool bUpperBody = pAnim->IsUpperBody();
                    m_pPlayer->StopAnimSound(!bUpperBody, 0, 0);
                }
            }
        }
        m_pActiveGuide->GuideToWorldPos(p0);
        AddCenterHeight(p0);
        v3copy(vTo, p0);
        V3 v0;
        V3 v1;
        V3 v2;
        if (m_eStatus == eAttached || m_eStatus == eMounting) {
            v3copy(v0, p0);
            m_pActiveGuide->WorldToGuidePos(v0);
            float fAttachDist = m_pActiveGuide->GetAttachDist();
            float fZ = v0[2];
            float fDeltaZ = fAttachDist - fZ;
            v0[2] = DeltaTime() * 10.0f < 1.0f ? fZ + DeltaTime() * fDeltaZ * 10.0f : fZ + fDeltaZ;
            m_pActiveGuide->GuideToWorldPos(v0);
            v3copy(vTo, v0);
        }
        fMaxTurnAngle = fFramesPassed * DegToRad(20.0f);
        v3copy(v1, mFrom);
        v3copy(v2, m_pActiveGuide->GetXAxis());
        vneg(v2);
        vangpul(v0, v1, v2, fMaxTurnAngle);
        v0[1] = 0.0f;
        createmat(mTo, v0, 0);
        NormalizeMat(mTo);
        AdjustGroundToColiAtFeet(vTo);
        return;
    }
}

// 0x003585f0: ZHM3MovementHugWall::MoveDismountForward (552 bytes)
void ZHM3MovementHugWall::MoveDismountForward(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    Animation::Header *pAnim = m_pAnimDismountForwardLean.GetCurrentAnimHeader();
    float fDeltaAnimPrc = DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
    bool bForward = true;
    if (m_eStatus == eDismountForward) {
        m_pCurrentSettings = &m_pAnimDismountForwardLean;
        if (m_fAnimPrc < m_fDismountNoReturn)
            bForward = Hitman()->IsCrouchingMode(true);
        if (bForward || m_fAnimPrc >= 0.8f)
            m_fAnimPrc += fDeltaAnimPrc;
        else
            m_fAnimPrc -= fDeltaAnimPrc;
        if (m_fAnimPrc >= 0.999f) {
            m_fAnimPrc = 0.0f;
            m_eStatus = eDismountForwardFall;
        } else if (m_fAnimPrc <= 0.0f) {
            m_fAnimPrc = 0.0f;
            m_eStatus = eAttached;
            mcpy(mTo, mFrom);
            v3copy(vTo, vFrom);
            return;
        }
    } else if (m_eStatus == eDismountForwardFall) {
        m_pCurrentSettings = &m_pAnimDismountForwardLeanFall;
        m_fAnimPrc += fDeltaAnimPrc;
        if (m_fAnimPrc >= 1.0f) {
            m_fAnimPrc = 0.0f;
            m_eStatus = eInactive;
            SetActiveGuideFromTo(0, mTo, vTo, mFrom, vFrom);
            return;
        }
    }
    GetGroundMovement(pAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
}

// 0x00358818: ZHM3MovementHugWall::MoveDismountLeftRight (548 bytes)
void ZHM3MovementHugWall::MoveDismountLeftRight(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (m_eStatus != eDismountRight) {
        if (m_eStatus == eDismountLeft)
            m_pCurrentSettings = &m_pAnimDismountLedgeLeft;
    } else {
        m_pCurrentSettings = &m_pAnimDismountLedgeRight;
    }
    Animation::Header *pAnim = m_pCurrentSettings->GetCurrentAnimHeader();
    float fDeltaAnimPrc = DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
    bool bForward = true;
    if (m_fAnimPrc < m_fDismountNoReturn) {
        V3 vDismountDirection;
        static const float fCosAngle35 = 0.81915206f;
        v3copy(vDismountDirection, m_pActiveGuide->GetZAxis());
        if (m_eStatus == eDismountRight)
            vneg(vDismountDirection);
        bForward = IsPlayerMovingInDirection(vDismountDirection, fCosAngle35);
    }
    if (bForward || m_fAnimPrc >= m_fDismountNoReturn)
        m_fAnimPrc += fDeltaAnimPrc;
    else
        m_fAnimPrc -= fDeltaAnimPrc;
    if ((!m_bDismountHalfway && m_fAnimPrc >= 1.0f) || (m_bDismountHalfway && m_fAnimPrc >= m_fDismountNoReturn)) {
        m_eStatus = eInactive;
        SetActiveGuideFromTo(0, mTo, vTo, mFrom, vFrom);
    } else if (m_fAnimPrc <= 0.0f) {
        m_eStatus = eAttached;
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
    } else {
        GetGroundMovement(pAnim, mFrom, vFrom, mTo, vTo, vSpeed, bForward);
    }
}

// 0x00358a3c: ZHM3MovementHugWall::MoveMount90DegWall (312 bytes)
void ZHM3MovementHugWall::MoveMount90DegWall(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    switch (m_eStatus) {
    case eMountLedge90DegLeft:
        m_pCurrentSettings = &m_pAnimMountLedge90DegLeft;
        break;
    case eMountLedge90DegRight:
        m_pCurrentSettings = &m_pAnimMountLedge90DegRight;
        break;
    }
    Animation::Header *pAnim = m_pCurrentSettings->m_pLastAnimHeader;
    m_fAnimPrc += DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
    if (m_fAnimPrc >= 1.0f) {
        m_fAnimPrc = 1.0f;
        m_eStatus = eAttached;
    }
    GetGroundMovement(pAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
    if (m_eStatus == eAttached) {
        m_fAnimPrc = 0.0f;
    }
}

// 0x00358b74: ZHM3MovementHugWall::GetGroundMovement (72 bytes)
void ZHM3MovementHugWall::GetGroundMovement(Animation::Header *pAnim, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bForward) {
    GetAnimGroundMovement(pAnim, m_fAnimPrc * (pAnim->m_Frames - 1.0f), mFrom, vFrom, mTo, vTo, vSpeed, false);
}

// 0x00358bbc: ZHM3MovementHugWall::CalcNewSpeed (308 bytes)
void ZHM3MovementHugWall::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    vreset(vSpeed);
    vreset(vAngleSpeed);
    uint32 lStatus = static_cast<ZHitman3 *>(m_pPlayer)->m_CurrentStatus;
    DeltaTime();
    if (lStatus & PLAYER_STATUS_StrafeLeft) {
        m_pCurrentSettings = &m_pMoveLeft;
        const float *vGuideAxis = &m_pActiveGuide->m_mGuide[6];
        vsub(vSpeed, vGuideAxis);
    } else if (lStatus & PLAYER_STATUS_StrafeRight) {
        m_pCurrentSettings = &m_pMoveRight;
        const float *vGuideAxis = &m_pActiveGuide->m_mGuide[6];
        vadd(vSpeed, vGuideAxis);
    } else {
        m_pCurrentSettings = &m_pMoveAmbient;
    }
    float fSpeedScale = 1.0f;
    if (m_pCurrentSettings) {
        fSpeedScale = m_pCurrentSettings->m_fSpeed * 2.3999999f;
    }
    vsetlen(vSpeed, fSpeedScale);
    vSpeed[1] = 0.0f;
}

// 0x00358cf0: ZHM3MovementHugWall::GetActiveAnim (268 bytes)
float ZHM3MovementHugWall::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    *pAnim = m_pCurrentSettings->m_pLastAnimHeader;
    if (m_eStatus == eDismountRight || m_eStatus == eDismountLeft || m_eStatus == eDismountForward || m_eStatus == eMountLedge90DegLeft || m_eStatus == eMountLedge90DegRight) {
        return m_fAnimPrc;
    }
    if (*pAnim == m_pMoveAmbient.m_pLastAnimHeader) {
        float fPrcStep = DeltaTime() * 25.0f / ((*pAnim)->m_Frames - 1.0f);
        m_fAnimPrcAmbient += fPrcStep;
        m_fAnimPrcAmbient = fast_mod(m_fAnimPrcAmbient, 1.0f);
        return m_fAnimPrcAmbient;
    }
    return CalcMovementAnimPrc(*pAnim, m_pCurrentSettings->m_vCycleDir, mFrom, vFrom, mTo, vTo);
}

// 0x00358dfc: ZHM3MovementHugWall::MountLedgeFromWallBelow (296 bytes)
void ZHM3MovementHugWall::MountLedgeFromWallBelow(ZHM3HitmanMovementGuide *pActiveGuide) {
    SetActiveGuide(pActiveGuide);
    Hitman()->ActivateAnim(m_pMountFromWallBelow, ANIMCON_StopMatching | ANIMCON_NotifyMovement);
    V3 vMountPos;
    vreset(vMountPos);
    Hitman()->GetRootPoint(vMountPos);
    pActiveGuide->GetNearestMountPos(vMountPos, false);
    pActiveGuide->WorldToGuidePos(vMountPos);
    vMountPos[2] += MOUNT_FROM_WALL_BELOW_DEPTH;
    pActiveGuide->GuideToWorldPos(vMountPos);
    M33 mMount;
    mcpy(mMount, pActiveGuide->m_mGuide);
    float fContactFrame = GetContactFrame(m_pMountFromWallBelow);
    vMountPos[1] -= MOUNT_FROM_WALL_BELOW_HEIGHT;
    Hitman()->SetActiveAnimDestination(mMount, vMountPos, fContactFrame);
}

// 0x00358f24: ZHM3MovementHugWall::AdjustGroundToColiAtFeet (236 bytes)
void ZHM3MovementHugWall::AdjustGroundToColiAtFeet(float *vTo) {
    COLI coli;
    v3copy(coli.lp, vTo);
    SubCenterHeight(coli.lp);
    coli.lp[1] += GROUND_COLI_START_HEIGHT;
    zmath::vset(coli.ln, 0.0f, GROUND_COLI_LENGTH, 0.0f);
    coli.m_bBothSides = false;
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false)) {
        AddCenterHeight(coli.cp);
        v3copy(vTo, coli.cp);
    }
}

// 0x00359010: ZHM3MovementHugWall::GetAnims (472 bytes)
void ZHM3MovementHugWall::GetAnims() {
    m_pMoveLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/LedgeLeft"));
    m_pMoveRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/LedgeRight"));
    m_pMoveAmbient.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Ambient/UB_Look_Left_Right"));
    m_pMoveDismount.SetAnimHandle(m_pPlayer, FindAnimHandle("/Movement/Walk/Forward"));
    m_pAnimDismountLedgeRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/Ledge_Off_Left"));
    m_pAnimDismountLedgeLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/Ledge_Off_Right"));
    m_pAnimMountLedge90DegLeft.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/LedgeRight_Corner_Back"));
    m_pAnimMountLedge90DegRight.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/LedgeLeft_Corner_Back"));
    m_pAnimLedgeToPipeLeft = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/LedgeToPipe_Right"));
    m_pAnimLedgeToPipeRight = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/LedgeToPipe_Left"));
    m_pMountFromWallBelow = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/LedgeUp"));
    m_pAnimDismountForwardLean.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/Ledge_Lean"));
    m_pAnimDismountForwardLeanFall.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/LedgeToFall"));
}

// 0x003591e8: ZHM3MovementHugWall::LoadSave (68 bytes)
void ZHM3MovementHugWall::LoadSave(ISerializerStream &stream, const bool bSaving) {
    int32 iStatus = m_eStatus;
    stream.Exchange("m_eStatus", iStatus);
    m_eStatus = static_cast<ELedgeStatus>(iStatus);
}

// 0x0035922c: ZHM3MovementClimbBox::ZHM3MovementClimbBox (80 bytes)
ZHM3MovementClimbBox::ZHM3MovementClimbBox(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_pCurrentSettings = 0;
    m_pAnim = 0;
    m_bActive = false;
    m_iActiveAnimSequenceId = 0;
}

// 0x0035927c: ZHM3MovementClimbBox::ClassInit2 (8 bytes)
void ZHM3MovementClimbBox::ClassInit2() {}

// 0x00359284: ZHM3MovementClimbBox::WantControl (560 bytes)
bool ZHM3MovementClimbBox::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_bActive)
        return true;
    if (!Hitman()->IsMovementGuideAllowed())
        return false;
    if (!IsPlayerMoving(Hitman(), vSpeed))
        return false;
    if (Hitman()->IsReloadingOnProgress())
        return false;
    if (Hitman()->IsDoingItemActions())
        return false;
    V3 p2;
    V3 vHitman;
    v3copy(vHitman, Hitman()->m_pBaseGeom->m_vCen);
    Hitman()->GetRootPoint(vHitman);
    ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vHitman, ZHM3HitmanMovementGuide::eClimbBox, 51.0f, 45.0f, p2, 0);
    if (pGuide) {
        static const float fCosAngle45 = 0.70710677f;
        if (!IsPlayerMovingTowardsGuide(p2, fCosAngle45, false))
            return false;
        V3 p1;
        vreset(p1);
        Hitman()->GetRootPoint(p1);
        float fHeight = p2[1] - p1[1];
        if (fHeight < 45.0f)
            return false;
        if ((fHeight >= 45.0f && fHeight < 95.0f) || (fHeight >= 95.0f && fHeight < 150.0f))
            m_pAnim = m_pAnimClimb;
        else if (fHeight > 150.0f)
            return false;
        SetActiveGuide(pGuide);
        m_bActive = true;
        SetupAnimationAndMatPos(p2);
        return true;
    }
    return false;
}

// 0x003594b4: ZHM3MovementClimbBox::GotControl (228 bytes)
void ZHM3MovementClimbBox::GotControl() {
    StartGuideHaptic();
    m_bActive = true;
    Hitman()->DragBody(0);
    Animation::ActiveAnimation *pActiveAnim = m_pPlayer->ActivateAnim(m_pAnim, ANIMCON_StopMatching | ANIMCON_NotifyMovement);
    m_pPlayer->SetActiveAnimDestination(m_mBox, m_vBox, m_fContactFrame);
    m_iActiveAnimSequenceId = pActiveAnim->sequenceId;
    InitGuideEnter();
    Hitman()->OnGenericGuideEnter();
}

// 0x00359598: ZHM3MovementClimbBox::TerminateControl (40 bytes)
bool ZHM3MovementClimbBox::TerminateControl(bool bForce) {
    Hitman()->OnGenericGuideLeave();
    return true;
}

// 0x003595c0: ZHM3MovementClimbBox::RemoveControl (32 bytes)
void ZHM3MovementClimbBox::RemoveControl() {
    m_bActive = false;
    InitGuideLeave();
}

// 0x003595e0: ZHM3MovementClimbBox::AnimEnd (24 bytes)
void ZHM3MovementClimbBox::AnimEnd(Animation::ActiveAnimation *pBoneAnim) {
    if (pBoneAnim->sequenceId == m_iActiveAnimSequenceId) {
        m_bActive = false;
    }
}

// 0x003595f8: ZHM3MovementClimbBox::GetAnims (68 bytes)
void ZHM3MovementClimbBox::GetAnims() {
    m_pAnimClimb = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/TableOn"));
}

// 0x0035963c: ZHM3MovementClimbBox::SetupAnimationAndMatPos (340 bytes)
void ZHM3MovementClimbBox::SetupAnimationAndMatPos(V3 &vNearestPointToGuide) {
    V3 vToGuide;
    V3 vHitmanPos;
    V3 vMoveDirection;
    V3 vBackDirection;
    vreset(vHitmanPos);
    Hitman()->GetRootPoint(vHitmanPos);
    vToGuide[0] = vNearestPointToGuide[0] - vHitmanPos[0];
    vToGuide[1] = 0.0f;
    vToGuide[2] = vNearestPointToGuide[2] - vHitmanPos[2];
    float fDistance = vlen(vToGuide);
    V3 &vMoveSpeed = Hitman()->m_vMoveSpeed;
    float sx = vMoveSpeed[0];
    float sy = vMoveSpeed[1];
    float sz = vMoveSpeed[2];
    vMoveDirection[0] = sx;
    vMoveDirection[2] = sz;
    vBackDirection[0] = sx;
    vBackDirection[2] = sz;
    vMoveDirection[1] = sy;
    vBackDirection[1] = sy;
    vnorm(vBackDirection);
    vneg(vBackDirection);
    createmat(m_mBox, vBackDirection, 0);
    fDistance += 25.0f;
    vsetlen(vMoveDirection, fDistance);
    V3 &vBox = m_vBox;
    vadd(vBox, vHitmanPos, vMoveDirection);
    GetNearestWorldPosToGeom(m_pActiveGuide, vBox);
    m_fContactFrame = GetContactFrame(m_pAnim);
}

// 0x00359794: ZHM3MovementPassObstacle::ZHM3MovementPassObstacle (76 bytes)
ZHM3MovementPassObstacle::ZHM3MovementPassObstacle(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_pCurrentSettings = 0;
    m_pAnim = 0;
    m_bActive = false;
}

// 0x003597e0: ZHM3MovementPassObstacle::ClassInit2 (8 bytes)
void ZHM3MovementPassObstacle::ClassInit2() {}

// 0x003597e8: ZHM3MovementPassObstacle::WantControl (652 bytes)
bool ZHM3MovementPassObstacle::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_bActive)
        return true;
    if (!Hitman()->IsMovementGuideAllowed())
        return false;
    if (!IsPlayerMoving(Hitman(), vSpeed))
        return false;
    if (Hitman()->IsReloadingOnProgress())
        return false;
    if (Hitman()->IsDoingItemActions())
        return false;
    V3 p2;
    V3 vHitman;
    v3copy(vHitman, Hitman()->m_pBaseGeom->m_vCen);
    Hitman()->GetRootPoint(vHitman);
    ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vHitman, ZHM3HitmanMovementGuide::ePassObstacle, 51.0f, 45.0f, p2, 0);
    if (pGuide) {
        static const float fCosAngle45 = 0.70710677f;
        if (!IsPlayerMovingTowardsGuide(p2, fCosAngle45, false))
            return false;
        SetActiveGuide(pGuide);
        V3 p1;
        vreset(p1);
        Hitman()->GetRootPoint(p1);
        float fHeight = p2[1] - p1[1];
        if (fHeight < 45.0f)
            return false;
        if (fHeight >= 45.0f && fHeight < 90.0f) {
            m_pAnim = m_pAnimPassRight40cm;
        } else if (fHeight >= 90.0f && fHeight < 150.0f) {
            bool bRightSide = IsPassingOnRightSide(p2);
            if (Hitman()->IsRunning())
                m_pAnim = bRightSide ? m_pAnimPassLeftRun : m_pAnimPassRightRun;
            else
                m_pAnim = bRightSide ? m_pAnimPassLeftWalk : m_pAnimPassRightWalk;
        } else if (fHeight > 150.0f) {
            SetActiveGuide(0);
            return false;
        }
        SetupAnimAndDest(pGuide, p2);
        m_bActive = true;
        return true;
    }
    return false;
}

// 0x00359a74: ZHM3MovementPassObstacle::GotControl (176 bytes)
void ZHM3MovementPassObstacle::GotControl() {
    StartGuideHaptic();
    m_bActive = true;
    Hitman()->m_pCameraControl->SetVerticalSpringActive(true);
    Hitman()->DragBody(0);
    InitGuideEnter();
    Hitman()->OnGenericGuideEnter();
}

// 0x00359b24: ZHM3MovementPassObstacle::RemoveControl (60 bytes)
void ZHM3MovementPassObstacle::RemoveControl() {
    m_bActive = false;
    Hitman()->m_pCameraControl->SetVerticalSpringActive(false);
    InitGuideLeave();
}

// 0x00359b60: ZHM3MovementPassObstacle::TerminateControl (40 bytes)
bool ZHM3MovementPassObstacle::TerminateControl(bool bForce) {
    Hitman()->OnGenericGuideLeave();
    return true;
}

// 0x00359b88: ZHM3MovementPassObstacle::AnimEnd (24 bytes)
void ZHM3MovementPassObstacle::AnimEnd(Animation::ActiveAnimation *pBoneAnim) {
    if (pBoneAnim->sequenceId == m_iActiveAnimSequenceId) {
        m_bActive = false;
    }
}

// 0x00359ba0: ZHM3MovementPassObstacle::SetupAnimAndDest (488 bytes)
void ZHM3MovementPassObstacle::SetupAnimAndDest(ZHM3HitmanMovementGuide *pGuide, V3 &vNearestPointToGuide) {
    V3 v0;
    V3 vHitman;
    V3 vMoveSpeed;
    M33 m0;
    V3 v1;
    V3 p0;
    vset(vHitman, 0.0f, 0.0f, 0.0f);
    Hitman()->GetRootPoint(vHitman);
    vsub(v0, vNearestPointToGuide, vHitman);
    v0[1] = 0.0f;
    float fDistHitmanNearPoint = vlen(v0);
    vcopy(vMoveSpeed, Hitman()->GetMoveSpeed());
    v3copy(v1, v0);
    vneg(v1);
    createmat(m0, v1, 0);
    vsetlen(vMoveSpeed, fDistHitmanNearPoint);
    vadd(p0, vHitman, vMoveSpeed);
    GetNearestWorldPosToGeom(pGuide, p0);
    Animation::ActiveAnimation *pActiveAnim = m_pPlayer->ActivateAnim(m_pAnim, ANIMCON_StopMatching | ANIMCON_NotifyMovement);
    m_iActiveAnimSequenceId = pActiveAnim->sequenceId;
    float fAnimDestFrame = GetContactFrame(m_pAnim);
    if (fAnimDestFrame < 1.0f) {
        if (m_pAnim == m_pAnimPassRightRun || m_pAnim == m_pAnimPassLeftRun) {
            fAnimDestFrame = 8.0f;
        } else {
            fAnimDestFrame = 15.0f;
        }
    }
    m_pPlayer->SetActiveAnimDestination(m0, p0, fAnimDestFrame);
}

// 0x00359d88: ZHM3MovementPassObstacle::IsPassingOnRightSide (128 bytes)
bool ZHM3MovementPassObstacle::IsPassingOnRightSide(V3 &vPassPoint) {
    V3 vGuidePoint;
    v3copy(vGuidePoint, vPassPoint);
    ZHM3MovementGuideTools::m_pActiveGuide->WorldToGuidePos(vGuidePoint);
    return (vGuidePoint[2] > 0.0f && vGuidePoint[0] < 0.0f) || (vGuidePoint[2] < 0.0f && vGuidePoint[0] > 0.0f);
}

// 0x00359e08: ZHM3MovementPassObstacle::GetAnims (228 bytes)
void ZHM3MovementPassObstacle::GetAnims() {
    m_pAnimPassLeftRun = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PassObstacle_100_Left_Run"));
    m_pAnimPassLeftWalk = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PassObstacle_100_Left_Walk"));
    m_pAnimPassRightRun = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PassObstacle_100_Right_Run"));
    m_pAnimPassRightWalk = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PassObstacle_100_Right_Walk"));
    m_pAnimPassRight40cm = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PassObstacle_50_Left_Run"));
}

// 0x00359eec: ZHM3MovementClimbThroughWindow::ZHM3MovementClimbThroughWindow (80 bytes)
ZHM3MovementClimbThroughWindow::ZHM3MovementClimbThroughWindow(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_pAnim = 0;
    m_pCurrentSettings = 0;
    m_eStatus = eInactive;
    m_bPlayAnimMirrored = false;
}

// 0x00359f3c: ZHM3MovementClimbThroughWindow::ClassInit2 (8 bytes)
void ZHM3MovementClimbThroughWindow::ClassInit2() {}

// 0x00359f44: ZHM3MovementClimbThroughWindow::WantControl (1072 bytes)
bool ZHM3MovementClimbThroughWindow::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_eStatus != eInactive) {
        return true;
    }
    if (!Hitman()->IsMovementGuideAllowed()) {
        return false;
    }
    if (Hitman()->IsReloadingOnProgress()) {
        return false;
    }
    if (Hitman()->IsDoingItemActions()) {
        return false;
    }
    if (Hitman()->GetActiveMovementType() != HM3MC_WALLHUG) {
        if (!IsPlayerMovingStoodStill(Hitman(), vSpeed)) {
            return false;
        }
    }
    V3 p1;
    V3 vHitman;
    v3copy(vHitman, Hitman()->m_pBaseGeom->m_vCen);
    Hitman()->GetRootPoint(vHitman);
    ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vHitman, ZHM3HitmanMovementGuide::eWindow, 70.0f, 180.0f, p1, 0);
    if (pGuide) {
        static const float fCosAngle45 = 0.70710677f;
        static const float fCosAngle35 = 0.81915206f;
        static const float fCosAngle15 = 0.9659258f;
        static const float fCosAngle5 = 0.9961937f;
        static const float fCosAngle55 = 0.57357645f;
        V3 vNormal;
        V3 p2;
        v3copy(vNormal, pGuide->GetXAxis());
        vreset(p2);
        Hitman()->GetRootPoint(p2);
        pGuide->WorldToGuidePos(p2);
        if (p2[2] > 0.0f) {
            vneg(vNormal);
        }
        if (!IsPlayerMovingInDirection(vNormal, fCosAngle55)) {
            return false;
        }
        bool bWasStandingOnLedge = Hitman()->GetActiveMovementType() == HM3MC_WALLHUG;
        if (bWasStandingOnLedge) {
            V3 vHM;
            V3 vLedgeDir;
            V3 vTmp;
            vreset(vHM);
            Hitman()->GetRootPoint(vHM);
            pGuide->WorldToGuidePos(vHM);
            if (ZAbs(vHM[0]) > pGuide->GetSize()[0] + 15.0f) {
                return false;
            }
            pGuide->GuideToWorldPos(vHM);
            m_pActiveGuide->GetRootNormal(vLedgeDir);
            vaddscalar(vTmp, vHM, vLedgeDir, 100.0f);
            vneg(vLedgeDir);
            vnorm(vLedgeDir);
            createmat(m_mLedge, vLedgeDir, 0);
            Hitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::e3rdPersonCamera);
        }
        SetActiveGuide(pGuide);
        m_eStatus = eStartMatPos;
        if (m_pAnimClimbThroughWindowLow && m_pActiveGuide->m_pBaseGeom->m_vSize[1] <= 30.0f) {
            m_pAnim = m_pAnimClimbThroughWindowLow;
        } else {
            m_pAnim = m_pAnimClimbThroughWindowLeft;
        }
        mcpy(m_mStart, m0);
        v3copy(m_vStart, p0);
        SubCenterHeight(m_vStart);
        CalcWindowMatPos();
        m_fAlignPrc = 0.0f;
        if (bWasStandingOnLedge) {
            if (Hitman()->IsCollisionEnabled()) {
                Hitman()->DisableCollision();
            }
            InitAnimGroundMovement(m_pAnimClimbThroughWindowTurn180, 0.0f);
            m_eStatus = eTurningOnLedge;
            m_fAnimPrc = 0.0f;
            m_fAlignPrc = 1.0f;
        }
        GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
        return true;
    }
    return false;
}

// 0x0035a374: ZHM3MovementClimbThroughWindow::CalcWindowMatPos (548 bytes)
void ZHM3MovementClimbThroughWindow::CalcWindowMatPos() {
    bool bLargeWindow = m_pActiveGuide->m_vGuideSize[0] > 50.000122f;
    V3 p0;
    V3 v0;
    vreset(p0);
    Hitman()->GetRootPoint(p0);
    m_pActiveGuide->WorldToGuidePos(p0);
    v3copy(v0, m_pActiveGuide->GetXAxis());
    if (p0[2] <= 0.0f)
        vneg(v0);
    createmat(m_mWindowMat, v0, m_pActiveGuide->GetYAxis());
    if (p0[2] > 0.0f)
        v3copy(m_vWindowPos, m_pActiveGuide->m_vGuideStartPosA);
    else
        v3copy(m_vWindowPos, m_pActiveGuide->m_vGuideStartPosB);
    if (m_pAnim == m_pAnimClimbThroughWindowLow) {
        m_pActiveGuide->WorldToGuidePos(m_vWindowPos);
        if (m_vWindowPos[2] > 0.0f)
            m_vWindowPos[2] = 40.0f;
        else
            m_vWindowPos[2] = -40.0f;
        m_pActiveGuide->GuideToWorldPos(m_vWindowPos);
    }
    if (bLargeWindow)
        CalcLargeWindowProperties();
    vreset(m_vCameraPos1);
    m_vCameraPos1[2] = p0[2] > 0.0f ? -175.0f : 175.0f;
    m_vCameraPos1[1] = 50.0f;
    m_pActiveGuide->GuideToWorldPos(m_vCameraPos1);
    v3copy(p0, m_pActiveGuide->m_vGuideOrigo);
    p0[1] += 50.0f;
    Hitman()->m_pCameraControl->SetAndActivatePositionalCamera(m_vCameraPos1, p0);
}

// 0x0035a598: ZHM3MovementClimbThroughWindow::CalcLargeWindowProperties (912 bytes)
void ZHM3MovementClimbThroughWindow::CalcLargeWindowProperties() {
    bool bUseCenterPos = false;
    V3 p0;
    V3 p1;
    v3copy(p1, m_vWindowPos);
    m_pActiveGuide->WorldToGuidePos(p1);
    vreset(p0);
    Hitman()->GetRootPoint(p0);
    m_pActiveGuide->WorldToGuidePos(p0);
    bool bIsThereFrame = CheckForWindowFrame(p0);
    if (p0[2] > 0.0f) {
        V3 vPosA;
        m_bPlayAnimMirrored = false;
        v3copy(vPosA, m_pActiveGuide->GetStartPosA());
        m_pActiveGuide->WorldToGuidePos(vPosA);
        if (ZAbs(vPosA[0]) - ZAbs(p0[0]) < ZAbs(p0[0])) {
            v3copy(m_vWindowPos, vPosA);
        } else {
            bUseCenterPos = true;
            v3copy(m_vWindowPos, vPosA);
            m_vWindowPos[0] = 0.0f;
        }
        if (!bIsThereFrame && !bUseCenterPos) {
            m_vWindowPos[0] -= 20.0f;
        }
        if (p0[0] < 0.0f) {
            m_vWindowPos[0] = -m_vWindowPos[0];
            if (!bUseCenterPos) {
                m_bPlayAnimMirrored = true;
                if (Hitman()->IsCarryingSuitcase(false)) {
                    if (bIsThereFrame) {
                        bIsThereFrame = false;
                        m_vWindowPos[0] += 20.0f;
                    }
                }
            }
        }
    } else {
        V3 vPosB;
        m_bPlayAnimMirrored = false;
        v3copy(vPosB, m_pActiveGuide->GetStartPosB());
        m_pActiveGuide->WorldToGuidePos(vPosB);
        if (ZAbs(vPosB[0]) - ZAbs(p0[0]) < ZAbs(p0[0])) {
            v3copy(m_vWindowPos, vPosB);
        } else {
            bUseCenterPos = true;
            v3copy(m_vWindowPos, vPosB);
            m_vWindowPos[0] = 0.0f;
        }
        if (!bIsThereFrame && !bUseCenterPos) {
            m_vWindowPos[0] -= -20.0f;
        }
        if (p0[0] > 0.0f) {
            m_vWindowPos[0] = -m_vWindowPos[0];
            if (!bUseCenterPos) {
                m_bPlayAnimMirrored = true;
                if (Hitman()->IsCarryingSuitcase(false)) {
                    if (bIsThereFrame) {
                        bIsThereFrame = false;
                        m_vWindowPos[0] += -20.0f;
                    }
                }
            }
        }
    }
    if (bIsThereFrame && !bUseCenterPos) {
        m_pAnim = m_pAnimClimbThroughWindowLeft;
    } else {
        m_pAnim = m_pAnimClimbThroughWindow;
        if (m_vWindowPos[2] > 0.0f) {
            m_vWindowPos[2] += 20.0f;
        } else {
            m_vWindowPos[2] -= 20.0f;
        }
    }
    if (m_pAnimClimbThroughWindowLow) {
        if (m_pActiveGuide->m_pBaseGeom->m_vSize[1] < 30.0f) {
            m_pAnim = m_pAnimClimbThroughWindowLow;
            m_bPlayAnimMirrored = false;
            if (m_vWindowPos[2] > 0.0f) {
                m_vWindowPos[2] = 40.0f;
            } else {
                m_vWindowPos[2] = -40.0f;
            }
        }
    }
    m_pActiveGuide->GuideToWorldPos(m_vWindowPos);
}

// 0x0035a928: ZHM3MovementClimbThroughWindow::CheckForWindowFrame (292 bytes)
bool ZHM3MovementClimbThroughWindow::CheckForWindowFrame(float *p0) {
    V3 vFrom;
    zmath::vset(vFrom, 0.0f, WINDOW_FRAME_CHECK_HEIGHT, 0.0f);
    V3 vTo;
    zmath::vset(vTo, m_pActiveGuide->m_vGuideSize[0] + WINDOW_FRAME_CHECK_MARGIN, WINDOW_FRAME_CHECK_HEIGHT);
    if (p0[0] < vFrom[0]) {
        vTo[0] = -vTo[0];
    }
    m_pActiveGuide->GuideToWorldPos(vFrom);
    m_pActiveGuide->GuideToWorldPos(vTo);
    COLI coli;
    v3copy(coli.lp, vFrom);
    vsub(coli.ln, vTo, vFrom);
    coli.m_bBothSides = true;
    return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, 0x7f, GEOMCLASS_StdObj, true, false) != false;
}

// 0x0035aa4c: ZHM3MovementClimbThroughWindow::GotControl (252 bytes)
OBM_FN void ZHM3MovementClimbThroughWindow::GotControl() {
    StartGuideHaptic();
    Hitman()->m_bCameraToggleAllowed = false;
    Hitman()->DragBody(0);
    InitGuideEnter();
    Hitman()->OnGenericGuideEnter();
    Hitman()->m_bLandingOnLedge = false;
    if (m_eStatus == eTurningOnLedge) {
        if (Hitman()->IsCollisionEnabled()) {
            Hitman()->DisableCollision();
        }
    }
}

// 0x0035ab48: ZHM3MovementClimbThroughWindow::TerminateControl (140 bytes)
OBM_FN bool ZHM3MovementClimbThroughWindow::TerminateControl(bool bForce) {
    StartGuideHaptic();
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
    m_bPlayAnimMirrored = false;
    Hitman()->OnGenericGuideLeave();
    return true;
}

// 0x0035abd4: ZHM3MovementClimbThroughWindow::RemoveControl (248 bytes)
void ZHM3MovementClimbThroughWindow::RemoveControl() {
    m_eStatus = eInactive;
    Hitman()->EnableCollision();
    InitGuideLeave();
    V3 vHitmanPos;
    vreset(vHitmanPos);
    Hitman()->GetRootPoint(vHitmanPos);
    V3 vGuidePos;
    ZHM3HitmanMovementGuide *pLedgeGuide = GetNearbyGuide(vHitmanPos, ZHM3HitmanMovementGuide::eLedge, 50.0f, 180.0f, vGuidePos, 0);
    if (pLedgeGuide) {
        SetActiveGuide(pLedgeGuide);
        Hitman()->GetMovementHugWall()->m_eStatus = ZHM3MovementHugWall::eAttached;
        Hitman()->m_bLandingOnLedge = true;
    }
    Hitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    Hitman()->m_bCameraToggleAllowed = true;
}

// 0x0035accc: ZHM3MovementClimbThroughWindow::AnimEnd (68 bytes)
void ZHM3MovementClimbThroughWindow::AnimEnd(Animation::ActiveAnimation *pBoneAnim) {
    Animation::Header *pAnim = pBoneAnim->header;
    if (pAnim == m_pAnimClimbThroughWindowTurn180) {
        m_eStatus = eStartMatPos;
    } else if (pAnim == m_pAnimClimbThroughWindow || pAnim == m_pAnimClimbThroughWindowLow || pAnim == m_pAnimClimbThroughWindowLeft) {
        m_eStatus = eInactive;
    }
}

// 0x0035ad10: ZHM3MovementClimbThroughWindow::GetActiveAnim (204 bytes)
float ZHM3MovementClimbThroughWindow::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    if (m_eStatus == eTurningOnLedge) {
        float fPrcStep = 25.0f / (m_pAnimClimbThroughWindowTurn180->m_Frames - 1);
        fPrcStep *= DeltaTime();
        float fAnimPrc = m_fAnimPrc + fPrcStep;
        *pAnim = m_pAnimClimbThroughWindowTurn180;
        m_fAnimPrc = fAnimPrc;
        if (1.0f < fAnimPrc) {
            m_eStatus = eStartMatPos;
            return 1.0f;
        }
        return fAnimPrc;
    }
    *pAnim = 0;
    return 1.0f;
}

// 0x0035addc: ZHM3MovementClimbThroughWindow::Move (836 bytes)
void ZHM3MovementClimbThroughWindow::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (!m_pActiveGuide) {
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        vsub(vSpeed, vTo, vFrom);
        return;
    }
    if (m_eStatus == eTurningOnLedge) {
        V3 v0;
        V3 vZ0;
        V3 vZ1;
        vpul(v0, m_vStart, m_vWindowPos, m_fAnimPrc);
        v3copy(vZ0, &m_mLedge[0]);
        v3copy(vZ1, &m_mWindowMat[0]);
        vnorm(vZ0);
        vnorm(vZ1);
        float fOrigAngle = safe_acos(ZDot(vZ0, vZ1));
        float fAngle = DegToRad(ZMIN(ZAbs(RadToDeg(fOrigAngle)), 179.99988f) * m_fAnimPrc);
        V3 axis;
        zmath::vset(axis, 0.0f, fAngle, 0.0f);
        vrot(vZ1, vZ0, axis);
        createmat(mTo, vZ1, 0);
        AddCenterHeight(v0);
        v3copy(vTo, v0);
        vsub(vSpeed, vTo, vFrom);
        return;
    }
    V3 p0;
    vpul(p0, m_vStart, m_vWindowPos, m_fAlignPrc);
    mpul(mTo, m_mStart, m_mWindowMat, m_fAlignPrc);
    AddCenterHeight(p0);
    v3copy(vTo, p0);
    if (m_eStatus == eStartMatPos && m_fAlignPrc >= 1.0f) {
        m_eStatus = eClimbing;
        int32 animControl = ANIMCON_StopMatching | ANIMCON_NotifyMovement;
        if (m_bPlayAnimMirrored) {
            animControl = ANIMCON_Mirror | ANIMCON_StopMatching | ANIMCON_NotifyMovement;
        }
        m_pPlayer->ActivateAnim(m_pAnim, animControl);
        V3 vGuideOrigo;
        v3copy(vGuideOrigo, m_pActiveGuide->GetOrigo());
        if (Hitman()->IsCollisionEnabled()) {
            Hitman()->DisableCollision();
        }
    }
    m_fAlignPrc += DeltaTime() * 8.0f;
}

// 0x0035b120: ZHM3MovementClimbThroughWindow::GetAnims (188 bytes)
void ZHM3MovementClimbThroughWindow::GetAnims() {
    m_pAnimClimbThroughWindowLeft = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/WindowIn"));
    m_pAnimClimbThroughWindow = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PassObstacle_100_Right_Walk"));
    m_pAnimClimbThroughWindowLow = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/Window_Low"));
    m_pAnimClimbThroughWindowTurn180 = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/WindowIn_180"));
}

// 0x0035b1dc: ZHM3MovementClimbThroughWindow::LoadSave (68 bytes)
void ZHM3MovementClimbThroughWindow::LoadSave(ISerializerStream &stream, const bool bSaving) {
    int32 iStatus = m_eStatus;
    stream.Exchange("m_eStatus", iStatus);
    m_eStatus = static_cast<EClimbWindowStatus>(iStatus);
}

// 0x0035b224: ZHM3MovementScaleWall::ZHM3MovementScaleWall (76 bytes)
ZHM3MovementScaleWall::ZHM3MovementScaleWall(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_pAnim = 0;
    m_pCurrentSettings = 0;
    m_eStatus = eInactive;
}

// 0x0035b270: ZHM3MovementScaleWall::ClassInit2 (8 bytes)
void ZHM3MovementScaleWall::ClassInit2() {}

// 0x0035b278: ZHM3MovementScaleWall::WantControl (500 bytes)
bool ZHM3MovementScaleWall::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_eStatus != eInactive) {
        return true;
    }
    if (!Hitman()->IsMovementGuideAllowed()) {
        return false;
    }
    if (!IsPlayerMoving(Hitman(), vSpeed)) {
        return false;
    }
    if (Hitman()->IsReloadingOnProgress()) {
        return false;
    }
    if (Hitman()->IsDoingItemActions()) {
        return false;
    }
    V3 p2;
    V3 vHitman;
    vreset(vHitman);
    Hitman()->GetRootPoint(vHitman);
    ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vHitman, ZHM3HitmanMovementGuide::eScaleWall, 60.0f, 45.0f, p2, 0);
    if (pGuide) {
        if (!IsPlayerMovingTowardsGuide(p2, 0.70710677f, false)) {
            return false;
        }
        V3 vGuidePos;
        vcopy(vGuidePos, vHitman);
        pGuide->WorldToGuidePos(vGuidePos);
        V3 &vGuideSize = pGuide->m_vGuideSize;
        if (ZAbs(vGuidePos[0]) > vGuideSize[0] * 2.0f) {
            return false;
        }
        if (ZAbs(vGuidePos[2]) < vGuideSize[2] * 2.0f) {
            return false;
        }
        float fTriggerHeight = vGuideSize[1] * 2.0f;
        if (ZAbs(fTriggerHeight + vGuidePos[1]) < 10.0f) {
            m_fGuideTriggerHeight = fTriggerHeight;
            SetActiveGuide(pGuide);
            CalcStartPos(vGuidePos);
            return true;
        }
    }
    return false;
}

// 0x0035b46c: ZHM3MovementScaleWall::CalcStartPos (916 bytes)
void ZHM3MovementScaleWall::CalcStartPos(float *p0) {
    if (m_fGuideTriggerHeight > 90.0f && m_fGuideTriggerHeight < 110.0f) {
        m_pAnim = m_pAnimPullUpWall100;
    } else if (m_fGuideTriggerHeight > 170.0f && m_fGuideTriggerHeight < 190.0f) {
        m_pAnim = m_pAnimPullUpWall180;
    } else {
        m_pAnim = m_pAnimPullUpWall230;
    }
    m_fAnimDestFrame = GetJumpContactFrame(m_pAnim);
    if (m_fAnimDestFrame < 0.0001220703125f) {
        m_fAnimDestFrame = m_pAnim == m_pAnimPullUpWall100 ? 5.0f : 16.0f;
    }
    V3 v0;
    V3 p1;
    static const float fMountSafeWidthDist = 30.0f;
    vreset(v0);
    p1[0] = (fMountSafeWidthDist - m_pActiveGuide->GetSize()[0] > p0[0] ? fMountSafeWidthDist - m_pActiveGuide->GetSize()[0] : p0[0]) < m_pActiveGuide->GetSize()[0] - fMountSafeWidthDist
        ? (fMountSafeWidthDist - m_pActiveGuide->GetSize()[0] > p0[0] ? fMountSafeWidthDist - m_pActiveGuide->GetSize()[0] : p0[0])
        : m_pActiveGuide->GetSize()[0] - fMountSafeWidthDist;
    p1[1] = 0.0f;
    p1[2] = (fMountSafeWidthDist - m_pActiveGuide->GetSize()[2] > p0[2] ? fMountSafeWidthDist - m_pActiveGuide->GetSize()[2] : p0[2]) < m_pActiveGuide->GetSize()[2] - fMountSafeWidthDist
        ? (fMountSafeWidthDist - m_pActiveGuide->GetSize()[2] > p0[2] ? fMountSafeWidthDist - m_pActiveGuide->GetSize()[2] : p0[2])
        : m_pActiveGuide->GetSize()[2] - fMountSafeWidthDist;
    if (ZAbs(p0[0]) < m_pActiveGuide->GetSize()[0]) {
        v0[2] = p0[2] < 0.0f ? -1.0f : 1.0f;
    } else if (ZAbs(p0[2]) < m_pActiveGuide->GetSize()[2]) {
        v0[0] = p0[0] < 0.0f ? -1.0f : 1.0f;
    } else {
        v0[2] = p0[2] < 0.0f ? -1.0f : 1.0f;
    }
    vsetlen(v0, 40.0f);
    vadd(p1, v0);
    if (m_pAnim == m_pAnimPullUpWall100) {
        p1[1] -= 100.0f;
    } else {
        p1[1] -= 170.0f;
    }
    m_pActiveGuide->GuideToWorldPos(p1);
    V3 p2;
    v3copy(p2, p1);
    p2[1] -= m_fGuideTriggerHeight;
    v3copy(m_vAnimDest, p1);
    m_pActiveGuide->GuideToWorldVect(v0);
    createmat(m_mAnimDest, v0, 0);
    NormalizeMat(m_mAnimDest);
}

// 0x0035b800: ZHM3MovementScaleWall::GotControl (284 bytes)
void ZHM3MovementScaleWall::GotControl() {
    StartGuideHaptic();
    m_pPlayer->ActivateAnim(m_pAnim, ANIMCON_StopMatching | ANIMCON_NotifyMovement);
    m_pPlayer->SetActiveAnimDestination(m_mAnimDest, m_vAnimDest, m_fAnimDestFrame);
    Hitman()->m_pCameraControl->PushCameraMode(ZHM3Camera::e3rdPersonCamera);
    Hitman()->m_pCameraControl->PushDesiredFocalDistPrc(0.0f);
    Hitman()->m_pCameraControl->SetVerticalSpringActive(true);
    Hitman()->m_bCameraToggleAllowed = false;
    Hitman()->DragBody(0);
    InitGuideEnter();
    Hitman()->OnGenericGuideEnter();
}

// 0x0035b91c: ZHM3MovementScaleWall::TerminateControl (136 bytes)
bool ZHM3MovementScaleWall::TerminateControl(bool bForce) {
    StartGuideHaptic();
    Hitman()->m_pCameraControl->PopDesiredFocalDistPrc();
    Hitman()->OnGenericGuideLeave();
    return true;
}

// 0x0035b9a4: ZHM3MovementScaleWall::RemoveControl (96 bytes)
void ZHM3MovementScaleWall::RemoveControl() {
    m_eStatus = eInactive;
    Hitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    Hitman()->m_pCameraControl->SetVerticalSpringActive(false);
    Hitman()->m_bCameraToggleAllowed = true;
    InitGuideLeave();
}

// 0x0035ba04: ZHM3MovementScaleWall::AnimEnd (24 bytes)
void ZHM3MovementScaleWall::AnimEnd(Animation::ActiveAnimation *pBoneAnim) {
    if (pBoneAnim->header == m_pAnim) {
        m_eStatus = eInactive;
    }
}

// 0x0035ba1c: ZHM3MovementScaleWall::GetAnims (236 bytes)
void ZHM3MovementScaleWall::GetAnims() {
    m_pAnimPullUpWall230 = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/Wall230_Up"));
    m_pAnimPullUpWall180 = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/Wall180_Up"));
    m_pAnimJumpDownWall230 = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/Wall230_Down"));
    m_pAnimJumpDownWall180 = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/Wall230_Down"));
    m_pAnimPullUpWall100 = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/Climb_Wall100_Over"));
}

// 0x0035bb08: ZHM3MovementScaleWall::LoadSave (68 bytes)
void ZHM3MovementScaleWall::LoadSave(ISerializerStream &stream, const bool bSaving) {
    int32 iStatus = m_eStatus;
    stream.Exchange("m_eStatus", iStatus);
    m_eStatus = static_cast<EPullUpStatus>(iStatus);
}

// 0x0035bb4c: ZHM3MovementClimbVerticalLine::ZHM3MovementClimbVerticalLine (80 bytes)
ZHM3MovementClimbVerticalLine::ZHM3MovementClimbVerticalLine(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_pCurrentSettings = 0;
    m_pAnim = 0;
    m_eStatus = eInactive;
    m_fClimbPrc = 0.0f;
}

// 0x0035bb9c: ZHM3MovementClimbVerticalLine::WantControl (972 bytes)
bool ZHM3MovementClimbVerticalLine::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (!Hitman()->IsMovementGuideAllowed() && !Hitman()->IsInScopeMode()) {
        return false;
    }
    if (Hitman()->IsReloadingOnProgress()) {
        return false;
    }
    V3 p2;
    V3 vHitman;
    V3 vh;
    vreset(vHitman);
    Hitman()->GetRootPoint(vHitman);
    v3copy(vh, vHitman);
    ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vHitman, ZHM3HitmanMovementGuide::eAnyGuide, GetTriggerDist(), GetTriggerAngle(), p2, 0);
    if (pGuide) {
        if (pGuide->m_eGuideType != m_eType) {
            return false;
        }
        if (!CanMountFromTop(pGuide)) {
            return false;
        }
        static const float fCosAngle45 = 0.70710677f;
        float fDiffBottom = pGuide->GetStartPosA()[1] - vHitman[1];
        float fDiffTop = pGuide->GetStartPosB()[1] - vHitman[1];
        if (ZAbs(fDiffBottom) < ZAbs(fDiffTop)) {
            if (Hitman()->IsInScopeMode()) {
                return false;
            }
            if (Hitman()->IsDoingItemActions()) {
                return false;
            }
            if (!IsPlayerMovingTowardsGuide(p2, fCosAngle45, false)) {
                return false;
            }
        } else {
            if (m_eType == ZHM3HitmanMovementGuide::eDrainPipe) {
                if (((pGuide->m_iMountDismountMask >> ZHM3HitmanMovementGuide::eMountTop) & 1) == 0) {
                    return false;
                }
            }
            if (!IsPlayerMovingTowardsGuide(p2, m_eType == ZHM3HitmanMovementGuide::eDrainPipe ? 0.0f : fCosAngle45, true)) {
                return false;
            }
        }
        SetActiveGuide(pGuide);
        V3 v0;
        V3 v1;
        V3 vHitmanPos;
        vreset(vHitmanPos);
        Hitman()->GetRootPoint(vHitmanPos);
        vsub(v0, m_pActiveGuide->GetStartPosA(), vHitmanPos);
        vsub(v1, m_pActiveGuide->GetStartPosB(), vHitmanPos);
        if (vlen2(v1) > vlen2(v0)) {
            m_eStatus = eMountBelow;
            v3copy(m_vMountDismountPos, m_pActiveGuide->GetStartPosA());
            vaddscalar(m_vMountDismountPos, m_pActiveGuide->GetXAxis(), m_pActiveGuide->GetAttachDist());
            OnMountBelow();
        } else {
            m_eStatus = eMountAbove;
            v3copy(m_vMountDismountPos, m_pActiveGuide->GetStartPosB());
            vaddscalar(m_vMountDismountPos, m_pActiveGuide->GetXAxis(), m_pActiveGuide->GetAttachDist());
            OnMountAbove();
        }
        vreset(m_vMountDismountVect);
        Hitman()->GetRootPoint(m_vMountDismountVect);
        vsub(m_vMountDismountVect, m_vMountDismountPos);
        m_fMountDismountAnimPrc = 0.0f;
        return true;
    }
    return false;
}

// 0x0035bf68: ZHM3MovementClimbVerticalLine::OnMountBelow (288 bytes)
void ZHM3MovementClimbVerticalLine::OnMountBelow() {
    V3 vMountDirection;
    zmath::vset(vMountDirection, 0.0f, 0.0f, 1.0f);
    m_pActiveGuide->GuideToWorldVect(vMountDirection);
    M33 mMount;
    createmat(mMount, vMountDirection, 0);
    Animation::Header *pAnim = GetAnimMount();
    m_vMountDismountPos[1] += GetMountAddHeight();
    float fContactFrame = GetContactFrame(pAnim);
    if (fContactFrame <= FRAME_EPSILON) {
        fContactFrame = pAnim->m_Frames - 1;
    }
    Hitman()->ActivateAnim(pAnim, ANIMCON_StopMatching);
    Hitman()->SetActiveAnimDestination(mMount, m_vMountDismountPos, fContactFrame);
}

// 0x0035c088: ZHM3MovementClimbVerticalLine::OnMountAbove (8 bytes)
void ZHM3MovementClimbVerticalLine::OnMountAbove() {}

// 0x0035c090: ZHM3MovementClimbVerticalLine::CanMountFromTop (144 bytes)
bool ZHM3MovementClimbVerticalLine::CanMountFromTop(ZHM3HitmanMovementGuide *pGuide) {
    if (((pGuide->m_iMountDismountMask >> ZHM3HitmanMovementGuide::eMountTop) & 1) != 1) {
        V3 vHitmanPos;
        vreset(vHitmanPos);
        Hitman()->GetRootPoint(vHitmanPos);
        const float *vGuideTop = pGuide->m_vGuideStartPosB;
        V3 vGuideStartPos;
        v3copy(vGuideStartPos, vGuideTop);
        if (vGuideStartPos[1] + 30.0f <= vHitmanPos[1]) {
            return false;
        }
    }
    return true;
}

// 0x0035c120: ZHM3MovementClimbVerticalLine::GotControl (312 bytes)
void ZHM3MovementClimbVerticalLine::GotControl() {
    StartGuideHaptic();
    m_pPlayer->m_CurrentStatus |= PLAYER_STATUS_AttachedToGuide;
    Hitman()->DisableCollision();
    Hitman()->SetStrafeModeActive(true);
    Hitman()->m_bCameraToggleAllowed = false;
    Hitman()->m_pCameraControl->PushCameraMode(ZHM3Camera::e3rdPersonCamera);
    Hitman()->m_pCameraControl->PushDesiredFocalDistPrc(0.0f);
    Hitman()->m_pCameraControl->SetVerticalSpringActive(true);
    Hitman()->DragBody(0);
    m_fClimbPrc = 0.0f;
    m_fAnimPrc = 0.0f;
    InitGuideEnter();
    if (m_eStatus == eInactive) {
        m_eStatus = eAmbient;
    }
}

// 0x0035c258: ZHM3MovementClimbVerticalLine::TerminateControl (216 bytes)
bool ZHM3MovementClimbVerticalLine::TerminateControl(bool bForce) {
    StartGuideHaptic();
    m_pPlayer->m_CurrentStatus &= ~PLAYER_STATUS_AttachedToGuide;
    Hitman()->EnableCollision();
    Hitman()->m_bStrafeModeActive = false;
    Hitman()->m_pCameraControl->PopDesiredFocalDistPrc();
    Hitman()->m_pCameraControl->SetVerticalSpringActive(false);
    Hitman()->OnClimbGuideLeave();
    return true;
}

// 0x0035c330: ZHM3MovementClimbVerticalLine::RemoveControl (72 bytes)
void ZHM3MovementClimbVerticalLine::RemoveControl() {
    Hitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    Hitman()->m_bCameraToggleAllowed = true;
    InitGuideLeave();
}

// 0x0035c378: ZHM3MovementClimbVerticalLine::Move (1608 bytes)
void ZHM3MovementClimbVerticalLine::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (!m_pActiveGuide) {
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        vsub(vSpeed, vTo, vFrom);
        return;
    }
    float fFramesPassed = DeltaTime() * 25.0f;
    uint32 lStatus = m_pPlayer->m_CurrentStatus;
    uint32 lStatusExtended = Hitman()->m_CurrentStatusExtended;
    bool bMoveUp = (lStatus & PLAYER_STATUS_Walking) && !(lStatus & PLAYER_STATUS_Backward);
    bool bMoveDown = (lStatus & PLAYER_STATUS_Walking) && (lStatus & PLAYER_STATUS_Backward);
    bool bLean = (lStatusExtended & STATUSEXT_CrouchSneaking) && !bMoveUp;
    if (bLean && m_eStatus == eAmbient) {
        m_eStatus = eLean;
        InitAnimGroundMovement(0, 0.0f);
        m_fAnimPrc = 0.0f;
    } else if (m_eStatus == eAmbient || m_eStatus == eClimbUp || m_eStatus == eClimbDown) {
        if (bMoveUp) {
            m_eStatus = eClimbUp;
        } else if (bMoveDown) {
            m_eStatus = eClimbDown;
        }
    }
    switch (m_eStatus) {
    case eMountBelow:
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        m_eStatus = eAmbient;
        return;
    case eMountAbove:
        MoveMount(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    case eDismountBelow:
    case eDismountAbove:
        MoveDismount(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    case eLean:
    case eFall:
        MoveLeanFall(mFrom, vFrom, mTo, vTo, vSpeed);
        break;
    default: {
        V3 vAngleSpeed;
        V3 p0;
        CalcNewSpeed(mFrom, vFrom, vSpeed, vAngleSpeed);
        vaddscalar(vTo, vFrom, vSpeed, fFramesPassed);
        v3copy(p0, vTo);
        SubCenterHeight(p0);
        m_pActiveGuide->WorldToGuidePos(p0);
        if (m_eStatus == eClimbDown && p0[1] < m_pActiveGuide->GetMoveMin()[1] - 1.0f) {
            m_fMountDismountAnimPrc = 0.0f;
            p0[1] = m_pActiveGuide->GetMoveMin()[1];
            p0[2] = 45.0f;
            m_pActiveGuide->GuideToWorldPos(p0);
            AddCenterHeight(p0);
            v3copy(vTo, p0);
            if (CanDismountDown()) {
                m_fCompleteAnimPrc = 1.0f;
                m_eStatus = eInactive;
                SetActiveGuide(0);
                mcpy(mTo, mFrom);
                return;
            }
        } else if (m_eStatus == eClimbUp && p0[1] > m_pActiveGuide->GetMax()[1] - GetTopGuideHitmanHeightDelta()) {
            if (CanDismountUp()) {
                m_eStatus = eDismountAbove;
                CalcDismountPosVect();
                m_fAnimPrc = 0.0f;
                Animation::Header *pAnim = GetAnimDismount();
                m_fCompleteAnimPrc = GetContactFrame(pAnim) / (pAnim->m_Frames - 1.0f);
                InitAnimGroundMovement(0, 0.0f);
                MoveDismount(mFrom, vFrom, mTo, vTo, vSpeed);
            }
            p0[1] = m_pActiveGuide->GetMax()[1] - GetTopGuideHitmanHeightDelta();
            m_fMountDismountAnimPrc = 0.0f;
            v3copy(vTo, vFrom);
        } else {
            m_pActiveGuide->GuideToWorldPos(p0);
            AddCenterHeight(p0);
            v3copy(vTo, p0);
        }
        break;
    }
    }
    if (m_pActiveGuide) {
        if (m_eStatus == eAmbient || m_eStatus == eClimbUp || m_eStatus == eClimbDown) {
            PullHitmanMatrixTowardGuideZAxis(mTo, mFrom);
        }
    }
    if (m_eStatus == eAmbient || m_eStatus == eClimbUp || m_eStatus == eClimbDown) {
        V3 p0;
        v3copy(p0, vTo);
        m_pActiveGuide->WorldToGuidePos(p0);
        float fPos = p0[0];
        float fDeltaX = m_pActiveGuide->GetSize()[0] * 0.5f - fPos;
        p0[0] = DeltaTime() * 10.0f < 1.0f ? fPos + DeltaTime() * fDeltaX * 10.0f : fPos + fDeltaX;
        float fDeltaZ = m_pActiveGuide->GetAttachDist() - p0[2];
        fPos = p0[2];
        p0[2] = DeltaTime() * 10.0f < 1.0f ? fPos + DeltaTime() * fDeltaZ * 10.0f : fPos + fDeltaZ;
        m_pActiveGuide->GuideToWorldPos(p0);
        v3copy(vTo, p0);
    }
}

// 0x0035c9c0: ZHM3MovementClimbVerticalLine::MoveLeanFall (648 bytes)
void ZHM3MovementClimbVerticalLine::MoveLeanFall(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    Animation::Header *pAnim;
    if (m_eStatus == eLean)
        pAnim = GetAnimLean();
    else
        pAnim = GetAnimFall();
    float fDeltaAnimPrc = DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
    int32 lStatusExtended = Hitman()->m_CurrentStatusExtended;
    int32 iCrouchSneaking = (lStatusExtended >> 11) & 1;
    if (m_eStatus == eLean) {
        if (iCrouchSneaking || m_fAnimPrc >= 0.8f)
            m_fAnimPrc += fDeltaAnimPrc;
        else
            m_fAnimPrc -= fDeltaAnimPrc;
        if (m_fAnimPrc >= 0.5f) {
            m_eStatus = eFall;
            m_fAnimPrc = 0.0f;
            pAnim = GetAnimFall();
            fDeltaAnimPrc = DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
        } else if (m_fAnimPrc <= 0.0f) {
            m_eStatus = eAmbient;
            mcpy(mTo, mFrom);
            v3copy(vTo, vFrom);
            return;
        }
    }
    if (m_eStatus == eFall) {
        m_fAnimPrc += fDeltaAnimPrc;
        if (m_fAnimPrc >= 1.0f) {
            m_fAnimPrc = 0.0f;
            m_eStatus = eInactive;
            SetActiveGuideFromTo(0, mTo, vTo, mFrom, vFrom);
            return;
        }
    }
    GetGroundMovement(pAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
}

// 0x0035cc48: ZHM3MovementClimbVerticalLine::MoveDismount (536 bytes)
void ZHM3MovementClimbVerticalLine::MoveDismount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    bool bForward = true;
    Animation::Header *pAnim = GetAnimDismount();
    float fDeltaAnimPrc = DeltaTime() * 25.0f / (pAnim->m_Frames - 1.0f);
    uint32 lStatus = m_pPlayer->m_CurrentStatus;
    if (m_fAnimPrc >= m_fCompleteAnimPrc) {
        m_fAnimPrc += fDeltaAnimPrc;
    } else {
        if (m_eStatus == eDismountAbove) {
            if (static_cast<bool>(lStatus & PLAYER_STATUS_Walking) && !(lStatus & PLAYER_STATUS_Backward)) {
                m_fAnimPrc += fDeltaAnimPrc;
            } else {
                m_fAnimPrc -= fDeltaAnimPrc;
                bForward = false;
            }
        } else if (m_eStatus == eDismountBelow) {
            if (static_cast<bool>(lStatus & PLAYER_STATUS_Walking)) {
                if (!(lStatus & PLAYER_STATUS_Backward)) {
                    bForward = false;
                }
            } else {
                bForward = false;
            }
        }
    }
    if (1.0f <= m_fAnimPrc) {
        m_eStatus = eInactive;
        SetActiveGuideFromTo(0, mTo, vTo, mFrom, vFrom);
        return;
    }
    if (m_fAnimPrc <= 0.0f) {
        m_eStatus = eAmbient;
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        return;
    }
    GetGroundMovement(GetAnimDismount(), mFrom, vFrom, mTo, vTo, vSpeed, bForward);
}

// 0x0035ce60: ZHM3MovementClimbVerticalLine::GetGroundMovement (72 bytes)
void ZHM3MovementClimbVerticalLine::GetGroundMovement(Animation::Header *pAnim, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bForward) {
    GetAnimGroundMovement(pAnim, m_fAnimPrc * (pAnim->m_Frames - 1.0f), mFrom, vFrom, mTo, vTo, vSpeed, false);
}

// 0x0035cea8: ZHM3MovementClimbVerticalLine::CalcDismountPosVect (376 bytes)
void ZHM3MovementClimbVerticalLine::CalcDismountPosVect() {
    if (m_eStatus == eDismountBelow) {
        v3copy(m_vMountDismountPos, m_pActiveGuide->GetStartPosA());
        vaddscalar(m_vMountDismountPos, m_pActiveGuide->GetXAxis(), -m_pActiveGuide->GetAttachDist());
        vaddscalar(m_vMountDismountVect, m_vMountDismountPos, m_pActiveGuide->GetXAxis(), m_pActiveGuide->GetAttachDist() * 1.5f);
        vsub(m_vMountDismountVect, m_vMountDismountPos);
    } else {
        v3copy(m_vMountDismountPos, m_pActiveGuide->GetStartPosB());
        vaddscalar(m_vMountDismountPos, m_pActiveGuide->GetXAxis(), m_pActiveGuide->GetAttachDist());
        vaddscalar(m_vMountDismountVect, m_vMountDismountPos, m_pActiveGuide->GetXAxis(), -m_pActiveGuide->GetAttachDist() * 2.5f);
        vsub(m_vMountDismountVect, m_vMountDismountPos);
    }
}

// 0x0035d020: ZHM3MovementClimbVerticalLine::CalcNewSpeed (236 bytes)
void ZHM3MovementClimbVerticalLine::CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed) {
    vreset(vSpeed);
    vreset(vAngleSpeed);
    if (m_eStatus == eClimbDown) {
        const float *vGuideUp = &m_pActiveGuide->m_mGuide[3];
        vsub(vSpeed, vGuideUp);
    } else if (m_eStatus == eClimbUp) {
        const float *vGuideUp = &m_pActiveGuide->m_mGuide[3];
        vadd(vSpeed, vGuideUp);
    }
    float fSpeed = 1.0f;
    if (m_pCurrentSettings) {
        fSpeed = m_pCurrentSettings->m_fSpeed * 2.3999999f;
    }
    vsetlen(vSpeed, fSpeed);
}

// 0x0035d10c: ZHM3MovementClimbVerticalLine::GetActiveAnim (8 bytes)
float ZHM3MovementClimbVerticalLine::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    return 0.0f;
}

// 0x0035d114: ZHM3MovementClimbVerticalLine::PullHitmanMatrixTowardGuideZAxis (188 bytes)
void ZHM3MovementClimbVerticalLine::PullHitmanMatrixTowardGuideZAxis(float *mTo, const float *mFrom) {
    float fFrames = DeltaTime() * 25.0f;
    float fMaxAngle = fFrames * 0.34906581f;

    V3 vResult;
    V3 vHitmanZAxis;
    V3 vGuideZAxis;
    float hx = mFrom[0];
    float hy = mFrom[1];
    float hz = mFrom[2];
    vHitmanZAxis[0] = hx;
    vHitmanZAxis[1] = hy;
    vHitmanZAxis[2] = hz;
    const float *vGuide = m_pActiveGuide->m_mGuide;
    float gx = vGuide[0];
    float gy = vGuide[1];
    float gz = vGuide[2];
    vGuideZAxis[0] = gx;
    vGuideZAxis[1] = gy;
    vGuideZAxis[2] = gz;
    vangpul(vResult, vHitmanZAxis, vGuideZAxis, fMaxAngle);
    vResult[1] = 0.0f;
    createmat(mTo, vResult, 0);
    NormalizeMat(mTo);
}

// 0x0035d1d0: ZHM3MovementClimbVerticalLine::LoadObject (152 bytes)
void ZHM3MovementClimbVerticalLine::LoadObject(IInputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        int32 iValue;
        stream.Exchange("m_eType", iValue);
        m_eType = static_cast<ZHM3HitmanMovementGuide::EHM3GuideType>(iValue);
        stream.Exchange("m_eStatus", iValue);
        m_eStatus = static_cast<EClimbStatus>(iValue);
    }
    RTP::cBase::LoadObject(stream);
    ZHM3MovementGuideTools::LoadObject(stream);
}

// 0x0035d268: ZHM3MovementClimbVerticalLine::SaveObject (200 bytes)
template <class T> static inline void SaveProperty(IOutputSerializerStream &stream, const char *name, const T &data) {
    ZToken token;
    token = stream.GetToken(name);
    stream.Exchange(token, const_cast<T &>(data));
}

void ZHM3MovementClimbVerticalLine::SaveObject(IOutputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        SaveProperty(stream, "m_eType", reinterpret_cast<int32 &>(m_eType));
        SaveProperty(stream, "m_eStatus", reinterpret_cast<int32 &>(m_eStatus));
    }
    RTP::cBase::SaveObject(stream);
    ZHM3MovementGuideTools::SaveObject(stream);
}

// 0x0035d334: ZHM3MovementClimbLadder::ZHM3MovementClimbLadder (60 bytes)
ZHM3MovementClimbLadder::ZHM3MovementClimbLadder(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementClimbVerticalLine(pHitman, lType) {}

// 0x0035d370: ZHM3MovementClimbLadder::ClassInit2 (44 bytes)
void ZHM3MovementClimbLadder::ClassInit2() {
    ZMovementBase::ClassInit2();
    m_eType = ZHM3HitmanMovementGuide::eLadder;
}

// 0x0035d39c: ZHM3MovementClimbLadder::WantControl (60 bytes)
bool ZHM3MovementClimbLadder::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_pActiveGuide && m_pActiveGuide->m_eGuideType == ZHM3HitmanMovementGuide::eLadder) {
        return true;
    }
    return ZHM3MovementClimbVerticalLine::WantControl(m0, p0, vSpeed);
}

// 0x0035d3d8: ZHM3MovementClimbLadder::GotControl (156 bytes)
void ZHM3MovementClimbLadder::GotControl() {
    StartGuideHaptic();
    ZHM3MovementClimbVerticalLine::GotControl();
    Hitman()->OnClimbGuideEnter();
    m_fAmbientAnimPrc = 0.0f;
    m_bSetContactMaterial = true;
    m_bWasInMap = false;
    m_iRestSequenceNr = 0;
}

// 0x0035d474: ZHM3MovementClimbLadder::TerminateControl (144 bytes)
bool ZHM3MovementClimbLadder::TerminateControl(bool bForce) {
    StartGuideHaptic();
    m_eStatus = eInactive;
    Hitman()->OnClimbGuideLeave();
    return ZHM3MovementClimbVerticalLine::TerminateControl(bForce);
}

// 0x0035d504: ZHM3MovementClimbLadder::OnMountBelow (460 bytes)
void ZHM3MovementClimbLadder::OnMountBelow() {
    V3 v5;
    M33 m1;
    V3 vHitman;
    zmath::vset(v5, 0.0f, 0.0f, 1.0f);
    m_pActiveGuide->GuideToWorldVect(v5);
    createmat(m1, v5, 0);
    vreset(vHitman);
    Hitman()->GetRootPoint(vHitman);
    m_pActiveGuide->WorldToGuidePos(vHitman);
    float fHeightDifference = m_pActiveGuide->m_vGuideMax[1] - vHitman[1];
    int32 iNumberOfSteps = static_cast<int32>(fHeightDifference * 0.04f);
    int32 iStepOffset = !(iNumberOfSteps & 1) ? 2 : 1;
    iNumberOfSteps -= iStepOffset;
    if (iNumberOfSteps < 0) {
        iNumberOfSteps = 0;
    }
    m_pActiveGuide->WorldToGuidePos(m_vMountDismountPos);
    m_vMountDismountPos[1] = m_pActiveGuide->m_vGuideMax[1] - static_cast<float>(iNumberOfSteps) * 25.0f;
    m_pActiveGuide->GuideToWorldPos(m_vMountDismountPos);
    Animation::Header *pAnim = GetAnimMount();
    float fContactFrame = GetContactFrame(pAnim);
    if (fContactFrame <= 0.0001220703125f) {
        fContactFrame = pAnim->m_Frames - 1;
    }
    Hitman()->ActivateAnim(pAnim, ANIMCON_StopMatching);
    Hitman()->SetActiveAnimDestination(m1, m_vMountDismountPos, fContactFrame);
}

// 0x0035d6d0: ZHM3MovementClimbLadder::Move (788 bytes)
void ZHM3MovementClimbLadder::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    m_pCurrentSettings = &m_pAnimClimbLadder;
    float fRest2 = m_fClimbPrc - 0.33f;
    float fRest3 = m_fClimbPrc - 0.68f;
    if (m_eStatus == eClimbUp) {
        if (m_iRestSequenceNr == 0 && fRest2 > 0.0f && fRest3 < 0.0f) {
            m_iRestSequenceNr = 1;
            m_eStatus = eAmbient;
        }
        if (m_iRestSequenceNr == 1 && fRest3 > 0.0f) {
            m_iRestSequenceNr = 0;
            m_eStatus = eAmbient;
        }
    } else if (m_eStatus == eClimbDown) {
        if (m_iRestSequenceNr == 0 && fRest2 < 0.0f) {
            m_iRestSequenceNr = 1;
            m_eStatus = eAmbient;
        }
        if (m_iRestSequenceNr == 1 && fRest3 < 0.0f && fRest2 > 0.0f) {
            m_iRestSequenceNr = 0;
            m_eStatus = eAmbient;
        }
    }
    if (m_eStatus != eMountBelow && m_eStatus != eMountAbove) {
        if (m_bSetContactMaterial) {
            m_bSetContactMaterial = false;
            COLI Coli;
            V3 vPos;
            V3 vOffset;
            zmath::vset(vOffset, 0.0f, 0.0f, 10.0f);
            Coli.t = 1.0f;
            Coli.m_bBothSides = true;
            v3copy(vPos, m_pActiveGuide->m_pBaseGeom->m_vPos);
            vsub(vPos, vOffset);
            zmath::vset(Coli.ln, 0.0f, -40.0f, 0.0f);
            vsub(Coli.lp, vPos, Coli.ln);
            bool bHit = g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, -1, true, true);
            if (!bHit) {
                zmath::vset(vOffset, 3.0f, 0.0f, 0.0f);
                v3copy(vPos, m_pActiveGuide->m_pBaseGeom->m_vPos);
                vsub(vPos, vOffset);
                zmath::vset(Coli.ln, 0.0f, -40.0f, 0.0f);
                vsub(Coli.lp, vPos, Coli.ln);
                bHit = g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, -1, true, true);
            }
            if (bHit) {
                m_pPlayer->SetContactMaterialDescID(Coli.m_iColiMaterialDescId);
            }
        }
    }
    ZHM3MovementClimbVerticalLine::Move(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x0035d9e4: ZHM3MovementClimbLadder::MoveMount (532 bytes)
void ZHM3MovementClimbLadder::MoveMount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    DeltaTime();
    if (m_eStatus == eMountAbove) {
        V3 p0;
        V3 v0;
        if (m_fMountDismountAnimPrc < 0.3f) {
            v3copy(v0, m_vMountDismountVect);
            float fLength = vnorm(v0) * (1.0f - m_fMountDismountAnimPrc * 3.333333f);
            vscalar(v0, fLength);
            vadd(p0, m_vMountDismountPos, v0);
            AddCenterHeight(p0);
        } else {
            zmath::vset(v0, 0.0f, 150.0f, 0.0f);
            float fLength = vnorm(v0);
            fLength = fLength * (m_fMountDismountAnimPrc - 0.3f) / 0.7f;
            vscalar(v0, fLength);
            vsub(p0, m_vMountDismountPos, v0);
            AddCenterHeight(p0);
        }
        v3copy(vTo, p0);
        m_fMountDismountAnimPrc += DeltaTime() * 0.5f;
        if (m_fMountDismountAnimPrc >= 1.0f) {
            m_eStatus = eAmbient;
            m_fClimbPrc = 0.99f;
        }
        PullHitmanMatrixTowardGuideZAxis(mTo, mFrom);
    }
}

// 0x0035dbf8: ZHM3MovementClimbLadder::MoveDismount (20 bytes)
void ZHM3MovementClimbLadder::MoveDismount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    ZHM3MovementClimbVerticalLine::MoveDismount(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x0035dc0c: ZHM3MovementClimbLadder::GetActiveAnim (644 bytes)
float ZHM3MovementClimbLadder::GetActiveAnim(Animation::Header **pAnim, const float *, const float *vFrom, const float *,
    const float *vTo, int32 &) {
    bool bStatusAltered = false;
    if (!m_bWasInMap) {
        if (GetHM3GameData()->GetGUI()->IsMapOpen()) {
            m_bWasInMap = true;
        }
    } else if (!GetHM3GameData()->GetGUI()->IsMapOpen()) {
        if (m_eStatus == eAmbient) {
            m_eStatus = eClimbUp;
            bStatusAltered = true;
        }
        m_bWasInMap = false;
    }
    V3 v0;
    float fClimbed;
    float fCycleLength;
    switch (m_eStatus) {
    case eMountBelow:
        *pAnim = m_pAnimClimbLadderMount;
        m_fAnimPrc = m_fMountDismountAnimPrc;
        break;
    case eMountAbove:
        *pAnim = m_pAnimClimbLadderUnMount;
        m_fAnimPrc = 1.0f - m_fMountDismountAnimPrc;
        break;
    case eDismountBelow:
        *pAnim = m_pAnimClimbLadderMount;
        m_fAnimPrc = 1.0f - m_fMountDismountAnimPrc;
        break;
    case eDismountAbove:
        *pAnim = m_pAnimClimbLadderUnMount;
        break;
    case eAmbient:
        *pAnim = m_pAnimClimbLadderAmbient;
        m_fAmbientAnimPrc += DeltaTime() * 25.0f / (m_pAnimClimbLadderAmbient->m_Frames - 1.0f);
        m_fAmbientAnimPrc = fast_mod(m_fAmbientAnimPrc, 1.0f);
        m_fAmbientAnimPrc = m_fAmbientAnimPrc >= 0.0f ? ZMIN(m_fAmbientAnimPrc, 1.0f) : 0.0f;
        return m_fAmbientAnimPrc;
    case eLean:
        *pAnim = GetAnimLean();
        break;
    case eFall:
        *pAnim = GetAnimFall();
        break;
    default:
        *pAnim = m_pAnimClimbLadder.GetCurrentAnimHeader();
        vsub(v0, vTo, vFrom);
        fClimbed = v0[1];
        fCycleLength = vlen(m_pAnimClimbLadder.m_vCycleDir);
        fClimbed /= fCycleLength;
        m_fClimbPrc += fClimbed;
        m_fClimbPrc = fast_mod(m_fClimbPrc, 1.0f);
        if (m_fClimbPrc < 0.0f) {
            m_fClimbPrc = 1.0f - m_fClimbPrc;
        }
        m_fAmbientAnimPrc = 0.0f;
        m_fAnimPrc = m_fClimbPrc;
        break;
    }
    if (bStatusAltered) {
        m_eStatus = eAmbient;
    }
    return m_fAnimPrc;
}

// 0x0035de90: ZHM3MovementClimbLadder::GetAnims (260 bytes)
void ZHM3MovementClimbLadder::GetAnims() {
    m_pAnimClimbLadder.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/LadderClimb"));
    m_pAnimClimbLadderUnMount = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/LadderLeave"));
    m_pAnimClimbLadderMount = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/LadderMount"));
    m_pAnimClimbLadderAmbient = GetAnimHeaderFromVariation(FindAnimHandle("/Movement/Ambient/UB_Look_Left_Right"));
    m_pAnimClimbLadderLean = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/LadderLean"));
    m_pAnimClimbLadderFall = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/LadderToFall"));
}

// 0x0035df98: ZHM3MovementClimbDrainPipe::ZHM3MovementClimbDrainPipe (60 bytes)
ZHM3MovementClimbDrainPipe::ZHM3MovementClimbDrainPipe(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementClimbVerticalLine(pHitman, lType) {}

// 0x0035dfd4: ZHM3MovementClimbDrainPipe::ClassInit2 (12 bytes)
void ZHM3MovementClimbDrainPipe::ClassInit2() {
    m_eType = ZHM3HitmanMovementGuide::eDrainPipe;
}

// 0x0035dfe0: ZHM3MovementClimbDrainPipe::WantControl (60 bytes)
bool ZHM3MovementClimbDrainPipe::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_pActiveGuide && m_pActiveGuide->m_eGuideType == ZHM3HitmanMovementGuide::eDrainPipe) {
        return true;
    }
    return ZHM3MovementClimbVerticalLine::WantControl(m0, p0, vSpeed);
}

// 0x0035e01c: ZHM3MovementClimbDrainPipe::CanMountFromTop (140 bytes)
bool ZHM3MovementClimbDrainPipe::CanMountFromTop(ZHM3HitmanMovementGuide *pGuide) {
    if (!ZHM3MovementClimbVerticalLine::CanMountFromTop(pGuide)) {
        return false;
    }
    V3 vHitmanPos;
    vreset(vHitmanPos);
    Hitman()->GetRootPoint(vHitmanPos);
    pGuide->WorldToGuidePos(vHitmanPos);
    if (vHitmanPos[2] < -35.0f) {
        return false;
    }
    return true;
}

// 0x0035e0a8: ZHM3MovementClimbDrainPipe::OnMountAbove (372 bytes)
void ZHM3MovementClimbDrainPipe::OnMountAbove() {
    V3 vDirection;
    zmath::vset(vDirection, 0.0f, 0.0f, 1.0f);
    m_pActiveGuide->GuideToWorldVect(vDirection);
    M33 mMount;
    createmat(mMount, vDirection, 0);
    v3copy(m_vMountDismountPos, m_pActiveGuide->m_vGuideStartPosB);
    m_vMountDismountPos[1] += 25.0f;
    vscalar(vDirection, -15.0f);
    vadd(m_vMountDismountPos, vDirection);
    zmath::vset(vDirection, 0.0f, 0.0f, -1.0f);
    m_pActiveGuide->GuideToWorldVect(vDirection);
    createmat(mMount, vDirection, 0);
    Hitman()->ActivateAnim(m_pAnimPipeFromRoof, ANIMCON_StopMatching | ANIMCON_NotifyMovement);
    Hitman()->SetActiveAnimDestination(mMount, m_vMountDismountPos, 5.0f);
}

// 0x0035e21c: ZHM3MovementClimbDrainPipe::GotControl (96 bytes)
void ZHM3MovementClimbDrainPipe::GotControl() {
    ZHM3MovementClimbVerticalLine::GotControl();
    Hitman()->OnClimbGuideEnter();
    m_iRestSequenceNr = 0;
    if (m_eStatus == eMountAbove) {
        m_fAnimPrc = 0.0f;
        InitAnimGroundMovement(0, m_fAnimPrc);
    }
}

// 0x0035e27c: ZHM3MovementClimbDrainPipe::RemoveControl (40 bytes)
void ZHM3MovementClimbDrainPipe::RemoveControl() {
    ZHM3MovementClimbVerticalLine::RemoveControl();
    m_bDismountToLedge = false;
}

// 0x0035e2a4: ZHM3MovementClimbDrainPipe::Move (856 bytes)
void ZHM3MovementClimbDrainPipe::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (!m_pActiveGuide) {
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        vsub(vSpeed, vTo, vFrom);
        return;
    }
    uint32 lStatus = static_cast<ZHitman3 *>(m_pPlayer)->m_CurrentStatus;
    if (lStatus & PLAYER_STATUS_StrafeLeft) {
        V3 vOffset = { 70.0f, 0.0f, 0.0f };
        ZHM3HitmanMovementGuide *pGuide = ZHM3MovementGuideTools::CheckMoveToNewGuide(vOffset, 60.0f);
        if (pGuide && pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eLedge) {
            V3 p0;
            M33 m0;
            V3 v0;
            v3copy(p0, vOffset);
            Hitman()->GetRootPoint(p0);
            pGuide->GetNearestMountPos(p0, true);
            v3copy(v0, pGuide->GetXAxis());
            vneg(v0);
            createmat(m0, v0, 0);
            AttachToGuidePlayAnimMatPos(pGuide, m_pAnimPipeToLedgeLeft, mTo, vTo, mFrom, vFrom, m0, p0);
            return;
        }
    } else if (lStatus & PLAYER_STATUS_StrafeRight) {
        V3 vOffset = { -70.0f, 0.0f, 0.0f };
        ZHM3HitmanMovementGuide *pGuide = ZHM3MovementGuideTools::CheckMoveToNewGuide(vOffset, 60.0f);
        if (pGuide) {
            if (pGuide->m_eGuideType == ZHM3HitmanMovementGuide::eLedge) {
                V3 p0;
                M33 m0;
                V3 v0;
                v3copy(p0, vOffset);
                Hitman()->GetRootPoint(p0);
                pGuide->GetNearestMountPos(p0, true);
                v3copy(v0, pGuide->GetXAxis());
                vneg(v0);
                createmat(m0, v0, 0);
                AttachToGuidePlayAnimMatPos(pGuide, m_pAnimPipeToLedgeRight, mTo, vTo, mFrom, vFrom, m0, p0);
            }
            return;
        }
    } else if (m_eStatus == eDismountAbove) {
        m_pCurrentSettings = 0;
    } else {
        m_pCurrentSettings = &m_pAnimClimbUp;
    }
    if (m_eStatus == eMountAbove) {
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        m_eStatus = eAmbient;
    } else {
        ZHM3MovementClimbVerticalLine::Move(mFrom, vFrom, mTo, vTo, vSpeed);
        if (m_eStatus == eClimbUp || m_eStatus == eClimbDown) {
            m_eStatus = eAmbient;
        }
    }
}

// 0x0035e5fc: ZHM3MovementClimbDrainPipe::MoveMount (708 bytes)
void ZHM3MovementClimbDrainPipe::MoveMount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    float fFramesPassed = DeltaTime() * 25.0f;
    V3 p0;
    if (m_eStatus == eMountBelow) {
        vreset(p0);
        Hitman()->GetRootPoint(p0);
        vsub(vSpeed, m_vMountDismountPos, p0);
        float fLen = vnorm(vSpeed);
        if (fLen < 1.0f)
            fLen = 1.0f;
        vsetlen(vSpeed, fLen);
        vscalar(vSpeed, fFramesPassed);
        vadd(vTo, vFrom, vSpeed);
        float f1 = vlen(vSpeed);
        float f2 = vlen(m_vMountDismountVect);
        f1 /= f2;
        m_fMountDismountAnimPrc += f1;
        if (m_fMountDismountAnimPrc >= 1.0f) {
            m_fClimbPrc = 0.0f;
            m_eStatus = eAmbient;
        }
    } else {
        GetGroundMovement(m_pAnimPipeFromRoof, mFrom, vFrom, mTo, vTo, vSpeed, true);
        V3 vGuidePos;
        v3copy(vGuidePos, vTo);
        m_pActiveGuide->WorldToGuidePos(vGuidePos);
        float fPos = vGuidePos[0];
        float fDeltaX = m_pActiveGuide->m_vGuideSize[0] * 0.5f - fPos;
        vGuidePos[0] = DeltaTime() < 1.0f ? fPos + DeltaTime() * fDeltaX : fPos + fDeltaX;
        if (m_fAnimPrc >= 0.5f) {
            fPos = vGuidePos[2];
            fDeltaX = 20.0f - fPos;
            vGuidePos[2] = DeltaTime() < 1.0f ? fPos + DeltaTime() * fDeltaX : fPos + fDeltaX;
        }
        m_pActiveGuide->GuideToWorldPos(vGuidePos);
        v3copy(vTo, vGuidePos);
    }
}

// 0x0035e8c0: ZHM3MovementClimbDrainPipe::MoveDismount (20 bytes)
void ZHM3MovementClimbDrainPipe::MoveDismount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    ZHM3MovementClimbVerticalLine::MoveDismount(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x0035e8d4: ZHM3MovementClimbDrainPipe::GetActiveAnim (496 bytes)
float ZHM3MovementClimbDrainPipe::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom,
    const float *mTo, const float *vTo, int32 &iControl) {
    *pAnim = m_pAnimClimbUp.GetCurrentAnimHeader();
    switch (m_eStatus) {
    case eMountBelow:
    case eDismountBelow:
        return 0.0f;
    case eMountAbove:
        m_fAnimPrc += DeltaTime() * 25.0f / (m_pAnimPipeFromRoof->m_Frames - 1.0f);
        if (1.0f <= m_fAnimPrc) {
            m_fAnimPrc = 1.0f;
            m_eStatus = eAmbient;
        }
        *pAnim = m_pAnimPipeFromRoof;
        break;
    case eDismountAbove:
        *pAnim = GetAnimDismount();
        break;
    case eLean:
        *pAnim = GetAnimLean();
        break;
    case eFall:
        *pAnim = GetAnimFall();
        break;
    default: {
        V3 v0;
        vsub(v0, vTo, vFrom);
        float f1 = vlen(v0);
        if (v0[1] == 0.0f) {
            m_fAnimPrc = fast_mod(m_fAnimPrc, 1.0f);
            if (m_fAnimPrc < 0.0f) {
                m_fAnimPrc = 1.0f - m_fAnimPrc;
            }
        } else {
            if (v0[1] < 0.0f) {
                f1 = -f1;
            }
            float fCycleLength = vlen(m_pAnimClimbUp.m_vCycleDir);
            m_fAnimPrc += f1 / fCycleLength;
            m_fAnimPrc = fast_mod(m_fAnimPrc, 1.0f);
            if (m_fAnimPrc < 0.0f) {
                m_fAnimPrc = 1.0f - m_fAnimPrc;
            }
        }
        break;
    }
    }
    return m_fAnimPrc;
}

// 0x0035eac4: ZHM3MovementClimbDrainPipe::GetAnims (380 bytes)
void ZHM3MovementClimbDrainPipe::GetAnims() {
    m_pAnimClimbUp.SetAnimHandle(m_pPlayer, FindAnimHandle("/Climb/PipeUp"));
    m_pAnimPipeToLedgeLeft = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PipeToLedge_Right"));
    m_pAnimPipeToLedgeRight = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PipeToLedge_Left"));
    m_pAnimDismountUp = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PipeToRoof"));
    m_pAnimDismountUpLedge = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PipeToLedge"));
    m_pAnimPipeLean = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PipeLean"));
    m_pAnimPipeFall = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PipeToFall"));
    m_pAnimPipeMount = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/PipeMount"));
    m_pAnimPipeFromRoof = GetAnimHeaderFromVariation(FindAnimHandle("/Climb/RoofToPipe"));
}

// 0x0035ec40: ZHM3MovementClimbDrainPipe::GetAnimDismount (28 bytes)
Animation::Header *ZHM3MovementClimbDrainPipe::GetAnimDismount() {
    if (m_bDismountToLedge) {
        return m_pAnimDismountUpLedge;
    }
    return m_pAnimDismountUp;
}

// 0x0035ec5c: ZHM3MovementClimbDrainPipe::CanDismountDown (24 bytes)
bool ZHM3MovementClimbDrainPipe::CanDismountDown() {
    return ((m_pActiveGuide->m_iMountDismountMask >> ZHM3HitmanMovementGuide::eDismountBottom) & 1) == 1;
}

// 0x0035ec74: ZHM3MovementClimbDrainPipe::CanDismountUp (320 bytes)
bool ZHM3MovementClimbDrainPipe::CanDismountUp() {
    m_bDismountToLedge = false;
    if (((m_pActiveGuide->m_iMountDismountMask >> ZHM3HitmanMovementGuide::eDismountTop) & 1) == 1) {
        return true;
    }
    V3 vProbePos = { 0.0f, 215.0f, 0.0f };
    V3 vLedgePos;
    Hitman()->GetRootPoint(vProbePos);
    float fMaxAngle = 45.0f;
    float fMaxDistance = 50.0f;
    ZHM3HitmanMovementGuide *pLedge = GetNearbyGuide(vProbePos, ZHM3HitmanMovementGuide::eLedge, fMaxDistance, fMaxAngle, vLedgePos, m_pActiveGuide);
    V3 vProbeSize = { 10.0f, 10.0f, 10.0f };
    M33 mProbe;
    mreset(mProbe);
    if (pLedge) {
        pLedge->WorldToGuidePos(vProbePos);
        const float *vMoveMin = pLedge->m_vGuideMoveMin;
        if (vMoveMin[0] < vProbePos[0] && vMoveMin[1] < vProbePos[1]) {
            const float *vMoveMax = pLedge->m_vGuideMoveMax;
            if (vProbePos[0] < vMoveMax[0] && vMoveMax[1] < vProbePos[1]) {
                m_bDismountToLedge = true;
                return true;
            }
        }
    }
    return false;
}

// 0x0035edb8: ZHM3MovementJumpBalcony::ZHM3MovementJumpBalcony (68 bytes)
ZHM3MovementJumpBalcony::ZHM3MovementJumpBalcony(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_pAnim = 0;
}

// 0x0035edfc: ZHM3MovementJumpBalcony::ClassInit2 (8 bytes)
void ZHM3MovementJumpBalcony::ClassInit2() {}

// 0x0035ee04: ZHM3MovementJumpBalcony::WantControl (488 bytes)
bool ZHM3MovementJumpBalcony::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_pActiveGuide && m_pActiveGuide->m_eGuideType == ZHM3HitmanMovementGuide::eJumpBalcony) {
        return true;
    }
    if (!Hitman()->IsMovementGuideAllowed()) {
        return false;
    }
    if (Hitman()->IsRunning() && !IsPlayerMoving(Hitman(), vSpeed)) {
        return false;
    }
    if (!Hitman()->IsRunning() && !IsPlayerMovingStoodStill(Hitman(), vSpeed)) {
        return false;
    }
    if (Hitman()->IsReloadingOnProgress()) {
        return false;
    }
    if (Hitman()->IsDoingItemActions()) {
        return false;
    }
    V3 p2;
    V3 vHitman;
    v3copy(vHitman, Hitman()->m_pBaseGeom->m_vCen);
    Hitman()->GetRootPoint(vHitman);
    ZHM3HitmanMovementGuide *pGuide = GetNearbyGuide(vHitman, ZHM3HitmanMovementGuide::eJumpBalcony, 51.0f, 45.0f, p2, 0);
    if (pGuide) {
        static const float fCosAngle45 = 0.70710677f;
        if (!IsPlayerMovingTowardsGuide(p2, fCosAngle45, false)) {
            return false;
        }
        SetActiveGuide(pGuide);
        CalcBalconyMatPos(p2);
        return true;
    }
    return false;
}

// 0x0035efec: ZHM3MovementJumpBalcony::GotControl (248 bytes)
void ZHM3MovementJumpBalcony::GotControl() {
    StartGuideHaptic();
    InitAnimGroundMovement(0, 0.0f);
    m_fAnimPrc = 0.0f;
    m_iCameraCount = 0;
    m_bInitial1stPerson = Hitman()->IsFirstPersonCamera();
    if (m_bInitial1stPerson) {
        Hitman()->m_pCameraControl->PushCameraMode(ZHM3Camera::e3rdPersonCamera);
    }
    InitGuideEnter();
    Hitman()->OnGenericGuideEnter();
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
}

// 0x0035f0e4: ZHM3MovementJumpBalcony::TerminateControl (120 bytes)
bool ZHM3MovementJumpBalcony::TerminateControl(bool bForce) {
    StartGuideHaptic();
    Hitman()->OnGenericGuideLeave();
    return true;
}

// 0x0035f15c: ZHM3MovementJumpBalcony::RemoveControl (112 bytes)
void ZHM3MovementJumpBalcony::RemoveControl() {
    if (m_iCameraCount > 0) {
        Hitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    }
    if (m_bInitial1stPerson) {
        Hitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    }
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
    InitGuideLeave();
}

// 0x0035f1cc: ZHM3MovementJumpBalcony::CalcBalconyMatPos (492 bytes)
void ZHM3MovementJumpBalcony::CalcBalconyMatPos(V3 &p0) {
    V3 guidePosition;
    vset(guidePosition, 0.0f, 0.0f, 0.0f);
    Hitman()->GetRootPoint(guidePosition);
    m_pActiveGuide->WorldToGuidePos(guidePosition);
    if (guidePosition[2] > 0.0f) {
        V3 facing;
        vcopy(facing, m_pActiveGuide->m_mGuide);
        createmat(m_mBalcony, facing, m_pActiveGuide->m_mGuide + 3);
        vcopy(m_vBalcony, m_pActiveGuide->m_vGuideStartPosA);
    } else {
        V3 facing;
        vcopy(facing, m_pActiveGuide->m_mGuide);
        vneg(facing);
        createmat(m_mBalcony, facing, m_pActiveGuide->m_mGuide + 3);
        vcopy(m_vBalcony, m_pActiveGuide->m_vGuideStartPosB);
    }
    vcopy(m_vCameraPos1, m_vBalcony);
    m_pActiveGuide->WorldToGuidePos(m_vCameraPos1);
    m_vCameraPos1[1] += 150.0f;
    m_pActiveGuide->GuideToWorldPos(m_vCameraPos1);
    if (guidePosition[2] < 0.0f) {
        vcopy(m_vCameraPos2, m_pActiveGuide->m_vGuideStartPosA);
    } else {
        vcopy(m_vCameraPos2, m_pActiveGuide->m_vGuideStartPosB);
    }
    m_pActiveGuide->WorldToGuidePos(m_vCameraPos2);
    m_vCameraPos2[1] += 150.0f;
    m_pActiveGuide->GuideToWorldPos(m_vCameraPos2);
}

// 0x0035f3b8: ZHM3MovementJumpBalcony::Move (580 bytes)
void ZHM3MovementJumpBalcony::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    static const float fCosAngle45 = 0.70710677f;
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
    if (!m_pActiveGuide) {
        mcpy(mTo, mFrom);
        v3copy(vTo, vFrom);
        vsub(vSpeed, vTo, vFrom);
        return;
    }
    V3 v0;
    v3copy(v0, m_mBalcony);
    m_bForward = true;
    vneg(v0);
    if (!IsPlayerMovingInDirection(v0, fCosAngle45))
        m_bForward = false;
    GetGroundMovement(m_pAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
    if (m_fAnimPrc <= m_fContactFramePrc && m_bForward) {
        M33 mTemp;
        mpul(mTemp, mTo, m_mBalcony, DeltaTime() * 10.0f <= 1.0f ? DeltaTime() * 10.0f : 1.0f);
        mcpy(mTo, mTemp);
    }
    if (m_fAnimPrc >= m_fNoReturnFramePrc && m_iCameraCount == 0) {
        InitializeCamera();
        return;
    }
    if (0.5f <= m_fAnimPrc && m_iCameraCount == 1) {
        m_iCameraCount = 2;
        AllignCameraColi();
        Hitman()->m_pCameraControl->SetPositionalCameraPositionPos(m_vCameraPos1);
    }
}

// 0x0035f5fc: ZHM3MovementJumpBalcony::GetActiveAnim (232 bytes)
float ZHM3MovementJumpBalcony::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    float fFramesPassed = DeltaTime() * 25.0f;
    Animation::Header *pBalconyAnim = m_pAnim;
    *pAnim = pBalconyAnim;
    float fPrcStep = fFramesPassed / (pBalconyAnim->m_Frames - 1.0f);
    if (m_bForward || m_fNoReturnFramePrc <= m_fAnimPrc) {
        m_fAnimPrc += fPrcStep;
    } else {
        m_fAnimPrc -= fPrcStep;
    }
    if (m_fAnimPrc >= 1.0f || m_fAnimPrc < 0.0f) {
        m_fAnimPrc = ZMAX(ZMIN(m_fAnimPrc, 1.0f), 0.0f);
        SetActiveGuide(0);
    }
    return m_fAnimPrc;
}

// 0x0035f6e4: ZHM3MovementJumpBalcony::InitializeCamera (124 bytes)
void ZHM3MovementJumpBalcony::InitializeCamera() {
    m_iCameraCount = 1;
    AllignCameraColi();
    V3 vTarget;
    vreset(vTarget);
    Hitman()->m_pCameraControl->SetAndActivatePositionalCamera(m_vCameraPos2, vTarget);
    ZHitman3 *pHitman = Hitman();
    Hitman()->m_pCameraControl->SetPositionalCameraFocusGeom(pHitman);
}

// 0x0035f760: ZHM3MovementJumpBalcony::GetAnims (144 bytes)
void ZHM3MovementJumpBalcony::GetAnims() {
    m_pAnim = GetAnimHeaderFromVariation(FindAnimHandle("/Hero_Generic/JumpBalcony"));
    if (m_pAnim) {
        m_fContactFrame = GetContactFrame(m_pAnim);
        m_fNoReturnFramePrc = m_fContactFramePrc = m_fContactFrame / (m_pAnim->m_Frames - 1.0f);
    }
}

// 0x0035f7f0: ZHM3MovementJumpBalcony::AllignCameraColi (484 bytes)
void ZHM3MovementJumpBalcony::AllignCameraColi() {
    V3 vCamPos;
    if (m_iCameraCount == 1) {
        vcopy(vCamPos, m_vCameraPos2);
    } else if (m_iCameraCount == 2) {
        vcopy(vCamPos, m_vCameraPos1);
    } else {
        return;
    }
    V3 vFocalPoint;
    vreset(vFocalPoint);
    Hitman()->GetRootPoint(vFocalPoint);
    COLI coli;
    coli.m_bBothSides = true;
    v3copy(coli.lp, vFocalPoint);
    vsub(coli.ln, vCamPos, vFocalPoint);
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, GEOMCLASS_StdObj, true, false)) {
        v3copy(vCamPos, coli.cp);
        V3 vDirection;
        vsub(vDirection, vCamPos, vFocalPoint);
        float fDistance = vlen(vDirection) - CAMERA_COLI_MARGIN;
        vnorm(vDirection);
        vscalar(vDirection, fDistance);
        vadd(vCamPos, vFocalPoint, vDirection);
        if (m_iCameraCount == 1) {
            vcopy(m_vCameraPos2, vCamPos);
        } else {
            vcopy(m_vCameraPos1, vCamPos);
        }
    }
}

// 0x0035f9d8: ZHM3MovementDead::ZHM3MovementDead (68 bytes)
ZHM3MovementDead::ZHM3MovementDead(ZHitman3 *pHitman, uint32 lType) : ZMovementBase(pHitman, lType) {
    m_iRagdollPositions = 0;
    m_pHitman = pHitman;
}

// 0x0035fa1c: ZHM3MovementDead::WantControl (44 bytes)
bool ZHM3MovementDead::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    return m_pHitman->IsDead() != 0;
}

// 0x0035fa48: ZHM3MovementDead::GotControl (36 bytes)
void ZHM3MovementDead::GotControl() {
    m_pHitman->SetMovePoolWeight(2.0f);
}

// 0x0035fa6c: ZHM3MovementDead::Move (648 bytes)
void ZHM3MovementDead::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (m_pHitman->m_pBoneModify->IsRagdollActive()) {
        float fFraction = 1.0f;
        m_pHitman->GetIKBoneMatPos(m_pHitman->PelvisBoneIndex(), mTo, vTo);
        m_pHitman->GetRootMatPos(mTo, vTo);
        V3 vUp;
        zmath::vset(vUp, 0.0f, fFraction, 0.0f);
        vaddscalar(vTo, vUp, m_pHitman->GetCenterHeight() * 0.5f);
        vsub(vSpeed, vTo, vFrom);
        CalcNewPosAndSpeed(mFrom, vFrom, mTo, vTo, vSpeed);
        V3 vResult;
        vcopy(vResult, vTo);
        if (m_iRagdollPositions > 0) {
            vadd(vResult, vResult, m_RagdollPositions[0]);
        }
        if (m_iRagdollPositions >= 2) {
            vadd(vResult, vResult, m_RagdollPositions[1]);
        }
        vscalar(vResult, fFraction / static_cast<float>(m_iRagdollPositions + 1));
        vcopy(m_RagdollPositions[1], m_RagdollPositions[0]);
        m_iRagdollPositions = m_iRagdollPositions + 1 < 3 ? m_iRagdollPositions + 1 : 2;
        vcopy(m_RagdollPositions[0], vTo);
        vcopy(vTo, vResult);
    } else {
        mcpy(mTo, mFrom);
        vcopy(vTo, vFrom);
    }
}

// 0x0035fcf4: ZHM3MovementKillTargetAnimLineup::ZHM3MovementKillTargetAnimLineup (144 bytes)
ZHM3MovementKillTargetAnimLineup::ZHM3MovementKillTargetAnimLineup(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)), m_pHitman(pHitman), m_ttSafeStrangleStartTime(0), m_ttSafeStrangeEndTime(0), m_ttTargetRagdollTime(0) {
    m_bKillTarget = true;
    m_bActive = false;
    m_bUseHitmanTargetAlign = false;
    m_bForceTargetRagdoll = false;
    m_bRagdollReleased = false;
    m_bAlignTargetToHitman = false;
    m_bForce3rdPersonOnEnter = false;
    m_pTarget = 0;
    m_pAnimTarget = 0;
    m_pAnim = 0;
    m_pBoneAnim = 0;
    m_iActiveAnimSequenceId = 0;
    m_eBloodSpurtBone = 0;
    m_eBloodSpurtType = 0;
}

// 0x0035fd88: ZHM3MovementKillTargetAnimLineup::~ZHM3MovementKillTargetAnimLineup (36 bytes)
ZHM3MovementKillTargetAnimLineup::~ZHM3MovementKillTargetAnimLineup() {}

// 0x0035fdac: ZHM3MovementKillTargetAnimLineup::~ZHM3MovementKillTargetAnimLineup (52 bytes)

// 0x0035fde0: ZHM3MovementKillTargetAnimLineup::WantControl (68 bytes)
bool ZHM3MovementKillTargetAnimLineup::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_bForceTargetRagdoll && !m_bRagdollReleased) {
        m_bForceTargetRagdoll = false;
        ForceTargetRagdoll();
    }
    return m_bActive != 0;
}

// 0x0035fe24: ZHM3MovementKillTargetAnimLineup::GotControl (968 bytes)
void ZHM3MovementKillTargetAnimLineup::GotControl() {
    m_pHitman->SetMovePoolWeight(0.0f);
    m_fAnimPrc = 0.0f;
    m_fDistToAlignPos = 1e38f;
    InitAnimGroundMovement(0, 0.0f);
    m_pHitman->m_CurrentStatus |= PLAYER_STATUS_KillTargetLineup;
    m_pTarget->StopAllAnims(false);
    if (m_bKillTarget || m_bUnconsciousInsteadOfKill) {
        m_pTarget->SendCommand(ZMSG_ActorDropItemsInHands, 0, 0);
    }
    m_pTarget->SendCommand(ZMSG_EnterZombieState, 0, 0);
    m_ttTargetRagdollTime = 0;
    bool bChairBack = true;
    switch (m_eKillType) {
    case eQuick:
        m_bAlignTargetToHitman = true;
        m_fTargetAlignPrc = 0.5f;
    case eNormal:
        if (!m_pAnimTarget) {
            m_ttSafeStrangleStartTime = g_pSysInterface->FrameTime + 0.2f;
            m_ttSafeStrangeEndTime = g_pSysInterface->FrameTime + 0.4f;
        } else {
            m_ttTargetRagdollTime = g_pSysInterface->FrameTime + (m_pAnimTarget->m_Frames - 1) * 0.04f;
            m_pTarget->GetIKBonePos(m_pTarget->PelvisBoneIndex(), m_vOldPelvisPos);
            m_pTarget->GetRootPoint(m_vOldPelvisPos);
        }
        break;
    case eChair: {
        V3 vSize;
        if (m_pTarget->m_pChair) {
            m_pTarget->m_pChair->GetSize(vSize);
            if (vSize[1] < 30.0f) {
                bChairBack = false;
            }
        } else {
            bChairBack = false;
        }
        if (bChairBack) {
            m_pTarget->flags2.bits.m_bDieWithoutRagdollOneshot = true;
        }
        m_pTarget->StopScriptUBAnimPlay();
    }
    default:
        m_ttSafeStrangleStartTime = g_pSysInterface->FrameTime + 0.2f;
        m_ttSafeStrangeEndTime = g_pSysInterface->FrameTime + 0.4f;
        break;
    }
    if (m_pAnimTarget) {
        if (m_eKillType == eChair && !bChairBack) {
            m_pBoneAnim = m_pTarget->ActivateAnimSegment(m_pAnimTarget, ANIMCON_StopMatching, 0.0f, m_pAnimTarget->m_Frames - 20, 1.0f);
        } else {
            m_pBoneAnim = m_pTarget->ActivateAnim(m_pAnimTarget, ANIMCON_StopMatching);
        }
        m_iActiveAnimSequenceId = m_pBoneAnim->sequenceId;
    } else {
        m_pBoneAnim = 0;
        m_iActiveAnimSequenceId = -1;
    }
    m_bRagdollReleased = false;
    m_bForceTargetRagdoll = false;
    m_bMoveAlignTargetToHitman = m_eKillType == eQuick;
    if (m_bForce3rdPersonOnEnter) {
        Hitman()->OnFirstPersonModeForceThirdPersonModeEnter();
    }
    m_bNailVicitmAss = false;
    m_fNailingTime = -1.0f;
    m_bCalc = false;
}

// 0x003601ec: ZHM3MovementKillTargetAnimLineup::RemoveControl (536 bytes)
void ZHM3MovementKillTargetAnimLineup::RemoveControl() {
    if (m_bKillTarget) {
        SendDamageCommand();
    }
    if (m_eKillType != eChair || !m_pTarget->flags2.bits.m_bDieWithoutRagdollOneshot) {
        if (m_pTarget->GetActorState() != ZActor::ACTORSTATE_DEAD && m_pTarget->GetActorState() != ZActor::ACTORSTATE_UNCONSCIOUS) {
            m_pTarget->StopAllAnims(false);
        }
    }
    m_pHitman->m_CurrentStatus &= ~PLAYER_STATUS_KillTargetLineup;
    m_pHitman->StopAllAnims(false);
    m_pHitman->SetMovePoolWeight(1.0f);
    if (m_eKillType != eNormal && m_eKillType != eChair) {
        ReleaseRagdoll();
    }
    if (m_eKillType == eChair) {
        m_pTarget->SetBodyPosition(ZHM3Actor::eSittingDown);
    }
    ZItem *pItem = Hitman()->GetRHandItem();
    if (ZHM3Inventory::GetItemType(pItem) == eHM3CC_FiberWire_01) {
        Hitman()->SendCommandRecursive(pItem->GetRef(), g_pEngineData->RegisterZMsg("MSG_DEACTIVATEPIANOWIRE", 0, 0, 0), 0);
    }
    Hitman()->SetIsCameraToggleAllowed(true);
    Hitman()->ClearKillFlags();
    m_bActive = false;
    m_bKillTarget = true;
    m_bUseHitmanTargetAlign = false;
    m_bAlignTargetToHitman = false;
    m_fAnimPrc = 0.0f;
    if (m_bForce3rdPersonOnEnter) {
        Hitman()->OnFirstPersonModeForceThirdPersonModeLeave();
        m_bForce3rdPersonOnEnter = false;
    }
    m_bCalc = false;
    m_bNailVicitmAss = false;
    m_fNailingTime = -1.0f;
}

// 0x00360404: ZHM3MovementKillTargetAnimLineup::TerminateControl (12 bytes)
bool ZHM3MovementKillTargetAnimLineup::TerminateControl(bool bForce) {
    return !m_bActive;
}

// 0x00360410: ZHM3MovementKillTargetAnimLineup::ActivateMovement (120 bytes)
bool ZHM3MovementKillTargetAnimLineup::ActivateMovement(Animation::Header *pAnim, ZHM3Actor *pTarget, REF rWeaponTemplate, const char *szAnim, EKillType eKillType) {
    return ActivateMovement(pAnim, pTarget, rWeaponTemplate, pTarget->GetAnimHeaderFromHandleName(szAnim), eKillType);
}

// 0x00360488: ZHM3MovementKillTargetAnimLineup::ActivateMovement (500 bytes)
bool ZHM3MovementKillTargetAnimLineup::ActivateMovement(Animation::Header *pAnim, ZHM3Actor *pTarget, REF rWeaponTemplate,
    Animation::Header *pAnimTarget, EKillType eKillType) {
    m_pTarget = pTarget;
    m_eKillType = eKillType;
    if (eKillType == eNormal && CheckVictimColi(false)) {
        return false;
    }
    m_rWeaponTemplate = rWeaponTemplate;
    m_pAnimTarget = pAnimTarget;
    m_bActive = true;
    m_pAnim = pAnim;
    m_ttSafeStrangleStartTime = 0;
    m_bCheckForDistToAlignPos = true;
    m_bForceTargetRagdoll = false;
    m_bUnconsciousInsteadOfKill = false;
    m_fAlignEndKey = Animation::manager->GetFrameFromMetaValue(pAnim->m_MetaDataOffset, eMetaAlignEndFrame, 0);
    if (m_fAlignEndKey <= 0.0f) {
        m_fAlignEndKey = 5.0f;
    }
    m_fHitmanAlignPrc = m_fAlignEndKey / (pAnim->m_Frames - 1.0f);
    m_fTargetAlignPrc = m_fHitmanAlignPrc * 0.5f;
    m_fSoundStartFrame = Animation::manager->GetFrameFromMetaValue(pAnim->m_MetaDataOffset, eMetaSoundStartFrame, 0);
    m_bKillSoundPlayed = false;
    if (m_fSoundStartFrame == -1.0f) {
        m_fSoundStartFrame = 1.0f;
    }
    if (m_eBloodSpurtBone) {
        m_fBloodStartFrame = Animation::manager->GetFrameFromMetaValue(m_pAnim->m_MetaDataOffset, eMetaImpactBloodCloudFrame, 0);
        if (m_fBloodStartFrame == -1.0f) {
            m_fBloodStartFrame = Animation::manager->GetFrameFromMetaValue(m_pAnim->m_MetaDataOffset, eMetaContactFrame, 0);
            if (m_fBloodStartFrame == -1.0f) {
                m_eBloodSpurtBone = 0;
            }
        }
    }
    Hitman()->SetIsCameraToggleAllowed(false);
    if (m_bForce3rdPersonOnEnter) {
        Hitman()->OnFirstPersonModeForceThirdPersonModeEnter();
    }
    return true;
}

// 0x0036067c: ZHM3MovementKillTargetAnimLineup::Move (1792 bytes)
void ZHM3MovementKillTargetAnimLineup::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    float fCurrentFrame = m_fAnimPrc * (m_pAnim->m_Frames - 1.0f);
    float fFramesPassed = DeltaTime() * 60.0f;
    if (!m_bKillSoundPlayed && m_fSoundStartFrame <= fCurrentFrame) {
        m_bKillSoundPlayed = true;
        if (m_bKillTarget || m_bUnconsciousInsteadOfKill) {
            PlayTargetKillSound();
        }
    }
    if (m_eBloodSpurtBone && m_fBloodStartFrame <= fCurrentFrame) {
        ZItem *pWeapon = Hitman()->GetRHandItem();
        bool bUsingKnife = ZHM3ItemTool::GetItemCategory(ZHM3ItemTool::GetHM3Type(pWeapon)) == KNIFE;
        if (bUsingKnife) {
            V3 vSpurtDir;
            M33 mBone;
            V3 vBone;
            v3copy(vSpurtDir, m_vBloodSpurtDir);
            m_pTarget->GetBoneMatPos(mBone, vBone, m_eBloodSpurtBone);
            vmmul(vSpurtDir, vSpurtDir, mBone);
            m_pTarget->GetRootVect(vSpurtDir);
            m_pTarget->ActivateBloodSpurt(m_eBloodSpurtBone, vSpurtDir, static_cast<ZHM3Actor::EBloodSpurtType>(m_eBloodSpurtType));
        } else {
            GetHM3GameData()->GetHitman()->ChangeCurrentWeaponToBloody();
            m_pTarget->ActivateBloodSpurt(m_eBloodSpurtBone, m_vBloodSpurtDir, static_cast<ZHM3Actor::EBloodSpurtType>(m_eBloodSpurtType));
        }
        if (m_eBloodSpurtBone == SPINE) {
            if (bUsingKnife && m_fBloodStartFrame < 50.0f) {
                m_fBloodStartFrame = 52.0f;
            } else {
                m_eBloodSpurtBone = 0;
            }
        } else if (bUsingKnife) {
            m_fBloodStartFrame += 25.0f;
        } else {
            m_eBloodSpurtBone = 0;
        }
    }
    V3 vGravSpeed;
    if (m_pTarget->IsDead() || m_pTarget->IsUnconscious()) {
        m_bActive = false;
    } else if (m_fNailingTime == -1.0f) {
        GetGroundMovement(m_pAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
        vreset(vGravSpeed);
        AddGravityToSpeed(vGravSpeed, fFramesPassed);
        vadd(vTo, vGravSpeed);
        if (m_bUseHitmanTargetAlign) {
            M33 m0;
            V3 p0;
            if (((m_fAnimPrc > m_fTargetAlignPrc && m_eKillType == eNormal) || m_eKillType == eChair) && m_fAnimPrc <= m_fHitmanAlignPrc) {
                mcpy(m0, m_mAlign);
                v3copy(p0, m_vAlign);
                vneg(p0);
                m_pTarget->GetRootMatPos(m0, p0);
                AddCenterHeight(p0);
                float fDist = vdist(vTo, p0);
                static const float fPullDistLimit = 1.0f;
                if (fPullDistLimit < fDist) {
                    float fPullSpeedPos = DeltaTime() * 100.0f < 1.0f ? DeltaTime() * 100.0f : 1.0f;
                    vpul(vTo, vFrom, p0, fPullSpeedPos);
                    vsub(vSpeed, vTo, vFrom);
                }
                float fAlignPrc = 1.0f - (m_fAlignEndKey - fCurrentFrame) / m_fAlignEndKey;
                mpul(mTo, mFrom, m0, fAlignPrc);
                if (m_bCheckForDistToAlignPos) {
                    if (30.0f < fDist && m_fDistToAlignPos <= fDist) {
                        m_bKillTarget = false;
                        ForceEnd();
                        if (m_eKillType == eChair) {
                            if (m_pTarget->flags2.bits.m_bDieWithoutRagdollOneshot) {
                                m_pTarget->flags2.bits.m_bDieWithoutRagdollOneshot = false;
                            }
                        }
                        m_pTarget->SendCommand(ZMSG_ResumeFromZombie, 0, static_cast<ZGEOM *>(0));
                    }
                }
                m_fDistToAlignPos = m_fDistToAlignPos < fDist ? m_fDistToAlignPos : fDist;
            }
        }
        if (m_bAlignTargetToHitman && m_bUseHitmanTargetAlign && m_eKillType != eChair && m_fAnimPrc <= m_fTargetAlignPrc) {
            AlignTargetToHitmanOrientation(mTo);
        }
        if (m_bMoveAlignTargetToHitman && m_fAnimPrc <= m_fHitmanAlignPrc) {
            MoveAlignTargetToHitman(mTo, vTo);
        }
        CheckCollision(mFrom, vFrom, mTo, vTo, vSpeed);
        if (m_eKillType == eNormal && !m_bRagdollReleased && CheckVictimColi(true)) {
            if (fCurrentFrame < 0.1f) {
                ActivateQuickKill();
            } else {
                m_bNailVicitmAss = true;
            }
        } else if (m_eKillType == eQuickHigh || m_eKillType == eQuickRagdoll) {
            if (m_ttSafeStrangleStartTime < g_pSysInterface->FrameTime && g_pSysInterface->FrameTime < m_ttSafeStrangeEndTime) {
                QuickKillPositionRagdoll();
            } else if (g_pSysInterface->FrameTime > m_ttSafeStrangeEndTime && !m_bRagdollReleased) {
                ReleaseRagdoll();
            }
        } else if (m_eKillType != eChair && !m_bRagdollReleased && g_pSysInterface->FrameTime > m_ttTargetRagdollTime) {
            m_bForceTargetRagdoll = true;
        }
        if (m_pBoneAnim && !m_pTarget->IsAnimationRunning(m_pBoneAnim->sequenceId)) {
            m_bForceTargetRagdoll = true;
        }
        return;
    }
    mcpy(mTo, mFrom);
    v3copy(vTo, vFrom);
}

// 0x00360d7c: ZHM3MovementKillTargetAnimLineup::AlignTargetToHitmanOrientation (280 bytes)
void ZHM3MovementKillTargetAnimLineup::AlignTargetToHitmanOrientation(const float *m0) {
    V3 p0;
    M33 mTarget;
    M33 mHitman;
    static const float fCosAngle1 = 0.9998477f;
    mreset(mTarget);
    m_pTarget->GetRootTM(mTarget, p0);
    if (ZDot(mTarget, m0) > fCosAngle1) {
        return;
    }
    mcpy(mHitman, m0);
    float fPullSpeed = DeltaTime() * TWO_PI < 1.0f ? DeltaTime() * TWO_PI : 1.0f;
    mpul(mTarget, mTarget, mHitman, fPullSpeed);
    m_pTarget->Parent()->SetRootTM(mTarget, p0);
}

// 0x00360e94: ZHM3MovementKillTargetAnimLineup::MoveAlignTargetToHitman (660 bytes)
void ZHM3MovementKillTargetAnimLineup::MoveAlignTargetToHitman(const float *mHitman, const float *vHitman) {
    M33 m0;
    V3 p0;
    M33 m1;
    V3 p1;
    M33 mTarget;
    V3 vTarget;
    mcpy(m0, m_mAlign);
    v3copy(p0, m_vAlign);
    SubCenterHeight(p0);
    ZMatrixTransformMul(m0, p0, mHitman, vHitman, m0, p0);
    m_pTarget->GetRootTM(m1, p1);
    float fCurrentFrame = m_fAnimPrc * (m_pAnim->m_Frames - 1.0f);
    float fAlignPrc = 1.0f - (m_fAlignEndKey - fCurrentFrame) / m_fAlignEndKey;
    mpul(mTarget, m1, m0, fAlignPrc);
    vpul(vTarget, p1, p0, fAlignPrc);
    m_pTarget->MoveToMatPos(mTarget, vTarget);
}

// 0x00361128: ZHM3MovementKillTargetAnimLineup::GetActiveAnim (356 bytes)
float ZHM3MovementKillTargetAnimLineup::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    *pAnim = m_pAnim;
    m_fAnimPrc = m_fAnimPrc + DeltaTime() * 25.0f / (m_pAnim->m_Frames - 1.0f);
    if (m_fAnimPrc >= 1.0f) {
        if (!m_bKillTarget) {
            m_bNailVicitmAss = false;
        }
        if (!m_bNailVicitmAss) {
            m_bActive = false;
            m_fAnimPrc = 0.99987793f;
        } else {
            if (m_fNailingTime == -1.0f) {
                m_fNailingTime = g_pSysInterface->FrameTime;
            }
            if (g_pSysInterface->FrameTime < m_fNailingTime + 1.0f) {
                m_fAnimPrc = 0.99987793f;
                NailDownVictim();
            } else {
                ReleaseNailedVictim();
                m_bActive = false;
                m_fAnimPrc = 0.99987793f;
            }
        }
    }
    m_AnimationSoundEvents.Update(m_fAnimPrc);
    return m_fAnimPrc;
}

// 0x0036128c: ZHM3MovementKillTargetAnimLineup::ActivateQuickKill (112 bytes)
void ZHM3MovementKillTargetAnimLineup::ActivateQuickKill() {
    if (m_bKillTarget) {
        m_bForceTargetRagdoll = true;
        m_eKillType = eQuick;
        m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching | ANIMCON_Controlled | ANIMCON_NotifyMovement);
        m_bActive = true;
        m_ttSafeStrangleStartTime = 0;
    }
}

// 0x003612fc: ZHM3MovementKillTargetAnimLineup::SendDamageCommand (620 bytes)
void ZHM3MovementKillTargetAnimLineup::SendDamageCommand() {
    EHM3ItemType eWeaponType = ZHM3Inventory::GetItemType(ZGEOM::RefToPtr(m_rWeaponTemplate));
    const bool bSyringe = (eWeaponType >= eHM3CC_Syringe_Anastetic_01 && eWeaponType <= eHM3CC_Syringe_Poison_01) || eWeaponType == eHM3CCSyringeHeartAttack;
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl && bSyringe) {
        pLevelControl->OnHitmanUseSyringe(eWeaponType);
    }
    if (m_bUnconsciousInsteadOfKill) {
        if (m_pTarget->m_eCharacterType == eCharacterType_Enemy || m_pTarget->m_eCharacterType == eCharacterType_Target || m_pTarget->m_eCharacterType == eCharacterType_OptionalTarget) {
            ZHM3LevelControl::m_stats.lEnemiesSedated++;
        }
        m_pTarget->SendCommand(ZMSG_ActorUnconscious, 0, 0);
        return;
    }
    ZHM3Damage Damage(STRANGULATE, m_pHitman->GetRef());
    m_pHitman->SendCommand(m_pTarget, g_pEngineData->RegisterZMsg("MSG_DAMAGE", 0, 0, 0), &Damage);
    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(m_pHitman->GetRHandItem());
    m_pTarget->m_pLastDamageFromWeapon = pWeapon;

    m_pTarget->SendCommand(ZMSG_ActorDead, 0, 0);
    if (pLevelControl) {
        ZHM3LevelControl::m_stats.lCloseCombatKills++;
        pLevelControl->IncCleanKills(m_pTarget->GetRef());
        pLevelControl->WeaponUsed(m_rWeaponTemplate, m_pTarget->GetRef());
        if (eWeaponType == eHM3CC_FiberWire_01) {
            ZHM3LevelControl::m_stats.lFiberwireKills++;
        } else if (eWeaponType == eHM3CC_Syringe_Poison_01) {
            ZHM3LevelControl::m_stats.lTargetsPoisoned++;
        }
    }
}

// 0x00361568: ZHM3MovementKillTargetAnimLineup::ForceTargetRagdoll (180 bytes)
void ZHM3MovementKillTargetAnimLineup::ForceTargetRagdoll() {
    if (m_bRagdollReleased || !m_bKillTarget) {
        return;
    }
    m_bRagdollReleased = true;
    m_pTarget->StopAllAnims(false);
    if (!IsGeomType<ZHM3Actor>(m_pTarget)) {
        return;
    }
    if (!m_bUnconsciousInsteadOfKill) {
        m_pTarget->SendCommand(ZMSG_ActorDead, 0, static_cast<ZGEOM *>(0));
    } else {
        m_pTarget->SendCommand(ZMSG_ActorUnconscious, 0, static_cast<ZGEOM *>(0));
    }
}

// 0x0036161c: ZHM3MovementKillTargetAnimLineup::ForceEnd (8 bytes)
void ZHM3MovementKillTargetAnimLineup::ForceEnd() {
    m_bActive = false;
}

// 0x00361624: ZHM3MovementKillTargetAnimLineup::ReleaseRagdoll (132 bytes)
void ZHM3MovementKillTargetAnimLineup::ReleaseRagdoll() {
    if (m_bRagdollReleased || !m_bKillTarget) {
        return;
    }
    m_pTarget->m_pBoneModify->UnfixParticle(1);
    m_pTarget->m_pBoneModify->UnfixParticle(2);
    m_pTarget->m_pBoneModify->UnfixParticle(3);
    m_pTarget->ActivateRagdoll(true, true, true);
    m_bRagdollReleased = true;
}

// 0x003616a8: ZHM3MovementKillTargetAnimLineup::CheckVictimColi (816 bytes)
bool ZHM3MovementKillTargetAnimLineup::CheckVictimColi(bool bCheckAgainstOldPelvis) {
    COLI coli;
    V3 p0;
    M33 m0;
    m_pTarget->GetIKBonePos(m_pTarget->HeadBoneIndex(), coli.lp);
    m_pTarget->GetRootPoint(coli.lp);
    m_pTarget->GetIKBonePos(m_pTarget->PelvisBoneIndex(), p0);
    p0[2] += 45.0f;
    m_pTarget->GetRootPoint(p0);
    vsub(coli.ln, p0, coli.lp);
    coli.t = 1.0f;
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false)) {
        return true;
    }
    m_pTarget->GetIKBonePos(m_pTarget->PelvisBoneIndex(), coli.lp);
    m_pTarget->GetRootPoint(coli.lp);
    if (bCheckAgainstOldPelvis) {
        vsub(coli.ln, m_vOldPelvisPos, coli.lp);
        if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false)) {
            return true;
        }
    }
    v3copy(m_vOldPelvisPos, coli.lp);
    m_pTarget->GetIKBoneMatPos(m_pTarget->PelvisBoneIndex(), m0, coli.lp);
    v3copy(p0, &m0[6]);
    vsetlen(p0, 50.0f);
    vadd(p0, coli.lp);
    m_pTarget->GetRootPoint(coli.lp);
    m_pTarget->GetRootPoint(p0);
    vsub(coli.ln, p0, coli.lp);
    coli.t = 1.0f;
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false)) {
        return true;
    }
    return false;
}

// 0x003619d8: ZHM3MovementKillTargetAnimLineup::QuickKillPositionRagdoll (548 bytes)
void ZHM3MovementKillTargetAnimLineup::QuickKillPositionRagdoll() {
    if (!m_bKillTarget) {
        return;
    }
    V3 p0;
    V3 p1;
    V3 p2;
    V3 vOffset;
    if (m_eKillType == eQuickHigh) {
        zmath::vset(vOffset, 0.0f, 20.0f, 0.0f);
    } else {
        vset(vOffset, 0.0f, 0.0f, 0.0f);
    }
    m_pHitman->GetIKBonePos(m_pHitman->HeadBoneIndex(), p0);
    p0[2] -= 20.0f;
    m_pHitman->GetIKBonePos(m_pHitman->GetBoneNrFromId(RIGHT_UPPER_ARM), p1);
    p1[2] -= 20.0f;
    m_pHitman->GetIKBonePos(m_pHitman->GetBoneNrFromId(LEFT_UPPER_ARM), p2);
    p2[2] -= 20.0f;
    vadd(p0, vOffset);
    vadd(p1, vOffset);
    vadd(p2, vOffset);
    m_pHitman->GetRootPoint(p0);
    m_pHitman->GetRootPoint(p1);
    m_pHitman->GetRootPoint(p2);
    if (m_pTarget->ActivateRagdoll(true, true, false) && m_pTarget->m_pBoneModify->FixParticle(1, p0) && m_pTarget->m_pBoneModify->FixParticle(2, p1)) {
        m_pTarget->m_pBoneModify->FixParticle(3, p2);
    }
}

// 0x00361bfc: ZHM3MovementKillTargetAnimLineup::NailDownVictim (288 bytes)
void ZHM3MovementKillTargetAnimLineup::NailDownVictim() {
    if (!m_bKillTarget || !m_bNailVicitmAss) {
        return;
    }
    if (!m_pTarget->ActivateRagdoll(true, true, false)) {
        return;
    }
    if (!m_bCalc) {
        m_pTarget->m_pBoneModify->GetParticlePos(mp0, 5);
        m_pTarget->m_pBoneModify->GetParticlePos(mp1, 6);
        m_pTarget->m_pBoneModify->GetParticlePos(mp2, 8);
        m_pTarget->m_pBoneModify->GetParticlePos(mp3, 8);
        m_bCalc = true;
    }
    if (!m_pTarget->m_pBoneModify->FixParticle(5, mp0)) {
        return;
    }
    if (!m_pTarget->m_pBoneModify->FixParticle(6, mp1)) {
        return;
    }
    if (!m_pTarget->m_pBoneModify->FixParticle(8, mp2)) {
        return;
    }
    m_pTarget->m_pBoneModify->FixParticle(8, mp3);
}

// 0x00361d1c: ZHM3MovementKillTargetAnimLineup::ReleaseNailedVictim (164 bytes)
void ZHM3MovementKillTargetAnimLineup::ReleaseNailedVictim() {
    if (!m_bKillTarget || !m_bNailVicitmAss || m_bRagdollReleased) {
        return;
    }
    m_pTarget->m_pBoneModify->UnfixParticle(5);
    m_pTarget->m_pBoneModify->UnfixParticle(6);
    m_pTarget->m_pBoneModify->UnfixParticle(8);
    m_pTarget->m_pBoneModify->UnfixParticle(9);
    m_pTarget->ActivateRagdoll(true, true, true);
    m_bRagdollReleased = true;
}

// 0x00361dc0: ZHM3MovementKillTargetAnimLineup::PlayTargetKillSound (256 bytes)
void ZHM3MovementKillTargetAnimLineup::PlayTargetKillSound() {
    if (IsGeomType<ZActor>(m_pTarget)) {
        ZHM3Actor *pActor = m_pTarget;
        pActor->StopSpeech(false);
        if (!(m_pHitman->IsInjecting() || m_pHitman->IsStrangulating())) {
            pActor->PlaySpeech(eAudioType_CUTTHROAT, eAudioEvent_STRANGULATE, true);
        } else {
            SREF rSound = pActor->PlaySpeech(eAudioType_CUTTHROAT, eAudioEvent_NONE, true);
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSound);
            if (pSound) {
                pSound->m_fDelay = 0.4f;
            }
        }
    }
}

// 0x00361ec0: ZHM3MovementKillTargetAnimLineup::LoadObject (128 bytes)
void ZHM3MovementKillTargetAnimLineup::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
    if (stream.IsSavedGame()) {
        int32 iKillType;
        stream.Exchange("m_eKillType", iKillType);
        m_eKillType = static_cast<EKillType>(iKillType);
        stream.Exchange("m_iActiveAnimSequenceId", m_iActiveAnimSequenceId);
    }
}

// 0x00361f40: ZHM3MovementKillTargetAnimLineup::SaveObject (180 bytes)
void ZHM3MovementKillTargetAnimLineup::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
    if (stream.IsSavedGame()) {
        int32 &iActiveAnimSequenceId = m_iActiveAnimSequenceId;
        int32 iKillType = m_eKillType;
        stream.Exchange(stream.GetToken("m_eKillType"), iKillType);
        stream.Exchange(stream.GetToken("m_iActiveAnimSequenceId"), iActiveAnimSequenceId);
    }
}

// 0x00361ff4: ZHM3MovementKillTargetAnimLineup::PostLoad (28 bytes)
bool ZHM3MovementKillTargetAnimLineup::PostLoad(ISerializerStream &stream) {
    return !stream.IsSavedGame();
}

// 0x00362010: ZHM3MovementKillTargetAnimLineup::PostProcess (80 bytes)
bool ZHM3MovementKillTargetAnimLineup::PostProcess(const uint32 filter, const uint32 pass) {
    if (filter == 2 && m_iActiveAnimSequenceId && m_pTarget) {
        m_pBoneAnim = m_pTarget->GetActiveAnimation(m_iActiveAnimSequenceId);
    }
    return true;
}

// 0x00362060: ZHM3MovementCutsequence::ZHM3MovementCutsequence (64 bytes)
ZHM3MovementCutsequence::ZHM3MovementCutsequence(ZHitman3 *pHitman, uint32 lType) : ZMovementBase(pHitman, lType) {
    m_pHitman = pHitman;
}

// 0x003620a0: ZHM3MovementCutsequence::WantControl (100 bytes)
bool ZHM3MovementCutsequence::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_pHitman->GetDialog() || !m_pHitman->IsInCutsequence()) {
        return false;
    }
    return true;
}

// 0x00362104: ZHM3MovementCutsequence::GotControl (8 bytes)
void ZHM3MovementCutsequence::GotControl() {}

// 0x0036210c: ZHM3MovementCutsequence::Move (20 bytes)
void ZHM3MovementCutsequence::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    ZMovementBase::Move(mFrom, vFrom, mTo, vTo, vSpeed);
}

// 0x00362120: ZHM3MovementDialog::ZHM3MovementDialog (64 bytes)
ZHM3MovementDialog::ZHM3MovementDialog(ZHitman3 *pHitman, uint32 lType) : ZMovementStand(pHitman, lType) {
    m_pHitman = pHitman;
}

// 0x00362160: ZHM3MovementDialog::WantControl (44 bytes)
bool ZHM3MovementDialog::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    return m_pHitman->GetDialog() != 0;
}

// 0x0036218c: ZHM3MovementDialog::Move (80 bytes)
void ZHM3MovementDialog::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    float x = vFrom[0];
    float y = vFrom[1];
    float z = vFrom[2];
    vTo[0] = x;
    vTo[1] = y;
    vTo[2] = z;
    mcpy(mTo, mFrom);
    vreset(vSpeed);
}

// 0x003621e0: ZHM3MovementOnTable::ZHM3MovementOnTable (92 bytes)
ZHM3MovementOnTable::ZHM3MovementOnTable(ZHitman3 *pHitman, uint32 lType) : ZHM3MovementBaseMove(pHitman, static_cast<ZMOVEMENTS>(lType)) {
    m_pHitman = pHitman;
    m_pBed = 0;
    m_iCurrentlevel = -1;
    m_bDone = false;
    m_bGettingUp = false;
    m_bMadeVisible = false;
    m_bHumanShieldGetup = false;
}

// 0x0036223c: ZHM3MovementOnTable::WantControl (252 bytes)
bool ZHM3MovementOnTable::WantControl(const float *m0, const float *p0, const float *vSpeed) {
    if (m_bDone) {
        return false;
    }
    if (m_iCurrentlevel == LEVEL_Unknown) {
        if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "M13")) {
            m_iCurrentlevel = LEVEL_M13;
        } else {
            m_iCurrentlevel = LEVEL_Other;
        }
        if (m_iCurrentlevel == LEVEL_M13) {
            m_pHitman->SetEnableWeaponUse(false);
            m_pBed = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M13Table"));
            ZCheckVisible::m_pCheckVisible->RemoveSeeableActor(m_pHitman);
        }
    }
    return m_iCurrentlevel == LEVEL_M13 && m_pBed != 0;
}

// 0x00362338: ZHM3MovementOnTable::Move (216 bytes)
void ZHM3MovementOnTable::Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {
    if (!m_bGettingUp) {
        m_pBed->GetRootTM(mTo, vTo);
        vTo[1] += 100.0f;
        V3 temp;
        vcopy(temp, mTo);
        vcopy(mTo, mTo + 6);
        vcopy(mTo + 6, temp);
        vneg(mTo + 6);
    } else {
        GetGroundMovement(m_pDeadAnim, mFrom, vFrom, mTo, vTo, vSpeed, true);
    }
}

// 0x00362410: ZHM3MovementOnTable::GetAnims (112 bytes)
void ZHM3MovementOnTable::GetAnims() {
    ZMovementBase::GetAnims();
    if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M13) {
        m_pDeadAnim = GetAnimHeaderFromVariation(FindAnimHandle("/_Special/Wake_Up"));
    } else {
        m_pDeadAnim = 0;
    }
}

// 0x00362480: ZHM3MovementOnTable::GetActiveAnim (584 bytes)
float ZHM3MovementOnTable::GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl) {
    *pAnim = m_pDeadAnim;
    if ((m_pHitman->IsDoingLinkActions() || m_pHitman->IsHoldingFire()) && !m_bMadeVisible) {
        m_bMadeVisible = true;
        ZCheckVisible::Instance().AddSeeablePlayer(m_pHitman);
        GetHM3GameData()->GetLevelControl()->Command(g_pEngineData->RegisterZMsg("HitmanGetUp", 0, 0, 0), 0);
    }
    if (!m_bGettingUp)
        return 0.0f;
    m_fAnimPrc += DeltaTime() * 25.0f / (m_pDeadAnim->m_Frames - 1.0f);
    if (!m_bHumanShieldGetup && m_fAnimPrc > 0.4f && !m_bMadeVisible) {
        m_bMadeVisible = true;
        ZCheckVisible::Instance().AddSeeablePlayer(m_pHitman);
    }
    if (m_fAnimPrc >= 1.0f) {
        m_bDone = true;
        GetHM3GameData()->SetHitmanCameraToggleAllowed(true);
        *pAnim = GetAnimHeaderFromVariation(FindAnimHandle("/Movement/Ambient/Do_Nothing"));
        if (m_bHumanShieldGetup) {
            m_bMadeVisible = true;
            ZCheckVisible::Instance().AddSeeablePlayer(m_pHitman);
            GetHM3GameData()->GetLevelControl()->Command(g_pEngineData->RegisterZMsg("TriggerHumanShield", 0, 0, 0), 0);
        }
    }
    return m_fAnimPrc;
}

// 0x003626c8: ZHM3MovementOnTable::StartGetUp (84 bytes)
void ZHM3MovementOnTable::StartGetUp() {
    m_bGettingUp = true;
    if (IsPriestInPositionForHumanShield()) {
        m_bHumanShieldGetup = true;
    }
    InitAnimGroundMovement(0, 0.0f);
}

// 0x0036271c: ZHM3MovementOnTable::IsPriestInPositionForHumanShield (272 bytes)
bool ZHM3MovementOnTable::IsPriestInPositionForHumanShield() {
    ZGEOM *pPriest = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M13Priest"));
    if (pPriest) {
        V3 vPriest;
        M33 mPriest;
        pPriest->GetRootTM(mPriest, vPriest);
        m_pHitman->GetLocalMatPos(mPriest, vPriest);
        if (vPriest[2] < PRIEST_BEHIND_MAX && PRIEST_BEHIND_MIN < vPriest[2]
            && PRIEST_SIDE_MIN < vPriest[0] && vPriest[0] < PRIEST_SIDE_MAX
            && PRIEST_FACING_MIN < mPriest[2]) {
            return true;
        }
    }
    return false;
}

// 0x0046439c: ZHM3MovementGuide::~ZHM3MovementGuide (36 bytes)
ZHM3MovementGuide::~ZHM3MovementGuide() {}

// 0x004643c0: ZHM3MovementGuide::~ZHM3MovementGuide (52 bytes)

// 0x004643f4: ZHM3MovementHumanShield::~ZHM3MovementHumanShield (36 bytes)
ZHM3MovementHumanShield::~ZHM3MovementHumanShield() {}

// 0x00464418: ZHM3MovementHumanShield::~ZHM3MovementHumanShield (52 bytes)

// 0x0046444c: ZHM3MovementClimbWall::~ZHM3MovementClimbWall (52 bytes)
ZHM3MovementClimbWall::~ZHM3MovementClimbWall() {}

// 0x00464480: ZHM3MovementClimbWall::~ZHM3MovementClimbWall (68 bytes)

// 0x004644c4: ZHM3MovementHugWall::~ZHM3MovementHugWall (52 bytes)
ZHM3MovementHugWall::~ZHM3MovementHugWall() {}

// 0x004644f8: ZHM3MovementHugWall::~ZHM3MovementHugWall (68 bytes)

// 0x0046453c: ZHM3MovementClimbBox::~ZHM3MovementClimbBox (52 bytes)
ZHM3MovementClimbBox::~ZHM3MovementClimbBox() {}

// 0x00464570: ZHM3MovementClimbBox::~ZHM3MovementClimbBox (68 bytes)

// 0x004645b4: ZHM3MovementPassObstacle::~ZHM3MovementPassObstacle (52 bytes)
ZHM3MovementPassObstacle::~ZHM3MovementPassObstacle() {}

// 0x004645e8: ZHM3MovementPassObstacle::~ZHM3MovementPassObstacle (68 bytes)

// 0x0046462c: ZHM3MovementClimbThroughWindow::~ZHM3MovementClimbThroughWindow (52 bytes)
ZHM3MovementClimbThroughWindow::~ZHM3MovementClimbThroughWindow() {}

// 0x00464660: ZHM3MovementClimbThroughWindow::~ZHM3MovementClimbThroughWindow (68 bytes)

// 0x004646a4: ZHM3MovementScaleWall::~ZHM3MovementScaleWall (52 bytes)
ZHM3MovementScaleWall::~ZHM3MovementScaleWall() {}

// 0x004646d8: ZHM3MovementScaleWall::~ZHM3MovementScaleWall (68 bytes)

// 0x00464384: non-virtual thunk to ZHM3MovementClimbVerticalLine::SaveObject(IOutputSerializerStream&) (24 bytes)

// 0x0046471c: ZHM3MovementClimbLadder::~ZHM3MovementClimbLadder (52 bytes)
ZHM3MovementClimbLadder::~ZHM3MovementClimbLadder() {}

// 0x00464750: ZHM3MovementClimbLadder::~ZHM3MovementClimbLadder (68 bytes)

// 0x00464794: ZHM3MovementClimbDrainPipe::~ZHM3MovementClimbDrainPipe (52 bytes)
ZHM3MovementClimbDrainPipe::~ZHM3MovementClimbDrainPipe() {}

// 0x004647c8: ZHM3MovementClimbDrainPipe::~ZHM3MovementClimbDrainPipe (68 bytes)

// 0x0046480c: ZHM3MovementJumpBalcony::~ZHM3MovementJumpBalcony (52 bytes)
ZHM3MovementJumpBalcony::~ZHM3MovementJumpBalcony() {}

// 0x00464840: ZHM3MovementJumpBalcony::~ZHM3MovementJumpBalcony (68 bytes)

// 0x00464884: ZHM3MovementDead::~ZHM3MovementDead (36 bytes)
ZHM3MovementDead::~ZHM3MovementDead() {}

// 0x004648a8: ZHM3MovementDead::~ZHM3MovementDead (52 bytes)

// 0x004648dc: ZHM3MovementCutsequence::~ZHM3MovementCutsequence (36 bytes)
ZHM3MovementCutsequence::~ZHM3MovementCutsequence() {}

// 0x00464900: ZHM3MovementCutsequence::~ZHM3MovementCutsequence (52 bytes)

// 0x00464934: ZHM3MovementDialog::~ZHM3MovementDialog (36 bytes)
ZHM3MovementDialog::~ZHM3MovementDialog() {}

// 0x00464958: ZHM3MovementDialog::~ZHM3MovementDialog (52 bytes)

// 0x0046498c: ZHM3MovementOnTable::~ZHM3MovementOnTable (36 bytes)
ZHM3MovementOnTable::~ZHM3MovementOnTable() {}

// 0x004649b0: ZHM3MovementOnTable::~ZHM3MovementOnTable (52 bytes)

// 0x00464a3c: ZHM3MovementBaseMove::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementBaseMove::GetProperties() const {
    return Info;
}

// 0x00464a48: ZHM3MovementPrimaryMove::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementPrimaryMove::GetProperties() const {
    return Info;
}

// 0x00464a54: ZHM3MovementFall::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementFall::GetProperties() const {
    return Info;
}

// 0x00464a60: ZHM3MovementGuide::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementGuide::GetProperties() const {
    return Info;
}

// 0x00464a6c: ZHM3MovementGuideToMatPos::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementGuideToMatPos::GetProperties() const {
    return Info;
}

// 0x00464a78: ZHM3MovementHumanShield::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementHumanShield::GetProperties() const {
    return Info;
}

// 0x00464a84: ZHM3MovementClimbWall::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementClimbWall::GetProperties() const {
    return Info;
}

// 0x00464a90: ZHM3MovementHugWall::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementHugWall::GetProperties() const {
    return Info;
}

// 0x00464a9c: ZHM3MovementClimbBox::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementClimbBox::GetProperties() const {
    return Info;
}

// 0x00464aa8: ZHM3MovementPassObstacle::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementPassObstacle::GetProperties() const {
    return Info;
}

// 0x00464ab4: ZHM3MovementClimbThroughWindow::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementClimbThroughWindow::GetProperties() const {
    return Info;
}

// 0x00464ac0: ZHM3MovementScaleWall::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementScaleWall::GetProperties() const {
    return Info;
}

// 0x00464b44: ZHM3MovementClimbVerticalLine::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementClimbVerticalLine::GetProperties() const {
    return Info;
}

// 0x00464b50: ZHM3MovementClimbVerticalLine::MoveMount (8 bytes)
void ZHM3MovementClimbVerticalLine::MoveMount(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) {}

// 0x00464b58: ZHM3MovementClimbVerticalLine::GetTriggerDist (16 bytes)
float ZHM3MovementClimbVerticalLine::GetTriggerDist() {
    return 60.0f;
}

// 0x00464b68: ZHM3MovementClimbVerticalLine::GetTriggerAngle (16 bytes)
float ZHM3MovementClimbVerticalLine::GetTriggerAngle() {
    return 45.0f;
}

// 0x00464b78: ZHM3MovementClimbVerticalLine::GetTopGuideHitmanHeightDelta (16 bytes)
float ZHM3MovementClimbVerticalLine::GetTopGuideHitmanHeightDelta() {
    return 150.0f;
}

// 0x00464b88: ZHM3MovementClimbVerticalLine::GetMountAddHeight (8 bytes)
float ZHM3MovementClimbVerticalLine::GetMountAddHeight() { return 0.0f; }

// 0x00464b90: ZHM3MovementClimbVerticalLine::CanDismountDown (8 bytes)
bool ZHM3MovementClimbVerticalLine::CanDismountDown() { return true; }

// 0x00464b98: ZHM3MovementClimbVerticalLine::CanDismountUp (8 bytes)
bool ZHM3MovementClimbVerticalLine::CanDismountUp() { return true; }

// 0x00464ba0: ZHM3MovementClimbLadder::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementClimbLadder::GetProperties() const {
    return Info;
}

// 0x00464bac: ZHM3MovementClimbLadder::GetTriggerDist (12 bytes)
float ZHM3MovementClimbLadder::GetTriggerDist() {
    return m_fGuideTriggerDist;
}

// 0x00464bb8: ZHM3MovementClimbLadder::GetTriggerAngle (12 bytes)
float ZHM3MovementClimbLadder::GetTriggerAngle() {
    return m_fGuideTriggerAngle;
}

// 0x00464bc4: ZHM3MovementClimbLadder::GetTopGuideHitmanHeightDelta (12 bytes)
float ZHM3MovementClimbLadder::GetTopGuideHitmanHeightDelta() {
    return m_fTopGuideHitmanHeightDelta;
}

// 0x00464bd0: ZHM3MovementClimbLadder::GetMountAddHeight (12 bytes)
float ZHM3MovementClimbLadder::GetMountAddHeight() {
    return m_fMountAnimEndHeightAdd;
}

const float ZHM3MovementClimbLadder::m_fGuideTriggerDist = 80.0f;
const float ZHM3MovementClimbLadder::m_fGuideTriggerAngle = 45.0f;
const float ZHM3MovementClimbLadder::m_fTopGuideHitmanHeightDelta = 150.0f;
const float ZHM3MovementClimbLadder::m_fMountAnimEndHeightAdd = 30.0f;

// 0x00464bdc: ZHM3MovementClimbLadder::GetAnimDismount (8 bytes)
Animation::Header *ZHM3MovementClimbLadder::GetAnimDismount() {
    return m_pAnimClimbLadderUnMount;
}

// 0x00464be4: ZHM3MovementClimbLadder::GetAnimMount (8 bytes)
Animation::Header *ZHM3MovementClimbLadder::GetAnimMount() {
    return m_pAnimClimbLadderMount;
}

// 0x00464bec: ZHM3MovementClimbLadder::GetAnimLean (8 bytes)
Animation::Header *ZHM3MovementClimbLadder::GetAnimLean() {
    return m_pAnimClimbLadderLean;
}

// 0x00464bf4: ZHM3MovementClimbLadder::GetAnimFall (8 bytes)
Animation::Header *ZHM3MovementClimbLadder::GetAnimFall() {
    return m_pAnimClimbLadderFall;
}

// 0x00464bfc: ZHM3MovementClimbDrainPipe::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementClimbDrainPipe::GetProperties() const {
    return Info;
}

// 0x00464c08: ZHM3MovementClimbDrainPipe::GetTriggerDist (12 bytes)
float ZHM3MovementClimbDrainPipe::GetTriggerDist() {
    return m_fGuideTriggerDist;
}

// 0x00464c14: ZHM3MovementClimbDrainPipe::GetTriggerAngle (12 bytes)
float ZHM3MovementClimbDrainPipe::GetTriggerAngle() {
    return m_fGuideTriggerAngle;
}

// 0x00464c20: ZHM3MovementClimbDrainPipe::GetTopGuideHitmanHeightDelta (12 bytes)
float ZHM3MovementClimbDrainPipe::GetTopGuideHitmanHeightDelta() {
    return m_fTopGuideHitmanHeightDelta;
}

// 0x00464c2c: ZHM3MovementClimbDrainPipe::GetMountAddHeight (12 bytes)
float ZHM3MovementClimbDrainPipe::GetMountAddHeight() {
    return m_fMountAnimEndHeightAdd;
}

const float ZHM3MovementClimbDrainPipe::m_fGuideTriggerDist = 80.0f;
const float ZHM3MovementClimbDrainPipe::m_fGuideTriggerAngle = 45.0f;
const float ZHM3MovementClimbDrainPipe::m_fTopGuideHitmanHeightDelta = 112.0f;
const float ZHM3MovementClimbDrainPipe::m_fMountAnimEndHeightAdd = 0.0f;

// 0x00464c38: ZHM3MovementClimbDrainPipe::GetAnimMount (8 bytes)
Animation::Header *ZHM3MovementClimbDrainPipe::GetAnimMount() {
    return m_pAnimPipeMount;
}

// 0x00464c40: ZHM3MovementClimbDrainPipe::GetAnimLean (8 bytes)
Animation::Header *ZHM3MovementClimbDrainPipe::GetAnimLean() {
    return m_pAnimPipeLean;
}

// 0x00464c48: ZHM3MovementClimbDrainPipe::GetAnimFall (8 bytes)
Animation::Header *ZHM3MovementClimbDrainPipe::GetAnimFall() {
    return m_pAnimPipeFall;
}

// 0x00464c50: ZHM3MovementJumpBalcony::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementJumpBalcony::GetProperties() const {
    return Info;
}

// 0x00464c5c: ZHM3MovementDead::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementDead::GetProperties() const {
    return Info;
}

// 0x00464c68: ZHM3MovementKillTargetAnimLineup::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementKillTargetAnimLineup::GetProperties() const {
    return Info;
}

// 0x00464c74: ZHM3MovementCutsequence::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementCutsequence::GetProperties() const {
    return Info;
}

// 0x00464c80: ZHM3MovementDialog::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementDialog::GetProperties() const {
    return Info;
}

// 0x00464c8c: ZHM3MovementOnTable::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3MovementOnTable::GetProperties() const {
    return Info;
}

