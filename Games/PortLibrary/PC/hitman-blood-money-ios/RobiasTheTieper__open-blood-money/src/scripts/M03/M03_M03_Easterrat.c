#include "openblood/decompiled.h"
#include "Alllevels/Rat.h"
#include "Alllevels_Basefunc.h"

#define M03_M03_EASTERRAT_VARIABLES \
    ALLLEVELS_RAT_VARIABLES \
    REF activatedObject; \
    v3 initialDirection; \
    v3 initialPosition;

typedef struct {
    M03_M03_EASTERRAT_VARIABLES
} M03_M03_Easterrat_Variables;
typedef char check_m03_m03_easterrat_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Easterrat_Variables) == 0x1ac) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 activatedObject;
    u8 unknown18[4];
} M03_M03_Easterrat_WaitForDeath_Frame;
typedef char check_m03_m03_easterrat_waitfordeath_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Easterrat_WaitForDeath_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 activatedObject;
} M03_M03_Easterrat_root_enter_Frame;
typedef char check_m03_m03_easterrat_root_enter_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Easterrat_root_enter_Frame) == 0x18) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Rat_DeathState;
extern const FUNCTIONCONTROLLER Alllevels_Rat_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Rat_MoveAwayFromObject_fc;
extern const STATECONTROLLER Alllevels_Rat_PatrolState;
extern const FUNCTIONCONTROLLER Alllevels_Rat_WaitForDeath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Rat_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Rat_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Rat_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Rat_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Rat_ReactToThreateningPerception_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Rat;
extern const STATECONTROLLER Alllevels_Rat_root;
extern const FUNCTIONCONTROLLER Alllevels_Rat_SelectBehaviorStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Rat_PlayRareIdleAnimation_fc;
extern const STATECONTROLLER Alllevels_Rat_RareIdleState;
void Alllevels_Rat_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M03_M03_Easterrat_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Easterrat_WaitForDeath_fc;
const FUNCTIONCONTROLLER M03_M03_Easterrat_root_run_fc;
const STATECONTROLLER M03_M03_Easterrat_root;
f32 M03_M03_Easterrat_root_enter(ScriptState *pSS);
void M03_M03_Easterrat_Imports(ScriptState *pSS);
f32 M03_M03_Easterrat_WaitForDeath(ScriptState *pSS);
f32 M03_M03_Easterrat_root_run(ScriptState *pSS);
void M03_M03_Easterrat_StaticImports(ScriptState *pSS);
void M03_M03_Easterrat_Initialize(void);
void M03_M03_Easterrat_UnpackResources(ScriptState *pSS);
void M03_M03_Easterrat_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Easterrat_functions[] = {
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
    &M03_M03_Easterrat_WaitForDeath_fc,
    &Alllevels_Rat_PlayRareIdleAnimation_fc,
    &Alllevels_Rat_MoveAwayFromObject_fc,
};
static const STATECONTROLLER *const M03_M03_Easterrat_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Basefunc_UnconsciousState,
    &Alllevels_Rat_DeathState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &Alllevels_Rat_RareIdleState,
};
const FUNCTIONCONTROLLER M03_M03_Easterrat_root_enter_fc = { M03_M03_Easterrat_root_enter, sizeof(M03_M03_Easterrat_root_enter_Frame), SC_LOCALS_SIZE(M03_M03_Easterrat_root_enter_Frame, activatedObject), 0 };
const FUNCTIONCONTROLLER M03_M03_Easterrat_WaitForDeath_fc = { M03_M03_Easterrat_WaitForDeath, sizeof(M03_M03_Easterrat_WaitForDeath_Frame), SC_LOCALS_SIZE(M03_M03_Easterrat_WaitForDeath_Frame, activatedObject), 0 };
const FUNCTIONCONTROLLER M03_M03_Easterrat_root_run_fc = { M03_M03_Easterrat_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Easterrat_root = { &M03_M03_Easterrat_root_run_fc, &M03_M03_Easterrat_root_enter_fc, 0, 0, M03_M03_Easterrat_functions, 1, 4, &Alllevels_Rat_root, 0 };
static const SCRIPTIMPORT M03_M03_Easterrat_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Easterrat_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Easterrat = {
    "M03_M03_Easterrat",
    sizeof(M03_M03_Easterrat_Variables),
    sizeof(Alllevels_Basefunc_StateVariables),
    &M03_M03_Easterrat_root,
    &__ob_script_Alllevels_Rat,
    M03_M03_Easterrat_virtual_states,
    0,
    M03_M03_Easterrat_Initialize,
    M03_M03_Easterrat_statics,
    M03_M03_Easterrat_Imports,
    M03_M03_Easterrat_StaticImports,
    M03_M03_Easterrat_UnpackResources,
    M03_M03_Easterrat_UnpackStaticResources,
    M03_M03_Easterrat_properties
};

f32 M03_M03_Easterrat_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Easterrat_root_enter_Frame *vframe;
    LocalVarEntry *child;
    u32 activatedObject2;
    M03_M03_Easterrat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Easterrat_root_enter_Frame *)pFrame;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Rat_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        activatedObject2 = pScriptVariables->activatedObject;
        if (activatedObject2 != 0) {
            vframe->activatedObject = activatedObject2;
            ScriptImports.Zgeom__Getposdir(vframe->activatedObject, &pScriptVariables->initialPosition, &pScriptVariables->initialDirection);
            ScriptImports.Scene__Makeinactive(pScriptVariables->activatedObject);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Easterrat_Imports(ScriptState *pSS) {
    M03_M03_Easterrat_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Rat_Imports(pSS);
    SF.Input(&pScriptVariables->activatedObject, sizeof(pScriptVariables->activatedObject));
}

f32 M03_M03_Easterrat_WaitForDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Easterrat_WaitForDeath_Frame *vframe;
    LocalVarEntry *child;
    u32 activatedObject2;
    M03_M03_Easterrat_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Easterrat_WaitForDeath_Frame *)pFrame;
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
        activatedObject2 = pScriptVariables->activatedObject;
        if (activatedObject2 != 0) {
            vframe->activatedObject = activatedObject2;
            ScriptImports.Zgeom__Setposdir(vframe->activatedObject, &pScriptVariables->initialPosition, &pScriptVariables->initialDirection);
            ScriptImports.Scene__Makeactive(pScriptVariables->activatedObject);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Rat_WaitForDeath_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Rat_WaitForDeath_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Easterrat_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M03_M03_Easterrat_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Easterrat_root_enter_fc);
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

void M03_M03_Easterrat_StaticImports(ScriptState *pSS) {
}

void M03_M03_Easterrat_Initialize(void) {
}

void M03_M03_Easterrat_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Easterrat_UnpackStaticResources(ScriptState *pSS) {
}
