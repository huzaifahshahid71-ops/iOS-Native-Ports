#include "engine/geomsextend/zactor.h"

#if !defined(OPENBLOOD_HOST_TEST)
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/zstdlib/zscriptc_messages.h"

int g_lShowPath = 0;
TypeID ZActor::m_Id = 0;
TypeID ZActor::m_Mask = 0;
ZMessageResolver ZActor::m_msgPathResponse("PathResponse");
ZMessageResolver ZActor::m_msgCanPenetrate("CanPenetrate");
ZMessageResolver ZActor::m_msgPathRequest("PATHREQUEST");
ZMessageResolver ZActor::m_msgPathFinished("PATHFINISHED");
ZMessageResolver ZActor::m_msgPathCanceled("PATHCANCELED");
ZMessageResolver ZActor::m_msgPathCanceledLockedDoor("PATHCANCELEDLOCKEDDOOR");
ZMessageResolver ZActor::m_msgPathError("PATHERROR");
ZMessageResolver ZActor::m_msgPathOpenDoor("PATHOPENDOOR");
ZMessageResolver ZActor::m_msgEnterCamera("CAM_ENTERCAMERA");
ZMessageResolver ZActor::m_msgPathNotify("PATHNOTIFY");
ZMessageResolver ZActor::m_msgEnterView("EnterView");
ZMessageResolver ZActor::m_msgLeaveView("LeaveView");
ZFactoryProducer<ZActor> ZActor_Producer(0x2007d0,
    ZGEOMCLASSINFO("ZActor", sizeof(ZActor), 0, 0x2007d0, 0, "ZLNKWHANDS",
        ZGeomValidator<ZActor>::SetTypeIDAndMask, &ZActor::m_Id, &ZActor::m_Mask));
ZGEOMCLASSINFO &ZActor::m_OldClassInfo = ZActor_Producer.m_Data;
Locomotion::ZFollowPath Locomotion::ZStates::m_FollowPath;
Locomotion::ZSpecialLink Locomotion::ZStates::m_SpecialLink;
Locomotion::ZFullBody Locomotion::ZStates::m_FullBody;
Locomotion::ZDead Locomotion::ZStates::m_Dead;
Locomotion::ZWounded Locomotion::ZStates::m_Wounded;
Locomotion::ZIdle Locomotion::ZStates::m_Idle;
Locomotion::ZState *Locomotion::ZStates::m_States[Locomotion::eMaxStates] = {
    &Locomotion::ZStates::m_FollowPath, &Locomotion::ZStates::m_FullBody, &Locomotion::ZStates::m_Dead,
    &Locomotion::ZStates::m_Wounded, &Locomotion::ZStates::m_SpecialLink, &Locomotion::ZStates::m_Idle
};
int Locomotion::ZStates::m_PathAction2Program[Locomotion::eMaxStates] = {
    Locomotion::eFollowPath,
    Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink,
    Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink,
    Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink,
    Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink,
    Locomotion::eSpecialLink, Locomotion::eSpecialLink, Locomotion::eSpecialLink
};
Locomotion::ZSet *Locomotion::ZMoveSets::m_pSets[15];
static bool g_PerformFullUpdate = true;
static const V2 v2Forward = { 0.0f, 1.0f };
int Locomotion::ZMoveSets::m_iSize = 0;
#endif

// 0x0019ff0c: ZActor::SetHero (8 bytes)
void ZActor::SetHero(unsigned int rHero) {
    m_rHero = rHero;
}

// 0x001a0e74: ZActor::GetActorState (8 bytes)
ZActor::ACTORSTATE ZActor::GetActorState() const {
    return static_cast<ZActor::ACTORSTATE>(m_ActorState);
}

// 0x001a0e8c: ZActor::EnablePathFinder (32 bytes)
void ZActor::EnablePathFinder(bool bEnable) {
    flags.bits.m_bPathFinderEnabled = bEnable;
}

// 0x001a0eac: ZActor::SetStopDistance (8 bytes)
void ZActor::SetStopDistance(float fDist) {
    m_fEndDist = fDist;
}

// 0x001a0eb4: ZActor::SetPathNotify (8 bytes)
void ZActor::SetPathNotify(float fLen) {
    m_fPathNotifyNext = fLen;
}

// 0x001a18f0: ZActor::SetShootIntoGroundInFullbody (32 bytes)
void ZActor::SetShootIntoGroundInFullbody(bool enabled) {
    flags.bits.m_bShootIntoGroundInFullbody = enabled;
}

// 0x004435f0: ZActor::SetPathNotifySyncToCycle (32 bytes)
void ZActor::SetPathNotifySyncToCycle(bool nSync) {
    flags.bits.m_bPathNotifySyncToCycle = nSync;
}

// 0x00443620: ZActor::SetStayInsidePath (32 bytes)
void ZActor::SetStayInsidePath(bool enabled) {
    flags.bits.m_bStayInsidePath = enabled;
}

// 0x00443640: ZActor::SetMoveSpeedMultiplier (8 bytes)
void ZActor::SetMoveSpeedMultiplier(float fMultiplier) {
    m_fMoveSpeedMultiplier = fMultiplier;
}

// 0x00443670: ZActor::GetActorList (8 bytes)
unsigned int ZActor::GetActorList() const {
    return m_rActorList;
}

#include "engine/system/debugbreak.h"
#include "engine/system/sqrt.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#if !defined(OPENBLOOD_HOST_TEST)
#include "engine/boids/clients/human.h"
#include "engine/boids/boidsystem/boidsystem.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_ps2/ps2registers.h"
#include "engine/enginedata/exchange_templates.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/eventsbase/zprojectile.h"
#include "engine/eventsbase/zshotactivate.h"
#include "engine/audio/soundengine/eventcontroller.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/audioevent.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/scriptlnkubanimend.h"
#include "engine/system/minmaxoperator.h"
ZPathWayReserver g_PathwayReserver;
#endif
#include "openblood/crt.h"

#if !defined(OPENBLOOD_HOST_TEST)
static void v3GetActorDirection(float *v3DirOut, ZActor *actor);
#endif

int g_BankingEnabled = 0;
float g_BankFactor = 10.0f;
float g_BankIn = 10000.0f;
float g_BankOut = 10000.0f;
float g_BankMax = 100.0f;
float g_BankTurnSpeedMax = 10000.0f;
int g_MoveSetForceNewBindings = 0;
#if !defined(OPENBLOOD_HOST_TEST)
static float v2AngleDifference(const float *v, const float *w);
#endif

// 0x0019ead8: vlenXZ (28 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
float vlenXZ(const float *v) {
    return ZSqrt(v[0] * v[0] + v[2] * v[2]);
}
#endif

// 0x0019eaf4: floatWithinPercentOf (84 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static bool floatWithinPercentOf(float value, float reference, float allowedDifferencePercent) {
    if (value == 0.0f || reference == 0.0f) {
        return false;
    }
    return ZAbs(1.0f - value / reference) <= allowedDifferencePercent;
}
#endif

// 0x0019eb48: v2AngleDifference (196 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static float v2AngleDifference(const float *v, const float *w) {
    float vDir[2];
    float wDir[2];
    v2norm(vDir, v);
    v2norm(wDir, w);
    float vPerp[2];
    vPerp[0] = vDir[1];
    vPerp[1] = -vDir[0];
    float cosAngle = v2dot(vDir, wDir);
    if (cosAngle > 1.0f) {
        cosAngle = 1.0f;
    } else {
        cosAngle = ZMAX(cosAngle, -1.0f);
    }
    float angle = fast_acos(cosAngle);
    if (v2dot(wDir, vPerp) < 0.0f) {
        angle = -angle;
    }
    return angle;
}
#endif

// 0x0019ec0c: v2GlobalToLocalSpace (92 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static void v2GlobalToLocalSpace(float *result, const float *xAxis, const float *v) {
    float yAxis[2];
    yAxis[0] = -xAxis[1];
    yAxis[1] = xAxis[0];
    result[0] = v2dot(v, xAxis);
    result[1] = v2dot(v, yAxis);
}
#endif

// 0x0019ec68: v2LocalToGlobalSpace (68 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static void v2LocalToGlobalSpace(float *result, const float *xAxis, const float *v) {
    float yAxis[2];
    yAxis[0] = -xAxis[1];
    yAxis[1] = xAxis[0];
    result[0] = v[0] * xAxis[0] + v[1] * yAxis[0];
    result[1] = v[0] * xAxis[1] + v[1] * yAxis[1];
}
#endif

// 0x0019ecac: v2GetRotationMatrix (92 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static void v2GetRotationMatrix(float *result, float angle) {
    result[0] = fast_cos(angle);
    result[1] = -fast_sin(angle);
    result[2] = fast_sin(angle);
    result[3] = fast_cos(angle);
}
#endif

// 0x0019ed08: v3GetActorDirection (88 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static void v3GetActorDirection(float *v3DirOut, ZActor *actor) {
    V3 vPosition;
    M33 mRoot;
    actor->GetActorRootTM(mRoot, vPosition);
    v3copy(v3DirOut, mRoot);
    vneg(v3DirOut);
}
#endif

// 0x0019ed60: v2GetActorDirection (56 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static void v2GetActorDirection(float *v2DirOut, ZActor *actor) {
    float v3Dir[3];
    v3GetActorDirection(v3Dir, actor);
    v2DirOut[0] = v3Dir[0];
    v2DirOut[1] = v3Dir[2];
}
#endif

// 0x0019ed98: GetV2DirRelativeToActorDir (76 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static void GetV2DirRelativeToActorDir(const float *forwardDir, const float *absolutedir, float *relativeDir) {
    float xAxis[2];
    xAxis[0] = forwardDir[1];
    xAxis[1] = -forwardDir[0];
    v2GlobalToLocalSpace(relativeDir, xAxis, absolutedir);
    v2norm(relativeDir);
}
#endif

// 0x0019ede4: GetV2DirRelativeToActorDir (72 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static void GetV2DirRelativeToActorDir(ZActor *pActor, const float *absolutedir, float *relativeDir) {
    float actorDir[2];
    v2GetActorDirection(actorDir, pActor);
    GetV2DirRelativeToActorDir(actorDir, absolutedir, relativeDir);
}
#endif

// 0x0019ee2c: ZActor::ZActor (184 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
// 0x0019eee4: ZActor::ZActor (184 bytes)
ZActor::ZActor(const char *Name, ZBaseGeom *pBaseGeom) : ZLNKWHANDS(Name, pBaseGeom) {
    Initialize(Name, pBaseGeom);
}
#endif

// 0x0019ef9c: ZActor::Initialize (908 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::Initialize(const char *Name, ZBaseGeom *pBaseGeom) {
    flags.bits.m_bPositionLock = false;
    flags.bits.m_bIgnoreReservations = false;
    m_Locomotion.m_CurrentAnim = 0;
    m_Locomotion.m_ActiveAnim = 0;
    m_Locomotion.bits.m_CurrentAnimMirrored = false;
    m_Locomotion.bits.m_UseGroundAnimFully = true;
    m_Locomotion.bits.m_TurnToEndDir = false;
    m_Locomotion.m_ActiveAnimPostTransitionDir[0] = 0.0f;
    m_Locomotion.m_ActiveAnimPostTransitionDir[1] = 0.0f;
    m_Locomotion.bits.m_State = ZLocomotionState::LOCOSTATE_DISABLED;
    flags.bits.m_bDontStop = false;
    m_Locomotion.m_MoveSetNr = -1;
    m_Locomotion.m_LocomotionSetTransition = -1;
    m_Locomotion.m_LookMode = ZLocomotionState::None;
    m_Locomotion.m_LookAtTarget = 0;
    m_Locomotion.m_PreferredState = 0;
    m_Locomotion.m_BlendOutAtFramePct = 0.0f;
    m_Locomotion.m_BlendOutToFramePct = 0.0f;
    m_Locomotion.m_LastFramePrc = -1.0f;
    m_Locomotion.m_ExpectedMoveStopDist = -1.0f;
    m_Locomotion.m_ShortestMoveStopDist = 0.0f;
    m_Locomotion.m_MoveCycleCorrectionSpeed = 0.0f;
    m_Locomotion.bits.m_CycleCorrectionAllowPct0 = true;
    m_Locomotion.bits.m_CycleCorrectionAllowPct50 = true;
    m_Locomotion.bits.m_InControlThisFrame = false;
    m_Locomotion.bits.m_OffScreenLastFrame = true;
    m_Locomotion.bits.m_AbortTransitionOnDistanceGrow = false;
    m_Locomotion.bits.m_PerformQuickStart = false;
    m_Locomotion.bits.m_LookAtEnabled = false;
    m_Locomotion.m_LastDistanceToMotionChange = 999999.0f;
    m_Locomotion.m_LastPreferredState = 0;
    m_Locomotion.bits.m_AbortTransitionOnDistanceGrow = false;
    m_Locomotion.bits.m_PerformQuickStart = false;
    m_Locomotion.bits.m_State = ZLocomotionState::LOCOSTATE_DISABLED;
    flags2.bits.m_bStopMovement = false;
    m_Action[0] = Locomotion::eNone;
    m_Action[1] = Locomotion::eNone;
    flags.bits.m_bPathFinderEnabled = true;
    flags.bits.m_bPathNotifyMsgSent = true;
    flags.bits.m_bPathDoneMsgSent = true;
    flags.bits.m_bCancelPathWhenPossible = false;
    m_rHeadTarget = 0;
    m_lInsideView = 0;
    m_iEndAction = -1;
    flags.bits.m_bUseEndDir = false;
    flags.bits.m_bPathRequest = false;
    if (!flags.bits.m_bPathRequest) {
        m_fEndDist = 0.0f;
        m_fPathNotify = 0.0f;
        m_fPathNotifyNext = 0.0f;
        m_lPathDoneFlag = PATH_RESERVED;
    } else {
        ZDebugBreak();
    }
    flags.bits.m_bStayInsidePath = false;
    m_fMoveSpeedMultiplier = 1.0f;
    flags.bits.m_bShootIntoGround = true;
    m_lShootIntoGroundFlag = 0x20;
    flags.bits.m_bShootIntoDynamic = false;
    flags.bits.m_bShootIntoGroundAlways = false;
    flags.bits.m_bShootIntoGroundInFullbody = false;
    flags.bits.m_bMoveBackward = false;
    m_fCurrentBaseMoveFramePrc = 0.0f;
    m_fCurrentBaseMoveDuration = 0.0f;
    m_MoveSetBindings.m_MoveSpeed = 170.0f;
    m_MoveSetBindings.m_PreferredSpeed = 170.0f;
    m_MoveSetBindings.m_MaxSpeed = 170.0f;
    m_ActorState = ACTORSTATE_AWAKE;
    m_fOldFootStepFrame = 0.0f;
    m_iPathfinderDoorKeyMask = 0xffffffff;
    m_pAudibleRoomList = 0;
    flags.bits.m_bIsSeeing = true;
    flags.bits.m_bIsVisible = true;
    flags.bits.m_bWounded = false;
    flags.bits.m_bIsScared = false;
    flags.bits.m_bDisableIdleAnimation = false;
    m_ePathCancelReason = eNONE;
    flags.bits.m_bUpdatePosition = true;
    m_fRunDustDist = 0.0f;
    g_pGameData->actor_vec.push_back(this);
    g_PathwayReserver.Clear();
    int iBoidID = g_pGameData->m_pkBoidSystem->NewBoidID();
    m_pkBoid = new ZHumanBoid(iBoidID, GetPathFinder4(), &m_Entity, this);
    if (g_pGameData)
        g_pGameData->m_pkBoidSystem->AddBoid(m_pkBoid);
    m_pkBoid->SetMode(eInActive);
    m_pScriptUBAnimToPlay = 0;
    m_nCurrentScriptUBAnimID = 0;
    m_fScriptUBAnimToPlayPrct = 0.0f;
    flags.bits.m_bScriptUBAnimLoop = false;
    flags.bits.m_bScriptUBAnimMirrored = false;
    m_fScriptUBAnimPitch = 1.0f;
    vreset(m_ContactNormal);
    vreset(m_LastShootIntoGroundPosition);
    m_LastShootIntoGroundHeight = 0.0f;
    m_InterpolatedHeightError = 0.0f;
    flags.bits.m_bEnableLookAt = true;
    m_FrameTimeAccumulator = 0.0f;
    m_FrameTimeAccumulatorBound = -1.0f;
    flags.bits.m_bPerformedFullUpdateLastFrame = false;
    flags.bits.m_bForceOnScreen = false;
    flags2.bits.m_bScriptPaused = false;
}
#endif

// 0x0019f328: ZActor::~ZActor (104 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
ZActor::~ZActor() {
    ZEntityTracker *tracker = g_pEngineData->m_pEntityTracker;
    if (tracker) {
        tracker->PathFinder()->RemoveNode(&m_Entity);
    }
}
#endif

// 0x0019f390: ZActor::~ZActor (104 bytes)

// 0x0019f3f8: ZActor::~ZActor (108 bytes)

// 0x0019f464: ZActor::LoadSave (2052 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
template <> void ISerializerStream::Exchange<char>(ZToken token, char &data);
template <> void ISerializerStream::Exchange<short>(const char *name, short &data);
template <> void ISerializerStream::Exchange<uint8>(const char *name, uint8 &data);

void ZActor::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZLNKWHANDS::LoadSave(stream, isSaving);

    M33 originalMat;
    V3 originalPos;
    GetActorRootTM(originalMat, originalPos);

    if (!isSaving) {
        ClearReservation();
    }

    stream.Exchange("m_Mask1", flags.m_Mask1);
    stream.Exchange("m_Mask2", flags2.m_Mask2);

    m_pkBoid->LoadSave(stream, isSaving);

    bool isRegistered = m_Reservation.GetLocation().Component() != -1;
    stream.Exchange("Reservation_Registered", isRegistered);
    if (isRegistered) {
        if (isSaving) {
            PF4::ZLocation loc = m_Reservation.GetLocation();
            loc.LoadSave(stream, isSaving);
        } else {
            PF4::ZLocation loc;
            loc.LoadSave(stream, isSaving);
            m_Reservation.m_Type = g_pEngineData->m_pEntityTracker->ReservedType();
            g_pEngineData->m_pPathfinder4Data->AddNode(&m_Reservation, loc);
        }
    }

    if (isSaving) {
        PF4::ZLocation loc = m_Entity.GetLocation();
        loc.LoadSave(stream, isSaving);
    } else {
        PF4::ZLocation loc;
        loc.LoadSave(stream, isSaving);
        g_pEngineData->m_pPathfinder4Data->RemoveNode(&m_Entity);
        g_pEngineData->m_pPathfinder4Data->AddNode(&m_Entity, loc);
    }

    stream.Exchange("m_ActorState", m_ActorState);
    stream.Exchange("m_iPathfinderDoorKeyMask", m_iPathfinderDoorKeyMask);
    stream.ExchangeArray("m_ContactNormal", m_ContactNormal, 3);
    stream.Exchange("m_lShootIntoGroundFlag", m_lShootIntoGroundFlag);

    if (!isSaving) {
        m_Path.Clear();
        m_Path.SetPathfinderData(g_pEngineData->m_pPathfinder4Data);
    }

    bool pathIsValid = m_Path.GetSize() > 0;
    stream.Exchange("pathIsValid", pathIsValid);
    if (pathIsValid) {
        m_Path.LoadSave(stream, isSaving);
        stream.Exchange("m_iEndAction", m_iEndAction);
        if (!isSaving) {
            PreparePath();
        }
        stream.Exchange("m_iQuePos", m_iQuePos);
        stream.Exchange("m_iNextPathTarget", m_iNextPathTarget);

        bool booltype;
        booltype = flags.bits.m_bPathNotifyMsgSent;
        stream.Exchange("m_bPathNotifyMsgSent", booltype);
        flags.bits.m_bPathNotifyMsgSent = booltype;

        booltype = flags.bits.m_bPathDoneMsgSent;
        stream.Exchange("m_bPathDoneMsgSent", booltype);
        flags.bits.m_bPathDoneMsgSent = booltype;

        booltype = flags.bits.m_bCancelPathWhenPossible;
        stream.Exchange("m_bCancelPathWhenPossible", booltype);
        flags.bits.m_bCancelPathWhenPossible = booltype;

        if (!isSaving) {
            if (m_iQuePos + 1 < m_iProgramQueSize) {
                m_Action[0] = m_ProgramQue[m_iQuePos].m_Program;
                m_Action[1] = m_ProgramQue[m_iQuePos + 1].m_Program;
            } else {
                m_Action[0] = m_ProgramQue[m_iQuePos].m_Program;
                m_Action[1] = Locomotion::eNone;
            }

            int nextPathTarget = m_iNextPathTarget;
            if (m_Action[0] != Locomotion::eNone) {
                Locomotion::ZStates::m_States[m_Action[0]]->TakeControl(this, true);
            }
            if (m_Action[0] == Locomotion::eFollowPath) {
                m_iNextPathTarget = nextPathTarget;
                static_cast<Locomotion::ZFollowPath *>(Locomotion::ZStates::m_States[Locomotion::eFollowPath])->SetBoidTargets(this, m_iQuePos);
            }
        }
    } else {
        stream.Exchange("m_Action0", m_Action[0]);
        stream.Exchange("m_Action1", m_Action[1]);

        stream.Exchange("m_iQuePos", m_iQuePos);
        stream.Exchange("m_iProgramQueSize", m_iProgramQueSize);

        for (int i = 0; i < m_iProgramQueSize; i++) {
            stream.Exchange("m_StartIndex", m_ProgramQue[i].m_StartIndex);
            stream.Exchange("m_EndIndex", m_ProgramQue[i].m_EndIndex);
            stream.Exchange("m_Program", m_ProgramQue[i].m_Program);
            stream.Exchange("m_PathAction", m_ProgramQue[i].m_PathAction);
        }
    }

    stream.ExchangeArray("m_vEndDir", m_vEndDir, 3);
    stream.ExchangeArray("m_vEndPos", m_vEndPos, 3);
    stream.Exchange("m_fEndDist", m_fEndDist);
    stream.Exchange("m_fPathNotify", m_fPathNotify);
    stream.Exchange("m_fPathNotifyNext", m_fPathNotifyNext);
    stream.Exchange("m_lPathDoneFlag", m_lPathDoneFlag);
    stream.Exchange("m_ePathCancelReason", m_ePathCancelReason);

    stream.Exchange("m_fMoveSpeedMultiplier", m_fMoveSpeedMultiplier);

    m_pkBoid->LoadSaveSubTarget(stream, isSaving);

    stream.Exchange("m_MoveSetNr", m_Locomotion.m_MoveSetNr);
    stream.Exchange("m_PreferredState", m_Locomotion.m_PreferredState);
    stream.Exchange("m_LastPreferredState", m_Locomotion.m_LastPreferredState);

    stream.Exchange("m_VariationSeed", m_MoveSetBindings.m_VariationSeed);
    stream.Exchange("m_VariationMask", m_MoveSetBindings.m_VariationMask);

    if (!isSaving) {
        int moveSetNr = m_Locomotion.m_MoveSetNr;
        if (moveSetNr != -1) {
            int preferredState = m_Locomotion.m_PreferredState;

            m_Locomotion.m_MoveSetNr = -1;
            m_Locomotion.m_PreferredState = 0;

            SetMoveSet(moveSetNr, preferredState, true);
        }
    }

    LoadSaveAnimations(stream, isSaving);

    if (isSaving) {
        int index = Animation::ToIndex(m_pScriptUBAnimToPlay);
        stream.Exchange("m_pScriptUBAnimToPlay", index);
    } else {
        int index;
        stream.Exchange("m_pScriptUBAnimToPlay", index);
        m_pScriptUBAnimToPlay = Animation::FromIndex(index);
    }

    stream.Exchange("m_fScriptUBAnimToPlayPrct", m_fScriptUBAnimToPlayPrct);
    stream.Exchange("m_nCurrentScriptUBAnimID", m_nCurrentScriptUBAnimID);
    stream.Exchange("m_fScriptUBAnimPitch", m_fScriptUBAnimPitch);

    if (isSaving) {
        int index = Animation::ToIndex(m_pAnimUBHoldRifle);
        stream.Exchange("m_pAnimUBHoldRifle", index);
    } else {
        int index;
        stream.Exchange("m_pAnimUBHoldRifle", index);
        m_pAnimUBHoldRifle = Animation::FromIndex(index);
    }

    stream.Exchange("m_rHeadTarget", m_rHeadTarget);

    if (!isSaving) {
        CheckForProgramSwitch();
        SetActorRootTM(originalMat, originalPos);
    }

    m_pBaseGeom->SetControl(BASEGEOM_UpdateLight | BASEGEOM_LightDirty, 0);
}
#endif

// 0x0019fc68: ZActor::ClassInit (464 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::ClassInit() {
    ZLNKWHANDS::ClassInit();
    flags.bits.m_bPathDone = false;
    m_Banking = 0.0f;
    flags.bits.m_bPositionLock = false;
    m_fMoveSpeedMultiplier = 1.0f;
    CameraMessages(true);
    m_lInsideView = 0;
    M33 m;
    GetRootTM(m, m_vInitialPos);
    vneg(m_vInitialDir, m);
    m_pAnimUBHoldRifle = GetAnimHeaderFromVariation(GetAnimVariationHandle("/Weapon/UB_HoldRifle"));
    SetSoundActive(true);
    m_Entity.m_Data = this;
    m_Entity.m_pBoid = m_pkBoid;
    ZEntityTracker *tracker = g_pEngineData->m_pEntityTracker;
    if (tracker) {
        tracker->AddActor(&m_Entity, m_vInitialPos);
    }
    m_pkBoid->TeleportPosition(ZVector3f(m_vInitialPos[0], m_vInitialPos[1], m_vInitialPos[2]));
    {
        V3 startNormal;
        vset(startNormal, 0.0f, 0.0f, 0.0f);
        m_pkBoid->SetTarget(m_vInitialPos, startNormal, 0.0f, true);
    }
    m_Reservation.m_Type = g_pEngineData->m_pEntityTracker->ReservedType();
    g_pEngineData->m_pPathfinder4Data->AddNode(&m_Reservation, m_Entity.GetLocation());
}
#endif

