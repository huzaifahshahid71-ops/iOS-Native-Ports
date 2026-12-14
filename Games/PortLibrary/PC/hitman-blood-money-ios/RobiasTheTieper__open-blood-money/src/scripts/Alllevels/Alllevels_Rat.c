#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Rat.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Basefunc;
extern const STATECONTROLLER Alllevels_Basefunc_root;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const STATECONTROLLER TerminateState;
void Alllevels_Basefunc_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Rat_DeathState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_DeathState_run_fc;
const STATECONTROLLER Alllevels_Rat_DeathState;
const FUNCTIONCONTROLLER Alllevels_Rat_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_MoveToWaypointAwayFromPoint_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_MoveAwayFromObject_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_PatrolToRandomWaypoint_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_PatrolState_run_fc;
const STATECONTROLLER Alllevels_Rat_PatrolState;
const FUNCTIONCONTROLLER Alllevels_Rat_WaitForDeath_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_ReactToInterestingPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_EnterIdle_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_root_run_fc;
const STATECONTROLLER Alllevels_Rat_root;
const FUNCTIONCONTROLLER Alllevels_Rat_SelectBehaviorStates_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_InitInterestLevels_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_PlayRareIdleAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Rat_RareIdleState_run_fc;
const STATECONTROLLER Alllevels_Rat_RareIdleState;
const FUNCTIONCONTROLLER Alllevels_Rat_MoveAwayFromObjectState_run_fc;
const STATECONTROLLER Alllevels_Rat_MoveAwayFromObjectState;
const FUNCTIONCONTROLLER Alllevels_Rat_ScaredState_run_fc;
const STATECONTROLLER Alllevels_Rat_ScaredState;
f32 Alllevels_Rat_DeathState_enter(ScriptState *pSS);
void Alllevels_Rat_DeathState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Rat_DeathState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Rat_DeathState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Rat_DeathState_run(ScriptState *pSS);
f32 Alllevels_Rat_root_enter(ScriptState *pSS);
f32 Alllevels_Rat_MoveToWaypointAwayFromPoint(ScriptState *pSS);
f32 Alllevels_Rat_MoveAwayFromObject(ScriptState *pSS);
void Alllevels_Rat_Imports(ScriptState *pSS);
void Alllevels_Rat_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Rat_PatrolToRandomWaypoint(ScriptState *pSS);
f32 Alllevels_Rat_PatrolState_run(ScriptState *pSS);
f32 Alllevels_Rat_WaitForDeath(ScriptState *pSS);
f32 Alllevels_Rat_ReactToInterestingPerception(ScriptState *pSS);
f32 Alllevels_Rat_EnterIdle(ScriptState *pSS);
f32 Alllevels_Rat_ReactToStrangePerception(ScriptState *pSS);
f32 Alllevels_Rat_ReactToSuspiciousPerception(ScriptState *pSS);
f32 Alllevels_Rat_ReactToThreateningPerception(ScriptState *pSS);
void Alllevels_Rat_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Rat_root_run(ScriptState *pSS);
void Alllevels_Rat_StaticImports(ScriptState *pSS);
void Alllevels_Rat_Initialize(void);
f32 Alllevels_Rat_SelectBehaviorStates(ScriptState *pSS);
f32 Alllevels_Rat_InitInterestLevels(ScriptState *pSS);
f32 Alllevels_Rat_PlayRareIdleAnimation(ScriptState *pSS);
f32 Alllevels_Rat_RareIdleState_run(ScriptState *pSS);
f32 Alllevels_Rat_MoveAwayFromObjectState_run(ScriptState *pSS);
f32 Alllevels_Rat_ScaredState_run(ScriptState *pSS);
void Alllevels_Rat_UnpackResources(ScriptState *pSS);
void Alllevels_Rat_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Rat_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Rat_EnterIdle_fc,
    &Alllevels_Rat_ReactToInterestingPerception_fc,
    &Alllevels_Rat_ReactToStrangePerception_fc,
    &Alllevels_Rat_ReactToSuspiciousPerception_fc,
    &Alllevels_Rat_ReactToThreateningPerception_fc,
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
    &Alllevels_Rat_SelectBehaviorStates_fc,
    &Alllevels_Rat_WaitForDeath_fc,
    &Alllevels_Rat_PlayRareIdleAnimation_fc,
    &Alllevels_Rat_MoveAwayFromObject_fc,
};
static const STATECONTROLLER *const Alllevels_Rat_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Basefunc_UnconsciousState,
    &Alllevels_Rat_DeathState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &Alllevels_Rat_RareIdleState,
};
const FUNCTIONCONTROLLER Alllevels_Rat_DeathState_enter_fc = { Alllevels_Rat_DeathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_DeathState_run_fc = { Alllevels_Rat_DeathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_root_enter_fc = { Alllevels_Rat_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_MoveToWaypointAwayFromPoint_fc = { Alllevels_Rat_MoveToWaypointAwayFromPoint, sizeof(Alllevels_Rat_MoveToWaypointAwayFromPoint_Frame), SC_LOCALS_SIZE(Alllevels_Rat_MoveToWaypointAwayFromPoint_Frame, waypointIndex), 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_MoveAwayFromObject_fc = { Alllevels_Rat_MoveAwayFromObject, sizeof(Alllevels_Rat_MoveAwayFromObject_Frame), SC_LOCALS_SIZE(Alllevels_Rat_MoveAwayFromObject_Frame, objectPositionX), 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_PatrolToRandomWaypoint_fc = { Alllevels_Rat_PatrolToRandomWaypoint, sizeof(Alllevels_Rat_PatrolToRandomWaypoint_Frame), SC_LOCALS_SIZE(Alllevels_Rat_PatrolToRandomWaypoint_Frame, waypoint), 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_PatrolState_run_fc = { Alllevels_Rat_PatrolState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_WaitForDeath_fc = { Alllevels_Rat_WaitForDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_ReactToInterestingPerception_fc = { Alllevels_Rat_ReactToInterestingPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_EnterIdle_fc = { Alllevels_Rat_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_ReactToStrangePerception_fc = { Alllevels_Rat_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_ReactToSuspiciousPerception_fc = { Alllevels_Rat_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_ReactToThreateningPerception_fc = { Alllevels_Rat_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_root_run_fc = { Alllevels_Rat_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_SelectBehaviorStates_fc = { Alllevels_Rat_SelectBehaviorStates, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_InitInterestLevels_fc = { Alllevels_Rat_InitInterestLevels, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_PlayRareIdleAnimation_fc = { Alllevels_Rat_PlayRareIdleAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_RareIdleState_run_fc = { Alllevels_Rat_RareIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_MoveAwayFromObjectState_run_fc = { Alllevels_Rat_MoveAwayFromObjectState_run, sizeof(Alllevels_Rat_MoveAwayFromObjectState_run_Frame), SC_LOCALS_SIZE(Alllevels_Rat_MoveAwayFromObjectState_run_Frame, distancetoobject), 0 };
const FUNCTIONCONTROLLER Alllevels_Rat_ScaredState_run_fc = { Alllevels_Rat_ScaredState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Alllevels_Rat_root = { &Alllevels_Rat_root_run_fc, &Alllevels_Rat_root_enter_fc, 0, 0, Alllevels_Rat_functions, 1, 3, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Rat_DeathState = { &Alllevels_Rat_DeathState_run_fc, &Alllevels_Rat_DeathState_enter_fc, 0, Alllevels_Rat_DeathState_messages, Alllevels_Rat_functions, 2, 3, &Alllevels_Rat_root, 0 };
const STATECONTROLLER Alllevels_Rat_PatrolState = { &Alllevels_Rat_PatrolState_run_fc, 0, 0, 0, Alllevels_Rat_functions, 2, 3, &Alllevels_Rat_root, 0 };
const STATECONTROLLER Alllevels_Rat_RareIdleState = { &Alllevels_Rat_RareIdleState_run_fc, 0, 0, 0, Alllevels_Rat_functions, 2, 3, &Alllevels_Rat_root, 0 };
const STATECONTROLLER Alllevels_Rat_MoveAwayFromObjectState = { &Alllevels_Rat_MoveAwayFromObjectState_run_fc, 0, 0, 0, Alllevels_Rat_functions, 3, 3, &Alllevels_Rat_ScaredState, 0 };
const STATECONTROLLER Alllevels_Rat_ScaredState = { &Alllevels_Rat_ScaredState_run_fc, 0, 0, 0, Alllevels_Rat_functions, 2, 3, &Alllevels_Rat_root, 0 };
static const SCRIPTIMPORT Alllevels_Rat_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Rat_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Rat = {
    "Alllevels_Rat",
    sizeof(Alllevels_Rat_Variables),
    sizeof(Alllevels_Basefunc_StateVariables),
    &Alllevels_Rat_root,
    &__ob_script_Alllevels_Basefunc,
    Alllevels_Rat_virtual_states,
    Alllevels_Rat_ProcessMessage,
    Alllevels_Rat_Initialize,
    Alllevels_Rat_statics,
    Alllevels_Rat_Imports,
    Alllevels_Rat_StaticImports,
    Alllevels_Rat_UnpackResources,
    Alllevels_Rat_UnpackStaticResources,
    Alllevels_Rat_properties
};

f32 Alllevels_Rat_DeathState_enter(ScriptState *pSS) {
    ScriptState *messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    u32 self;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        messageData = NULL;
        SF.SendCommand(self, MSG_killthread, &messageData, self);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

void Alllevels_Rat_DeathState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Rat_DeathState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            return;
        }
    }
}

void Alllevels_Rat_DeathState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Rat_DeathState_on_lnkanimend(pSS, msg, pData);
        return;
    }
    Alllevels_Rat_DeathState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Rat_DeathState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeDeathAnimations[SC_MEMBER_OFFSET(Alllevels_Rat_Variables, packedFlagsAndClip)];
        union {
            u32 packedFlagsAndClip;
            struct {
                u16 flags;
                anim deathClip;
            } parts;
        } death;
        u8 beforeHeadshotClip[SC_MEMBER_OFFSET(Alllevels_Rat_Variables, headshotClip) - SC_MEMBER_OFFSET(Alllevels_Rat_Variables, hitAnim)];
        anim headshotClip;
    } RatVariables;
    typedef struct {
        LocalVarEntry header;
        volatile s32 mode;
        volatile anim clip;
    } PlaybackArguments;
    typedef char check_rat_death_layout[(sizeof(void *) != 4 ||
                                            (SC_MEMBER_OFFSET(RatVariables, death.parts.deathClip) == 0x17E &&
                                                SC_MEMBER_OFFSET(RatVariables, headshotClip) == 0x182 &&
                                                SC_MEMBER_OFFSET(PlaybackArguments, clip) == 0x18 &&
                                                sizeof(PlaybackArguments) == 0x1C))
            ? 1
            : -1];
    enum { Headshot = 1,
        PlayOnce = 1,
        WaitForDeathSlot = 72 };
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    RatVariables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 waitSize = SC_VIRTUAL_FUNCTION(pSS, WaitForDeathSlot)->m_lInputSize;
        LocalVarEntry *allocated;
        if (frameSize < waitSize) {
            frameSize = waitSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (variables->death.packedFlagsAndClip & Headshot) {
            PlaybackArguments *playback = (PlaybackArguments *)pFrame->m_pNextVariables;
            playback->clip = variables->headshotClip;
            playback->mode = PlayOnce;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 2:
            goto waitForDeath;
        } else {
            PlaybackArguments *playback = (PlaybackArguments *)pFrame->m_pNextVariables;
            playback->clip = variables->death.parts.deathClip;
            playback->mode = PlayOnce;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
waitForDeath:
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, WaitForDeathSlot));
        return SC_CONTINUE;
    case 4:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &TerminateState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Rat_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        ((s16 *)&pScriptVariables->packedFlagsAndClip)[1] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Die");
        pScriptVariables->hitAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Hit");
        pScriptVariables->headshotClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Hit_HeadShot");
        pScriptVariables->usualClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand_Relaxed");
        pScriptVariables->rareClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand_Tense");
        pScriptVariables->walkForwardAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk_Forward");
        pScriptVariables->runForwardAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Run_Forward");
        pScriptVariables->wasDamaged = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Rat_InitInterestLevels_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Rat_SelectBehaviorStates_fc);
        return SC_CONTINUE;
    case 4:
        ScriptImports.Zhm3Actor__Setactorspecies(pSS->m_rThis, 2);
        pScriptVariables->visionSuppressed = 1;
        self = pSS->m_rThis;
        ScriptImports.Zhm3Actor__Disablevision(self, self);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 0.0f);
        pScriptVariables->moveSet = eMoveSet_RAT;
        ScriptImports.Zactor__Setmoveset(pSS->m_rThis, eMoveSet_RAT, 1);
        ScriptImports.Zactor__Setcanopendoors(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_MoveToWaypointAwayFromPoint(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 avoidPosition;
        s32 waypointIndex;
        s32 waypointCount;
        REF randomWaypoint;
        REF waypoint;
        s32 moveResult;
        v3 waypointDirection;
        v3 ratPosition;
        v3 waypointPosition;
        v3 approachDirection;
    } WaypointScan;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } MoveArguments;
    enum { MoveFrameSize = sizeof(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Rat_Variables *variables = pSS->m_pScriptVariables;
    WaypointScan *scan = (WaypointScan *)pFrame;
    const volatile WaypointScan *saved = scan;
    volatile MoveArguments *move;
    v3 *position;
    v3 *waypointPosition;
    v3 *waypointDirection;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(MoveFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = MoveFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        position = &scan->ratPosition;
        scan->randomWaypoint = ScriptImports.Zlist__Getrndref(variables->waypoints);
        scan->waypointCount = ScriptImports.Zlist__Getcount(variables->waypoints);
        ScriptImports.Zgeom__Getposition(position, pSS->m_rThis);
        ScriptImports.Math__Vsub(&scan->approachDirection, &scan->avoidPosition, position);
        scan->waypointIndex = 0;
        for (;;) {
        case 2:
        case 5:
            if (saved->waypointIndex >= saved->waypointCount) {
                goto finish;
            }
            waypointPosition = &scan->waypointPosition;
            waypointDirection = &scan->waypointDirection;
            scan->waypoint = ScriptImports.Zlist__Getref(variables->waypoints, saved->waypointIndex);
            ScriptImports.Scene__Getobjectposition(waypointPosition, saved->waypoint);
            ScriptImports.Math__Vsub(waypointDirection, waypointPosition, &scan->ratPosition);
            if (ScriptImports.Math__Vdot(&scan->approachDirection, waypointDirection) < 0.0f) {
                move = (volatile MoveArguments *)pFrame->m_pNextVariables;
                move->destination = saved->waypointPosition;
                move->followUp = NULL;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
                return SC_CONTINUE;
            case 3:
                scan->moveResult = ((const volatile MoveArguments *)pFrame->m_pNextVariables)->result;
                goto finish;
            }
        case 4:
            scan->waypointIndex = saved->waypointIndex + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
finish:
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_MoveAwayFromObject(ScriptState *pSS) {
    Alllevels_Rat_MoveToWaypointAwayFromPoint_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Rat_MoveAwayFromObject_Frame *frame;
    const volatile Alllevels_Rat_MoveAwayFromObject_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Rat_MoveAwayFromObject_Frame *)pFrame;
    vframe = (const volatile Alllevels_Rat_MoveAwayFromObject_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Rat_MoveToWaypointAwayFromPoint_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Rat_MoveToWaypointAwayFromPoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition((v3 *)&frame->objectPositionX, vframe->obj);
        next = (Alllevels_Rat_MoveToWaypointAwayFromPoint_Frame *)pFrame->m_pNextVariables;
        next->pointX = vframe->objectPositionX;
        next->pointY = vframe->objectPositionY;
        next->pointZ = vframe->objectPositionZ;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Rat_MoveToWaypointAwayFromPoint_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Rat_Imports(ScriptState *pSS) {
    Alllevels_Rat_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Basefunc_Imports(pSS);
    SF.Input(&pScriptVariables->waypoints, sizeof(pScriptVariables->waypoints));
}

void Alllevels_Rat_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    LocalVarEntry *stateFrame;
    Alllevels_Rat_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->ihitlink == 1) {
        pScriptVariables->wasDamaged = 1;
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Rat_DeathState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} Alllevels_Rat_PatrolToRandomWaypoint_Children;

f32 Alllevels_Rat_PatrolToRandomWaypoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Rat_PatrolToRandomWaypoint_Frame *arguments;
    const Alllevels_Rat_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    arguments = (Alllevels_Rat_PatrolToRandomWaypoint_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Rat_PatrolToRandomWaypoint_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Rat_PatrolToRandomWaypoint_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arguments->waypoint = ScriptImports.Zlist__Getrndref(variables->waypoints);
        if (ScriptImports.Engine__Random() < 0.5f) {
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = arguments->waypoint;
                args->followUp = NULL;
                args->runFollowUp = 0;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = arguments->waypoint;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        arguments->firstMoveResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        arguments->secondMoveResult = ((s32)((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Rat_PatrolToRandomWaypoint_Frame Alllevels_Rat_PatrolToRandomWaypoint;
    LocalVarEntry header;
} Alllevels_Rat_PatrolState_run_Children;

f32 Alllevels_Rat_PatrolState_run(ScriptState *pSS) {
    enum { PatrolFrameSize = sizeof(Alllevels_Rat_PatrolState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(PatrolFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = PatrolFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
    case 2:
    case 3:
    case 5:
waitForPatrol:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        if (ScriptImports.Engine__Random() < 0.3f) {
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Rat_PatrolToRandomWaypoint_fc);
            return SC_CONTINUE;
        } else {
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Rat_PlayRareIdleAnimation_fc);
            return SC_CONTINUE;
        case 6:
            goto waitForPatrol;
        }
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Rat_WaitForDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_ReactToInterestingPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (((sptr)pScriptVariables->turnTowardSource) == 0) {
            break;
        }
        nextState = pScriptVariables->approachSource;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    sptr idleState;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        idleState = ((sptr)pScriptVariables->idleState);
        if (idleState != 0) {
            pScriptVariables->perception.level = eInterestlevel_Neutral;
            *(sptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_ReactToStrangePerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        nextState = pScriptVariables->approachSource;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_ReactToSuspiciousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (((sptr)pScriptVariables->protectDoor) == 0) {
            break;
        }
        nextState = pScriptVariables->respondToThreat;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        nextState = pScriptVariables->respondToThreat;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Rat_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        Alllevels_Rat_on_actordamage(pSS, msg, pData);
        return;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            bHandled = 0;
            return;
        }
    }
}

f32 Alllevels_Rat_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Rat_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Rat_PatrolState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void Alllevels_Rat_StaticImports(ScriptState *pSS) {
}

void Alllevels_Rat_Initialize(void) {
}

f32 Alllevels_Rat_SelectBehaviorStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        Alllevels_Rat_Variables *selection = pScriptVariables;
        selection->idleState = &Alllevels_Rat_PatrolState;
        selection->turnTowardSource = &Alllevels_Rat_RareIdleState;
        selection->approachSource = &Alllevels_Rat_RareIdleState;
        selection->protectDoor = &Alllevels_Rat_ScaredState;
        selection->respondToThreat = &Alllevels_Rat_ScaredState;
        selection->objectInteraction = &Alllevels_Rat_ScaredState;
    }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_InitInterestLevels(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->impactLevel = 4;
        pScriptVariables->shotLevel = 4;
        pScriptVariables->painLevel = 4;
        pScriptVariables->dieLevel = 4;
        pScriptVariables->helpRequestLevel = 4;
        pScriptVariables->strangulatedLevel = 4;
        pScriptVariables->silentShotLevel = 4;
        pScriptVariables->cutThroatLevel = 4;
        pScriptVariables->emptyLevel = 2;
        pScriptVariables->moaningLevel = 2;
        pScriptVariables->distractionLevel = 2;
        pScriptVariables->footStepLevel = 4;
        pScriptVariables->doorLevel = 2;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Rat_PlayRareIdleAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        typedef struct {
            LocalVarEntry header;
            s32 mode;
            anim clip;
        } AnimationArguments;
        const Alllevels_Rat_Variables *animations = pScriptVariables;
        if (ScriptImports.Engine__Random() < 0.2f) {
            volatile AnimationArguments *arguments = (volatile AnimationArguments *)pFrame->m_pNextVariables;
            arguments->clip = animations->rareClip;
            arguments->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        {
            volatile AnimationArguments *arguments = (volatile AnimationArguments *)pFrame->m_pNextVariables;
            arguments->clip = animations->usualClip;
            arguments->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    }
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Rat_RareIdleState_run_Children;

f32 Alllevels_Rat_RareIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Rat_RareIdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Rat_RareIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->rareClip;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Rat_MoveAwayFromObjectState;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Rat_MoveAwayFromObject_Frame Alllevels_Rat_MoveAwayFromObject;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Rat_MoveAwayFromObjectState_run_Children;

f32 Alllevels_Rat_MoveAwayFromObjectState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Rat_MoveAwayFromObjectState_run_Frame *frame;
    const volatile Alllevels_Rat_MoveAwayFromObjectState_run_Frame *vframe;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    Alllevels_Rat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Rat_MoveAwayFromObjectState_run_Frame *)pFrame;
    vframe = (const volatile Alllevels_Rat_MoveAwayFromObjectState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Rat_MoveAwayFromObjectState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Rat_MoveAwayFromObjectState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Rat_MoveAwayFromObject_Frame *)pFrame->m_pNextVariables)->obj = pScriptVariables->perception.source;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Rat_MoveAwayFromObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->perception.source);
        if (300.0f < vframe->distancetoobject) {
            next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            next->playbackMode = 1;
            next->clip = pScriptVariables->rareClip;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 4:
    default:
loop_continue:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->perception.source);
        if (300.0f < vframe->distancetoobject) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Rat_PatrolState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            goto loop_continue;
        }
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Rat_ScaredState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Rat_MoveAwayFromObjectState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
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

void Alllevels_Rat_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Rat_UnpackStaticResources(ScriptState *pSS) {
}
