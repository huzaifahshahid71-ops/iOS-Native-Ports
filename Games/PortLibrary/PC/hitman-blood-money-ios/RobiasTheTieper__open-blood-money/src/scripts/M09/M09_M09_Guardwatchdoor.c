#include "openblood/decompiled.h"
#include "M09_M09_Levelcontrol.h"
#include "M09_M09_Guardwatchdoor.h"
#include "payloads.h"
#include "module-support.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DeadState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitOneSecond_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DragAmbientState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FindBestCoverFromPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResolveAnimationId_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitUntilDizzyState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_F22_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PerformWaypointAction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_HandleDeath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PrepareForDeath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_InitializeFollowPath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ArriveAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToHit_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_UseAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_CheckWaypointUsable_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ShouldReactToVisibleWeapon_fc;
extern const STATECONTROLLER Alllevels_Civilian_RunToDisturbanceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_WarnAboutTrespassing_fc;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const STATECONTROLLER Alllevels_Civilian_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F175_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToThreateningPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakSeeCorpse_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakSuspiciousHitmanBehavior_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakThreateningHitmanBehavior_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_PlayHandGesture_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
extern const STATECONTROLLER Alllevels_Civilian_IdleState;
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskHitmanState;
extern const STATECONTROLLER Alllevels_Guard_WalkToBodyToBagState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_FinishQuartersTask_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_DenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetupFriskOperation_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskSearchState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Guard_KeyholeReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RespondToTrespassingHitman_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PutAwaySecurityDevice_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Guard_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_MoveToWarnedActor_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_OnFriskWeaponWaitFailed_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PlayFriskOkAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StartFrisk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleFriskFailure_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_AfterFriskTurn_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakAttackingPain_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakTrespassWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskOk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ShouldDenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskStart_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpProjectileWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskConfiscate_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWontStandStillWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StoreConfiscatedWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportDeadBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportCorpseVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToDroppedWeapon_fc;
extern const STATECONTROLLER Alllevels_Guard_StoreHeldWeaponState;
extern const STATECONTROLLER Alllevels_Guard_DeliverItemToStorageState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomFriendlyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetReactionLevels_fc;
extern const STATECONTROLLER Alllevels_Guard_NotorietyResponseState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleSurrenderWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsActorBeingPushed_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToLeftHand_fc;
extern const STATECONTROLLER Alllevels_Human_AttackTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MakeActorVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SaveInterruptedState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartEatingBites_fc;
extern const STATECONTROLLER Alllevels_Human_ConsumeItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayWaitingIdle_fc;
extern const STATECONTROLLER Alllevels_Human_DropRightHandItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_FindSitDownPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_FireWeaponWithPrecision_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AimAtTargetOrPosition_fc;
extern const STATECONTROLLER Alllevels_Human_FleeFromThreatState;
extern const FUNCTIONCONTROLLER Alllevels_Human_GetAimDelay_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartWalkingToCar_fc;
extern const STATECONTROLLER Alllevels_Human_ExitCarState;
extern const STATECONTROLLER Alllevels_Human_ToggleLightSwitchState;
extern const FUNCTIONCONTROLLER Alllevels_Human_RetrieveItem_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HolsterWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsTargetHumanShield_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_F121_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayIdleSpeech_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ShouldJoinFight_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithDistanceAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetDefaultSitAnimations_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_LieDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AimWeaponAtObject_fc;
extern const STATECONTROLLER Alllevels_Human_SleepState;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartHurtReaction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_F118_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_F158_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DisableUpperBodyHoldAnimations_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnStandUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_BeforeSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AskForHelp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemLeftHand100Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemLeftHand120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemLeftHand75Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemLeftHandDefaultAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayHitReaction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartDialogue_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRelaxedStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SpeakSeeBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PressButton_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_BeforeItemPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRandomSpeechLine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRandomTalkGesture_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayTalkingAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PutDownDrinkFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItem100Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject100Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItem120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemAtObject120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItem75Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject75Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemDefaultAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItem_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SearchAroundCovers_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAngryMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomHappyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomDistressedMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_RegisterRadioChannel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_LoadWeaponSettings_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAnxiousMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDown_fc;
extern const STATECONTROLLER Alllevels_Human_SitState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySeatedAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayScaredStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayTenseStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartHuntingTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterCarSeat_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReserveCarSeatAndEnter_fc;
extern const STATECONTROLLER Alllevels_Human_ReactToBrokenLightState;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnByAngle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceDirection_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_CopyActorToReference_fc;
extern const STATECONTROLLER Alllevels_Human_UnconsciousState;
extern const STATECONTROLLER Alllevels_Human_ZombieState;
extern const STATECONTROLLER Alllevels_Human_RagdollWaitState;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guard_root_enter_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guard_PlaySmokingIdleAnimations_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guard_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Guard_WarnHitmanState;
extern const FUNCTIONCONTROLLER M09_M09_Guard_SpeakWarningLine_fc;
extern const SCRIPTCREATOR __ob_script_M09_M09_Guard;
extern const STATECONTROLLER M09_M09_Guard_root;
extern const STATECONTROLLER TerminateState;
void M09_M09_Guard_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M09_M09_Guardwatchdoor_savedHitmanInWatchArea;
extern u8 M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea;
extern u8 M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea;