// 0x0019fe38: ZActor::ClassInit2 (212 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::ClassInit2() {
    ZLNKWHANDS::ClassInit2();
    if (g_pEngineData->m_pPathfinder4Data)
        EnablePathFinder(true);
    m_rActorList = ZLIST::m_TrackLinkObjectsInstance->GetRef();
    bool bMultiplayer = CComRead(g_pEngineData->GetGlobalCom(), "Multiplayer");
    if (bMultiplayer)
        SetHero(0);
    else
        SetHero(g_pGameData->GetPlayer(0)->GetRef());
}
#endif

// 0x0019ff14: ZActor::OnCameraEnter (220 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnCameraEnter() {
    UpdateGeometry(true);
    Animation::ActiveAnimation *pBoneAnim = GetGroundAnimation();
    if (pBoneAnim && (pBoneAnim->mode & (Animation::eAnimDest | Animation::eMoveGround)))
        return;
    if (m_ActorState == ACTORSTATE_DEAD || m_ActorState == ACTORSTATE_UNCONSCIOUS)
        return;
    V3 v;
    GetActorWorldPosition(v);
    ShootIntoGround(v, true, true);
    if (m_pBoneModify->IsRagdollActive() || m_pBoneModify->IsPassive())
        v[1] += 20.0f;
    SetActorWorldPosition(v);
}
#endif

// 0x0019fff0: ZActor::OnViewEnter (76 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnViewEnter() {
    m_lInsideView++;
    if (m_lInsideView == 1 && !(m_pBaseGeom->m_lControl & BASEGEOM_Hidden)) {
        Hide(false);
    }
}
#endif

// 0x001a003c: ZActor::OnViewLeave (72 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnViewLeave() {
    m_lInsideView--;
    if (m_lInsideView == 0 && !(m_pBaseGeom->m_lControl & BASEGEOM_Hidden)) {
        Hide(true);
    }
}
#endif

// 0x001a0084: ZActor::AnimEnd (104 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl) {
    ZIKLNKOBJ::AnimEnd(pBoneAnim, lControl);
    if (m_Action[0] != Locomotion::eNone) {
        Locomotion::ZStates::m_States[m_Action[0]]->AnimEnd(this, pBoneAnim);
    }
}
#endif

// 0x001a00ec: ZActor::ClassCommand (248 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
int32 ZActor::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == m_msgEnterCamera) {
        OnCameraEnter();
    } else if (Msg == m_msgEnterView) {
        OnViewEnter();
        return 0;
    } else if (Msg == m_msgLeaveView) {
        OnViewLeave();
        return 0;
    } else if (Msg == m_msgPathResponse) {
        ZDebugBreak();
        return 0;
    } else if (Msg == m_msgCanPenetrate) {
        SProjectilePenetrate *pPenetrate = static_cast<SProjectilePenetrate *>(pData);
        if (pPenetrate->pProjectile)
            pPenetrate->bPenetrate = pPenetrate->pProjectile->GetStatusFlag(SF_CAN_PENETRATE);
    }
    if (!IsInCutSequence())
        ZLNKWHANDS::ClassCommand(Msg, pData);
    return 0;
}
#endif

// 0x001a01e4: ZActor::SetScriptUBAnimToPlay (144 bytes)
#if !defined(OPENBLOOD_HOST_TEST)

int32 ZActor::SetScriptUBAnimToPlay(Animation::Header *pAnim, float pitch, bool mirror) {
    int32 animId = 0;
    if (pAnim && (pAnim->m_OldControl & Animation::OLDCONTROL_UpperBody)) {
        m_pScriptUBAnimToPlay = pAnim;
        m_nCurrentScriptUBAnimID = g_pEngineData->GetNextAnimId();
        m_fScriptUBAnimPitch = pitch;
        m_fScriptUBAnimToPlayPrct = 0;
        flags.bits.m_bScriptUBAnimMirrored = mirror;
        animId = m_nCurrentScriptUBAnimID;
    }
    return animId;
}
#endif

// 0x001a0274: ZActor::StopScriptUBAnimPlay (196 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
int32 ZActor::StopScriptUBAnimPlay() {
    int32 nStoppedAnimID = 0;
    if (m_nCurrentScriptUBAnimID) {
        nStoppedAnimID = m_nCurrentScriptUBAnimID;
        Animation::Header *pAnimHeader = m_pScriptUBAnimToPlay;
        m_fScriptUBAnimToPlayPrct = 0.0f;
        bool bUpperBodyOnly = pAnimHeader->IsUpperBody();
        StopAnimSound(!bUpperBodyOnly, 0, false);
        int32 nAnimID = m_nCurrentScriptUBAnimID;
        SendCommand(ZMSG_ScriptLnkUBAnimEnd, &nAnimID, 0);
        m_pScriptUBAnimToPlay = 0;
        m_nCurrentScriptUBAnimID = 0;
        flags.bits.m_bScriptUBAnimLoop = false;
        flags.bits.m_bScriptUBAnimMirrored = false;
        m_fScriptUBAnimPitch = 1.0f;
    }
    return nStoppedAnimID;
}
#endif

// 0x001a0338: ZActor::HasScriptUBAnim (12 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool ZActor::HasScriptUBAnim() {
    return m_pScriptUBAnimToPlay != 0;
}
#endif

// 0x001a0344: ZActor::ClassFrameUpdate (1768 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::ClassFrameUpdate() {
    static float timeSliceSpread = 0.0f;
    if (flags.bits.m_bForceOnScreen) {
        if (!IsRagdollActive())
            flags.bits.m_bForceOnScreen = false;
        if (flags.bits.m_bForceOnScreen)
            m_pBaseGeom->SetControl(BASEGEOM_InDrawList, 0);
    }
    bool bOnScreen = m_pBaseGeom->IsInDrawList();
    bool firstFrame = m_FrameTimeAccumulatorBound == -1.0f;
    g_PerformFullUpdate = false;
    if (firstFrame || flags.bits.m_bPerformedFullUpdateLastFrame) {
        if (!firstFrame) {
            m_FrameTimeAccumulatorBound -= m_FrameTimeAccumulator;
            if (m_FrameTimeAccumulatorBound <= 0.0f)
                m_FrameTimeAccumulatorBound += 0.5f;
        } else {
            m_FrameTimeAccumulatorBound = g_pSysInterface->DeltaFrameTime + 0.5f - timeSliceSpread;
            float fSpreadStep = 0.05f;
            float variation = g_pSysInterface->FRand(0, 0) * fSpreadStep - 0.025f;
            m_FrameTimeAccumulatorBound += variation;
            timeSliceSpread += fSpreadStep;
            if (0.5f <= timeSliceSpread)
                timeSliceSpread = 0.0f;
        }
        m_FrameTimeAccumulator = 0.0f;
    }
    flags.bits.m_bPerformedFullUpdateLastFrame = false;
    m_FrameTimeAccumulator += g_pSysInterface->DeltaFrameTime;
    if (bOnScreen || firstFrame || IsRagdollActive()
        || m_FrameTimeAccumulator >= m_FrameTimeAccumulatorBound) {
        g_PerformFullUpdate = true;
        flags.bits.m_bPerformedFullUpdateLastFrame = true;
    }
    UpdateVisibilityPosition();
    if (IsInCutSequence() || GetActorState() != ZActor::ACTORSTATE_AWAKE) {
        DisableIK();
        if (GetActorState() != ZActor::ACTORSTATE_AWAKE) {
            UpdateAnimationsAndGroundLink(-1.0f);
            UpdatePosition();
        } else {
            ZIKLNKOBJ::ClassFrameUpdate();
        }
        m_Locomotion.bits.m_OffScreenLastFrame = !bOnScreen;
    } else {
        if (g_PerformFullUpdate) {
            UpdateAnimationsAndGroundLink(m_FrameTimeAccumulator);
        } else {
            if (m_Model)
                m_Model->PostAnim(0.0f);
            vreset(m_Ground._Pos);
            mreset(m_Ground._Mat);
        }
        if (bOnScreen)
            UpdatePosition();
        else
            UpdatePositionOffScreen();
        m_Locomotion.bits.m_OffScreenLastFrame = !bOnScreen;
        UpdateCurrentLnkAction();
        UpdateTargets();
        if (m_rHeadTarget && flags.bits.m_bEnableLookAt) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(m_rHeadTarget);
            if (pGeom) {
                V3 vScratch;
                V3 vPosTarget;
                if (IsGeomType<ZIKLNKOBJ>(pGeom)) {
                    if (pGeom->m_pBaseGeom->IsInDrawList()) {
                        M33 mHead;
                        ZIKLNKOBJ *pLnkObj = static_cast<ZIKLNKOBJ *>(pGeom);
                        pLnkObj->GetIKBoneMatPos(pLnkObj->HeadBoneIndex(), mHead, vPosTarget);
                    } else {
                        zmath::vset(vPosTarget, 0.0f, 170.0f, 0.0f);
                    }
                } else {
                    vreset(vPosTarget);
                }
                pGeom->GetRootPoint(vPosTarget);
                GetLocalPoint(vPosTarget);
                SetHeadTarget(vPosTarget, 1.0f);
            }
        }
        if (CurrentLnkActionId() == 0) {
            if (m_pScriptUBAnimToPlay) {
                int32 lControl = flags.bits.m_bScriptUBAnimMirrored << 15;
                if (m_fScriptUBAnimToPlayPrct == 0.0f) {
                    bool bUpperBodyOnly = m_pScriptUBAnimToPlay->IsUpperBody();
                    StartAnimSound(m_pScriptUBAnimToPlay->m_SoundIndex, !bUpperBodyOnly, 0, 0.0f, false, 0);
                }
                float lengthInSecs = static_cast<float>(m_pScriptUBAnimToPlay->m_Frames) / 25.0f;
                m_fScriptUBAnimToPlayPrct += g_pSysInterface->DeltaFrameTime / lengthInSecs;
                if (m_fScriptUBAnimToPlayPrct > 1.0f) {
                    if (!flags.bits.m_bScriptUBAnimLoop) {
                        m_fScriptUBAnimToPlayPrct = 0.0f;
                        bool bUpperBodyOnly = m_pScriptUBAnimToPlay->IsUpperBody();
                        StopAnimSound(!bUpperBodyOnly, 0, false);
                        SendScriptLnkUBAnimEnd(this, m_nCurrentScriptUBAnimID);
                        m_pScriptUBAnimToPlay = 0;
                        m_nCurrentScriptUBAnimID = 0;
                    } else {
                        m_fScriptUBAnimToPlayPrct = fast_mod(m_fScriptUBAnimToPlayPrct, 1.0f);
                        float frameStart = m_fScriptUBAnimToPlayPrct * static_cast<float>(m_pScriptUBAnimToPlay->m_Frames);
                        if (m_fScriptUBAnimToPlayPrct != 0.0f) {
                            bool bUpperBodyOnly = m_pScriptUBAnimToPlay->IsUpperBody();
                            StartAnimSound(m_pScriptUBAnimToPlay->m_SoundIndex, !bUpperBodyOnly, 0, frameStart, false, 0);
                        }
                    }
                }
                if (m_pScriptUBAnimToPlay)
                    SetBoneFrameBlend(m_pScriptUBAnimToPlay, m_fScriptUBAnimToPlayPrct, 1.0f, 0, lControl);
            } else {
                bool bRightHanded = false;
                Animation::Header *pAnimHeader = GetCurrentUBAnim(GetRHandItem(), GetLHandItem(), bRightHanded);
                if (pAnimHeader) {
                    int32 lControl = ANIMCON_Priority2;
                    if (bRightHanded)
                        lControl = ANIMCON_Mirror | ANIMCON_Priority2;
                    float fFramePct = fast_mod(m_fCurrentBaseMoveFramePrc, 1.0f);
                    SetBoneFrameBlend(pAnimHeader, fFramePct, 1.0f, 0, lControl);
                }
            }
        }
        flags.bits.m_bMoveBackward = false;
    }
}
#endif

// 0x001a0a2c: ZActor::SetRootTM (40 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetRootTM(const float *m, const float *v) {
    ZDebugBreak();
    SetActorRootTM(m, v);
}
#endif

// 0x001a0a54: ZActor::SetActorRootTM (76 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetActorRootTM(const float *m, const float *p) {
    m_pBaseGeom->ParentGroup()->SetRootTM(m, p);
}
#endif

// 0x001a0aa0: ZActor::SetActorPosDir (128 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetActorPosDir(const float *pos, const float *dir) {
    M33 mRoot;
    V3 vBackward;
    v3copy(vBackward, dir);
    vneg(vBackward);
    createmat(mRoot, vBackward, 0);
    SetActorRootTM(mRoot, pos);
}
#endif

// 0x001a0b20: ZActor::GetActorRootTM (64 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::GetActorRootTM(float *m, float *p) const {
    m_pBaseGeom->ParentGroup()->GetRootTM(m, p);
}
#endif

// 0x001a0b60: ZActor::SetWorldPosition (40 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetWorldPosition(const float *v0) {
    ZDebugBreak();
    SetActorWorldPosition(v0);
}
#endif

// 0x001a0b88: ZActor::GetActorWorldPosition (48 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::GetActorWorldPosition(float *v0) const {
    m_pBaseGeom->ParentGroup()->GetWorldPosition(v0);
}
#endif

// 0x001a0bb8: ZActor::SetActorWorldPosition (60 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetActorWorldPosition(const float *v0) {
    m_pBaseGeom->ParentGroup()->SetWorldPosition(v0);
}
#endif

// 0x001a0bf4: ZActor::MoveToMatPos (200 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::MoveToMatPos(const float *m0, const float *p0) {
    SetActorRootTM(m0, p0);
    ZVector3f vPosition(p0[0], p0[1], p0[2]);
    char szDebugText[128];
    m_pkBoid->TeleportPosition(vPosition);
    m_pkBoid->SetTrackerPosition(ZVector3f(p0[0], p0[1], p0[2]));
    if (!IsInCutSequence() && m_Path.GetSize() > 0)
        RemovePath(PATH_CANCELED, eMOVED_TO_POS, false);
}
#endif

// 0x001a0cbc: ZActor::Hide (104 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::Hide(bool bOnOff) {
    if (bOnOff) {
        ZGEOM::Hide(true);
    } else {
        ZGEOM::Hide(false);
        if (m_lInsideView) {
            OnCameraEnter();
        }
    }
}
#endif

// 0x001a0d24: ZActor::SetActorState (336 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
ZActor::ACTORSTATE ZActor::SetActorState(const ACTORSTATE ActorState) {
    ACTORSTATE OldState = static_cast<ACTORSTATE>(m_ActorState);
    switch (ActorState) {
    case ACTORSTATE_AWAKE:
        ZCheckVisible::m_pCheckVisible->RemoveSeeableActor(this);
        SetSeeing(true);
        break;
    case ACTORSTATE_DEAD:
        SetSoundActive(false);
        StopAudio();
        RemovePath(PATH_CANCELED, eREQUEST, false);
        RemoveCurrentLnkAction();
        ClearReservation();
        break;
    case ACTORSTATE_UNCONSCIOUS:
        SetSeeing(false);
        ZCheckVisible::m_pCheckVisible->AddSeeableActor(this, SEEABLE_Actor);
        StopAllAnims(false);
        RemovePath(PATH_CANCELED, eREQUEST, false);
        RemoveCurrentLnkAction();
        break;
    default:
        break;
    }
    m_ActorState = ActorState;
    return OldState;
}
#endif

// 0x001a0e7c: ZActor::GetPathFinder4 (16 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
PF4::ZInterface *ZActor::GetPathFinder4() const {
    return g_pEngineData->m_pPathfinder4Data;
}
#endif

// 0x001a0ebc: ZActor::SetEndDir (104 bytes)
void ZActor::SetEndDir(const float *vEndDir) {
    if (vEndDir) {
        v3copy(m_vEndDir, vEndDir);
        m_vEndDir[1] = 0.0f;
        vnorm(m_vEndDir);
        flags.bits.m_bUseEndDir = true;
    } else {
        flags.bits.m_bUseEndDir = false;
    }
}

// 0x001a0f24: ZActor::FindNextPathBlocker (8 bytes)
void ZActor::FindNextPathBlocker() {}

// 0x001a0f2c: ZActor::ShootIntoGroundRegularly (672 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::ShootIntoGroundRegularly(float *vPos, const bool bForce, const bool bMakeDustAndSoundAndCalcHint, float fDeltaTime) {
    if (IsInCutSequence()) {
        return;
    }
    if (!flags.bits.m_bShootIntoGround) {
        return;
    }
    if (IsInElevator()) {
        ShootIntoGround(vPos, bForce, bMakeDustAndSoundAndCalcHint);
        return;
    }
    if (vIsZero(m_ContactNormal)) {
        ShootIntoGround(vPos, bForce, bMakeDustAndSoundAndCalcHint);
        return;
    }
    V3 diff;
    V3 xzDiff;
    xzDiff[1] = 0.0f;
    vsub(diff, m_LastShootIntoGroundPosition, vPos);
    xzDiff[0] = diff[0];
    xzDiff[2] = diff[2];
    float xzDist = vlen(xzDiff);
    float interpolatedHeight = 0.0f;
    if (m_ContactNormal[1] == 0.0f || m_ContactNormal[1] == 1.0f) {
        interpolatedHeight = m_LastShootIntoGroundHeight;
    } else {
        interpolatedHeight = m_LastShootIntoGroundHeight - ZDot(xzDiff, m_ContactNormal) * (1.0f / -m_ContactNormal[1]);
    }
    bool interpolatedHeightInvalid = m_LastShootIntoGroundHeight == 0.0f;
    if (14.0f < xzDist || m_ContactNormal[1] < 0.6f || interpolatedHeightInvalid) {
        float oldError = m_InterpolatedHeightError;
        ShootIntoGround(vPos, bForce, bMakeDustAndSoundAndCalcHint);
        if (interpolatedHeightInvalid) {
            m_InterpolatedHeightError = 0.0f;
        } else {
            m_InterpolatedHeightError = oldError + (interpolatedHeight - vPos[1]);
            if (m_InterpolatedHeightError > 30.0f) {
                m_InterpolatedHeightError = 30.0f;
            } else if (m_InterpolatedHeightError < -30.0f) {
                m_InterpolatedHeightError = -30.0f;
            }
        }
    } else {
        vPos[1] = interpolatedHeight;
    }
    PullToValue<float>(m_InterpolatedHeightError, m_InterpolatedHeightError, 0.0f, fDeltaTime * 40.0f);
    vPos[1] += m_InterpolatedHeightError;
}
#endif

// 0x001a11cc: ZActor::ShootIntoGround (1792 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::ShootIntoGround(float *vPos, const bool bForce, const bool bMakeDustAndSoundAndCalcHint) {
    if (IsInCutSequence())
        return;
    bool bPossiblyVisible = false;
    if (Parent()->m_pBaseGeom->m_lControl & BASEGEOM_Dynamic) {
        ZBaseGeomRoomList *pRoomList = Parent()->m_pBaseGeom->GetRoomListPtr();
        if (pRoomList && pRoomList->m_cNrRooms) {
            for (uint32 a = 0; a != pRoomList->m_cNrRooms; a++) {
                ZROOM *pRoom = pRoomList->GetRoom(a);
                if (pRoom->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList || pRoom->m_iLastVisibleFrameCount == g_pSysInterface->m_lFrameCount - 1) {
                    bPossiblyVisible = true;
                    break;
                }
            }
        }
    } else {
        ZBaseGeom *pBase = Parent()->Parent()->m_pBaseGeom;
        while (pBase) {
            if (IsGeomType<ZROOM>(pBase))
                break;
            pBase = pBase->m_pParent;
        }
        if (pBase) {
            ZROOM *pRoom = static_cast<ZROOM *>(pBase->m_pExtraGeom);
            if (pRoom->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList || pRoom->m_iLastVisibleFrameCount == g_pSysInterface->m_lFrameCount - 1)
                bPossiblyVisible = true;
        }
    }
    if (!bPossiblyVisible && !bForce)
        return;
    v3copy(m_LastShootIntoGroundPosition, vPos);
    SExtendedImpactInfo Impact;
    Impact.Reset();
    REF rImpact = 0;
    if (flags.bits.m_bShootIntoGround) {
        V3 lp;
        V3 ln;
        v3copy(lp, vPos);
        lp[1] += 100.0f;
        zmath::vset(ln, 0.0f, -250.0f, 0.0f);
        bool bFound = ZCollisionBase::s_pCollisionBase->CalcLineColi(
            &Impact, GT_StdObjs, lp, ln, true, m_lShootIntoGroundFlag, true,
            flags.bits.m_bShootIntoDynamic);
        if (!bFound) {
            V3 vRand = { g_pSysInterface->FRand1(0, 0), 0.0f, g_pSysInterface->FRand1(0, 0) };
            if (vnorm(vRand) == 0.0f)
                zmath::vset(vRand, 0.0f, 0.0f, 1.0f);
            vaddscalar(lp, vRand, 10.0f);
            bFound = ZCollisionBase::s_pCollisionBase->CalcLineColi(
                &Impact, GT_StdObjs, lp, ln, true, m_lShootIntoGroundFlag, true,
                flags.bits.m_bShootIntoDynamic);
            if (!bFound) {
                v3copy(lp, vPos);
                lp[1] += 100.0f;
                zmath::vset(ln, 0.0f, -5000.0f, 0.0f);
                bFound = ZCollisionBase::s_pCollisionBase->CalcLineColi(
                    &Impact, GT_StdObjs, lp, ln, true, m_lShootIntoGroundFlag, true,
                    flags.bits.m_bShootIntoDynamic);
            }
        }
        if (bFound) {
            vPos[1] = Impact.vPosition[1];
            flags.bits.m_bShootIntoGroundFailed = false;
            rImpact = ZGeomBuffer::m_Instance->GeomPtrToRef(Impact.pBaseGeom);
        } else {
            flags.bits.m_bShootIntoGroundFailed = true;
        }
        if (!flags.bits.m_bShootIntoGroundFailed) {
            SetContactGeom(rImpact);
            V3 vEdge1;
            V3 vEdge2;
            vsub(vEdge1, Impact.vP3, Impact.vP1);
            vsub(vEdge2, Impact.vP2, Impact.vP1);
            vcross(m_ContactNormal, vEdge1, vEdge2);
            vnorm(m_ContactNormal);
            Impact.pBaseGeom->m_pExtraGeom->GetRootVect(m_ContactNormal);
            vnorm(m_ContactNormal);
        } else {
            SetContactGeom(0);
            vreset(m_ContactNormal);
        }
        m_LastShootIntoGroundHeight = vPos[1];
        m_InterpolatedHeightError = 0.0f;
    }
    if (bMakeDustAndSoundAndCalcHint && !flags.bits.m_bShootIntoGroundFailed && (Parent()->m_pBaseGeom->m_lControl & BASEGEOM_Dynamic)) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rImpact);
        if (pGeom) {
            ZGEOM *pGroup = pGeom->m_pBaseGeom->ParentGroup();
            while (pGroup && !IsGeomType<ZROOM>(pGroup))
                pGroup = pGroup->m_pBaseGeom->ParentGroup();
            if (pGroup) {
                ZROOM *pRoom = static_cast<ZROOM *>(pGroup);
                ZBaseGeomRoomList *pRoomList = Parent()->m_pBaseGeom->GetRoomListPtr();
                if (pRoomList) {
                    if (!pRoomList->Exists(pRoom))
                        Parent()->m_pBaseGeom->AddToRoomList(pRoom);
                } else {
                    Parent()->m_pBaseGeom->SetMainRoom(pRoom);
                }
            }
            TMaterialDescID lMaterialDescID(Impact.m_iColiMaterialDescId ? Impact.m_iColiMaterialDescId : 1);
            m_ContactMaterialDescID = lMaterialDescID.Value() ? lMaterialDescID.Value() : 1;
            m_pFootDustTemplate = ZGEOM::RefToPtr(
                BS_Runtime::ZMaterialDescriptionDB::Instance().GetSceneResourceProperty(
                    lMaterialDescID, ZIKLNKOBJ::ContactDepris));
        }
    }
    if (rImpact)
        ShootIntoGroundCallback(&Impact);
}
#endif

// 0x001a18cc: ZActor::SetShootIntoGround (36 bytes)
void ZActor::SetShootIntoGround(bool bOnOff) {
    m_InterpolatedHeightError = 0.0f;
    m_LastShootIntoGroundHeight = 0.0f;
    flags.bits.m_bShootIntoGround = bOnOff;
}

// 0x001a1910: ZActor::ActivateAnimSegment (268 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
Animation::ActiveAnimation *ZActor::ActivateAnimSegment(Animation::Header *pAnimHeader, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed) {
    if (!pAnimHeader) {
        return 0;
    }
    if (m_Path.GetSize() > 0 && (pAnimHeader->m_OldControl & 0x40)) {
        if (m_Action[0] == Locomotion::eSpecialLink) {
            return 0;
        }
        if ((AnimCon & ANIMCON_Loop) || vlen2(pAnimHeader->m_CycleDist) > 0.0001220703125f) {
            RemovePath(PATH_CANCELED, eANIMATION, false);
        }
    }
    return ZLNKOBJ::ActivateAnimSegment(pAnimHeader, AnimCon, fStartFrame, fEndFrame, fAnimSpeed);
}
#endif

