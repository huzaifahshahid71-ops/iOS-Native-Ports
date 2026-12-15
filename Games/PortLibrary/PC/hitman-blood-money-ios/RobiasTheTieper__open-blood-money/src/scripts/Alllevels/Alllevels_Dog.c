#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Dog.h"
#include "payloads.h"
#include "Alllevels/Basefunc.h"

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ArriveAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToHit_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_UseAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_CheckWaypointUsable_fc;
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Basefunc;
extern const STATECONTROLLER Alllevels_Basefunc_root;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Basefunc_Imports(ScriptState *pSS);
extern REF Alllevels_Basefunc_savedCoverList;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Dog_BarkForHelpState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_BarkForHelpState_run_fc;
const STATECONTROLLER Alllevels_Dog_BarkForHelpState;
const FUNCTIONCONTROLLER Alllevels_Dog_ChaseAndBiteTargetState_run_fc;
const STATECONTROLLER Alllevels_Dog_ChaseAndBiteTargetState;
const FUNCTIONCONTROLLER Alllevels_Dog_MakeActorVisible_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_PlayBarkSound_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_GetClosestPositionInPreferredArea_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_GuardAreaState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_GuardAreaState_run_fc;
const STATECONTROLLER Alllevels_Dog_GuardAreaState;
const STATECONTROLLER Alllevels_Dog_state3;
const FUNCTIONCONTROLLER Alllevels_Dog_GuardAreaPerceivingState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_GuardAreaPerceivingState_run_fc;
const STATECONTROLLER Alllevels_Dog_GuardAreaPerceivingState;
const FUNCTIONCONTROLLER Alllevels_Dog_ChooseStateForNeed_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_DieState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_DieState_run_fc;
const STATECONTROLLER Alllevels_Dog_DieState;
const FUNCTIONCONTROLLER Alllevels_Dog_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_EatItemState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_EatItemState_run_fc;
const STATECONTROLLER Alllevels_Dog_EatItemState;
const FUNCTIONCONTROLLER Alllevels_Dog_ClassifyPerceptionLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_PlayHowl_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSoundState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSound_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_InspectItemState_run_fc;
const STATECONTROLLER Alllevels_Dog_InspectItemState;
const FUNCTIONCONTROLLER Alllevels_Dog_InvestigateDeadBodyState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_InvestigateDeadBodyState_run_fc;
const STATECONTROLLER Alllevels_Dog_InvestigateDeadBodyState;
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSoundState_run_fc;
const STATECONTROLLER Alllevels_Dog_ReactToSoundState;
const FUNCTIONCONTROLLER Alllevels_Dog_IsActorInsideArea_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_PlayLieAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_NeedsState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_WalkToFoodAndEatState_run_fc;
const STATECONTROLLER Alllevels_Dog_WalkToFoodAndEatState;
const FUNCTIONCONTROLLER Alllevels_Dog_LieIdleState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_LieIdleState_run_fc;
const STATECONTROLLER Alllevels_Dog_LieIdleState;
const FUNCTIONCONTROLLER Alllevels_Dog_RelieveSelfState_run_fc;
const STATECONTROLLER Alllevels_Dog_RelieveSelfState;
const FUNCTIONCONTROLLER Alllevels_Dog_NeedsState_run_fc;
const STATECONTROLLER Alllevels_Dog_NeedsState;
const FUNCTIONCONTROLLER Alllevels_Dog_SitIdleState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_SitIdleState_run_fc;
const STATECONTROLLER Alllevels_Dog_SitIdleState;
const FUNCTIONCONTROLLER Alllevels_Dog_SleepState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_SleepState_run_fc;
const STATECONTROLLER Alllevels_Dog_SleepState;
const FUNCTIONCONTROLLER Alllevels_Dog_StandIdleState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_StandIdleState_run_fc;
const STATECONTROLLER Alllevels_Dog_StandIdleState;
const FUNCTIONCONTROLLER Alllevels_Dog_AfterBarkSound_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToDangerousPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_InitializeFollowPath_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToInterestingPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_EnterNearDeathState_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_EnterIdle_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_RelieveSelf_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_root_run_fc;
const STATECONTROLLER Alllevels_Dog_root;
const FUNCTIONCONTROLLER Alllevels_Dog_InitializeNeedTimers_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ChooseDefaultStates_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_SetSoundReactionLevels_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_InitializeDefaultStates_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_PlayDefecateAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_PlaySitAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_PlayStandAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_state18_run_fc;
const STATECONTROLLER Alllevels_Dog_state18;
const FUNCTIONCONTROLLER Alllevels_Dog_ReturnToSleepState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_ReturnToSleepState_run_fc;
const STATECONTROLLER Alllevels_Dog_ReturnToSleepState;
const FUNCTIONCONTROLLER Alllevels_Dog_StopBloodTrailState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Dog_StopBloodTrailState_run_fc;
const STATECONTROLLER Alllevels_Dog_StopBloodTrailState;
const FUNCTIONCONTROLLER SuspendState_run_fc;
f32 Alllevels_Dog_BarkForHelpState_enter(ScriptState *pSS);
void Alllevels_Dog_BarkForHelpState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_BarkForHelpState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_BarkForHelpState_run(ScriptState *pSS);
void Alllevels_Dog_ChaseAndBiteTargetState_on_pathcloseddoor(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_ChaseAndBiteTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_ChaseAndBiteTargetState_run(ScriptState *pSS);
f32 Alllevels_Dog_MakeActorVisible(ScriptState *pSS);
f32 Alllevels_Dog_PlayBarkSound(ScriptState *pSS);
f32 Alllevels_Dog_GetClosestPositionInPreferredArea(ScriptState *pSS);
f32 Alllevels_Dog_GuardAreaState_enter(ScriptState *pSS);
void Alllevels_Dog_GuardAreaState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_GuardAreaState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_GuardAreaState_run(ScriptState *pSS);
f32 Alllevels_Dog_GuardAreaPerceivingState_enter(ScriptState *pSS);
void Alllevels_Dog_GuardAreaPerceivingState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_GuardAreaPerceivingState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_GuardAreaPerceivingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_GuardAreaPerceivingState_run(ScriptState *pSS);
f32 Alllevels_Dog_ChooseStateForNeed(ScriptState *pSS);
f32 Alllevels_Dog_DieState_enter(ScriptState *pSS);
void Alllevels_Dog_DieState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_DieState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_DieState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_DieState_run(ScriptState *pSS);
f32 Alllevels_Dog_root_enter(ScriptState *pSS);
f32 Alllevels_Dog_EatItemState_destroy(ScriptState *pSS);
f32 Alllevels_Dog_EatItemState_run(ScriptState *pSS);
f32 Alllevels_Dog_ClassifyPerceptionLevel(ScriptState *pSS);
f32 Alllevels_Dog_PlayHowl(ScriptState *pSS);
void Alllevels_Dog_Imports(ScriptState *pSS);
f32 Alllevels_Dog_ReactToSoundState_enter(ScriptState *pSS);
f32 Alllevels_Dog_ReactToSound(ScriptState *pSS);
f32 Alllevels_Dog_InspectItemState_run(ScriptState *pSS);
f32 Alllevels_Dog_InvestigateDeadBodyState_enter(ScriptState *pSS);
void Alllevels_Dog_InvestigateDeadBodyState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_InvestigateDeadBodyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_InvestigateDeadBodyState_run(ScriptState *pSS);
void Alllevels_Dog_InspectItemState_on_pathcloseddoor(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_InspectItemState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_InspectItemState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_ReactToSoundState_run(ScriptState *pSS);
f32 Alllevels_Dog_IsActorInsideArea(ScriptState *pSS);
f32 Alllevels_Dog_PlayLieAnimation(ScriptState *pSS);
void Alllevels_Dog_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_NeedsState_destroy(ScriptState *pSS);
f32 Alllevels_Dog_WalkToFoodAndEatState_run(ScriptState *pSS);
f32 Alllevels_Dog_LieIdleState_enter(ScriptState *pSS);
f32 Alllevels_Dog_LieIdleState_run(ScriptState *pSS);
f32 Alllevels_Dog_RelieveSelfState_run(ScriptState *pSS);
f32 Alllevels_Dog_NeedsState_run(ScriptState *pSS);
f32 Alllevels_Dog_SitIdleState_enter(ScriptState *pSS);
f32 Alllevels_Dog_SitIdleState_run(ScriptState *pSS);
f32 Alllevels_Dog_SleepState_enter(ScriptState *pSS);
f32 Alllevels_Dog_SleepState_run(ScriptState *pSS);
f32 Alllevels_Dog_StandIdleState_enter(ScriptState *pSS);
f32 Alllevels_Dog_StandIdleState_run(ScriptState *pSS);
f32 Alllevels_Dog_AfterBarkSound(ScriptState *pSS);
f32 Alllevels_Dog_ReactToDangerousPerception(ScriptState *pSS);
f32 Alllevels_Dog_InitializeFollowPath(ScriptState *pSS);
f32 Alllevels_Dog_ReactToInterestingPerception(ScriptState *pSS);
f32 Alllevels_Dog_EnterNearDeathState(ScriptState *pSS);
f32 Alllevels_Dog_EnterIdle(ScriptState *pSS);
f32 Alllevels_Dog_ReactToStrangePerception(ScriptState *pSS);
f32 Alllevels_Dog_ReactToSuspiciousPerception(ScriptState *pSS);
f32 Alllevels_Dog_ReactToThreateningPerception(ScriptState *pSS);
void Alllevels_Dog_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_RelieveSelf(ScriptState *pSS);
f32 Alllevels_Dog_root_run(ScriptState *pSS);
void Alllevels_Dog_StaticImports(ScriptState *pSS);
void Alllevels_Dog_Initialize(void);
f32 Alllevels_Dog_InitializeNeedTimers(ScriptState *pSS);
f32 Alllevels_Dog_ChooseDefaultStates(ScriptState *pSS);
f32 Alllevels_Dog_SetSoundReactionLevels(ScriptState *pSS);
f32 Alllevels_Dog_InitializeDefaultStates(ScriptState *pSS);
f32 Alllevels_Dog_PlayDefecateAnimation(ScriptState *pSS);
f32 Alllevels_Dog_PlaySitAnimation(ScriptState *pSS);
f32 Alllevels_Dog_PlayStandAnimation(ScriptState *pSS);
f32 Alllevels_Dog_state18_run(ScriptState *pSS);
f32 Alllevels_Dog_ReturnToSleepState_enter(ScriptState *pSS);
void Alllevels_Dog_ReturnToSleepState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Dog_ReturnToSleepState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Dog_ReturnToSleepState_run(ScriptState *pSS);
void Alllevels_Dog_UnpackResources(ScriptState *pSS);
void Alllevels_Dog_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Dog_StopBloodTrailState_enter(ScriptState *pSS);
f32 Alllevels_Dog_StopBloodTrailState_run(ScriptState *pSS);
f32 SuspendState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Dog_functions[] = {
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
    &Alllevels_Dog_AfterBarkSound_fc,
    &Alllevels_Dog_PlayBarkSound_fc,
    &Alllevels_Dog_RelieveSelf_fc,
    &Alllevels_Dog_ChooseStateForNeed_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3,
    VSlot_HandleDeath = 67,
    VSlot_ChooseStateForNeed = 78
};
static const STATECONTROLLER *const Alllevels_Dog_virtual_states[] = {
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
enum {
    VState_DieState = 3,
    VState_ChaseAndBiteTargetState = 8
};
const FUNCTIONCONTROLLER Alllevels_Dog_BarkForHelpState_enter_fc = { Alllevels_Dog_BarkForHelpState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_BarkForHelpState_run_fc = { Alllevels_Dog_BarkForHelpState_run, sizeof(Alllevels_Dog_BarkForHelpState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_BarkForHelpState_run_Frame, deadline), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ChaseAndBiteTargetState_run_fc = { Alllevels_Dog_ChaseAndBiteTargetState_run, sizeof(Alllevels_Dog_ChaseAndBiteTargetState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_ChaseAndBiteTargetState_run_Frame, turnRes), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_MakeActorVisible_fc = { Alllevels_Dog_MakeActorVisible, sizeof(Alllevels_Dog_MakeActorVisible_Frame), SC_LOCALS_SIZE(Alllevels_Dog_MakeActorVisible_Frame, suit), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_PlayBarkSound_fc = { Alllevels_Dog_PlayBarkSound, sizeof(Alllevels_Dog_PlayBarkSound_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_GetClosestPositionInPreferredArea_fc = { Alllevels_Dog_GetClosestPositionInPreferredArea, sizeof(Alllevels_Dog_GetClosestPositionInPreferredArea_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_GuardAreaState_enter_fc = { Alllevels_Dog_GuardAreaState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_GuardAreaState_run_fc = { Alllevels_Dog_GuardAreaState_run, sizeof(Alllevels_Dog_GuardAreaState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_GuardAreaState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_GuardAreaPerceivingState_enter_fc = { Alllevels_Dog_GuardAreaPerceivingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_GuardAreaPerceivingState_run_fc = { Alllevels_Dog_GuardAreaPerceivingState_run, sizeof(Alllevels_Dog_GuardAreaPerceivingState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_GuardAreaPerceivingState_run_Frame, frameFlags), 0 };
static unsigned short Alllevels_Dog_ChooseStateForNeed_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Dog_ChooseStateForNeed_Frame, currentState), SC_MEMBER_END(Alllevels_Dog_ChooseStateForNeed_Frame, currentState), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Dog_ChooseStateForNeed_fc = { Alllevels_Dog_ChooseStateForNeed, sizeof(Alllevels_Dog_ChooseStateForNeed_Frame), SC_LOCALS_SIZE(Alllevels_Dog_ChooseStateForNeed_Frame, roll), Alllevels_Dog_ChooseStateForNeed_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Dog_DieState_enter_fc = { Alllevels_Dog_DieState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_DieState_run_fc = { Alllevels_Dog_DieState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_root_enter_fc = { Alllevels_Dog_root_enter, sizeof(Alllevels_Dog_root_enter_Frame), SC_LOCALS_SIZE(Alllevels_Dog_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_EatItemState_destroy_fc = { Alllevels_Dog_EatItemState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_EatItemState_run_fc = { Alllevels_Dog_EatItemState_run, sizeof(Alllevels_Dog_EatItemState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_EatItemState_run_Frame, bitesRemaining), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ClassifyPerceptionLevel_fc = { Alllevels_Dog_ClassifyPerceptionLevel, sizeof(Alllevels_Dog_ClassifyPerceptionLevel_Frame), SC_LOCALS_SIZE(Alllevels_Dog_ClassifyPerceptionLevel_Frame, classifyFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_PlayHowl_fc = { Alllevels_Dog_PlayHowl, sizeof(Alllevels_Dog_PlayHowl_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSoundState_enter_fc = { Alllevels_Dog_ReactToSoundState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSound_fc = { Alllevels_Dog_ReactToSound, sizeof(Alllevels_Dog_ReactToSound_Frame), SC_LOCALS_SIZE(Alllevels_Dog_ReactToSound_Frame, unknown3F), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_InspectItemState_run_fc = { Alllevels_Dog_InspectItemState_run, sizeof(Alllevels_Dog_InspectItemState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_InspectItemState_run_Frame, endTime), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_InvestigateDeadBodyState_enter_fc = { Alllevels_Dog_InvestigateDeadBodyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_InvestigateDeadBodyState_run_fc = { Alllevels_Dog_InvestigateDeadBodyState_run, sizeof(Alllevels_Dog_InvestigateDeadBodyState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_InvestigateDeadBodyState_run_Frame, roll), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSoundState_run_fc = { Alllevels_Dog_ReactToSoundState_run, sizeof(Alllevels_Dog_ReactToSoundState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_ReactToSoundState_run_Frame, turnRes), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_IsActorInsideArea_fc = { Alllevels_Dog_IsActorInsideArea, sizeof(Alllevels_Dog_IsActorInsideArea_Frame), SC_LOCALS_SIZE(Alllevels_Dog_IsActorInsideArea_Frame, actorPosition), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_PlayLieAnimation_fc = { Alllevels_Dog_PlayLieAnimation, sizeof(Alllevels_Dog_PlayLieAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Dog_PlayLieAnimation_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_NeedsState_destroy_fc = { Alllevels_Dog_NeedsState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_WalkToFoodAndEatState_run_fc = { Alllevels_Dog_WalkToFoodAndEatState_run, sizeof(Alllevels_Dog_WalkToFoodAndEatState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_WalkToFoodAndEatState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_LieIdleState_enter_fc = { Alllevels_Dog_LieIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_LieIdleState_run_fc = { Alllevels_Dog_LieIdleState_run, sizeof(Alllevels_Dog_LieIdleState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_LieIdleState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_RelieveSelfState_run_fc = { Alllevels_Dog_RelieveSelfState_run, sizeof(Alllevels_Dog_RelieveSelfState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_RelieveSelfState_run_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_NeedsState_run_fc = { Alllevels_Dog_NeedsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_SitIdleState_enter_fc = { Alllevels_Dog_SitIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_SitIdleState_run_fc = { Alllevels_Dog_SitIdleState_run, sizeof(Alllevels_Dog_SitIdleState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_SitIdleState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_SleepState_enter_fc = { Alllevels_Dog_SleepState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_SleepState_run_fc = { Alllevels_Dog_SleepState_run, sizeof(Alllevels_Dog_SleepState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_SleepState_run_Frame, selectionRoll), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_StandIdleState_enter_fc = { Alllevels_Dog_StandIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_StandIdleState_run_fc = { Alllevels_Dog_StandIdleState_run, sizeof(Alllevels_Dog_StandIdleState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_StandIdleState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_AfterBarkSound_fc = { Alllevels_Dog_AfterBarkSound, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToDangerousPerception_fc = { Alllevels_Dog_ReactToDangerousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_InitializeFollowPath_fc = { Alllevels_Dog_InitializeFollowPath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToInterestingPerception_fc = { Alllevels_Dog_ReactToInterestingPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_EnterNearDeathState_fc = { Alllevels_Dog_EnterNearDeathState, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_EnterIdle_fc = { Alllevels_Dog_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToStrangePerception_fc = { Alllevels_Dog_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToSuspiciousPerception_fc = { Alllevels_Dog_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReactToThreateningPerception_fc = { Alllevels_Dog_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_RelieveSelf_fc = { Alllevels_Dog_RelieveSelf, sizeof(Alllevels_Dog_RelieveSelf_Frame), SC_LOCALS_SIZE(Alllevels_Dog_RelieveSelf_Frame, result), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_root_run_fc = { Alllevels_Dog_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_InitializeNeedTimers_fc = { Alllevels_Dog_InitializeNeedTimers, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ChooseDefaultStates_fc = { Alllevels_Dog_ChooseDefaultStates, sizeof(Alllevels_Dog_ChooseDefaultStates_Frame), SC_LOCALS_SIZE(Alllevels_Dog_ChooseDefaultStates_Frame, follower), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_SetSoundReactionLevels_fc = { Alllevels_Dog_SetSoundReactionLevels, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_InitializeDefaultStates_fc = { Alllevels_Dog_InitializeDefaultStates, sizeof(Alllevels_Dog_InitializeDefaultStates_Frame), SC_LOCALS_SIZE(Alllevels_Dog_InitializeDefaultStates_Frame, follower), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_PlayDefecateAnimation_fc = { Alllevels_Dog_PlayDefecateAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_PlaySitAnimation_fc = { Alllevels_Dog_PlaySitAnimation, sizeof(Alllevels_Dog_PlaySitAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Dog_PlaySitAnimation_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_PlayStandAnimation_fc = { Alllevels_Dog_PlayStandAnimation, sizeof(Alllevels_Dog_PlayStandAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Dog_PlayStandAnimation_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_state18_run_fc = { Alllevels_Dog_state18_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReturnToSleepState_enter_fc = { Alllevels_Dog_ReturnToSleepState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_ReturnToSleepState_run_fc = { Alllevels_Dog_ReturnToSleepState_run, sizeof(Alllevels_Dog_ReturnToSleepState_run_Frame), SC_LOCALS_SIZE(Alllevels_Dog_ReturnToSleepState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_StopBloodTrailState_enter_fc = { Alllevels_Dog_StopBloodTrailState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Dog_StopBloodTrailState_run_fc = { Alllevels_Dog_StopBloodTrailState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER SuspendState_run_fc = { SuspendState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Alllevels_Dog_root = { &Alllevels_Dog_root_run_fc, &Alllevels_Dog_root_enter_fc, 0, 0, Alllevels_Dog_functions, 1, 3, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Dog_BarkForHelpState = { &Alllevels_Dog_BarkForHelpState_run_fc, &Alllevels_Dog_BarkForHelpState_enter_fc, 0, Alllevels_Dog_BarkForHelpState_messages, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_ChaseAndBiteTargetState, 0 };
const STATECONTROLLER Alllevels_Dog_ChaseAndBiteTargetState = { &Alllevels_Dog_ChaseAndBiteTargetState_run_fc, 0, 0, Alllevels_Dog_ChaseAndBiteTargetState_messages, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
const STATECONTROLLER Alllevels_Dog_GuardAreaState = { &Alllevels_Dog_GuardAreaState_run_fc, &Alllevels_Dog_GuardAreaState_enter_fc, 0, Alllevels_Dog_GuardAreaState_messages, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_state3, 0 };
const STATECONTROLLER Alllevels_Dog_state3 = { &SuspendState_run_fc, 0, 0, 0, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
const STATECONTROLLER Alllevels_Dog_GuardAreaPerceivingState = { &Alllevels_Dog_GuardAreaPerceivingState_run_fc, &Alllevels_Dog_GuardAreaPerceivingState_enter_fc, 0, Alllevels_Dog_GuardAreaPerceivingState_messages, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_state3, 0 };
const STATECONTROLLER Alllevels_Dog_DieState = { &Alllevels_Dog_DieState_run_fc, &Alllevels_Dog_DieState_enter_fc, 0, Alllevels_Dog_DieState_messages, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
const STATECONTROLLER Alllevels_Dog_EatItemState = { &Alllevels_Dog_EatItemState_run_fc, 0, &Alllevels_Dog_EatItemState_destroy_fc, 0, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
const STATECONTROLLER Alllevels_Dog_InspectItemState = { &Alllevels_Dog_InspectItemState_run_fc, 0, 0, Alllevels_Dog_InspectItemState_messages, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_ReactToSoundState, 0 };
const STATECONTROLLER Alllevels_Dog_InvestigateDeadBodyState = { &Alllevels_Dog_InvestigateDeadBodyState_run_fc, &Alllevels_Dog_InvestigateDeadBodyState_enter_fc, 0, Alllevels_Dog_InvestigateDeadBodyState_messages, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_ReactToSoundState, 0 };
const STATECONTROLLER Alllevels_Dog_ReactToSoundState = { &Alllevels_Dog_ReactToSoundState_run_fc, &Alllevels_Dog_ReactToSoundState_enter_fc, 0, Alllevels_Dog_InspectItemState_messages, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
const STATECONTROLLER Alllevels_Dog_WalkToFoodAndEatState = { &Alllevels_Dog_WalkToFoodAndEatState_run_fc, 0, 0, 0, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_NeedsState, 0 };
const STATECONTROLLER Alllevels_Dog_LieIdleState = { &Alllevels_Dog_LieIdleState_run_fc, &Alllevels_Dog_LieIdleState_enter_fc, 0, 0, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_NeedsState, 0 };
const STATECONTROLLER Alllevels_Dog_RelieveSelfState = { &Alllevels_Dog_RelieveSelfState_run_fc, 0, 0, 0, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_NeedsState, 0 };
const STATECONTROLLER Alllevels_Dog_NeedsState = { &Alllevels_Dog_NeedsState_run_fc, 0, &Alllevels_Dog_NeedsState_destroy_fc, 0, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
const STATECONTROLLER Alllevels_Dog_SitIdleState = { &Alllevels_Dog_SitIdleState_run_fc, &Alllevels_Dog_SitIdleState_enter_fc, 0, 0, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_NeedsState, 0 };
const STATECONTROLLER Alllevels_Dog_SleepState = { &Alllevels_Dog_SleepState_run_fc, &Alllevels_Dog_SleepState_enter_fc, 0, 0, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_NeedsState, 0 };
const STATECONTROLLER Alllevels_Dog_StandIdleState = { &Alllevels_Dog_StandIdleState_run_fc, &Alllevels_Dog_StandIdleState_enter_fc, 0, 0, Alllevels_Dog_functions, 3, 3, &Alllevels_Dog_NeedsState, 0 };
const STATECONTROLLER Alllevels_Dog_state18 = { &Alllevels_Dog_state18_run_fc, 0, 0, 0, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
const STATECONTROLLER Alllevels_Dog_ReturnToSleepState = { &Alllevels_Dog_ReturnToSleepState_run_fc, &Alllevels_Dog_ReturnToSleepState_enter_fc, 0, Alllevels_Dog_ReturnToSleepState_messages, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
const STATECONTROLLER Alllevels_Dog_StopBloodTrailState = { &Alllevels_Dog_StopBloodTrailState_run_fc, &Alllevels_Dog_StopBloodTrailState_enter_fc, 0, 0, Alllevels_Dog_functions, 2, 3, &Alllevels_Dog_root, 0 };
static const SCRIPTIMPORT Alllevels_Dog_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Dog_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Dog = {
    "Alllevels_Dog",
    sizeof(Alllevels_Dog_Variables),
    sizeof(Alllevels_Dog_StateVariables),
    &Alllevels_Dog_root,
    &__ob_script_Alllevels_Basefunc,
    Alllevels_Dog_virtual_states,
    Alllevels_Dog_ProcessMessage,
    Alllevels_Dog_Initialize,
    Alllevels_Dog_statics,
    Alllevels_Dog_Imports,
    Alllevels_Dog_StaticImports,
    Alllevels_Dog_UnpackResources,
    Alllevels_Dog_UnpackStaticResources,
    Alllevels_Dog_properties
};



f32 Alllevels_Dog_BarkForHelpState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_BarkForHelpState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->playSound = 1;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Dog_BarkForHelpState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Dog_BarkForHelpState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->stateFlags &= 0xFE;
}

void Alllevels_Dog_BarkForHelpState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_helprequestaccepted:
        Alllevels_Dog_BarkForHelpState_on_helprequestaccepted(pSS, msg, pData);
        return;
    }
    Alllevels_Dog_ChaseAndBiteTargetState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Dog_BarkForHelpState_run(ScriptState *pSS) {
    typedef struct { u8 flags; } DogState;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        volatile s32 barkingMode;
        volatile eAudioEvent sound;
    } BarkArguments;
    enum { ChangeStateSlot = 3,
        BarkSlot = 76,
        PlaySound = 1 << 0,
        BarkOnce = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_BarkForHelpState_run_Frame *frame = (Alllevels_Dog_BarkForHelpState_run_Frame *)pFrame;
    const DogState *state = pSS->m_pStateVariables;
    const FUNCTIONCONTROLLER *const volatile *functions;
    u16 frameSize;
    u16 required;
    BarkArguments *arguments;
    LocalVarEntry *child;
    const FUNCTIONCONTROLLER *bark;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        functions = pSS->m_pFunctionsVirtualTable;
        required = functions[BarkSlot]->m_lInputSize;
        frameSize = functions[ChangeStateSlot]->m_lInputSize;
        if (frameSize < required) {
            frameSize = required;
        }
        if (frameSize != 0) {
            child = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->deadline = ScriptImports.Engine__Gettime() + 10.0f;
    case 2:
    case 3:
    case 5:
        if (frame->deadline <= ScriptImports.Engine__Gettime()) {
            goto change_state;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        arguments = (BarkArguments *)pFrame->m_pNextVariables;
        arguments->flags = (((Alllevels_Dog_PlayBarkSound_Frame *)arguments)->frameFlags & ~PlaySound) | (state->flags & PlaySound);
        arguments = (BarkArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Dog_PlayBarkSound_Frame *)arguments)->sound = eAudioEvent_HELPREQUEST;
        bark = SC_VIRTUAL_FUNCTION(pSS, BarkSlot);
        ((volatile Alllevels_Dog_PlayBarkSound_Frame *)arguments)->barkingMode = BarkOnce;
        __ob_rt_call(pSS, pFrame, 5, bark);
        return SC_CONTINUE;
    case 6:
change_state:
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot));
        return SC_CONTINUE;
    case 7:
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

void Alllevels_Dog_ChaseAndBiteTargetState_on_pathcloseddoor(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Dog_BarkForHelpState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Dog_ChaseAndBiteTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_pathcloseddoor:
        Alllevels_Dog_ChaseAndBiteTargetState_on_pathcloseddoor(pSS, msg, pData);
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

f32 Alllevels_Dog_ChaseAndBiteTargetState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 turnRes;
        f32 dist;
        f32 stepDist;
        v3 delta;
        v3 selfPos;
        v3 targetPos;
    } DogBiteFrame;
    typedef char check_dog_s1_frame[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(DogBiteFrame, dist) == 0x18 &&
                                            SC_MEMBER_OFFSET(DogBiteFrame, delta) == 0x20 &&
                                            SC_MEMBER_OFFSET(DogBiteFrame, targetPos) == 0x38))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 angle;
        f32 minDist;
        REF target;
        sptr mode;
    } TurnTargetArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag : 1;
        u8 : 7;
    } BarkFlagView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        s32 mode;
        eAudioEvent sound;
    } BarkArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Basefunc_FollowObjectRunning_Frame),
        SlotBark = 76 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile LocalVarEntry *vpFrame = pFrame;
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    DogBiteFrame *frame = (DogBiteFrame *)pFrame;
    volatile Alllevels_Dog_ChaseAndBiteTargetState_run_Frame *vframe = (volatile Alllevels_Dog_ChaseAndBiteTargetState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotBark)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            vpFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile TurnTargetArgs *args = (volatile TurnTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->target;
        args->minDist = -100.0f;
        args->mode = 0;
        args->angle = 20.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    }
    case 2: {
        u32 mode = variables->pathStatus;
        frame->turnRes = ((Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->result;
        if (mode != 1) {
            ScriptImports.Zgeom__Getposition(&frame->selfPos, pSS->m_rThis);
            ScriptImports.Scene__Getobjectposition(&frame->targetPos, variables->target);
            ScriptImports.Math__Vsub(&frame->delta, &frame->targetPos, &frame->selfPos);
            frame->delta.y = 0.0f;
            frame->dist = ScriptImports.Math__Vlen(&frame->delta);
            ScriptImports.Math__Vscalar(&frame->delta, &frame->delta, 1.0f / vframe->dist);
            frame->stepDist = vframe->dist - 80.0f;
            ScriptImports.Math__Vaddscalar(&frame->targetPos, &frame->selfPos, &frame->delta, vframe->stepDist);
            if (ScriptImports.Pathfinder__Isvectinside(&frame->targetPos)) {
                ScriptImports.Zhm3Actor__Bite(pSS->m_rThis, variables->biteAnim, &frame->targetPos, &frame->delta, 10.0f, 5.0f);
                goto wait_sec;
            }
            ((BarkFlagView *)pFrame->m_pNextVariables)->flag = 1;
            {
                volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                const FUNCTIONCONTROLLER *bark;
                args->sound = eAudioEvent_HELPREQUEST;
                bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                args->mode = 1;
                __ob_rt_call(pSS, pFrame, 3, bark);
                return SC_CONTINUE;
            }
        }
        ((BarkFlagView *)pFrame->m_pNextVariables)->flag = 1;
        {
            volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
            const FUNCTIONCONTROLLER *bark;
            args->sound = eAudioEvent_HELPREQUEST;
            bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
            args->mode = mode;
            __ob_rt_call(pSS, pFrame, 4, bark);
            return SC_CONTINUE;
        }
    }
    case 3:
        goto wait_sec;
    case 4:
wait_sec:
        pFrame->m_lFunctionIndex = 5;
        return 1.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 5:
    default:
        vpFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    }
}

typedef union {
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Dog_MakeActorVisible_Children;

f32 Alllevels_Dog_MakeActorVisible(ScriptState *pSS) {
    volatile Alllevels_Perceptionconverter_SetFightTarget_Frame *next;
    LocalVarEntry *pFrame;
    volatile Alllevels_Dog_MakeActorVisible_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile Alllevels_Dog_MakeActorVisible_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Dog_MakeActorVisible_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Dog_MakeActorVisible_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        typedef struct {
            LocalVarEntry header;
            volatile REF actor;
            volatile REF suit;
        } VisibilityFrame;
        VisibilityFrame *visibility = (VisibilityFrame *)pFrame;
        visibility->suit = 0;
        REF currentHitman = Alllevels_Perceptionconverter_savedHitman;
        REF actor = visibility->actor;
        if (actor == currentHitman) {
            visibility->suit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        } else {
            ScriptImports.Zhm3Actor__Makeactorvisible(pSS->m_rThis, visibility->actor);
        }
    }
        next = (volatile Alllevels_Perceptionconverter_SetFightTarget_Frame *)pFrame->m_pNextVariables;
        next->target = frame->actor;
        next->dress = frame->suit;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetFightTarget_fc);
        return SC_CONTINUE;
    case 2:
        if (frame->actor != Alllevels_Perceptionconverter_savedHitman) {
            {
                volatile Alllevels_Perceptionconverter_StorePerception_Frame *args = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
                args->type = ePerceptionType_SourceNotVisible;
                args->level = eInterestlevel_Threatening;
                args->target = frame->actor;
                args->info = ePerceptionInfo_NONE;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_StorePerception_fc);
            return SC_CONTINUE;
        }
        {
            volatile Alllevels_Perceptionconverter_StorePerception_Frame *args = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
            args->type = ePerceptionType_HitmanVisible;
            args->level = eInterestlevel_Threatening;
            args->target = frame->actor;
            args->info = ePerceptionInfo_NONE;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_ChaseAndBiteTargetState);
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_PlayBarkSound(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u32 barkingMode;
        eAudioEvent sound;
    } BarkFrame;
    enum { BarkSoundSlot = 75,
        MinimumChildFrameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame),
        PlaySound = 1 << 0,
        PlayOnce = 1 };
    enum { BarkPlain = 0,
        BarkOnce = 1,
        BarkAlternate = 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const volatile BarkFrame *frame = (const volatile BarkFrame *)pFrame;
    const Alllevels_Dog_Variables *vars = pSS->m_pScriptVariables;
    u16 frameSize = MinimumChildFrameSize;
    u16 required;
    LocalVarEntry *child;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        required = SC_VIRTUAL_FUNCTION(pSS, BarkSoundSlot)->m_lInputSize;
        if (frameSize < required) {
            frameSize = required;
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
        if (frame->flags & PlaySound) {
            ScriptImports.Zhm3Actor__Playsound(pSS->m_rThis, frame->sound);
        }
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, BarkSoundSlot));
        return SC_CONTINUE;
    case 2:
        switch (frame->barkingMode) {
        case BarkPlain: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = vars->barkClip;
            args->playbackMode = PlayOnce;
        }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case BarkOnce: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = vars->barkClip;
            args->playbackMode = PlayOnce;
        }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case BarkAlternate: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = vars->alternateBarkClip;
            args->playbackMode = PlayOnce;
        }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_GetClosestPositionInPreferredArea(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_GetClosestPositionInPreferredArea_Frame *frame;
    const volatile Alllevels_Dog_GetClosestPositionInPreferredArea_Frame *vframe;
    Alllevels_Dog_GuardAreaState_Variables *pStateVariables;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Dog_GetClosestPositionInPreferredArea_Frame *)pFrame;
    vframe = (const volatile Alllevels_Dog_GetClosestPositionInPreferredArea_Frame *)pFrame;
    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(u8 *)&frame->closestposdirinbox = ScriptImports.Zgeom__Getclosestposdirinbox(pSS->m_rThis, pScriptVariables->preferredArea, vframe->actor, 100.0f, &pStateVariables->walkPos, &pStateVariables->runPos);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_GuardAreaState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_GuardAreaState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->barkFlag = 0;
        pStateVariables->endTime = (f32)(ScriptImports.Engine__Gettime() + 30.0f);
        ScriptImports.Zgeom__Getposition(&pStateVariables->guardPosition, pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Dog_GuardAreaState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Dog_GuardAreaState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->barkFlag = 0;
}

void Alllevels_Dog_GuardAreaState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_helprequestaccepted:
        Alllevels_Dog_GuardAreaState_on_helprequestaccepted(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToPositionAndFace_Frame Alllevels_Basefunc_RunToPositionAndFace;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Dog_GetClosestPositionInPreferredArea_Frame Alllevels_Dog_GetClosestPositionInPreferredArea;
    Alllevels_Dog_IsActorInsideArea_Frame Alllevels_Dog_IsActorInsideArea;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Dog_GuardAreaState_run_Children;

f32 Alllevels_Dog_GuardAreaState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 selfCheck : 1;
        u8 targetCheck : 1;
        u8 barkCheck : 1;
        u8 doorOpen : 1;
        u8 selfInside : 1;
        u8 targetInside : 1;
        u8 : 2;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        s32 turnRes;
        f32 roll;
        MoveResult walkRes;
        MoveResult runRes;
        v3 targetPos;
    } DogWatchFrame;
    typedef char check_dog_s4_frame[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(DogWatchFrame, turnRes) == 0x18 &&
                                            SC_MEMBER_OFFSET(DogWatchFrame, targetPos) == 0x28))
            ? 1
            : -1];
    typedef struct {
        v3 runPos;
        v3 walkPos;
        union {
            struct {
                u32 barkFlag : 1;
                u32 : 31;
            } bits;
            u8 byte;
        } flags;
        f32 endTime;
        v3 lastPos;
    } DogWatchState;
    typedef char check_dog_s4_state[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(DogWatchState, walkPos) == 0xC &&
                                            SC_MEMBER_OFFSET(DogWatchState, flags) == 0x18 &&
                                            SC_MEMBER_OFFSET(DogWatchState, endTime) == 0x1C &&
                                            SC_MEMBER_OFFSET(DogWatchState, lastPos) == 0x20))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF actor;
    } CheckInsideArgs;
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
        MoveResult result;
        sptr mode;
        v3 pos;
    } MovePosArgs;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        sptr mode;
        v3 pos1;
        v3 pos2;
    } MoveTwoPosArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag : 1;
        u8 : 7;
    } BarkFlagView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        s32 mode;
        eAudioEvent sound;
    } BarkArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Dog_GuardAreaState_run_Children),
        SlotFinish = 3,
        SlotBark = 76 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    DogWatchState *state = (DogWatchState *)pSS->m_pStateVariables;
    DogWatchFrame *frame = (DogWatchFrame *)pFrame;
    volatile DogWatchFrame *vframe = (volatile DogWatchFrame *)pFrame;
    volatile FrameBitFlags *vbits = (volatile FrameBitFlags *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotBark)->m_lInputSize;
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
        if (variables->perception.type == ePerceptionType_CorpseVisible) {
            ScriptImports.Zhm3Actor__Registerdeadbody(pSS->m_rThis, variables->perception.source);
            state->flags.bits.barkFlag = 1;
        }
    case 2:
    case 3:
    case 13:
        if (!(state->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ((volatile CheckInsideArgs *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Dog_IsActorInsideArea_fc);
            return SC_CONTINUE;
        case 5:
            vbits->selfCheck = ((const CheckInsideArgs *)pFrame->m_pNextVariables)->status.result;
            vbits->selfInside = vbits->selfCheck;
            ((volatile CheckInsideArgs *)pFrame->m_pNextVariables)->actor = variables->perception.source;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Dog_IsActorInsideArea_fc);
            return SC_CONTINUE;
        case 6:
            vbits->targetCheck = ((const CheckInsideArgs *)pFrame->m_pNextVariables)->status.result;
            vbits->targetInside = vbits->targetCheck;
            vbits->doorOpen = (ScriptImports.Scene__Getdoorstatus(variables->doorRef) == 4);
            if ((vbits->selfInside == vbits->targetInside) ||
                ((vbits->selfInside != vbits->targetInside) && vbits->doorOpen)) {
                ScriptImports.Scene__Getobjectposition(&frame->targetPos, variables->perception.source);
                if (100.0f < ScriptImports.Math__Vdist(&state->lastPos, &frame->targetPos)) {
                    volatile TurnTargetArgs *args = (volatile TurnTargetArgs *)pFrame->m_pNextVariables;
                    args->target = variables->perception.source;
                    args->minDist = -150.0f;
                    args->mode = 0;
                    args->angle = 20.0f;
                    __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_FollowObjectRunning_fc);
                    return SC_CONTINUE;
                }
after_turn:
                if (ScriptImports.Zhm3Actor__Isitemedible(pSS->m_rThis, variables->perception.source) != 0 &&
                    ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->perception.source) < 60.0f) {
                    ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_EatItemState;
                    __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
            case 8:
do_bark:
                ((BarkFlagView *)pFrame->m_pNextVariables)->flag = state->flags.byte & 1;
                {
                    const FUNCTIONCONTROLLER *bark;
                    volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                    args->sound = eAudioEvent_HELPREQUEST;
                    bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                    args->mode = 0;
                    __ob_rt_call(pSS, pFrame, 13, bark);
                    return SC_CONTINUE;
                }
            } else {
                ((volatile CheckInsideArgs *)pFrame->m_pNextVariables)->actor = variables->perception.source;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Dog_GetClosestPositionInPreferredArea_fc);
                return SC_CONTINUE;
            }
        case 7:
            frame->turnRes = ((const TurnTargetArgs *)pFrame->m_pNextVariables)->result;
            ScriptImports.Zgeom__Getposition(&state->lastPos, pSS->m_rThis);
            goto after_turn;
        case 9:
            vbits->barkCheck = ((const CheckInsideArgs *)pFrame->m_pNextVariables)->status.result;
            if (100.0f < ScriptImports.Math__Vdist(&state->lastPos, &state->walkPos)) {
                frame->roll = ScriptImports.Engine__Random();
                if (vframe->roll < 0.75f) {
                    volatile MovePosArgs *args = (volatile MovePosArgs *)pFrame->m_pNextVariables;
                    args->pos = state->walkPos;
                    args->mode = 0;
                    __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
                    return SC_CONTINUE;
                }
                {
                    volatile MoveTwoPosArgs *args = (volatile MoveTwoPosArgs *)pFrame->m_pNextVariables;
                    args->pos2 = state->walkPos;
                    args->pos1 = state->runPos;
                    args->mode = 0;
                    __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_RunToPositionAndFace_fc);
                    return SC_CONTINUE;
                }
            }
            goto do_bark;
        case 10:
            frame->walkRes = ((const MovePosArgs *)pFrame->m_pNextVariables)->result;
        case 12:
            ScriptImports.Zgeom__Getposition(&state->lastPos, pSS->m_rThis);
            goto do_bark;
        case 11:
            frame->runRes = ((const MoveTwoPosArgs *)pFrame->m_pNextVariables)->result;
            ((volatile BarkFlagView *)pFrame->m_pNextVariables)->flag = state->flags.byte & 1;
            {
                const FUNCTIONCONTROLLER *bark;
                volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                args->sound = eAudioEvent_HELPREQUEST;
                bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                args->mode = 2;
                __ob_rt_call(pSS, pFrame, 12, bark);
                return SC_CONTINUE;
            }
        }
    case 14:
        __ob_rt_call(pSS, pFrame, 15, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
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

f32 Alllevels_Dog_GuardAreaPerceivingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 deadline;
    Alllevels_Dog_GuardAreaPerceivingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        deadline = ScriptImports.Engine__Gettime() + 30.0f;
        pStateVariables->playBarkSound = 1;
        pStateVariables->endTime = deadline;
        ScriptImports.Zgeom__Getposition(&pStateVariables->guardPosition, pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Dog_GuardAreaPerceivingState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Dog_GuardAreaPerceivingState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->playBarkSound = 0;
}

void Alllevels_Dog_GuardAreaPerceivingState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 ignoredSound;
        ScriptPerception perception;
    } PerceptionFrame;
    const ScriptPerception *perception = pData;
    PerceptionFrame *frame = SF.Alloc(sizeof(*frame));
    volatile u8 ignoredSound;
    volatile u8 insideTerritory;

    if (frame == NULL) {
        ZDebugBreak();
    }
    ((Alllevels_Perceptionconverter_IsSoundPerception_Frame *)frame)->perception = *perception;
    __ob_rt_call(pSS, &frame->header, 19, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
    ignoredSound = ((Alllevels_Dog_IsActorInsideArea_Frame *)frame)->isInside;
    if (ignoredSound == 0) {
        ((Alllevels_Dog_IsActorInsideArea_Frame *)frame)->actor = perception->source;
        __ob_rt_call(pSS, &frame->header, 20, &Alllevels_Dog_IsActorInsideArea_fc);
        insideTerritory = *(const u8 *)&((Alllevels_Dog_MakeActorVisible_Frame *)frame)->actor;
        if (perception->type == ePerceptionType_Damage && insideTerritory) {
            ((Alllevels_Dog_MakeActorVisible_Frame *)frame)->actor = perception->source;
            __ob_rt_call(pSS, &frame->header, 21, &Alllevels_Dog_MakeActorVisible_fc);
        } else {
            sc_forward_message(pSS, msg, pData);
        }
    }
    SF.Free(frame);
}

void Alllevels_Dog_GuardAreaPerceivingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_helprequestaccepted:
        Alllevels_Dog_GuardAreaPerceivingState_on_helprequestaccepted(pSS, msg, pData);
        return;
    case MSG_perception:
        Alllevels_Dog_GuardAreaPerceivingState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToPositionAndFace_Frame Alllevels_Basefunc_RunToPositionAndFace;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Dog_GetClosestPositionInPreferredArea_Frame Alllevels_Dog_GetClosestPositionInPreferredArea;
    Alllevels_Dog_IsActorInsideArea_Frame Alllevels_Dog_IsActorInsideArea;
    Alllevels_Dog_MakeActorVisible_Frame Alllevels_Dog_MakeActorVisible;
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
} Alllevels_Dog_GuardAreaPerceivingState_run_Children;

f32 Alllevels_Dog_GuardAreaPerceivingState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 barkCheck : 1;
        u8 selfCheck : 1;
        u8 targetCheck : 1;
        u8 percCheck : 1;
        u8 doorOpen : 1;
        u8 selfInside : 1;
        u8 targetInside : 1;
        u8 : 1;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        s32 turnRes;
        f32 roll;
        MoveResult walkRes;
        MoveResult runRes;
        v3 targetPos;
    } DogAlertFrame;
    typedef char check_dog_s5_frame[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(DogAlertFrame, turnRes) == 0x18 &&
                                            SC_MEMBER_OFFSET(DogAlertFrame, targetPos) == 0x28))
            ? 1
            : -1];
    typedef struct {
        v3 runPos;
        v3 walkPos;
        union {
            struct {
                u32 barkFlag : 1;
                u32 : 31;
            } bits;
            u8 byte;
        } flags;
        f32 endTime;
        v3 lastPos;
    } DogAlertState;
    typedef char check_dog_s5_state[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(DogAlertState, walkPos) == 0xC &&
                                            SC_MEMBER_OFFSET(DogAlertState, flags) == 0x18 &&
                                            SC_MEMBER_OFFSET(DogAlertState, endTime) == 0x1C &&
                                            SC_MEMBER_OFFSET(DogAlertState, lastPos) == 0x20))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF actor;
    } CheckInsideArgs;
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
        REF source;
    } AlertSourceArgs;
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
        MoveResult result;
        sptr mode;
        v3 pos;
    } MovePosArgs;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        sptr mode;
        v3 pos1;
        v3 pos2;
    } MoveTwoPosArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag : 1;
        u8 : 7;
    } BarkFlagView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        s32 mode;
        eAudioEvent sound;
    } BarkArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Dog_GuardAreaPerceivingState_run_Children),
        SlotFinish = 3,
        SlotBark = 76 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    DogAlertState *state = (DogAlertState *)pSS->m_pStateVariables;
    DogAlertFrame *frame = (DogAlertFrame *)pFrame;
    volatile DogAlertFrame *vframe = (volatile DogAlertFrame *)pFrame;
    volatile FrameBitFlags *vbits = (volatile FrameBitFlags *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotBark)->m_lInputSize;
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
    case 2:
    case 3:
loop_top:
loop9:
loop10:
loop16:
        if (!(state->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ((volatile CheckInsideArgs *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Dog_IsActorInsideArea_fc);
            return SC_CONTINUE;
        case 5:
            vbits->selfCheck = ((const CheckInsideArgs *)pFrame->m_pNextVariables)->status.result;
            vbits->selfInside = vbits->selfCheck;
            ((volatile CheckInsideArgs *)pFrame->m_pNextVariables)->actor = variables->perception.source;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Dog_IsActorInsideArea_fc);
            return SC_CONTINUE;
        case 6:
            vbits->targetCheck = ((const CheckInsideArgs *)pFrame->m_pNextVariables)->status.result;
            vbits->targetInside = vbits->targetCheck;
            vbits->doorOpen = (ScriptImports.Scene__Getdoorstatus(variables->doorRef) == 4);
            if ((vbits->selfInside == vbits->targetInside) ||
                ((vbits->selfInside != vbits->targetInside) && vbits->doorOpen)) {
                ((CheckPercArgs *)pFrame->m_pNextVariables)->perception = variables->perception;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
                return SC_CONTINUE;
            } else {
                ((volatile CheckInsideArgs *)pFrame->m_pNextVariables)->actor = variables->perception.source;
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Dog_GetClosestPositionInPreferredArea_fc);
                return SC_CONTINUE;
            }
        case 7:
            vbits->percCheck = ((const CheckPercArgs *)pFrame->m_pNextVariables)->status.result;
            if (vbits->percCheck) {
                ScriptImports.Scene__Getobjectposition(&frame->targetPos, variables->perception.source);
                if (100.0f < ScriptImports.Math__Vdist(&state->lastPos, &frame->targetPos)) {
                    volatile TurnTargetArgs *args = (volatile TurnTargetArgs *)pFrame->m_pNextVariables;
                    args->target = variables->perception.source;
                    args->minDist = -150.0f;
                    args->mode = 0;
                    args->angle = 20.0f;
                    __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_FollowObjectRunning_fc);
                    return SC_CONTINUE;
                }
                goto loop_top;
            } else {
                ((volatile AlertSourceArgs *)pFrame->m_pNextVariables)->source = variables->perception.source;
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Dog_MakeActorVisible_fc);
                return SC_CONTINUE;
            }
        case 8:
            frame->turnRes = ((const TurnTargetArgs *)pFrame->m_pNextVariables)->result;
            ScriptImports.Zgeom__Getposition(&state->lastPos, pSS->m_rThis);
            ((BarkFlagView *)pFrame->m_pNextVariables)->flag = state->flags.byte & 1;
            {
                const FUNCTIONCONTROLLER *bark;
                volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                args->sound = eAudioEvent_HELPREQUEST;
                bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                args->mode = 1;
                __ob_rt_call(pSS, pFrame, 9, bark);
                return SC_CONTINUE;
            }
        case 11:
            vbits->barkCheck = ((const CheckInsideArgs *)pFrame->m_pNextVariables)->status.result;
            if (100.0f < ScriptImports.Math__Vdist(&state->lastPos, &state->walkPos)) {
                frame->roll = ScriptImports.Engine__Random();
                if (vframe->roll < 0.75f) {
                    volatile MovePosArgs *args = (volatile MovePosArgs *)pFrame->m_pNextVariables;
                    args->pos = state->walkPos;
                    args->mode = 0;
                    __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
                    return SC_CONTINUE;
                }
                {
                    volatile MoveTwoPosArgs *args = (volatile MoveTwoPosArgs *)pFrame->m_pNextVariables;
                    args->pos2 = state->walkPos;
                    args->pos1 = state->runPos;
                    args->mode = 0;
                    __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_RunToPositionAndFace_fc);
                    return SC_CONTINUE;
                }
            }
            ((volatile BarkFlagView *)pFrame->m_pNextVariables)->flag = state->flags.byte & 1;
            {
                const FUNCTIONCONTROLLER *bark;
                volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                args->sound = eAudioEvent_HELPREQUEST;
                bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                args->mode = 1;
                __ob_rt_call(pSS, pFrame, 16, bark);
                return SC_CONTINUE;
            }
        case 12:
            frame->walkRes = ((const MovePosArgs *)pFrame->m_pNextVariables)->result;
            ((volatile BarkFlagView *)pFrame->m_pNextVariables)->flag = state->flags.byte & 1;
            {
                const FUNCTIONCONTROLLER *bark;
                volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                args->sound = eAudioEvent_HELPREQUEST;
                bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                args->mode = 1;
                __ob_rt_call(pSS, pFrame, 13, bark);
                return SC_CONTINUE;
            }
        case 9:
            goto loop9;
        case 10:
            goto loop10;
        case 16:
            goto loop16;
        case 13:
        case 15:
            ScriptImports.Zgeom__Getposition(&state->lastPos, pSS->m_rThis);
            goto loop_top;
        case 14:
            frame->runRes = ((const MoveTwoPosArgs *)pFrame->m_pNextVariables)->result;
            ((volatile BarkFlagView *)pFrame->m_pNextVariables)->flag = state->flags.byte & 1;
            {
                const FUNCTIONCONTROLLER *bark;
                volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                args->sound = eAudioEvent_HELPREQUEST;
                bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                args->mode = 2;
                __ob_rt_call(pSS, pFrame, 15, bark);
                return SC_CONTINUE;
            }
        }
    case 17:
        __ob_rt_call(pSS, pFrame, 18, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
    case 18:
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

f32 Alllevels_Dog_ChooseStateForNeed(ScriptState *pSS) {
    enum { HasPathFollower = 1 << 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile Alllevels_Dog_ChooseStateForNeed_Frame *frame = (volatile Alllevels_Dog_ChooseStateForNeed_Frame *)pFrame;
    Alllevels_Dog_Variables *vars = pSS->m_pScriptVariables;
    LocalVarEntry *child;
    const STATECONTROLLER *idleState;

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
        frame->maxneed = ScriptImports.Zhm3Actor__Getmaxneed(pSS->m_rThis, 80.0f);
        if (frame->maxneed != eNeed_NONE) {
            ScriptImports.Zhm3Actor__Setneed(pSS->m_rThis, frame->maxneed, 0.0f);
            switch (frame->maxneed) {
            case eNeed_FOOD:
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_WalkToFoodAndEatState;
                __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                return SC_CONTINUE;
            case eNeed_DRINK:
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_WalkToFoodAndEatState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            case eNeed_TOILET:
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_RelieveSelfState;
                __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                return SC_CONTINUE;
            case eNeed_INTEREST:
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_SleepState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            break;
        }
        if (vars->dogFlags & HasPathFollower) {
            frame->now = ScriptImports.Engine__Gettime();
            if (frame->now > vars->nextPathWalk) {
                vars->nextPathWalk = frame->now + 60.0f + ScriptImports.Engine__Random() * 30.0f;
                frame->roll = ScriptImports.Engine__Random();
                if (frame->roll < 0.5f) {
                    __ob_rt_call(pSS, pFrame, 6, &Alllevels_Dog_PlayStandAnimation_fc);
                    return SC_CONTINUE;
                }
                vars->idleState = &Alllevels_Dog_NeedsState;
            }
        } else {
            vars->idleState = &Alllevels_Dog_NeedsState;
        }
change_idle_state:
        frame->currentState = pSS->m_pStateController;
        idleState = vars->idleState;
        if (idleState != frame->currentState && idleState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 6:
        vars->idleState = &Alllevels_Basefunc_FollowPathState;
        goto change_idle_state;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_DieState_enter(ScriptState *pSS) {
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

void Alllevels_Dog_DieState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Dog_DieState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Dog_DieState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Dog_DieState_on_lnkanimend(pSS, msg, pData);
        return;
    }
    Alllevels_Dog_DieState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Dog_DieState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame);
    u16 inputSize;
    Alllevels_Dog_Variables *pScriptVariables;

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
    LocalVarEntry header;
    Alllevels_Dog_ChooseDefaultStates_Frame Alllevels_Dog_ChooseDefaultStates;
    Alllevels_Dog_InitializeDefaultStates_Frame Alllevels_Dog_InitializeDefaultStates;
    Alllevels_Dog_IsActorInsideArea_Frame Alllevels_Dog_IsActorInsideArea;
} Alllevels_Dog_root_enter_Children;

f32 Alllevels_Dog_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_root_enter_Frame *frame;
    volatile Alllevels_Dog_root_enter_Frame *vframe;
    LocalVarEntry *child;
    s16 anim;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Dog_root_enter_Frame *)pFrame;
    vframe = (volatile Alllevels_Dog_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Dog_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Dog_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->biteAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Attack");
        pScriptVariables->biteAnim2 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Bite");
        pScriptVariables->dieAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Die");
        pScriptVariables->barkClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Bark_01");
        pScriptVariables->alternateBarkClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Bark_02");
        pScriptVariables->barkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/UB_Bark");
        pScriptVariables->howlAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Howl");
        pScriptVariables->eatAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Eat");
        pScriptVariables->lieAmbientAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Lie_Ambient");
        pScriptVariables->lieDoNothingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Lie_DoNothing");
        pScriptVariables->lieToSleep = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Lie_To_Sleep");
        pScriptVariables->runAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Run");
        pScriptVariables->shitAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Shit");
        pScriptVariables->waitClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Piss");
        pScriptVariables->sitAmbientAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Sit_Ambient");
        pScriptVariables->sitDoNothingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Sit_DoNothing");
        pScriptVariables->sitToLieClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Sit_To_Lie");
        pScriptVariables->lieToSitAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Lie_To_Sit");
        pScriptVariables->sitToStandAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Sit_To_Stand");
        pScriptVariables->sleep = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Sleep");
        pScriptVariables->standAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand");
        pScriptVariables->standDoNothingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand_DoNothing");
        pScriptVariables->standToSitAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand_To_Sit");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk");
        pScriptVariables->nextPathWalk = 0.0f;
        pScriptVariables->hasPathFollower = 0;
        pScriptVariables->areaObject = pScriptVariables->preferredArea;
        pScriptVariables->pissClip = anim;
        pScriptVariables->damageAnimation = pScriptVariables->standDoNothingAnim;
        pScriptVariables->lieStage = 0;
        Alllevels_Perceptionconverter_savedDifficultySettings.fcheckfootstepsbehindrange *= 1.5f;
        ScriptImports.Zhm3Actor__Setactorspecies(pSS->m_rThis, 1);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Dog_SetSoundReactionLevels_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Dog_InitializeNeedTimers_fc);
        return SC_CONTINUE;
    case 4:
        pScriptVariables->lookAtEnabled = 0;
        ScriptImports.Zhm3Actor__Disableragdollanddieanim(pSS->m_rThis);
        if (pScriptVariables->preferredArea != 0) {
            ((Alllevels_Dog_IsActorInsideArea_Frame *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Dog_IsActorInsideArea_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Dog_InitializeDefaultStates_fc);
        return SC_CONTINUE;
    case 5:
        vframe->isInsideArea = (frame->isInsideArea & 0xFE) | (*(volatile u8 *)&((Alllevels_Dog_IsActorInsideArea_Frame *)pFrame->m_pNextVariables)->isInside & 1);
        if (vframe->isInsideArea & 1) {
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Dog_ChooseDefaultStates_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Dog_InitializeDefaultStates_fc);
        return SC_CONTINUE;
    case 6:
    case 7:
    case 8:
        *(eMoveSet *)&pScriptVariables->moveSet = eMoveSet_DOG;
        ScriptImports.Zactor__Setmoveset(pSS->m_rThis, eMoveSet_DOG, 1);
        ScriptImports.Zactor__Setcanopendoors(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_EatItemState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_BeginInfectionCountdown_Frame Alllevels_Basefunc_BeginInfectionCountdown;
} Alllevels_Dog_EatItemState_run_Children;

f32 Alllevels_Dog_EatItemState_run(ScriptState *pSS) {
    typedef struct {
        u8 pad0[SC_MEMBER_OFFSET(Alllevels_Dog_Variables, perception.source)];
        REF targetItem;
        u8 pad68[SC_MEMBER_OFFSET(Alllevels_Dog_Variables, status) + 3 - SC_MEMBER_OFFSET(Alllevels_Dog_Variables, perception.level)];
        s8 infectionType;
        u8 padF0[SC_MEMBER_OFFSET(Alllevels_Dog_Variables, eatAnim) - SC_MEMBER_OFFSET(Alllevels_Dog_Variables, secondsUntilDizzy)];
        u16 eatAnim;
    } DogEatVars;
    typedef char check_dog_s7_vars[(sizeof(void *) != 4 ||
                                       (SC_MEMBER_OFFSET(DogEatVars, targetItem) == 0x64 &&
                                           SC_MEMBER_OFFSET(DogEatVars, infectionType) == 0xEF &&
                                           SC_MEMBER_OFFSET(DogEatVars, eatAnim) == 0x1A2))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } PlayAnimArgs;
    typedef struct {
        LocalVarEntry header;
        s32 eventId;
    } EventArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 delay;
        f32 unused;
        REF target;
        s32 action;
    } ScheduleEffectArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Dog_EatItemState_run_Children),
        SlotFinishEat = 3 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DogEatVars *variables = (DogEatVars *)pSS->m_pScriptVariables;
    Alllevels_Dog_EatItemState_run_Frame *frame = (Alllevels_Dog_EatItemState_run_Frame *)pFrame;
    volatile Alllevels_Dog_EatItemState_run_Frame *vframe = (volatile Alllevels_Dog_EatItemState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinishEat)->m_lInputSize;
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
        frame->item = variables->targetItem;
        frame->bitesRemaining = 3;
    case 2:
    case 3:
    case 7:
        if (vframe->bitesRemaining > 0) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            vframe->bitesRemaining = ScriptImports.Zhm3Actor__Removeitembite(pSS->m_rThis, vframe->item);
            variables->infectionType = ScriptImports.Zhm3Actor__Getiteminfectiontype(pSS->m_rThis, vframe->item);
            if (variables->infectionType != 0) {
                ((volatile EventArgs *)pFrame->m_pNextVariables)->eventId = 12;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
                return SC_CONTINUE;
            }
        case 6: {
            volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = variables->eatAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        case 5: {
            ScheduleEffectArgs *args = (ScheduleEffectArgs *)pFrame->m_pNextVariables;
            volatile ScheduleEffectArgs *vargs = (volatile ScheduleEffectArgs *)args;
            vargs->target = pSS->m_rThis;
            vargs->action = 11;
            vargs->mode = 1;
            vargs->delay = 15.0f;
            vargs->unused = 0.0f;
            __ob_rt_call_any(pSS, pFrame, 6, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
        }
    case 8:
        __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, SlotFinishEat));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 9:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    }
}

f32 Alllevels_Dog_ClassifyPerceptionLevel(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 0x34];
        u8 disguiseRes : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        s32 flags;
        u32 extraFlags;
        ScriptPerception perception;
        u8 classifyFlags;
        u8 pad49[3];
        f32 maxRange;
        eInterestlevel evalResult;
        eInterestlevel level;
    } DogClassifyFrame;
    typedef char check_dog_f12_frame[(sizeof(void *) != 4 ||
                                         (SC_MEMBER_OFFSET(DogClassifyFrame, perception) == 0x20 &&
                                             SC_MEMBER_OFFSET(DogClassifyFrame, classifyFlags) == 0x48 &&
                                             SC_MEMBER_OFFSET(DogClassifyFrame, level) == 0x54))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF dress;
        REF target;
    } CheckDisguiseArgs;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        s32 flags;
        u32 extraFlags;
        eInterestlevel level;
        ScriptPerception perception;
    } EvalLevelArgs;
    enum { SlotCheckDisguise = 2,
        SlotEvalLevel = 11 };

    u16 frameSize = 0;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    DogClassifyFrame *frame = (DogClassifyFrame *)pFrame;
    volatile DogClassifyFrame *vframe = (volatile DogClassifyFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotCheckDisguise)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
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
        {
            volatile CheckDisguiseArgs *args = (volatile CheckDisguiseArgs *)pFrame->m_pNextVariables;
            args->target = vframe->perception.source;
            args->dress = vframe->perception.dress;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, SlotCheckDisguise));
            return SC_CONTINUE;
        }
    case 2:
        ((volatile FrameBitFlags *)pFrame)->disguiseRes = ((const CheckDisguiseArgs *)pFrame->m_pNextVariables)->status.result;
        if ((vframe->flags & VISIBLE_Attacking) || ((const volatile FrameBitFlags *)pFrame)->disguiseRes ||
            ((vframe->flags & VISIBLE_InUnallowedZone) && !(variables->flags & PERCEPTION_FLAG_CIVILIAN_PERCEPTION))) {
            vframe->level = eInterestlevel_Threatening;
        } else if ((vframe->flags & VISIBLE_DraggingBody) || (vframe->flags & VISIBLE_ChangingClothes) || (vframe->flags & VISIBLE_Running) ||
            ((vframe->flags & VISIBLE_Body) && ((vframe->flags & VISIBLE_NewBody) || (vframe->flags & VISIBLE_BodyMoved) || (vframe->flags & VISIBLE_BodyStripped)))) {
            vframe->level = eInterestlevel_Interesting;
        }
        {
            EvalLevelArgs *args = (EvalLevelArgs *)pFrame->m_pNextVariables;
            args->perception = frame->perception;
            {
                volatile EvalLevelArgs *vargs = (volatile EvalLevelArgs *)args;
                vargs->flags = vframe->flags;
                vargs->extraFlags = vframe->extraFlags;
                vargs->level = vframe->level;
            }
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, SlotEvalLevel));
            return SC_CONTINUE;
        }
    case 3:
        vframe->evalResult = ((const EvalLevelArgs *)pFrame->m_pNextVariables)->result;
        vframe->level = vframe->evalResult;
        frame->result = vframe->level;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_PlayHowl(ScriptState *pSS) {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Dog_PlayHowl_Frame *frame;
    const volatile Alllevels_Dog_PlayHowl_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Dog_PlayHowl_Frame *)pFrame;
    vframe = (const volatile Alllevels_Dog_PlayHowl_Frame *)pFrame;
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
            next->clip = pScriptVariables->howlAnim;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->howlAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Dog_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Dog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Basefunc_Imports(pSS);
    SF.Input(&pScriptVariables->sleepPoint, sizeof(pScriptVariables->sleepPoint));
    SF.Input(&pScriptVariables->food, 4);
    SF.Input(&pScriptVariables->preferredArea, sizeof(pScriptVariables->preferredArea));
    SF.Input(&pScriptVariables->doorRef, sizeof(pScriptVariables->doorRef));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag17C_1 = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->quiet = importedValue;
}

f32 Alllevels_Dog_ReactToSoundState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_ReactToSoundState_Variables *pStateVariables;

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

typedef union {
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Dog_ReactToSound_Children;

f32 Alllevels_Dog_ReactToSound(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        ScriptPerception event;
    } SoundProbeFrame;
    enum { IsAudible = 1,
        ChildFrameSize = sizeof(Alllevels_Dog_ReactToSound_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_ReactToSound_Frame *frame = (Alllevels_Dog_ReactToSound_Frame *)pFrame;
    const volatile Alllevels_Dog_ReactToSound_Frame *observed = frame;
    SoundProbeFrame *probe;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (observed->event.type == ePerceptionType_CorpseVisible) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_InvestigateDeadBodyState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        ((Alllevels_Perceptionconverter_IsSoundPerception_Frame *)pFrame->m_pNextVariables)->perception = frame->event;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    case 3:
        probe = (SoundProbeFrame *)pFrame->m_pNextVariables;
        frame->flags = (observed->flags & ~IsAudible) | (probe->result & IsAudible);
        if (observed->flags & IsAudible & 0xFF) {
            ((ScriptStateChangeArguments *)probe)->target = &Alllevels_Dog_InspectItemState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Dog_InspectItemState_run_Children;

f32 Alllevels_Dog_InspectItemState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        f32 endTime;
        f32 roll;
        MoveResult turnRes;
        MoveResult moveRes;
    } DogInspectItemFrame;
    typedef char check_dog_s9_frame[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(DogInspectItemFrame, endTime) == 0x14 &&
                                            SC_MEMBER_OFFSET(DogInspectItemFrame, moveRes) == 0x20))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        sptr mode;
        v3 pos;
    } TurnPosArgs;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        struct {
            u8 run : 1;
            u8 : 7;
        } flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } PlayAnimArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag : 1;
        u8 : 7;
    } BarkFlagView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        s32 mode;
        eAudioEvent sound;
    } BarkArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Dog_InspectItemState_run_Children),
        SlotFinish = 3,
        SlotBark = 76 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    DogInspectItemFrame *frame = (DogInspectItemFrame *)pFrame;
    volatile DogInspectItemFrame *vframe = (volatile DogInspectItemFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotBark)->m_lInputSize;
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
        frame->endTime = (now + (ScriptImports.Engine__Random() * 30.0f)) + 5.0f;
        {
            volatile TurnPosArgs *args = (volatile TurnPosArgs *)pFrame->m_pNextVariables;
            args->pos = variables->perception.pos;
            args->mode = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
    }
    case 2: {
        volatile ApproachArgs *args = (volatile ApproachArgs *)pFrame->m_pNextVariables;
        vframe->turnRes = args->result;
        args->target = variables->perception.source;
        args->followUp = NULL;
        args->flags.run = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->moveRes = ((const ApproachArgs *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Zhm3Actor__Isitemedible(pSS->m_rThis, variables->perception.source) != 0 &&
            ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->perception.source) < 60.0f) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_EatItemState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
    case 6:
loop4:
loop8:
loop9:
        if (!(vframe->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            frame->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.5f) {
                ((BarkFlagView *)pFrame->m_pNextVariables)->flag = 0;
                {
                    const FUNCTIONCONTROLLER *bark;
                    volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                    args->sound = eAudioEvent_NONE;
                    args->mode = 0;
                    bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                    __ob_rt_call(pSS, pFrame, 8, bark);
                    return SC_CONTINUE;
                }
            } else {
                volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
                args->clip = variables->eatAnim;
                args->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
    case 4:
        goto loop4;
    case 8:
        goto loop8;
    case 9:
        goto loop9;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 11:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    }
}

f32 Alllevels_Dog_InvestigateDeadBodyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 deadline;
    Alllevels_Dog_InvestigateDeadBodyState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->nextBarkTime = ScriptImports.Engine__Gettime();
        deadline = ScriptImports.Engine__Gettime() + 30.0f;
        pStateVariables->barkBit = 1;
        pStateVariables->endTime = deadline;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Dog_InvestigateDeadBodyState_on_helprequestaccepted(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Dog_InvestigateDeadBodyState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->barkBit = 0;
}

void Alllevels_Dog_InvestigateDeadBodyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_helprequestaccepted:
        Alllevels_Dog_InvestigateDeadBodyState_on_helprequestaccepted(pSS, msg, pData);
        return;
    }
    Alllevels_Dog_InspectItemState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Dog_PlayHowl_Frame Alllevels_Dog_PlayHowl;
    Alllevels_Dog_PlayStandAnimation_Frame Alllevels_Dog_PlayStandAnimation;
} Alllevels_Dog_InvestigateDeadBodyState_run_Children;

f32 Alllevels_Dog_InvestigateDeadBodyState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        f32 roll;
        f32 now;
        MoveResult moveRes;
    } DogDeadBodyFrame;
    typedef char check_dog_s10_frame[(sizeof(void *) != 4 ||
                                         (SC_MEMBER_OFFSET(DogDeadBodyFrame, now) == 0x18 &&
                                             SC_MEMBER_OFFSET(DogDeadBodyFrame, moveRes) == 0x1C))
            ? 1
            : -1];
    typedef struct {
        u8 pad0[8];
        u8 barkBit : 1;
        u8 : 7;
        u8 pad9[3];
        f32 nextBarkTime;
        f32 endTime;
    } DogDeadBodyState;
    typedef char check_dog_s10_state[(sizeof(void *) != 4 ||
                                         (SC_MEMBER_OFFSET(DogDeadBodyState, nextBarkTime) == 0xC &&
                                             SC_MEMBER_OFFSET(DogDeadBodyState, endTime) == 0x10))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        struct {
            u8 run : 1;
            u8 : 7;
        } flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag : 1;
        u8 : 7;
    } BarkFlagView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        s32 mode;
        eAudioEvent sound;
    } BarkArgs;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        eAudioEvent sound;
    } HowlArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Dog_InvestigateDeadBodyState_run_Children),
        SlotFinish = 3,
        SlotBark = 76 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    DogDeadBodyState *state = (DogDeadBodyState *)pSS->m_pStateVariables;
    DogDeadBodyFrame *frame = (DogDeadBodyFrame *)pFrame;
    volatile Alllevels_Dog_InvestigateDeadBodyState_run_Frame *vframe = (volatile Alllevels_Dog_InvestigateDeadBodyState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotBark)->m_lInputSize;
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
        volatile ApproachArgs *args = (volatile ApproachArgs *)pFrame->m_pNextVariables;
        args->target = variables->perception.source;
        args->followUp = NULL;
        args->flags.run = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveRes = ((MoveResult)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        ScriptImports.Zhm3Actor__Registerdeadbody(pSS->m_rThis, variables->perception.source);
        frame->now = ScriptImports.Engine__Gettime();
    case 3:
    case 4:
loop_check:
        if (!(vframe->now >= state->endTime)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            if (vframe->now > state->nextBarkTime) {
                state->nextBarkTime = (vframe->now + 4.0f) + (ScriptImports.Engine__Random() * 4.0f);
                frame->roll = ScriptImports.Engine__Random();
                if (vframe->roll < 0.5f) {
                    ((BarkFlagView *)pFrame->m_pNextVariables)->flag = state->barkBit;
                    {
                        volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                        const FUNCTIONCONTROLLER *bark;
                        args->sound = eAudioEvent_HELPREQUEST;
                        bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                        args->mode = 1;
                        __ob_rt_call(pSS, pFrame, 6, bark);
                        return SC_CONTINUE;
                    }
                }
                ((BarkFlagView *)pFrame->m_pNextVariables)->flag = state->barkBit;
                ((volatile HowlArgs *)pFrame->m_pNextVariables)->sound = eAudioEvent_HELPREQUEST;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Dog_PlayHowl_fc);
                return SC_CONTINUE;
            }
            goto call_f74;
        case 6:
            goto call_f74_6;
        case 7:
            goto call_f74_7;
call_f74:
call_f74_6:
call_f74_7:
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Dog_PlayStandAnimation_fc);
            return SC_CONTINUE;
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
    case 8:
        frame->now = ScriptImports.Engine__Gettime();
        goto loop_check;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 10:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    }
}

void Alllevels_Dog_InspectItemState_on_pathcloseddoor(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Dog_InspectItemState_Variables *pStateVariables;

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

void Alllevels_Dog_InspectItemState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    Alllevels_Dog_InspectItemState_Variables *pStateVariables;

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

void Alllevels_Dog_InspectItemState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_pathcloseddoor:
        Alllevels_Dog_InspectItemState_on_pathcloseddoor(pSS, MSG_pathcloseddoor, pData);
        return;
    case MSG_perception:
        Alllevels_Dog_InspectItemState_on_perception(pSS, MSG_perception, pData);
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
    Alllevels_Dog_ReactToSound_Frame Alllevels_Dog_ReactToSound;
} Alllevels_Dog_ReactToSoundState_run_Children;

f32 Alllevels_Dog_ReactToSoundState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptPerception perception;
    } PercArgs;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 angle;
        f32 minDist;
        REF target;
        sptr mode;
    } TurnTargetArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag : 1;
        u8 : 7;
    } BarkFlagView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        s32 mode;
        eAudioEvent sound;
    } BarkArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Dog_ReactToSoundState_run_Children),
        SlotFinish = 3,
        SlotBark = 76 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Dog_ReactToSoundState_Variables *state = pSS->m_pStateVariables;
    Alllevels_Dog_ReactToSoundState_run_Frame *frame = (Alllevels_Dog_ReactToSoundState_run_Frame *)pFrame;
    volatile Alllevels_Dog_ReactToSoundState_run_Frame *vframe = (volatile Alllevels_Dog_ReactToSoundState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinish)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotBark)->m_lInputSize;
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
        frame->endTime = ScriptImports.Engine__Gettime() + 30.0f;
        ((PercArgs *)pFrame->m_pNextVariables)->perception = variables->perception;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Dog_ReactToSound_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 7:
        if (vframe->endTime <= ScriptImports.Engine__Gettime()) {
            goto do_finish;
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (300.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->perception.source) &&
            !(state->flags & 1)) {
            volatile TurnTargetArgs *args = (volatile TurnTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->perception.source;
            args->minDist = -200.0f;
            args->mode = 0;
            args->angle = 20.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        }
        goto do_bark;
    case 6:
        vframe->turnRes = ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->result;
do_bark:
        {
            ((BarkFlagView *)pFrame->m_pNextVariables)->flag = 0;
            {
                const FUNCTIONCONTROLLER *bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                BarkArgs *args = (BarkArgs *)pFrame->m_pNextVariables;
                {
                    volatile BarkArgs *vargs = (volatile BarkArgs *)args;
                    vargs->sound = eAudioEvent_NONE;
                    vargs->mode = 0;
                }
                __ob_rt_call(pSS, pFrame, 7, bark);
                return SC_CONTINUE;
            }
        }
    case 8:
do_finish:
        __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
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

f32 Alllevels_Dog_IsActorInsideArea(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_IsActorInsideArea_Frame *frame;
    const volatile Alllevels_Dog_IsActorInsideArea_Frame *vframe;
    v3 *actorPosition;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Dog_IsActorInsideArea_Frame *)pFrame;
    vframe = (const volatile Alllevels_Dog_IsActorInsideArea_Frame *)pFrame;
    actorPosition = &frame->actorPosition;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposition(actorPosition, vframe->actor);
        *(u8 *)&frame->isInside = ScriptImports.Zgeom__Checkworldpointinside(pScriptVariables->areaObject, actorPosition);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_PlayLieAnimation(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    LocalVarEntry *pFrame;
    Alllevels_Dog_PlayLieAnimation_Frame *frame;
    volatile Alllevels_Dog_PlayLieAnimation_Frame *vframe;
    LocalVarEntry *child;
    s32 lieStage;
    u16 animationClip;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Dog_PlayLieAnimation_Frame *)pFrame;
    vframe = (volatile Alllevels_Dog_PlayLieAnimation_Frame *)pFrame;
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
        if (pScriptVariables->lieStage == 0) {
            next2 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            pScriptVariables->lieStage = 1;
            next2->clip = pScriptVariables->standToSitAnim;
            next2->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        lieStage = pScriptVariables->lieStage;
        if (lieStage == 1) {
            next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            pScriptVariables->lieStage = 2;
            next->clip = pScriptVariables->sitToLieClip;
            next->playbackMode = lieStage;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
        frame->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.5f) {
            animationClip = pScriptVariables->lieAmbientAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        animationClip = pScriptVariables->lieDoNothingAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Dog_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *callFrame;
    s32 preferredArea;
    Alllevels_Dog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Dog_ChooseDefaultStates_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    preferredArea = pScriptVariables->preferredArea;
    if ((preferredArea != 0) && (payload->area == preferredArea)) {
        __ob_rt_call(pSS, callFrame, 5, &Alllevels_Dog_ChooseDefaultStates_fc);
    }
    SF.Free(callFrame);
}

void Alllevels_Dog_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    LocalVarEntry *callFrame;
    s32 preferredArea;
    Alllevels_Dog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Dog_InitializeDefaultStates_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    preferredArea = pScriptVariables->preferredArea;
    if ((preferredArea != 0) && (payload->area == preferredArea)) {
        __ob_rt_call(pSS, callFrame, 6, &Alllevels_Dog_InitializeDefaultStates_fc);
    }
    SF.Free(callFrame);
}

f32 Alllevels_Dog_NeedsState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lieStage = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} Alllevels_Dog_WalkToFoodAndEatState_run_Children;

f32 Alllevels_Dog_WalkToFoodAndEatState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    Alllevels_Dog_WalkToFoodAndEatState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Dog_WalkToFoodAndEatState_run_Children);
    u16 inputSize;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Dog_WalkToFoodAndEatState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ChooseStateForNeed)->m_lInputSize;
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
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->food);
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        Alllevels_Basefunc_WalkToWaypoint_Frame *next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *arguments = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
        frame->result = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)arguments)->clip = pScriptVariables->eatAnim;
        arguments->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_ChooseStateForNeed);
        __ob_rt_call(pSS, pFrame, 4, virtualFunction);
        return SC_CONTINUE;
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

f32 Alllevels_Dog_LieIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 now;
    Alllevels_Dog_LieIdleState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        now = ScriptImports.Engine__Gettime();
        pStateVariables->idleUntil = (f32)(now + (ScriptImports.Engine__Random() * 20.0f) + 5.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Dog_PlayLieAnimation_Frame Alllevels_Dog_PlayLieAnimation;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Dog_LieIdleState_run_Children;

f32 Alllevels_Dog_LieIdleState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 choice;
    } IdleFrame;
    enum { SatisfyNeedSlot = 78,
        MinimumChildFrameSize = sizeof(Alllevels_Dog_LieIdleState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    IdleFrame *frame = (IdleFrame *)pFrame;
    volatile IdleFrame *vframe = (volatile IdleFrame *)pFrame;
    const Alllevels_Dog_LieIdleState_Variables *state = pSS->m_pStateVariables;
    u16 frameSize = MinimumChildFrameSize;
    u16 required;
    LocalVarEntry *child;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        required = SC_VIRTUAL_FUNCTION(pSS, SatisfyNeedSlot)->m_lInputSize;
        if (frameSize < required) {
            frameSize = required;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Dog_PlayLieAnimation_fc);
        return SC_CONTINUE;
    case 2:
        if (!(state->idleUntil < ScriptImports.Engine__Gettime())) {
            goto wait_for_resume;
        }
        if (ScriptImports.Zhm3Actor__Getmaxneed(pSS->m_rThis, 50.0f) != eNeed_NONE) {
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, SatisfyNeedSlot));
            return SC_CONTINUE;
        }
    case 3:
        frame->choice = ScriptImports.Engine__Random();
        if (vframe->choice < 0.8f) {
            if (vframe->choice < 0.4f) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_StandIdleState;
                __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                return SC_CONTINUE;
            } else {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_SitIdleState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        } else {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_SleepState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
        goto wait_for_resume;
    case 5:
        pFrame->m_lFunctionIndex = 1;
        goto check_timeout;
    case 6:
        goto wait_for_resume;
    default:
wait_for_resume:
        pFrame->m_lFunctionIndex = 1;
check_timeout:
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

f32 Alllevels_Dog_RelieveSelfState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    Alllevels_Dog_RelieveSelfState_run_Frame *frame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Dog_RelieveSelf_Frame);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Dog_RelieveSelfState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ChooseStateForNeed)->m_lInputSize;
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
        frame->randomValue = ScriptImports.Engine__Random();
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Dog_RelieveSelf_fc);
        return SC_CONTINUE;
    case 2:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_ChooseStateForNeed);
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

f32 Alllevels_Dog_NeedsState_run(ScriptState *pSS) {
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
    case 2:
    case 3:
    case 5:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_StandIdleState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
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

f32 Alllevels_Dog_SitIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 now;
    f32 now2;
    Alllevels_Dog_SitIdleState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        now = ScriptImports.Engine__Gettime();
        pStateVariables->idleUntil = (f32)(now + (ScriptImports.Engine__Random() * 20.0f) + 5.0f);
        now2 = ScriptImports.Engine__Gettime();
        pStateVariables->barkUntil = (f32)(now2 + (ScriptImports.Engine__Random() * 10.0f));
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Dog_PlaySitAnimation_Frame Alllevels_Dog_PlaySitAnimation;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Dog_SitIdleState_run_Children;

f32 Alllevels_Dog_SitIdleState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 choice;
    } ChoiceFrame;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        s32 barkingMode;
        eAudioEvent sound;
    } BarkArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    enum { BarkSlot = 76,
        SatisfyNeedSlot = 78,
        MinimumChildFrameSize = sizeof(Alllevels_Dog_SitIdleState_run_Children) };
    enum { PlaySound = 1 << 0,
        BarkPlain = 0,
        PlayOnce = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ChoiceFrame *frame = (ChoiceFrame *)pFrame;
    volatile ChoiceFrame *vframe = (volatile ChoiceFrame *)pFrame;
    const Alllevels_Dog_Variables *vars = pSS->m_pScriptVariables;
    Alllevels_Dog_SitIdleState_Variables *state = pSS->m_pStateVariables;
    const FUNCTIONCONTROLLER *const *functions;
    u16 frameSize = MinimumChildFrameSize;
    u16 required;
    LocalVarEntry *child;
    BarkArguments *bark;
    PlaybackArguments *playback;
    const FUNCTIONCONTROLLER *barkFunction;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        functions = pSS->m_pFunctionsVirtualTable;
        required = functions[SatisfyNeedSlot]->m_lInputSize;
        if (frameSize < required) {
            frameSize = required;
        }
        required = functions[BarkSlot]->m_lInputSize;
        if (frameSize < required) {
            frameSize = required;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Dog_PlaySitAnimation_fc);
        return SC_CONTINUE;
    case 2:
        if (ScriptImports.Engine__Gettime() < state->barkUntil && !vars->quiet) {
            bark = (BarkArguments *)pFrame->m_pNextVariables;
            bark->flags &= ~PlaySound;
            bark = (BarkArguments *)pFrame->m_pNextVariables;
            bark->barkingMode = BarkPlain;
            bark->sound = eAudioEvent_NONE;
            barkFunction = SC_VIRTUAL_FUNCTION(pSS, BarkSlot);
            __ob_rt_call(pSS, pFrame, 3, barkFunction);
            return SC_CONTINUE;
        }
        goto check_idle;
    case 3:
        state->barkUntil = ScriptImports.Engine__Gettime() + ScriptImports.Engine__Random() * 10.0f;
check_idle:
        if (state->idleUntil < ScriptImports.Engine__Gettime()) {
            if (ScriptImports.Zhm3Actor__Getmaxneed(pSS->m_rThis, 50.0f) != eNeed_NONE) {
                __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, SatisfyNeedSlot));
                return SC_CONTINUE;
            }
        case 4:
            frame->choice = ScriptImports.Engine__Random();
            if (vframe->choice < 0.5f) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_StandIdleState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            } else {
                playback = (PlaybackArguments *)pFrame->m_pNextVariables;
                playback->mode = PlayOnce;
                playback->clip = vars->sitToLieClip;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        }
        goto wait;
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_LieIdleState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
    case 7:
    default:
wait:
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

f32 Alllevels_Dog_SleepState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 now;
    Alllevels_Dog_SleepState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        now = ScriptImports.Engine__Gettime();
        pStateVariables->wakeTime = (f32)(now + (ScriptImports.Engine__Random() * 30.0f) + 30.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Dog_PlayLieAnimation_Frame Alllevels_Dog_PlayLieAnimation;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Dog_SleepState_run_Children;

f32 Alllevels_Dog_SleepState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 selectionRoll;
        volatile s32 positionResult;
    } SleepFrame;
    typedef struct {
        LocalVarEntry header;
        s32 positioningResult;
        u8 turnToPoint : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *continuation;
    } PositionArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } AnimationArguments;
    enum { NeedCallbackSlot = 78,
        PositionFrameSize = sizeof(Alllevels_Dog_SleepState_run_Children),
        PlayClip = 1 };
    u16 frameSize = PositionFrameSize;
    u16 needFrameSize;
    u16 clip;
    const FUNCTIONCONTROLLER *needCallback;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    const Alllevels_Dog_SleepState_Variables *state = pSS->m_pStateVariables;
    Alllevels_Dog_SleepState_run_Frame *sleep = (Alllevels_Dog_SleepState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        needFrameSize = SC_VIRTUAL_FUNCTION(pSS, NeedCallbackSlot)->m_lInputSize;
        if (frameSize < needFrameSize) {
            frameSize = needFrameSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile PositionArguments *args = (volatile PositionArguments *)pFrame->m_pNextVariables;
        args->target = variables->sleepPoint;
        args->continuation = NULL;
        args->turnToPoint = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        sleep->positionResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Dog_PlayLieAnimation_fc);
        return SC_CONTINUE;
    case 3:
        clip = variables->lieToSleep;
        {
            volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->mode = PlayClip;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
awaitAnimation:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
playSleep:
        clip = variables->sleep;
        {
            volatile AnimationArguments *args = (volatile AnimationArguments *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->mode = PlayClip;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 8:
        if (state->wakeTime < ScriptImports.Engine__Gettime()) {
            if (ScriptImports.Zhm3Actor__Getmaxneed(pSS->m_rThis, 50.0f) != eNeed_NONE) {
                needCallback = SC_VIRTUAL_FUNCTION(pSS, NeedCallbackSlot);
                __ob_rt_call(pSS, pFrame, 9, needCallback);
                return SC_CONTINUE;
            }
        case 9:
            ((volatile SleepFrame *)sleep)->selectionRoll = ScriptImports.Engine__Random();
            if (sleep->selectionRoll < 0.5f) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_StandIdleState;
                __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_SitIdleState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            goto awaitAnimation;
        }
    case 10:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto playSleep;
    case 11:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto playSleep;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 12:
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

f32 Alllevels_Dog_StandIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 now;
    f32 now2;
    Alllevels_Dog_StandIdleState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        now = ScriptImports.Engine__Gettime();
        pStateVariables->nextNeedTime = (f32)(now + (ScriptImports.Engine__Random() * 20.0f) + 5.0f);
        now2 = ScriptImports.Engine__Gettime();
        pStateVariables->nextBarkTime = (f32)(now2 + (ScriptImports.Engine__Random() * 10.0f));
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Dog_PlayStandAnimation_Frame Alllevels_Dog_PlayStandAnimation;
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Dog_StandIdleState_run_Children;

f32 Alllevels_Dog_StandIdleState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 checkRes : 1;
        u8 : 7;
    } FrameBitFlags;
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
        u8 header[sizeof(LocalVarEntry)];
        u8 flag : 1;
        u8 : 7;
    } BarkFlagView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15[3];
        s32 mode;
        eAudioEvent sound;
    } BarkArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Dog_StandIdleState_run_Children),
        SlotBark = 76,
        SlotNeed = 78 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Dog_StandIdleState_Variables *state = pSS->m_pStateVariables;
    Alllevels_Dog_StandIdleState_run_Frame *frame = (Alllevels_Dog_StandIdleState_run_Frame *)pFrame;
    volatile Alllevels_Dog_StandIdleState_run_Frame *vframe = (volatile Alllevels_Dog_StandIdleState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotNeed)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotBark)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Dog_PlayStandAnimation_fc);
        return SC_CONTINUE;
    case 2:
        ((CheckPercArgs *)pFrame->m_pNextVariables)->perception = variables->perception;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    case 3:
        ((FrameBitFlags *)pFrame)->checkRes = ((const CheckPercArgs *)pFrame->m_pNextVariables)->status.result;
        if (((const volatile FrameBitFlags *)pFrame)->checkRes &&
            variables->perception.type == ePerceptionType_Sound_FootStep &&
            ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->perception.source) < 1000.0f &&
            ScriptImports.Engine__Gettime() < state->nextBarkTime &&
            !(variables->dogFlags & 1)) {
            ((BarkFlagView *)pFrame->m_pNextVariables)->flag = 0;
            {
                const FUNCTIONCONTROLLER *bark;
                volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                args->sound = eAudioEvent_NONE;
                bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                args->mode = 0;
                __ob_rt_call(pSS, pFrame, 4, bark);
                return SC_CONTINUE;
            }
        }
after_bark1:
        if (ScriptImports.Engine__Gettime() < state->nextBarkTime && !(variables->dogFlags & 1)) {
            ((BarkFlagView *)pFrame->m_pNextVariables)->flag = 0;
            {
                const FUNCTIONCONTROLLER *bark;
                volatile BarkArgs *args = (volatile BarkArgs *)pFrame->m_pNextVariables;
                args->sound = eAudioEvent_NONE;
                bark = SC_VIRTUAL_FUNCTION(pSS, SlotBark);
                args->mode = 0;
                __ob_rt_call(pSS, pFrame, 5, bark);
                return SC_CONTINUE;
            }
        }
after_bark2:
        if (state->nextNeedTime < ScriptImports.Engine__Gettime()) {
            if (ScriptImports.Zhm3Actor__Getmaxneed(pSS->m_rThis, 50.0f) != eNeed_NONE) {
                __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, SlotNeed));
                return SC_CONTINUE;
            }
        case 6:
            frame->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.5f) {
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_SitIdleState;
                __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Dog_LieIdleState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 7:
        goto restart7;
    case 8:
        goto restart8;
    default:
restart7:
restart8:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        state->nextBarkTime = ScriptImports.Engine__Gettime() + (ScriptImports.Engine__Random() * 10.0f);
        goto after_bark1;
    case 5:
        state->nextBarkTime = ScriptImports.Engine__Gettime() + (ScriptImports.Engine__Random() * 10.0f);
        goto after_bark2;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Dog_AfterBarkSound(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_ReactToDangerousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Dog_Variables *pScriptVariables;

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

f32 Alllevels_Dog_InitializeFollowPath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ChooseStateForNeed)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_ChooseStateForNeed));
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

f32 Alllevels_Dog_ReactToInterestingPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Dog_Variables *pScriptVariables;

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

f32 Alllevels_Dog_EnterNearDeathState(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Dog_Variables *pScriptVariables;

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

f32 Alllevels_Dog_ReactToStrangePerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Dog_Variables *pScriptVariables;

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

f32 Alllevels_Dog_ReactToSuspiciousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Dog_Variables *pScriptVariables;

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

f32 Alllevels_Dog_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 inputSize;
    Alllevels_Dog_Variables *pScriptVariables;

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

void Alllevels_Dog_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        Alllevels_Dog_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        Alllevels_Dog_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 Alllevels_Dog_RelieveSelf(ScriptState *pSS) {
    typedef struct {
        u8 beforeCover[SC_MEMBER_OFFSET(Alllevels_Dog_Variables, position)];
        sCover cover;
        u8 beforePreferredArea[SC_MEMBER_OFFSET(Alllevels_Dog_Variables, preferredArea) - SC_MEMBER_OFFSET(Alllevels_Dog_Variables, waypointList)];
        REF preferredArea;
        u8 beforeReturnTarget[SC_MEMBER_OFFSET(Alllevels_Dog_Variables, sleepPoint) - SC_MEMBER_OFFSET(Alllevels_Dog_Variables, doorRef)];
        REF returnTarget;
        u8 beforeWaitClip[SC_MEMBER_OFFSET(Alllevels_Dog_Variables, waitClip) - SC_MEMBER_OFFSET(Alllevels_Dog_Variables, areaObject)];
        anim waitClip;
        u8 beforePissClip[SC_MEMBER_OFFSET(Alllevels_Dog_Variables, pissClip) - SC_MEMBER_OFFSET(Alllevels_Dog_Variables, runAnim)];
        anim pissClip;
    } DogVariables;
    typedef struct {
        LocalVarEntry header;
        u32 result;
        u32 returnResult;
    } ReliefFrame;
    typedef struct {
        LocalVarEntry header;
        u32 result;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } MoveFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end;
        f32 landing;
        f32 speed;
        f32 start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction;
        v3 position;
    } InterpolatedArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 turnAfterMove : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    enum { PlayOnce = 1,
        NoCover = -1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ReliefFrame *frame = (ReliefFrame *)pFrame;
    volatile ReliefFrame *vframe = (volatile ReliefFrame *)pFrame;
    DogVariables *vars = pSS->m_pScriptVariables;
    LocalVarEntry *child;
    sCover *cover;
    volatile InterpolatedArguments *animation;
    volatile MoveFrame *movement;
    volatile ApproachArguments *approach;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(InterpolatedArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InterpolatedArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->preferredArea == 0) {
            cover = &vars->cover;
            ScriptImports.Coverlist__Getpisscover(cover, Alllevels_Basefunc_savedCoverList, pSS->m_rThis, 5000.0f);
            if (vars->cover.indx == NoCover) {
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Dog_PlayDefecateAnimation_fc);
                return SC_CONTINUE;
            }
            ScriptImports.Coverlist__Getpissposdir(Alllevels_Basefunc_savedCoverList, pSS->m_rThis, cover);
            movement = (volatile MoveFrame *)pFrame->m_pNextVariables;
            movement->destination = vars->cover.position;
            movement->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        } else {
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Dog_PlayDefecateAnimation_fc);
            return SC_CONTINUE;
        }
    case 3:
        animation = (volatile InterpolatedArguments *)pFrame->m_pNextVariables;
        vframe->result = ((u32)((Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result);
        animation->clip = vars->pissClip;
        animation->position = vars->cover.position;
        animation->direction = vars->cover.facing;
        animation->landing = -1.0f;
        animation->start = 0.0f;
        animation->end = -1.0f;
        animation->speed = 1.0f;
        animation->mode = PlayOnce;
        animation->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 4: {
        volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
        args->clip = vars->waitClip;
        args->mode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = vars->returnTarget;
        approach->followUp = NULL;
        approach->turnAfterMove = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 6:
        frame->returnResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 2:
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(Alllevels_Dog_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Dog_root_enter_fc);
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

void Alllevels_Dog_StaticImports(ScriptState *pSS) {
}

void Alllevels_Dog_Initialize(void) {
}

f32 Alllevels_Dog_InitializeNeedTimers(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 needTime;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        needTime = 180.0f;
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_FOOD, needTime);
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_DRINK, needTime);
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_TOILET, 60.0f);
        ScriptImports.Zhm3Actor__Setneedtime(pSS->m_rThis, eNeed_INTEREST, 420.0f);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_ChooseDefaultStates(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF follower;
    } FollowerFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FollowerFrame *frame = (FollowerFrame *)pFrame;
    volatile FollowerFrame *vframe = (volatile FollowerFrame *)pFrame;
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    const char *followerName;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        followerName = "PathFollower";
        if (ScriptImports.Scene__Objecthascontroller(pSS->m_rThis, followerName)) {
            frame->follower = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, followerName);
            if (ScriptImports.Pathfollower__Ispathfollowervalid(vframe->follower)) {
                variables->hasPathFollower = 1;
                variables->idleState = &Alllevels_Basefunc_FollowPathState;
            } else {
                variables->idleState = &Alllevels_Dog_NeedsState;
            }
        } else {
            variables->idleState = &Alllevels_Dog_NeedsState;
        }
        variables->turnTowardSource = &Alllevels_Dog_GuardAreaState;
        variables->approachSource = &Alllevels_Dog_GuardAreaState;
        variables->protectDoor = &Alllevels_Dog_GuardAreaState;
        variables->respondToThreat = &Alllevels_Dog_GuardAreaPerceivingState;
        variables->objectInteraction = &Alllevels_Dog_GuardAreaPerceivingState;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_SetSoundReactionLevels(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_Variables *pScriptVariables;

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

f32 Alllevels_Dog_InitializeDefaultStates(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF follower;
    } FollowerFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FollowerFrame *frame = (FollowerFrame *)pFrame;
    volatile FollowerFrame *vframe = (volatile FollowerFrame *)pFrame;
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    const char *followerName;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        followerName = "PathFollower";
        if (ScriptImports.Scene__Objecthascontroller(pSS->m_rThis, followerName)) {
            frame->follower = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, followerName);
            if (ScriptImports.Pathfollower__Ispathfollowervalid(vframe->follower)) {
                variables->hasPathFollower = 1;
                variables->idleState = &Alllevels_Basefunc_FollowPathState;
            } else {
                variables->idleState = &Alllevels_Dog_NeedsState;
            }
        } else {
            variables->idleState = &Alllevels_Dog_NeedsState;
        }
        variables->turnTowardSource = &Alllevels_Dog_ReactToSoundState;
        variables->approachSource = &Alllevels_Dog_ReactToSoundState;
        variables->protectDoor = &Alllevels_Dog_ReactToSoundState;
        variables->respondToThreat = &Alllevels_Dog_ReturnToSleepState;
        variables->objectInteraction = &Alllevels_Dog_ReturnToSleepState;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_PlayDefecateAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Dog_Variables *pScriptVariables;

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
        next->clip = pScriptVariables->shitAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_PlaySitAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Dog_PlaySitAnimation_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Dog_PlaySitAnimation_Frame *)pFrame;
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
        if (pScriptVariables->lieStage == 0) {
            pScriptVariables->lieStage = 1;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = pScriptVariables->standToSitAnim;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        if (pScriptVariables->lieStage == 2) {
            pScriptVariables->lieStage = 1;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = pScriptVariables->lieToSitAnim;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
        vframe->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.5f) {
            animationClip = pScriptVariables->sitAmbientAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        animationClip = pScriptVariables->sitDoNothingAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_PlayStandAnimation(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    LocalVarEntry *pFrame;
    Alllevels_Dog_PlayStandAnimation_Frame *frame;
    volatile Alllevels_Dog_PlayStandAnimation_Frame *vframe;
    LocalVarEntry *child;
    s32 lieStage;
    u16 animationClip;
    Alllevels_Dog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Dog_PlayStandAnimation_Frame *)pFrame;
    vframe = (volatile Alllevels_Dog_PlayStandAnimation_Frame *)pFrame;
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
    case 2:
        lieStage = pScriptVariables->lieStage;
        if (lieStage == 1) {
            next2 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            pScriptVariables->lieStage = 0;
            next2->clip = pScriptVariables->sitToStandAnim;
            next2->playbackMode = lieStage;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
        frame->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.5f) {
            animationClip = pScriptVariables->standAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        animationClip = pScriptVariables->standDoNothingAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Dog_state18_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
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

f32 Alllevels_Dog_ReturnToSleepState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Dog_ReturnToSleepState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->endTime = (f32)(ScriptImports.Engine__Gettime() + 30.0f);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Dog_ReturnToSleepState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 ignored;
        ScriptPerception perception;
    } PerceptionFrame;
    typedef char check_perception_frame[(sizeof(void *) != 4 || sizeof(PerceptionFrame) == 0x40) ? 1 : -1];
    const ScriptPerception *perception = pData;
    PerceptionFrame *frame = SF.Alloc(sizeof(*frame));
    volatile u8 ignored;

    if (frame == NULL) {
        ZDebugBreak();
    }
    ((Alllevels_Perceptionconverter_IsSoundPerception_Frame *)frame)->perception = *perception;
    __ob_rt_call(pSS, &frame->header, 11, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
    ignored = ((Alllevels_Dog_MakeActorVisible_Frame *)frame)->actor;
    if (ignored == 0) {
        if (perception->type == ePerceptionType_Damage) {
            ((Alllevels_Dog_MakeActorVisible_Frame *)frame)->actor = perception->source;
            __ob_rt_call(pSS, &frame->header, 12, &Alllevels_Dog_MakeActorVisible_fc);
        } else {
            sc_forward_message(pSS, msg, pData);
        }
    }
    SF.Free(frame);
}

void Alllevels_Dog_ReturnToSleepState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        Alllevels_Dog_ReturnToSleepState_on_perception(pSS, msg, pData);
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
    Alllevels_Dog_MakeActorVisible_Frame Alllevels_Dog_MakeActorVisible;
    Alllevels_Dog_PlayLieAnimation_Frame Alllevels_Dog_PlayLieAnimation;
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
} Alllevels_Dog_ReturnToSleepState_run_Children;

f32 Alllevels_Dog_ReturnToSleepState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 checkRes : 1;
        u8 : 7;
    } FrameBitFlags;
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
        s32 result;
        struct {
            u8 run : 1;
            u8 : 7;
        } flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArgs;
    enum { BaseFrameSize = sizeof(Alllevels_Dog_ReturnToSleepState_run_Children),
        SlotFinish = 3 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Dog_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Dog_ReturnToSleepState_Variables *state = pSS->m_pStateVariables;
    Alllevels_Dog_ReturnToSleepState_run_Frame *frame = (Alllevels_Dog_ReturnToSleepState_run_Frame *)pFrame;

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
        ((CheckPercArgs *)pFrame->m_pNextVariables)->perception = variables->perception;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    case 2:
        ((FrameBitFlags *)pFrame)->checkRes = ((const CheckPercArgs *)pFrame->m_pNextVariables)->status.result;
        if (!(variables->dogFlags & 2) || ((const volatile FrameBitFlags *)pFrame)->checkRes) {
            volatile ApproachArgs *args = (volatile ApproachArgs *)pFrame->m_pNextVariables;
            args->target = variables->sleepPoint;
            args->followUp = NULL;
            args->flags.run = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Dog_MakeActorVisible_Frame *)pFrame->m_pNextVariables)->actor = variables->perception.source;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Dog_MakeActorVisible_fc);
        return SC_CONTINUE;
    case 3:
        frame->moveRes = ((const volatile ApproachArgs *)pFrame->m_pNextVariables)->result;
    case 4:
    case 5:
    case 7:
        if (state->endTime <= ScriptImports.Engine__Gettime()) {
            goto do_finish;
        }
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Dog_PlayLieAnimation_fc);
        return SC_CONTINUE;
    case 8:
        goto do_finish;
    case 9:
do_finish:
        __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, SlotFinish));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 10:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    }
}

void Alllevels_Dog_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Dog_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Dog_StopBloodTrailState_enter(ScriptState *pSS) {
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

f32 Alllevels_Dog_StopBloodTrailState_run(ScriptState *pSS) {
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

f32 SuspendState_run(ScriptState *pSS) {
    return SC_SUSPEND;
}
