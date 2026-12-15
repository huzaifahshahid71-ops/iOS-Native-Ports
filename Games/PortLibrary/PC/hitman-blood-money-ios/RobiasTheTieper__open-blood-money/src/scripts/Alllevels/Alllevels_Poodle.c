#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Poodle.h"
#include "payloads.h"
#include "Alllevels/Basefunc.h"

typedef struct {
    LocalVarEntry header;
    u8 flag;
    u8 unknown15[3];
} Alllevels_Poodle_SetCanRelieveSelf_Frame;
typedef char check_alllevels_poodle_setcanrelieveself_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_SetCanRelieveSelf_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSoundPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Basefunc_Imports(ScriptState *pSS);
extern REF Alllevels_Basefunc_savedCoverList;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Poodle_F73_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayBark_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayBarkAnimationOnly_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ChangeStateByMaxNeed_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_DieState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_DieState_run_fc;
const STATECONTROLLER Alllevels_Poodle_DieState;
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayIdleBehavior_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ReturnToOwnerIfTooFar_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ClassifyPerceptionLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_GetOwner_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ChaseTargetState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_EatItemState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_EatItemState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_EatItemState_run_fc;
const STATECONTROLLER Alllevels_Poodle_EatItemState;
const FUNCTIONCONTROLLER Alllevels_Poodle_InspectItemState_run_fc;
const STATECONTROLLER Alllevels_Poodle_InspectItemState;
const FUNCTIONCONTROLLER Alllevels_Poodle_ChaseTargetState_run_fc;
const STATECONTROLLER Alllevels_Poodle_ChaseTargetState;
const FUNCTIONCONTROLLER Alllevels_Poodle_IsHitmanHoldingFood_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_PlaySitOrLieAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_MoveRandomlyAroundOwner_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ChooseRandomPositionNearOwner_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_StayWithOwnerState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_CarriedByOwnerState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_CarriedByOwnerState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_CarriedByOwnerState_run_fc;
const STATECONTROLLER Alllevels_Poodle_CarriedByOwnerState;
const FUNCTIONCONTROLLER Alllevels_Poodle_AskToBePickedUpState_run_fc;
const STATECONTROLLER Alllevels_Poodle_AskToBePickedUpState;
const FUNCTIONCONTROLLER Alllevels_Poodle_WanderNearOwnerState_run_fc;
const STATECONTROLLER Alllevels_Poodle_WanderNearOwnerState;
const FUNCTIONCONTROLLER Alllevels_Poodle_FollowOwnerThroughDoorState_run_fc;
const STATECONTROLLER Alllevels_Poodle_FollowOwnerThroughDoorState;
const FUNCTIONCONTROLLER Alllevels_Poodle_BegForFoodState_run_fc;
const STATECONTROLLER Alllevels_Poodle_BegForFoodState;
const FUNCTIONCONTROLLER Alllevels_Poodle_FollowOwnerState_run_fc;
const STATECONTROLLER Alllevels_Poodle_FollowOwnerState;
const FUNCTIONCONTROLLER Alllevels_Poodle_StayWithOwnerState_run_fc;
const STATECONTROLLER Alllevels_Poodle_StayWithOwnerState;
const FUNCTIONCONTROLLER Alllevels_Poodle_RelieveSelfState_run_fc;
const STATECONTROLLER Alllevels_Poodle_RelieveSelfState;
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToDangerousPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToDamageStatus_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToInterestingPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_EnterNearDeathState_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_EnterIdle_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_F75_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_AfterAlertBark_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_AlertBarkState_run_fc;
const STATECONTROLLER Alllevels_Poodle_AlertBarkState;
const FUNCTIONCONTROLLER Alllevels_Poodle_root_run_fc;
const STATECONTROLLER Alllevels_Poodle_root;
const FUNCTIONCONTROLLER Alllevels_Poodle_InitNeedTimes_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_SetOwner_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_SetCanRelieveSelf_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_InitInterestLevels_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_SelectBehaviorStates_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_PerformPoopingSequence_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_PlaySitAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayPostureAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_InvestigateHitmanState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_InvestigateHitmanState_run_fc;
const STATECONTROLLER Alllevels_Poodle_InvestigateHitmanState;
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayTurnAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_TurnTowardsObject_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_StopBloodTrailState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Poodle_StopBloodTrailState_run_fc;
const STATECONTROLLER Alllevels_Poodle_StopBloodTrailState;
f32 Alllevels_Poodle_F73(ScriptState *pSS);
f32 Alllevels_Poodle_PlayBark(ScriptState *pSS);
f32 Alllevels_Poodle_PlayBarkAnimationOnly(ScriptState *pSS);
f32 Alllevels_Poodle_ChangeStateByMaxNeed(ScriptState *pSS);
f32 Alllevels_Poodle_DieState_enter(ScriptState *pSS);
void Alllevels_Poodle_DieState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_DieState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_DieState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_DieState_run(ScriptState *pSS);
f32 Alllevels_Poodle_PlayIdleBehavior(ScriptState *pSS);
f32 Alllevels_Poodle_root_enter(ScriptState *pSS);
f32 Alllevels_Poodle_ReturnToOwnerIfTooFar(ScriptState *pSS);
f32 Alllevels_Poodle_ClassifyPerceptionLevel(ScriptState *pSS);
f32 Alllevels_Poodle_GetOwner(ScriptState *pSS);
void Alllevels_Poodle_Imports(ScriptState *pSS);
f32 Alllevels_Poodle_ChaseTargetState_enter(ScriptState *pSS);
f32 Alllevels_Poodle_EatItemState_enter(ScriptState *pSS);
f32 Alllevels_Poodle_EatItemState_destroy(ScriptState *pSS);
f32 Alllevels_Poodle_EatItemState_run(ScriptState *pSS);
f32 Alllevels_Poodle_InspectItemState_run(ScriptState *pSS);
void Alllevels_Poodle_EatItemState_on_pathcloseddoor(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_EatItemState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_EatItemState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_ChaseTargetState_run(ScriptState *pSS);
f32 Alllevels_Poodle_IsHitmanHoldingFood(ScriptState *pSS);
f32 Alllevels_Poodle_PlaySitOrLieAnimation(ScriptState *pSS);
void Alllevels_Poodle_on_evsmdog_ownerwalksdoor(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_MoveRandomlyAroundOwner(ScriptState *pSS);
f32 Alllevels_Poodle_ChooseRandomPositionNearOwner(ScriptState *pSS);
f32 Alllevels_Poodle_StayWithOwnerState_enter(ScriptState *pSS);
void Alllevels_Poodle_AskToBePickedUpState_on_evsmdog_pickupresponse(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_AskToBePickedUpState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_CarriedByOwnerState_enter(ScriptState *pSS);
f32 Alllevels_Poodle_CarriedByOwnerState_destroy(ScriptState *pSS);
void Alllevels_Poodle_CarriedByOwnerState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_CarriedByOwnerState_on_evsmdog_slip(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_CarriedByOwnerState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_CarriedByOwnerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_CarriedByOwnerState_run(ScriptState *pSS);
f32 Alllevels_Poodle_AskToBePickedUpState_run(ScriptState *pSS);
f32 Alllevels_Poodle_WanderNearOwnerState_run(ScriptState *pSS);
f32 Alllevels_Poodle_FollowOwnerThroughDoorState_run(ScriptState *pSS);
void Alllevels_Poodle_BegForFoodState_on_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_BegForFoodState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_BegForFoodState_run(ScriptState *pSS);
f32 Alllevels_Poodle_FollowOwnerState_run(ScriptState *pSS);
f32 Alllevels_Poodle_StayWithOwnerState_run(ScriptState *pSS);
f32 Alllevels_Poodle_RelieveSelfState_run(ScriptState *pSS);
f32 Alllevels_Poodle_ReactToDangerousPerception(ScriptState *pSS);
f32 Alllevels_Poodle_ReactToDamageStatus(ScriptState *pSS);
f32 Alllevels_Poodle_ReactToInterestingPerception(ScriptState *pSS);
f32 Alllevels_Poodle_EnterNearDeathState(ScriptState *pSS);
f32 Alllevels_Poodle_EnterIdle(ScriptState *pSS);
f32 Alllevels_Poodle_F75(ScriptState *pSS);
f32 Alllevels_Poodle_AfterAlertBark(ScriptState *pSS);
f32 Alllevels_Poodle_ReactToStrangePerception(ScriptState *pSS);
f32 Alllevels_Poodle_ReactToSuspiciousPerception(ScriptState *pSS);
f32 Alllevels_Poodle_ReactToThreateningPerception(ScriptState *pSS);
void Alllevels_Poodle_AlertBarkState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_AlertBarkState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_AlertBarkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_AlertBarkState_run(ScriptState *pSS);
void Alllevels_Poodle_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_root_run(ScriptState *pSS);
void Alllevels_Poodle_StaticImports(ScriptState *pSS);
void Alllevels_Poodle_Initialize(void);
f32 Alllevels_Poodle_InitNeedTimes(ScriptState *pSS);
#ifndef ALLLEVELS_POODLE_OWNERSHIP_HELPERS_IN_MISSION
f32 Alllevels_Poodle_SetOwner(ScriptState *pSS);
f32 Alllevels_Poodle_SetCanRelieveSelf(ScriptState *pSS);
#endif
f32 Alllevels_Poodle_InitInterestLevels(ScriptState *pSS);
f32 Alllevels_Poodle_SelectBehaviorStates(ScriptState *pSS);
f32 Alllevels_Poodle_PerformPoopingSequence(ScriptState *pSS);
f32 Alllevels_Poodle_PlaySitAnimation(ScriptState *pSS);
f32 Alllevels_Poodle_PlayPostureAnimation(ScriptState *pSS);
f32 Alllevels_Poodle_InvestigateHitmanState_enter(ScriptState *pSS);
void Alllevels_Poodle_InvestigateHitmanState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_InvestigateHitmanState_on_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_InvestigateHitmanState_on_pathcloseddoor(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_InvestigateHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Poodle_InvestigateHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Poodle_InvestigateHitmanState_run(ScriptState *pSS);
f32 Alllevels_Poodle_PlayTurnAnimation(ScriptState *pSS);
f32 Alllevels_Poodle_TurnTowardsObject(ScriptState *pSS);
void Alllevels_Poodle_UnpackResources(ScriptState *pSS);
void Alllevels_Poodle_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Poodle_StopBloodTrailState_enter(ScriptState *pSS);
f32 Alllevels_Poodle_StopBloodTrailState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Poodle_functions[] = {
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
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3,
    VSlot_HandleDeath = 67,
    VSlot_PlayTurnAnimation = 82
};
static const STATECONTROLLER *const Alllevels_Poodle_virtual_states[] = {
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
enum {
    VState_DieState = 3
};
const FUNCTIONCONTROLLER Alllevels_Poodle_F73_fc = { Alllevels_Poodle_F73, sizeof(Alllevels_Poodle_F73_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayBark_fc = { Alllevels_Poodle_PlayBark, sizeof(Alllevels_Poodle_PlayBark_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayBarkAnimationOnly_fc = { Alllevels_Poodle_PlayBarkAnimationOnly, sizeof(LocalVarEntry), 0, 0 };
static unsigned short Alllevels_Poodle_ChangeStateByMaxNeed_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Poodle_ChangeStateByMaxNeed_Frame, currentState), SC_MEMBER_END(Alllevels_Poodle_ChangeStateByMaxNeed_Frame, currentState), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Poodle_ChangeStateByMaxNeed_fc = { Alllevels_Poodle_ChangeStateByMaxNeed, sizeof(Alllevels_Poodle_ChangeStateByMaxNeed_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_ChangeStateByMaxNeed_Frame, currentState), Alllevels_Poodle_ChangeStateByMaxNeed_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Poodle_DieState_enter_fc = { Alllevels_Poodle_DieState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_DieState_run_fc = { Alllevels_Poodle_DieState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayIdleBehavior_fc = { Alllevels_Poodle_PlayIdleBehavior, sizeof(Alllevels_Poodle_PlayIdleBehavior_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_PlayIdleBehavior_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_root_enter_fc = { Alllevels_Poodle_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ReturnToOwnerIfTooFar_fc = { Alllevels_Poodle_ReturnToOwnerIfTooFar, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ClassifyPerceptionLevel_fc = { Alllevels_Poodle_ClassifyPerceptionLevel, sizeof(Alllevels_Poodle_ClassifyPerceptionLevel_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_ClassifyPerceptionLevel_Frame, maxRange), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_GetOwner_fc = { Alllevels_Poodle_GetOwner, sizeof(Alllevels_Poodle_GetOwner_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ChaseTargetState_enter_fc = { Alllevels_Poodle_ChaseTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_EatItemState_enter_fc = { Alllevels_Poodle_EatItemState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_EatItemState_destroy_fc = { Alllevels_Poodle_EatItemState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_EatItemState_run_fc = { Alllevels_Poodle_EatItemState_run, sizeof(Alllevels_Poodle_EatItemState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_EatItemState_run_Frame, bitesLeft), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_InspectItemState_run_fc = { Alllevels_Poodle_InspectItemState_run, sizeof(Alllevels_Poodle_InspectItemState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_InspectItemState_run_Frame, endTime), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ChaseTargetState_run_fc = { Alllevels_Poodle_ChaseTargetState_run, sizeof(Alllevels_Poodle_ChaseTargetState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_ChaseTargetState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_IsHitmanHoldingFood_fc = { Alllevels_Poodle_IsHitmanHoldingFood, sizeof(Alllevels_Poodle_IsHitmanHoldingFood_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_PlaySitOrLieAnimation_fc = { Alllevels_Poodle_PlaySitOrLieAnimation, sizeof(Alllevels_Poodle_PlaySitOrLieAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_PlaySitOrLieAnimation_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_MoveRandomlyAroundOwner_fc = { Alllevels_Poodle_MoveRandomlyAroundOwner, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ChooseRandomPositionNearOwner_fc = { Alllevels_Poodle_ChooseRandomPositionNearOwner, sizeof(Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame, runResult), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_StayWithOwnerState_enter_fc = { Alllevels_Poodle_StayWithOwnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_CarriedByOwnerState_enter_fc = { Alllevels_Poodle_CarriedByOwnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_CarriedByOwnerState_destroy_fc = { Alllevels_Poodle_CarriedByOwnerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_CarriedByOwnerState_run_fc = { Alllevels_Poodle_CarriedByOwnerState_run, sizeof(Alllevels_Poodle_CarriedByOwnerState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_CarriedByOwnerState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_AskToBePickedUpState_run_fc = { Alllevels_Poodle_AskToBePickedUpState_run, sizeof(Alllevels_Poodle_AskToBePickedUpState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_AskToBePickedUpState_run_Frame, remainingPolls), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_WanderNearOwnerState_run_fc = { Alllevels_Poodle_WanderNearOwnerState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_FollowOwnerThroughDoorState_run_fc = { Alllevels_Poodle_FollowOwnerThroughDoorState_run, sizeof(Alllevels_Poodle_FollowOwnerThroughDoorState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_FollowOwnerThroughDoorState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_BegForFoodState_run_fc = { Alllevels_Poodle_BegForFoodState_run, sizeof(Alllevels_Poodle_BegForFoodState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_BegForFoodState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_FollowOwnerState_run_fc = { Alllevels_Poodle_FollowOwnerState_run, sizeof(Alllevels_Poodle_FollowOwnerState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_FollowOwnerState_run_Frame, catchUpResult), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_StayWithOwnerState_run_fc = { Alllevels_Poodle_StayWithOwnerState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_RelieveSelfState_run_fc = { Alllevels_Poodle_RelieveSelfState_run, sizeof(Alllevels_Poodle_RelieveSelfState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_RelieveSelfState_run_Frame, roll), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToDangerousPerception_fc = { Alllevels_Poodle_ReactToDangerousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToDamageStatus_fc = { Alllevels_Poodle_ReactToDamageStatus, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToInterestingPerception_fc = { Alllevels_Poodle_ReactToInterestingPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_EnterNearDeathState_fc = { Alllevels_Poodle_EnterNearDeathState, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_EnterIdle_fc = { Alllevels_Poodle_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_F75_fc = { Alllevels_Poodle_F75, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_AfterAlertBark_fc = { Alllevels_Poodle_AfterAlertBark, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToStrangePerception_fc = { Alllevels_Poodle_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToSuspiciousPerception_fc = { Alllevels_Poodle_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_ReactToThreateningPerception_fc = { Alllevels_Poodle_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_AlertBarkState_run_fc = { Alllevels_Poodle_AlertBarkState_run, sizeof(Alllevels_Poodle_AlertBarkState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_AlertBarkState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_root_run_fc = { Alllevels_Poodle_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_InitNeedTimes_fc = { Alllevels_Poodle_InitNeedTimes, sizeof(LocalVarEntry), 0, 0 };
#ifndef ALLLEVELS_POODLE_OWNERSHIP_HELPERS_IN_MISSION
const FUNCTIONCONTROLLER Alllevels_Poodle_SetOwner_fc = { Alllevels_Poodle_SetOwner, sizeof(Alllevels_Poodle_SetOwner_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_SetCanRelieveSelf_fc = { Alllevels_Poodle_SetCanRelieveSelf, sizeof(Alllevels_Poodle_SetCanRelieveSelf_Frame), 0, 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Poodle_InitInterestLevels_fc = { Alllevels_Poodle_InitInterestLevels, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_SelectBehaviorStates_fc = { Alllevels_Poodle_SelectBehaviorStates, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_PerformPoopingSequence_fc = { Alllevels_Poodle_PerformPoopingSequence, sizeof(Alllevels_Poodle_PerformPoopingSequence_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_PerformPoopingSequence_Frame, ref), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_PlaySitAnimation_fc = { Alllevels_Poodle_PlaySitAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayPostureAnimation_fc = { Alllevels_Poodle_PlayPostureAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_InvestigateHitmanState_enter_fc = { Alllevels_Poodle_InvestigateHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_InvestigateHitmanState_run_fc = { Alllevels_Poodle_InvestigateHitmanState_run, sizeof(Alllevels_Poodle_InvestigateHitmanState_run_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_InvestigateHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_PlayTurnAnimation_fc = { Alllevels_Poodle_PlayTurnAnimation, sizeof(Alllevels_Poodle_PlayTurnAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_PlayTurnAnimation_Frame, angle), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_TurnTowardsObject_fc = { Alllevels_Poodle_TurnTowardsObject, sizeof(Alllevels_Poodle_TurnTowardsObject_Frame), SC_LOCALS_SIZE(Alllevels_Poodle_TurnTowardsObject_Frame, angletoobject), 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_StopBloodTrailState_enter_fc = { Alllevels_Poodle_StopBloodTrailState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Poodle_StopBloodTrailState_run_fc = { Alllevels_Poodle_StopBloodTrailState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Alllevels_Poodle_root = { &Alllevels_Poodle_root_run_fc, &Alllevels_Poodle_root_enter_fc, 0, 0, Alllevels_Poodle_functions, 1, 3, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Poodle_DieState = { &Alllevels_Poodle_DieState_run_fc, &Alllevels_Poodle_DieState_enter_fc, 0, Alllevels_Poodle_DieState_messages, Alllevels_Poodle_functions, 2, 3, &Alllevels_Poodle_root, 0 };
const STATECONTROLLER Alllevels_Poodle_EatItemState = { &Alllevels_Poodle_EatItemState_run_fc, &Alllevels_Poodle_EatItemState_enter_fc, &Alllevels_Poodle_EatItemState_destroy_fc, Alllevels_Poodle_EatItemState_messages, Alllevels_Poodle_functions, 3, 3, &Alllevels_Poodle_ChaseTargetState, 0 };
const STATECONTROLLER Alllevels_Poodle_InspectItemState = { &Alllevels_Poodle_InspectItemState_run_fc, 0, 0, Alllevels_Poodle_EatItemState_messages, Alllevels_Poodle_functions, 3, 3, &Alllevels_Poodle_ChaseTargetState, 0 };
const STATECONTROLLER Alllevels_Poodle_ChaseTargetState = { &Alllevels_Poodle_ChaseTargetState_run_fc, &Alllevels_Poodle_ChaseTargetState_enter_fc, 0, Alllevels_Poodle_EatItemState_messages, Alllevels_Poodle_functions, 2, 3, &Alllevels_Poodle_root, 0 };
const STATECONTROLLER Alllevels_Poodle_CarriedByOwnerState = { &Alllevels_Poodle_CarriedByOwnerState_run_fc, &Alllevels_Poodle_CarriedByOwnerState_enter_fc, &Alllevels_Poodle_CarriedByOwnerState_destroy_fc, Alllevels_Poodle_CarriedByOwnerState_messages, Alllevels_Poodle_functions, 4, 3, &Alllevels_Poodle_AskToBePickedUpState, 0 };
const STATECONTROLLER Alllevels_Poodle_AskToBePickedUpState = { &Alllevels_Poodle_AskToBePickedUpState_run_fc, 0, 0, Alllevels_Poodle_AskToBePickedUpState_messages, Alllevels_Poodle_functions, 3, 3, &Alllevels_Poodle_StayWithOwnerState, 0 };
const STATECONTROLLER Alllevels_Poodle_WanderNearOwnerState = { &Alllevels_Poodle_WanderNearOwnerState_run_fc, 0, 0, 0, Alllevels_Poodle_functions, 3, 3, &Alllevels_Poodle_StayWithOwnerState, 0 };
const STATECONTROLLER Alllevels_Poodle_FollowOwnerThroughDoorState = { &Alllevels_Poodle_FollowOwnerThroughDoorState_run_fc, 0, 0, 0, Alllevels_Poodle_functions, 3, 3, &Alllevels_Poodle_StayWithOwnerState, 0 };
const STATECONTROLLER Alllevels_Poodle_BegForFoodState = { &Alllevels_Poodle_BegForFoodState_run_fc, 0, 0, Alllevels_Poodle_BegForFoodState_messages, Alllevels_Poodle_functions, 3, 3, &Alllevels_Poodle_StayWithOwnerState, 0 };
const STATECONTROLLER Alllevels_Poodle_FollowOwnerState = { &Alllevels_Poodle_FollowOwnerState_run_fc, 0, 0, 0, Alllevels_Poodle_functions, 3, 3, &Alllevels_Poodle_StayWithOwnerState, 0 };
const STATECONTROLLER Alllevels_Poodle_StayWithOwnerState = { &Alllevels_Poodle_StayWithOwnerState_run_fc, &Alllevels_Poodle_StayWithOwnerState_enter_fc, 0, 0, Alllevels_Poodle_functions, 2, 3, &Alllevels_Poodle_root, 0 };
const STATECONTROLLER Alllevels_Poodle_RelieveSelfState = { &Alllevels_Poodle_RelieveSelfState_run_fc, 0, 0, 0, Alllevels_Poodle_functions, 3, 3, &Alllevels_Poodle_StayWithOwnerState, 0 };
const STATECONTROLLER Alllevels_Poodle_AlertBarkState = { &Alllevels_Poodle_AlertBarkState_run_fc, 0, 0, Alllevels_Poodle_AlertBarkState_messages, Alllevels_Poodle_functions, 2, 3, &Alllevels_Poodle_root, 0 };
const STATECONTROLLER Alllevels_Poodle_InvestigateHitmanState = { &Alllevels_Poodle_InvestigateHitmanState_run_fc, &Alllevels_Poodle_InvestigateHitmanState_enter_fc, 0, Alllevels_Poodle_InvestigateHitmanState_messages, Alllevels_Poodle_functions, 2, 3, &Alllevels_Poodle_root, 0 };
const STATECONTROLLER Alllevels_Poodle_StopBloodTrailState = { &Alllevels_Poodle_StopBloodTrailState_run_fc, &Alllevels_Poodle_StopBloodTrailState_enter_fc, 0, 0, Alllevels_Poodle_functions, 2, 3, &Alllevels_Poodle_root, 0 };
static const SCRIPTIMPORT Alllevels_Poodle_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Poodle_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Poodle = {
    "Alllevels_Poodle",
    sizeof(Alllevels_Poodle_Variables),
    sizeof(Alllevels_Poodle_StateVariables),
    &Alllevels_Poodle_root,
    &__ob_script_Alllevels_Basefunc,
    Alllevels_Poodle_virtual_states,
    Alllevels_Poodle_ProcessMessage,
    Alllevels_Poodle_Initialize,
    Alllevels_Poodle_statics,
    Alllevels_Poodle_Imports,
    Alllevels_Poodle_StaticImports,
    Alllevels_Poodle_UnpackResources,
    Alllevels_Poodle_UnpackStaticResources,
    Alllevels_Poodle_properties
};



f32 Alllevels_Poodle_F73(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_F73_Frame *frame;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Poodle_F73_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->poodleFlags = (pScriptVariables->poodleFlags & ~2) | ((*(volatile u8 *)&frame->frameFlags & 1) * 2);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_PlayBark(ScriptState *pSS) {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Poodle_PlayBark_Frame *frame;
    const volatile Alllevels_Poodle_PlayBark_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Poodle_PlayBark_Frame *)pFrame;
    vframe = (const volatile Alllevels_Poodle_PlayBark_Frame *)pFrame;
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
        if (*(volatile u8 *)&frame->frameFlags & 1) {
            ScriptImports.Zhm3Actor__Playsound(pSS->m_rThis, vframe->sound);
            next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            next->playbackMode = ANIMCON_StopMatching;
            next->clip = pScriptVariables->uBBarkAnim;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->uBBarkAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_PlayBarkAnimationOnly(ScriptState *pSS) {
    Alllevels_Poodle_PlayBark_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Poodle_PlayBark_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Poodle_PlayBark_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables;
        *(u8 *)&next->frameFlags = *(u8 *)&next->frameFlags & 0xFE;
        ((Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->sound = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_PlayBark_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_ChangeStateByMaxNeed(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Poodle_ChangeStateByMaxNeed_Frame *frame = (Alllevels_Poodle_ChangeStateByMaxNeed_Frame *)pFrame;
    volatile Alllevels_Poodle_ChangeStateByMaxNeed_Frame *vframe = (volatile Alllevels_Poodle_ChangeStateByMaxNeed_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->maxNeed = ScriptImports.Zhm3Actor__Getmaxneed(pSS->m_rThis, 80.0f);
        if (vframe->maxNeed != eNeed_NONE && vframe->maxNeed != eNeed_FOOD) {
            ScriptImports.Zhm3Actor__Setneed(pSS->m_rThis, vframe->maxNeed, 0.0f);
            switch (vframe->maxNeed) {
            case eNeed_DRINK:
                if (!(variables->poodleFlags & 4)) {
                    ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_AskToBePickedUpState;
                    __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
                break;
            case eNeed_TOILET:
                if (variables->poodleFlags & 0x40) {
                    ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_RelieveSelfState;
                    __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
                ScriptImports.Zhm3Actor__Setneed(pSS->m_rThis, vframe->maxNeed, 50.0f);
                break;
            case eNeed_INTEREST:
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_FollowOwnerState;
                __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                return SC_CONTINUE;
            default:
                break;
            }
        } else {
            frame->currentState = pSS->m_pStateController;
            if (variables->idleState != vframe->currentState && variables->idleState != NULL) {
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
        break;
    case 2:
        goto done2;
    case 3:
        goto done3;
    case 4:
        goto done4;
    case 5:
        goto done5;
    }
done2:
done3:
done4:
done5:
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_DieState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        ScriptImports.Silevelcontrol__Characterkilled(pSS->m_rThis);
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Poodle_DieState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Poodle_DieState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Poodle_DieState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Poodle_DieState_on_lnkanimend(pSS, msg, pData);
        return;
    }
    Alllevels_Poodle_DieState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Poodle_DieState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame);
    u16 inputSize;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_HandleDeath)->m_lInputSize;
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
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_HandleDeath);
        __ob_rt_call(pSS, pFrame, 2, virtualFunction);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->dieAnim;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zhm3Actor__Die(pSS->m_rThis);
        pFrame->m_lFunctionIndex = 4;
        return SC_SUSPEND;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    LocalVarEntry header;
    Alllevels_Poodle_PlayBark_Frame Alllevels_Poodle_PlayBark;
    Alllevels_Poodle_PlaySitOrLieAnimation_Frame Alllevels_Poodle_PlaySitOrLieAnimation;
} Alllevels_Poodle_PlayIdleBehavior_Children;

f32 Alllevels_Poodle_PlayIdleBehavior(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 playedAnim : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 bit0 : 1;
            u8 : 7;
        } flags;
        u8 pad15[3];
        s32 mode;
    } BarkArgs;
    enum { ChildFrameSize = sizeof(Alllevels_Poodle_PlayIdleBehavior_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Poodle_PlayIdleBehavior_Frame *frame = (Alllevels_Poodle_PlayIdleBehavior_Frame *)pFrame;
    volatile Alllevels_Poodle_PlayIdleBehavior_Frame *vframe = (volatile Alllevels_Poodle_PlayIdleBehavior_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_MoveRandomlyAroundOwner_fc);
        return SC_CONTINUE;
    case 2:
        frame->roll = ScriptImports.Engine__Random() * 10.0f;
        if (vframe->roll < 6.0f) {
            if (vframe->roll < 2.0f) {
                if (vframe->roll < 1.0f) {
                    __ob_rt_call(pSS, pFrame, 3, &Alllevels_Poodle_PlaySitOrLieAnimation_fc);
                    return SC_CONTINUE;
                case 3:
                    pFrame->m_lFunctionIndex = 4;
                    return ScriptImports.Engine__Random() + 1.0f;
                case 4:;
                } else {
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Poodle_PlaySitAnimation_fc);
                    return SC_CONTINUE;
                case 5:
                    if (ScriptImports.Engine__Random() > 0.5f) {
                        ((volatile BarkArgs *)pFrame->m_pNextVariables)->flags.bit0 = 0;
                        ((volatile BarkArgs *)pFrame->m_pNextVariables)->mode = 0;
                        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Poodle_PlayBark_fc);
                        return SC_CONTINUE;
                    }
                case 6:
                    pFrame->m_lFunctionIndex = 7;
                    return ScriptImports.Engine__Random() + 1.0f;
                case 7:
                    if (ScriptImports.Engine__Random() > 0.5f) {
                        ((volatile BarkArgs *)pFrame->m_pNextVariables)->flags.bit0 = 0;
                        ((volatile BarkArgs *)pFrame->m_pNextVariables)->mode = 0;
                        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Poodle_PlayBark_fc);
                        return SC_CONTINUE;
                    case 8:;
                    }
                }
            } else if (vframe->roll < 5.0f) {
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Poodle_PlaySitOrLieAnimation_fc);
                return SC_CONTINUE;
            case 9:
                frame->count = (s32)((ScriptImports.Engine__Random() * 3.0f) + 1.0f);
            case 10:
            case 11:
sit_loop:
                if (vframe->count > 0) {
                    if (__ob_rt_check_timeout(pSS, 12)) {
                        return 0.0f;
                    }
                case 12:
                    if (ScriptImports.Engine__Random() < 0.5f) {
                        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 1);
                        {
                            PlayAnimArgs *args = (PlayAnimArgs *)pFrame->m_pNextVariables;
                            args->mode = ANIMCON_StopMatching;
                            args->clip = variables->sitAnimA;
                            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                            return SC_CONTINUE;
                        }
                    case 13:
                        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 0);
                    } else if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, variables->sitAnimB, 1)) {
                        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 1);
                        {
                            PlayAnimArgs *args = (PlayAnimArgs *)pFrame->m_pNextVariables;
                            args->mode = ANIMCON_StopMatching;
                            args->clip = variables->sitAnimB;
                            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                            return SC_CONTINUE;
                        }
                    case 14:
                        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 0);
                    }
                    __ob_rt_call(pSS, pFrame, 15, &Alllevels_Poodle_ReturnToOwnerIfTooFar_fc);
                    return SC_CONTINUE;
                case 15:
                    pFrame->m_lFunctionIndex = 16;
                    return ScriptImports.Engine__Random() * 0.5f;
                case 16:
                    frame->count = vframe->count - 1;
                    goto sit_loop;
                }
            case 17:;
            } else {
                PlayAnimArgs *args = (PlayAnimArgs *)pFrame->m_pNextVariables;
                args->mode = ANIMCON_StopMatching;
                args->clip = variables->idleAnimAE;
                __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 18:;
            }
        } else if (vframe->roll < 8.0f) {
            if (vframe->roll < 7.0f) {
                __ob_rt_call(pSS, pFrame, 19, &Alllevels_Poodle_PlaySitAnimation_fc);
                return SC_CONTINUE;
            case 19: {
                PlayAnimArgs *args = (PlayAnimArgs *)pFrame->m_pNextVariables;
                args->mode = ANIMCON_StopMatching;
                args->clip = variables->lieAnimB8;
                __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
            case 20:;
            } else if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, variables->idleAnimB4, 1)) {
                PlayAnimArgs *args = (PlayAnimArgs *)pFrame->m_pNextVariables;
                args->mode = ANIMCON_StopMatching;
                args->clip = variables->idleAnimB4;
                __ob_rt_call(pSS, pFrame, 21, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 21:
                __ob_rt_call(pSS, pFrame, 22, &Alllevels_Poodle_MoveRandomlyAroundOwner_fc);
                return SC_CONTINUE;
            case 22:;
            }
        } else {
            vframe->count = (s32)((ScriptImports.Engine__Random() * 3.0f) + 2.0f);
            vframeBits->playedAnim = 0;
        case 23:
        case 24:
loop_bc:
            if (vframe->count > 0 && ScriptImports.Zlink__Canplayanim(pSS->m_rThis, variables->loopAnimBC, 1) != 0) {
                if (__ob_rt_check_timeout(pSS, 25)) {
                    return 0.0f;
                }
            case 25:
                ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 1);
                {
                    PlayAnimArgs *args = (PlayAnimArgs *)pFrame->m_pNextVariables;
                    args->mode = ANIMCON_StopMatching;
                    args->clip = variables->loopAnimBC;
                    __ob_rt_call(pSS, pFrame, 26, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
            case 26:
                ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 0);
                __ob_rt_call(pSS, pFrame, 27, &Alllevels_Poodle_ReturnToOwnerIfTooFar_fc);
                return SC_CONTINUE;
            case 27:
                vframeBits->playedAnim = 1;
                vframe->count--;
                goto loop_bc;
            }
        case 28:
            if (vframeBits->playedAnim) {
                __ob_rt_call(pSS, pFrame, 29, &Alllevels_Poodle_MoveRandomlyAroundOwner_fc);
                return SC_CONTINUE;
            case 29:;
            }
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    Alllevels_Poodle_Variables *pScriptVariables;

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
        pScriptVariables->runAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Run");
        pScriptVariables->pissAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk");
        pScriptVariables->eatAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Eat");
        pScriptVariables->dieAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Die");
        pScriptVariables->uBBarkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/UB_Bark");
        pScriptVariables->lieAnimB8 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/UB_Yawn");
        pScriptVariables->followForwardAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Follow_Forward");
        pScriptVariables->barkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Follow_Wait");
        pScriptVariables->loopAnimBC = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk_Sniff");
        pScriptVariables->idleAnimB4 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Wait_Turn");
        pScriptVariables->sitAnimA = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Wait_LiePlay");
        pScriptVariables->waitLieAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Wait_Lie");
        pScriptVariables->sitAnimB = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Wait_LieRoll");
        pScriptVariables->shitAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Shit");
        pScriptVariables->standAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Piss");
        pScriptVariables->idleAnimAE = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Wait_Scratch");
        pScriptVariables->scaredAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Scared");
        pScriptVariables->sitClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Wait_Sit");
        pScriptVariables->pickUpDogAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/PickUp_Dog");
        pScriptVariables->putDownDogAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/PutDown_Dog");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Pat_Dog");
        pScriptVariables->food = 0;
        pScriptVariables->carriedAnim = anim;
        pScriptVariables->posture = 0;
        pScriptVariables->time = 0.0f;
        pScriptVariables->poopPointIndex = -1;
        pScriptVariables->flag17C_3 = 0;
        pScriptVariables->pickupRequested = 0;
        pScriptVariables->flag17C_6 = 0;
        pScriptVariables->flag17C_1 = 1;
        pScriptVariables->ateItem = 0;
        pScriptVariables->hasOwner = 1;
        pScriptVariables->turnR45 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Right_45");
        pScriptVariables->turnR90Run = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Right_90_Quick");
        pScriptVariables->turnR90 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Right_90");
        pScriptVariables->turnR135 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Right_135");
        pScriptVariables->turnR180Run = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Right_180_Quick");
        pScriptVariables->left180Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Left_180");
        pScriptVariables->turnL180Run = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Left_180_Quick");
        pScriptVariables->turnL135 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Left_135");
        pScriptVariables->turnL90Run = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Left_90_Quick");
        pScriptVariables->turnL90 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Left_90");
        pScriptVariables->turnL45 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Turn/Left_45");
        ScriptImports.Zhm3Actor__Disableragdollanddieanim(pSS->m_rThis);
        pScriptVariables->damageAnimation = pScriptVariables->waitLieAnim;
        ScriptImports.Zhm3Actor__Setactorspecies(pSS->m_rThis, 1);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Poodle_InitInterestLevels_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Poodle_SelectBehaviorStates_fc);
        return SC_CONTINUE;
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Poodle_InitNeedTimes_fc);
        return SC_CONTINUE;
    case 5:
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 0.0f);
        *(eMoveSet *)&pScriptVariables->moveSet = eMoveSet_DOG;
        ScriptImports.Zactor__Setmoveset(pSS->m_rThis, eMoveSet_DOG, 1);
        ScriptImports.Zactor__Setcanopendoors(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_ReturnToOwnerIfTooFar(ScriptState *pSS) {
    enum { CentimetersPerMeter = 100 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(LocalVarEntry));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        f32 distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->owner);
        if (distance > (f32)(variables->leashRange * CentimetersPerMeter)) {
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_MoveRandomlyAroundOwner_fc);
            return SC_CONTINUE;
        }
        break;
    }
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_ClassifyPerceptionLevel(ScriptState *pSS) {
    enum { SlotEvalLevel = 11 };

    u16 frameSize = 0;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Poodle_ClassifyPerceptionLevel_Frame *frame = (Alllevels_Poodle_ClassifyPerceptionLevel_Frame *)pFrame;
    volatile Alllevels_Poodle_ClassifyPerceptionLevel_Frame *vframe = (volatile Alllevels_Poodle_ClassifyPerceptionLevel_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotEvalLevel)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        if (frameSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(frameSize);
            if (pFrame->m_pNextVariables == NULL) {
                ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->maxRange = 300.0f;
        vframe->level = eInterestlevel_Neutral;
        if (vframe->flagsLo & VISIBLE_Attacking) {
            vframe->level = eInterestlevel_Threatening;
        } else if ((vframe->flagsLo & VISIBLE_DraggingBody) ||
            (vframe->flagsLo & VISIBLE_ChangingClothes) ||
            ((vframe->flagsLo & VISIBLE_Running) && (variables->owner != Alllevels_Perceptionconverter_savedHitman)) ||
            ((vframe->flagsLo & VISIBLE_Body) && ((vframe->flagsLo & VISIBLE_NewBody) || (vframe->flagsLo & VISIBLE_BodyMoved) || (vframe->flagsLo & VISIBLE_BodyStripped))) ||
            (ScriptImports.Zhm3Actor__Isitemedible(pSS->m_rThis, vframe->perception.source) != 0)) {
            vframe->level = eInterestlevel_Interesting;
        }
        {
            Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *args = (Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *)pFrame->m_pNextVariables;
            args->perception = frame->perception;
            {
                volatile Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *vargs = (volatile Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *)args;
                vargs->flagsLo = vframe->flagsLo;
                vargs->flagsHi = vframe->flagsHi;
                vargs->level = vframe->level;
            }
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, SlotEvalLevel));
            return SC_CONTINUE;
        }
    case 2:
        frame->evalResult = ((volatile Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame *)pFrame->m_pNextVariables)->result;
        frame->level = vframe->evalResult;
        frame->result = vframe->level;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_GetOwner(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_GetOwner_Frame *frame;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Poodle_GetOwner_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->owner = pScriptVariables->owner;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Poodle_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Poodle_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Basefunc_Imports(pSS);
    SF.Input(&pScriptVariables->owner, sizeof(pScriptVariables->owner));
    SF.Input(&pScriptVariables->leashRange, sizeof(pScriptVariables->leashRange));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->quiet = importedValue;
    SF.Input(&pScriptVariables->poopPoints, sizeof(pScriptVariables->poopPoints));
    SF.Input(&pScriptVariables->poopObject, sizeof(pScriptVariables->poopObject));
}

f32 Alllevels_Poodle_ChaseTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_ChaseTargetState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->time = ScriptImports.Engine__Gettime();
        pStateVariables->flag0_0 = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_EatItemState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_FOOD, 500.0f);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_EatItemState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_BeginInfectionCountdown_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_BeginInfectionCountdown_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_FOOD, 5.0f);
        if (pScriptVariables->infectionType != 0) {
            pScriptVariables->ateItem = 1;
            ((Alllevels_Basefunc_BeginInfectionCountdown_Frame *)pFrame->m_pNextVariables)->delaySeconds = 2;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
} Alllevels_Poodle_EatItemState_run_Children;

f32 Alllevels_Poodle_EatItemState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeFoundFood[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, perception.source)];
        REF foundFood;
        u8 beforeInfection[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, status) + 0x3 - SC_MEMBER_END(Alllevels_Poodle_Variables, perception.source)];
        s8 infectionType;
        u8 beforeFood[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, food) - SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, secondsUntilDizzy)];
        REF food;
        u8 beforeEatAnimation[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, eatAnimation) - SC_MEMBER_END(Alllevels_Poodle_Variables, food)];
        anim eatAnimation;
    } PoodleVariables;
    typedef char check_poodle_variables[(sizeof(void *) != 4 || sizeof(PoodleVariables) == 0x198) ? 1 : -1];
    enum { FinishedSlot = 3,
        ChildFrameSize = sizeof(Alllevels_Poodle_EatItemState_run_Children),
        PlayOnce = 1 };
    LocalVarEntry *pFrame;
    volatile Alllevels_Poodle_EatItemState_run_Frame *eat;
    PoodleVariables *vars;
    u16 frameSize = ChildFrameSize;

    pFrame = __ob_rt_frame(pSS);
    vars = pSS->m_pScriptVariables;
    eat = (volatile Alllevels_Poodle_EatItemState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 callbackSize = SC_VIRTUAL_FUNCTION(pSS, FinishedSlot)->m_lInputSize;
        if (frameSize < callbackSize) {
            frameSize = callbackSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        eat->food = vars->food;
        if (eat->food == 0) {
            eat->food = vars->foundFood;
        }
        if (eat->food != 0) {
            SF.SendCommand(eat->food, MSG_deactivateinterestpoint, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *approach = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = eat->food;
        approach->followUp = NULL;
        approach->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        eat->approachResult = ((s32)((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        eat->bitesLeft = 1;
    case 4:
    case 5:
    case 7:
        if (eat->bitesLeft > 0) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pSS->m_Flags |= SC_KEEP_RUNNING;
            eat->bitesLeft = ScriptImports.Zhm3Actor__Removeitembite(pSS->m_rThis, eat->food);
            vars->infectionType = ScriptImports.Zhm3Actor__Getiteminfectiontype(pSS->m_rThis, eat->food);
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animation = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                animation->clip = vars->eatAnimation;
                animation->playbackMode = PlayOnce;
            }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 8:
        vars->food = 0;
        __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, FinishedSlot));
        return SC_CONTINUE;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Poodle_PlayBark_Frame Alllevels_Poodle_PlayBark;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Poodle_InspectItemState_run_Children;

f32 Alllevels_Poodle_InspectItemState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        f32 endTime;
        f32 roll;
        MoveResult movePosRes;
        MoveResult moveTargetRes;
    } PoodleInvestigateFrame;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        sptr mode;
        v3 pos;
    } MovePosArgs;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        struct {
            u8 bit0 : 1;
            u8 : 7;
        } flags;
        u8 pad19[3];
        REF target;
        sptr mode;
    } MoveTargetArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Poodle_InspectItemState_run_Children),
        SlotFinish = 3 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;
    PoodleInvestigateFrame *frame = (PoodleInvestigateFrame *)pFrame;
    volatile PoodleInvestigateFrame *vframe = (volatile PoodleInvestigateFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        f32 now = ScriptImports.Engine__Gettime();
        f32 delay = ScriptImports.Engine__Random();
        volatile MovePosArgs *args = (volatile MovePosArgs *)pFrame->m_pNextVariables;
        frame->endTime = (now + (delay * 10.0f)) + 5.0f;
        ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)args)->targetPos = variables->perception.pos;
        args->mode = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        vframe->movePosRes = ((MoveResult)((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)args)->result);
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)args)->target = variables->perception.source;
        args->mode = 0;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)args)->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->moveTargetRes = ((MoveResult)((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        if (ScriptImports.Zhm3Actor__Isitemedible(pSS->m_rThis, variables->perception.source) != 0 &&
            ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->perception.source) < 50.0f) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_EatItemState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:
            goto loop4;
        }
    case 5:
    case 6:
    case 9:
loop4:
loop8:
        if (!(vframe->endTime <= ScriptImports.Engine__Gettime()) &&
            !(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->perception.source) >= 150.0f)) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            frame->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.5f) {
                ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->playSound = 0;
                ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->sound = 0;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Poodle_PlayBark_fc);
                return SC_CONTINUE;
            case 8:
                goto loop8;
            } else {
                volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
                    vargs->clip = variables->eatAnimation;
                    vargs->playbackMode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
    case 11:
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

void Alllevels_Poodle_EatItemState_on_pathcloseddoor(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Poodle_EatItemState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->doorBlocked = 1;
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

void Alllevels_Poodle_EatItemState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    Alllevels_Poodle_EatItemState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    if (payload->type == ePerceptionType_Sound_Door) {
        pStateVariables->doorBlocked = 0;
    }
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

void Alllevels_Poodle_EatItemState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_pathcloseddoor:
        Alllevels_Poodle_EatItemState_on_pathcloseddoor(pSS, MSG_pathcloseddoor, pData);
        return;
    case MSG_perception:
        Alllevels_Poodle_EatItemState_on_perception(pSS, MSG_perception, pData);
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
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
    Alllevels_Poodle_PlayBark_Frame Alllevels_Poodle_PlayBark;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Poodle_ChaseTargetState_run_Children;

f32 Alllevels_Poodle_ChaseTargetState_run(ScriptState *pSS) {
    typedef enum { TurnRes_None = 0 } TurnResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 canReach : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        TurnResult turnRes;
        f32 endTime;
    } PoodleWatchFrame;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        ScriptPerception perception;
    } CheckPercArgs;
    typedef struct {
        LocalVarEntry header;
        TurnResult result;
        f32 angle;
        f32 minDist;
        REF target;
        sptr mode;
    } TurnTargetArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Poodle_ChaseTargetState_run_Children),
        SlotFinish = 3 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Poodle_ChaseTargetState_Variables *stateVars = pSS->m_pStateVariables;
    Alllevels_Poodle_ChaseTargetState_run_Frame *frame = (Alllevels_Poodle_ChaseTargetState_run_Frame *)pFrame;
    volatile PoodleWatchFrame *vframe = (volatile PoodleWatchFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        f32 now = ScriptImports.Engine__Gettime();
        frame->endTime = (now + (ScriptImports.Engine__Random() * 5.0f)) + 5.0f;
        ((CheckPercArgs *)pFrame->m_pNextVariables)->perception = variables->perception;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((volatile FrameBitFlags *)pFrame)->canReach = ((const CheckPercArgs *)pFrame->m_pNextVariables)->status.result;
        if (((const volatile FrameBitFlags *)pFrame)->canReach) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_InspectItemState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
    case 4:
    case 5:
    case 9:
        if (!(vframe->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->perception.source) > 500.0f) {
                if (!(stateVars->flags & 1)) {
                    volatile TurnTargetArgs *args = (volatile TurnTargetArgs *)pFrame->m_pNextVariables;
                    args->target = variables->perception.source;
                    args->minDist = -200.0f;
                    args->mode = 0;
                    args->angle = 20.0f;
                    __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_FollowObjectRunning_fc);
                    return SC_CONTINUE;
                case 7:
                    vframe->turnRes = ((const volatile TurnTargetArgs *)pFrame->m_pNextVariables)->result;
                }
            }
            ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->playSound = 0;
            ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->sound = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Poodle_PlayBark_fc);
            return SC_CONTINUE;
        case 8:
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Poodle_ReturnToOwnerIfTooFar_fc);
            return SC_CONTINUE;
        }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
    case 11:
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

f32 Alllevels_Poodle_IsHitmanHoldingFood(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptBool hitmanHoldsFood;
    } FoodCheckFrame;
    typedef char check_food_check_frame[(sizeof(void *) != 4 || sizeof(FoodCheckFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FoodCheckFrame *check = (FoodCheckFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        check->hitmanHoldsFood =
            ScriptImports.Zhm3Actor__Isitemedible(pSS->m_rThis,
                ScriptImports.Item__Getlhanditem(Alllevels_Perceptionconverter_savedHitman)) ||
            ScriptImports.Zhm3Actor__Isitemedible(pSS->m_rThis,
                ScriptImports.Item__Getrhanditem(Alllevels_Perceptionconverter_savedHitman));
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_PlaySitOrLieAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Poodle_PlaySitOrLieAnimation_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Poodle_PlaySitOrLieAnimation_Frame *)pFrame;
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
        if (pScriptVariables->posture == 0) {
            animationClip = pScriptVariables->sitClip;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
roll_random:
        vframe->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.5f) {
            animationClip = pScriptVariables->sitAnimA;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        animationClip = pScriptVariables->waitLieAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->posture = 1;
        goto roll_random;
    case 3:
    case 4:
        pScriptVariables->posture = 2;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Poodle_on_evsmdog_ownerwalksdoor(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Alllevels_Poodle_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->poodleFlags & 0x20)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Poodle_FollowOwnerThroughDoorState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void Alllevels_Poodle_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        ScriptBool hitmanHoldsFood;
    } FoodCheckArguments;
    typedef union {
        LocalVarEntry header;
        FoodCheckArguments foodCheck;
        ScriptStateChangeArguments transition;
        ScriptStateTransitionFrame stateChange;
        ScriptPerceptionArguments perception;
    } SightingFrame;
    typedef char check_sighting_frame[(sizeof(void *) != 4 || sizeof(SightingFrame) == 0x24) ? 1 : -1];
    enum {
        InspectFood = 1 << 0,
        OwnerDied = 1 << 3,
        FoodResponseBlocked = 1 << 5,
        CentimetersPerMeter = 100
    };
    Alllevels_Poodle_Variables *vars = pSS->m_pScriptVariables;
    SightingFrame *frame = SF.Alloc(sizeof(*frame));
    REF seen;

    if (frame == NULL)
        ZDebugBreak();
    seen = *(const REF *)pData;
    if (seen == Alllevels_Perceptionconverter_savedHitman && vars->owner != Alllevels_Perceptionconverter_savedHitman && vars->food == 0 && !(vars->poodleFlags & FoodResponseBlocked)) {
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, seen) < (f32)(vars->leashRange * CentimetersPerMeter) && vars->perception.level != eInterestlevel_Interesting) {
            volatile ScriptBool holdsFood;
            __ob_rt_call(pSS, &frame->header, 5, &Alllevels_Poodle_IsHitmanHoldingFood_fc);
            holdsFood = frame->foodCheck.hitmanHoldsFood;
            if (holdsFood) {
                frame->transition.target = &Alllevels_Poodle_BegForFoodState;
                __ob_rt_call_state(pSS, &frame->header, 6, &__ob_rt_change_state);
            } else if (vars->poodleFlags & InspectFood) {
                frame->transition.target = &Alllevels_Poodle_InvestigateHitmanState;
                __ob_rt_call_state(pSS, &frame->header, 7, &__ob_rt_change_state);
            }
        }
    } else if (vars->owner != 0 && seen == vars->owner && !(vars->poodleFlags & FoodResponseBlocked)) {
        if (!(vars->poodleFlags & OwnerDied) && ScriptImports.Zactor__Isdead(seen)) {
            vars->poodleFlags |= OwnerDied;
            frame->transition.target = &Alllevels_Poodle_AlertBarkState;
            __ob_rt_call_state(pSS, &frame->header, 8, &__ob_rt_change_state);
        }
    }
    sc_forward_message(pSS, msg, pData);
    SF.Free(frame);
}

void Alllevels_Poodle_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef union {
        LocalVarEntry header;
        ScriptStateChangeArguments transition;
        ScriptStateTransitionFrame stateChange;
        volatile ScriptPerceptionArguments perception;
    } PerceptionFrame;
    enum { FoodResponseBlocked = 1 << 5 };
    Alllevels_Poodle_Variables *vars = pSS->m_pScriptVariables;
    PerceptionFrame *frame = SF.Alloc(sizeof(*frame));
    const ScriptPerception *perception = pData;
    ePerceptionType type;

    if (frame == NULL)
        ZDebugBreak();
    type = perception->type;
    if (type == ePerceptionType_InterestPoint_Food &&
        !(vars->poodleFlags & FoodResponseBlocked) && vars->perception.level < eInterestlevel_Strange) {
        volatile ScriptPerceptionArguments *arguments = &frame->perception;
        vars->food = perception->source;
        arguments->type = perception->type;
        arguments->level = eInterestlevel_Strange;
        arguments->source = perception->source;
        arguments->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &frame->header, 10, &Alllevels_Perceptionconverter_StorePerception_fc);
        frame->transition.target = &Alllevels_Poodle_EatItemState;
        __ob_rt_call_state(pSS, &frame->header, 11, &__ob_rt_change_state);
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

f32 Alllevels_Poodle_MoveRandomlyAroundOwner(ScriptState *pSS) {
    volatile Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (0.5f < ScriptImports.Engine__Random()) {
            next = (volatile Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame *)pFrame->m_pNextVariables;
            next->owner = pScriptVariables->owner;
            next->b = pScriptVariables->leashRange * 0x32;
            next->forceRun |= 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_ChooseRandomPositionNearOwner_fc);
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

typedef union {
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
} Alllevels_Poodle_ChooseRandomPositionNearOwner_Children;

f32 Alllevels_Poodle_ChooseRandomPositionNearOwner(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame *frame;
    volatile Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame *vframe;
    LocalVarEntry *child;
    v3 *ownerPosition;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame *)pFrame;
    vframe = (volatile Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Poodle_ChooseRandomPositionNearOwner_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Poodle_ChooseRandomPositionNearOwner_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ownerPosition = &frame->vector;
        vframe->ownerObject = vframe->owner;
        ScriptImports.Zgeom__Getposition(ownerPosition, vframe->ownerObject);
        vframe->vector.x = (f32)(vframe->vector.x + (f32)ScriptImports.Engine__Randomrange(-vframe->b, vframe->b));
        vframe->vector.z = (f32)(vframe->vector.z + (f32)ScriptImports.Engine__Randomrange(-vframe->b, vframe->b));
        ScriptImports.Pathfinder__Getclosestwallpos(ownerPosition, pScriptVariables->owner, ownerPosition);
        if (0.5f < ScriptImports.Engine__Random() || (vframe->forceRun & 1)) {
            {
                volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *args = (volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
                args->targetPos = vframe->vector;
                args->followUp = NULL;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
        {
            volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *args = (volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
            args->destination = vframe->vector;
            args->followUp = NULL;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        vframe->runResult = ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
record_time:
        pScriptVariables->time = ScriptImports.Engine__Gettime();
        break;
    case 3:
        vframe->walkResult = ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        goto record_time;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_StayWithOwnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Poodle_StayWithOwnerState;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Poodle_AskToBePickedUpState_on_evsmdog_pickupresponse(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 accepted;
        REF pickupPose;
    } PickupResponse;
    typedef union {
        LocalVarEntry header;
        ScriptStateChangeArguments transition;
        ScriptStateTransitionFrame stateChange;
        ScriptPerceptionArguments perception;
    } PickupFrame;
    enum { WaitingForPickup = 1 << 2 };
    Alllevels_Poodle_Variables *vars = pSS->m_pScriptVariables;
    Alllevels_Poodle_AskToBePickedUpState_Variables *state = pSS->m_pStateVariables;
    PickupFrame *frame = SF.Alloc(sizeof(*frame));
    const PickupResponse *response = pData;

    if (frame == NULL)
        ZDebugBreak();
    if (!response->accepted) {
        vars->poodleFlags &= ~WaitingForPickup;
        __ob_rt_call(pSS, &frame->header, 9, &Alllevels_Poodle_F75_fc);
    } else {
        state->pickupPose = response->pickupPose;
        frame->transition.target = &Alllevels_Poodle_CarriedByOwnerState;
        __ob_rt_call_state(pSS, &frame->header, 10, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void Alllevels_Poodle_AskToBePickedUpState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evsmdog_pickupresponse:
        Alllevels_Poodle_AskToBePickedUpState_on_evsmdog_pickupresponse(pSS, msg, pData);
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

f32 Alllevels_Poodle_CarriedByOwnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_CarriedByOwnerState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->isCarried = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_CarriedByOwnerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_CarriedByOwnerState_Variables *pStateVariables;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pickupRequested = 0;
        if (pStateVariables->carryFlags & 1) {
            ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
            pStateVariables->isCarried = 0;
        }
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Poodle_CarriedByOwnerState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
    if (!(((Alllevels_Poodle_CarriedByOwnerState_Variables *)pSS->m_pStateVariables)->carryFlags & 1)) {
        Alllevels_Poodle_AskToBePickedUpState_messages(pSS, msg, pData);
    }
}

void Alllevels_Poodle_CarriedByOwnerState_on_evsmdog_slip(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 8, &Alllevels_Poodle_F75_fc);
    SF.Free(callFrame);
}

void Alllevels_Poodle_CarriedByOwnerState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Poodle_AskToBePickedUpState_messages(pSS, msg, pData);
}

void Alllevels_Poodle_CarriedByOwnerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Poodle_CarriedByOwnerState_on_lnkanimend(pSS, MSG_lnkanimend, pData);
        return;
    case MSG_evsmdog_slip:
        Alllevels_Poodle_CarriedByOwnerState_on_evsmdog_slip(pSS, MSG_evsmdog_slip, pData);
        return;
    }
    Alllevels_Poodle_CarriedByOwnerState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
} Alllevels_Poodle_CarriedByOwnerState_run_Children;

f32 Alllevels_Poodle_CarriedByOwnerState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    Alllevels_Poodle_CarriedByOwnerState_run_Frame *frame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Poodle_CarriedByOwnerState_run_Children);
    u16 inputSize;
    u16 animationClip;
    Alllevels_Poodle_CarriedByOwnerState_Variables *pStateVariables;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Poodle_CarriedByOwnerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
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
    case 1: {
        const Alllevels_Poodle_CarriedByOwnerState_Variables *carry = pStateVariables;
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = carry->carrier;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Copytoref(pSS->m_rThis, pStateVariables->carrier);
        SF.SendCommand(pScriptVariables->owner, MSG_evsmdog_pickmeup, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        animationClip = pScriptVariables->pickUpDogAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 4:
        pStateVariables->isCarried = 1;
        animationClip = pScriptVariables->carriedAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        animationClip = pScriptVariables->putDownDogAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
        pStateVariables->isCarried = 0;
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 7, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 7:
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

f32 Alllevels_Poodle_AskToBePickedUpState_run(ScriptState *pSS) {
    typedef struct { REF dog; } PickupRequest;
    enum { ResumePickupSlot = 3,
        PickupPolls = 20 };
    PickupRequest request;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Poodle_AskToBePickedUpState_run_Frame *pickup = (Alllevels_Poodle_AskToBePickedUpState_run_Frame *)pFrame;
    Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;
    const volatile Alllevels_Poodle_AskToBePickedUpState_run_Frame *observed = pickup;
    u16 frameSize;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frameSize = SC_VIRTUAL_FUNCTION(pSS, ResumePickupSlot)->m_lInputSize;
        if (frameSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(frameSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->pickupRequested = 1;
        request.dog = pSS->m_rThis;
        SF.SendCommand(variables->owner, MSG_evsmdog_canyoupickmeup, &request, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pickup->remainingPolls = PickupPolls;
    case 3:
    case 4:
poll:
        if (observed->remainingPolls > 0) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 1.0f;
        }
    case 7:
        variables->pickupRequested = 0;
        __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, ResumePickupSlot));
        return SC_CONTINUE;
    case 6:
        pickup->remainingPolls = observed->remainingPolls - 1;
        goto poll;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Poodle_ChangeStateByMaxNeed_Frame Alllevels_Poodle_ChangeStateByMaxNeed;
    Alllevels_Poodle_PlayIdleBehavior_Frame Alllevels_Poodle_PlayIdleBehavior;
    LocalVarEntry header;
} Alllevels_Poodle_WanderNearOwnerState_run_Children;

f32 Alllevels_Poodle_WanderNearOwnerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Poodle_WanderNearOwnerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Poodle_WanderNearOwnerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_ReturnToOwnerIfTooFar_fc);
        return SC_CONTINUE;
    case 2:
        if (pScriptVariables->poodleFlags & 2) {
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Poodle_PlayIdleBehavior_fc);
            return SC_CONTINUE;
        }
    case 3:
        if (!(ScriptImports.Zhm3Actor__Getmaxneed(pSS->m_rThis, 50.0f) == eNeed_NONE)) {
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Poodle_ChangeStateByMaxNeed_fc);
            return SC_CONTINUE;
        }
    case 4:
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

f32 Alllevels_Poodle_FollowOwnerThroughDoorState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    Alllevels_Poodle_FollowOwnerThroughDoorState_run_Frame *frame;
    const volatile Alllevels_Poodle_FollowOwnerThroughDoorState_run_Frame *vframe;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *next;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame);
    u16 inputSize;
    v3 *positionBehindOwner;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Poodle_FollowOwnerThroughDoorState_run_Frame *)pFrame;
    vframe = (const volatile Alllevels_Poodle_FollowOwnerThroughDoorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        positionBehindOwner = &frame->positionBehindOwner;
        frame->owner = pScriptVariables->owner;
        ScriptImports.Zgeom__Getobjectrelpos(positionBehindOwner, vframe->owner, 0.0f, 0.0f, -300.0f);
        ScriptImports.Pathfinder__Getclosestwallpos((v3 *)&frame->targetPosX, pScriptVariables->owner, positionBehindOwner);
        next = (Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next->targetPos.x = vframe->targetPosX;
        *(volatile s32 *)&next->targetPos.y = vframe->targetPosY;
        *(volatile s32 *)&next->targetPos.z = vframe->targetPosZ;
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        frame->runResult = ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, virtualFunction);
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

void Alllevels_Poodle_BegForFoodState_on_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectnotvisible_Payload *payload = pData;
    LocalVarEntry *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->subject == Alllevels_Perceptionconverter_savedHitman) {
        __ob_rt_call(pSS, callFrame, 0xD, &Alllevels_Poodle_F75_fc);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_5:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_5;
        }
    }
    SF.Free(callFrame);
}

void Alllevels_Poodle_BegForFoodState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectnotvisible:
        Alllevels_Poodle_BegForFoodState_on_objectnotvisible(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Poodle_IsHitmanHoldingFood_Frame Alllevels_Poodle_IsHitmanHoldingFood;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Poodle_BegForFoodState_run_Children;

f32 Alllevels_Poodle_BegForFoodState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 checkRes : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        s32 turnRes;
        s32 count;
    } PoodleBarkHitmanFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 angle;
        f32 minDist;
        REF target;
        sptr mode;
    } TurnTargetArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
    } CheckResultArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Poodle_BegForFoodState_run_Children),
        SlotFinish = 3 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;
    PoodleBarkHitmanFrame *frame = (PoodleBarkHitmanFrame *)pFrame;
    volatile PoodleBarkHitmanFrame *vframe = (volatile PoodleBarkHitmanFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile TurnTargetArgs *args = (volatile TurnTargetArgs *)pFrame->m_pNextVariables;
        args->target = Alllevels_Perceptionconverter_savedHitman;
        args->minDist = -100.0f;
        args->mode = 0;
        args->angle = 20.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->turnRes = ((const TurnTargetArgs *)pFrame->m_pNextVariables)->result;
        frame->count = (s32)((ScriptImports.Engine__Random() + 2.0f) + 1.0f);
    case 3:
    case 4:
loop_head:
        if (vframe->count > 0) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5: {
            volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = variables->barkAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return ScriptImports.Engine__Random() * 0.3333333f;
        case 7:
            frame->count = vframe->count - 1;
            goto loop_head;
        }
    case 8:
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Poodle_ReturnToOwnerIfTooFar_fc);
        return SC_CONTINUE;
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Poodle_IsHitmanHoldingFood_fc);
        return SC_CONTINUE;
    case 10:
        ((volatile FrameBitFlags *)pFrame)->checkRes = ((const CheckResultArgs *)pFrame->m_pNextVariables)->status.result;
        if (!((const volatile FrameBitFlags *)pFrame)->checkRes) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_InvestigateHitmanState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 11:
        __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 12:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    }
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
} Alllevels_Poodle_FollowOwnerState_run_Children;

f32 Alllevels_Poodle_FollowOwnerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 facingTolerance;
        f32 followingDistance;
        REF target;
        sptr mode;
    } MoveFrame;
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        u16 animation;
    } AnimationFrame;
    enum { FollowCompleteSlot = 3,
        ChildFrameSize = sizeof(Alllevels_Poodle_FollowOwnerState_run_Children),
        PlayOnce = 1 };
    const Alllevels_Poodle_Variables *variables;
    LocalVarEntry *pFrame;
    volatile Alllevels_Poodle_FollowOwnerState_run_Frame *follow;
    u16 frameSize = ChildFrameSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    follow = (volatile Alllevels_Poodle_FollowOwnerState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 callbackSize = SC_VIRTUAL_FUNCTION(pSS, FollowCompleteSlot)->m_lInputSize;
        if (frameSize < callbackSize) {
            frameSize = callbackSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile MoveFrame *move = (volatile MoveFrame *)pFrame->m_pNextVariables;
        move->target = variables->owner;
        move->followingDistance = -100.0f;
        move->mode = 0;
        move->facingTolerance = 20.0f;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    case 2:
        follow->approachResult = ((volatile MoveFrame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Zactor__Isonstairs(variables->owner)) {
            goto finish;
        }
        if (ScriptImports.Zactor__Getboidspeed(variables->owner) != 0.0f) {
            goto startMoving;
        }
        follow->animationsLeft = (s32)(ScriptImports.Engine__Random() + 3.0f + 2.0f);
    case 3:
    case 4:
idlePoll:
        if (follow->animationsLeft <= 0) {
            goto finish;
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5: {
        volatile AnimationFrame *animation = (volatile AnimationFrame *)pFrame->m_pNextVariables;
        animation->animation = variables->barkAnim;
        animation->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 8:
    case 14:
finish:
        __ob_rt_call(pSS, pFrame, 15, SC_VIRTUAL_FUNCTION(pSS, FollowCompleteSlot));
        return SC_CONTINUE;
startMoving:
        follow->animationsLeft = (s32)(2.0f * ScriptImports.Engine__Random() + 1.0f);
    case 9:
    case 10:
movingPoll:
        if (follow->animationsLeft <= 0) {
            goto finish;
        }
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11: {
        volatile AnimationFrame *animation = (volatile AnimationFrame *)pFrame->m_pNextVariables;
        animation->animation = variables->followForwardAnimation;
        animation->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return ScriptImports.Engine__Random() * 0.3333333f;
    case 7:
        --follow->animationsLeft;
        goto idlePoll;
    case 12: {
        volatile MoveFrame *move = (volatile MoveFrame *)pFrame->m_pNextVariables;
        move->target = variables->owner;
        move->followingDistance = -150.0f;
        move->mode = 0;
        move->facingTolerance = 20.0f;
    }
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    case 13:
        follow->catchUpResult = ((volatile MoveFrame *)pFrame->m_pNextVariables)->result;
        --follow->animationsLeft;
        goto movingPoll;
    case 15:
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

f32 Alllevels_Poodle_StayWithOwnerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        if (pScriptVariables->poodleFlags & 8) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_AlertBarkState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Poodle_WanderNearOwnerState;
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
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Poodle_ChangeStateByMaxNeed_Frame Alllevels_Poodle_ChangeStateByMaxNeed;
    Alllevels_Poodle_PerformPoopingSequence_Frame Alllevels_Poodle_PerformPoopingSequence;
    LocalVarEntry header;
} Alllevels_Poodle_RelieveSelfState_run_Children;

f32 Alllevels_Poodle_RelieveSelfState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        f32 roll;
        MoveResult moveRes;
    } PoodleToiletFrame;
    typedef struct {
        u8 pad0[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, position)];
        sCover cover;
        u8 pad178[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, standAnim) - SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, waypointList)];
        anim standAnim;
        u8 pad1A8[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, pissAnim) - SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, putDownDogAnim)];
        anim pissAnim;
    } PoodleToiletVars;
    typedef char check_poodle_s12_vars[(sizeof(void *) != 4 ||
                                           (SC_MEMBER_OFFSET(PoodleToiletVars, cover) == 0x154 &&
                                               SC_MEMBER_OFFSET(PoodleToiletVars, standAnim) == 0x1A6 &&
                                               SC_MEMBER_OFFSET(PoodleToiletVars, pissAnim) == 0x1BA))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        sptr mode;
        v3 pos;
    } MovePosArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 endFrame;
        f32 speed;
        s32 startTime;
        sptr followUp;
        anim clip;
        u8 pad2E[2];
        v3 dir;
        v3 pos;
    } InterpAnimArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    enum { ChildFrameSize = sizeof(Alllevels_Poodle_RelieveSelfState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PoodleToiletVars *variables = (PoodleToiletVars *)pSS->m_pScriptVariables;
    Alllevels_Poodle_RelieveSelfState_run_Frame *frame = (Alllevels_Poodle_RelieveSelfState_run_Frame *)pFrame;
    volatile PoodleToiletFrame *vframe = (volatile PoodleToiletFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.5f) {
            ScriptImports.Coverlist__Getpisscover(&variables->cover, Alllevels_Basefunc_savedCoverList, pSS->m_rThis, 500.0f);
            if (variables->cover.indx != -1) {
                ScriptImports.Coverlist__Getpissposdir(Alllevels_Basefunc_savedCoverList, pSS->m_rThis, &variables->cover);
                {
                    volatile MovePosArgs *args = (volatile MovePosArgs *)pFrame->m_pNextVariables;
                    ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)args)->targetPos = variables->cover.position;
                    args->mode = 0;
                    __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
                    return SC_CONTINUE;
                }
            case 2: {
                volatile InterpAnimArgs *args = (volatile InterpAnimArgs *)pFrame->m_pNextVariables;
                vframe->moveRes = ((MoveResult)((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)args)->result);
                {
                    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)args;
                    vargs->clip = variables->pissAnim;
                    vargs->pos = variables->cover.position;
                    vargs->dir = variables->cover.facing;
                    vargs->blendOut = -1.0f;
                }
                args->startTime = 0;
                {
                    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)args;
                    vargs->blendIn = -1.0f;
                    vargs->blendInFrames = 1.0f;
                    vargs->flags = 1;
                }
                args->followUp = 0;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
                return SC_CONTINUE;
            }
            case 3: {
                volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
                    vargs->clip = variables->standAnim;
                    vargs->playbackMode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
            case 4:
                goto after4;
            } else {
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Poodle_PerformPoopingSequence_fc);
                return SC_CONTINUE;
            case 5:
                goto after5;
            }
        } else {
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Poodle_PerformPoopingSequence_fc);
            return SC_CONTINUE;
        case 6:
            goto after6;
        }
after4:
after5:
after6:
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Poodle_ReturnToOwnerIfTooFar_fc);
        return SC_CONTINUE;
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Poodle_ChangeStateByMaxNeed_fc);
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

f32 Alllevels_Poodle_ReactToDangerousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        if (((sptr)pScriptVariables->objectInteraction) != 0) {
            ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Dangerous;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
            return SC_CONTINUE;
        }
        break;
    case 2:
        nextState = pScriptVariables->objectInteraction;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_ReactToDamageStatus(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 animationClip;
    Alllevels_Poodle_Variables *pScriptVariables;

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
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, pScriptVariables->idleAnimB4, 1)) {
            animationClip = pScriptVariables->idleAnimB4;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, pScriptVariables->idleAnimB4, 1)) {
            animationClip = pScriptVariables->idleAnimB4;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, pScriptVariables->barkAnim, 1)) {
            animationClip = pScriptVariables->barkAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 4:
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, pScriptVariables->sitAnimB, 1)) {
            animationClip = pScriptVariables->sitAnimB;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 5:
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, pScriptVariables->idleAnimB4, 1)) {
            animationClip = pScriptVariables->idleAnimB4;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        break;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_ReactToInterestingPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        if (((sptr)pScriptVariables->turnTowardSource) != 0) {
            ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Interesting;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
            return SC_CONTINUE;
        }
        break;
    case 2:
        nextState = pScriptVariables->turnTowardSource;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_EnterNearDeathState(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        if (((sptr)pScriptVariables->idleState) != 0) {
            pScriptVariables->perception.level = eInterestlevel_Neutral;
            ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
            return SC_CONTINUE;
        }
        break;
    case 2:
        nextState = pScriptVariables->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_F75(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_AfterAlertBark(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_ReactToStrangePerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        if (((sptr)pScriptVariables->approachSource) != 0) {
            ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Strange;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
            return SC_CONTINUE;
        }
        break;
    case 2:
        nextState = pScriptVariables->approachSource;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_ReactToSuspiciousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        if (((sptr)pScriptVariables->protectDoor) != 0) {
            ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Suspicious;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
            return SC_CONTINUE;
        }
        break;
    case 2:
        nextState = pScriptVariables->protectDoor;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        if (((sptr)pScriptVariables->respondToThreat) != 0) {
            ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Threatening;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
            return SC_CONTINUE;
        }
        break;
    case 2:
        nextState = pScriptVariables->respondToThreat;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Poodle_AlertBarkState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Poodle_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hasOwner = 0;
}

void Alllevels_Poodle_AlertBarkState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef union {
        LocalVarEntry header;
        ScriptStateChangeArguments transition;
        ScriptStateTransitionFrame stateChange;
        ScriptPerceptionArguments perception;
    } PerceptionFrame;
    const Alllevels_Poodle_Variables *vars = pSS->m_pScriptVariables;
    PerceptionFrame *frame = SF.Alloc(sizeof(*frame));
    const ScriptPerception *perception = pData;
    ePerceptionType type;

    if (frame == NULL)
        ZDebugBreak();
    type = perception->type;
    if (type == ePerceptionType_CorpseVisible) {
        if (perception->source != vars->owner) {
            frame->transition.target = &Alllevels_Poodle_ChaseTargetState;
            __ob_rt_call_state(pSS, &frame->header, 13, &__ob_rt_change_state);
        }
    } else if (type != ePerceptionType_BloodStain && pSS->m_pMessageHandler != NULL) {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void Alllevels_Poodle_AlertBarkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_helprequestaccepted:
        Alllevels_Poodle_AlertBarkState_on_helprequestaccepted(pSS, msg, pData);
        return;
    case MSG_perception:
        Alllevels_Poodle_AlertBarkState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    LocalVarEntry header;
    Alllevels_Poodle_PlayBark_Frame Alllevels_Poodle_PlayBark;
    Alllevels_Poodle_TurnTowardsObject_Frame Alllevels_Poodle_TurnTowardsObject;
} Alllevels_Poodle_AlertBarkState_run_Children;

f32 Alllevels_Poodle_AlertBarkState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct PoodleOwnerHandle *PoodleOwnerRef;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 checkRes : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        s32 barkCount;
        MoveResult moveRes;
    } PoodleOwnerBarkFrame;
    typedef struct {
        u8 pad0[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, poodleFlags)];
        s32 flags;
        u8 pad180[SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, owner) - SC_MEMBER_OFFSET(Alllevels_Poodle_Variables, leashRange)];
        SC_POINTER_TYPED_WORD(PoodleOwnerRef) owner;
    } PoodleOwnerBarkVars;
    typedef char check_poodle_s13_vars[(sizeof(void *) != 4 ||
                                           (SC_MEMBER_OFFSET(PoodleOwnerBarkVars, flags) == 0x17C &&
                                               SC_MEMBER_OFFSET(PoodleOwnerBarkVars, owner) == 0x1D8))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        struct {
            u8 bit0 : 1;
            u8 : 7;
        } flags;
        u8 pad19[3];
        SC_POINTER_SLOT(PoodleOwnerRef) target;
        sptr mode;
    } MoveTargetArgs;
    typedef struct {
        LocalVarEntry header;
        u8 status;
        u8 opt;
        u8 pad16[2];
        SC_POINTER_TYPED_WORD(PoodleOwnerRef) target;
    } LookTargetArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Poodle_AlertBarkState_run_Children),
        SlotFinish = 72 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PoodleOwnerBarkVars *variables = (PoodleOwnerBarkVars *)pSS->m_pScriptVariables;
    Alllevels_Poodle_AlertBarkState_run_Frame *frame = (Alllevels_Poodle_AlertBarkState_run_Frame *)pFrame;
    volatile PoodleOwnerBarkFrame *vframe = (volatile PoodleOwnerBarkFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->barkCount = ScriptImports.Engine__Randomrange(2, 5);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_MoveRandomlyAroundOwner_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->owner;
            args->mode = 0;
            ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)args)->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile LookTargetArgs *args = (volatile LookTargetArgs *)pFrame->m_pNextVariables;
        vframe->moveRes = ((MoveResult)((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)args)->result);
        args->target = variables->owner;
        ((volatile Alllevels_Poodle_TurnTowardsObject_Frame *)args)->runFlag = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Poodle_TurnTowardsObject_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((volatile FrameBitFlags *)pFrame)->checkRes = ((const LookTargetArgs *)pFrame->m_pNextVariables)->status;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Poodle_PlaySitAnimation_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
    case 7:
loop_head:
        if (vframe->barkCount > 0 && (variables->flags & PERCEPTION_FLAG_UPPER_BODY_LOCKED)) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8: {
            ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->playSound = variables->flags >> 4;
            ((volatile Alllevels_Poodle_PlayBark_Frame *)pFrame->m_pNextVariables)->sound = 15;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Poodle_PlayBark_fc);
            return SC_CONTINUE;
        }
        case 9:
            pFrame->m_lFunctionIndex = 10;
            return ScriptImports.Engine__Random() * SC_FOLDED((f32)0.2, 0.199999988f);
        case 10:
            frame->barkCount = vframe->barkCount - 1;
            goto loop_head;
        }
    case 11:
        __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
    case 12:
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

void Alllevels_Poodle_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        Alllevels_Poodle_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_perception:
        Alllevels_Poodle_on_perception(pSS, msg, pData);
        return;
    case MSG_evsmdog_ownerwalksdoor:
        Alllevels_Poodle_on_evsmdog_ownerwalksdoor(pSS, msg, pData);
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

f32 Alllevels_Poodle_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Poodle_root_enter_fc);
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

void Alllevels_Poodle_StaticImports(ScriptState *pSS) {
}

void Alllevels_Poodle_Initialize(void) {
}

f32 Alllevels_Poodle_InitNeedTimes(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 needTime;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        needTime = 180.0f;
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_FOOD, 5.0f);
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_DRINK, needTime);
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_TOILET, needTime);
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_INTEREST, 50.0f);
    }
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_POODLE_OWNERSHIP_HELPERS_IN_MISSION
f32 Alllevels_Poodle_SetOwner(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_SetOwner_Frame *frame;
    Alllevels_Poodle_Variables *vars;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Poodle_SetOwner_Frame *)pFrame;
    vars = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->owner = frame->owner;
        vars->hasOwner = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_SetCanRelieveSelf(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Poodle_SetCanRelieveSelf_Frame *vframe;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Poodle_SetCanRelieveSelf_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->poodleFlags = (pScriptVariables->poodleFlags & ~0x40) | ((vframe->flag & 1) << 6);
    }
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Poodle_InitInterestLevels(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->impactLevel = 1;
        pScriptVariables->shotLevel = 4;
        pScriptVariables->painLevel = 4;
        pScriptVariables->dieLevel = 4;
        pScriptVariables->helpRequestLevel = 0;
        pScriptVariables->strangulatedLevel = 1;
        pScriptVariables->silentShotLevel = 1;
        pScriptVariables->cutThroatLevel = 1;
        pScriptVariables->emptyLevel = 0;
        pScriptVariables->distractionLevel = 1;
        pScriptVariables->footStepLevel = 0;
        pScriptVariables->doorLevel = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_SelectBehaviorStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        Alllevels_Poodle_Variables *selection = pScriptVariables;
        selection->idleState = &Alllevels_Poodle_StayWithOwnerState;
        selection->turnTowardSource = &Alllevels_Poodle_ChaseTargetState;
        selection->approachSource = &Alllevels_Poodle_ChaseTargetState;
        selection->protectDoor = &Alllevels_Poodle_ChaseTargetState;
        selection->respondToThreat = &Alllevels_Poodle_InvestigateHitmanState;
        selection->objectInteraction = &Alllevels_Poodle_InvestigateHitmanState;
    }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_PerformPoopingSequence(ScriptState *pSS) {
    u32 messageData;
    u32 messageData2;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    volatile Alllevels_Poodle_PerformPoopingSequence_Frame *vframe;
    LocalVarEntry *child;
    f32 result;
    u32 self;
    u32 resume;
    Alllevels_Poodle_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Poodle_PerformPoopingSequence_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->ref = 0;
        if (ScriptImports.Zlist__Getcount(*(u32 *)&pScriptVariables->poopPoints) != 0) {
            *(s32 *)&pScriptVariables->poopPointIndex = *(s32 *)&pScriptVariables->poopPointIndex + 1;
            if (*(s32 *)&pScriptVariables->poopPointIndex >= ScriptImports.Zlist__Getcount(*(u32 *)&pScriptVariables->poopPoints)) {
                *(s32 *)&pScriptVariables->poopPointIndex = 0;
            }
            vframe->ref = ScriptImports.Zlist__Getref(*(u32 *)&pScriptVariables->poopPoints, *(s32 *)&pScriptVariables->poopPointIndex);
        }
        if (*(u32 *)&pScriptVariables->owner != 0) {
            self = pSS->m_rThis;
            messageData = self;
            SF.SendCommand(*(u32 *)&pScriptVariables->owner, MSG_evsmdog_startshitting, &messageData, self);
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = (u16) * (u16 *)&pScriptVariables->shitAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = 180.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        if (*(s32 *)&pScriptVariables->poopPointIndex != -1 && vframe->ref != 0) {
            vframe->poopPoint = vframe->ref;
            ScriptImports.Zgeom__Copyobjectposdir(vframe->poopPoint, *(u32 *)&pScriptVariables->poopObject);
        }
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = (u16) * (u16 *)&pScriptVariables->shitAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 180.0f;
            playback->to = 365.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        if (*(u32 *)&pScriptVariables->owner == 0) {
            break;
        }
        messageData2 = vframe->ref;
        SF.SendCommand(*(u32 *)&pScriptVariables->owner, MSG_evsmdog_endshitting, &messageData2, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 5)) {
            break;
        } else {
            return 0.0f;
        }
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 Alllevels_Poodle_PlaySitAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Poodle_Variables *pScriptVariables;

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
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->sitClip;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->posture = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_PlayPostureAnimation(ScriptState *pSS) {
    typedef enum {
        PoodleStanding,
        PoodleSitting,
        PoodleLying,
    } PoodlePosture;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PoodleAnimationArguments;
    enum { PlayOnce = 1 };
    LocalVarEntry *frame = __ob_rt_frame(pSS);
    Alllevels_Poodle_Variables *vars = pSS->m_pScriptVariables;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *arguments;

    switch ((u16)(frame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->m_pNextVariables = SF.Alloc(sizeof(PoodleAnimationArguments));
        if (frame->m_pNextVariables == NULL) {
            frame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        frame->m_lNextVariablesSize = sizeof(PoodleAnimationArguments);
        frame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (((PoodlePosture)vars->posture) != PoodleLying)
            goto reset_posture;
        arguments = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)frame->m_pNextVariables;
        arguments->playbackMode = PlayOnce;
        arguments->clip = vars->sitClip;
        __ob_rt_call(pSS, frame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        vars->posture = PoodleSitting;
reset_posture:
        vars->posture = PoodleStanding;
        break;
    }
    SF.Free(frame->m_pNextVariables);
    frame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_InvestigateHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_InvestigateHitmanState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->reactions = 0;
        pStateVariables->reactWithSound = 1;
        pStateVariables->stayBack = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Poodle_InvestigateHitmanState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Poodle_InvestigateHitmanState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->reactWithSound = 0;
}

void Alllevels_Poodle_InvestigateHitmanState_on_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectnotvisible_Payload *payload = pData;
    LocalVarEntry *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->subject == Alllevels_Perceptionconverter_savedHitman) {
        __ob_rt_call(pSS, callFrame, 0xA, &Alllevels_Poodle_F75_fc);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_5:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_5;
        }
    }
    SF.Free(callFrame);
}

void Alllevels_Poodle_InvestigateHitmanState_on_pathcloseddoor(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Poodle_InvestigateHitmanState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->stayBack = 1;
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

void Alllevels_Poodle_InvestigateHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        ScriptBool handled;
        ScriptPerception perception;
    } PerceptionFilterFrame;
    typedef char check_perception_filter_frame[(sizeof(void *) != 4 || sizeof(PerceptionFilterFrame) == 0x40) ? 1 : -1];
    Alllevels_Poodle_InvestigateHitmanState_Variables *state = pSS->m_pStateVariables;
    PerceptionFilterFrame *frame = SF.Alloc(sizeof(*frame));
    const ScriptPerception *perception = pData;
    volatile ScriptBool handled;

    if (frame == NULL)
        ZDebugBreak();
    if (perception->type == ePerceptionType_Sound_Door)
        state->stayBack = 0;
    ((Alllevels_Perceptionconverter_IsSoundPerception_Frame *)frame)->perception = *perception;
    __ob_rt_call(pSS, &frame->header, 11, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
    handled = frame->handled;
    if (!handled)
        sc_forward_message(pSS, msg, pData);
    SF.Free(frame);
}

void Alllevels_Poodle_InvestigateHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectnotvisible:
        Alllevels_Poodle_InvestigateHitmanState_on_objectnotvisible(pSS, msg, pData);
        return;
    case MSG_helprequestaccepted:
        Alllevels_Poodle_InvestigateHitmanState_on_helprequestaccepted(pSS, msg, pData);
        return;
    case MSG_perception:
        Alllevels_Poodle_InvestigateHitmanState_on_perception(pSS, msg, pData);
        return;
    case MSG_pathcloseddoor:
        Alllevels_Poodle_InvestigateHitmanState_on_pathcloseddoor(pSS, msg, pData);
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
    Alllevels_Poodle_IsHitmanHoldingFood_Frame Alllevels_Poodle_IsHitmanHoldingFood;
    Alllevels_Poodle_PlayBark_Frame Alllevels_Poodle_PlayBark;
    LocalVarEntry header;
    Alllevels_Poodle_TurnTowardsObject_Frame Alllevels_Poodle_TurnTowardsObject;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Poodle_InvestigateHitmanState_run_Children;

f32 Alllevels_Poodle_InvestigateHitmanState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 targetInFront : 1;
        u8 targetHoldingFood : 1;
        u8 : 6;
        s32 moveResult;
        f32 distanceMeters;
    } InspectFrame;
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
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 facingTolerance;
        f32 followingDistance;
        REF target;
        sptr mode;
    } MoveFrame;
    typedef struct {
        LocalVarEntry header;
        u8 hasFood : 1;
        u8 : 7;
    } FoodFrame;
    enum {
        ReactionSlot = 3,
        ReactWithSound = 1,
        StayBack = 2,
        ReactionLimit = 11,
        WarningSound = 15,
        ChildFrameSize = sizeof(Alllevels_Poodle_InvestigateHitmanState_run_Children)
    };
    LocalVarEntry *pFrame;
    volatile InspectFrame *inspection;
    const Alllevels_Poodle_Variables *variables;
    Alllevels_Poodle_InvestigateHitmanState_Variables *state;
    u16 frameSize = ChildFrameSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    inspection = (volatile InspectFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 callbackSize = SC_VIRTUAL_FUNCTION(pSS, ReactionSlot)->m_lInputSize;
        if (frameSize < callbackSize) {
            frameSize = callbackSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile FacingFrame *facing = (volatile FacingFrame *)pFrame->m_pNextVariables;
        facing->target = Alllevels_Perceptionconverter_savedHitman;
        facing->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Poodle_TurnTowardsObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        ReactFrame *reaction = (ReactFrame *)pFrame->m_pNextVariables;
        inspection->targetInFront = reaction->playSound;
        if (state->flags & ReactWithSound) {
            ((volatile ReactFrame *)reaction)->playSound = state->flags;
            ((ReactFrame *)pFrame->m_pNextVariables)->sound = WarningSound;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Poodle_PlayBark_fc);
            return SC_CONTINUE;
        }
    }
    case 4:
checkDistance:
        inspection->distanceMeters =
            ScriptImports.Zgeom__Getdistancetoobject(
                pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) *
            0.01f;
        if ((f32)variables->leashRange < inspection->distanceMeters) {
            __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, ReactionSlot));
            return SC_CONTINUE;
        }
        if (2.0f < inspection->distanceMeters &&
            !(state->flags & StayBack)) {
            volatile MoveFrame *move = (volatile MoveFrame *)pFrame->m_pNextVariables;
            move->target = Alllevels_Perceptionconverter_savedHitman;
            move->followingDistance = -150.0f;
            move->mode = 0;
            move->facingTolerance = 20.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        }
    case 5:
checkFood:
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Poodle_IsHitmanHoldingFood_fc);
        return SC_CONTINUE;
    case 3:
        ++state->reactions;
        if (state->reactions >= ReactionLimit) {
            __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, ReactionSlot));
            return SC_CONTINUE;
        }
        goto checkDistance;
    case 6:
        inspection->moveResult =
            ((volatile MoveFrame *)pFrame->m_pNextVariables)->result;
        goto checkFood;
    case 7: {
        FoodFrame *food = (FoodFrame *)pFrame->m_pNextVariables;
        inspection->targetHoldingFood = food->hasFood;
        if (inspection->targetHoldingFood) {
            ((ScriptStateChangeArguments *)food)->target = &Alllevels_Poodle_BegForFoodState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 8:
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Poodle_ReturnToOwnerIfTooFar_fc);
        return SC_CONTINUE;
    case 9:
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

f32 Alllevels_Poodle_PlayTurnAnimation(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 runFlag : 1;
        u8 : 7;
    } FrameBitFlags;
    enum { ChildFrameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const volatile FrameBitFlags *vframeBits = (const volatile FrameBitFlags *)pFrame;
    Alllevels_Poodle_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Poodle_PlayTurnAnimation_Frame *frame = (Alllevels_Poodle_PlayTurnAnimation_Frame *)pFrame;
    volatile Alllevels_Poodle_PlayTurnAnimation_Frame *vframe = (volatile Alllevels_Poodle_PlayTurnAnimation_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->angle = frame->inputAngle;
        if (vframe->angle < 180.0f) {
            if (vframe->angle < 112.5f) {
                if (vframe->angle < 67.5f) {
                    if (!(vframe->angle < 22.5f)) {
                        {
                            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                            args->clip = variables->turnR45;
                            args->playbackMode = ANIMCON_StopMatching;
                        }
                        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    case 2:;
                    }
                } else if (vframeBits->runFlag) {
                    {
                        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = variables->turnR90Run;
                        args->playbackMode = ANIMCON_StopMatching;
                    }
                    __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                case 3:;
                } else {
                    {
                        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = variables->turnR90;
                        args->playbackMode = ANIMCON_StopMatching;
                    }
                    __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                case 4:;
                }
            } else if (vframe->angle < 157.5f) {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->turnR135;
                    args->playbackMode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 5:;
            } else if (vframeBits->runFlag) {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->turnR180Run;
                    args->playbackMode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 6:;
            } else {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->left180Anim;
                    args->playbackMode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 7:;
            }
        } else if (vframe->angle < 292.5f) {
            if (vframe->angle < 247.5f) {
                if (vframe->angle < 202.5f) {
                    if (vframeBits->runFlag) {
                        {
                            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                            args->clip = variables->turnL180Run;
                            args->playbackMode = ANIMCON_StopMatching;
                        }
                        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    case 8:;
                    } else {
                        {
                            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                            args->clip = variables->left180Anim;
                            args->playbackMode = ANIMCON_StopMatching;
                        }
                        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    case 9:;
                    }
                } else {
                    {
                        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = variables->turnL135;
                        args->playbackMode = ANIMCON_StopMatching;
                    }
                    __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                case 10:;
                }
            } else if (vframeBits->runFlag) {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->turnL90Run;
                    args->playbackMode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 11:;
            } else {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->turnL90;
                    args->playbackMode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 12:;
            }
        } else if (vframe->angle < 337.5f) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = variables->turnL45;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 13:;
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_TurnTowardsObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Poodle_TurnTowardsObject_Frame *frame;
    volatile Alllevels_Poodle_TurnTowardsObject_Frame *vframe;
    LocalVarEntry *child;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Poodle_TurnTowardsObject_Frame *)pFrame;
    vframe = (volatile Alllevels_Poodle_TurnTowardsObject_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayTurnAnimation)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->angletoobject = 10.0f;
        if (vframe->target == 0) {
            *(s8 *)&frame->frameFlags = 0;
        } else {
            vframe->angletoobject = ScriptImports.Zgeom__Getangletoobject(pSS->m_rThis, vframe->target);
            if (vframe->angletoobject < 0.0f) {
                vframe->angletoobject = (f32)(vframe->angletoobject + 360.0f);
            }
            if (!(22.5f < vframe->angletoobject)) {
                *(s8 *)&frame->frameFlags = 0;
            } else {
                if (vframe->angletoobject < 337.5f) {
                    {
                        volatile Alllevels_Poodle_PlayTurnAnimation_Frame *args = (volatile Alllevels_Poodle_PlayTurnAnimation_Frame *)pFrame->m_pNextVariables;
                        args->inputAngle = vframe->angletoobject;
                        args->runFlag = vframe->runFlagByte;
                    }
                    __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayTurnAnimation));
                    return SC_CONTINUE;
                }
                *(s8 *)&frame->frameFlags = 0;
            }
        }
cleanup_next_frame:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
        return __ob_rt_return(pSS);
    case 2:
        *(s8 *)&frame->frameFlags = 1;
        goto cleanup_next_frame;
    }
    goto cleanup_next_frame;
}

void Alllevels_Poodle_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Poodle_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Poodle_StopBloodTrailState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Poodle_StopBloodTrailState_run(ScriptState *pSS) {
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
        ScriptImports.Zhm3Actor__Setleavebloodtrail(pSS->m_rThis, 0);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_DieState);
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
