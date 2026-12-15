#include "openblood/decompiled.h"
#include "Alllevels/Dog.h"
#include "payloads.h"
#include "module-support.h"

#define M09_M09_DOG_VARIABLES \
    ALLLEVELS_DOG_VARIABLES \
    REF barkListeners;

typedef struct {
    M09_M09_DOG_VARIABLES
} M09_M09_Dog_Variables;
typedef char check_m09_m09_dog_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Dog_Variables) == 0x1d0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M09_M09_Dog_AfterBarkSound_Frame;
typedef char check_m09_m09_dog_afterbarksound_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Dog_AfterBarkSound_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToDamageStatus_fc;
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
extern const STATECONTROLLER Alllevels_Dog_ChaseAndBiteTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_PlayBarkSound_fc;
extern const STATECONTROLLER Alllevels_Dog_state3;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ChooseStateForNeed_fc;
extern const STATECONTROLLER Alllevels_Dog_DieState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_root_enter_fc;
extern const STATECONTROLLER Alllevels_Dog_EatItemState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ClassifyPerceptionLevel_fc;
extern const STATECONTROLLER Alllevels_Dog_ReactToSoundState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_PlayLieAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_InitializeFollowPath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ReactToThreateningPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_RelieveSelf_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Dog;
extern const STATECONTROLLER Alllevels_Dog_root;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ChooseDefaultStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_SetSoundReactionLevels_fc;
extern const FUNCTIONCONTROLLER Alllevels_Dog_PlayStandAnimation_fc;
extern const STATECONTROLLER Alllevels_Dog_state18;
extern const STATECONTROLLER Alllevels_Dog_StopBloodTrailState;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Dog_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M09_M09_Dog_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Dog_AfterBarkSound_fc;
const FUNCTIONCONTROLLER M09_M09_Dog_root_run_fc;
const STATECONTROLLER M09_M09_Dog_root;
f32 M09_M09_Dog_root_enter(ScriptState *pSS);
void M09_M09_Dog_Imports(ScriptState *pSS);
void M09_M09_Dog_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Dog_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Dog_AfterBarkSound(ScriptState *pSS);
void M09_M09_Dog_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Dog_root_run(ScriptState *pSS);
void M09_M09_Dog_StaticImports(ScriptState *pSS);
void M09_M09_Dog_Initialize(void);
void M09_M09_Dog_UnpackResources(ScriptState *pSS);
void M09_M09_Dog_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Dog_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Dog_EnterIdle_fc,
    &Alllevels_Dog_ReactToInterestingPerception_fc,
    &Alllevels_Dog_ReactToStrangePerception_fc,
    &Alllevels_Dog_ReactToSuspiciousPerception_fc,
    &Alllevels_Dog_ReactToThreateningPerception_fc,
    &Alllevels_Dog_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc,
    &Alllevels_Dog_ClassifyPerceptionLevel_fc,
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
    &Alllevels_Dog_InitializeFollowPath_fc,
    &Alllevels_Basefunc_ArriveAtWaypoint_fc,
    &Alllevels_Basefunc_PerformWaypointAction_fc,
    &Alllevels_Basefunc_UseAtWaypoint_fc,
    &Alllevels_Basefunc_StartInfectionCountdown_fc,
    &Alllevels_Basefunc_ReactToDamageStatus_fc,
    &Alllevels_Basefunc_ReactToHit_fc,
    &Alllevels_Dog_EnterNearDeathState_fc,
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
    &Alllevels_Dog_ChooseDefaultStates_fc,
    &Alllevels_Dog_SetSoundReactionLevels_fc,
    &Alllevels_Dog_PlayLieAnimation_fc,
    &Alllevels_Dog_PlayStandAnimation_fc,
    &M09_M09_Dog_AfterBarkSound_fc,
    &Alllevels_Dog_PlayBarkSound_fc,
    &Alllevels_Dog_RelieveSelf_fc,
    &Alllevels_Dog_ChooseStateForNeed_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Dog_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Dog_StopBloodTrailState,
    &Alllevels_Dog_DieState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &Alllevels_Dog_EatItemState,
    &Alllevels_Dog_ChaseAndBiteTargetState,
    &Alllevels_Dog_ReactToSoundState,
    &Alllevels_Dog_state3,
};
const FUNCTIONCONTROLLER M09_M09_Dog_root_enter_fc = { M09_M09_Dog_root_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Dog_AfterBarkSound_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Dog_AfterBarkSound_Frame, event), SC_MEMBER_END(M09_M09_Dog_AfterBarkSound_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Dog_AfterBarkSound_fc = { M09_M09_Dog_AfterBarkSound, sizeof(M09_M09_Dog_AfterBarkSound_Frame), SC_LOCALS_SIZE(M09_M09_Dog_AfterBarkSound_Frame, event), M09_M09_Dog_AfterBarkSound_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Dog_root_run_fc = { M09_M09_Dog_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Dog_root = { &M09_M09_Dog_root_run_fc, &M09_M09_Dog_root_enter_fc, 0, 0, M09_M09_Dog_functions, 1, 4, &Alllevels_Dog_root, 0 };
static const SCRIPTIMPORT M09_M09_Dog_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Dog_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Dog = {
    "M09_M09_Dog",
    sizeof(M09_M09_Dog_Variables),
    sizeof(Alllevels_Dog_StateVariables),
    &M09_M09_Dog_root,
    &__ob_script_Alllevels_Dog,
    M09_M09_Dog_virtual_states,
    M09_M09_Dog_ProcessMessage,
    M09_M09_Dog_Initialize,
    M09_M09_Dog_statics,
    M09_M09_Dog_Imports,
    M09_M09_Dog_StaticImports,
    M09_M09_Dog_UnpackResources,
    M09_M09_Dog_UnpackStaticResources,
    M09_M09_Dog_properties
};

f32 M09_M09_Dog_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Dog_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Dog_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Dog_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Dog_Imports(ScriptState *pSS) {
    M09_M09_Dog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Dog_Imports(pSS);
    SF.Input(&pScriptVariables->barkListeners, sizeof(pScriptVariables->barkListeners));
}

void M09_M09_Dog_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    ScriptSendPerceptionFrame *callFrame;
    M09_M09_Dog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(ScriptSendPerceptionFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->area != pScriptVariables->preferredArea) && ((u32)pScriptVariables->perception.level < eInterestlevel_Strange)) {
        *(s32 *)&callFrame->type = ePerceptionType_HitmanVisible;
        *(s32 *)&callFrame->level = eInterestlevel_Threatening;
        *(volatile s32 *)&callFrame->obj = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&callFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &callFrame->header, 2, &SendPerception_fc);
    }
    SF.Free(callFrame);
}

void M09_M09_Dog_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M09_M09_Dog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    if (payload->area != pScriptVariables->preferredArea) {
        __ob_rt_call(pSS, frame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

f32 M09_M09_Dog_AfterBarkSound(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT event;
    } EventFrame;
    void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
        &ScriptImports.Zlist__Sendeventtolist_with_event;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Dog_Variables *variables = pSS->m_pScriptVariables;
    EventFrame *frame = (EventFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_m09_dogbarking;
        (*sendEventToList)(variables->barkListeners, frame->event);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Dog_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M09_M09_Dog_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M09_M09_Dog_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M09_M09_Dog_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Dog_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_state18;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M09_M09_Dog_StaticImports(ScriptState *pSS) {
}

void M09_M09_Dog_Initialize(void) {
}

void M09_M09_Dog_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Dog_UnpackStaticResources(ScriptState *pSS) {
}
