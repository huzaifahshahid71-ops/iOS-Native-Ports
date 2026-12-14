#include "openblood/decompiled.h"
#include "Alllevels/Dog.h"
#include "payloads.h"
#include "module-support.h"

#define M05_M05_DOG_VARIABLES \
    ALLLEVELS_DOG_VARIABLES \
    union { \
        u32 dogFlags2; \
        struct { \
            u8 flag1CC_0 : 1; \
            u8 chasingHitman : 1; \
            u8 runningToObject : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 nextAlertTime; \
    REF intruder; \
    REF yardBox; \
    REF importedRef1DC; \
    REF fenceZone; \
    REF yardZone; \
    REF dogGuard; \
    REF returnWaypoint; \
    REF fencePointList; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    target3;

typedef struct {
    M05_M05_DOG_VARIABLES
} M05_M05_Dog_Variables;
typedef char check_m05_m05_dog_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Dog_Variables) == 0x1f8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstMoveResult;
    s32 secondMoveResult;
} M05_M05_Dog_EnterIdle_Frame;
typedef char check_m05_m05_dog_enteridle_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dog_EnterIdle_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstMoveResult;
    s32 secondMoveResult;
} M05_M05_Dog_F3_Frame;
typedef char check_m05_m05_dog_f3_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dog_F3_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)closest;
    REF target;
    REF pointList;
    u8 nr;
    u8 unknown21;
    u16 distancebetweenobjects2;
    s32 distancebetweenobjects;
    u32 ref;
} M05_M05_Dog_FindClosestObjectInList_Frame;
typedef char check_m05_m05_dog_findclosestobjectinlist_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dog_FindClosestObjectInList_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    u8 beforeTarget[SC_MEMBER_OFFSET(M05_M05_Dog_FindClosestObjectInList_Frame, pointList)];
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)target;
} M05_M05_Dog_FindClosestObjectInList_TargetWord;

