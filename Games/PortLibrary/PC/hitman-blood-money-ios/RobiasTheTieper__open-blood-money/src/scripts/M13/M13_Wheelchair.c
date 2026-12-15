#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Basefunc.h"

#define M13_WHEELCHAIR_VARIABLES \
    ALLLEVELS_BASEFUNC_VARIABLES \
    REF notificationArea; \
    REF notificationReceiver;

typedef struct {
    M13_WHEELCHAIR_VARIABLES
} M13_Wheelchair_Variables;
typedef char check_m13_wheelchair_variables[(sizeof(void *) != 4 || sizeof(M13_Wheelchair_Variables) == 0x184) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 target;
    u8 turnResult;
    u8 unknown19[2];
    u8 unknown1B;
} M13_Wheelchair_WalkToLocationThenFollowPath_Frame;
typedef char check_m13_wheelchair_walktolocationthenfollowpath_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchair_WalkToLocationThenFollowPath_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    u8 turnResult;
    u8 unknown21[2];
    u8 unknown23;
} M13_Wheelchair_WalkToPositionThenFollowPath_Frame;
typedef char check_m13_wheelchair_walktopositionthenfollowpath_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchair_WalkToPositionThenFollowPath_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 fastTurn;
    u8 unknown15[3];
    f32 targetAngle;
    f32 turnedAngle;
    f32 deltaTime;
    f32 direction;
    f32 time;
    f32 stepAngle;
    f32 turnSpeed;
} M13_Wheelchair_TurnActorByAngle_Frame;
typedef char check_m13_wheelchair_turnactorbyangle_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchair_TurnActorByAngle_Frame) == 0x34) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DeadState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayWaitingIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitOneSecond_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DragAmbientState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FindBestCoverFromPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResolveAnimationId_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitUntilDizzyState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_F22_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartHurtReaction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PerformWaypointAction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_HandleDeath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PrepareForDeath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_InitializeFollowPath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ArriveAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToHit_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_UseAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_CheckWaypointUsable_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayHitReaction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectRunning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Basefunc;
extern const STATECONTROLLER Alllevels_Basefunc_root;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const STATECONTROLLER Alllevels_Basefunc_state11;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_CopyActorToReference_fc;
extern const STATECONTROLLER Alllevels_Basefunc_UnconsciousState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToThreateningPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Basefunc_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M13_Wheelchair_ActorPushedState_run_fc;
const STATECONTROLLER M13_Wheelchair_ActorPushedState;
const FUNCTIONCONTROLLER M13_Wheelchair_root_enter_fc;
const FUNCTIONCONTROLLER M13_Wheelchair_state2_run_fc;
const STATECONTROLLER M13_Wheelchair_state2;
const FUNCTIONCONTROLLER M13_Wheelchair_FollowPathState_run_fc;
const STATECONTROLLER M13_Wheelchair_FollowPathState;
const FUNCTIONCONTROLLER M13_Wheelchair_WalkToPositionThenFollowPath_fc;
const FUNCTIONCONTROLLER M13_Wheelchair_WalkToLocationThenFollowPath_fc;
const FUNCTIONCONTROLLER M13_Wheelchair_root_run_fc;
const STATECONTROLLER M13_Wheelchair_root;
const FUNCTIONCONTROLLER M13_Wheelchair_TurnActorByAngle_fc;
void M13_Wheelchair_ActorPushedState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_ActorPushedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Wheelchair_ActorPushedState_run(ScriptState *pSS);
f32 M13_Wheelchair_root_enter(ScriptState *pSS);
void M13_Wheelchair_Imports(ScriptState *pSS);
f32 M13_Wheelchair_state2_run(ScriptState *pSS);
void M13_Wheelchair_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_on_pathcanceled(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_on_patherror(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_on_walktoposcommand(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchair_on_walktorefcommand(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Wheelchair_FollowPathState_run(ScriptState *pSS);
f32 M13_Wheelchair_WalkToPositionThenFollowPath(ScriptState *pSS);
f32 M13_Wheelchair_WalkToLocationThenFollowPath(ScriptState *pSS);
void M13_Wheelchair_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Wheelchair_root_run(ScriptState *pSS);
void M13_Wheelchair_StaticImports(ScriptState *pSS);
void M13_Wheelchair_Initialize(void);
f32 M13_Wheelchair_TurnActorByAngle(ScriptState *pSS);
void M13_Wheelchair_UnpackResources(ScriptState *pSS);
void M13_Wheelchair_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M13_Wheelchair_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Perceptionconverter_EnterIdle_fc,
    &Alllevels_Perceptionconverter_ReactToInterestingPerception_fc,
    &Alllevels_Perceptionconverter_ReactToStrangePerception_fc,
    &Alllevels_Perceptionconverter_ReactToSuspiciousPerception_fc,
    &Alllevels_Perceptionconverter_ReactToThreateningPerception_fc,
    &Alllevels_Perceptionconverter_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_F13_fc,
    &Alllevels_Perceptionconverter_FilterPerceptionEvent_fc,
    &Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc,
    &Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc,
    &Alllevels_Basefunc_StopMovement_fc,
    &Alllevels_Basefunc_SetPathFollowerWaypointList_fc,
    &Alllevels_Basefunc_PlayWaitingIdle_fc,
    &Alllevels_Basefunc_WalkToLocation_fc,
    &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc,
    &Alllevels_Basefunc_F22_fc,
    &Alllevels_Basefunc_WalkToPosition_fc,
    &Alllevels_Basefunc_FollowObjectWalking_fc,
    &Alllevels_Basefunc_WalkToOffsetFromObject_fc,
    &Alllevels_Basefunc_RunToLocation_fc,
    &Alllevels_Basefunc_FollowObjectRunning_fc,
    &Alllevels_Basefunc_RunToPosition_fc,
    &Alllevels_Basefunc_WalkToPositionAndFace_fc,
    &Alllevels_Basefunc_RunToObjectRelativePosition_fc,
    &Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc,
    &Alllevels_Basefunc_ResolveAnimationId_fc,
    &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc,
    &Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc,
    &Alllevels_Basefunc_TryPlayAnimationSegment_fc,
    &Alllevels_Basefunc_PlayIdleAnimationSegment_fc,
    &Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc,
    &Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc,
    &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc,
    &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc,
    &Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc,
    &Alllevels_Basefunc_PlayScriptUbAnimation_fc,
    &Alllevels_Basefunc_StopScriptUbAnimation_fc,
    &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc,
    &Alllevels_Basefunc_ResetScriptUbAnimation_fc,
    &Alllevels_Basefunc_WaitForAnimationToEnd_fc,
    &Alllevels_Basefunc_PlayAnimationWithHandTarget_fc,
    &Alllevels_Basefunc_FetchLevelCoverList_fc,
    &Alllevels_Basefunc_FindBestCoverFromPosition_fc,
    &Alllevels_Basefunc_CopyActorToReference_fc,
    &Alllevels_Basefunc_WaitOneSecond_fc,
    &Alllevels_Basefunc_CheckWaypointUsable_fc,
    &Alllevels_Basefunc_InitializeFollowPath_fc,
    &Alllevels_Basefunc_ArriveAtWaypoint_fc,
    &Alllevels_Basefunc_PerformWaypointAction_fc,
    &Alllevels_Basefunc_UseAtWaypoint_fc,
    &Alllevels_Basefunc_StartInfectionCountdown_fc,
    &Alllevels_Basefunc_ReactToDamageStatus_fc,
    &Alllevels_Basefunc_ReactToHit_fc,
    &Alllevels_Basefunc_EnterNearDeathState_fc,
    &Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc,
    &Alllevels_Basefunc_PlayHitReaction_fc,
    &Alllevels_Basefunc_ApplyDamage_fc,
    &Alllevels_Basefunc_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Basefunc_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &M13_Wheelchair_TurnActorByAngle_fc,
    &M13_Wheelchair_WalkToLocationThenFollowPath_fc,
};
enum {
    VSlot_WalkToLocation = 20,
    VSlot_WalkToPosition = 23
};
static const STATECONTROLLER *const M13_Wheelchair_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Basefunc_UnconsciousState,
    &Alllevels_Basefunc_DeadState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &M13_Wheelchair_FollowPathState,
};
const FUNCTIONCONTROLLER M13_Wheelchair_ActorPushedState_run_fc = { M13_Wheelchair_ActorPushedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchair_root_enter_fc = { M13_Wheelchair_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchair_state2_run_fc = { M13_Wheelchair_state2_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchair_FollowPathState_run_fc = { M13_Wheelchair_FollowPathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchair_WalkToPositionThenFollowPath_fc = { M13_Wheelchair_WalkToPositionThenFollowPath, sizeof(M13_Wheelchair_WalkToPositionThenFollowPath_Frame), SC_LOCALS_SIZE(M13_Wheelchair_WalkToPositionThenFollowPath_Frame, unknown23), 0 };
const FUNCTIONCONTROLLER M13_Wheelchair_WalkToLocationThenFollowPath_fc = { M13_Wheelchair_WalkToLocationThenFollowPath, sizeof(M13_Wheelchair_WalkToLocationThenFollowPath_Frame), SC_LOCALS_SIZE(M13_Wheelchair_WalkToLocationThenFollowPath_Frame, unknown1B), 0 };
const FUNCTIONCONTROLLER M13_Wheelchair_root_run_fc = { M13_Wheelchair_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchair_TurnActorByAngle_fc = { M13_Wheelchair_TurnActorByAngle, sizeof(M13_Wheelchair_TurnActorByAngle_Frame), SC_LOCALS_SIZE(M13_Wheelchair_TurnActorByAngle_Frame, turnedAngle), 0 };
const STATECONTROLLER M13_Wheelchair_root = { &M13_Wheelchair_root_run_fc, &M13_Wheelchair_root_enter_fc, 0, 0, M13_Wheelchair_functions, 1, 3, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER M13_Wheelchair_ActorPushedState = { &M13_Wheelchair_ActorPushedState_run_fc, 0, 0, M13_Wheelchair_ActorPushedState_messages, M13_Wheelchair_functions, 2, 3, &M13_Wheelchair_root, 0 };
const STATECONTROLLER M13_Wheelchair_state2 = { &M13_Wheelchair_state2_run_fc, 0, 0, 0, M13_Wheelchair_functions, 2, 3, &M13_Wheelchair_root, 0 };
const STATECONTROLLER M13_Wheelchair_FollowPathState = { &M13_Wheelchair_FollowPathState_run_fc, 0, 0, 0, M13_Wheelchair_functions, 2, 3, &M13_Wheelchair_root, 0 };
static const SCRIPTIMPORT M13_Wheelchair_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M13_Wheelchair_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M13_Wheelchair = {
    "M13_Wheelchair",
    sizeof(M13_Wheelchair_Variables),
    sizeof(Alllevels_Basefunc_StateVariables),
    &M13_Wheelchair_root,
    &__ob_script_Alllevels_Basefunc,
    M13_Wheelchair_virtual_states,
    M13_Wheelchair_ProcessMessage,
    M13_Wheelchair_Initialize,
    M13_Wheelchair_statics,
    M13_Wheelchair_Imports,
    M13_Wheelchair_StaticImports,
    M13_Wheelchair_UnpackResources,
    M13_Wheelchair_UnpackStaticResources,
    M13_Wheelchair_properties
};

void M13_Wheelchair_ActorPushedState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M13_Wheelchair_ActorPushedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    M13_Wheelchair_ActorPushedState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M13_Wheelchair_ActorPushedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return SC_SUSPEND;
    case 2:
        pSS->m_Flags |= SC_NO_MESSAGES;
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M13_Wheelchair_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Disableragdollanddieanim(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Userigidbodyonpush(pSS->m_rThis, 1);
        ScriptImports.Zhm3Actor__Setactorspecies(pSS->m_rThis, 4);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Wheelchair_Imports(ScriptState *pSS) {
    M13_Wheelchair_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Basefunc_Imports(pSS);
    SF.Input(&pScriptVariables->notificationReceiver, sizeof(pScriptVariables->notificationReceiver));
    SF.Input(&pScriptVariables->notificationArea, sizeof(pScriptVariables->notificationArea));
}

f32 M13_Wheelchair_state2_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 1000.0f;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M13_Wheelchair_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const M13_Wheelchair_Variables *variables = pSS->m_pScriptVariables;
    const ScriptActorDamage *damage = pData;
    v3 hitPosition;
    hitPosition.x = damage->vhitlocationx;
    hitPosition.y = damage->vhitlocationy;
    hitPosition.z = damage->vhitlocationz;

    if (ScriptImports.Scene__Isposinsidebox(variables->notificationArea, &hitPosition)) {
        SF.SendCommand(variables->notificationReceiver, msg, pData, pSS->m_rThis);
    }
}

void M13_Wheelchair_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M13_Wheelchair_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Zactor__Setupdateposition(pSS->m_rThis, 0);
    SF.SendCommand(pScriptVariables->notificationReceiver, MSG_actorpushed, NULL, pSS->m_rThis);
    if (pScriptVariables->pathStatus == 0) {
        pScriptVariables->pathStatus = 3;
        pScriptVariables->runToPositionActive = 0;
        SF.SendCommand(pScriptVariables->notificationReceiver, MSG_pathcanceled, NULL, pSS->m_rThis);
        ScriptImports.Zactor__Stoppath(pSS->m_rThis);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Wheelchair_ActorPushedState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Wheelchair_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M13_Wheelchair_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Zactor__Setupdateposition(pSS->m_rThis, 0);
    SF.SendCommand(pScriptVariables->notificationReceiver, MSG_actorpushedfalling, NULL, pSS->m_rThis);
    if (pScriptVariables->pathStatus == 0) {
        pScriptVariables->pathStatus = 3;
        pScriptVariables->runToPositionActive = 0;
        SF.SendCommand(pScriptVariables->notificationReceiver, MSG_pathcanceled, NULL, pSS->m_rThis);
        ScriptImports.Zactor__Stoppath(pSS->m_rThis);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Wheelchair_ActorPushedState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Wheelchair_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M13_Wheelchair_on_pathcanceled(ScriptState *pSS, ZMSG msg, void *pData) {
    M13_Wheelchair_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathStatus = 3;
    pScriptVariables->runToPositionActive = 0;
    SF.SendCommand(pScriptVariables->notificationReceiver, MSG_pathcanceled, NULL, pSS->m_rThis);
    ScriptImports.Zactor__Stoppath(pSS->m_rThis);
}

void M13_Wheelchair_on_patherror(ScriptState *pSS, ZMSG msg, void *pData) {
    M13_Wheelchair_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathStatus = 1;
    pScriptVariables->runToPositionActive = 0;
    SF.SendCommand(pScriptVariables->notificationReceiver, MSG_patherror, NULL, pSS->m_rThis);
}

void M13_Wheelchair_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData) {
    M13_Wheelchair_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathStatus = 2;
    pScriptVariables->runToPositionActive = 0;
    SF.SendCommand(pScriptVariables->notificationReceiver, MSG_pathnotify, NULL, pSS->m_rThis);
    SF.SendCommand(pScriptVariables->notificationReceiver, MSG_pathfinished, NULL, pSS->m_rThis);
}

void M13_Wheelchair_on_walktoposcommand(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_walktoposcommand_Payload *payload = pData;
    M13_Wheelchair_WalkToPositionThenFollowPath_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M13_Wheelchair_WalkToPositionThenFollowPath_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->positionX = payload->positionX;
    callFrame->positionY = payload->positionY;
    callFrame->positionZ = payload->positionZ;
    __ob_rt_call_any(pSS, &callFrame->header, 3, &M13_Wheelchair_WalkToPositionThenFollowPath_fc);
    SF.Free(callFrame);
}

void M13_Wheelchair_on_walktorefcommand(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_walktorefcommand_Payload *payload = pData;
    M13_Wheelchair_WalkToLocationThenFollowPath_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M13_Wheelchair_WalkToLocationThenFollowPath_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M13_Wheelchair_WalkToLocationThenFollowPath_Frame *)callFrame)->target = payload->followTarget;
    __ob_rt_call_any(pSS, &callFrame->header, 4, &M13_Wheelchair_WalkToLocationThenFollowPath_fc);
    SF.Free(callFrame);
}

f32 M13_Wheelchair_FollowPathState_run(ScriptState *pSS) {
    enum { PathInProgress = 0 };
    const f32 waitForEvent = SC_YIELD;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Wheelchair_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
    case 2:
        if (variables->pathStatus == PathInProgress && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 2;
            return waitForEvent;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Wheelchair_state2;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M13_Wheelchair_WalkToPositionThenFollowPath(ScriptState *pSS) {
    Alllevels_Basefunc_WalkToPosition_Frame *next;
    Alllevels_Basefunc_WalkToPosition_Frame *next2;
    LocalVarEntry *pFrame;
    M13_Wheelchair_WalkToPositionThenFollowPath_Frame *frame;
    const volatile M13_Wheelchair_WalkToPositionThenFollowPath_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Wheelchair_WalkToPositionThenFollowPath_Frame *)pFrame;
    vframe = (const volatile M13_Wheelchair_WalkToPositionThenFollowPath_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (Alllevels_Basefunc_WalkToPosition_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next2->destination.x = vframe->positionX;
        *(s32 *)&next2->destination.y = vframe->positionY;
        *(s32 *)&next2->destination.z = vframe->positionZ;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_WalkToPosition_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | (*(u8 *)&next->frameFlags & 1);
        ((ScriptStateChangeArguments *)next)->target = &M13_Wheelchair_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchair_WalkToLocationThenFollowPath(ScriptState *pSS) {
    Alllevels_Basefunc_WalkToLocation_Frame *next;
    LocalVarEntry *pFrame;
    M13_Wheelchair_WalkToLocationThenFollowPath_Frame *frame;
    const volatile M13_Wheelchair_WalkToLocationThenFollowPath_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Wheelchair_WalkToLocationThenFollowPath_Frame *)pFrame;
    vframe = (const volatile M13_Wheelchair_WalkToLocationThenFollowPath_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Basefunc_WalkToLocation_Frame *)pFrame->m_pNextVariables)->target = vframe->target;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_WalkToLocation_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | (next->frameFlags & 1);
        ((ScriptStateChangeArguments *)next)->target = &M13_Wheelchair_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Wheelchair_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_patherror:
        M13_Wheelchair_on_patherror(pSS, msg, pData);
        return;
    case MSG_pathcanceled:
        M13_Wheelchair_on_pathcanceled(pSS, msg, pData);
        return;
    case MSG_pathfinished:
        M13_Wheelchair_on_pathfinished(pSS, msg, pData);
        return;
    case MSG_actorpushed:
        M13_Wheelchair_on_actorpushed(pSS, msg, pData);
        return;
    case MSG_walktorefcommand:
        M13_Wheelchair_on_walktorefcommand(pSS, msg, pData);
        return;
    case MSG_walktoposcommand:
        M13_Wheelchair_on_walktoposcommand(pSS, msg, pData);
        return;
    case MSG_actorpushedfalling:
        M13_Wheelchair_on_actorpushedfalling(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M13_Wheelchair_on_actordamage(pSS, msg, pData);
        return;
    }
    M13_Wheelchair_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M13_Wheelchair_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M13_Wheelchair_root_enter_fc);
        return SC_CONTINUE;
    case 3:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    case 4:
        stateChangeFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = stateChangeFrame;
        if (stateChangeFrame == NULL) {
            pFrame->m_lFunctionIndex = 4;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pSS->m_Flags &= ~(SC_BLOCKS_ASYNC | SC_MESSAGE_CUE);
        pFrame->m_lFunctionIndex = 5;
        return 0.0f;
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_state11;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M13_Wheelchair_StaticImports(ScriptState *pSS) {
}

void M13_Wheelchair_Initialize(void) {
}

f32 M13_Wheelchair_TurnActorByAngle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M13_Wheelchair_TurnActorByAngle_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M13_Wheelchair_TurnActorByAngle_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->turnSpeed = 90.0f;
        vframe->direction = 1.0f;
        vframe->turnedAngle = 0.0f;
        if (vframe->fastTurn & 1) {
            vframe->turnSpeed = (f32)(2.0f * vframe->turnSpeed);
        }
        if (180.0f < vframe->targetAngle) {
            vframe->targetAngle = (f32)(360.0f - vframe->targetAngle);
            vframe->direction = -1.0f;
        }
        vframe->deltaTime = 0.0f;
        vframe->time = ScriptImports.Engine__Gettime();
        vframe->stepAngle = 0.0f;
    case 2:
    case 3:
    case 5:
        if (vframe->turnedAngle > vframe->targetAngle) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        vframe->deltaTime = ScriptImports.Engine__Gettime() - vframe->time;
        vframe->time = vframe->time + vframe->deltaTime;
        vframe->stepAngle = vframe->turnSpeed * vframe->deltaTime;
        vframe->turnedAngle = vframe->turnedAngle + vframe->stepAngle;
        if (vframe->targetAngle < (vframe->turnedAngle + vframe->stepAngle)) {
            vframe->stepAngle = vframe->targetAngle - vframe->turnedAngle;
        }
        ScriptImports.Zactor__Turnactor(pSS->m_rThis, vframe->stepAngle * vframe->direction);
        pFrame->m_lFunctionIndex = 5;
        return 0.01f;
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

void M13_Wheelchair_UnpackResources(ScriptState *pSS) {
}

void M13_Wheelchair_UnpackStaticResources(ScriptState *pSS) {
}
