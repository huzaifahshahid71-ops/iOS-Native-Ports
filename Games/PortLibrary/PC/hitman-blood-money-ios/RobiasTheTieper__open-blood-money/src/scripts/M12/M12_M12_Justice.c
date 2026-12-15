#include "openblood/decompiled.h"
#include "M12_M12_Justice.h"
#include "Alllevels/Poodle.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayWaitingIdle_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_InitializeFollowPath_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_F73_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_PlayBark_fc;
extern const STATECONTROLLER Alllevels_Poodle_DieState;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReturnToOwnerIfTooFar_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_GetOwner_fc;
extern const STATECONTROLLER Alllevels_Poodle_ChaseTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_IsHitmanHoldingFood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ChooseRandomPositionNearOwner_fc;
extern const STATECONTROLLER Alllevels_Poodle_StayWithOwnerState;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_F75_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_AfterAlertBark_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToThreateningPerception_fc;
extern const STATECONTROLLER Alllevels_Poodle_AlertBarkState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Poodle;
extern const STATECONTROLLER Alllevels_Poodle_root;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_SelectBehaviorStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_PerformPoopingSequence_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_PlayPostureAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_PlayTurnAnimation_fc;
extern const STATECONTROLLER Alllevels_Poodle_StopBloodTrailState;
void Alllevels_Poodle_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M12_M12_Justice_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Justice_IsSelfDead_fc;
const FUNCTIONCONTROLLER M12_M12_Justice_root_run_fc;
const STATECONTROLLER M12_M12_Justice_root;
f32 M12_M12_Justice_root_enter(ScriptState *pSS);
void M12_M12_Justice_Imports(ScriptState *pSS);
f32 M12_M12_Justice_IsSelfDead(ScriptState *pSS);
void M12_M12_Justice_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Justice_on_m12_hitmanownsjustice(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Justice_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Justice_root_run(ScriptState *pSS);
void M12_M12_Justice_StaticImports(ScriptState *pSS);
void M12_M12_Justice_Initialize(void);
void M12_M12_Justice_UnpackResources(ScriptState *pSS);
void M12_M12_Justice_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Justice_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Poodle_EnterIdle_fc,
    &Alllevels_Poodle_ReactToInterestingPerception_fc,
    &Alllevels_Poodle_ReactToStrangePerception_fc,
    &Alllevels_Poodle_ReactToSuspiciousPerception_fc,
    &Alllevels_Poodle_ReactToThreateningPerception_fc,
    &Alllevels_Poodle_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc,
    &Alllevels_Poodle_ClassifyPerceptionLevel_fc,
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
    &Alllevels_Poodle_ReactToDamageStatus_fc,
    &Alllevels_Basefunc_ReactToHit_fc,
    &Alllevels_Poodle_EnterNearDeathState_fc,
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
    &Alllevels_Poodle_GetOwner_fc,
    &Alllevels_Poodle_AfterAlertBark_fc,
    &Alllevels_Poodle_F73_fc,
    &Alllevels_Poodle_SelectBehaviorStates_fc,
    &Alllevels_Poodle_F75_fc,
    &Alllevels_Poodle_ChooseRandomPositionNearOwner_fc,
    &Alllevels_Poodle_ReturnToOwnerIfTooFar_fc,
    &Alllevels_Poodle_PlayPostureAnimation_fc,
    &Alllevels_Poodle_PerformPoopingSequence_fc,
    &Alllevels_Poodle_PlayBark_fc,
    &Alllevels_Poodle_IsHitmanHoldingFood_fc,
    &Alllevels_Poodle_PlayTurnAnimation_fc,
};
static const STATECONTROLLER *const M12_M12_Justice_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Poodle_StopBloodTrailState,
    &Alllevels_Poodle_DieState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &Alllevels_Poodle_ChaseTargetState,
    &Alllevels_Poodle_AlertBarkState,
};
const FUNCTIONCONTROLLER M12_M12_Justice_root_enter_fc = { M12_M12_Justice_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Justice_IsSelfDead_fc = { M12_M12_Justice_IsSelfDead, sizeof(M12_M12_Justice_IsSelfDead_Frame), SC_LOCALS_SIZE(M12_M12_Justice_IsSelfDead_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M12_M12_Justice_root_run_fc = { M12_M12_Justice_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Justice_root = { &M12_M12_Justice_root_run_fc, &M12_M12_Justice_root_enter_fc, 0, 0, M12_M12_Justice_functions, 1, 4, &Alllevels_Poodle_root, 0 };
static const SCRIPTIMPORT M12_M12_Justice_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Justice_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Justice = {
    "M12_M12_Justice",
    sizeof(M12_M12_Justice_Variables),
    sizeof(Alllevels_Poodle_StateVariables),
    &M12_M12_Justice_root,
    &__ob_script_Alllevels_Poodle,
    M12_M12_Justice_virtual_states,
    M12_M12_Justice_ProcessMessage,
    M12_M12_Justice_Initialize,
    M12_M12_Justice_statics,
    M12_M12_Justice_Imports,
    M12_M12_Justice_StaticImports,
    M12_M12_Justice_UnpackResources,
    M12_M12_Justice_UnpackStaticResources,
    M12_M12_Justice_properties
};

f32 M12_M12_Justice_root_enter(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 0.5f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Justice_Imports(ScriptState *pSS) {
    Alllevels_Poodle_Imports(pSS);
}

f32 M12_M12_Justice_IsSelfDead(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Justice_IsSelfDead_Frame *frame;
    const volatile M12_M12_Justice_IsSelfDead_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Justice_IsSelfDead_Frame *)pFrame;
    vframe = (const volatile M12_M12_Justice_IsSelfDead_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->m_rThis = pSS->m_rThis;
        frame->result = ScriptImports.Zactor__Isdead(vframe->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Justice_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        REF owner;
    } OwnerArguments;
    typedef char check_owner_arguments[(sizeof(void *) != 4 || sizeof(OwnerArguments) == 0x18) ? 1 : -1];
    OwnerArguments *frame = SF.Alloc(sizeof(*frame));

    if (frame == NULL)
        ZDebugBreak();
    __ob_rt_call(pSS, &frame->header, 2, &Alllevels_Poodle_GetOwner_fc);
    {
        volatile REF owner = ((Alllevels_Poodle_GetOwner_Frame *)frame)->owner;
        REF recipient = owner;
        if (recipient != 0) {
            SF.SendScriptCommand(recipient, MSG_m12_justicedead, NULL, pSS->m_rThis);
        }
    }
    SF.Free(frame);
}

void M12_M12_Justice_on_m12_hitmanownsjustice(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 enable : 1;
        u8 : 7;
    } FollowArguments;
    typedef char check_follow_arguments[(sizeof(void *) != 4 || sizeof(FollowArguments) == 0x18) ? 1 : -1];
    M12_M12_Justice_Variables *variables = pSS->m_pScriptVariables;
    FollowArguments *frame = SF.Alloc(sizeof(*frame));

    if (frame == NULL)
        ZDebugBreak();
    variables->quiet = 0;
    variables->owner = Alllevels_Perceptionconverter_savedHitman;
    ((volatile Alllevels_Poodle_F73_Frame *)frame)->enable = 1;
    __ob_rt_call(pSS, &frame->header, 3, &Alllevels_Poodle_F73_fc);
    SF.Free(frame);
}

void M12_M12_Justice_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordead:
        M12_M12_Justice_on_actordead(pSS, MSG_actordead, pData);
        return;
    case MSG_m12_hitmanownsjustice:
        M12_M12_Justice_on_m12_hitmanownsjustice(pSS, MSG_m12_hitmanownsjustice, pData);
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

f32 M12_M12_Justice_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Justice_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_StayWithOwnerState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Justice_StaticImports(ScriptState *pSS) {
}

void M12_M12_Justice_Initialize(void) {
}

void M12_M12_Justice_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Justice_UnpackStaticResources(ScriptState *pSS) {
}