// 0x001a1a1c: ZActor::CanPlayAnimSegment (56 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool ZActor::CanPlayAnimSegment(Animation::Header *pAnimHeader, float fFrom, float fTo, const float *m0, const float *p0, bool bMirror, float fGroundCheckHeight, float fGroundCheckLength) {
    if (m_Path.GetSize() > 0 && m_Action[0] == Locomotion::eSpecialLink) {
        return false;
    }
    return ZIKLNKOBJ::CanPlayAnimSegment(pAnimHeader, fFrom, fTo, m0, p0, bMirror, fGroundCheckHeight, fGroundCheckLength);
}
#endif

// 0x001a1a54: ZActor::PreparePath (792 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::PreparePath() {
    char szDebugText[128];
    bool abortPreparePath = false;
    m_iQuePos = -1;
    m_iProgramQueSize = 0;
    if (m_Path.GetSize() > 0) {
        int curent = m_Path.GetAction(0);
        int c = 1;
        m_ProgramQue[m_iProgramQueSize].m_StartIndex = 0;
        m_ProgramQue[m_iProgramQueSize].m_PathAction = curent;
        m_ProgramQue[m_iProgramQueSize].m_Program = Locomotion::ZStates::m_PathAction2Program[curent];
        while (c < m_Path.getNodeCount()) {
            if (m_iProgramQueSize >= 40) {
                abortPreparePath = true;
                break;
            }
            if (m_Path.GetAction(c) != curent) {
                m_ProgramQue[m_iProgramQueSize].m_EndIndex = c - 1;
                m_iProgramQueSize++;
                curent = m_Path.GetAction(c);
                m_ProgramQue[m_iProgramQueSize].m_PathAction = curent;
                m_ProgramQue[m_iProgramQueSize].m_Program = Locomotion::ZStates::m_PathAction2Program[curent];
                if (c > 0 && m_ProgramQue[m_iProgramQueSize].m_Program == 0) {
                    m_ProgramQue[m_iProgramQueSize].m_StartIndex = c - 1;
                } else {
                    m_ProgramQue[m_iProgramQueSize].m_StartIndex = c;
                }
            }
            c++;
        }
        m_ProgramQue[m_iProgramQueSize].m_EndIndex = c - 1;
        m_iProgramQueSize++;
    }
    if (!abortPreparePath) {
        if (m_iEndAction != -1) {
            m_ProgramQue[m_iProgramQueSize].m_StartIndex = 0;
            m_ProgramQue[m_iProgramQueSize].m_EndIndex = 0;
            m_ProgramQue[m_iProgramQueSize].m_Program = m_iEndAction;
            m_ProgramQue[m_iProgramQueSize].m_PathAction = -1;
            m_iProgramQueSize++;
        }
        if (m_iProgramQueSize >= 40) {
            abortPreparePath = true;
        }
        if (!abortPreparePath) {
            m_ProgramQue[m_iProgramQueSize].m_StartIndex = 0;
            m_ProgramQue[m_iProgramQueSize].m_EndIndex = 0;
            m_ProgramQue[m_iProgramQueSize].m_Program = Locomotion::eIdle;
            m_ProgramQue[m_iProgramQueSize].m_PathAction = -1;
            m_iProgramQueSize++;
            if (m_iProgramQueSize >= 40) {
                abortPreparePath = true;
            }
            if (!abortPreparePath) {
                m_ProgramQue[m_iProgramQueSize].m_StartIndex = 0;
                m_ProgramQue[m_iProgramQueSize].m_EndIndex = 0;
                m_ProgramQue[m_iProgramQueSize].m_Program = Locomotion::eNone;
                m_ProgramQue[m_iProgramQueSize].m_PathAction = -1;
                if (m_iProgramQueSize >= 40) {
                    abortPreparePath = true;
                }
            }
        }
    }
    if (abortPreparePath) {
        m_Path.Clear();
        PreparePath();
        CancelPathWhenPossible();
    }
}
#endif

// 0x001a1d6c: ZActor::SetMovePoolWeight (20 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetMovePoolWeight(float w) {
    if (m_pkBoid) {
        m_pkBoid->SetWeight(w);
    }
}
#endif

// 0x001a1d80: ZActor::GetCurrentAction (188 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
int8 ZActor::GetCurrentAction() {
    if ((GroundAnimated() && !(GetGroundAnimation()->mode & Animation::eFromLocomotionSystem)) || m_pBoneModify->IsRagdollActive()) {
        return Locomotion::eFullBody;
    }
    if (GetActorState() != ACTORSTATE_AWAKE) {
        return Locomotion::eDead;
    }
    if (flags.bits.m_bWounded) {
        return Locomotion::eWounded;
    }
    if (m_Path.GetSize() > 0) {
        if (m_iQuePos == -1) {
            return Locomotion::eNone;
        }
        return m_ProgramQue[m_iQuePos].m_Program;
    }
    return Locomotion::eIdle;
}
#endif

// 0x001a1e3c: ZActor::UpdatePositionOffScreen (36 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
float ZActor::UpdatePositionOffScreen() {
    return UpdatePosition();
}
#endif

// 0x001a1e60: ZActor::UpdatePosition (1148 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
float ZActor::UpdatePosition() {
    if (!flags.bits.m_bUpdatePosition)
        return 0.0f;
    V3 p;
    GetActorWorldPosition(p);
    p[0] = m_pkBoid->GetTrackerPosition().x;
    p[2] = m_pkBoid->GetTrackerPosition().z;
    SetActorWorldPosition(p);
    FadeOutLookAt(g_pSysInterface->DeltaFrameTime);
    FadeOutBanking(g_pSysInterface->DeltaFrameTime);
    m_Locomotion.bits.m_InControlThisFrame = false;
    if (!g_PerformFullUpdate) {
        if (m_Path.GetSize() > 0) {
            GetActorWorldPosition(p);
            p[0] = m_pkBoid->GetTrackerPosition().x;
            p[2] = m_pkBoid->GetTrackerPosition().z;
            SetActorWorldPosition(p);
            m_Action[0] = m_ProgramQue[m_iQuePos].m_Program;
            m_Action[1] = m_ProgramQue[m_iQuePos + 1].m_Program;
            CheckForPathProgramSwitch();
            if (flags.bits.m_bCancelPathWhenPossible && m_Path.GetSize() > 0)
                RemovePath(PATH_CANCELED, eUNSPECIFIED, false);
            if (m_Path.GetSize() > 0)
                Locomotion::ZStates::m_States[m_Action[0]]->UpdatePosition(this, g_pSysInterface->DeltaFrameTime);
        }
        return 0.0f;
    }
    float fDeltaTime = m_FrameTimeAccumulator;
    bool bOnScreen = m_pBaseGeom->IsInDrawList();
    CheckForProgramSwitch();
    if (m_Action[0] != Locomotion::eNone) {
        if (m_Action[0] == Locomotion::eFollowPath)
            Locomotion::ZStates::m_States[Locomotion::eFollowPath]->UpdatePosition(this, g_pSysInterface->DeltaFrameTime);
        else
            Locomotion::ZStates::m_States[m_Action[0]]->UpdatePosition(this, fDeltaTime);
    }
    if (flags2.bits.m_bStopMovement) {
        if (!m_pkBoid->IsMovementPausing() || (m_pkBoid->IsMovementPaused() && (m_pkBoid->m_fSpeed <= 0.0f || m_Locomotion.bits.m_State == ZLocomotionState::LOCOSTATE_STAND))) {
            CancelPathWhenPossible();
            flags2.bits.m_bStopMovement = false;
        }
    }
    if (flags.bits.m_bCancelPathWhenPossible && m_Path.GetSize() > 0)
        RemovePath(PATH_CANCELED, eUNSPECIFIED, false);
    if (m_Path.GetSize() > 0) {
        float fTotalRemaining = m_pkBoid->TotalRemaining();
        if (m_fPathNotify < 0.0f) {
            if (fTotalRemaining < -m_fPathNotify)
                OnPathNotify();
        }
        if (!flags.bits.m_bPathRequest && fTotalRemaining < 150.0f) {
            flags.bits.m_bPathRequest = true;
            OnPathRequest(1);
        }
        if (fTotalRemaining <= 0.5f) {
            RemovePath(PATH_FINISHED, eNONE, false);
            m_pkBoid->SetSpeed(0.0f);
            m_pkBoid->m_ActualSpeed = 0.0f;
        }
    }
    if (bOnScreen && (m_pkBoid->m_Displacement[0] != 0.0f || m_pkBoid->m_Displacement[1] != 0.0f)) {
        GetActorWorldPosition(p);
        p[0] += m_pkBoid->m_Displacement[0];
        p[2] += m_pkBoid->m_Displacement[1];
        SetActorWorldPosition(p);
    }
    if (!m_Locomotion.bits.m_InControlThisFrame)
        ResetLocomotionSystem();
    return 0.0f;
}
#endif

// 0x001a22dc: ZActor::FadeOutLookAt (52 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::FadeOutLookAt(float fDeltaTime) {
    if (m_Model && m_Model->m_Targets[Animation::eLookAt].m_Weight != 0.0f)
        m_Model->m_Targets[Animation::eLookAt].m_Weight = ZMAX(m_Model->m_Targets[Animation::eLookAt].m_Weight - fDeltaTime, 0.0f);
}
#endif

// 0x001a2310: ZActor::FadeOutBanking (136 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::FadeOutBanking(float fDeltaTime) {
    if (m_Model) {
        if (g_BankingEnabled) {
            float delta = fDeltaTime * 30.0f;
            PullToValue(m_Model->m_Banking[0], 0, delta);
            PullToValue(m_Model->m_Banking[1], 0, delta);
        } else {
            m_Model->m_Banking[0] = 0.0f;
            m_Model->m_Banking[1] = 0.0f;
        }
    }
}
#endif

// 0x001a2398: ZActor::CheckForProgramSwitch (408 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::CheckForProgramSwitch() {
    int32 currentAction = GetCurrentAction();
    if (currentAction != m_Action[0] && (m_Action[0] == Locomotion::eNone || Locomotion::ZStates::m_States[m_Action[0]]->Breakable(this))) {
        if (m_Path.GetSize() > 0) {
            RemovePath(PATH_CANCELED, eUNSPECIFIED, false);
        }
        m_iEndAction = -1;
        PreparePath();
        if (m_Action[0] != Locomotion::eNone) {
            Locomotion::ZStates::m_States[m_Action[0]]->ReleaseControl(this, true);
        }
        m_Action[0] = currentAction;
        if (static_cast<int8>(currentAction) != Locomotion::eNone) {
            Locomotion::ZStates::m_States[static_cast<int8>(currentAction)]->TakeControl(this, true);
        }
        m_Action[1] = Locomotion::eNone;
    } else {
        if (m_Path.GetSize() > 0) {
            m_Action[0] = m_ProgramQue[m_iQuePos].m_Program;
            m_Action[1] = m_ProgramQue[m_iQuePos + 1].m_Program;
            CheckForPathProgramSwitch();
        }
    }
    if (m_iQuePos + 1 < m_iProgramQueSize) {
        return;
    }
    if (m_Action[0] == Locomotion::eNone) {
        return;
    }
    Locomotion::ZStates::m_States[m_Action[0]]->ReleaseControl(this, true);
    m_Action[0] = Locomotion::eNone;
    m_Action[1] = Locomotion::eNone;
}
#endif

// 0x001a2530: ZActor::CheckForPathProgramSwitch (516 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::CheckForPathProgramSwitch() {
    if (m_Path.GetSize() > 0) {
        for (int i = 0; i < 2; i++) {
            bool programChanged = false;
            if (m_iQuePos + 1 < m_iProgramQueSize) {
                if (Locomotion::ZStates::m_States[m_ProgramQue[m_iQuePos].m_Program]->ReleaseControl(this, false)) {
                    if (m_Path.GetSize() > 0) {
                        if (m_iQuePos + 1 < m_iProgramQueSize) {
                            Locomotion::ZStates::m_States[m_ProgramQue[m_iQuePos + 1].m_Program]->TakeControl(this, true);
                            programChanged = true;
                            m_iQuePos++;
                        } else {
                            return;
                        }
                    } else {
                        return;
                    }
                } else if (Locomotion::ZStates::m_States[m_ProgramQue[m_iQuePos + 1].m_Program]->TakeControl(this, false)) {
                    if (m_Path.GetSize() <= 0) {
                        Locomotion::ZStates::m_States[m_ProgramQue[m_iQuePos + 1].m_Program]->ReleaseControl(this, true);
                        return;
                    }
                    programChanged = true;
                    Locomotion::ZStates::m_States[m_ProgramQue[m_iQuePos].m_Program]->ReleaseControl(this, true);
                    m_iQuePos++;
                }
            }
            if (m_Path.GetSize() > 0) {
                if (m_iQuePos + 1 < m_iProgramQueSize) {
                    m_Action[0] = m_ProgramQue[m_iQuePos].m_Program;
                    m_Action[1] = m_ProgramQue[m_iQuePos + 1].m_Program;
                } else {
                    m_Action[0] = m_ProgramQue[m_iQuePos].m_Program;
                    m_Action[1] = Locomotion::eNone;
                }
            } else {
                m_Action[0] = Locomotion::eNone;
                m_Action[1] = Locomotion::eNone;
                return;
            }
            if (!programChanged) {
                return;
            }
        }
    }
}
#endif

// 0x001a2734: ZActor::RemovePath (164 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::RemovePath(uint8 lPathDoneFlag, PATH_CANCEL_REASONS ePathCancelReason, bool) {
    m_lPathDoneFlag = lPathDoneFlag;
    m_ePathCancelReason = ePathCancelReason;
    m_iEndAction = -1;
    if (m_Path.GetSize() > 0) {
        g_pEngineData->m_pPathfinder4Data->FreePath(&m_Path);
        PreparePath();
        if (m_lPathDoneFlag != PATH_FINISHED) {
            flags.bits.m_bUseEndDir = false;
        }
        SendPathDone(GetActorState() != ACTORSTATE_DEAD);
    }
}
#endif

// 0x001a27d8: ZActor::CancelPathWhenPossible (20 bytes)
void ZActor::CancelPathWhenPossible() {
    flags.bits.m_bCancelPathWhenPossible = true;
}

// 0x001a27ec: ZActor::UpdateFacing (36 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::UpdateFacing() {
    if (m_Path.GetSize() <= 0) {
        ZIKLNKOBJ::UpdateFacing();
    }
}
#endif

// 0x001a2810: ZActor::SendPathDone (164 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SendPathDone(bool) {
    if (m_lPathDoneFlag) {
        switch (m_lPathDoneFlag) {
        case PATH_FINISHED:
            if (m_Path.GetSize() <= 0) {
                OnPathFinished(0);
            }
            break;
        case PATH_CANCELED:
            OnPathCanceled(static_cast<PATH_CANCEL_REASONS>(m_ePathCancelReason));
            break;
        case PATH_ERROR:
            OnPathError(NO_PATH);
            break;
        default:
            ZDebugBreak();
            OnPathError(NO_PATH);
            break;
        }
        m_lPathDoneFlag = PATH_RESERVED;
        m_ePathCancelReason = eNONE;
    }
}
#endif

// 0x001a28b4: ZActor::OnPathRequest (48 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnPathRequest(uint32 lReason) {
    SendCommand(m_msgPathRequest, reinterpret_cast<void *>(lReason), 0);
}
#endif

// 0x001a28e4: ZActor::OnPathFinished (172 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnPathFinished(uint32 lReason) {
    if (!flags.bits.m_bPathDoneMsgSent) {
        if (m_fPathNotify < 0.0f) {
            OnPathNotify();
        }
        SendCommand(m_msgPathFinished, reinterpret_cast<void *>(lReason), 0);
        m_fPathNotify = 0.0f;
        flags.bits.m_bPathNotifySyncToCycle = false;
    }
    flags.bits.m_bPathDoneMsgSent = true;
}
#endif

// 0x001a2990: ZActor::OnPathCanceled (112 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnPathCanceled(PATH_CANCEL_REASONS lReason) {
    if (!flags.bits.m_bPathDoneMsgSent) {
        SendCommand(m_msgPathCanceled, reinterpret_cast<void *>(lReason), 0);
        m_fPathNotify = 0.0f;
        flags.bits.m_bPathNotifySyncToCycle = false;
    }
    flags.bits.m_bPathDoneMsgSent = true;
}
#endif

// 0x001a2a00: ZActor::OnPathNotify (116 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnPathNotify() {
    if (!flags.bits.m_bPathNotifyMsgSent) {
        SendCommand(static_cast<ZMSG>(m_msgPathNotify), 0, 0);
        m_fPathNotify = 0.0f;
        flags.bits.m_bPathNotifySyncToCycle = false;
    }
    flags.bits.m_bPathNotifyMsgSent = true;
}
#endif

// 0x001a2a74: ZActor::OnNewPath (8 bytes)
void ZActor::OnNewPath() {}

// 0x001a2a7c: ZActor::OnPathCanceledLockedDoor (112 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnPathCanceledLockedDoor(uint32 lReason) {
    if (!flags.bits.m_bPathDoneMsgSent) {
        SendCommand(m_msgPathCanceledLockedDoor, reinterpret_cast<void *>(lReason), 0);
        m_fPathNotify = 0.0f;
        flags.bits.m_bPathNotifySyncToCycle = false;
    }
    flags.bits.m_bPathDoneMsgSent = true;
}
#endif

// 0x001a2aec: ZActor::OnPathError (112 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnPathError(PATH_ERRORS lReason) {
    if (!flags.bits.m_bPathDoneMsgSent) {
        SendCommand(m_msgPathError, reinterpret_cast<void *>(lReason), 0);
        m_fPathNotify = 0.0f;
        flags.bits.m_bPathNotifySyncToCycle = false;
    }
    flags.bits.m_bPathDoneMsgSent = true;
}
#endif

// 0x001a2b5c: ZActor::GetAnimOffset (64 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
uint32 ZActor::GetAnimOffset(const char *pszAnimName) {
    Animation::Header *pAnimHeader = GetAnim(pszAnimName);
    if (!pAnimHeader) {
        return 0;
    }
    return reinterpret_cast<const char *>(pAnimHeader) - reinterpret_cast<const char *>(g_pEngineData->m_pPackedAnims);
}
#endif

// 0x001a2b9c: ZActor::GetAnimOffset (32 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
uint32 ZActor::GetAnimOffset(Animation::Header *pAnimHeader) {
    if (!pAnimHeader) {
        return 0;
    }
    return reinterpret_cast<char *>(pAnimHeader) - reinterpret_cast<char *>(g_pEngineData->m_pPackedAnims);
}
#endif

// 0x001a2bbc: ZActor::GetAnimHeader (32 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
Animation::Header *ZActor::GetAnimHeader(uint32 lAnimOffset) {
    if (!lAnimOffset) {
        return 0;
    }
    return reinterpret_cast<Animation::Header *>(reinterpret_cast<char *>(g_pEngineData->m_pPackedAnims) + lAnimOffset);
}
#endif

// 0x001a2bdc: ZActor::GetMoveFromPos (52 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::GetMoveFromPos(float *vPos) const {
    vreset(vPos);
    GetActorWorldPosition(vPos);
}
#endif

// 0x001a2c10: ZActor::ClearReservation (52 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::ClearReservation() {
    g_pEngineData->m_pPathfinder4Data->RemoveNode(&m_Reservation);
}
#endif

// 0x001a2c44: ZActor::MoveToPosition (1356 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
int ZActor::MoveToPosition(const float *vTo, const float *vEndDir) {
    static uint32 frameNumber = g_pSysInterface->m_lFrameCount;
    static int64 cyclesUsed = 0;
    long cyclesStart = ReadCycleCount();
    if (g_pSysInterface->m_lFrameCount != frameNumber) {
        frameNumber = g_pSysInterface->m_lFrameCount;
        cyclesUsed = 0;
    }
    if (cyclesUsed > 200000) {
        return 0;
    }
    flags.bits.m_bPathNotifyMsgSent = false;
    flags.bits.m_bPathDoneMsgSent = false;
    flags.bits.m_bCancelPathWhenPossible = false;
    flags2.bits.m_bStopMovement = false;
    if (m_Action[0] != Locomotion::eNone && !Locomotion::ZStates::m_States[m_Action[0]]->Interruptable(this)) {
        OnPathError(NO_PATH);
        cyclesUsed += ReadCycleCount() - cyclesStart;
        return 2;
    }
    flags.bits.m_bPathDone = false;
    flags.bits.m_bPositionLock = false;
    V3 vFrom;
    GetMoveFromPos(vFrom);
    v3copy(m_vEndPos, vTo);
    SetEndDir(vEndDir);
    PF4::ZLocation kDest;
    V3 groundEnd;
    v3copy(groundEnd, vTo);
    if (!g_pEngineData->m_pPathfinder4Data->MapValidLocation(groundEnd, kDest)) {
        g_pEngineData->m_pPathfinder4Data->MapLocation(groundEnd, kDest);
        g_pEngineData->m_pPathfinder4Data->MapInside(kDest, kDest, true);
    }
    if (kDest.Graph() == -1 || m_Entity.GetLocation().Graph() == -1) {
        OnPathError(NO_PATH);
        return 2;
    }
    PF4::ZPathRequest request;
    m_Reservation.m_Type = g_pEngineData->m_pEntityTracker->ReservedType();
    request.m_Source = &m_Entity.GetLocation();
    request.m_Dest = &kDest;
    request.m_Reservation = &m_Reservation;
    request.m_Path = &m_Path;
    request.m_ActorKeymask = m_iPathfinderDoorKeyMask;
    request.m_IgnoreReservation = flags.bits.m_bIgnoreReservations;
    request.m_StoppingDistance = m_fEndDist;
    if (!g_pEngineData->m_pPathfinder4Data->FindPath(&request)) {
        OnPathError(NO_PATH);
        m_Path.Clear();
        PreparePath();
    } else if (!m_Path.GetBuffer()) {
        m_Path.Clear();
        PreparePath();
        return 0;
    } else {
        if (m_pkBoid->IsMovementPausing()) {
            m_pkBoid->UnpauseMovement();
        }
        m_fPathNotify = m_fPathNotifyNext;
        m_fPathNotifyNext = 0.0f;
        if (m_fPathNotify < -m_Path.GetCost()) {
            OnPathNotify();
        }
        if (m_fPathNotify > 0.0f) {
            m_fPathNotify -= m_Path.GetCost();
        }
        if (m_fEndDist != 0.0f) {
            if (flags.bits.m_bUseEndDir) {
                flags.bits.m_bUseEndDir = false;
            }
            m_fEndDist = 0.0f;
        }
        if (!flags.bits.m_bShootIntoGround) {
            flags.bits.m_bShootIntoGround = true;
        }
        flags.bits.m_bPathRequest = false;
        m_pkBoid->UnpauseMovement();
        OnNewPath();
        PathChanged();
        if (m_Action[0] != Locomotion::eNone) {
            Locomotion::ZStates::m_States[m_Action[0]]->ReleaseControl(this, true);
        }
        PreparePath();
        if (m_Path.GetSize() <= 0) {
            OnPathError(NO_PATH);
            m_Path.Clear();
            PreparePath();
            return 2;
        }
        if (flags.bits.m_bCancelPathWhenPossible) {
            OnPathError(NO_PATH);
            m_Path.Clear();
            PreparePath();
            return 2;
        }
        m_Action[0] = Locomotion::eFollowPath;
        Locomotion::ZStates::m_States[m_Action[0]]->TakeControl(this, true);
        m_iQuePos++;
    }
    cyclesUsed += ReadCycleCount() - cyclesStart;
    return 2;
}
#endif

#if !defined(OPENBLOOD_HOST_TEST)
static inline bool IsPauseDistanceSet(const ZHumanBoid *distance) {
    return distance->m_fPauseMovementAtDistance >= 0.0f;
}

// 0x001a3190: ZActor::StopMovementAtDistance (60 bytes)
void ZActor::StopMovementAtDistance(float distance) {
    flags2.bits.m_bStopMovement = true;
    if (!IsPauseDistanceSet(m_pkBoid)) {
        m_pkBoid->m_fPauseMovementAtDistance = distance;
    }
}
#endif

// 0x001a31cc: ZActor::SlideToPosition (12 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SlideToPosition(const float *, const float *) {
    ZDebugBreak();
}
#endif

// 0x001a31d8: ZActor::GetCurrentUBAnim (228 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
Animation::Header *ZActor::GetCurrentUBAnim(ZItem *pRHandItem, ZItem *, bool &bRightHanded) const {
    if (m_Path.GetSize() > 0 && m_Action[0] == Locomotion::eSpecialLink)
        return 0;
    if (pRHandItem && IsGeomType<ZItemWeapon>(pRHandItem) && !m_AimTarget.IsEnabled()) {
        bRightHanded = false;
        switch (static_cast<ZItemWeapon *>(pRHandItem)->GetWeaponTemplate()->GetWeaponType()) {
        case WT_SUBMACHINEGUN:
        case WT_RIFLE:
        case WT_PUMPGUN:
        case WT_SHOTGUN:
            return m_pAnimUBHoldRifle;
        default:
            break;
        }
    }
    return 0;
}
#endif

// 0x001a32bc: ZActor::SetHoldWeaponUBAnim (8 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetHoldWeaponUBAnim(Animation::Header *pAnimHeader) {
    m_pAnimUBHoldRifle = pAnimHeader;
}
#endif

// 0x001a32c4: ZActor::LookAt (8 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::LookAt(REF rGeom) { m_rHeadTarget = rGeom; }
#endif

// 0x001a32cc: ZActor::Die (36 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::Die() {
    SetActorState(ACTORSTATE_DEAD);
}
#endif

// 0x001a32f0: ZActor::Resurrect (36 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::Resurrect() {
    SetActorState(ACTORSTATE_AWAKE);
}
#endif