typedef struct {
    LocalVarEntry header;
    s32 chaseResult;
    REF fencePoint;
    s32 fenceMoveResult;
} M05_M05_Dog_ChaseHitmanState_run_Frame;
typedef char check_m05_m05_dog_chasehitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dog_ChaseHitmanState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF fencePoint;
    s32 moveResult;
} M05_M05_Dog_FetchClosestObjectState_run_Frame;
typedef char check_m05_m05_dog_fetchclosestobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dog_FetchClosestObjectState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)target;
    const STATECONTROLLER **enterStates;
} M05_M05_Dog_RunToClosestObjectState_run_Frame;
typedef char check_m05_m05_dog_runtoclosestobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dog_RunToClosestObjectState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const STATECONTROLLER Alllevels_Dog_ChaseAndBiteTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_PlayBarkSound_fc;
extern const STATECONTROLLER Alllevels_Dog_state3;
extern const STATECONTROLLER Alllevels_Dog_DieState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_root_enter_fc;
extern const STATECONTROLLER Alllevels_Dog_EatItemState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_ClassifyPerceptionLevel_fc;
extern const STATECONTROLLER Alllevels_Dog_ReactToSoundState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_PlayLieAnimation_fc;
extern const STATECONTROLLER Alllevels_Dog_NeedsState;
extern const FUNCTIONCONTROLLER Alllevels_Dog_AfterBarkSound_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Dog_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Dog_ChaseHitmanState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_ChaseHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_ChaseHitmanState_run_fc;
const STATECONTROLLER M05_M05_Dog_ChaseHitmanState;
const FUNCTIONCONTROLLER M05_M05_Dog_StartChaseHitmanState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_StartChaseHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_StartChaseHitmanState_run_fc;
const STATECONTROLLER M05_M05_Dog_StartChaseHitmanState;
const FUNCTIONCONTROLLER M05_M05_Dog_FetchClosestObjectState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_FetchClosestObjectState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_FetchClosestObjectState_run_fc;
const STATECONTROLLER M05_M05_Dog_FetchClosestObjectState;
const FUNCTIONCONTROLLER M05_M05_Dog_RelaxState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_RelaxState_run_fc;
const STATECONTROLLER M05_M05_Dog_RelaxState;
const FUNCTIONCONTROLLER M05_M05_Dog_ChooseStateForNeed_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_FindClosestObjectInList_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_EnterIdle_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_RunToClosestObjectState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_RunToClosestObjectState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_RunToClosestObjectState_run_fc;
const STATECONTROLLER M05_M05_Dog_RunToClosestObjectState;
const FUNCTIONCONTROLLER M05_M05_Dog_RunToClosestObject_fc;
const FUNCTIONCONTROLLER M05_M05_Dog_root_run_fc;
const STATECONTROLLER M05_M05_Dog_root;
const FUNCTIONCONTROLLER M05_M05_Dog_PlayPostureTransitionAnimation_fc;
f32 M05_M05_Dog_ChaseHitmanState_enter(ScriptState *pSS);
f32 M05_M05_Dog_ChaseHitmanState_destroy(ScriptState *pSS);
void M05_M05_Dog_ChaseHitmanState_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Dog_ChaseHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Dog_ChaseHitmanState_run(ScriptState *pSS);
f32 M05_M05_Dog_StartChaseHitmanState_enter(ScriptState *pSS);
f32 M05_M05_Dog_StartChaseHitmanState_destroy(ScriptState *pSS);
f32 M05_M05_Dog_StartChaseHitmanState_run(ScriptState *pSS);
f32 M05_M05_Dog_FetchClosestObjectState_enter(ScriptState *pSS);
f32 M05_M05_Dog_FetchClosestObjectState_destroy(ScriptState *pSS);
f32 M05_M05_Dog_FetchClosestObjectState_run(ScriptState *pSS);
f32 M05_M05_Dog_RelaxState_enter(ScriptState *pSS);
f32 M05_M05_Dog_RelaxState_run(ScriptState *pSS);
f32 M05_M05_Dog_ChooseStateForNeed(ScriptState *pSS);
f32 M05_M05_Dog_root_enter(ScriptState *pSS);
f32 M05_M05_Dog_FindClosestObjectInList(ScriptState *pSS);
void M05_M05_Dog_Imports(ScriptState *pSS);
void M05_M05_Dog_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Dog_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Dog_on_m05_guardorderdogattack(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Dog_on_m05_guardorderdogrelax(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Dog_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Dog_EnterIdle(ScriptState *pSS);
f32 M05_M05_Dog_RunToClosestObjectState_enter(ScriptState *pSS);
f32 M05_M05_Dog_RunToClosestObjectState_destroy(ScriptState *pSS);
f32 M05_M05_Dog_RunToClosestObjectState_run(ScriptState *pSS);
f32 M05_M05_Dog_RunToClosestObject(ScriptState *pSS);
void M05_M05_Dog_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Dog_root_run(ScriptState *pSS);
void M05_M05_Dog_StaticImports(ScriptState *pSS);
void M05_M05_Dog_Initialize(void);
f32 M05_M05_Dog_PlayPostureTransitionAnimation(ScriptState *pSS);
void M05_M05_Dog_UnpackResources(ScriptState *pSS);
void M05_M05_Dog_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Dog_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M05_M05_Dog_EnterIdle_fc,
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
    &Alllevels_Dog_AfterBarkSound_fc,
    &Alllevels_Dog_PlayBarkSound_fc,
    &Alllevels_Dog_RelieveSelf_fc,
    &M05_M05_Dog_ChooseStateForNeed_fc,
    &M05_M05_Dog_PlayPostureTransitionAnimation_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_PlayBarkSound = 76
};
static const STATECONTROLLER *const M05_M05_Dog_virtual_states[] = {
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
    &M05_M05_Dog_RunToClosestObjectState,
    &M05_M05_Dog_StartChaseHitmanState,
};
enum {
    VState_ChaseAndBiteTargetState = 8
};
const FUNCTIONCONTROLLER M05_M05_Dog_ChaseHitmanState_enter_fc = { M05_M05_Dog_ChaseHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_ChaseHitmanState_destroy_fc = { M05_M05_Dog_ChaseHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_ChaseHitmanState_run_fc = { M05_M05_Dog_ChaseHitmanState_run, sizeof(M05_M05_Dog_ChaseHitmanState_run_Frame), SC_LOCALS_SIZE(M05_M05_Dog_ChaseHitmanState_run_Frame, chaseResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_StartChaseHitmanState_enter_fc = { M05_M05_Dog_StartChaseHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_StartChaseHitmanState_destroy_fc = { M05_M05_Dog_StartChaseHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_StartChaseHitmanState_run_fc = { M05_M05_Dog_StartChaseHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_FetchClosestObjectState_enter_fc = { M05_M05_Dog_FetchClosestObjectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_FetchClosestObjectState_destroy_fc = { M05_M05_Dog_FetchClosestObjectState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_FetchClosestObjectState_run_fc = { M05_M05_Dog_FetchClosestObjectState_run, sizeof(M05_M05_Dog_FetchClosestObjectState_run_Frame), SC_LOCALS_SIZE(M05_M05_Dog_FetchClosestObjectState_run_Frame, fencePoint), 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_RelaxState_enter_fc = { M05_M05_Dog_RelaxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_RelaxState_run_fc = { M05_M05_Dog_RelaxState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_ChooseStateForNeed_fc = { M05_M05_Dog_ChooseStateForNeed, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_root_enter_fc = { M05_M05_Dog_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_FindClosestObjectInList_fc = { M05_M05_Dog_FindClosestObjectInList, sizeof(M05_M05_Dog_FindClosestObjectInList_Frame), SC_LOCALS_SIZE(M05_M05_Dog_FindClosestObjectInList_Frame, nr), 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_EnterIdle_fc = { M05_M05_Dog_EnterIdle, sizeof(M05_M05_Dog_EnterIdle_Frame), SC_LOCALS_SIZE(M05_M05_Dog_EnterIdle_Frame, firstMoveResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_RunToClosestObjectState_enter_fc = { M05_M05_Dog_RunToClosestObjectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_RunToClosestObjectState_destroy_fc = { M05_M05_Dog_RunToClosestObjectState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_RunToClosestObjectState_run_fc = { M05_M05_Dog_RunToClosestObjectState_run, sizeof(M05_M05_Dog_RunToClosestObjectState_run_Frame), SC_LOCALS_SIZE(M05_M05_Dog_RunToClosestObjectState_run_Frame, target), 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_RunToClosestObject_fc = { M05_M05_Dog_RunToClosestObject, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_root_run_fc = { M05_M05_Dog_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dog_PlayPostureTransitionAnimation_fc = { M05_M05_Dog_PlayPostureTransitionAnimation, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Dog_root = { &M05_M05_Dog_root_run_fc, &M05_M05_Dog_root_enter_fc, 0, 0, M05_M05_Dog_functions, 1, 4, &Alllevels_Dog_root, 0 };
const STATECONTROLLER M05_M05_Dog_ChaseHitmanState = { &M05_M05_Dog_ChaseHitmanState_run_fc, &M05_M05_Dog_ChaseHitmanState_enter_fc, &M05_M05_Dog_ChaseHitmanState_destroy_fc, M05_M05_Dog_ChaseHitmanState_messages, M05_M05_Dog_functions, 2, 4, &M05_M05_Dog_root, 0 };
const STATECONTROLLER M05_M05_Dog_StartChaseHitmanState = { &M05_M05_Dog_StartChaseHitmanState_run_fc, &M05_M05_Dog_StartChaseHitmanState_enter_fc, &M05_M05_Dog_StartChaseHitmanState_destroy_fc, 0, M05_M05_Dog_functions, 2, 4, &M05_M05_Dog_root, 0 };
const STATECONTROLLER M05_M05_Dog_FetchClosestObjectState = { &M05_M05_Dog_FetchClosestObjectState_run_fc, &M05_M05_Dog_FetchClosestObjectState_enter_fc, &M05_M05_Dog_FetchClosestObjectState_destroy_fc, 0, M05_M05_Dog_functions, 2, 4, &M05_M05_Dog_root, 0 };
const STATECONTROLLER M05_M05_Dog_RelaxState = { &M05_M05_Dog_RelaxState_run_fc, &M05_M05_Dog_RelaxState_enter_fc, 0, 0, M05_M05_Dog_functions, 2, 4, &M05_M05_Dog_root, 0 };
const STATECONTROLLER M05_M05_Dog_RunToClosestObjectState = { &M05_M05_Dog_RunToClosestObjectState_run_fc, &M05_M05_Dog_RunToClosestObjectState_enter_fc, &M05_M05_Dog_RunToClosestObjectState_destroy_fc, 0, M05_M05_Dog_functions, 2, 4, &M05_M05_Dog_root, 0 };
static const SCRIPTIMPORT M05_M05_Dog_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Dog_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Dog = {
    "M05_M05_Dog",
    sizeof(M05_M05_Dog_Variables),
    sizeof(Alllevels_Dog_StateVariables),
    &M05_M05_Dog_root,
    &__ob_script_Alllevels_Dog,
    M05_M05_Dog_virtual_states,
    M05_M05_Dog_ProcessMessage,
    M05_M05_Dog_Initialize,
    M05_M05_Dog_statics,
    M05_M05_Dog_Imports,
    M05_M05_Dog_StaticImports,
    M05_M05_Dog_UnpackResources,
    M05_M05_Dog_UnpackStaticResources,
    M05_M05_Dog_properties
};

f32 M05_M05_Dog_ChaseHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M05_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M05_M05_Dog_ChaseHitmanState_destroy_Children;

f32 M05_M05_Dog_ChaseHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Dog_ChaseHitmanState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Dog_ChaseHitmanState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Dog_ChaseHitmanState_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    const SCRIPTCREATOR *parentCreator;
    void (*parentProcessMessage)(ScriptState *, u16, void *);

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 4, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
    if (pSS->m_pMessageHandler != NULL) {
loop_3:
        parentCreator = pSS->m_pMessageHandler->m_pParentCreator;
        parentProcessMessage = pSS->m_pMessageHandler->ProcessMessage;
        pSS->m_pMessageHandler = parentCreator;
        if (parentProcessMessage != NULL) {
            parentProcessMessage(pSS, msg, pData);
        } else if (parentCreator != NULL) {
            goto loop_3;
        }
    }
    SF.Free(callFrame);
}

void M05_M05_Dog_ChaseHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_pathfinished:
        M05_M05_Dog_ChaseHitmanState_on_pathfinished(pSS, msg, pData);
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

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    LocalVarEntry header;
    M05_M05_Dog_FindClosestObjectInList_Frame M05_M05_Dog_FindClosestObjectInList;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Dog_ChaseHitmanState_run_Children;

f32 M05_M05_Dog_ChaseHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile s32 chaseResult;
        volatile REF fencePoint;
        volatile s32 fenceMoveResult;
    } DogState1Frame;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 maxDistance;
        f32 stopDistance;
        REF target;
        sptr mode;
    } ChaseArguments;
    typedef struct {
        LocalVarEntry header;
        REF closestPoint;
        REF target;
        REF pointList;
    } ClosestPointArguments;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad15[3];
        volatile s32 barkCount;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *volatile) unusedState;
    } BarkArguments;

    enum {
        MinCallFrameSize = sizeof(M05_M05_Dog_ChaseHitmanState_run_Children),
        BarkVirtualSlot = 0x130 / 4,
        ReturnVirtualSlot = 0xC / 4,
        FlagGuardNotified = 0x2
    };
    u16 allocSize = MinCallFrameSize;
    v3 hitmanPos;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Dog_Variables *vars = pSS->m_pScriptVariables;
    DogState1Frame *frame = (DogState1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, BarkVirtualSlot)->m_lInputSize;
        LocalVarEntry *next;
        if (allocSize < slotSize) {
            allocSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, ReturnVirtualSlot)->m_lInputSize;
        if (allocSize < slotSize) {
            allocSize = slotSize;
        }
        next = SF.Alloc(allocSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = allocSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Dog_PlayPostureTransitionAnimation_fc);
        return SC_CONTINUE;
    case 2:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) > 300.0f) {
            volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
            args->clip = vars->barkAnim;
            args->mirror = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
            return SC_CONTINUE;
        }
stop_upper_body:
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Scene__Getobjectposition(&hitmanPos, Alllevels_Perceptionconverter_savedHitman);
        if (ScriptImports.Scene__Isposinsidebox(vars->yardBox, &hitmanPos)) {
            volatile ChaseArguments *args = (volatile ChaseArguments *)pFrame->m_pNextVariables;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            args->stopDistance = -200.0f;
            args->mode = 0;
            args->maxDistance = 20.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        } else {
            volatile ClosestPointArguments *args = (volatile ClosestPointArguments *)pFrame->m_pNextVariables;
            args->pointList = (REF)vars->target3;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 6, &M05_M05_Dog_FindClosestObjectInList_fc);
            return SC_CONTINUE;
        }
    case 4:
        frame->chaseResult = ((const volatile ChaseArguments *)pFrame->m_pNextVariables)->result;
        goto stop_upper_body;
    case 5:
        frame->fenceMoveResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        goto stop_upper_body;
    case 6: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        frame->fencePoint = ((const ClosestPointArguments *)pFrame->m_pNextVariables)->closestPoint;
        args->target = frame->fencePoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 7:
        if (vars->dogGuard != 0 && !(vars->dogFlags2 & FlagGuardNotified) &&
            ScriptImports.Engine__Gettime() > (f32)vars->nextAlertTime) {
            f32 nextTime = ScriptImports.Engine__Gettime() + 30.0f;
            vars->chasingHitman = 1;
            vars->nextAlertTime = (s32)nextTime;
            SF.SendScriptCommand(vars->dogGuard, MSG_m05_lookfordog, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        }
    case 8:
        ((BarkArguments *)pFrame->m_pNextVariables)->flags.b0 = 1;
        ((BarkArguments *)pFrame->m_pNextVariables)->unusedState = 0;
        ((BarkArguments *)pFrame->m_pNextVariables)->barkCount = 1;
        __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, BarkVirtualSlot));
        return SC_CONTINUE;
    case 9:
        if (ScriptImports.Silevelcontrol__Ishitmantrespassing() == 0 &&
            ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) == 0) {
            __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, ReturnVirtualSlot));
            return SC_CONTINUE;
        }
    case 11:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 10:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_NeedsState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M05_M05_Dog_StartChaseHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dog_StartChaseHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->runningToObject = 0;
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dog_StartChaseHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayBarkSound)->m_lInputSize;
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
        ((volatile Alllevels_Dog_PlayBarkSound_Frame *)pFrame->m_pNextVariables)->flag = 1;
        ((volatile Alllevels_Dog_PlayBarkSound_Frame *)pFrame->m_pNextVariables)->sound = eAudioEvent_NONE;
        ((volatile Alllevels_Dog_PlayBarkSound_Frame *)pFrame->m_pNextVariables)->barkingMode = 1;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayBarkSound));
        return SC_CONTINUE;
    case 2:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Dog_ChaseHitmanState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M05_M05_Dog_FetchClosestObjectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dog_FetchClosestObjectState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    LocalVarEntry header;
    M05_M05_Dog_FindClosestObjectInList_Frame M05_M05_Dog_FindClosestObjectInList;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Dog_FetchClosestObjectState_run_Children;

f32 M05_M05_Dog_FetchClosestObjectState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile REF fencePoint;
        s32 moveResult;
    } DogState3Frame;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        REF closestPoint;
        REF target;
        REF pointList;
    } ClosestPointArguments;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad15[3];
        volatile s32 barkCount;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *volatile) unusedState;
    } BarkArguments;

    enum {
        MinCallFrameSize = sizeof(M05_M05_Dog_FetchClosestObjectState_run_Children),
        BarkVirtualSlot = 0x130 / 4,
        ReturnVirtualSlot = 0xC / 4,
        FlagFenceIntruderPresent = 0x1
    };
    u16 allocSize = MinCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Dog_Variables *vars = pSS->m_pScriptVariables;
    DogState3Frame *frame = (DogState3Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, BarkVirtualSlot)->m_lInputSize;
        LocalVarEntry *next;
        if (allocSize < slotSize) {
            allocSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, ReturnVirtualSlot)->m_lInputSize;
        if (allocSize < slotSize) {
            allocSize = slotSize;
        }
        next = SF.Alloc(allocSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = allocSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Dog_PlayPostureTransitionAnimation_fc);
        return SC_CONTINUE;
    case 2: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->barkAnim;
        args->mirror = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile ClosestPointArguments *args = (volatile ClosestPointArguments *)pFrame->m_pNextVariables;
        args->pointList = vars->fencePointList;
        args->target = vars->intruder;
        __ob_rt_call(pSS, pFrame, 5, &M05_M05_Dog_FindClosestObjectInList_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->moveResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 5: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        frame->fencePoint = ((const ClosestPointArguments *)pFrame->m_pNextVariables)->closestPoint;
        args->target = frame->fencePoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 6:
        ((BarkArguments *)pFrame->m_pNextVariables)->flags.b0 = 0;
        ((BarkArguments *)pFrame->m_pNextVariables)->unusedState = 0;
        ((BarkArguments *)pFrame->m_pNextVariables)->barkCount = 2;
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, BarkVirtualSlot));
        return SC_CONTINUE;
    case 7:
        if (!(vars->dogFlags2 & FlagFenceIntruderPresent)) {
            __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, ReturnVirtualSlot));
            return SC_CONTINUE;
        }
    case 9:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_NeedsState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M05_M05_Dog_RelaxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Dog_NeedsState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dog_RelaxState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_NeedsState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M05_M05_Dog_ChooseStateForNeed(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dog_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        pScriptVariables->nextAlertTime = 0;
        pScriptVariables->flag1CC_0 = 0;
        pScriptVariables->chasingHitman = 0;
        pScriptVariables->runningToObject = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dog_FindClosestObjectInList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Dog_FindClosestObjectInList_Frame *frame;
    volatile M05_M05_Dog_FindClosestObjectInList_Frame *vframe;
    s8 nr2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Dog_FindClosestObjectInList_Frame *)pFrame;
    vframe = (volatile M05_M05_Dog_FindClosestObjectInList_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->ref = ScriptImports.Zlist__Getref(vframe->pointList, 0);
        vframe->distancebetweenobjects2 = 0x7D00;
        vframe->nr = 0;
        for (;;) {
        case 2:
        case 4:
            nr2 = (s8)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(vframe->pointList)) {
                break;
            }
            vframe->distancebetweenobjects = (s32)ScriptImports.Scene__Getdistancebetweenobjects(vframe->target, ScriptImports.Zlist__Getref(vframe->pointList, (s32)(s8)vframe->nr));
            if (vframe->distancebetweenobjects < (s16)vframe->distancebetweenobjects2) {
                vframe->distancebetweenobjects2 = (u16)vframe->distancebetweenobjects;
                vframe->ref = ScriptImports.Zlist__Getref(vframe->pointList, (s32)(s8)vframe->nr);
            }
        case 3:
            vframe->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        *(volatile u32 *)&frame->closest = vframe->ref;
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Dog_Imports(ScriptState *pSS) {
    M05_M05_Dog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Dog_Imports(pSS);
    SF.Input(&pScriptVariables->returnWaypoint, sizeof(pScriptVariables->returnWaypoint));
    SF.Input(&pScriptVariables->dogGuard, sizeof(pScriptVariables->dogGuard));
    SF.Input(&pScriptVariables->yardBox, sizeof(pScriptVariables->yardBox));
    SF.Input(&pScriptVariables->importedRef1DC, sizeof(pScriptVariables->importedRef1DC));
    SF.Input(&pScriptVariables->fenceZone, sizeof(pScriptVariables->fenceZone));
    SF.Input(&pScriptVariables->yardZone, sizeof(pScriptVariables->yardZone));
    SF.Input(&pScriptVariables->fencePointList, sizeof(pScriptVariables->fencePointList));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
}

typedef union {
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Dog_on_checkinsideenter_Children;

void M05_M05_Dog_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF zone;
        REF actor;
    } ZoneEnterEvent;
    typedef struct {
        LocalVarEntry header;
        REF source;
        ePerceptionInfo info;
        eInterestlevel level;
        ePerceptionType type;
    } DogAlertArguments;

    enum { CallFrameSize = sizeof(M05_M05_Dog_on_checkinsideenter_Children),
        FlagFenceIntruderPresent = 0x1 };
    M05_M05_Dog_Variables *vars = pSS->m_pScriptVariables;
    const ZoneEnterEvent *event = pData;
    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->zone == vars->fenceZone) {
        vars->dogFlags2 |= FlagFenceIntruderPresent;
        if (vars->perception.level == eInterestlevel_Neutral) {
            vars->intruder = event->actor;
            ((ScriptStateTransitionFrame *)frame)->target = &M05_M05_Dog_FetchClosestObjectState;
            __ob_rt_call_state(pSS, frame, 9, &__ob_rt_change_state);
        }
    } else if (event->zone == vars->yardZone) {
        volatile DogAlertArguments *args = (volatile DogAlertArguments *)frame;
        args->type = ePerceptionType_Sound_Distraction;
        args->level = eInterestlevel_Interesting;
        args->source = event->actor;
        args->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, frame, 10, &SendPerception_fc);
    }
    SF.Free(frame);
}

