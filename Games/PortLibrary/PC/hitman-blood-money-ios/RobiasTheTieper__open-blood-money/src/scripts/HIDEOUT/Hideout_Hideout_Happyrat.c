#include "openblood/decompiled.h"
#include "Alllevels/Rat.h"
#include "Alllevels/Basefunc.h"

#define HIDEOUT_HIDEOUT_HAPPYRAT_VARIABLES \
    ALLLEVELS_RAT_VARIABLES \
    union { \
        u32 happyRatFlags; \
        struct { \
            u8 isHappy : 1; \
            u8 savedRatCounted : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    ScriptReference happyPlace;

typedef struct {
    HIDEOUT_HIDEOUT_HAPPYRAT_VARIABLES
} Hideout_Hideout_Happyrat_Variables;
typedef char check_hideout_hideout_happyrat_variables[(sizeof(void *) != 4 || sizeof(Hideout_Hideout_Happyrat_Variables) == 0x198) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 approachResult;
} Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_Frame;
typedef char check_hideout_hideout_happyrat_runtohappyplacestate_run_frame[(sizeof(void *) != 4 || sizeof(Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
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
extern u8 Hideout_Hideout_Happyrat_savedTimerStarted;
extern f32 Hideout_Hideout_Happyrat_savedStartTime;
extern s32 Hideout_Hideout_Happyrat_savedRatsCounted;

const FUNCTIONCONTROLLER Hideout_Hideout_Happyrat_ShowHappyRatSubtitle_fc;
const FUNCTIONCONTROLLER Hideout_Hideout_Happyrat_root_enter_fc;
const FUNCTIONCONTROLLER Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_fc;
const STATECONTROLLER Hideout_Hideout_Happyrat_RunToHappyPlaceState;
const FUNCTIONCONTROLLER Hideout_Hideout_Happyrat_root_run_fc;
const STATECONTROLLER Hideout_Hideout_Happyrat_root;
f32 Hideout_Hideout_Happyrat_ShowHappyRatSubtitle(ScriptState *pSS);
f32 Hideout_Hideout_Happyrat_root_enter(ScriptState *pSS);
f32 Hideout_Hideout_Happyrat_RunToHappyPlaceState_run(ScriptState *pSS);
void Hideout_Hideout_Happyrat_Imports(ScriptState *pSS);
void Hideout_Hideout_Happyrat_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Hideout_Hideout_Happyrat_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void Hideout_Hideout_Happyrat_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Hideout_Hideout_Happyrat_on_ho_happyfunness(ScriptState *pSS, ZMSG msg, void *pData);
void Hideout_Hideout_Happyrat_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Hideout_Hideout_Happyrat_root_run(ScriptState *pSS);
void Hideout_Hideout_Happyrat_StaticImports(ScriptState *pSS);
void Hideout_Hideout_Happyrat_Initialize(void);
void Hideout_Hideout_Happyrat_UnpackResources(ScriptState *pSS);
void Hideout_Hideout_Happyrat_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Hideout_Hideout_Happyrat_functions[] = {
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
static const STATECONTROLLER *const Hideout_Hideout_Happyrat_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Basefunc_UnconsciousState,
    &Alllevels_Rat_DeathState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &Alllevels_Rat_RareIdleState,
};
const FUNCTIONCONTROLLER Hideout_Hideout_Happyrat_ShowHappyRatSubtitle_fc = { Hideout_Hideout_Happyrat_ShowHappyRatSubtitle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Happyrat_root_enter_fc = { Hideout_Hideout_Happyrat_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_fc = { Hideout_Hideout_Happyrat_RunToHappyPlaceState_run, sizeof(Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_Frame), SC_LOCALS_SIZE(Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Hideout_Hideout_Happyrat_root_run_fc = { Hideout_Hideout_Happyrat_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Hideout_Hideout_Happyrat_root = { &Hideout_Hideout_Happyrat_root_run_fc, &Hideout_Hideout_Happyrat_root_enter_fc, 0, 0, Hideout_Hideout_Happyrat_functions, 1, 4, &Alllevels_Rat_root, 0 };
const STATECONTROLLER Hideout_Hideout_Happyrat_RunToHappyPlaceState = { &Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_fc, 0, 0, 0, Hideout_Hideout_Happyrat_functions, 2, 4, &Hideout_Hideout_Happyrat_root, 0 };
static const SCRIPTIMPORT Hideout_Hideout_Happyrat_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 Hideout_Hideout_Happyrat_savedTimerStarted;
extern f32 Hideout_Hideout_Happyrat_savedStartTime;
extern s32 Hideout_Hideout_Happyrat_savedRatsCounted;
static const SAVEGAMESTATICS Hideout_Hideout_Happyrat_statics[] = { { SGST_RAW, sizeof(Hideout_Hideout_Happyrat_savedTimerStarted), &Hideout_Hideout_Happyrat_savedTimerStarted }, { SGST_RAW, sizeof(Hideout_Hideout_Happyrat_savedStartTime), &Hideout_Hideout_Happyrat_savedStartTime }, { SGST_RAW, sizeof(Hideout_Hideout_Happyrat_savedRatsCounted), &Hideout_Hideout_Happyrat_savedRatsCounted }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Hideout_Hideout_Happyrat = {
    "Hideout_Hideout_Happyrat",
    sizeof(Hideout_Hideout_Happyrat_Variables),
    sizeof(Alllevels_Basefunc_StateVariables),
    &Hideout_Hideout_Happyrat_root,
    &__ob_script_Alllevels_Rat,
    Hideout_Hideout_Happyrat_virtual_states,
    Hideout_Hideout_Happyrat_ProcessMessage,
    Hideout_Hideout_Happyrat_Initialize,
    Hideout_Hideout_Happyrat_statics,
    Hideout_Hideout_Happyrat_Imports,
    Hideout_Hideout_Happyrat_StaticImports,
    Hideout_Hideout_Happyrat_UnpackResources,
    Hideout_Hideout_Happyrat_UnpackStaticResources,
    Hideout_Hideout_Happyrat_properties
};

f32 Hideout_Hideout_Happyrat_ShowHappyRatSubtitle(ScriptState *pSS) {
    enum { HAPPY_RAT_ACTIVE = 1,
        HAPPY_RAT_COUNTED = 2,
        HAPPY_RAT_TOTAL = 4 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Hideout_Hideout_Happyrat_Variables *variables;
    u32 flags;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        flags = variables->happyRatFlags;
        if (!(flags & HAPPY_RAT_ACTIVE)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Rat_DeathState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (flags & HAPPY_RAT_COUNTED) {
            break;
        }
        variables->happyRatFlags = flags | HAPPY_RAT_COUNTED;
        if (++Hideout_Hideout_Happyrat_savedRatsCounted >= HAPPY_RAT_TOTAL) {
            ScriptImports.Holevelcontrol__Showhappysubtitle("You sent all the\nrats to a happy\nplace in",
                ScriptImports.Engine__Gettime() - Hideout_Hideout_Happyrat_savedStartTime);
        }
        if (!Hideout_Hideout_Happyrat_savedTimerStarted) {
            Hideout_Hideout_Happyrat_savedTimerStarted = 1;
            Hideout_Hideout_Happyrat_savedStartTime = ScriptImports.Engine__Gettime();
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Rat_DeathState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Hideout_Hideout_Happyrat_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    Hideout_Hideout_Happyrat_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Rat_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        vars->isHappy = 0;
        vars->savedRatCounted = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
} Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_Children;

f32 Hideout_Hideout_Happyrat_RunToHappyPlaceState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile u8 turned : 1;
        u8 : 7;
        u8 padding[3];
        s32 approachResult;
    } HappyFrame;
    typedef char check_happy_frame[(sizeof(void *) != 4 || sizeof(HappyFrame) == 0x1c) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 reserved[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_arguments[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 animate : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        REF target;
    } TurnArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    enum { TurnToTarget = 50,
        MinimumFrameSize = sizeof(Hideout_Hideout_Happyrat_RunToHappyPlaceState_run_Children),
        PlaySegment = 5 };
    LocalVarEntry *pFrame;
    HappyFrame *happy;
    const Hideout_Hideout_Happyrat_Variables *variables;
    u16 frameSize = MinimumFrameSize;

    pFrame = __ob_rt_frame(pSS);
    happy = (HappyFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 turnSize = SC_VIRTUAL_FUNCTION(pSS, TurnToTarget)->m_lInputSize;
        LocalVarEntry *child;
        if (frameSize < turnSize) {
            frameSize = turnSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile InteractionArguments *approach = (volatile InteractionArguments *)pFrame->m_pNextVariables;
        approach->target = variables->happyPlace;
        approach->callback = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        volatile TurnArguments *turn = (volatile TurnArguments *)child;
        happy->approachResult = ((const InteractionArguments *)child)->result;
        turn->target = variables->happyPlace;
        turn->animate = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, TurnToTarget));
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        happy->turned = ((const TurnArguments *)child)->turned;
        {
            volatile AnimationArguments *animation = (volatile AnimationArguments *)child;
            animation->clip = variables->rareClip;
            animation->mode = PlaySegment;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
    case 5:
    case 6:
    case 8:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 9:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        } else {
            goto resume;
        }
    }
    return 0.0f;
}

void Hideout_Hideout_Happyrat_Imports(ScriptState *pSS) {
    Hideout_Hideout_Happyrat_Variables *vars = pSS->m_pScriptVariables;

    Alllevels_Rat_Imports(pSS);
    SF.Input(&vars->happyPlace, sizeof(vars->happyPlace));
}

void Hideout_Hideout_Happyrat_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 6, &Hideout_Hideout_Happyrat_ShowHappyRatSubtitle_fc);
    SF.Free(callFrame);
}

void Hideout_Hideout_Happyrat_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 5, &Hideout_Hideout_Happyrat_ShowHappyRatSubtitle_fc);
    SF.Free(callFrame);
}

void Hideout_Hideout_Happyrat_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
    const Hideout_Hideout_Happyrat_Variables *vars = pSS->m_pScriptVariables;

    if (!(vars->happyRatFlags & 1)) {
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
}

void Hideout_Hideout_Happyrat_on_ho_happyfunness(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Hideout_Hideout_Happyrat_Variables *vars;

    vars = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    vars->isHappy = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &Hideout_Hideout_Happyrat_RunToHappyPlaceState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Hideout_Hideout_Happyrat_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        Hideout_Hideout_Happyrat_on_actordamage(pSS, msg, pData);
        return;
    case MSG_ho_happyfunness:
        Hideout_Hideout_Happyrat_on_ho_happyfunness(pSS, msg, pData);
        return;
    case MSG_actordead:
        Hideout_Hideout_Happyrat_on_actordead(pSS, msg, pData);
        return;
    }
    Hideout_Hideout_Happyrat_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Hideout_Hideout_Happyrat_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Hideout_Hideout_Happyrat_root_enter_fc);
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

void Hideout_Hideout_Happyrat_StaticImports(ScriptState *pSS) {
}

void Hideout_Hideout_Happyrat_Initialize(void) {
    (Hideout_Hideout_Happyrat_savedTimerStarted) = 0;
    Hideout_Hideout_Happyrat_savedStartTime = 0.0f;
    Hideout_Hideout_Happyrat_savedRatsCounted = 0;
}

void Hideout_Hideout_Happyrat_UnpackResources(ScriptState *pSS) {
}

void Hideout_Hideout_Happyrat_UnpackStaticResources(ScriptState *pSS) {
}