// 0x001a3314: ZActor::Knockout (68 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::Knockout() {
    if (GetActorState() != ACTORSTATE_UNCONSCIOUS) {
        SetActorState(ACTORSTATE_UNCONSCIOUS);
    }
}
#endif

// 0x001a3358: ZActor::Revive (68 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::Revive() {
    if (!IsDead()) {
        Resurrect();
    }
}
#endif

// 0x001a339c: ZActor::DieByForce (36 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::DieByForce(const float *vHitPos, const float *vHitDir, float fForce, REF rKiller) {
    Die();
}
#endif

// 0x001a33c0: ZActor::OnSound (188 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::OnSound(REFTAB *pTab) {
    if (!pTab)
        return;
    RefRun RRun;
    pTab->RunInitNxtRef(&RRun);
    REF *pCurrent = pTab->RunNxtRefPtr(&RRun);
    while (pCurrent) {
        CEVENTINFO *pInfo = reinterpret_cast<CEVENTINFO *>(pCurrent);
        eAudioEvent levent = static_cast<eAudioEvent>(pInfo->m_dwEvent);
        REF rowner = pInfo->m_rOwner;
        REF remitter = pInfo->m_rEmitter;
        v3 vposition = *reinterpret_cast<v3 *>(pInfo->m_pPos);
        SendAudioEvent(this, levent, rowner, remitter, vposition);
        pCurrent = pTab->RunNxtRefPtr(&RRun);
    }
}
#endif

// 0x001a347c: ZActor::UpdateFootDust (92 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::UpdateFootDust(const float *, float fMoveLen) {
    if (g_pGameData->m_bDisableDust) {
        return;
    }
    if (m_Action[0] == Locomotion::eSpecialLink) {
        float fLength = m_fRunDustDist + ZMIN(fMoveLen, 50.0f);
        m_fRunDustDist = fLength;
        if (fLength > 150.0f) {
            m_fRunDustDist = fLength - 150.0f;
        }
    }
}
#endif

// 0x001a34d8: ZActor::SetMoveSet (3796 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
enum ELocomotionMetaValue {
    eLocomotionMetaBlendIn = 2000,
    eLocomotionMetaBlendOut = 2001,
    eLocomotionMetaQuickStart = 2002
};

static inline void v2Rotate90(float *v) {
    float temp = v[0];
    v[0] = -v[1];
    v[1] = temp;
}

void ZActor::SetMoveSet(int iSetNr, int iPreferredState, bool bKeepVariations) {
    Locomotion::ZSet *pMoveset = Locomotion::ZMoveSets::m_pSets[iSetNr];
    bool changingMoveSet = m_Locomotion.m_MoveSetNr != iSetNr;
    if (iPreferredState < 0 || iPreferredState >= pMoveset->m_iEntries || (!changingMoveSet && m_MoveSetBindings.m_Speed[iPreferredState] < 0.0f)) {
        iPreferredState = pMoveset->m_DefaultState;
    }
    if (!changingMoveSet && m_MoveSetBindings.m_Speed[iPreferredState] == 0.0f) {
        GetAnimHeaderFromVariation(pMoveset->m_Entries[iPreferredState].m_AnimHandle,
            m_MoveSetBindings.m_VariationMask,
            m_MoveSetBindings.m_VariationSeed);
        iPreferredState = pMoveset->m_DefaultState;
    }
    m_Locomotion.m_PreferredState = iPreferredState;
    if (changingMoveSet && !bKeepVariations) {
        m_MoveSetBindings.m_VariationSeed = g_pSysInterface->FRand(0, 0);
        m_MoveSetBindings.m_VariationMask = m_iAnimVariationFlags;
    }
    m_MoveSetBindings.m_MoveSpeed = 170.0f;
    Animation::Header *preferredAnim = GetAnimHeaderFromVariation(
        pMoveset->m_Entries[iPreferredState].m_AnimHandle, m_MoveSetBindings.m_VariationMask,
        m_MoveSetBindings.m_VariationSeed);
    if (preferredAnim) {
        float t = preferredAnim->m_Frames / 25.0f;
        m_MoveSetBindings.m_MoveSpeed = t == 0.0f ? 0.0f : vlenXZ(preferredAnim->m_CycleDist) / t;
        if (m_MoveSetBindings.m_MoveSpeed < 5.0f) {
            m_MoveSetBindings.m_MoveSpeed = 5.0f;
        }
    }
    m_MoveSetBindings.m_PreferredSpeed = m_MoveSetBindings.m_MoveSpeed;
    if (!changingMoveSet && !g_MoveSetForceNewBindings) {
        int iBestTrans = GetBestFitTransition(pMoveset, iPreferredState, 0, true, false, 0.0f, 0, 0.0f);
        if (iBestTrans >= 0) {
            m_Locomotion.m_ShortestMoveStopDist = m_MoveSetBindings.m_Distance[iBestTrans];
        } else {
            m_Locomotion.m_ShortestMoveStopDist = 0.0f;
        }
        return;
    }

    m_MoveSetBindings.m_MaxSpeed = 0.0f;
    m_pkBoid->SetMaxSpeed(m_MoveSetBindings.m_MoveSpeed * m_fMoveSpeedMultiplier);
    m_Locomotion.m_MoveSetNr = iSetNr;
    m_Locomotion.m_LocomotionSetEntry = -1;
    m_Locomotion.m_LocomotionSetTransition = -1;
    m_Locomotion.m_ShortestMoveStopDist = 0.0f;
    int iTrans;
    int iState;
    Animation::Header *entryAnim[10];
    for (iState = 0; iState < pMoveset->m_iEntries; iState++) {
        m_MoveSetBindings.m_Speed[iState] = -1.0f;
        m_MoveSetBindings.m_PhaseShift[iState] = 0.0f;
        entryAnim[iState] = 0;
        if (pMoveset->m_Entries[iState].m_AnimHandle.IsValid()) {
            Animation::Header *anim = GetAnimHeaderFromVariation(
                pMoveset->m_Entries[iState].m_AnimHandle, m_MoveSetBindings.m_VariationMask,
                m_MoveSetBindings.m_VariationSeed);
            if (anim) {
                entryAnim[iState] = anim;
                int32 frameCount = anim->m_Frames;
                float t = frameCount / 25.0f;
                float animSpeed = t == 0.0f ? 0.0f : vlenXZ(anim->m_CycleDist) / t;
                m_MoveSetBindings.m_Speed[iState] = animSpeed;
                if (m_MoveSetBindings.m_MaxSpeed < animSpeed) {
                    m_MoveSetBindings.m_MaxSpeed = animSpeed;
                }
                Animation::ZMetaKey *startKey = 0;
                int metaKeyCount = Animation::manager->GetMetaKeyDataLength(anim->m_MetaDataOffset);
                if (metaKeyCount > 0) {
                    Animation::ZMetaKey *keyArray = Animation::manager->GetMetaKeyData(anim->m_MetaDataOffset);
                    for (int keyIndex = 0; keyIndex < metaKeyCount; keyIndex++) {
                        if (keyArray[keyIndex].lValue == eLocomotionMetaBlendOut) {
                            startKey = startKey ? startKey : &keyArray[keyIndex];
                        }
                    }
                }
                if (startKey) {
                    m_MoveSetBindings.m_PhaseShift[iState] = static_cast<float>(startKey->lFrame) / (frameCount - 1);
                }
            }
        }
    }
    m_MoveSetBindings.m_LongestStoppingDistance = 0.0f;

    for (iTrans = 0; iTrans < pMoveset->m_iTransitions; iTrans++) {
        Locomotion::ZTransition &transition = pMoveset->m_Transitions[iTrans];
        SubInfo subInfo[1];
        m_MoveSetBindings.m_Distance[iTrans] = 0.0f;
        Animation::Manager *manager = g_pEngineData->m_AnimationManager;
        bool invalidTransition = false;
        for (int i = 0; i < transition.m_SubCount; i++) {
            subInfo[i].anim = GetAnimHeaderFromVariation(transition.m_Sub[i]->m_AnimHandle,
                m_MoveSetBindings.m_VariationMask,
                m_MoveSetBindings.m_VariationSeed);
            if (!subInfo[i].anim) {
                invalidTransition = true;
                break;
            }
            subInfo[i].header = subInfo[i].anim;
            subInfo[i].frameCount = subInfo[i].anim->m_Frames;
            subInfo[i].fromFrame = (subInfo[i].frameCount - 1.0f) * transition.m_Sub[i]->m_StartFramePct;
            subInfo[i].toFrame = (subInfo[i].frameCount - 1.0f) * transition.m_Sub[i]->m_EndFramePct;
            subInfo[i].header->GetGround(manager, subInfo[i].fromFrame, subInfo[i].q1, subInfo[i].p1,
                transition.m_Sub[i]->m_Mirrored);
            subInfo[i].header->GetGround(manager, subInfo[i].toFrame, subInfo[i].q2, subInfo[i].p2,
                transition.m_Sub[i]->m_Mirrored);
        }
        if (invalidTransition) {
            continue;
        }
        int s1 = pMoveset->m_Transitions[iTrans].m_Transition[0];
        int s2 = pMoveset->m_Transitions[iTrans].m_Transition[1];
        V3 displacement;
        vreset(displacement);
        for (int i = 0; i < transition.m_SubCount; i++) {
            vadd(displacement, subInfo[i].p2);
            vsub(displacement, subInfo[i].p1);
        }
        float animDistance = vlen(displacement);
        m_MoveSetBindings.m_Distance[iTrans] = animDistance;
        if (s2 == 0) {
            if (m_MoveSetBindings.m_LongestStoppingDistance < animDistance) {
                m_MoveSetBindings.m_LongestStoppingDistance = animDistance;
            }
            if (s1 == iPreferredState) {
                if (m_Locomotion.m_ShortestMoveStopDist <= 0.0f || animDistance < m_Locomotion.m_ShortestMoveStopDist) {
                    m_Locomotion.m_ShortestMoveStopDist = animDistance;
                }
            }
        }
        float angle = 0.0f;
        for (int i = 0; i < transition.m_SubCount; i++) {
            M33 m1;
            M33 m2;
            M33 mmid;
            V3 v1;
            V3 vmid;
            V3 v2;
            V3 n1;
            V3 n2;
            Q4 qmid;
            V3 pmid;
            float midframe = subInfo[i].fromFrame + 2.0f < subInfo[i].toFrame ? subInfo[i].fromFrame + 2.0f : subInfo[i].toFrame;
            subInfo[i].header->GetGround(manager, midframe, qmid, pmid, transition.m_Sub[i]->m_Mirrored);
            quattomat(m1, subInfo[i].q1);
            quattomat(m2, subInfo[i].q2);
            quattomat(mmid, qmid);
            vneg(v1, m1);
            vneg(v2, m2);
            vneg(vmid, mmid);
            vcross(n1, v1, vmid);
            vcross(n2, vmid, v2);
            float dv = vangle(v1, vmid);
            dv += vangle(vmid, v2);
            if (n1[1] < 0.0f) {
                dv = -dv;
            }
            angle += dv;
        }
        V2 vres = { fast_cos(angle), -fast_sin(angle) };
        v2Rotate90(vres);
        v2copy(m_MoveSetBindings.m_TransitionEndDirection[iTrans], vres);
        m_MoveSetBindings.m_TransitionRotation[iTrans] = angle;
        m_MoveSetBindings.m_BlendInFromPhase[iTrans] = transition.m_BlendInFromPhase;
        m_MoveSetBindings.m_BlendOutToPhase[iTrans] = transition.m_BlendOutToPhase;
        m_MoveSetBindings.m_QuickStartFramePct[iTrans] = transition.m_QuickStartFramePct;
        m_MoveSetBindings.m_EndFramePct[iTrans] = transition.m_Sub[transition.m_SubCount - 1]->m_EndFramePct;

        Animation::ZMetaKey *blendInKey = 0;
        bool blendInMirrored = false;
        Animation::ZMetaKey *blendOutKey = 0;
        bool blendOutMirrored = false;
        SubInfo *blendOutSubInfo = 0;
        Animation::ZMetaKey *quickStartKey = 0;
        SubInfo *quickStartSubInfo = 0;
        for (int iSub = 0; iSub < transition.m_SubCount; iSub++) {
            if (iSub == 0 || iSub == transition.m_SubCount - 1) {
                Locomotion::ZSubTransition &sub = *transition.m_Sub[iSub];
                SubInfo &currentSubInfo = subInfo[iSub];
                Animation::Header *header = currentSubInfo.anim;
                int metaKeyCount = Animation::manager->GetMetaKeyDataLength(header->m_MetaDataOffset);
                if (metaKeyCount > 0) {
                    Animation::ZMetaKey *keyArray = Animation::manager->GetMetaKeyData(header->m_MetaDataOffset);
                    for (int keyIndex = 0; keyIndex < metaKeyCount; keyIndex++) {
                        Animation::ZMetaKey &key = keyArray[keyIndex];
                        if (key.lValue == eLocomotionMetaBlendIn || key.lValue == eLocomotionMetaBlendOut) {
                            if (!blendInKey && key.lFrame == 0 && iSub == 0) {
                                blendInKey = &key;
                                blendInMirrored = sub.m_Mirrored;
                            } else if (!blendOutKey && key.lFrame != 0 && iSub == transition.m_SubCount - 1) {
                                blendOutKey = &key;
                                blendOutMirrored = sub.m_Mirrored;
                                blendOutSubInfo = &currentSubInfo;
                            }
                        }
                        if (key.lValue == eLocomotionMetaQuickStart) {
                            if (!quickStartKey && iSub == 0) {
                                quickStartKey = &key;
                                quickStartSubInfo = &currentSubInfo;
                            }
                        }
                    }
                }
            }
        }

        if (s1 == 0) {
            Animation::ZMetaKey defaultBlendOutKey;
            if (!blendOutKey) {
                blendOutSubInfo = &subInfo[transition.m_SubCount - 1];
                defaultBlendOutKey.lFrame = blendOutSubInfo->anim->m_Frames - 1;
                defaultBlendOutKey.lValue = eLocomotionMetaBlendOut;
                defaultBlendOutKey.length = 0;
                defaultBlendOutKey.lStringOffset = 0;
                blendOutKey = &defaultBlendOutKey;
                blendOutMirrored = false;
            }
            if (blendOutSubInfo) {
                Animation::Header *toAnim = entryAnim[transition.m_Transition[1]];
                if (toAnim) {
                    float blendFrames = toAnim->m_BlendFrames;
                    if (blendOutKey->lFrame < blendFrames) {
                        blendFrames = blendOutKey->lFrame;
                    }
                    float phaseAdjust = blendFrames / toAnim->m_Frames;
                    float endFramePct = (blendOutKey->lFrame - blendFrames) / (blendOutSubInfo->frameCount - 1.0f);
                    if ((!blendInMirrored && blendOutKey->lValue == eLocomotionMetaBlendOut) || (blendOutMirrored && blendOutKey->lValue == eLocomotionMetaBlendIn)) {
                        m_MoveSetBindings.m_BlendOutToPhase[iTrans] = -phaseAdjust;
                        if (m_MoveSetBindings.m_BlendOutToPhase[iTrans] < 0.0f) {
                            m_MoveSetBindings.m_BlendOutToPhase[iTrans] += 1.0f;
                        }
                        m_MoveSetBindings.m_EndFramePct[iTrans] = endFramePct;
                    } else if ((!blendInMirrored && blendOutKey->lValue == eLocomotionMetaBlendIn) || (blendOutMirrored && blendOutKey->lValue == eLocomotionMetaBlendOut)) {
                        m_MoveSetBindings.m_BlendOutToPhase[iTrans] = 0.5f - phaseAdjust;
                        if (m_MoveSetBindings.m_BlendOutToPhase[iTrans] < 0.0f) {
                            m_MoveSetBindings.m_BlendOutToPhase[iTrans] += 1.0f;
                        }
                        m_MoveSetBindings.m_EndFramePct[iTrans] = endFramePct;
                    }
                }
            }
            if (quickStartKey && quickStartSubInfo) {
                m_MoveSetBindings.m_QuickStartFramePct[iTrans] =
                    static_cast<float>(quickStartKey->lFrame) / (quickStartSubInfo->frameCount - 1.0f);
            }
        } else if (s2 == 0) {
            if (blendInKey) {
                if ((!blendInMirrored && blendInKey->lValue == eLocomotionMetaBlendOut) || (blendInMirrored && blendInKey->lValue == eLocomotionMetaBlendIn)) {
                    m_MoveSetBindings.m_BlendInFromPhase[iTrans] = 0.0f;
                } else if ((!blendInMirrored && blendInKey->lValue == eLocomotionMetaBlendIn) || (blendInMirrored && blendInKey->lValue == eLocomotionMetaBlendOut)) {
                    m_MoveSetBindings.m_BlendInFromPhase[iTrans] = 0.5f;
                }
            }
        } else {
            m_MoveSetBindings.m_BlendInFromPhase[iTrans] = 0.0f;
            if (blendOutKey && blendOutSubInfo) {
                Animation::Header *toAnim = entryAnim[transition.m_Transition[1]];
                if (toAnim) {
                    float blendFrames = toAnim->m_BlendFrames * 0.5f;
                    if (blendOutKey->lFrame < blendFrames) {
                        blendFrames = blendOutKey->lFrame;
                    }
                    float phaseAdjust = blendFrames / toAnim->m_Frames;
                    float endFramePct = (blendOutKey->lFrame - blendFrames) / (blendOutSubInfo->frameCount - 1.0f);
                    if ((!blendInMirrored && blendOutKey->lValue == eLocomotionMetaBlendOut) || (blendOutMirrored && blendOutKey->lValue == eLocomotionMetaBlendIn)) {
                        m_MoveSetBindings.m_BlendOutToPhase[iTrans] = -phaseAdjust;
                        if (m_MoveSetBindings.m_BlendOutToPhase[iTrans] < 0.0f) {
                            m_MoveSetBindings.m_BlendOutToPhase[iTrans] += 1.0f;
                        }
                        m_MoveSetBindings.m_EndFramePct[iTrans] = endFramePct;
                    } else if ((!blendInMirrored && blendOutKey->lValue == eLocomotionMetaBlendIn) || (blendOutMirrored && blendOutKey->lValue == eLocomotionMetaBlendOut)) {
                        m_MoveSetBindings.m_BlendOutToPhase[iTrans] = 0.5f - phaseAdjust;
                        if (m_MoveSetBindings.m_BlendOutToPhase[iTrans] < 0.0f) {
                            m_MoveSetBindings.m_BlendOutToPhase[iTrans] += 1.0f;
                        }
                        m_MoveSetBindings.m_EndFramePct[iTrans] = endFramePct;
                    }
                }
            }
        }
    }
    if (m_MoveSetBindings.m_LongestStoppingDistance < 30.0f) {
        m_MoveSetBindings.m_LongestStoppingDistance = 30.0f;
    }
    RestartLocomotionSystem();
}
#endif

// 0x001a43ac: ZActor::ResetCurrentAnimation (156 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::ResetCurrentAnimation() {
    StopAllAnims(true);
    m_Locomotion.m_LocomotionSetEntry = -1;
    m_Locomotion.m_LocomotionSetTransition = -1;
    m_Locomotion.m_CurrentAnim = 0;
    m_Locomotion.m_ActiveAnim = 0;
    m_Locomotion.m_CurrentTransition = 0;
    m_Locomotion.m_CurrentTransitionSub = 0;
    m_Locomotion.m_LastFramePrc = -1.0f;
    m_Locomotion.m_ExpectedMoveStopDist = -1.0f;
    m_Locomotion.m_MoveCycleCorrectionSpeed = 0.0f;
    m_Locomotion.bits.m_CurrentAnimMirrored = false;
    m_Locomotion.bits.m_UseGroundAnimFully = true;
    m_Locomotion.bits.m_AbortTransitionOnDistanceGrow = false;
    m_Locomotion.bits.m_PerformQuickStart = false;
    m_Locomotion.bits.m_CycleCorrectionAllowPct0 = true;
    m_Locomotion.bits.m_CycleCorrectionAllowPct50 = true;
    m_fCurrentBaseMoveFramePrc = 0.0f;
}
#endif

// 0x001a4448: ZActor::SetCurrentAnimation (52 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetCurrentAnimation(ZAnimVariationHandle animHandle, int32 variationMask, float variationSeed) {
    m_Locomotion.m_CurrentAnim = GetAnimHeaderFromVariation(animHandle, variationMask, variationSeed);
    if (m_Locomotion.m_CurrentAnim) {
        m_Locomotion.m_BlendFrames = m_Locomotion.m_CurrentAnim->m_BlendFrames;
    }
}
#endif

// 0x001a447c: ZActor::SetCurrentAnimation (32 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::SetCurrentAnimation(ZAnimVariationHandle animHandle) {
    SetCurrentAnimation(animHandle, m_MoveSetBindings.m_VariationMask, m_MoveSetBindings.m_VariationSeed);
}
#endif

// 0x001a449c: ZActor::GetPreferredSpeed (208 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
float ZActor::GetPreferredSpeed(LocomotionInfo *info, int flags) {
    if (flags == 0) {
        return m_MoveSetBindings.m_MoveSpeed;
    }
    if (info->locomotionSet) {
        for (int i = 0; i < info->locomotionSet->m_iEntries; i++) {
            Locomotion::ZEntry &entry = info->locomotionSet->m_Entries[i];
            if (!entry.m_AnimHandle.IsValid()) {
                continue;
            }
            if (entry.m_Flags != flags) {
                continue;
            }
            if (i != m_Locomotion.m_PreferredState && entry.m_CompanionEntryTo != m_Locomotion.m_PreferredState) {
                continue;
            }
            float fSpeed = m_MoveSetBindings.m_Speed[i];
            if (!(fSpeed > 0.0f)) {
                GetAnimHeaderFromVariation(entry.m_AnimHandle, m_MoveSetBindings.m_VariationMask, m_MoveSetBindings.m_VariationSeed);
                fSpeed = m_MoveSetBindings.m_PreferredSpeed;
            }
            return fSpeed;
        }
    }
    return m_MoveSetBindings.m_PreferredSpeed;
}
#endif

// 0x001a456c: ZActor::GetBestFitAnimation (224 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
int8 ZActor::GetBestFitAnimation(Locomotion::ZSet *locomotionSet, float desiredSpeed, int flags) {
    int bestFitAnimationIndex = -1;
    float bestEval = -99999992.0f;
    for (int i = 0; i < locomotionSet->m_iEntries; i++) {
        Locomotion::ZEntry &entry = locomotionSet->m_Entries[i];
        float animSpeed = m_MoveSetBindings.m_Speed[i];
        if (animSpeed >= 0.0f && entry.m_AnimHandle.IsValid() && entry.m_Flags == flags) {
            float eval = 0.0f;
            float speedEval = ZAbs(animSpeed - desiredSpeed) * -1.0f;
            if ((animSpeed <= 1.0f && desiredSpeed != 0.0f) || (animSpeed > 1.0f && desiredSpeed == 0.0f))
                speedEval -= 10000.0f;
            eval += speedEval;
            if (bestEval < eval) {
                bestEval = eval;
                bestFitAnimationIndex = i;
            }
        }
    }
    return bestFitAnimationIndex;
}
#endif

// 0x001a464c: ZActor::GetBestFitTransition (612 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
int8 ZActor::GetBestFitTransition(Locomotion::ZSet *locomotionSet, char oldEntry, char newEntry, bool allowMultipleSubs, bool allowUseGroundFully, float phase, const float *newDirection, float desiredTransitionDist) {
    V2 desiredEndDirection;
    if (!newDirection) {
        newDirection = v2Forward;
    }
    v2copy(desiredEndDirection, newDirection);
    if (oldEntry < 0 || newEntry < 0) {
        return -1;
    }
    v2norm(desiredEndDirection);
    int bestFitTransitionIndex = -1;
    float bestEval = -9999999.0f;
    for (int i = 0; i < locomotionSet->m_iTransitions; i++) {
        Locomotion::ZTransition &transition = locomotionSet->m_Transitions[i];
        if (transition.m_Transition[0] != oldEntry) {
            continue;
        }
        if (transition.m_Transition[1] != newEntry) {
            continue;
        }
        if (transition.m_SubCount <= 0) {
            continue;
        }
        if (!allowMultipleSubs && transition.m_SubCount != 1) {
            continue;
        }
        if (!allowUseGroundFully && transition.m_UseGroundAnimFully) {
            continue;
        }
        float pctDiff = phase - m_MoveSetBindings.m_BlendInFromPhase[i];
        if (pctDiff > 0.5f) {
            pctDiff -= 1.0f;
        } else if (pctDiff < -0.5f) {
            pctDiff += 1.0f;
        }
        float eval = ZAbs(pctDiff) * -1000.0f;
        float desiredAngle = v2AngleDifference(v2Forward, desiredEndDirection);
        float dirEval = ZAbs(desiredAngle - m_MoveSetBindings.m_TransitionRotation[i]) * -3.0f;
        eval += dirEval;
        float distEval = 0.0f;
        if (desiredTransitionDist >= 0.0f) {
            float dist = m_MoveSetBindings.m_Distance[i] - desiredTransitionDist;
            distEval = ZAbs(dist) * -0.001f;
        }
        eval += distEval;
        if (bestEval < eval) {
            bestEval = eval;
            bestFitTransitionIndex = i;
        }
    }
    return bestFitTransitionIndex;
}
#endif

// 0x001a48b0: turnTowardsRelative (124 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static float turnTowardsRelative(float *dir, float *wanted, float moveSetTurnSpeed, float fDeltaTime) {
    float totalAngle = v2AngleDifference(dir, wanted);
    float turnSpeed = moveSetTurnSpeed * ZAbs(totalAngle) * 0.6f;
    if (ZAbs(turnSpeed) < 2.5f) {
        turnSpeed = 2.5f;
    }
    float rotationAngle = 0;
    PullToValue(rotationAngle, totalAngle, turnSpeed * fDeltaTime);
    return rotationAngle;
}
#endif