void M05_M05_Dog_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    LocalVarEntry *callFrame;
    s32 triggerArea;
    M05_M05_Dog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    triggerArea = payload->area;
    if (triggerArea == pScriptVariables->fenceZone) {
        pScriptVariables->flag1CC_0 = 0;
free_call_frame:
        SF.Free(callFrame);
        return;
    }
    if (triggerArea == pScriptVariables->yardBox) {
        __ob_rt_call(pSS, callFrame, 0xB, &M05_M05_Dog_RunToClosestObject_fc);
    }
    goto free_call_frame;
}

typedef union {
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Dog_on_m05_guardorderdogattack_Children;

void M05_M05_Dog_on_m05_guardorderdogattack(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(M05_M05_Dog_on_m05_guardorderdogattack_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    {
        Alllevels_Perceptionconverter_SetFightTarget_Frame *args = (Alllevels_Perceptionconverter_SetFightTarget_Frame *)stateFrame;
        args->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        args->dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
    }
    __ob_rt_call(pSS, stateFrame, 5, &Alllevels_Perceptionconverter_SetFightTarget_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_ChaseAndBiteTargetState);
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M05_M05_Dog_on_m05_guardorderdogrelax(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Dog_RelaxState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M05_M05_Dog_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

    enum { CallFrameSize = sizeof(ScriptStateTransitionFrame),
        FlagIgnoreHitman = 0x4 };
    const M05_M05_Dog_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_HitmanVisible &&
        (vars->perception.level) < 2U &&
        !(vars->dogFlags2 & FlagIgnoreHitman)) {
        ((ScriptStateTransitionFrame *)frame)->target = &M05_M05_Dog_ChaseHitmanState;
        __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
} M05_M05_Dog_EnterIdle_Children;

f32 M05_M05_Dog_EnterIdle(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord baseFlags;
        u8 beforeHomePoint[SC_MEMBER_OFFSET(M05_M05_Dog_Variables, sleepPoint) - SC_MEMBER_OFFSET(M05_M05_Dog_Variables, lastVisualFlags)];
        ScriptReference homePoint;
        u8 beforeDogFlags[SC_MEMBER_OFFSET(M05_M05_Dog_Variables, dogFlags2) - SC_MEMBER_OFFSET(M05_M05_Dog_Variables, areaObject)];
        ScriptFlagWord dogFlags;
        u8 beforeWaypoint[SC_MEMBER_OFFSET(M05_M05_Dog_Variables, returnWaypoint) - SC_MEMBER_OFFSET(M05_M05_Dog_Variables, nextAlertTime)];
        REF returnWaypoint;
    } DogVariables;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;

    enum { CallFrameSize = sizeof(M05_M05_Dog_EnterIdle_Children),
        CleanupIndex = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DogVariables *vars = pSS->m_pScriptVariables;
    M05_M05_Dog_F3_Frame *frame = (M05_M05_Dog_F3_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = CleanupIndex;
    }
    case 1: {
        volatile ApproachArguments *args;
        vars->dogFlags.bits.b1 = 0;
        vars->baseFlags.bits.b1 = 1;
        args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->returnWaypoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        frame->firstMoveResult = args->moveResult;
        args->target = (REF)vars->homePoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->secondMoveResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Dog_EnterIdle_fc);
        return SC_CONTINUE;
    case 4:
        if (__ob_rt_check_timeout(pSS, CleanupIndex)) {
            return 0.0f;
        }
    case CleanupIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        vars->baseFlags.bits.b1 = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dog_RunToClosestObjectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Dangerous;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dog_RunToClosestObjectState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    LocalVarEntry header;
    M05_M05_Dog_FindClosestObjectInList_Frame M05_M05_Dog_FindClosestObjectInList;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Dog_RunToClosestObjectState_run_Children;

f32 M05_M05_Dog_RunToClosestObjectState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Dog_RunToClosestObjectState_run_Frame *frame;
    const volatile M05_M05_Dog_RunToClosestObjectState_run_Frame *vframe;
    LocalVarEntry *next;
    M05_M05_Dog_FindClosestObjectInList_Frame *next2;
    LocalVarEntry *child;
    M05_M05_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Dog_RunToClosestObjectState_run_Frame *)pFrame;
    vframe = (const volatile M05_M05_Dog_RunToClosestObjectState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Dog_RunToClosestObjectState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Dog_RunToClosestObjectState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopMovement_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((M05_M05_Dog_FindClosestObjectInList_Frame *)next)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        ((M05_M05_Dog_FindClosestObjectInList_TargetWord *)next)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))pScriptVariables->target3;
        __ob_rt_call(pSS, pFrame, 4, &M05_M05_Dog_FindClosestObjectInList_fc);
        return SC_CONTINUE;
    case 3: {
        ScriptStateTransitionFrame *pTransition = (ScriptStateTransitionFrame *)pFrame->m_pNextVariables;
        const STATECONTROLLER **pEnterStates = ((const STATECONTROLLER **)((Alllevels_Basefunc_RunToWaypoint_Frame *)pTransition)->result);
        pTransition->target = &M05_M05_Dog_StartChaseHitmanState;
        frame->enterStates = pEnterStates;
    }
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        next2 = (M05_M05_Dog_FindClosestObjectInList_Frame *)pFrame->m_pNextVariables;
        frame->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))next2->closest;
        ((volatile Alllevels_Basefunc_RunToWaypoint_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))vframe->target;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)next2)->followUp = 0;
        *(volatile u8 *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)next2)->seatIndex = *(volatile u8 *)&next2->target | 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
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