const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_WatchDoorState_run_fc;
const STATECONTROLLER M09_M09_Guardwatchdoor_WatchDoorState;
const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_root_run_fc;
const STATECONTROLLER M09_M09_Guardwatchdoor_root;
void M09_M09_Guardwatchdoor_WatchDoorState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardwatchdoor_WatchDoorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardwatchdoor_WatchDoorState_run(ScriptState *pSS);
f32 M09_M09_Guardwatchdoor_root_enter(ScriptState *pSS);
void M09_M09_Guardwatchdoor_Imports(ScriptState *pSS);
void M09_M09_Guardwatchdoor_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardwatchdoor_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M09_M09_Guardwatchdoor_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardwatchdoor_root_run(ScriptState *pSS);
void M09_M09_Guardwatchdoor_StaticImports(ScriptState *pSS);
void M09_M09_Guardwatchdoor_Initialize(void);
void M09_M09_Guardwatchdoor_UnpackResources(ScriptState *pSS);
void M09_M09_Guardwatchdoor_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Guardwatchdoor_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_F13_fc,
    &Alllevels_Perceptionconverter_FilterPerceptionEvent_fc,
    &Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc,
    &Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc,
    &Alllevels_Basefunc_StopMovement_fc,
    &Alllevels_Basefunc_SetPathFollowerWaypointList_fc,
    &Alllevels_Human_PlayWaitingIdle_fc,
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
    &Alllevels_Human_CopyActorToReference_fc,
    &Alllevels_Basefunc_WaitOneSecond_fc,
    &Alllevels_Basefunc_CheckWaypointUsable_fc,
    &Alllevels_Basefunc_InitializeFollowPath_fc,
    &Alllevels_Basefunc_ArriveAtWaypoint_fc,
    &Alllevels_Basefunc_PerformWaypointAction_fc,
    &Alllevels_Basefunc_UseAtWaypoint_fc,
    &Alllevels_Basefunc_StartInfectionCountdown_fc,
    &Alllevels_Human_ReactToDamageStatus_fc,
    &Alllevels_Basefunc_ReactToHit_fc,
    &Alllevels_Human_EnterNearDeathState_fc,
    &Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc,
    &Alllevels_Human_PlayHitReaction_fc,
    &Alllevels_Basefunc_ApplyDamage_fc,
    &Alllevels_Guard_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Guard_SetRandomMood_fc,
    &Alllevels_Guard_SetRandomFriendlyMood_fc,
    &Alllevels_Human_SetRandomHappyMood_fc,
    &Alllevels_Human_SetRandomAngryMood_fc,
    &Alllevels_Human_SetRandomDistressedMood_fc,
    &Alllevels_Human_SetRandomAnxiousMood_fc,
    &Alllevels_Human_IsActorBeingPushed_fc,
    &Alllevels_Human_PlayTalkingAnimation_fc,
    &Alllevels_Human_PlayRandomTalkGesture_fc,
    &Alllevels_Human_ReserveCarSeatAndEnter_fc,
    &Alllevels_Human_StartWalkingToCar_fc,
    &Alllevels_Human_EnterCarSeat_fc,
    &Alllevels_Human_FindSitDownPosition_fc,
    &Alllevels_Human_SitDown_fc,
    &Alllevels_Human_LieDown_fc,
    &Alllevels_Human_RegisterRadioChannel_fc,
    &Alllevels_Human_AttachItemToLeftHand_fc,
    &Alllevels_Human_DetachItemFromLeftHand_fc,
    &Alllevels_Human_PickUpItemLeftHandDefaultAnimation_fc,
    &Alllevels_Human_PickUpItemLeftHand75Animation_fc,
    &Alllevels_Human_PickUpItemLeftHand100Animation_fc,
    &Alllevels_Human_PickUpItemLeftHand120Animation_fc,
    &Alllevels_Human_PickUpItemWithLeftHand_fc,
    &Alllevels_Human_AttachItemToHand_fc,
    &Alllevels_Human_PickUpItemWithDistanceAnimation_fc,
    &Alllevels_Human_PlaceLeftHandItemDefaultAnimation_fc,
    &Alllevels_Human_PlaceLeftHandItem75Animation_fc,
    &Alllevels_Human_PlaceLeftHandItem100Animation_fc,
    &Alllevels_Human_PlaceLeftHandItem120Animation_fc,
    &Alllevels_Human_PlaceLeftHandItem_fc,
    &Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_fc,
    &Alllevels_Human_PlaceLeftHandItemAtObject75Animation_fc,
    &Alllevels_Human_PlaceLeftHandItemAtObject100Animation_fc,
    &Alllevels_Human_PlaceLeftHandItemAtObject120Animation_fc,
    &Alllevels_Human_PlaceRightHandItemAtObject120Animation_fc,
    &Alllevels_Human_PlaceRightHandItemAtObject_fc,
    &Alllevels_Human_PutDownDrinkFromLeftHand_fc,
    &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc,
    &Alllevels_Human_LoadWeaponSettings_fc,
    &Alllevels_Human_HolsterWeapon_fc,
    &Alllevels_Human_AimWeaponAtObject_fc,
    &Alllevels_Human_GetAimDelay_fc,
    &Alllevels_Human_AimAtTargetOrPosition_fc,
    &Alllevels_Human_FireWeaponWithPrecision_fc,
    &Alllevels_Human_ShouldJoinFight_fc,
    &Alllevels_Human_MakeActorVisible_fc,
    &Alllevels_Human_F118_fc,
    &Alllevels_Human_IsTargetHumanShield_fc,
    &Alllevels_Human_StartHuntingTarget_fc,
    &Alllevels_Human_F121_fc,
    &Alllevels_Human_PlayIdleSpeech_fc,
    &Alllevels_Human_PlayTenseStandAnimation_fc,
    &Alllevels_Human_PlayScaredStandAnimation_fc,
    &Alllevels_Guard_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Guard_ReactToDroppedWeapon_fc,
    &Alllevels_Guard_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Guard_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &Alllevels_Guard_ReportDeadBody_fc,
    &Alllevels_Guard_ReportCorpseVisible_fc,
    &Alllevels_Human_SearchAroundCovers_fc,
    &Alllevels_Human_OnPatrolEndReached_fc,
    &Alllevels_Human_IsHitmanVisible_fc,
    &Alllevels_Human_OnPatrolTurnBack_fc,
    &Alllevels_Human_TurnToFaceDirection_fc,
    &Alllevels_Human_TurnByAngle_fc,
    &Alllevels_Human_StartEatingBites_fc,
    &Alllevels_Human_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &Alllevels_Human_OnStandUp_fc,
    &Alllevels_Human_SaveInterruptedState_fc,
    &Alllevels_Human_PressButton_fc,
    &Alllevels_Human_AskForHelp_fc,
    &Alllevels_Human_OnFleeStarted_fc,
    &Alllevels_Human_OnFleeEnded_fc,
    &Alllevels_Human_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Human_HolsterWeaponBeforeMovingToHide_fc,
    &Alllevels_Civilian_F154_fc,
    &Alllevels_Human_BeforeSpeakingToTarget_fc,
    &Alllevels_Human_AfterSpeakingToTarget_fc,
    &Alllevels_Human_StartDialogue_fc,
    &Alllevels_Human_F158_fc,
    &Alllevels_Human_PlayRandomSpeechLine_fc,
    &Alllevels_Human_PlayRelaxedStandAnimation_fc,
    &Alllevels_Civilian_SpeakWarning_fc,
    &Alllevels_Civilian_SpeakSuspiciousHitmanBehavior_fc,
    &Alllevels_Civilian_SpeakThreateningHitmanBehavior_fc,
    &Alllevels_Guard_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Guard_ReactToPerceivedEvent_fc,
    &Alllevels_Guard_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Guard_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Guard_InvestigateDistractionSound_fc,
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Guard_SetReactionLevels_fc,
    &Alllevels_Guard_RespondToTrespassingHitman_fc,
    &Alllevels_Guard_FinishQuartersTask_fc,
    &Alllevels_Guard_StoreConfiscatedWeapon_fc,
    &Alllevels_Guard_SetupFriskOperation_fc,
    &Alllevels_Guard_SpeakFriskWontStandStillWarning_fc,
    &Alllevels_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &Alllevels_Guard_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &Alllevels_Guard_SpeakTrespassWarning_fc,
    &Alllevels_Guard_ShouldDenyAccess_fc,
    &Alllevels_Guard_AfterFriskTurn_fc,
    &Alllevels_Guard_PutAwaySecurityDevice_fc,
    &Alllevels_Guard_MoveToWarnedActor_fc,
    &Alllevels_Guard_StartFrisk_fc,
    &Alllevels_Guard_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
    &M09_M09_Guard_PlaySmokingIdleAnimations_fc,
    &M09_M09_Guard_SpeakWarningLine_fc,
};
static const STATECONTROLLER *const M09_M09_Guardwatchdoor_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Human_UnconsciousState,
    &Alllevels_Basefunc_DeadState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &Alllevels_Human_ExitCarState,
    &Alllevels_Human_AttackTargetState,
    &Alllevels_Human_DropRightHandItemState,
    &Alllevels_Human_ConsumeItemState,
    &Alllevels_Human_SitState,
    &Alllevels_Human_SleepState,
    &Alllevels_Human_ReactToBrokenLightState,
    &Alllevels_Human_ToggleLightSwitchState,
    &Alllevels_Human_FleeFromThreatState,
    &Alllevels_Human_RagdollWaitState,
    &Alllevels_Human_ZombieState,
    &Alllevels_Civilian_WalkToSuitcasePlaceState,
    &Alllevels_Civilian_ReactToFootstepsState,
    &Alllevels_Guard_KeyholeReactionState,
    &Alllevels_Civilian_RunToDisturbanceState,
    &Alllevels_Civilian_PerceptionReactionState,
    &Alllevels_Civilian_ThreatReactionState,
    &Alllevels_Guard_WalkToBodyToBagState,
    &Alllevels_Guard_DeliverItemToStorageState,
    &Alllevels_Guard_StoreHeldWeaponState,
    &Alllevels_Guard_WalkToSuitcasePlaceState,
    &Alllevels_Guard_NotorietyResponseState,
    &Alllevels_Guard_FriskSearchState,
    &Alllevels_Guard_FriskHitmanState,
    &M09_M09_Guard_WarnHitmanState,
};
const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_WatchDoorState_run_fc = { M09_M09_Guardwatchdoor_WatchDoorState_run, sizeof(M09_M09_Guardwatchdoor_WatchDoorState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardwatchdoor_WatchDoorState_run_Frame, doorstatus), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_root_enter_fc = { M09_M09_Guardwatchdoor_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_fc = { M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel, sizeof(M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_Frame), SC_LOCALS_SIZE(M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_Frame, inheritedResponse), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_root_run_fc = { M09_M09_Guardwatchdoor_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Guardwatchdoor_root = { &M09_M09_Guardwatchdoor_root_run_fc, &M09_M09_Guardwatchdoor_root_enter_fc, 0, 0, M09_M09_Guardwatchdoor_functions, 1, 7, &M09_M09_Guard_root, 0 };
const STATECONTROLLER M09_M09_Guardwatchdoor_WatchDoorState = { &M09_M09_Guardwatchdoor_WatchDoorState_run_fc, 0, 0, M09_M09_Guardwatchdoor_WatchDoorState_messages, M09_M09_Guardwatchdoor_functions, 2, 7, &M09_M09_Guardwatchdoor_root, 0 };
static const SCRIPTIMPORT M09_M09_Guardwatchdoor_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea;
extern u8 M09_M09_Guardwatchdoor_savedHitmanInWatchArea;
extern u8 M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea;
static const SAVEGAMESTATICS M09_M09_Guardwatchdoor_statics[] = { { SGST_RAW, sizeof(M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea), &M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea }, { SGST_RAW, sizeof(M09_M09_Guardwatchdoor_savedHitmanInWatchArea), &M09_M09_Guardwatchdoor_savedHitmanInWatchArea }, { SGST_RAW, sizeof(M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea), &M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Guardwatchdoor = {
    "M09_M09_Guardwatchdoor",
    sizeof(M09_M09_Guardwatchdoor_Variables),
    sizeof(M09_M09_Guardwatchdoor_StateVariables),
    &M09_M09_Guardwatchdoor_root,
    &__ob_script_M09_M09_Guard,
    M09_M09_Guardwatchdoor_virtual_states,
    M09_M09_Guardwatchdoor_ProcessMessage,
    M09_M09_Guardwatchdoor_Initialize,
    M09_M09_Guardwatchdoor_statics,
    M09_M09_Guardwatchdoor_Imports,
    M09_M09_Guardwatchdoor_StaticImports,
    M09_M09_Guardwatchdoor_UnpackResources,
    M09_M09_Guardwatchdoor_UnpackStaticResources,
    M09_M09_Guardwatchdoor_properties
};

void M09_M09_Guardwatchdoor_WatchDoorState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Guardwatchdoor_WatchDoorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    M09_M09_Guardwatchdoor_WatchDoorState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Guardwatchdoor_WatchDoorState_run_Children;

f32 M09_M09_Guardwatchdoor_WatchDoorState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guardwatchdoor_WatchDoorState_run_Frame *frame;
    const volatile M09_M09_Guardwatchdoor_WatchDoorState_run_Frame *vframe;
    ScriptSendPerceptionFrame *next;
    LocalVarEntry *child;
    ScriptState *alien;
    f32 result;
    u32 watchedDoor2;
    u32 firstDoor;
    u32 secondDoor;
    M09_M09_Guardwatchdoor_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guardwatchdoor_WatchDoorState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Guardwatchdoor_WatchDoorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Guardwatchdoor_WatchDoorState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardwatchdoor_WatchDoorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        watchedDoor2 = pScriptVariables->watchedDoor;
        firstDoor = pScriptVariables->firstDoor;
        secondDoor = pScriptVariables->secondDoor;
        if (watchedDoor2 == firstDoor) {
            if (secondDoor != 0) {
                pScriptVariables->watchedDoor = secondDoor;
            }
        } else {
            if (watchedDoor2 == secondDoor) {
                if (firstDoor != 0) {
                    pScriptVariables->watchedDoor = firstDoor;
                } else {
                }
            }
        }
        if (pScriptVariables->watchedDoor == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        frame->doorstatus = ScriptImports.Scene__Getdoorstatus(pScriptVariables->watchedDoor);
        if (vframe->doorstatus != 0 && vframe->doorstatus != 2) {
            if (vframe->doorstatus != 3 && vframe->doorstatus != 4) {
                if (vframe->doorstatus == 5) {
check_hitman_visibility:
                    if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
                        frame->levelControlScript = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m09.m09_levelcontrol");
                        alien = SF.GetAlienScriptState(vframe->levelControlScript);
                        result = SC_TERMINATE;
                        if (alien == NULL) {
                            return result;
                        }
                        if (!(((M09_M09_Levelcontrol_Variables *)alien->m_pScriptVariables)->listeners & 0x500)) {
                            next = (ScriptSendPerceptionFrame *)pFrame->m_pNextVariables;
                            *(s32 *)&next->type = ePerceptionType_HitmanVisible;
                            ((M09_SendPerception_TargetWord *)next)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))4;
                            *(volatile s32 *)&next->obj = *(s32 *)&Alllevels_Perceptionconverter_savedHitman;
                            *(volatile s32 *)&next->info = ePerceptionInfo_NONE;
                            __ob_rt_call(pSS, pFrame, 3, &SendPerception_fc);
                            return SC_CONTINUE;
                        }
                    }
                }
            case 3:
                pFrame->m_lFunctionIndex = 4;
                return 1.0f;
            }
        }
        goto check_hitman_visibility;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        result = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return result;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M09_M09_Guardwatchdoor_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 firstDoor;
    M09_M09_Guardwatchdoor_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->watchedDoor = 0;
        firstDoor = pScriptVariables->firstDoor;
        pScriptVariables->hitmanSeenInSecondArea = 0;
        pScriptVariables->hitmanSeenInFirstArea = 0;
        if (firstDoor != 0 || pScriptVariables->secondDoor != 0) {
            pScriptVariables->watchedDoor = firstDoor;
        case 3:
            SF.SetForkStateController(&M09_M09_Guardwatchdoor_WatchDoorState);
            pFrame->m_lFunctionIndex = 4;
            return SC_FORK;
        }
        break;
    case 4:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 3;
            return SC_YIELD;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Guardwatchdoor_Imports(ScriptState *pSS) {
    M09_M09_Guardwatchdoor_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->firstDoor, sizeof(pScriptVariables->firstDoor));
    SF.Input(&pScriptVariables->secondDoor, sizeof(pScriptVariables->secondDoor));
    SF.Input(&pScriptVariables->firstTriggerArea, sizeof(pScriptVariables->firstTriggerArea));
    SF.Input(&pScriptVariables->watchArea, sizeof(pScriptVariables->watchArea));
    SF.Input(&pScriptVariables->secondTriggerArea, sizeof(pScriptVariables->secondTriggerArea));
}

void M09_M09_Guardwatchdoor_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    s32 triggerArea;
    M09_M09_Guardwatchdoor_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    triggerArea = payload->area;
    if (triggerArea == pScriptVariables->secondTriggerArea) {
        M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea = 1;
        return;
    }
    if (triggerArea == pScriptVariables->firstTriggerArea) {
        M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea = 1;
        return;
    }
    if (triggerArea != pScriptVariables->watchArea) {
        return;
    }
    M09_M09_Guardwatchdoor_savedHitmanInWatchArea = 1;
}

void M09_M09_Guardwatchdoor_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    s32 triggerArea;
    M09_M09_Guardwatchdoor_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    triggerArea = payload->area;
    if (triggerArea == pScriptVariables->secondTriggerArea) {
        M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea = 0;
        return;
    }
    if (triggerArea == pScriptVariables->firstTriggerArea) {
        M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea = 0;
        return;
    }
    if (triggerArea == pScriptVariables->watchArea) {
        M09_M09_Guardwatchdoor_savedHitmanInWatchArea = 0;
    }
}

f32 M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u32 response;
        u32 perceptionFlags;
        u32 responseFlags;
        u32 proposedResponse;
        ScriptPerception perception;
        u32 inheritedResponse;
    } PerceptionFilterFrame;
    typedef char check_perception_filter_frame[(sizeof(void *) != 4 || sizeof(PerceptionFilterFrame) == 0x50) ? 1 : -1];
    enum { SeenInBothAreas = 3 };
    const u8 *hitmanInsideFirstArea = (const u8 *)&M09_M09_Guardwatchdoor_savedHitmanInWatchArea;
    const u8 *hitmanInsideSecondArea = (const u8 *)&M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea;
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    M09_M09_Guardwatchdoor_Variables *variables;
    M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_Frame *frame;
    volatile M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_Frame *arguments;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_Frame *)pFrame;
    arguments = frame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(PerceptionFilterFrame));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(PerceptionFilterFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->perception.level < eInterestlevel_Dangerous) {
            ePerceptionType type = arguments->perception.type;
            if (type == ePerceptionType_HitmanVisible) {
                if (*hitmanInsideSecondArea) {
                    variables->hitmanSeenInSecondArea = 1;
                }
                if (*hitmanInsideFirstArea) {
                    variables->hitmanSeenInFirstArea = 1;
                }
                if ((variables->watchFlags & SeenInBothAreas) == SeenInBothAreas) {
                    volatile ScriptPerceptionArguments *report =
                        (volatile ScriptPerceptionArguments *)pFrame->m_pNextVariables;
                    report->type = type;
                    report->level = eInterestlevel_Threatening;
                    report->source = Alllevels_Perceptionconverter_savedHitman;
                    report->info = ePerceptionInfo_NONE;
                    __ob_rt_call(pSS, pFrame, 2, &SendPerception_fc);
                    return SC_CONTINUE;
                }
            }
        }
    case 2: {
        volatile M09_M09_Guard_AdjustFinalPerceptionLevel_Frame *parent = (volatile M09_M09_Guard_AdjustFinalPerceptionLevel_Frame *)pFrame->m_pNextVariables;
        parent->perception = frame->perception;
        parent->flagsLo = arguments->flagsLo;
        parent->flagsHi = arguments->flagsHi;
        parent->level = arguments->level;
    }
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Guard_AdjustFinalPerceptionLevel_fc);
        return SC_CONTINUE;
    case 3:
        arguments->inheritedResponse = ((u32)((M09_M09_Guard_AdjustFinalPerceptionLevel_Frame *)pFrame->m_pNextVariables)->result);
        frame->result = arguments->inheritedResponse;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Guardwatchdoor_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M09_M09_Guardwatchdoor_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M09_M09_Guardwatchdoor_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M09_M09_Guardwatchdoor_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Guardwatchdoor_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Civilian_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M09_M09_Guardwatchdoor_StaticImports(ScriptState *pSS) {
}

void M09_M09_Guardwatchdoor_Initialize(void) {
    M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea = 0;
    M09_M09_Guardwatchdoor_savedHitmanInWatchArea = 0;
    M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea = 0;
}

void M09_M09_Guardwatchdoor_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Guardwatchdoor_UnpackStaticResources(ScriptState *pSS) {
}