// 0x001a492c: turnTowardsLinear (76 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static float turnTowardsLinear(float *dir, float *wanted, float moveSetTurnSpeed, float fDeltaTime) {
    float angle = v2AngleDifference(dir, wanted);
    float turned = 0;
    PullToValue(turned, angle, moveSetTurnSpeed * fDeltaTime);
    return turned;
}
#endif

// 0x001a4978: framePctToSeconds (108 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static float framePctToSeconds(Animation::Header *anim, float pct) {
    if (pct != 1.0f) {
        pct = fast_mod(pct, 1.0f);
    }
    return pct * static_cast<float>(anim->m_Frames - 1) * 0.04f;
}
#endif

// 0x001a49e4: secondsToFramePct (100 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
static float secondsToFramePct(Animation::Header *anim, float seconds) {
    float pct = seconds * 25.0f / static_cast<float>(anim->m_Frames - 1);
    if (pct != 1.0f) {
        pct = fast_mod(pct, 1.0f);
    }
    return pct;
}
#endif

// 0x001a4a48: ZActor::HandleState (3392 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::HandleState(LocomotionInfo *info) {
    info->currentSpeed = m_pkBoid->m_ActualSpeed;
    if (m_Locomotion.bits.m_State == ZLocomotionState::LOCOSTATE_STAND) {
        m_Locomotion.bits.m_LookAtEnabled = true;
        FadeOutBanking(info);
        if (m_Locomotion.m_CurrentAnim) {
            float len = vlen(m_Locomotion.m_CurrentAnim->m_CycleDist);
            if (len > 0.0f) {
                if (len > 1.0f) {
                    m_Locomotion.m_CurrentAnim = 0;
                }
            }
        }
        if (info->distanceToMotionChange > 0.0f && info->currentSpeed == 0.0f && info->distanceToMotionChange > 0.5f && (m_pkBoid->TrackerDistance() > 25.0f || info->distanceToMotionChange <= 25.0f)) {
            ResetCurrentAnimation();
            int8 oldEntry = m_Locomotion.m_LocomotionSetEntry;
            if (oldEntry == -1 || 0.0f < m_MoveSetBindings.m_Speed[oldEntry]) {
                oldEntry = 0;
            }
            int flags = 0;
            if (info->stairsMode) {
                flags = info->stairsMode > 0 ? 1 : (info->stairsMode < 0 ? 2 : 0);
            }
            int8 newEntry = GetBestFitAnimation(info->locomotionSet, info->wantedSpeed, flags);
            if (newEntry < 0) {
                newEntry = GetBestFitAnimation(info->locomotionSet, info->wantedSpeed, 0);
            }
            m_Locomotion.m_LocomotionSetEntry = newEntry;
            V2 wantedDirection;
            GetV2DirRelativeToActorDir(this, info->wantedDir, wantedDirection);
            int bestTransition = GetBestFitTransition(info->locomotionSet, oldEntry, newEntry, true,
                true, 0.0f, wantedDirection,
                info->distanceToMotionChange);
            if (bestTransition >= 0) {
                V2 &animNewDirection =
                    m_MoveSetBindings.m_TransitionEndDirection[bestTransition];
                float dirDivergence = v2dot(wantedDirection, animNewDirection);
                float requiredStopDistance = m_MoveSetBindings.m_Distance[bestTransition];
                float requiredDistance =
                    m_Locomotion.m_ShortestMoveStopDist + 20.0f + requiredStopDistance;
                if (requiredDistance < info->distanceToMotionChange) {
                    if (info->allowActiveAnims && dirDivergence >= 0.71f) {
                        ResetCurrentAnimation();
                        m_Locomotion.m_LocomotionSetTransition = bestTransition;
                        m_Locomotion.bits.m_UseGroundAnimFully =
                            info->locomotionSet->m_Transitions[bestTransition].m_UseGroundAnimFully;
                        m_Locomotion.bits.m_AbortTransitionOnDistanceGrow = false;
                        m_Locomotion.bits.m_PerformQuickStart = false;
                        GoToState(info, ZLocomotionState::LOCOSTATE_ACTIVEANIM,
                            ZLocomotionState::LOCOSTATE_MOVEFORWARD);
                        return;
                    }
                    bestTransition =
                        GetBestFitTransition(info->locomotionSet, oldEntry, newEntry, false, false,
                            0.0f, 0, -1.0f);
                    ResetCurrentAnimation();
                    m_Locomotion.m_LocomotionSetTransition = bestTransition;
                    m_Locomotion.bits.m_UseGroundAnimFully =
                        info->locomotionSet->m_Transitions[bestTransition].m_UseGroundAnimFully;
                    m_Locomotion.bits.m_AbortTransitionOnDistanceGrow = false;
                    m_Locomotion.bits.m_PerformQuickStart = true;
                    GoToState(info, ZLocomotionState::LOCOSTATE_ACTIVEANIM,
                        ZLocomotionState::LOCOSTATE_MOVEFORWARD);
                    return;
                }
            }
        }
        if (info->currentSpeed > 0.0f || (info->distanceToMotionChange > 0.5f && (m_pkBoid->TrackerDistance() > 25.0f || info->distanceToMotionChange <= 25.0f))) {
            v2copy(info->currentDir, info->wantedDir);
            ResetCurrentAnimation();
            m_Locomotion.m_LocomotionSetTransition = -1;
            GoToState(info, ZLocomotionState::LOCOSTATE_MOVEFORWARD,
                ZLocomotionState::LOCOSTATE_DISABLED);
            return;
        }
        if (m_fCurrentBaseMoveFramePrc >= 1.0f) {
            m_fCurrentBaseMoveFramePrc -= m_Locomotion.m_BlendOutAtFramePct;
            info->secondsToTransfer = framePctToSeconds(m_Locomotion.m_CurrentAnim, m_fCurrentBaseMoveFramePrc);
            ResetCurrentAnimation();
        }
        if (info->distanceToMotionChange <= 0.5f) {
            if (m_Locomotion.m_LocomotionSetEntry < 0) {
                m_Locomotion.m_LocomotionSetEntry =
                    GetBestFitAnimation(info->locomotionSet, 0.0f, 0);
            }
            if (m_Locomotion.m_CurrentAnim) {
                return;
            }
            SetCurrentAnimation(
                info->locomotionSet->m_Entries[m_Locomotion.m_LocomotionSetEntry].m_AnimHandle,
                m_iAnimVariationFlags, g_pSysInterface->FRand(0, 0));
            if (m_Locomotion.m_CurrentAnim) {
                float len = vlen(m_Locomotion.m_CurrentAnim->m_CycleDist);
                if (len > 0.0f) {
                    if (len > 1.0f) {
                        m_Locomotion.m_CurrentAnim = 0;
                        m_Locomotion.m_LocomotionSetEntry = -1;
                    }
                }
            }
        }
        return;
    }
    if (m_Locomotion.bits.m_State == ZLocomotionState::LOCOSTATE_ACTIVEANIM) {
        FadeOutBanking(info);
        if (!m_Locomotion.m_CurrentAnim && m_Locomotion.m_LocomotionSetTransition != -1) {
            Locomotion::ZTransition *transition =
                &info->locomotionSet->m_Transitions[m_Locomotion.m_LocomotionSetTransition];
            if (!m_Locomotion.m_CurrentTransition || m_Locomotion.m_CurrentTransition != transition) {
                m_Locomotion.m_CurrentTransition = transition;
                m_Locomotion.m_CurrentTransitionSub = 0;
            }
            Locomotion::ZSubTransition *sub = transition->m_Sub[m_Locomotion.m_CurrentTransitionSub];
            SetCurrentAnimation(sub->m_AnimHandle);
            int32 flags = ANIMCON_Locomotion;
            if (m_Locomotion.m_CurrentTransitionSub + 1 < transition->m_SubCount) {
                m_Locomotion.m_BlendOutAtFramePct = sub->m_EndFramePct;
                m_Locomotion.m_BlendOutToFramePct =
                    transition->m_Sub[m_Locomotion.m_CurrentTransitionSub + 1]->m_StartFramePct;
            } else {
                m_Locomotion.m_BlendOutAtFramePct =
                    m_MoveSetBindings.m_EndFramePct[m_Locomotion.m_LocomotionSetTransition];
                m_Locomotion.m_BlendOutToFramePct =
                    m_MoveSetBindings.m_BlendOutToPhase[m_Locomotion.m_LocomotionSetTransition];
            }
            float framePct = sub->m_StartFramePct;
            if (m_Locomotion.m_CurrentTransitionSub == 0 && m_Locomotion.bits.m_PerformQuickStart) {
                framePct = m_MoveSetBindings.m_QuickStartFramePct[m_Locomotion.m_LocomotionSetTransition];
            }
            if (info->secondsToTransfer > 0.0f) {
                float pctToTransfer = secondsToFramePct(m_Locomotion.m_CurrentAnim, info->secondsToTransfer);
                framePct += pctToTransfer;
                if (framePct > sub->m_EndFramePct) {
                    framePct = sub->m_EndFramePct;
                }
            }
            if (sub->m_BlendFrames >= 0.0f) {
                m_Locomotion.m_BlendFrames = sub->m_BlendFrames;
            }
            if (sub->m_Mirrored) {
                flags = ANIMCON_Mirror | ANIMCON_Locomotion;
            }
            float frameCount = static_cast<float>(m_Locomotion.m_CurrentAnim->m_Frames);
            m_Locomotion.m_ActiveAnim = ZLNKOBJ::ActivateAnimSegment(
                m_Locomotion.m_CurrentAnim, flags, framePct * (frameCount - 1.0f),
                frameCount - 1.0f, 1.0f);
            V2 forwardDir;
            V2 rightDir;
            V2 transitionDir;
            v2GetActorDirection(forwardDir, this);
            rightDir[0] = forwardDir[1];
            rightDir[1] = -forwardDir[0];
            transitionDir[0] =
                m_MoveSetBindings.m_TransitionEndDirection[m_Locomotion.m_LocomotionSetTransition][0];
            transitionDir[1] =
                m_MoveSetBindings.m_TransitionEndDirection[m_Locomotion.m_LocomotionSetTransition][1];
            v2LocalToGlobalSpace(m_Locomotion.m_ActiveAnimPostTransitionDir, rightDir, transitionDir);
            if (m_pkBoid->GetMode() != eInActive) {
                int fromState = transition->m_Transition[0];
                float speed = m_MoveSetBindings.m_Speed[fromState];
                if (speed < 0.0f) {
                    speed = 0.0f;
                }
                m_pkBoid->SetSpeed(speed);
            }
        }
        if (m_Locomotion.bits.m_NextState == ZLocomotionState::LOCOSTATE_DISABLED) {
            m_Locomotion.bits.m_NextState = ZLocomotionState::LOCOSTATE_STAND;
        }
        if (m_Locomotion.m_CurrentAnim && m_Locomotion.m_ActiveAnim && m_Locomotion.m_CurrentTransition) {
            if (m_fCurrentBaseMoveFramePrc >= m_Locomotion.m_BlendOutAtFramePct || !(m_Locomotion.m_ActiveAnim->mode & Animation::ePlayMode)) {
                if (m_Locomotion.m_CurrentTransitionSub + 1 < m_Locomotion.m_CurrentTransition->m_SubCount) {
                    m_Locomotion.m_CurrentTransitionSub++;
                    m_Locomotion.m_CurrentAnim = 0;
                    m_fCurrentBaseMoveFramePrc -= m_Locomotion.m_BlendOutAtFramePct;
                    info->secondsToTransfer = framePctToSeconds(m_Locomotion.m_CurrentAnim, m_fCurrentBaseMoveFramePrc);
                    GoToState(info, ZLocomotionState::LOCOSTATE_ACTIVEANIM,
                        m_Locomotion.bits.m_NextState);
                    return;
                }
                int8 toEntry = m_Locomotion.m_CurrentTransition->m_Transition[1];
                float speed = m_MoveSetBindings.m_Speed[toEntry];
                if (speed < 0.0f) {
                    speed = 0.0f;
                }
                m_pkBoid->SetSpeed(speed);
                info->secondsToTransfer = framePctToSeconds(
                    m_Locomotion.m_CurrentAnim,
                    m_fCurrentBaseMoveFramePrc - m_Locomotion.m_BlendOutAtFramePct);
                info->skipFramePctIncrease = true;
            } else {
                if (m_Locomotion.bits.m_UseGroundAnimFully) {
                    float dotProduct =
                        v2dot(m_Locomotion.m_ActiveAnimPostTransitionDir, info->wantedDir);
                    if (dotProduct < 0.69f) {
                        RestartLocomotionSystem();
                        info->allowActiveAnims = info->allowActiveAnimsBase;
                        GoToState(info, m_Locomotion.bits.m_State,
                            ZLocomotionState::LOCOSTATE_DISABLED);
                        return;
                    }
                }
                if (m_Locomotion.bits.m_AbortTransitionOnDistanceGrow && info->distanceToMotionChange > m_Locomotion.m_LastDistanceToMotionChange) {
                    RestartLocomotionSystem();
                    info->allowActiveAnims = info->allowActiveAnimsBase;
                    GoToState(info, m_Locomotion.bits.m_State, ZLocomotionState::LOCOSTATE_DISABLED);
                    return;
                }
                return;
            }
        }
        ResetCurrentAnimation();
        m_Locomotion.m_LocomotionSetTransition = -1;
        m_Locomotion.m_CurrentTransition = 0;
        GoToState(info, m_Locomotion.bits.m_NextState, ZLocomotionState::LOCOSTATE_DISABLED);
        return;
    }
    if (m_Locomotion.bits.m_State == ZLocomotionState::LOCOSTATE_MANUALANIM) {
        FadeOutBanking(info);
        if (!m_Locomotion.m_CurrentAnim) {
            if (m_Locomotion.m_LocomotionSetTransition != -1) {
                Locomotion::ZTransition *transition =
                    &info->locomotionSet->m_Transitions[m_Locomotion.m_LocomotionSetTransition];
                Locomotion::ZSubTransition *sub = transition->m_Sub[transition->m_SubCount - 1];
                if (sub->m_Mirrored) {
                    m_Locomotion.bits.m_CurrentAnimMirrored = true;
                }
                SetCurrentAnimation(sub->m_AnimHandle);
                m_Locomotion.m_BlendOutAtFramePct =
                    m_MoveSetBindings.m_EndFramePct[m_Locomotion.m_LocomotionSetTransition];
                m_Locomotion.m_BlendOutToFramePct =
                    m_MoveSetBindings.m_BlendOutToPhase[m_Locomotion.m_LocomotionSetTransition];
                m_fCurrentBaseMoveFramePrc =
                    m_MoveSetBindings.m_QuickStartFramePct[m_Locomotion.m_LocomotionSetTransition];
            }
            m_Locomotion.m_LocomotionSetTransition = -1;
        }
        if (m_Locomotion.bits.m_NextState == ZLocomotionState::LOCOSTATE_DISABLED) {
            m_Locomotion.bits.m_NextState = ZLocomotionState::LOCOSTATE_STAND;
        }
        if (m_Locomotion.m_CurrentAnim) {
            if (m_fCurrentBaseMoveFramePrc >= m_Locomotion.m_BlendOutAtFramePct) {
                m_fCurrentBaseMoveFramePrc -= m_Locomotion.m_BlendOutAtFramePct;
                info->secondsToTransfer = framePctToSeconds(m_Locomotion.m_CurrentAnim, m_fCurrentBaseMoveFramePrc);
            } else {
                if (m_Locomotion.bits.m_AbortTransitionOnDistanceGrow && info->distanceToMotionChange > m_Locomotion.m_LastDistanceToMotionChange) {
                    RestartLocomotionSystem();
                    info->allowActiveAnims = info->allowActiveAnimsBase;
                    GoToState(info, m_Locomotion.bits.m_State, ZLocomotionState::LOCOSTATE_DISABLED);
                    return;
                }
                return;
            }
        }
        ResetCurrentAnimation();
        GoToState(info, m_Locomotion.bits.m_NextState, ZLocomotionState::LOCOSTATE_DISABLED);
        return;
    }
    if (m_Locomotion.bits.m_State == ZLocomotionState::LOCOSTATE_MOVEFORWARD) {
        m_Locomotion.bits.m_LookAtEnabled = true;
        if (g_BankingEnabled) {
            DetermineBanking(info);
        }
        if (m_Locomotion.m_LocomotionSetTransition != -1) {
            m_Locomotion.m_LocomotionSetTransition = -1;
        }
        int entryFlags = Locomotion::ZEntry::FLAG_NONE;
        if (info->stairsMode) {
            if (info->stairsMode > 0) {
                entryFlags = Locomotion::ZEntry::FLAG_STAIRSUP;
            } else if (info->stairsMode >= 0) {
                entryFlags = Locomotion::ZEntry::FLAG_NONE;
            } else {
                entryFlags = Locomotion::ZEntry::FLAG_STAIRSDOWN;
            }
        }
        if (m_Locomotion.m_CurrentAnim) {
            if (m_MoveSetBindings.m_Speed[m_Locomotion.m_LocomotionSetEntry] <= 1.0f) {
                m_Locomotion.m_CurrentAnim = 0;
            }
        }
        if (m_Locomotion.m_LocomotionSetEntry < 0) {
            m_Locomotion.m_LocomotionSetEntry =
                GetBestFitAnimation(info->locomotionSet, info->wantedSpeed, entryFlags);
            if (m_Locomotion.m_LocomotionSetEntry < 0) {
                m_Locomotion.m_LocomotionSetEntry =
                    GetBestFitAnimation(info->locomotionSet, info->wantedSpeed, Locomotion::ZEntry::FLAG_NONE);
            }
            if (m_MoveSetBindings.m_Speed[m_Locomotion.m_LocomotionSetEntry] <= 1.0f) {
                if (info->locomotionSet->m_iEntries >= 3) {
                    m_Locomotion.m_LocomotionSetEntry = 1;
                } else {
                    m_Locomotion.m_LocomotionSetEntry = -1;
                }
            }
        }
        if (info->currentSpeed <= 0.0f && info->distanceToMotionChange == 0.0f) {
            if (m_Locomotion.m_CurrentAnim) {
                StopAnimSound(m_Locomotion.m_CurrentAnim->IsFullBody(), 0, false);
            }
            ResetCurrentAnimation();
            GoToState(info, ZLocomotionState::LOCOSTATE_STAND, ZLocomotionState::LOCOSTATE_DISABLED);
            return;
        }
        if (SharpTurnCheck(info)) {
            return;
        }
        if (m_Locomotion.m_LocomotionSetEntry >= 0) {
            float currentAnimSpeed = m_MoveSetBindings.m_Speed[m_Locomotion.m_LocomotionSetEntry];
            int currentAnimFlags = info->locomotionSet->m_Entries[m_Locomotion.m_LocomotionSetEntry].m_Flags;
            float speed = info->wantedSpeed;
            if (entryFlags != currentAnimFlags || !floatWithinPercentOf(speed, currentAnimSpeed, 0.1f)) {
                int flags = Locomotion::ZEntry::FLAG_NONE;
                if (info->stairsMode) {
                    flags = info->stairsMode > 0 ? Locomotion::ZEntry::FLAG_STAIRSUP
                                                 : (info->stairsMode < 0 ? Locomotion::ZEntry::FLAG_STAIRSDOWN
                                                                         : Locomotion::ZEntry::FLAG_NONE);
                }
                int bestFitEntry = GetBestFitAnimation(info->locomotionSet, speed, flags);
                if (bestFitEntry < 0) {
                    bestFitEntry = GetBestFitAnimation(info->locomotionSet, speed, Locomotion::ZEntry::FLAG_NONE);
                }
                if (bestFitEntry != m_Locomotion.m_LocomotionSetEntry) {
                    float pct = m_fCurrentBaseMoveFramePrc;
                    int8 oldEntry = m_Locomotion.m_LocomotionSetEntry;
                    ResetCurrentAnimation();
                    m_Locomotion.m_LocomotionSetEntry = bestFitEntry;
                    pct -= m_MoveSetBindings.m_PhaseShift[oldEntry];
                    m_fCurrentBaseMoveFramePrc = pct;
                    if (pct < 0.0f) {
                        m_fCurrentBaseMoveFramePrc = pct + 1.0f;
                    }
                    m_fCurrentBaseMoveFramePrc = fast_mod(m_fCurrentBaseMoveFramePrc, 1.0f);
                }
            }
        }
        if (!m_Locomotion.m_CurrentAnim && m_Locomotion.m_LocomotionSetEntry >= 0) {
            SetCurrentAnimation(
                info->locomotionSet->m_Entries[m_Locomotion.m_LocomotionSetEntry].m_AnimHandle);
            m_fCurrentBaseMoveFramePrc =
                m_fCurrentBaseMoveFramePrc + m_Locomotion.m_BlendOutToFramePct + m_MoveSetBindings.m_PhaseShift[m_Locomotion.m_LocomotionSetEntry];
            m_fCurrentBaseMoveFramePrc = fast_mod(m_fCurrentBaseMoveFramePrc, 1.0f);
        }
        if (m_Locomotion.m_CurrentAnim) {
            if (m_Locomotion.m_LastFramePrc == -1.0f || m_fCurrentBaseMoveFramePrc < m_Locomotion.m_LastFramePrc) {
                StartAnimSound(m_Locomotion.m_CurrentAnim->m_SoundIndex,
                    m_Locomotion.m_CurrentAnim->IsFullBody(), 0,
                    m_fCurrentBaseMoveFramePrc, false, 0);
            }
        }
        m_Locomotion.m_LastFramePrc = m_fCurrentBaseMoveFramePrc;
        m_Locomotion.m_BlendOutToFramePct = 0.0f;
    } else {
        m_Locomotion.bits.m_State = ZLocomotionState::LOCOSTATE_STAND;
        return;
    }
}
#endif

#if !defined(OPENBLOOD_HOST_TEST)
static inline void v3copyXZ(float *dest, const float *source) {
    const float x = source[0];
    const float z = source[2];
    zmath::vset(dest, x, 0.0f, z);
}

static inline void v2copyXZ(float *v0, const float *v1) {
    v0[0] = v1[0];
    v0[1] = v1[2];
}

static inline float ZFloor(float a) {
    int l = static_cast<int>(a);
    float f = static_cast<float>(l);
    if (a == f) {
        return a;
    }
    if (a < 0.0f) {
        l--;
        f = static_cast<float>(l);
    }
    return f;
}

static inline float ZRoundDown(float a) {
    int l = static_cast<int>(a);
    float f = static_cast<float>(l);
    if (a == f) {
        return a;
    }
    if (a < 0.0f) {
        return static_cast<float>(l - 1);
    }
    return f;
}
#endif

