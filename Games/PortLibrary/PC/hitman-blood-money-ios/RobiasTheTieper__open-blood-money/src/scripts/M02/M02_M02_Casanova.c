#include "openblood/decompiled.h"
#include "Alllevels/Poodle.h"
#include "module-support.h"

#define M02_M02_CASANOVA_VARIABLES \
    ALLLEVELS_POODLE_VARIABLES \
    union { \
        s32 casanovaFlags; \
        struct { \
            u8 searchingForMaster : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF master; \
    REF companion;

typedef struct {
    M02_M02_CASANOVA_VARIABLES
} M02_M02_Casanova_Variables;
typedef char check_m02_m02_casanova_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Casanova_Variables) == 0x1ec) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M02_M02_Casanova_MournMasterState_run_Frame;
typedef char check_m02_m02_casanova_mournmasterstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Casanova_MournMasterState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 masterFound : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M02_M02_Casanova_SearchForMasterState_run_Frame;
typedef char check_m02_m02_casanova_searchformasterstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Casanova_SearchForMasterState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 companionInFront : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M02_M02_Casanova_ApproachCompanionState_run_Frame;
typedef char check_m02_m02_casanova_approachcompanionstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Casanova_ApproachCompanionState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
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
extern const STATECONTROLLER Alllevels_Poodle_RelieveSelfState;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_F75_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToThreateningPerception_fc;
extern const STATECONTROLLER Alllevels_Poodle_AlertBarkState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Poodle;
extern const STATECONTROLLER Alllevels_Poodle_root;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_SelectBehaviorStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_PerformPoopingSequence_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_PlaySitAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_PlayPostureAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_PlayTurnAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_TurnTowardsObject_fc;
extern const STATECONTROLLER Alllevels_Poodle_StopBloodTrailState;
void Alllevels_Poodle_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M02_M02_Casanova_MournMasterState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Casanova_MournMasterState_run_fc;
const STATECONTROLLER M02_M02_Casanova_MournMasterState;
const FUNCTIONCONTROLLER M02_M02_Casanova_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Casanova_SearchForMasterState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Casanova_SearchForMasterState_run_fc;
const STATECONTROLLER M02_M02_Casanova_SearchForMasterState;
const FUNCTIONCONTROLLER M02_M02_Casanova_HandleDeath_fc;
const FUNCTIONCONTROLLER M02_M02_Casanova_AfterAlertBark_fc;
const FUNCTIONCONTROLLER M02_M02_Casanova_ApproachCompanionState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Casanova_ApproachCompanionState_run_fc;
const STATECONTROLLER M02_M02_Casanova_ApproachCompanionState;
const FUNCTIONCONTROLLER M02_M02_Casanova_SitState_run_fc;
const STATECONTROLLER M02_M02_Casanova_SitState;
const FUNCTIONCONTROLLER M02_M02_Casanova_root_run_fc;
const STATECONTROLLER M02_M02_Casanova_root;
f32 M02_M02_Casanova_MournMasterState_enter(ScriptState *pSS);
f32 M02_M02_Casanova_MournMasterState_run(ScriptState *pSS);
f32 M02_M02_Casanova_root_enter(ScriptState *pSS);
f32 M02_M02_Casanova_SearchForMasterState_enter(ScriptState *pSS);
void M02_M02_Casanova_SearchForMasterState_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Casanova_SearchForMasterState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Casanova_SearchForMasterState_run(ScriptState *pSS);
void M02_M02_Casanova_Imports(ScriptState *pSS);
void M02_M02_Casanova_on_m02_dogstopcrying(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Casanova_on_m02_doshit(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Casanova_on_m02_idied(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Casanova_HandleDeath(ScriptState *pSS);
f32 M02_M02_Casanova_AfterAlertBark(ScriptState *pSS);
f32 M02_M02_Casanova_ApproachCompanionState_enter(ScriptState *pSS);
void M02_M02_Casanova_ApproachCompanionState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Casanova_ApproachCompanionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Casanova_ApproachCompanionState_run(ScriptState *pSS);
void M02_M02_Casanova_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Casanova_SitState_run(ScriptState *pSS);
f32 M02_M02_Casanova_root_run(ScriptState *pSS);
void M02_M02_Casanova_StaticImports(ScriptState *pSS);
void M02_M02_Casanova_Initialize(void);
void M02_M02_Casanova_UnpackResources(ScriptState *pSS);
void M02_M02_Casanova_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Casanova_functions[] = {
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
    &M02_M02_Casanova_HandleDeath_fc,
    &Alllevels_Basefunc_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Poodle_GetOwner_fc,
    &M02_M02_Casanova_AfterAlertBark_fc,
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
static const STATECONTROLLER *const M02_M02_Casanova_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Poodle_StopBloodTrailState,
    &Alllevels_Poodle_DieState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &Alllevels_Poodle_ChaseTargetState,
    &Alllevels_Poodle_AlertBarkState,
    &M02_M02_Casanova_SearchForMasterState,
    &M02_M02_Casanova_SitState,
};
const FUNCTIONCONTROLLER M02_M02_Casanova_MournMasterState_enter_fc = { M02_M02_Casanova_MournMasterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_MournMasterState_run_fc = { M02_M02_Casanova_MournMasterState_run, sizeof(M02_M02_Casanova_MournMasterState_run_Frame), SC_LOCALS_SIZE(M02_M02_Casanova_MournMasterState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_root_enter_fc = { M02_M02_Casanova_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_SearchForMasterState_enter_fc = { M02_M02_Casanova_SearchForMasterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_SearchForMasterState_run_fc = { M02_M02_Casanova_SearchForMasterState_run, sizeof(M02_M02_Casanova_SearchForMasterState_run_Frame), SC_LOCALS_SIZE(M02_M02_Casanova_SearchForMasterState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_HandleDeath_fc = { M02_M02_Casanova_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_AfterAlertBark_fc = { M02_M02_Casanova_AfterAlertBark, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_ApproachCompanionState_enter_fc = { M02_M02_Casanova_ApproachCompanionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_ApproachCompanionState_run_fc = { M02_M02_Casanova_ApproachCompanionState_run, sizeof(M02_M02_Casanova_ApproachCompanionState_run_Frame), SC_LOCALS_SIZE(M02_M02_Casanova_ApproachCompanionState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_SitState_run_fc = { M02_M02_Casanova_SitState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Casanova_root_run_fc = { M02_M02_Casanova_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M02_M02_Casanova_root = { &M02_M02_Casanova_root_run_fc, &M02_M02_Casanova_root_enter_fc, 0, 0, M02_M02_Casanova_functions, 1, 4, &Alllevels_Poodle_root, 0 };
const STATECONTROLLER M02_M02_Casanova_MournMasterState = { &M02_M02_Casanova_MournMasterState_run_fc, &M02_M02_Casanova_MournMasterState_enter_fc, 0, 0, M02_M02_Casanova_functions, 2, 4, &M02_M02_Casanova_root, 0 };
const STATECONTROLLER M02_M02_Casanova_SearchForMasterState = { &M02_M02_Casanova_SearchForMasterState_run_fc, &M02_M02_Casanova_SearchForMasterState_enter_fc, 0, M02_M02_Casanova_SearchForMasterState_messages, M02_M02_Casanova_functions, 2, 4, &M02_M02_Casanova_root, 0 };
const STATECONTROLLER M02_M02_Casanova_ApproachCompanionState = { &M02_M02_Casanova_ApproachCompanionState_run_fc, &M02_M02_Casanova_ApproachCompanionState_enter_fc, 0, M02_M02_Casanova_ApproachCompanionState_messages, M02_M02_Casanova_functions, 2, 4, &M02_M02_Casanova_root, 0 };
const STATECONTROLLER M02_M02_Casanova_SitState = { &M02_M02_Casanova_SitState_run_fc, 0, 0, 0, M02_M02_Casanova_functions, 2, 4, &M02_M02_Casanova_root, 0 };
static const SCRIPTIMPORT M02_M02_Casanova_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Casanova_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M02_M02_Casanova = {
    "M02_M02_Casanova",
    sizeof(M02_M02_Casanova_Variables),
    sizeof(Alllevels_Poodle_StateVariables),
    &M02_M02_Casanova_root,
    &__ob_script_Alllevels_Poodle,
    M02_M02_Casanova_virtual_states,
    M02_M02_Casanova_ProcessMessage,
    M02_M02_Casanova_Initialize,
    M02_M02_Casanova_statics,
    M02_M02_Casanova_Imports,
    M02_M02_Casanova_StaticImports,
    M02_M02_Casanova_UnpackResources,
    M02_M02_Casanova_UnpackStaticResources,
    M02_M02_Casanova_properties
};

f32 M02_M02_Casanova_MournMasterState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Casanova_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Casanova_MournMasterState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Poodle_PlayBark_Frame Alllevels_Poodle_PlayBark;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Casanova_MournMasterState_run_Children;

f32 M02_M02_Casanova_MournMasterState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Casanova_MournMasterState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    u8 flagsByte;
    M02_M02_Casanova_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Casanova_MournMasterState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Casanova_MournMasterState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Casanova_MournMasterState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_PlaySitAnimation_fc);
        return SC_CONTINUE;
    case 2:
        flagsByte = ((Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->frameFlags;
        *(volatile s8 *)&((Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->frameFlags = flagsByte & 0xFE;
        ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->sound = 0xF;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Poodle_PlayBark_fc);
        return SC_CONTINUE;
    case 3:
        flagsByte = ((Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->frameFlags;
        *(volatile s8 *)&((Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->frameFlags = flagsByte & 0xFE;
        ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->sound = 0xF;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Poodle_PlayBark_fc);
        return SC_CONTINUE;
    case 4:
        SF.SendCommand(pScriptVariables->master, MSG_m02_masterdead, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        flagsByte = ((Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->frameFlags;
        *(volatile s8 *)&((Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->frameFlags = flagsByte & 0xFE;
        ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->sound = 0xF;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Poodle_PlayBark_fc);
        return SC_CONTINUE;
    case 6: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->companion;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 7:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Casanova_SitState;
        frame->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next)->result;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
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

f32 M02_M02_Casanova_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Casanova_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->searchingForMaster = 0;
        ScriptImports.Zactor__Setcanopendoors(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Casanova_SearchForMasterState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Casanova_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Casanova_SearchForMasterState;
        pScriptVariables->searchingForMaster = 1;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Casanova_SearchForMasterState_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Casanova_MournMasterState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Casanova_SearchForMasterState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_pathfinished:
        M02_M02_Casanova_SearchForMasterState_on_pathfinished(pSS, msg, pData);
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

f32 M02_M02_Casanova_SearchForMasterState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 masterFound : 1;
        u8 : 7;
    } CasanovaFrame;
    typedef struct {
        LocalVarEntry header;
        u8 playSound : 1;
        u8 : 7;
        s32 sound;
    } ReactFrame;
    typedef char check_react_frame[(sizeof(void *) != 4 || sizeof(ReactFrame) == 0x1c) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 found : 1;
        u8 : 7;
        REF target;
    } SearchFrame;
    enum { SearchSlot = 26,
        WarningSound = 15 };
    CasanovaFrame *pFrame = (CasanovaFrame *)__ob_rt_frame(pSS);
    M02_M02_Casanova_Variables *variables = pSS->m_pScriptVariables;
    u16 frameSize = sizeof(ReactFrame);

resume:
    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 callbackSize = SC_VIRTUAL_FUNCTION(pSS, SearchSlot)->m_lInputSize;
        if (frameSize < callbackSize)
            frameSize = callbackSize;
        {
            LocalVarEntry *allocated = SF.Alloc(frameSize);
            pFrame->header.m_pNextVariables = allocated;
            if (allocated == NULL) {
                pFrame->header.m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->header.m_lNextVariablesSize = frameSize;
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((volatile ReactFrame *)pFrame->header.m_pNextVariables)->playSound = 0;
        ((volatile ReactFrame *)pFrame->header.m_pNextVariables)->sound = WarningSound;
        __ob_rt_call(pSS, &pFrame->header, 2, &Alllevels_Poodle_PlayBark_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile SearchFrame *)pFrame->header.m_pNextVariables)->target = variables->master;
        __ob_rt_call(pSS, &pFrame->header, 3, SC_VIRTUAL_FUNCTION(pSS, SearchSlot));
        return SC_CONTINUE;
    case 3:
        ((volatile CasanovaFrame *)pFrame)->masterFound =
            ((SearchFrame *)pFrame->header.m_pNextVariables)->found;
    default:
        pFrame->header.m_lFunctionIndex = 1;
        if (!SF.CheckTimeout())
            goto resume;
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->header.m_pNextVariables);
        pFrame->header.m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M02_M02_Casanova_Imports(ScriptState *pSS) {
    M02_M02_Casanova_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Poodle_Imports(pSS);
    SF.Input(&pScriptVariables->master, sizeof(pScriptVariables->master));
    SF.Input(&pScriptVariables->companion, sizeof(pScriptVariables->companion));
}

void M02_M02_Casanova_on_m02_dogstopcrying(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M02_M02_Casanova_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->casanovaFlags & 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Casanova_SearchForMasterState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M02_M02_Casanova_on_m02_doshit(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Poodle_RelieveSelfState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Casanova_on_m02_idied(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Casanova_ApproachCompanionState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M02_M02_Casanova_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Casanova_Variables *pScriptVariables;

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
        SF.SendCommand(pScriptVariables->companion, MSG_m02casanovadead, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PrepareForDeath_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Casanova_AfterAlertBark(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Casanova_ApproachCompanionState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Casanova_ApproachCompanionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Casanova_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M02_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Threatening;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M02_M02_Casanova_ApproachCompanionState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Casanova_ApproachCompanionState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const M02_M02_Casanova_Variables *variables = pSS->m_pScriptVariables;
    ScriptPerceptionArguments *arguments = SF.Alloc(sizeof(ScriptPerceptionArguments));
    const ScriptPerception *perception = pData;

    if (arguments == NULL)
        ZDebugBreak();
    if (perception->type == ePerceptionType_CorpseVisible && perception->source == variables->companion) {
        {
            volatile Alllevels_Perceptionconverter_StorePerception_Frame *vargs = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)arguments;
            vargs->type = perception->type;
            vargs->level = eInterestlevel_Threatening;
            vargs->target = 0;
            vargs->info = ePerceptionInfo_NONE;
        }
        __ob_rt_call(pSS, &arguments->header, 11, &Alllevels_Perceptionconverter_StorePerception_fc);
    } else if (perception->level == eInterestlevel_Threatening || perception->level == eInterestlevel_Dangerous) {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(arguments);
}

void M02_M02_Casanova_ApproachCompanionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M02_M02_Casanova_ApproachCompanionState_on_perception(pSS, msg, pData);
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

f32 M02_M02_Casanova_ApproachCompanionState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 companionInFront : 1;
        u8 : 7;
        ScriptArgumentWord approachResult;
    } CasanovaFrame;
    typedef char check_casanova_frame[(sizeof(void *) != 4 || sizeof(CasanovaFrame) == 0x1c) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 playFollowUp : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    typedef char check_interaction_frame[(sizeof(void *) != 4 || sizeof(InteractionFrame) == 0x34) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
    } InteractionResultFrame;
    typedef struct {
        LocalVarEntry header;
        u8 inFront : 1;
        u8 : 7;
        u8 faceTarget : 1;
        u8 : 7;
        REF target;
    } FacingFrame;
    typedef struct {
        LocalVarEntry header;
        u8 playSound : 1;
        u8 : 7;
        s32 sound;
    } ReactFrame;
    enum { WarningSound = 15 };
    CasanovaFrame *pFrame = (CasanovaFrame *)__ob_rt_frame(pSS);
    M02_M02_Casanova_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(InteractionFrame));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(InteractionFrame);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((volatile InteractionFrame *)pFrame->header.m_pNextVariables)->target = variables->companion;
        ((volatile InteractionFrame *)pFrame->header.m_pNextVariables)->followUp = NULL;
        ((volatile InteractionFrame *)pFrame->header.m_pNextVariables)->playFollowUp = 0;
        __ob_rt_call(pSS, &pFrame->header, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile CasanovaFrame *)pFrame)->approachResult =
            ((InteractionResultFrame *)pFrame->header.m_pNextVariables)->result;
        ((volatile FacingFrame *)pFrame->header.m_pNextVariables)->target = variables->companion;
        ((volatile FacingFrame *)pFrame->header.m_pNextVariables)->faceTarget = 0;
        __ob_rt_call(pSS, &pFrame->header, 3, &Alllevels_Poodle_TurnTowardsObject_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile CasanovaFrame *)pFrame)->companionInFront =
            ((FacingFrame *)pFrame->header.m_pNextVariables)->inFront;
        pFrame->header.m_lFunctionIndex = 4;
        return 0.5f;
    case 4:
        ((volatile ReactFrame *)pFrame->header.m_pNextVariables)->playSound = 0;
        ((volatile ReactFrame *)pFrame->header.m_pNextVariables)->sound = WarningSound;
        __ob_rt_call(pSS, &pFrame->header, 5, &Alllevels_Poodle_PlayBark_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->header.m_lFunctionIndex = 6;
        return 0.5f;
    case 6:
        ((volatile ReactFrame *)pFrame->header.m_pNextVariables)->playSound = 0;
        ((volatile ReactFrame *)pFrame->header.m_pNextVariables)->sound = WarningSound;
        __ob_rt_call(pSS, &pFrame->header, 7, &Alllevels_Poodle_PlayBark_fc);
        return SC_CONTINUE;
    case 7:
        pFrame->header.m_lFunctionIndex = 8;
        return 0.5f;
    case 8:
        ((volatile ReactFrame *)pFrame->header.m_pNextVariables)->playSound = 0;
        ((volatile ReactFrame *)pFrame->header.m_pNextVariables)->sound = WarningSound;
        __ob_rt_call(pSS, &pFrame->header, 9, &Alllevels_Poodle_PlayBark_fc);
        return SC_CONTINUE;
    case 9:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->companion) < 200.0f) {
            ((volatile ScriptStateTransitionFrame *)pFrame->header.m_pNextVariables)->target = &M02_M02_Casanova_SearchForMasterState;
            __ob_rt_call_state(pSS, &pFrame->header, 10, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 10:
    default:
        pFrame->header.m_lFunctionIndex = 1;
        if (!SF.CheckTimeout())
            goto resume;
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->header.m_pNextVariables);
        pFrame->header.m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M02_M02_Casanova_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m02_doshit:
        M02_M02_Casanova_on_m02_doshit(pSS, msg, pData);
        return;
    case MSG_m02_idied:
        M02_M02_Casanova_on_m02_idied(pSS, msg, pData);
        return;
    case MSG_m02_dogstopcrying:
        M02_M02_Casanova_on_m02_dogstopcrying(pSS, msg, pData);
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

f32 M02_M02_Casanova_SitState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_PlaySitAnimation_fc);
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

f32 M02_M02_Casanova_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Casanova_root_enter_fc);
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

void M02_M02_Casanova_StaticImports(ScriptState *pSS) {
}

void M02_M02_Casanova_Initialize(void) {
}

void M02_M02_Casanova_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Casanova_UnpackStaticResources(ScriptState *pSS) {
}