f32 M05_M05_Dog_RunToClosestObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Dog_Variables *pScriptVariables;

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
        pScriptVariables->runningToObject = 1;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Dog_RunToClosestObjectState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Dog_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M05_M05_Dog_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M05_M05_Dog_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m05_guardorderdogrelax:
        M05_M05_Dog_on_m05_guardorderdogrelax(pSS, msg, pData);
        return;
    case MSG_m05_guardorderdogattack:
        M05_M05_Dog_on_m05_guardorderdogattack(pSS, msg, pData);
        return;
    case MSG_perception:
        M05_M05_Dog_on_perception(pSS, msg, pData);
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

f32 M05_M05_Dog_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Dog_root_enter_fc);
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

void M05_M05_Dog_StaticImports(ScriptState *pSS) {
}

void M05_M05_Dog_Initialize(void) {
}

f32 M05_M05_Dog_PlayPostureTransitionAnimation(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Dog_Variables *pScriptVariables;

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
    case 1:
        if (pScriptVariables->lieStage == 2) {
            next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            pScriptVariables->lieStage = 1;
            next->clip = pScriptVariables->lieToSitAnim;
            next->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
check_lie_down_stage:
        if (pScriptVariables->lieStage == 1) {
            next2 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            {
                s32 reaction = pScriptVariables->lieStage;
                pScriptVariables->lieStage = 0;
                next2->clip = pScriptVariables->sitToStandAnim;
                next2->playbackMode = reaction;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    case 2:
        goto check_lie_down_stage;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Dog_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Dog_UnpackStaticResources(ScriptState *pSS) {
}