// 0x001a5788: ZActor::HandleStateAfterMovement (1904 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::HandleStateAfterMovement(LocomotionInfo *info) {
    info->currentSpeed = m_pkBoid->m_ActualSpeed;
    if (m_Locomotion.bits.m_State != ZLocomotionState::LOCOSTATE_MOVEFORWARD) {
        return;
    }
    if (SharpTurnCheck(info)) {
        return;
    }
    if (info->allowActiveAnims && info->nextSpeed == 0.0f && info->distanceToMotionChange <= m_MoveSetBindings.m_LongestStoppingDistance && floatWithinPercentOf(info->currentSpeed, m_MoveSetBindings.m_Speed[m_Locomotion.m_LocomotionSetEntry], 0.3f)) {
        int8 oldEntry = m_Locomotion.m_LocomotionSetEntry;
        int8 newEntry = GetBestFitAnimation(info->locomotionSet, 0.0f, 0);
        V2 endDirRelative;
        GetV2DirRelativeToActorDir(this, info->nextDir, endDirRelative);
        float phase = m_fCurrentBaseMoveFramePrc;
        int8 bestTransitionIndex = GetBestFitTransition(info->locomotionSet, oldEntry, newEntry,
            true, true, phase, endDirRelative, info->distanceToMotionChange);
        if (bestTransitionIndex >= 0 && info->distanceToMotionChange <= m_MoveSetBindings.m_Distance[bestTransitionIndex] && floatWithinPercentOf(info->distanceToMotionChange, m_MoveSetBindings.m_Distance[bestTransitionIndex], 0.5f)) {
            if (m_Locomotion.m_CurrentAnim) {
                StopAnimSound(m_Locomotion.m_CurrentAnim->IsFullBody(), 0, false);
            }
            float distanceToTransfer = m_MoveSetBindings.m_Distance[bestTransitionIndex] - info->distanceToMotionChange;
            float approximatedPctToTransfier = distanceToTransfer / vlenXZ(m_Locomotion.m_CurrentAnim->m_CycleDist);
            info->secondsToTransfer = framePctToSeconds(m_Locomotion.m_CurrentAnim, approximatedPctToTransfier);
            ResetCurrentAnimation();
            m_Locomotion.m_LocomotionSetEntry = newEntry;
            m_Locomotion.m_LocomotionSetTransition = bestTransitionIndex;
            m_Locomotion.bits.m_UseGroundAnimFully =
                info->locomotionSet->m_Transitions[bestTransitionIndex].m_UseGroundAnimFully;
            m_Locomotion.bits.m_AbortTransitionOnDistanceGrow = true;
            m_Locomotion.bits.m_PerformQuickStart = false;
            if (m_MoveSetBindings.m_TransitionRotation[bestTransitionIndex] != 0.0f) {
                m_Locomotion.bits.m_TurnToEndDir = true;
            }
            GoToState(info, ZLocomotionState::LOCOSTATE_ACTIVEANIM, ZLocomotionState::LOCOSTATE_STAND);
            return;
        }
    }
    if (info->currentSpeed <= 0.0f && info->distanceToMotionChange == 0.0f) {
        if (m_Locomotion.m_CurrentAnim) {
            StopAnimSound(m_Locomotion.m_CurrentAnim->IsFullBody(), 0, false);
        }
        ResetCurrentAnimation();
        GoToState(info, ZLocomotionState::LOCOSTATE_STAND, ZLocomotionState::LOCOSTATE_DISABLED);
        return;
    }
    if (m_Locomotion.m_LocomotionSetEntry >= 0) {
        float animSpeed = m_MoveSetBindings.m_Speed[m_Locomotion.m_LocomotionSetEntry];
        if (animSpeed > 0.0f) {
            info->animationSpeedMultiplier = info->currentSpeed / animSpeed;
            floatWithinPercentOf(info->animationSpeedMultiplier, 1.0f, 0.001f);
        }
    }
    if (m_Locomotion.m_ExpectedMoveStopDist >= 0.0f && (info->distanceToMotionChange > m_Locomotion.m_LastDistanceToMotionChange || !info->allowActiveAnims || info->nextSpeed != 0.0f || !info->directLineToWaypoint)) {
        m_Locomotion.m_ExpectedMoveStopDist = -1.0f;
        m_Locomotion.m_MoveCycleCorrectionSpeed = 0.0f;
        m_Locomotion.bits.m_CycleCorrectionAllowPct0 = true;
        m_Locomotion.bits.m_CycleCorrectionAllowPct50 = true;
    }
    if (info->allowActiveAnims && info->nextSpeed == 0.0f && info->directLineToWaypoint == 1 && m_Locomotion.m_ExpectedMoveStopDist < 0.0f) {
        int8 oldEntry = m_Locomotion.m_LocomotionSetEntry;
        Locomotion::ZEntry &currentMoveSetEntry = info->locomotionSet->m_Entries[oldEntry];
        int8 newEntry = GetBestFitAnimation(info->locomotionSet, 0.0f, 0);
        V2 endDirRelative;
        GetV2DirRelativeToActorDir(info->dirToTarget, info->nextDir, endDirRelative);
        float phase = m_fCurrentBaseMoveFramePrc;
        int8 bestTransitionIndex = GetBestFitTransition(info->locomotionSet, oldEntry, newEntry,
            true, true, phase, endDirRelative, info->distanceToMotionChange);
        if (bestTransitionIndex >= 0) {
            m_Locomotion.m_ExpectedMoveStopDist = m_MoveSetBindings.m_Distance[bestTransitionIndex];
            m_Locomotion.m_MoveCycleCorrectionSpeed = currentMoveSetEntry.m_CycleCorrectionSpeed;
            m_Locomotion.bits.m_CycleCorrectionAllowPct0 = true;
            m_Locomotion.bits.m_CycleCorrectionAllowPct50 = true;
        } else if (currentMoveSetEntry.m_bSeekFullMoveCycles) {
            m_Locomotion.m_ExpectedMoveStopDist = 1e-7f;
            m_Locomotion.m_MoveCycleCorrectionSpeed = currentMoveSetEntry.m_CycleCorrectionSpeed;
            m_Locomotion.bits.m_CycleCorrectionAllowPct0 = true;
            m_Locomotion.bits.m_CycleCorrectionAllowPct50 = false;
        } else {
            m_Locomotion.m_ExpectedMoveStopDist = 0.0f;
            m_Locomotion.m_MoveCycleCorrectionSpeed = 0.0f;
            m_Locomotion.bits.m_CycleCorrectionAllowPct0 = true;
            m_Locomotion.bits.m_CycleCorrectionAllowPct50 = true;
        }
    }
    if (m_Locomotion.m_ExpectedMoveStopDist > 0.0f && m_Locomotion.m_MoveCycleCorrectionSpeed > 0.0f && !m_Locomotion.m_ActiveAnim && m_Locomotion.m_ExpectedMoveStopDist <= info->distanceToMotionChange) {
        bool phase0Allowed = m_Locomotion.bits.m_CycleCorrectionAllowPct0;
        bool phase50Allowed = m_Locomotion.bits.m_CycleCorrectionAllowPct50;
        if (!phase0Allowed && !phase50Allowed) {
            return;
        }
        float fFrameCount = static_cast<float>(m_Locomotion.m_CurrentAnim->m_Frames);
        float moveCycleDurationSecs = fFrameCount / 25.0f;
        if (moveCycleDurationSecs > 0.0f) {
            V3 cycleMovement;
            v3copyXZ(cycleMovement, m_Locomotion.m_CurrentAnim->m_CycleDist);
            float distForMoveCycle = info->distanceToMotionChange - m_Locomotion.m_ExpectedMoveStopDist;
            float cycles = distForMoveCycle / vlen(cycleMovement);
            float partialCycle = cycles - ZFloor(cycles);
            float expectedFramePrc = m_fCurrentBaseMoveFramePrc;
            if (expectedFramePrc > 1.0f) {
                expectedFramePrc -= 1.0f;
            }
            partialCycle += expectedFramePrc;
            partialCycle -= ZRoundDown(partialCycle);
            float desiredCycleCorrection = 1.0f;
            if (phase0Allowed) {
                float cycleCorrection1 = -partialCycle;
                if (ZAbs(cycleCorrection1) < ZAbs(desiredCycleCorrection)) {
                    desiredCycleCorrection = cycleCorrection1;
                }
                float cycleCorrection3 = 1.0f - partialCycle;
                if (ZAbs(cycleCorrection3) < ZAbs(desiredCycleCorrection)) {
                    desiredCycleCorrection = cycleCorrection3;
                }
            }
            if (phase50Allowed) {
                float cycleCorrection2 = 0.5f - partialCycle;
                if (ZAbs(cycleCorrection2) < ZAbs(desiredCycleCorrection)) {
                    desiredCycleCorrection = cycleCorrection2;
                }
            }
            if (desiredCycleCorrection >= 1.0f) {
                return;
            }
            float maxCycleCorrectionThisFrame = 1000.0f;
            if (!m_Locomotion.bits.m_OffScreenLastFrame) {
                float secsOfAnimTillTargetReached = cycles * moveCycleDurationSecs;
                float perfectCorrectionPerSec = desiredCycleCorrection / secsOfAnimTillTargetReached;
                float maxCorrectionPerSec =
                    m_Locomotion.m_MoveCycleCorrectionSpeed * info->animationSpeedMultiplier / moveCycleDurationSecs;
                float maxCorrection = ZAbs(perfectCorrectionPerSec) * 1.00001f;
                if (maxCorrection > maxCorrectionPerSec) {
                    maxCorrection = maxCorrectionPerSec;
                }
                maxCycleCorrectionThisFrame = maxCorrection * info->fDeltaTime;
            }
            float cycleCorretion;
            PullToValue(cycleCorretion, 0.0f, desiredCycleCorrection, maxCycleCorrectionThisFrame);
            if (ZAbs(cycleCorretion) > 1e-4f) {
                m_fCurrentBaseMoveFramePrc += cycleCorretion;
                if (m_fCurrentBaseMoveFramePrc < 0.0f) {
                    do {
                        m_fCurrentBaseMoveFramePrc += 1.0f;
                    } while (m_fCurrentBaseMoveFramePrc < 0.0f);
                }
            }
        }
    }
}
#endif

// 0x001a5ef8: ZActor::SharpTurnCheck (464 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool ZActor::SharpTurnCheck(LocomotionInfo *info) {
    float directionAgreement = v2dot(info->currentDir, info->wantedDir);
    if (info->allowActiveAnims && m_Locomotion.m_LocomotionSetEntry != 0 && (m_Locomotion.m_LocomotionSetEntry == m_Locomotion.m_PreferredState || m_Locomotion.m_LocomotionSetEntry == m_Locomotion.m_LastPreferredState) && directionAgreement < 0.8f && info->currentSpeed > m_MoveSetBindings.m_Speed[m_Locomotion.m_LocomotionSetEntry] * 0.5f && info->currentSpeed < m_MoveSetBindings.m_Speed[m_Locomotion.m_LocomotionSetEntry] * 1.5f && m_pkBoid->TargetState() == eInRoute) {
        V2 relativeDirection;
        GetV2DirRelativeToActorDir(this, info->wantedDir, relativeDirection);
        float phase = m_fCurrentBaseMoveFramePrc;
        int8 transition = GetBestFitTransition(info->locomotionSet,
            m_Locomotion.m_LocomotionSetEntry, m_Locomotion.m_PreferredState,
            true, true, phase, relativeDirection, -1.0f);
        if (transition >= 0 && v2dot(relativeDirection, m_MoveSetBindings.m_TransitionEndDirection[transition]) >= 0.7f) {
            if (m_Locomotion.m_CurrentAnim) {
                StopAnimSound(m_Locomotion.m_CurrentAnim->IsFullBody(), 0, false);
            }
            ResetCurrentAnimation();
            m_Locomotion.m_LocomotionSetTransition = transition;
            m_Locomotion.bits.m_LookAtEnabled = false;
            m_Locomotion.bits.m_UseGroundAnimFully = true;
            m_Locomotion.bits.m_AbortTransitionOnDistanceGrow = false;
            m_Locomotion.bits.m_PerformQuickStart = false;
            GoToState(info, ZLocomotionState::LOCOSTATE_ACTIVEANIM, ZLocomotionState::LOCOSTATE_MOVEFORWARD);
            return true;
        }
    }
    return false;
}
#endif

// 0x001a60c8: ZActor::GoToState (104 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::GoToState(LocomotionInfo *info, ZLocomotionState::ELocomotionState newState, ZLocomotionState::ELocomotionState nextState) {
    info->stateChangeCount++;
    if (info->stateChangeCount > 10) {
        ResetLocomotionSystem();
        return;
    }
    info->m_SwitchedFromState = m_Locomotion.bits.m_State;
    m_Locomotion.bits.m_State = newState;
    m_Locomotion.bits.m_NextState = nextState;
    HandleState(info);
}
#endif

// 0x001a6130: ZActor::DeterminePathLookAt (1160 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::DeterminePathLookAt(LocomotionInfo *info, float *vCurPos, float *vCurDir, float *vNewPos, float *vNewDir) {
    V3 dir;
    float f;
    if (HasRunningUBAnim()) {
        m_Locomotion.m_LookMode = ZLocomotionState::None;
        m_Locomotion.m_LookAtTarget = 0;
        return;
    }
    vreset(dir);
    switch (m_Locomotion.m_LookMode) {
    case ZLocomotionState::Actor:
        if (!m_Locomotion.m_LookAtTarget) {
            PF4::ZInterface::ZResult res[2];
            int hits = g_pEngineData->m_pEntityTracker->GetClosest(&m_Entity, res, 2, 500.0f);
            if (hits > 0) {
                for (int c = hits; c != 0; c--) {
                    if (res[hits - c].pNode != &m_Entity) {
                        m_Locomotion.m_LookAtTarget = res[hits - c].pNode;
                    }
                }
            }
            if (m_Locomotion.m_LookAtTarget && m_Locomotion.m_LookAtTarget->m_pBoid && !CanLookAt(m_Locomotion.m_LookAtTarget->m_pBoid->m_pActor)) {
                m_Locomotion.m_LookAtTarget = 0;
            }
        }
        if (m_Locomotion.m_LookAtTarget) {
            vsub(dir, m_Locomotion.m_LookAtTarget->GetPosition(), vNewPos);
            if (ZDot(dir, vCurDir) < 0.3f || (g_pSysInterface->Rand(0, 0) & 0x3ff) >= 0x3f3 || vlen(dir) >= 1000.0f) {
                m_Locomotion.m_LookAtTarget = 0;
                m_Locomotion.m_LookMode = ZLocomotionState::Path;
            }
        } else {
            m_Locomotion.m_LookMode = ZLocomotionState::Path;
        }
        break;
    case ZLocomotionState::None:
    case ZLocomotionState::Path:
        if (m_Path.GetSize() > 0) {
            float distToNextWaypoint = vdist(vNewPos, m_pkBoid->m_Targets[0].m_vPos);
            if (distToNextWaypoint > 300.0f && (g_pSysInterface->Rand(0, 0) & 0x3ff) >= 0x3e9) {
                m_Locomotion.m_LookAtTarget = 0;
                m_Locomotion.m_LookMode = ZLocomotionState::Actor;
            }
            if (distToNextWaypoint > 200.0f || m_pkBoid->m_Targets[0].m_bEndPoint) {
                vsub(dir, m_pkBoid->m_Targets[0].m_vPos, vNewPos);
            } else {
                vsub(dir, m_pkBoid->m_Targets[1].m_vPos, m_pkBoid->m_Targets[0].m_vPos);
            }
            if (m_pkBoid->TotalRemaining() < 100.0f && flags.bits.m_bUseEndDir) {
                vscalar(dir, m_vEndDir, 500.0f);
            }
            V3 normalizedDir;
            vnorm(normalizedDir, dir);
            if (normalizedDir[1] > 0.2f) {
                dir[1] *= 0.2f / normalizedDir[1];
            } else if (normalizedDir[1] < -0.4f) {
                dir[1] *= -0.4f / normalizedDir[1];
            }
        }
        break;
    }
    if (vlen2(dir) > 50.0f) {
        vnorm(dir);
        vscalar(dir, 1000.0f);
        vadd(dir, dir, vNewPos);
        dir[1] += 180.0f;
        v3copy(m_Model->m_Targets[Animation::eLookAt].m_Pos, dir);
        float headTurnSpeed = info->wantedSpeed - 150.0f;
        if (headTurnSpeed < 0.0f) {
            headTurnSpeed = 0.0f;
        }
        m_Model->m_Targets[Animation::eLookAt].m_LookAt.m_Mode = Animation::eLookAtHead;
        m_Model->m_Targets[Animation::eLookAt].m_LookAt.m_Speed = headTurnSpeed * 0.009999999f + 1.0f;
        f = m_Model->m_Targets[Animation::eLookAt].m_Weight + g_pSysInterface->DeltaFrameTime * 4.0f;
        if (f > 1.0f) {
            f = 1.0f;
        }
        m_Model->m_Targets[Animation::eLookAt].m_Weight = f;
    }
}
#endif

// 0x001a65b8: ZActor::UpdateBanking (156 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::UpdateBanking(LocomotionInfo *info) {
    m_Model->m_Banking[0] = 0.0f;
    m_Model->m_Banking[1] = 0.0f;
    if (g_BankingEnabled && m_Banking != 0.0f) {
        V3 banking;
        banking[0] = -info->currentDir[1];
        banking[1] = 0.0f;
        banking[2] = info->currentDir[0];
        if (info->currentSpeed > 0.0f) {
            vscalar(banking, m_Banking * 5.0f);
            m_Model->m_Banking[0] = banking[0];
            m_Model->m_Banking[1] = banking[2];
        }
    }
}
#endif

// 0x001a6654: ZActor::DetermineBanking (320 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::DetermineBanking(LocomotionInfo *info) {
    if (g_BankingEnabled) {
        float fDeltaTime = info->fDeltaTime;
        float fAngle = v2AngleDifference(info->wantedDir, info->currentDir);
        float fTurn = fAngle < -g_BankTurnSpeedMax ? -g_BankTurnSpeedMax : (fAngle > g_BankTurnSpeedMax ? g_BankTurnSpeedMax : fAngle);
        if (!m_Locomotion.m_CurrentTransition && m_Model) {
            float fTurnSpeed = g_BankFactor * fTurn;
            float fSpeedFactor = info->currentSpeed / 450.0f;
            float fTarget = fTurnSpeed * fSpeedFactor;
            float fRate = ZAbs(m_Banking) < ZAbs(fTarget) ? g_BankIn : g_BankOut;
            PullToValue(m_Banking, fTarget, fDeltaTime * fRate);
            m_Banking = m_Banking < -g_BankMax ? -g_BankMax : (m_Banking > g_BankMax ? g_BankMax : m_Banking);
        } else {
            PullToValue(m_Banking, 0.0f, fDeltaTime * g_BankOut);
        }
        UpdateBanking(info);
    } else {
        m_Banking = 0.0f;
    }
}
#endif

// 0x001a6794: ZActor::FadeOutBanking (112 bytes)
void ZActor::FadeOutBanking(LocomotionInfo *info) {
    if (g_BankingEnabled) {
        PullToValue(m_Banking, 0.0f, info->fDeltaTime * g_BankOut);
        UpdateBanking(info);
    }
}

// 0x001a6804: ZActor::LookAtCounterRotate (336 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::LookAtCounterRotate(float angle, bool allowTurningAway) {
    if (angle == 0.0f) {
        return;
    }
    if (allowTurningAway) {
        m_Model->m_Targets[Animation::eLookAt].m_LookAt.m_Blend[0] += angle;
        return;
    }
    V2 vDir;
    v2GetActorDirection(vDir, this);
    v2norm(vDir);
    V3 vPos;
    M33 mRoot;
    GetActorRootTM(mRoot, vPos);
    const float *pLookAt = m_Model->m_Targets[Animation::eLookAt].m_Pos;
    float fLookAtX = pLookAt[0];
    float fLookAtY = pLookAt[1];
    float fLookAtZ = pLookAt[2];
    V3 vDelta;
    vDelta[0] = fLookAtX - vPos[0];
    vDelta[1] = fLookAtY - vPos[1];
    vDelta[2] = fLookAtZ - vPos[2];
    V2 vFlat;
    vFlat[0] = vDelta[0];
    vFlat[1] = vDelta[2];
    if (v2len(vFlat) > 0.0f) {
        v2norm(vFlat);
        float fAngleDiff = -v2AngleDifference(vDir, vFlat);
        float fDelta = fAngleDiff - m_Model->m_Targets[Animation::eLookAt].m_LookAt.m_Blend[0];
        if ((fDelta < 0.0f && angle < 0.0f) || (fDelta > 0.0f && angle > 0.0f)) {
            PullToValue(m_Model->m_Targets[Animation::eLookAt].m_LookAt.m_Blend[0], fAngleDiff, ZAbs(angle));
        }
    }
}
#endif

// 0x001a6954: ZActor::LocoFromMotion (3352 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::LocoFromMotion(float *vCurPos, float *vCurDir, float *vNewPos, float *vNewDir, bool allowActiveAnims, float fDeltaTime) {
    if (fDeltaTime < 0.0f) {
        fDeltaTime = g_pSysInterface->DeltaFrameTime;
    }
    m_Locomotion.bits.m_InControlThisFrame = true;
    if (m_Locomotion.bits.m_State == ZLocomotionState::LOCOSTATE_DISABLED) {
        RestartLocomotionSystem();
    }
    bool bOnScreen = m_pBaseGeom->IsInDrawList();
    if (m_Locomotion.m_ActiveAnim) {
        if ((m_Locomotion.m_ActiveAnim->mode & 7) == 0) {
            m_fCurrentBaseMoveFramePrc = 1.0f;
        } else {
            float fFrameCount = m_Locomotion.m_CurrentAnim->m_Frames;
            m_fCurrentBaseMoveFramePrc = m_Locomotion.m_ActiveAnim->frame / (fFrameCount - 1.0f);
        }
    }
    LocomotionInfo info;
    info.fDeltaTime = fDeltaTime;
    info.m_SwitchedFromState = m_Locomotion.bits.m_State;
    info.allowActiveAnims = allowActiveAnims;
    info.allowActiveAnimsBase = allowActiveAnims;
    info.beingPushed = (m_pkBoid->m_Mask & ZBoid::eBeingPushed) != 0;
    V3 v3actorDir;
    GetActorRootTM(info.actorMat, info.actorPos);
    vneg(v3actorDir, info.actorMat);
    v2copyXZ(info.actorDir, v3actorDir);
    if (vdist2d(m_pkBoid->GetTrackerPosition().v, info.actorPos) != 0.0f) {
        v3copy(info.actorPos, m_pkBoid->GetTrackerPosition().v);
        ShootIntoGround(vNewPos, false, false);
        SetActorWorldPosition(info.actorPos);
    }
    if (m_Locomotion.m_ActiveAnim) {
        info.allowActiveAnims = false;
    }
    m_pkBoid->GetLocomotionInfo(info.currentSpeed, info.currentDir, info.wantedDir, info.distanceToMotionChange, info.nextSpeed, info.nextDir);
    if (info.distanceToMotionChange < 0.0f) {
        info.distanceToMotionChange = 0.0f;
    }
    if (info.currentSpeed == 0.0f) {
        v2copy(info.currentDir, info.actorDir);
    }
    if (v2len2(info.wantedDir) == 0.0f) {
        v2copy(info.wantedDir, info.actorDir);
    }
    if (v2len2(info.currentDir) == 0.0f) {
        v2copy(info.currentDir, info.wantedDir);
    }
    info.locomotionSet = Locomotion::ZMoveSets::m_pSets[m_Locomotion.m_MoveSetNr];
    if (m_pkBoid->m_Targets[0].m_bEndPoint == true && !m_pkBoid->IsFollowingSubTarget()) {
        info.directLineToWaypoint = true;
    } else {
        info.directLineToWaypoint = false;
    }
    m_pkBoid->TargetDirection(info.dirToTarget);
    if (IsOnStairs()) {
        float fContactDot = ZDot(vCurDir, m_ContactNormal);
        if (fContactDot > 0.0f) {
            info.stairsMode = -1;
        } else if (fContactDot < 0.0f) {
            info.stairsMode = 1;
        } else {
            info.stairsMode = 0;
        }
    }
    if (info.beingPushed) {
        info.wantedSpeed = m_MoveSetBindings.m_MaxSpeed * m_fMoveSpeedMultiplier;
    } else {
        int flags;
        if (info.stairsMode == 0) {
            flags = 0;
        } else if (info.stairsMode > 0) {
            flags = 1;
        } else if (info.stairsMode < 0) {
            flags = 2;
        } else {
            flags = 0;
        }
        info.wantedSpeed = GetPreferredSpeed(&info, flags) * m_fMoveSpeedMultiplier;
    }
    if (m_Locomotion.bits.m_LookAtEnabled && bOnScreen && m_Model) {
        DeterminePathLookAt(&info, vCurPos, vCurDir, vNewPos, vNewDir);
    }
    if (m_Locomotion.m_MoveSetNr != -1) {
        info.secondsToTransfer = 0.0f;
        info.animationSpeedMultiplier = 1.0f;
        HandleState(&info);
        if (m_Locomotion.m_CurrentAnim) {
            if (info.secondsToTransfer > 0.0f) {
                if (!m_Locomotion.m_ActiveAnim) {
                    float pctToTransfer = secondsToFramePct(m_Locomotion.m_CurrentAnim, info.secondsToTransfer);
                    m_fCurrentBaseMoveFramePrc += pctToTransfer;
                } else {
                    float pctToTransfer = secondsToFramePct(m_Locomotion.m_CurrentAnim, info.secondsToTransfer);
                    float frameCount = m_Locomotion.m_CurrentAnim->m_Frames;
                    m_Locomotion.m_ActiveAnim->frame += pctToTransfer * (frameCount - 1.0f);
                }
            }
            info.secondsToTransfer = 0.0f;
            if (!m_Locomotion.m_ActiveAnim) {
                if (m_fCurrentBaseMoveFramePrc != 1.0f) {
                    m_fCurrentBaseMoveFramePrc = fast_mod(m_fCurrentBaseMoveFramePrc, 1.0f);
                }
            }
            bool counterRotateLookAt = false;
            if (m_Model->m_Targets[Animation::eLookAt].m_Weight != 0.0f && (m_Model->m_Targets[Animation::eLookAt].m_Pos[0] != 0.0f || m_Model->m_Targets[Animation::eLookAt].m_Pos[1] != 0.0f)) {
                counterRotateLookAt = true;
            }
            if (!m_Locomotion.m_ActiveAnim) {
                Locomotion::ZSet *pMoveset = Locomotion::ZMoveSets::m_pSets[m_Locomotion.m_MoveSetNr];
                float forceModifier = info.wantedSpeed / 127.0f;
                float vel = m_pkBoid->m_fSpeed;
                float dist = info.distanceToMotionChange;
                float accToStop;
                if (vel > 0.0f && dist > 0.0f) {
                    float timeToStop = (dist + dist) / vel;
                    accToStop = -vel / timeToStop;
                } else {
                    accToStop = 0.0f;
                }
                float trackerAcceleration;
                if (info.beingPushed) {
                    trackerAcceleration = 9999.0f;
                } else {
                    trackerAcceleration = 400.0f;
                }
                trackerAcceleration *= pMoveset->m_AccelerationFactor;
                if (trackerAcceleration < 10.0f) {
                    trackerAcceleration = 10.0f;
                }
                float trackerDeceleration;
                if (info.beingPushed) {
                    trackerDeceleration = 9999.0f;
                } else {
                    trackerDeceleration = 200.0f;
                }
                trackerDeceleration *= pMoveset->m_DecelerationFactor;
                if (trackerDeceleration < 10.0f) {
                    trackerDeceleration = 10.0f;
                }
                if (dist == 0.0f || m_Locomotion.bits.m_State == ZLocomotionState::LOCOSTATE_STAND) {
                    m_pkBoid->MoveTrackerAndSetSpeed(0.0f, 0.0f, fDeltaTime);
                    v3copy(vNewPos, m_pkBoid->GetTrackerPosition().v);
                } else if (info.nextSpeed == 0.0f && accToStop < -forceModifier * trackerDeceleration) {
                    float v2 = vel + accToStop * fDeltaTime;
                    if (v2 < 0.0f) {
                        v2 = 0.0f;
                    }
                    float distanceToMove = fDeltaTime * (vel + v2) * 0.5f;
                    distanceToMove = distanceToMove < dist ? distanceToMove : dist;
                    m_pkBoid->MoveTrackerAndSetSpeed(distanceToMove, v2, fDeltaTime);
                    v3copy(vNewPos, m_pkBoid->GetTrackerPosition().v);
                } else {
                    float speed = vel + forceModifier * trackerAcceleration * fDeltaTime;
                    speed = speed < info.wantedSpeed ? speed : info.wantedSpeed;
                    speed = speed > 0.0f ? speed : 0.0f;
                    float distanceToMove = fDeltaTime * speed;
                    distanceToMove = distanceToMove < dist ? distanceToMove : dist;
                    m_pkBoid->MoveTrackerAndSetSpeed(distanceToMove, speed, fDeltaTime);
                    v3copy(vNewPos, m_pkBoid->GetTrackerPosition().v);
                }
                info.currentSpeed = m_pkBoid->m_ActualSpeed;
                V3 vCurPos;
                M33 mCurMat;
                GetActorRootTM(mCurMat, vCurPos);
                V2 v2CurrentDir;
                v2copyXZ(v2CurrentDir, mCurMat);
                v2neg(v2CurrentDir);
                float turnSpeedModifier = info.wantedSpeed / 127.0f;
                if (info.beingPushed) {
                    turnSpeedModifier = turnSpeedModifier * info.currentSpeed / 254.0f;
                }
                float rotationAngle = turnTowardsRelative(v2CurrentDir, info.currentDir, turnSpeedModifier * Locomotion::ZMoveSets::m_pSets[m_Locomotion.m_MoveSetNr]->m_fTurnSpeed, fDeltaTime);
                if (counterRotateLookAt) {
                    LookAtCounterRotate(rotationAngle, false);
                }
                M33 rotationMat;
                mrotaxis(RadToDeg(-rotationAngle), 0.0f, 1.0f, 0.0f, rotationMat);
                mmmul(mCurMat, rotationMat);
                ShootIntoGroundRegularly(vNewPos, true, true, fDeltaTime);
                SetActorRootTM(mCurMat, vNewPos);
            } else {
                m_Locomotion.m_ActiveAnim->blend = m_Locomotion.m_BlendFrames;
                V3 vCurPos;
                M33 mCurMat;
                V3 vNewPos;
                M33 mNewDir;
                V3 v3OldDir;
                GetActorRootTM(mCurMat, vCurPos);
                if (counterRotateLookAt) {
                    v3copy(v3OldDir, mCurMat);
                    vneg(v3OldDir);
                }
                if (m_Locomotion.bits.m_UseGroundAnimFully) {
                    V3 v;
                    vmmul(v, m_Ground._Pos, mCurMat);
                    m_pkBoid->MoveTracker(-1.0f, v[0], v[2], fDeltaTime);
                    v3copy(vNewPos, m_pkBoid->GetTrackerPosition().v);
                    mmmul(mCurMat, m_Ground._Mat);
                } else {
                    V3 v;
                    vmmul(v, m_Ground._Pos, mCurMat);
                    float speed = vlen(v) / fDeltaTime;
                    m_pkBoid->MoveTracker(speed, 0.0f, 0.0f, fDeltaTime);
                    v3copy(vNewPos, m_pkBoid->GetTrackerPosition().v);
                }
                if (counterRotateLookAt) {
                    V3 v3NewDir;
                    V2 v2OldDir;
                    V2 v2NewDir;
                    v3copy(v3NewDir, mCurMat);
                    vneg(v3NewDir);
                    v2copyXZ(v2OldDir, v3OldDir);
                    v2copyXZ(v2NewDir, v3NewDir);
                    float angle = v2AngleDifference(v2OldDir, v2NewDir);
                    LookAtCounterRotate(angle, false);
                }
                if (m_Locomotion.bits.m_UseGroundAnimFully) {
                    v2dot(m_Locomotion.m_ActiveAnimPostTransitionDir, info.wantedDir);
                    float rotationAngle = turnTowardsLinear(m_Locomotion.m_ActiveAnimPostTransitionDir, info.wantedDir, Locomotion::ZMoveSets::m_pSets[m_Locomotion.m_MoveSetNr]->m_fTurnSpeed * 0.2f, fDeltaTime);
                    if (counterRotateLookAt) {
                        LookAtCounterRotate(rotationAngle, false);
                    }
                    M33 v3RotationMat;
                    mrotaxis(RadToDeg(-rotationAngle), 0.0f, 1.0f, 0.0f, v3RotationMat);
                    mmmul(mCurMat, v3RotationMat);
                    float v2RotationMat[4];
                    v2GetRotationMatrix(v2RotationMat, rotationAngle);
                    v2mmul(m_Locomotion.m_ActiveAnimPostTransitionDir, v2RotationMat);
                } else {
                    V2 v2CurrentDir;
                    v2copyXZ(v2CurrentDir, mCurMat);
                    v2neg(v2CurrentDir);
                    float turnSpeedModifier = info.wantedSpeed / 127.0f;
                    if (info.beingPushed) {
                        turnSpeedModifier = turnSpeedModifier * info.currentSpeed / 254.0f;
                    }
                    float rotationAngle = turnTowardsRelative(v2CurrentDir, info.currentDir, turnSpeedModifier * Locomotion::ZMoveSets::m_pSets[m_Locomotion.m_MoveSetNr]->m_fTurnSpeed, fDeltaTime);
                    if (counterRotateLookAt) {
                        LookAtCounterRotate(rotationAngle, false);
                    }
                    M33 rotationMat;
                    mrotaxis(RadToDeg(-rotationAngle), 0.0f, 1.0f, 0.0f, rotationMat);
                    mmmul(mCurMat, rotationMat);
                }
                if (m_pkBoid->GetMode() != eInActive) {
                    V3 currentDir;
                    vneg(currentDir, mCurMat);
                }
                ShootIntoGroundRegularly(vNewPos, true, true, fDeltaTime);
                V3 vNewDir;
                v3copy(vNewDir, mCurMat);
                vNewDir[1] = 0.0f;
                vnorm(vNewDir);
                createmat(mNewDir, vNewDir, 0);
                SetActorRootTM(mNewDir, vNewPos);
            }
            HandleStateAfterMovement(&info);
            if (m_Locomotion.m_CurrentAnim) {
                if (!m_Locomotion.m_ActiveAnim) {
                    if (!info.skipFramePctIncrease) {
                        float fFrameCount = m_Locomotion.m_CurrentAnim->m_Frames;
                        m_fCurrentBaseMoveDuration = fFrameCount * 0.04f;
                        if (m_fCurrentBaseMoveDuration != 0.0f) {
                            m_fCurrentBaseMoveFramePrc += info.animationSpeedMultiplier * fDeltaTime / m_fCurrentBaseMoveDuration;
                        }
                    }
                }
                if (!m_Locomotion.m_ActiveAnim) {
                    float animFrameTime = m_fCurrentBaseMoveFramePrc;
                    if (animFrameTime != 1.0f) {
                        animFrameTime = fast_mod(animFrameTime, 1.0f);
                    }
                    int32 flags = ANIMCON_Locomotion;
                    if (m_Locomotion.bits.m_CurrentAnimMirrored) {
                        flags |= ANIMCON_Mirror;
                    }
                    float blendSeconds = 0.0f;
                    if (m_Locomotion.m_CurrentAnim) {
                        blendSeconds = m_Locomotion.m_BlendFrames * 0.04f;
                    }
                    Animation::ActiveAnimation *activeAnim = SetBoneFrameBlend(m_Locomotion.m_CurrentAnim, animFrameTime, blendSeconds, false, flags);
                    activeAnim->deltaframe = info.animationSpeedMultiplier * 25.0f;
                }
            }
        } else {
            FallbackBehavior(&info, vCurPos, vCurDir, vNewPos, vNewDir, fDeltaTime);
        }
    }
    m_pkBoid->SetMaxSpeed(info.wantedSpeed);
    UpdateFootDust(vNewPos, 0.0f);
    m_Locomotion.m_LastDistanceToMotionChange = info.distanceToMotionChange;
    m_Locomotion.m_LastPreferredState = m_Locomotion.m_PreferredState;
}
#endif

// 0x001a766c: ZActor::FallbackBehavior (224 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::FallbackBehavior(LocomotionInfo *info, float *, float *, float *vNewPos, float *vNewDir, float fDeltaTime) {
    M33 mNewDir;
    V3 vUp;
    if (flags.bits.m_bPositionLock)
        return;
    vNewDir[0] = info->currentDir[0];
    vNewDir[1] = 0.0f;
    vNewDir[2] = info->currentDir[1];
    vNewDir[1] = 0.0f;
    vnorm(vNewDir);
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    vneg(vNewDir);
    createmat(mNewDir, vNewDir, vUp);
    ShootIntoGroundRegularly(vNewPos, true, true, fDeltaTime);
    SetActorRootTM(mNewDir, vNewPos);
}
#endif

// 0x001a774c: ZActor::LocoFromMotionOffScreen (892 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::LocoFromMotionOffScreen(float fDeltaTime) {
    if (fDeltaTime < 0.0f) {
        fDeltaTime = g_pSysInterface->DeltaFrameTime;
    }
    float wantedSpeed = m_MoveSetBindings.m_MoveSpeed * m_fMoveSpeedMultiplier;
    m_Locomotion.bits.m_InControlThisFrame = true;
    m_Locomotion.bits.m_State = ZLocomotionState::LOCOSTATE_DISABLED;
    m_pkBoid->MoveTracker(wantedSpeed, 0.0f, 0.0f, fDeltaTime);
    V3 vNewPos;
    v3copy(vNewPos, m_pkBoid->m_Tracker.v);
    V2 v2NewDir;
    m_pkBoid->TrackerDirection(v2NewDir);
    if (v2NewDir[0] != 0.0f || v2NewDir[1] != 0.0f) {
        v2neg(v2NewDir);
        v2norm(v2NewDir);
        V3 vNewDir;
        vNewDir[0] = v2NewDir[0];
        vNewDir[1] = 0.0f;
        vNewDir[2] = v2NewDir[1];
        M33 mNewDir;
        createmat(mNewDir, vNewDir, 0);
        SetActorRootTM(mNewDir, vNewPos);
    } else {
        SetActorWorldPosition(vNewPos);
    }
    m_pkBoid->SetMaxSpeed(wantedSpeed);
    m_pkBoid->SetSpeed(wantedSpeed);
    bool playFootStepSounds = false;
    if (m_rHero) {
        V3 vListener;
        ZGEOM::RefToPtr(m_rHero)->GetWorldPosition(vListener);
        if (vdist(vListener, vNewPos) < 2000.0f) {
            playFootStepSounds = true;
        }
    }
    if (playFootStepSounds) {
        if (m_pkBoid->m_ActualSpeed > 0.1f) {
            if (!m_Locomotion.m_CurrentAnim) {
                if (m_Locomotion.m_MoveSetNr >= 0) {
                    Locomotion::ZSet *locomotionSet = Locomotion::ZMoveSets::m_pSets[m_Locomotion.m_MoveSetNr];
                    m_Locomotion.m_LocomotionSetEntry = GetBestFitAnimation(locomotionSet, wantedSpeed, 0);
                    if (m_Locomotion.m_LocomotionSetEntry >= 0) {
                        Locomotion::ZEntry *entry = &locomotionSet->m_Entries[m_Locomotion.m_LocomotionSetEntry];
                        SetCurrentAnimation(entry->m_AnimHandle);
                    }
                }
            }
            if (m_Locomotion.m_CurrentAnim) {
                if (m_Locomotion.m_LastFramePrc == -1.0f || m_fCurrentBaseMoveFramePrc < m_Locomotion.m_LastFramePrc) {
                    StartAnimSound(m_Locomotion.m_CurrentAnim->m_SoundIndex,
                        m_Locomotion.m_CurrentAnim->IsFullBody(), 0,
                        m_fCurrentBaseMoveFramePrc, false, 0);
                }
            }
            m_Locomotion.m_LastFramePrc = m_fCurrentBaseMoveFramePrc;
        } else {
            if (m_Locomotion.m_CurrentAnim) {
                StopAnimSound(m_Locomotion.m_CurrentAnim->IsFullBody(), 0, false);
            }
            m_Locomotion.m_CurrentAnim = 0;
        }
        if (!m_Locomotion.m_ActiveAnim) {
            if (m_fCurrentBaseMoveFramePrc != 1.0f) {
                m_fCurrentBaseMoveFramePrc = fast_mod(m_fCurrentBaseMoveFramePrc, 1.0f);
            }
        }
        if (!m_Locomotion.m_ActiveAnim) {
            if (m_Locomotion.m_CurrentAnim) {
                float fFrameCount = m_Locomotion.m_CurrentAnim->m_Frames;
                m_fCurrentBaseMoveDuration = fFrameCount * 0.04f;
                if (m_fCurrentBaseMoveDuration != 0.0f) {
                    m_fCurrentBaseMoveFramePrc += fDeltaTime / m_fCurrentBaseMoveDuration;
                }
            }
        }
    }
    m_Locomotion.m_LastDistanceToMotionChange = 999999.0f;
    m_Locomotion.m_LastPreferredState = m_Locomotion.m_PreferredState;
}
#endif

// 0x001a7ac8: ZActor::ResetLocomotionSystem (60 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::ResetLocomotionSystem() {
    m_fCurrentBaseMoveFramePrc = 0.0f;
    m_Locomotion.m_CurrentAnim = 0;
    m_Locomotion.m_ActiveAnim = 0;
    m_Locomotion.m_LocomotionSetEntry = 0;
    m_Locomotion.m_LocomotionSetTransition = -1;
    m_Locomotion.m_CurrentTransition = 0;
    m_Locomotion.bits.m_State = ZLocomotionState::LOCOSTATE_DISABLED;
    m_Locomotion.bits.m_TurnToEndDir = false;
}
#endif

// 0x001a7b04: ZActor::RestartLocomotionSystem (232 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::RestartLocomotionSystem() {
    StopAllAnims(true);
    m_Locomotion.m_LocomotionSetEntry = 0;
    m_Locomotion.m_CurrentAnim = 0;
    float fSpeed = m_pkBoid->GetSpeed();
    float fRemaining = m_pkBoid->TotalRemaining();
    if (fSpeed <= 0.0f || fRemaining <= 0.5f) {
        m_Locomotion.bits.m_State = ZLocomotionState::LOCOSTATE_STAND;
    } else {
        m_Locomotion.bits.m_State = ZLocomotionState::LOCOSTATE_MOVEFORWARD;
        m_Locomotion.m_LocomotionSetEntry = -1;
    }
    ResetCurrentAnimation();
    m_Locomotion.m_LastPreferredState = 0;
    m_Locomotion.m_LastDistanceToMotionChange = 999999.0f;
    m_pkBoid->SetSpeed(fSpeed);
}
#endif

// 0x001a7bec: ZActor::PathChanged (40 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZActor::PathChanged() {
    if (m_Locomotion.bits.m_State == ZLocomotionState::LOCOSTATE_DISABLED) {
        RestartLocomotionSystem();
    }
}
#endif

// 0x001a7c14: ZActor::CanLookAt (8 bytes)
bool ZActor::CanLookAt(ZGEOM *) const {
    return true;
}

// 0x001a7c1c: ZActor::IsOnStairs (8 bytes)
bool ZActor::IsOnStairs() const {
    return false;
}

// 0x001a7c24: ZActor::GetBoidSpeed (40 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
float ZActor::GetBoidSpeed() {
    return m_pkBoid->GetSpeed();
}
#endif

// 0x001a7c4c: Locomotion::ZEntry::ZEntry (112 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
Locomotion::ZEntry::ZEntry() {
    m_Direction[0] = 1.0f;
    m_Direction[1] = 0.0f;
    m_AnimHandle.iIndex = -1;
    m_DistanceThreshold[0] = 0.0f;
    m_SpeedThreshold[0] = 0.0f;
    m_Flags = 0;
    m_CycleCorrectionSpeed = 0.05f;
    m_DistanceThreshold[1] = 100000.0f;
    m_SpeedThreshold[1] = 10000.0f;
    m_bSeekFullMoveCycles = false;
    m_CompanionEntryTo = -1;
}
#endif

// 0x001a7cbc: Locomotion::ZEntry::Init (128 bytes)
Locomotion::ZEntry *Locomotion::ZEntry::Init(ZAnimTemplatesNames &tnames, float fDirectionForward, float fDirectionLeft, float fDistThresholdMin, float fDistThresholdMax, char *name) {
    m_SpeedThreshold[0] = 0;
    m_SpeedThreshold[1] = 10000.0f;
    m_Direction[0] = fDirectionForward;
    m_Direction[1] = fDirectionLeft;
    m_DistanceThreshold[0] = fDistThresholdMin;
    m_DistanceThreshold[1] = fDistThresholdMax;
    tnames.FindAnimVariationHandle(m_AnimHandle, name);
    m_Flags = 0;
    m_bSeekFullMoveCycles = false;
    m_CompanionEntryTo = -1;
    m_CycleCorrectionSpeed = 0.05f;
    return this;
}

// 0x001a7d3c: Locomotion::ZEntry::SetFlags (20 bytes)
Locomotion::ZEntry *Locomotion::ZEntry::SetFlags(char flags) {
    m_Flags = flags;
    return this;
}

// 0x001a7d50: Locomotion::ZEntry::SetCompanionEntryTo (20 bytes)
Locomotion::ZEntry *Locomotion::ZEntry::SetCompanionEntryTo(char index) {
    m_CompanionEntryTo = index;
    return this;
}

// 0x001a7d64: Locomotion::ZEntry::SeekFullMoveCycles (32 bytes)
Locomotion::ZEntry *Locomotion::ZEntry::SeekFullMoveCycles(bool value) {
    m_bSeekFullMoveCycles = value;
    return this;
}

// 0x001a7d84: Locomotion::ZEntry::SetCycleCorrectionSpeed (12 bytes)
Locomotion::ZEntry *Locomotion::ZEntry::SetCycleCorrectionSpeed(float value) {
    m_CycleCorrectionSpeed = value;
    return this;
}

// 0x001a7d90: Locomotion::ZTransition::ZTransition (60 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
Locomotion::ZTransition::ZTransition() {
    m_Sub[0] = 0;
    m_SubCount = 0;
    m_Transition[0] = -1;
    m_Transition[1] = -1;
    m_Direction[0] = 0.0f;
    m_Direction[1] = 1.0f;
    m_BlendInFromPhase = 0.0f;
    m_BlendOutToPhase = 0.0f;
    m_QuickStartFramePct = 0.0f;
    m_UseGroundAnimFully = false;
}
#endif

// 0x001a7dcc: Locomotion::ZTransition::addSubTransition (184 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
int Locomotion::ZTransition::addSubTransition(ZAnimTemplatesNames &tnames, const char *name) {
    int index = m_SubCount;
    if (index >= 1) {
        return -1;
    }
    m_SubCount++;
    m_Sub[index] = new ZSubTransition;
    m_Sub[index]->m_AnimHandle.iIndex = -1;
    tnames.FindAnimVariationHandle(m_Sub[index]->m_AnimHandle, name);
    m_Sub[index]->m_StartFramePct = 0.0f;
    m_Sub[index]->m_EndFramePct = 1.0f;
    m_Sub[index]->m_Mirrored = false;
    m_Sub[index]->m_BlendFrames = -1.0f;
    return index;
}
#endif

// 0x001a7e84: Locomotion::ZTransition::Init (168 bytes)
Locomotion::ZTransition *Locomotion::ZTransition::Init(ZAnimTemplatesNames &tnames, int iFrom, int iTo, const char *name, float newDirX, float newDirY) {
    m_Transition[0] = iFrom;
    m_Transition[1] = iTo;
    m_SubCount = 0;
    addSubTransition(tnames, name);
    m_Direction[0] = newDirX;
    m_Direction[1] = newDirY;
    float l = ZSqrt(m_Direction[0] * m_Direction[0] + m_Direction[1] * m_Direction[1]);
    if (l != 0.0f) {
        float invLength = 1.0f / l;
        m_Direction[0] *= invLength;
        m_Direction[1] *= invLength;
    }
    m_BlendInFromPhase = 0.0f;
    m_BlendOutToPhase = 0.0f;
    m_QuickStartFramePct = 0.0f;
    return this;
}

// 0x001a7f2c: Locomotion::ZTransition::Init (28 bytes)
Locomotion::ZTransition *Locomotion::ZTransition::Init(ZAnimTemplatesNames &tnames, int iFrom, int iTo, const char *name, const float *newDir) {
    return Init(tnames, iFrom, iTo, name, newDir[0], newDir[1]);
}

// 0x001a7f48: Locomotion::ZTransition::SetBlendIn (12 bytes)
Locomotion::ZTransition *Locomotion::ZTransition::SetBlendIn(float blendInPct) {
    m_BlendInFromPhase = blendInPct;
    return this;
}

// 0x001a7f54: Locomotion::ZTransition::SetBlendOut (32 bytes)
Locomotion::ZTransition *Locomotion::ZTransition::SetBlendOut(float blendOutAtPct, float blendOutToPct) {
    if (m_SubCount > 0) {
        m_Sub[0]->m_EndFramePct = blendOutAtPct;
        m_BlendOutToPhase = blendOutToPct;
    }
    return this;
}

// 0x001a7f74: Locomotion::ZTransition::SetManualAnimStart (12 bytes)
Locomotion::ZTransition *Locomotion::ZTransition::SetManualAnimStart(float startPct) {
    m_QuickStartFramePct = startPct;
    return this;
}

// 0x001a7f80: Locomotion::ZTransition::SetMirrored (32 bytes)
Locomotion::ZTransition *Locomotion::ZTransition::SetMirrored(bool mirror) {
    if (m_SubCount > 0) {
        m_Sub[0]->m_Mirrored = mirror;
    }
    return this;
}

// 0x001a7fa0: Locomotion::ZState::ApproachSpeed (8 bytes)
float Locomotion::ZState::ApproachSpeed(ZActor *) {
    return 0.0f;
}

// 0x001a7fa8: Locomotion::ZState::ApproachDirection (8 bytes)
float Locomotion::ZState::ApproachDirection(ZActor *, float *) {
    return 0.0f;
}

// 0x001a7fb0: Locomotion::ZFollowPath::Initialize (8 bytes)
void Locomotion::ZFollowPath::Initialize() {}

// 0x001a7fb8: Locomotion::ZFollowPath::SetBoidTargets (300 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void Locomotion::ZFollowPath::SetBoidTargets(ZActor *pActor, int iQuePos) {
    int lastIndex = pActor->m_ProgramQue[iQuePos].m_EndIndex;
    for (int target = 0; target < 2; target++) {
        int vertex = pActor->m_iNextPathTarget + target;
        float normal[3];
        float position[3];
        pActor->m_Path.GetPosition(vertex, position);
        if (!pActor->m_Path.GetNormal(vertex, normal)) {
            vsetzero(normal);
        }
        float remaining = pActor->m_Path.GetDistanceFromStart(lastIndex) - pActor->m_Path.GetDistanceFromStart(vertex);
        bool isEndPoint = vertex == lastIndex;
        pActor->m_pkBoid->SetTarget(position, normal, remaining, isEndPoint);
        if (target == 0 && isEndPoint) {
            pActor->m_pkBoid->SetTarget();
            break;
        }
    }
    pActor->m_pkBoid->SetPathRemaining(pActor->m_Path.GetCost() - pActor->m_Path.GetDistanceFromStart(lastIndex));
}
#endif

// 0x001a80e4: Locomotion::ZFollowPath::ReleaseControl (76 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool Locomotion::ZFollowPath::ReleaseControl(ZActor *pActor, bool bForce) {
    if (!bForce && pActor->m_pkBoid->Remaining() < 0.5f) {
        return true;
    }
    return bForce;
}
#endif

// 0x001a8130: Locomotion::ZFollowPath::TakeControl (356 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool Locomotion::ZFollowPath::TakeControl(ZActor *pActor, bool bForce) {
    if (bForce) {
        for (int c = 0; c < 4; c++) {
            if (pActor->GetAnimationModel()->m_ActiveAnims[c].mode & Animation::eFromLocomotionSystem) {
                continue;
            }
            int mode = pActor->GetAnimationModel()->m_ActiveAnims[c].mode & Animation::ePlayMode;
            if ((mode == Animation::eOnce || mode == Animation::eLoop) && (pActor->GetAnimationModel()->m_ActiveAnims[c].mode & Animation::eMoveGround)) {
                pActor->GetAnimationModel()->m_ActiveAnims[c].Destroy(true);
                pActor->GetAnimationModel()->m_ActiveAnims[c].mode = 0;
            }
        }
        ProgramQueEntry &entry = pActor->m_ProgramQue[pActor->m_iQuePos + 1];
        pActor->m_iNextPathTarget = entry.m_StartIndex;
        if (pActor->m_iNextPathTarget < entry.m_EndIndex) {
            V3 pathFirstPos;
            pActor->m_Path.GetPosition(pActor->m_iNextPathTarget, pathFirstPos);
            if (vdist2d(pathFirstPos, pActor->m_pkBoid->m_kPosition.v) <= 1.0f) {
                pActor->m_iNextPathTarget++;
            }
        }
        SetBoidTargets(pActor, pActor->m_iQuePos + 1);
        pActor->m_pkBoid->m_eState = ::eFollowPath;
        pActor->m_MoveSetBindings.m_MoveSpeed = pActor->m_MoveSetBindings.m_PreferredSpeed;
        int8 action = pActor->m_Action[0];
        if (action != Locomotion::eFollowPath && action != Locomotion::eIdle) {
            pActor->m_Locomotion.m_LocomotionSetEntry = -1;
            pActor->m_Locomotion.m_LocomotionSetTransition = -1;
        }
    }
    return bForce;
}

// 0x001a8294: Locomotion::ZFollowPath::UpdatePosition (752 bytes)
void Locomotion::ZFollowPath::UpdatePosition(ZActor *pActor, float fDeltaTime) {
    int bOnScreen = pActor->m_pBaseGeom->IsInDrawList();
    if (!pActor->flags.bits.m_bPositionLock) {
        if (pActor->m_Path.GetSize() > 0) {
            if (pActor->m_pkBoid->PathEndsInObstacle()) {
                pActor->CancelPathWhenPossible();
            } else {
                bool bDone = false;
                do {
                    switch (pActor->m_pkBoid->TargetState()) {
                    case eUnreachable:
                        pActor->MoveToPosition(pActor->m_vEndPos, pActor->flags.bits.m_bUseEndDir ? pActor->m_vEndDir : 0);
                        bDone = true;
                        break;
                    case eReached:
                        bDone = true;
                        break;
                    case eInRoute:
                        bDone = true;
                        break;
                    case eSkipped:
                        if (pActor->m_iNextPathTarget < pActor->m_ProgramQue[pActor->m_iQuePos].m_EndIndex) {
                            pActor->m_iNextPathTarget++;
                            SetBoidTargets(pActor, pActor->m_iQuePos);
                        }
                        break;
                    }
                } while (!bDone);
                V3 vCurPos;
                V3 vCurDir;
                M33 mCurMat;
                V3 vNewPos;
                V3 vNewDir;
                pActor->GetActorRootTM(mCurMat, vCurPos);
                vneg(vCurDir, mCurMat);
                v3copy(vNewDir, vCurDir);
                v3copy(vNewPos, vCurPos);
                float fEndSpeed = 0.0f;
                int8 action = pActor->m_Action[1];
                if (action != Locomotion::eNone) {
                    fEndSpeed = Locomotion::ZStates::m_States[action]->ApproachSpeed(pActor);
                }
                if (pActor->flags.bits.m_bDontStop) {
                    fEndSpeed = pActor->m_MoveSetBindings.m_MoveSpeed * pActor->m_fMoveSpeedMultiplier;
                }
                pActor->m_pkBoid->m_fEndSpeed = fEndSpeed;
                V2 vEndDir = { 0.0f, 0.0f };
                if (pActor->flags.bits.m_bUseEndDir && pActor->m_ProgramQue[pActor->m_iQuePos].m_EndIndex == pActor->m_Path.GetSize() - 1) {
                    vEndDir[0] = pActor->m_vEndDir[0];
                    vEndDir[1] = pActor->m_vEndDir[2];
                }
                v2copy(pActor->m_pkBoid->m_vEndDir, vEndDir);
                if (pActor->m_Path.GetSize() > 0) {
                    pActor->m_pkBoid->m_eState = ::eFollowPath;
                } else {
                    pActor->m_pkBoid->m_eState = ePassivePushable;
                }
                v3copy(vNewPos, pActor->m_pkBoid->m_Tracker.v);
                if (bOnScreen) {
                    pActor->LocoFromMotion(vCurPos, vCurDir, vNewPos, vNewDir, fDeltaTime != 0.0f, -1.0f);
                } else {
                    pActor->LocoFromMotionOffScreen(fDeltaTime);
                }
            }
        }
    }
}
#endif

// 0x001a8584: Locomotion::ZDead::TakeControl (36 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool Locomotion::ZDead::TakeControl(ZActor *pActor, bool bForce) {
    if (bForce) {
        pActor->m_Locomotion.m_CurrentAnim = 0;
        pActor->m_pkBoid->m_eState = eSoftObstacle;
    }
    return bForce;
}
#endif

// 0x001a85a8: Locomotion::ZDead::UpdatePosition (16 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void Locomotion::ZDead::UpdatePosition(ZActor *pActor, float) {
    pActor->m_pkBoid->m_eState = eSoftObstacle;
}
#endif

// 0x001a85b8: Locomotion::ZWounded::UpdatePosition (20 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void Locomotion::ZWounded::UpdatePosition(ZActor *pActor, float) {
    pActor->m_Locomotion.m_CurrentAnim = 0;
    pActor->m_pkBoid->m_eState = eSoftObstacle;
}
#endif

// 0x001a85cc: Locomotion::ZSpecialLink::TakeControl (8 bytes)
bool Locomotion::ZSpecialLink::TakeControl(ZActor *, bool) { return false; }

// 0x001a85d4: Locomotion::ZSpecialLink::ReleaseControl (12 bytes)
bool Locomotion::ZSpecialLink::ReleaseControl(ZActor *, bool bForce) {
    return bForce;
}

// 0x001a85e0: Locomotion::ZSpecialLink::UpdatePosition (8 bytes)
void Locomotion::ZSpecialLink::UpdatePosition(ZActor *, float) {}

// 0x001a85e8: Locomotion::ZIdle::TakeControl (100 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool Locomotion::ZIdle::TakeControl(ZActor *pActor, bool bForce) {
    if (bForce && !pActor->flags.bits.m_bPositionLock) {
        ZLocomotionState::ELocomotionState state = pActor->m_Locomotion.bits.m_State;
        if (state == ZLocomotionState::LOCOSTATE_ACTIVEANIM || state == ZLocomotionState::LOCOSTATE_MANUALANIM) {
            pActor->RestartLocomotionSystem();
        }
    }
    return bForce;
}
#endif

// 0x001a864c: Locomotion::ZIdle::ReleaseControl (12 bytes)
bool Locomotion::ZIdle::ReleaseControl(ZActor *, bool bForce) {
    return bForce;
}

// 0x001a8658: Locomotion::ZIdle::UpdatePosition (368 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void Locomotion::ZIdle::UpdatePosition(ZActor *pActor, float fDeltaTime) {
    if (pActor->flags.bits.m_bPositionLock) {
        return;
    }
    int bOnScreen = pActor->m_pBaseGeom->IsInDrawList();
    V3 vCurPos;
    V3 vCurDir;
    M33 mCurMat;
    V3 vNewPos;
    V3 vNewDir;
    pActor->GetActorRootTM(mCurMat, vCurPos);
    vneg(vCurDir, mCurMat);
    v3copy(vNewDir, vCurDir);
    v3copy(vNewPos, pActor->m_pkBoid->m_Tracker.v);
    if (vCurPos[0] != vNewPos[0] || vCurPos[2] != vNewPos[2]) {
        pActor->ShootIntoGroundRegularly(vNewPos, false, false, fDeltaTime);
    } else {
        vNewPos[1] = vCurPos[1];
    }
    pActor->m_pkBoid->m_Tracker.y = vNewPos[1];
    if (bOnScreen) {
        pActor->LocoFromMotion(vCurPos, vCurDir, vNewPos, vNewDir, false, fDeltaTime);
    } else {
        pActor->LocoFromMotionOffScreen(fDeltaTime);
    }
    pActor->m_pkBoid->m_eState = ePassivePushable;
}
#endif

// 0x001a87c8: Locomotion::ZFullBody::TakeControl (192 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool Locomotion::ZFullBody::TakeControl(ZActor *pActor, bool bForce) {
    if (bForce) {
        pActor->flags.bits.m_bPositionLock = true;
        if (pActor->flags.bits.m_bShootIntoGround && !pActor->IsInCutSequence()) {
            V3 vPos;
            v3copy(vPos, pActor->m_pkBoid->m_Tracker.v);
            pActor->ShootIntoGround(vPos, true, true);
            pActor->SetActorWorldPosition(vPos);
            pActor->m_pkBoid->m_Tracker.y = vPos[1];
        }
        pActor->m_Locomotion.m_CurrentAnim = 0;
    }
    return bForce;
}
#endif

// 0x001a8888: Locomotion::ZFullBody::ReleaseControl (92 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool Locomotion::ZFullBody::ReleaseControl(ZActor *pActor, bool bForce) {
    if (bForce) {
        bool performFullUpdate = g_PerformFullUpdate;
        g_PerformFullUpdate = true;
        UpdatePosition(pActor, 0.0f);
        g_PerformFullUpdate = performFullUpdate;
    }
    return bForce;
}
#endif

// 0x001a88e4: Locomotion::ZFullBody::UpdatePosition (640 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void Locomotion::ZFullBody::UpdatePosition(ZActor *pActor, float fDeltaTime) {
    V3 vCurPos;
    M33 mCurMat;
    V3 vNewPos;
    V3 vNewDir;
    if (g_PerformFullUpdate) {
        pActor->GetActorRootTM(mCurMat, vCurPos);
        vmmul(vNewPos, pActor->m_Ground._Pos, mCurMat);
        vadd(vNewPos, vCurPos);
        mmmul(mCurMat, pActor->m_Ground._Mat);
        v3copy(vNewDir, mCurMat);
    } else {
        pActor->GetActorRootTM(mCurMat, vCurPos);
        v3copy(vNewPos, vCurPos);
    }
    bool shotIntoGround = false;
    bool bElevator = pActor->IsInElevator();
    if (pActor->flags.bits.m_bShootIntoGroundInFullbody || bElevator) {
        if (!pActor->IsRagdollActive()) {
            pActor->ShootIntoGroundRegularly(vNewPos, true, true, fDeltaTime);
            shotIntoGround = true;
        }
    }
    if (g_PerformFullUpdate) {
        pActor->m_pkBoid->MovePosition(ZVector3f(vNewPos[0], vNewPos[1], vNewPos[2]));
    } else {
        pActor->m_pkBoid->m_Tracker = ZVector3f(vNewPos[0], vNewPos[1], vNewPos[2]);
    }
    if (pActor->m_pkBoid->m_eState != eInActive) {
        if (pActor->m_pBoneModify->IsRagdollActive()) {
            pActor->m_pkBoid->m_eState = eSoftObstacle;
        } else {
            pActor->m_pkBoid->m_eState = eControlled;
        }
        pActor->m_pkBoid->SetSpeed(0.0f);
    }
    if (g_PerformFullUpdate) {
        vNewDir[1] = 0.0f;
        vnorm(vNewDir);
        M33 mNewDir;
        createmat(mNewDir, vNewDir, 0);
        pActor->SetActorRootTM(mNewDir, vNewPos);
    } else if (shotIntoGround) {
        pActor->SetActorRootTM(mCurMat, vNewPos);
    }
}
#endif

// 0x001a8b64: Locomotion::ZSet::ZSet (180 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
Locomotion::ZSet::ZSet() {
    m_OpenDoorAnim.iIndex = -1;
    m_OpenDoubleDoorAnim.iIndex = -1;
    m_RunOpenDoorAnim.iIndex = -1;
    m_RunOpenDoubleDoorAnim.iIndex = -1;
    m_DefaultState = -1;
    m_AccelerationFactor = 1.0f;
    m_fTurnSpeed = 11.999999f;
    m_iEntries = 1;
    m_DecelerationFactor = 1.0f;
    m_iTransitions = 0;
}
#endif

// 0x001a8c18: Locomotion::ZSet::SetOpenDoorAnim (32 bytes)
void Locomotion::ZSet::SetOpenDoorAnim(ZAnimTemplatesNames &tnames, const char *name) {
    tnames.FindAnimVariationHandle(m_OpenDoorAnim, name);
}

// 0x001a8c38: Locomotion::ZSet::SetOpenDoubleDoorAnim (32 bytes)
void Locomotion::ZSet::SetOpenDoubleDoorAnim(ZAnimTemplatesNames &tnames, const char *name) {
    tnames.FindAnimVariationHandle(m_OpenDoubleDoorAnim, name);
}

// 0x001a8c58: Locomotion::ZSet::SetRunOpenDoorAnim (32 bytes)
void Locomotion::ZSet::SetRunOpenDoorAnim(ZAnimTemplatesNames &tnames, const char *name) {
    tnames.FindAnimVariationHandle(m_RunOpenDoorAnim, name);
}

// 0x001a8c78: Locomotion::ZSet::SetRunOpenDoubleDoorAnim (32 bytes)
void Locomotion::ZSet::SetRunOpenDoubleDoorAnim(ZAnimTemplatesNames &tnames, const char *name) {
    tnames.FindAnimVariationHandle(m_RunOpenDoubleDoorAnim, name);
}

// 0x001a8c98: ZActor::GetNumOfTransitions (28 bytes)
int ZActor::GetNumOfTransitions(int iSetNr) {
    return Locomotion::ZMoveSets::m_pSets[iSetNr]->m_iTransitions;
}

// 0x001a8cb4: ZActor::SetNumOfTransitions (28 bytes)
void ZActor::SetNumOfTransitions(int iSetNr, int nNum) {
    Locomotion::ZMoveSets::m_pSets[iSetNr]->m_iTransitions = nNum;
}

// 0x001a8cd0: __static_initialization_and_destruction_0 (1564 bytes)

// 0x001a92ec: global constructors keyed to g_lShowPath (28 bytes)

// 0x001a9308: global destructors keyed to g_lShowPath (28 bytes)

// 0x00443244: ISerializerStream::Exchange<char> (72 bytes)
#if !defined(OPENBLOOD_TARGET_PS2) && !defined(OPENBLOOD_HOST_TEST)
template void ISerializerStream::Exchange<char>(const char *, char &);
#endif

// 0x0044328c: PullToValue<float> (76 bytes)
template <class T> bool PullToValue(T &ResVal, const T SrcVal, const T DestVal, const T Delta) {
    bool bReached = false;
    if (SrcVal > DestVal) {
        ResVal = SrcVal - Delta;
        if (ResVal < DestVal) {
            ResVal = DestVal;
            bReached = true;
        }
    } else if (SrcVal < DestVal) {
        ResVal = SrcVal + Delta;
        if (ResVal > DestVal) {
            ResVal = DestVal;
            bReached = true;
        }
    } else {
        ResVal = DestVal;
        bReached = true;
    }
    return bReached;
}

#if !defined(OPENBLOOD_HOST_TEST)
template bool PullToValue<float>(float &, const float, const float, const float);
#endif

// 0x004432d8: PullToValue<float, int, float> (80 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
template <class T, class U, class V> bool PullToValue(T &Val, U DestVal, V Delta) {
    bool bReached = false;
    if (Val > DestVal) {
        Val -= Delta;
        if (Val < DestVal) {
            Val = DestVal;
            bReached = true;
        }
    } else if (Val < DestVal) {
        Val += Delta;
        if (Val > DestVal) {
            Val = DestVal;
            bReached = true;
        }
    } else {
        bReached = true;
    }
    return bReached;
}

template bool PullToValue<float, int, float>(float &, int, float);
#endif

// 0x00443328: PullToValue<float, float, float> (72 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
template bool PullToValue<float, float, float>(float &, float, float);
#endif

// 0x00443370: ZIKLNKOBJ::DisableControls (8 bytes)
void ZIKLNKOBJ::DisableControls() {
}

// 0x00443378: ZIKLNKOBJ::EnableControls (8 bytes)
void ZIKLNKOBJ::EnableControls() {
}

// 0x00443380: ZIKLNKOBJ::MakeFootPrint (8 bytes)
void ZIKLNKOBJ::MakeFootPrint(bool) {}

// 0x00443388: ZCTRLIKLNKOBJ::SetContactGeom (8 bytes)
void ZCTRLIKLNKOBJ::SetContactGeom(const REF rContactGeom) { m_rContactGeom = rContactGeom; }

// 0x00443390: ZCTRLIKLNKOBJ::CanOperateObject (8 bytes)
bool ZCTRLIKLNKOBJ::CanOperateObject(ZAction *, M33 *, V3 *, bool) {
    return false;
}

// 0x00443398: ZCTRLIKLNKOBJ::OperateObject (8 bytes)
void ZCTRLIKLNKOBJ::OperateObject(ZAction *) {}

// 0x004433a0: ZCTRLIKLNKOBJ::IsRunning (8 bytes)
bool ZCTRLIKLNKOBJ::IsRunning() const {
    return false;
}

// 0x004433a8: ZCTRLIKLNKOBJ::IsSneaking (8 bytes)
bool ZCTRLIKLNKOBJ::IsSneaking() const {
    return false;
}

// 0x004433b0: ZCTRLIKLNKOBJ::SetLightReceived (8 bytes)
void ZCTRLIKLNKOBJ::SetLightReceived(float fLightReceived) {
    m_fLightReceived = fLightReceived;
}

// 0x004433b8: ZCTRLIKLNKOBJ::LightReceived (8 bytes)
float ZCTRLIKLNKOBJ::LightReceived() const {
    return m_fLightReceived;
}

// 0x004433c0: ZCTRLIKLNKOBJ::ReducedSight (8 bytes)
bool ZCTRLIKLNKOBJ::ReducedSight(REF) { return false; }

// 0x004433c8: ZLNKWHANDS::OnBoidPushing (8 bytes)
void ZLNKWHANDS::OnBoidPushing(ZLNKWHANDS *) {}

// 0x004433d0: ZLNKWHANDS::OnBoidPushed (8 bytes)
void ZLNKWHANDS::OnBoidPushed(ZLNKWHANDS *) {}

// 0x004433d8: ZLNKWHANDS::ShowReloadAnim (8 bytes)
bool ZLNKWHANDS::ShowReloadAnim(ZItemWeapon *) const {
    return true;
}

// 0x004433e0: ZLNKWHANDS::ShowChamberAnim (8 bytes)
bool ZLNKWHANDS::ShowChamberAnim(ZItemWeapon *) const {
    return true;
}

// 0x004433e8: ZLNKWHANDS::OnlyVerticalAim (8 bytes)
bool ZLNKWHANDS::OnlyVerticalAim() const {
    return false;
}

// 0x004433f0: ZLNKWHANDS::DontAnimateAttachers (8 bytes)
int ZLNKWHANDS::DontAnimateAttachers() { return 0; }

// 0x004433f8: ZLNKWHANDS::GetAimTarget (24 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
REF ZLNKWHANDS::GetAimTarget() const {
    return m_AimTarget.Geom();
}
#endif

// 0x00443410: ZLNKWHANDS::GetDrawWeaponSpeed (80 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
float ZLNKWHANDS::GetDrawWeaponSpeed() {
    return g_pSysInterface->FRand(0, 0) * 0.4f + 0.8f;
}
#endif

// 0x00443460: ZLNKWHANDS::IsAiming (28 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
bool ZLNKWHANDS::IsAiming() const {
    return m_AimTarget.IsEnabled();
}
#endif

// 0x0044347c: ZLNKWHANDS::SetAimAnimPrc (8 bytes)
void ZLNKWHANDS::SetAimAnimPrc(float, float, float) {}

// 0x00443484: ZLNKWHANDS::SetHitAnimation (8 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZLNKWHANDS::SetHitAnimation(const char *szAnimName) { m_pszHitAnim = szAnimName; }
#endif

// 0x0044348c: ZLNKWHANDS::SetHitAnimHandle (12 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZLNKWHANDS::SetHitAnimHandle(ZAnimVariationHandle &handle) {
    m_HitAnimHandle = handle;
}
#endif

// 0x00443498: ZLNKWHANDS::GetRHand (12 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
ZIKHAND *ZLNKWHANDS::GetRHand() {
    return &m_RHand;
}
#endif

// 0x004434a4: ZLNKWHANDS::GetLHand (12 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
ZIKHAND *ZLNKWHANDS::GetLHand() {
    return &m_LHand;
}
#endif

// 0x004434b0: ZLNKWHANDS::GetNearItems (8 bytes)
REFTAB *ZLNKWHANDS::GetNearItems() const {
    return m_pNearItems;
}

// 0x004434b8: ZLNKWHANDS::GetDialog (16 bytes)
bool ZLNKWHANDS::GetDialog() const {
    return flags.bits.m_bDialog;
}

// 0x004434c8: ZLNKWHANDS::GetNearItems (8 bytes)
REFTAB *ZLNKWHANDS::GetNearItems() {
    return m_pNearItems;
}

// 0x004434d0: ZLNKWHANDS::IsFirstPersonCamera (8 bytes)
bool ZLNKWHANDS::IsFirstPersonCamera() const {
    return false;
}

// 0x004434d8: ZLNKWHANDS::GetCombatStrength (8 bytes)
float ZLNKWHANDS::GetCombatStrength() {
    return 0.0f;
}

// 0x004434e0: Locomotion::ZState::TakeControl (12 bytes)
bool Locomotion::ZState::TakeControl(ZActor *, bool bForce) {
    return bForce;
}

// 0x004434ec: Locomotion::ZState::ReleaseControl (12 bytes)
bool Locomotion::ZState::ReleaseControl(ZActor *, bool bForce) {
    return bForce;
}

// 0x004434f8: Locomotion::ZState::Interruptable (8 bytes)
bool Locomotion::ZState::Interruptable(ZActor *) { return true; }

// 0x00443500: Locomotion::ZState::Breakable (8 bytes)
bool Locomotion::ZState::Breakable(ZActor *) { return true; }

// 0x00443508: Locomotion::ZState::AnimEnd (8 bytes)
void Locomotion::ZState::AnimEnd(ZActor *, Animation::ActiveAnimation *) {}

// 0x00443510: Locomotion::ZState::Initialize (8 bytes)
void Locomotion::ZState::Initialize() {}

// 0x00443518: ZActor::GetProperties (12 bytes)
const ZPropertyInfo &ZActor::GetProperties() const {
    return Info;
}

// 0x00443524: ZActor::GetObjectId (12 bytes)
TypeID ZActor::GetObjectId() const {
    return m_Id;
}

// 0x00443530: ZActor::GetObjectIdAndMask (28 bytes)
void ZActor::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044354c: ZActor::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZActor::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00443558: ZActor::IsDead (32 bytes)
bool ZActor::IsDead() const {
    return GetActorState() == ACTORSTATE_DEAD;
}

// 0x00443578: ZActor::IsUnconscious (36 bytes)
bool ZActor::IsUnconscious() const {
    return GetActorState() == ACTORSTATE_UNCONSCIOUS;
}

// 0x0044359c: ZActor::IsAwake (36 bytes)
bool ZActor::IsAwake() const {
    return GetActorState() == ACTORSTATE_AWAKE;
}

// 0x004435c0: ZActor::IsSleeping (36 bytes)
bool ZActor::IsSleeping() const {
    return GetActorState() == ACTORSTATE_SLEEPING;
}

// 0x004435e4: ZActor::GetEndDir (12 bytes)
const V3 &ZActor::GetEndDir() const {
    return m_vEndDir;
}

// 0x00443610: ZActor::SetEndAction (16 bytes)
void ZActor::SetEndAction(char iAction) {
    m_iEndAction = iAction;
}

// 0x00443648: ZActor::SetPathFinderEnabled (32 bytes)
void ZActor::SetPathFinderEnabled(const bool bEnabled) {
    flags.bits.m_bPathFinderEnabled = bEnabled;
}

// 0x00443668: ZActor::GetKnockedOut (8 bytes)
bool ZActor::GetKnockedOut() const {
    return false;
}

// 0x00443678: ZActor::SetDisableIdleAnimation (32 bytes)
void ZActor::SetDisableIdleAnimation(bool bDisable) {
    flags.bits.m_bDisableIdleAnimation = bDisable;
}

// 0x00443698: ZActor::GetAudibleRoomList (8 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
REFTAB *ZActor::GetAudibleRoomList() { return m_pAudibleRoomList; }
#endif

// 0x004436a0: ZActor::IsSeeing (20 bytes)
bool ZActor::IsSeeing() const {
    return flags.bits.m_bIsSeeing;
}

// 0x004436b4: ZActor::SetSeeing (36 bytes)
void ZActor::SetSeeing(bool bIsSeeing) {
    flags.bits.m_bIsSeeing = bIsSeeing;
}

// 0x004436d8: ZActor::IsVisible (20 bytes)
bool ZActor::IsVisible() const {
    return flags.bits.m_bIsVisible;
}

// 0x004436ec: ZActor::SetVisible (36 bytes)
void ZActor::SetVisible(bool bVisible) {
    flags.bits.m_bIsVisible = bVisible;
}

// 0x00443710: ZActor::WantToLookAt (8 bytes)
bool ZActor::WantToLookAt(ZGEOM *, uint8) {
    return true;
}

// 0x00443718: ZActor::VerifyPlayerVisible (8 bytes)
bool ZActor::VerifyPlayerVisible() { return true; }

// 0x00443720: ZActor::ShootIntoGroundCallback (8 bytes)
void ZActor::ShootIntoGroundCallback(SExtendedImpactInfo *) {}

// 0x00443728: LocomotionInfo::LocomotionInfo (188 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
LocomotionInfo::LocomotionInfo() {
    float &fTime = fDeltaTime;
    fTime = 0.0f;
    currentSpeed = 0.0f;
    currentDir[0] = 0.0f;
    stateChangeCount = 0;
    allowActiveAnims = true;
    allowActiveAnimsBase = true;
    beingPushed = false;
    currentDir[1] = 0.0f;
    currentAcc[0] = 0.0f;
    currentAcc[1] = 0.0f;
    wantedSpeed = 0.0f;
    wantedDir[0] = 0.0f;
    wantedDir[1] = 0.0f;
    nextSpeed = 0.0f;
    nextDir[0] = 0.0f;
    nextDir[1] = 0.0f;
    distanceToMotionChange = 0.0f;
    directLineToWaypoint = false;
    stairsMode = 0;
    vreset(actorPos);
    mreset(actorMat);
    dirToTarget[0] = 0.0f;
    dirToTarget[1] = 0.0f;
    locomotionSet = 0;
    secondsToTransfer = 0.0f;
    animationSpeedMultiplier = 1.0f;
    rotationModifier = 0.0f;
    skipFramePctIncrease = false;
}
#endif

// 0x004437e4: ZGeomValidator<ZActor>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZActor>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004437f8: ZFactoryProducer<ZActor>::Create (72 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
template ZGEOM *ZFactoryProducer<ZActor>::Create(ZGEOMCLASSINFO &);
#endif

// 0x00443840: znew_placement<ZActor, char const*, ZBaseGeom*> (48 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
template ZActor *znew_placement<ZActor, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
#endif

