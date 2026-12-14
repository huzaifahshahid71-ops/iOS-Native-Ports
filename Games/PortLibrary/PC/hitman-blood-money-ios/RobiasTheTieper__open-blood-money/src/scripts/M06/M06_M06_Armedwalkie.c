#include "openblood/decompiled.h"
#include "payloads.h"
#include "M06_M06_Armedwalkie.h"
#include "M06_M06_Levelcontrol.h"

extern const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const STATECONTROLLER Alllevels_Armed_root;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Civilian_KeyholeReactionState;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
extern const STATECONTROLLER Alllevels_Civilian_IdleState;
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandlePickedUpWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_WalkToAndPickUpItemWithLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayHitReaction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartDialogue_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRelaxedStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SpeakSeeBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PressButton_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_BeforeItemPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandlePickedUpProjectileWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReportDeadBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReportCorpseVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDroppedWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SearchAroundCovers_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAngryMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomHappyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomFriendlyMood_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M06_M06_Levelcontrol_GetGuardSuit_fc;
extern const FUNCTIONCONTROLLER M06_M06_Levelcontrol_F1_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M06_M06_Armedwalkie_savedWalkieChannelBusy;
extern u32 M06_M06_Armedwalkie_savedWalkieSpeaker;
extern u32 M06_M06_Armedwalkie_savedGuardWeapon;
extern u32 M06_M06_Armedwalkie_savedGuardSuit;

const FUNCTIONCONTROLLER M06_M06_Armedwalkie_ActivateObjectsAtPosition_fc;
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_IsPointInRoom_fc;
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_EnterIdle_fc;
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_PlayWalkieSpeech_fc;
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_root_run_fc;
const STATECONTROLLER M06_M06_Armedwalkie_root;
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_PickUpWalkieState_run_fc;
const STATECONTROLLER M06_M06_Armedwalkie_PickUpWalkieState;
f32 M06_M06_Armedwalkie_ActivateObjectsAtPosition(ScriptState *pSS);
f32 M06_M06_Armedwalkie_root_enter(ScriptState *pSS);
void M06_M06_Armedwalkie_Imports(ScriptState *pSS);
f32 M06_M06_Armedwalkie_IsPointInRoom(ScriptState *pSS);
void M06_M06_Armedwalkie_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Armedwalkie_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Armedwalkie_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Armedwalkie_on_m06_walkiespeechref(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Armedwalkie_on_msg_soundnotifystopped(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Armedwalkie_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Armedwalkie_EnterIdle(ScriptState *pSS);
f32 M06_M06_Armedwalkie_AdjustSoundPerceptionLevel(ScriptState *pSS);
f32 M06_M06_Armedwalkie_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M06_M06_Armedwalkie_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Armedwalkie_PlayWalkieSpeech(ScriptState *pSS);
f32 M06_M06_Armedwalkie_root_run(ScriptState *pSS);
void M06_M06_Armedwalkie_StaticImports(ScriptState *pSS);
void M06_M06_Armedwalkie_Initialize(void);
f32 M06_M06_Armedwalkie_PickUpWalkieState_run(ScriptState *pSS);
void M06_M06_Armedwalkie_UnpackResources(ScriptState *pSS);
void M06_M06_Armedwalkie_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Armedwalkie_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M06_M06_Armedwalkie_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_fc,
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Human_SetRandomMood_fc,
    &Alllevels_Human_SetRandomFriendlyMood_fc,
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
    &Alllevels_Human_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Human_ReactToDroppedWeapon_fc,
    &Alllevels_Human_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Human_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &Alllevels_Human_ReportDeadBody_fc,
    &Alllevels_Human_ReportCorpseVisible_fc,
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
    &Alllevels_Armed_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc,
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
    &Alllevels_Civilian_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Civilian_ReactToPerceivedEvent_fc,
    &Alllevels_Civilian_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Civilian_InvestigateDistractionSound_fc,
    &Alllevels_Armed_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Armed_SetThreatAndObjectResponseStates_fc,
    &Alllevels_Armed_AfterInterestResponse_fc,
    &M06_M06_Armedwalkie_IsPointInRoom_fc,
};
static const STATECONTROLLER *const M06_M06_Armedwalkie_virtual_states[] = {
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
    &Alllevels_Civilian_KeyholeReactionState,
    &Alllevels_Civilian_RunToDisturbanceState,
    &Alllevels_Civilian_PerceptionReactionState,
    &Alllevels_Civilian_ThreatReactionState,
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
};
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_ActivateObjectsAtPosition_fc = { M06_M06_Armedwalkie_ActivateObjectsAtPosition, sizeof(M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame), SC_LOCALS_SIZE(M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame, nr), 0 };
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_root_enter_fc = { M06_M06_Armedwalkie_root_enter, sizeof(M06_M06_Armedwalkie_root_enter_Frame), SC_LOCALS_SIZE(M06_M06_Armedwalkie_root_enter_Frame, guardSuit), 0 };
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_IsPointInRoom_fc = { M06_M06_Armedwalkie_IsPointInRoom, sizeof(M06_M06_Armedwalkie_IsPointInRoom_Frame), SC_LOCALS_SIZE(M06_M06_Armedwalkie_IsPointInRoom_Frame, index), 0 };
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_EnterIdle_fc = { M06_M06_Armedwalkie_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_fc = { M06_M06_Armedwalkie_AdjustSoundPerceptionLevel, sizeof(M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_Frame), SC_LOCALS_SIZE(M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_Frame, unknown47), 0 };
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_fc = { M06_M06_Armedwalkie_AdjustFinalPerceptionLevel, sizeof(M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_Frame), SC_LOCALS_SIZE(M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_Frame, unknown4F), 0 };
static unsigned short M06_M06_Armedwalkie_PlayWalkieSpeech_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M06_M06_Armedwalkie_PlayWalkieSpeech_Frame, speech), SC_MEMBER_END(M06_M06_Armedwalkie_PlayWalkieSpeech_Frame, speech), FIXUP_END };
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_PlayWalkieSpeech_fc = { M06_M06_Armedwalkie_PlayWalkieSpeech, sizeof(M06_M06_Armedwalkie_PlayWalkieSpeech_Frame), 0, M06_M06_Armedwalkie_PlayWalkieSpeech_fc_strings };
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_root_run_fc = { M06_M06_Armedwalkie_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Armedwalkie_PickUpWalkieState_run_fc = { M06_M06_Armedwalkie_PickUpWalkieState_run, sizeof(M06_M06_Armedwalkie_PickUpWalkieState_run_Frame), SC_LOCALS_SIZE(M06_M06_Armedwalkie_PickUpWalkieState_run_Frame, unknown17), 0 };
const STATECONTROLLER M06_M06_Armedwalkie_root = { &M06_M06_Armedwalkie_root_run_fc, &M06_M06_Armedwalkie_root_enter_fc, 0, 0, M06_M06_Armedwalkie_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M06_M06_Armedwalkie_PickUpWalkieState = { &M06_M06_Armedwalkie_PickUpWalkieState_run_fc, 0, 0, 0, M06_M06_Armedwalkie_functions, 2, 6, &M06_M06_Armedwalkie_root, 0 };
static const SCRIPTIMPORT M06_M06_Armedwalkie_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M06_M06_Armedwalkie_savedWalkieChannelBusy;
extern u32 M06_M06_Armedwalkie_savedWalkieSpeaker;
extern u32 M06_M06_Armedwalkie_savedGuardSuit;
extern u32 M06_M06_Armedwalkie_savedGuardWeapon;
static const SAVEGAMESTATICS M06_M06_Armedwalkie_statics[] = { { SGST_RAW, sizeof(M06_M06_Armedwalkie_savedWalkieChannelBusy), &M06_M06_Armedwalkie_savedWalkieChannelBusy }, { SGST_RAW, sizeof(M06_M06_Armedwalkie_savedWalkieSpeaker), &M06_M06_Armedwalkie_savedWalkieSpeaker }, { SGST_RAW, sizeof(M06_M06_Armedwalkie_savedGuardSuit), &M06_M06_Armedwalkie_savedGuardSuit }, { SGST_RAW, sizeof(M06_M06_Armedwalkie_savedGuardWeapon), &M06_M06_Armedwalkie_savedGuardWeapon }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Armedwalkie = {
    "M06_M06_Armedwalkie",
    sizeof(M06_M06_Armedwalkie_Variables),
    sizeof(M06_M06_Armedwalkie_StateVariables),
    &M06_M06_Armedwalkie_root,
    &__ob_script_Alllevels_Armed,
    M06_M06_Armedwalkie_virtual_states,
    M06_M06_Armedwalkie_ProcessMessage,
    M06_M06_Armedwalkie_Initialize,
    M06_M06_Armedwalkie_statics,
    M06_M06_Armedwalkie_Imports,
    M06_M06_Armedwalkie_StaticImports,
    M06_M06_Armedwalkie_UnpackResources,
    M06_M06_Armedwalkie_UnpackStaticResources,
    M06_M06_Armedwalkie_properties
};

f32 M06_M06_Armedwalkie_ActivateObjectsAtPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame *frame;
    const volatile M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame *vframe;
    s16 nr2;
    M06_M06_Armedwalkie_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame *)pFrame;
    vframe = (const volatile M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nr = 0;
        for (;;) {
        case 2:
        case 5:
            nr2 = (s16)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(pScriptVariables->activationList)) {
                return __ob_rt_return(pSS);
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->activationList, (s32)(s16)vframe->nr);
            ScriptImports.Zgeom__Setposition(vframe->ref, vframe->x, vframe->y, vframe->z);
            SF.SendCommand(ScriptImports.Zlist__Getref(pScriptVariables->activationList, (s32)(s16)vframe->nr), MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M06_M06_Levelcontrol_F1_Frame M06_M06_Levelcontrol_F1;
    M06_M06_Levelcontrol_GetGuardSuit_Frame M06_M06_Levelcontrol_GetGuardSuit;
} M06_M06_Armedwalkie_root_enter_Children;

f32 M06_M06_Armedwalkie_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 value;
    } LevelValueArguments;
    enum { ChildFrameSize = sizeof(M06_M06_Armedwalkie_root_enter_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Armedwalkie_root_enter_Frame *frame = (M06_M06_Armedwalkie_root_enter_Frame *)pFrame;
    volatile M06_M06_Armedwalkie_root_enter_Frame *entry = (volatile M06_M06_Armedwalkie_root_enter_Frame *)pFrame;
    M06_M06_Armedwalkie_Variables *walkie = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        walkie->mirrorTalk = 0;
        walkie->insideRoom = 0;
        walkie->carriesWalkie = 1;
        walkie->talkClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Talk_Walkie");
        if (walkie->walkieItem != 0) {
            walkie->carriesWalkie = 1;
        }
        frame->levelControl =
            SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m06.m06_levelcontrol");
        return __ob_rt_alien_call(pSS, entry->levelControl, pFrame, 3, &M06_M06_Levelcontrol_F1_fc);
    case 3:
        frame->guardSuit = ((volatile LevelValueArguments *)pFrame->m_pNextVariables)->value;
        M06_M06_Armedwalkie_savedGuardSuit = entry->guardSuit;
        return __ob_rt_alien_call(pSS, entry->levelControl, pFrame, 4, &M06_M06_Levelcontrol_GetGuardSuit_fc);
    case 4:
        frame->guardWeapon = ((volatile LevelValueArguments *)pFrame->m_pNextVariables)->value;
        M06_M06_Armedwalkie_savedGuardWeapon = entry->guardWeapon;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Armedwalkie_Imports(ScriptState *pSS) {
    M06_M06_Armedwalkie_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->walkieItem, sizeof(pScriptVariables->walkieItem));
    SF.Input(&pScriptVariables->channel, sizeof(pScriptVariables->channel));
    SF.Input(&pScriptVariables->activationList, sizeof(pScriptVariables->activationList));
    SF.Input(&pScriptVariables->roomAreas, sizeof(pScriptVariables->roomAreas));
}

f32 M06_M06_Armedwalkie_IsPointInRoom(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M06_M06_Armedwalkie_Variables *variables = pSS->m_pScriptVariables;
    M06_M06_Armedwalkie_IsPointInRoom_Frame *frame = (M06_M06_Armedwalkie_IsPointInRoom_Frame *)pFrame;
    const volatile M06_M06_Armedwalkie_IsPointInRoom_Frame *saved = (const volatile M06_M06_Armedwalkie_IsPointInRoom_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->index = 0;
        for (;;) {
        case 2:
        case 4:
            if (saved->index >= ScriptImports.Zlist__Getcount(variables->roomAreas)) {
                break;
            }
            frame->ref = ScriptImports.Zlist__Getref(variables->roomAreas, saved->index);
            if (ScriptImports.Zgeom__Checkworldpointinside(saved->ref, &frame->point)) {
                frame->inRoomArea = 1;
finish:
                return __ob_rt_return(pSS);
            }
        case 3:
            frame->index = saved->index + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->inRoomArea = 0;
        goto finish;
    }
    return __ob_rt_return(pSS);
}

void M06_M06_Armedwalkie_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    s32 hitLink;
    void (*process)(ScriptState *, u16, void *);

    callFrame = SF.Alloc(sizeof(M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->idamagetype == 1) && ((hitLink = payload->ihitlink, (((u32)(hitLink - 1) < 2U) != 0)) || (hitLink == 4) || (hitLink == 3))) {
        {
            M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame *args = (M06_M06_Armedwalkie_ActivateObjectsAtPosition_Frame *)callFrame;
            args->x = payload->vhitlocationx;
            args->y = payload->vhitlocationy;
            args->z = payload->vhitlocationz;
        }
        __ob_rt_call(pSS, &callFrame->header, 8, &M06_M06_Armedwalkie_ActivateObjectsAtPosition_fc);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_8:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_8;
        }
    }
    SF.Free(callFrame);
}

void M06_M06_Armedwalkie_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Armedwalkie_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideRoom = 1;
}

void M06_M06_Armedwalkie_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Armedwalkie_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideRoom = 0;
}

void M06_M06_Armedwalkie_on_m06_walkiespeechref(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m06_walkiespeechref_Payload *payload = pData;
    ((M06_M06_Armedwalkie_Variables *)pSS->m_pScriptVariables)->activeSpeechId = payload->activeSpeechId;
}

void M06_M06_Armedwalkie_on_msg_soundnotifystopped(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_msg_soundnotifystopped_Payload *payload = pData;

    if (payload->sound == ((M06_M06_Armedwalkie_Variables *)pSS->m_pScriptVariables)->activeSpeechId) {
        M06_M06_Armedwalkie_savedWalkieChannelBusy = 0;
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

void M06_M06_Armedwalkie_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if (payload->type != ePerceptionType_CorpseVisible) {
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

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Armedwalkie_EnterIdle_Children;

f32 M06_M06_Armedwalkie_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M06_M06_Armedwalkie_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Armedwalkie_EnterIdle_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Armedwalkie_EnterIdle_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->walkieItem) != pSS->m_rThis && (pScriptVariables->walkieFlags & 2)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Armedwalkie_PickUpWalkieState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armed_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Armedwalkie_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    M06_M06_Armedwalkie_IsPointInRoom_Frame *next;
    LocalVarEntry *pFrame;
    M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_Frame *vframe;
    LocalVarEntry *child;
    M06_M06_Armedwalkie_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Armedwalkie_IsPointInRoom_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Armedwalkie_IsPointInRoom_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.type != ePerceptionType_Sound_FootStep) {
            next = (M06_M06_Armedwalkie_IsPointInRoom_Frame *)pFrame->m_pNextVariables;
            *(s32 *)&next->point.x = *(volatile s32 *)&frame->perception.pos.x;
            *(s32 *)&next->point.y = *(volatile s32 *)&frame->perception.pos.y;
            *(s32 *)&next->point.z = *(volatile s32 *)&frame->perception.pos.z;
            __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_IsPointInRoom_fc);
            return SC_CONTINUE;
        }
store_perception_level:
        frame->result = vframe->level;
        break;
    case 2:
        frame->inRoomArea = (frame->inRoomArea & ~1) | (((u8)((volatile M06_M06_Armedwalkie_IsPointInRoom_Frame *)pFrame->m_pNextVariables)->inRoomArea) & 1);
        if (!(vframe->inRoomArea & 1)) {
            if (vframe->perception.source != Alllevels_Perceptionconverter_savedHitman) {
                frame->result = 0;
                break;
            }
            if (!(pScriptVariables->walkieFlags & 1) && ScriptImports.Silevelcontrol__Getcurrentzone() != 0x10) {
                frame->result = 0;
            } else {
                goto store_perception_level;
            }
        } else {
            goto store_perception_level;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Armedwalkie_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    typedef struct {
        u8 inRoomArea : 1;
        u8 : 7;
    } RoomResult;
    typedef struct {
        LocalVarEntry header;
        u32 response;
        u32 perceptionFlags;
        u32 responseFlags;
        u32 proposedResponse;
        ScriptPerception perception;
        RoomResult room;
        u8 padding[3];
    } WalkiePerceptionFrame;
    typedef char check_walkie_perception_frame[(sizeof(void *) != 4 || sizeof(WalkiePerceptionFrame) == 0x50) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M06_M06_Armedwalkie_IsPointInRoom_Frame),
        RoomZone = 0x10 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M06_M06_Armedwalkie_Variables *variables = pSS->m_pScriptVariables;
    WalkiePerceptionFrame *frame = (WalkiePerceptionFrame *)pFrame;
    volatile WalkiePerceptionFrame *arguments = frame;
    LocalVarEntry *allocated;
    RoomResult *room;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (arguments->perception.type == ePerceptionType_HitmanVisible && variables->perception.level != eInterestlevel_Threatening) {
            if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == M06_M06_Armedwalkie_savedGuardSuit && ScriptImports.Silevelcontrol__Getcurrenthitmanweapontemplate() == M06_M06_Armedwalkie_savedGuardWeapon) {
                frame->response = 0;
                break;
            }
        }
        ((M06_M06_Armedwalkie_IsPointInRoom_Frame *)pFrame->m_pNextVariables)->point = arguments->perception.pos;
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_IsPointInRoom_fc);
        return SC_CONTINUE;
    case 2:
        room = &frame->room;
        room->inRoomArea = ((volatile M06_M06_Armedwalkie_IsPointInRoom_Frame *)pFrame->m_pNextVariables)->inRoomArea;
        if (arguments->room.inRoomArea || (arguments->perception.source == Alllevels_Perceptionconverter_savedHitman && (variables->insideRoom || ScriptImports.Silevelcontrol__Getcurrentzone() == RoomZone))) {
            frame->response = arguments->proposedResponse;
        } else {
            frame->response = 0;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Armedwalkie_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideroomleave:
        M06_M06_Armedwalkie_on_checkinsideroomleave(pSS, msg, pData);
        return;
    case MSG_checkinsideroomenter:
        M06_M06_Armedwalkie_on_checkinsideroomenter(pSS, msg, pData);
        return;
    case MSG_m06_walkiespeechref:
        M06_M06_Armedwalkie_on_m06_walkiespeechref(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M06_M06_Armedwalkie_on_actordamage(pSS, msg, pData);
        return;
    case MSG_perception:
        M06_M06_Armedwalkie_on_perception(pSS, msg, pData);
        return;
    case MSG_msg_soundnotifystopped:
        M06_M06_Armedwalkie_on_msg_soundnotifystopped(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    LocalVarEntry header;
} M06_M06_Armedwalkie_PlayWalkieSpeech_Children;

f32 M06_M06_Armedwalkie_PlayWalkieSpeech(ScriptState *pSS) {
    typedef struct {
        u32 speaker;
        u32 walkieItem;
        s32 channel;
        const char *speech;
    } WalkieSpeechPacket;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        struct {
            u8 waitForFinish : 1;
            u8 : 7;
        } flags;
        u8 pad19[3];
        const char *speech;
    } WalkieFrame;
    typedef char check_walkie_frame[(sizeof(void *) != 4 ||
                                        (SC_MEMBER_OFFSET(WalkieFrame, flags) == 0x18 &&
                                            SC_MEMBER_OFFSET(WalkieFrame, speech) == 0x1C))
            ? 1
            : -1];
    typedef union {
        s32 word;
        struct {
            u32 pad0 : 22;
            u32 walkieReady : 1;
            u32 pad23 : 9;
        } bits;
    } WalkieFlagWord;
    typedef struct {
        u8 pad0[SC_MEMBER_OFFSET(M06_M06_Armedwalkie_Variables, actorFlags)];
        WalkieFlagWord actorFlags;
        u8 pad180[SC_MEMBER_OFFSET(M06_M06_Armedwalkie_Variables, activeSpeechId) - SC_MEMBER_OFFSET(M06_M06_Armedwalkie_Variables, seatIndex)];
        s32 speechResult;
        u8 pad194[SC_MEMBER_OFFSET(M06_M06_Armedwalkie_Variables, walkieFlags) - SC_MEMBER_OFFSET(M06_M06_Armedwalkie_Variables, lastAttackTime)];
        union {
            s32 bits;
            u8 raw[4];
        } walkieFlags;
        REF walkieItem;
        anim walkieAnim;
        u8 pad2AA[SC_MEMBER_OFFSET(M06_M06_Armedwalkie_Variables, channel) - SC_MEMBER_OFFSET(M06_M06_Armedwalkie_Variables, unknown2AA)];
        s32 channel;
    } WalkieVars;
    typedef char check_walkie_vars[(sizeof(void *) != 4 ||
                                       (SC_MEMBER_OFFSET(WalkieVars, actorFlags) == 0x17C &&
                                           SC_MEMBER_OFFSET(WalkieVars, speechResult) == 0x190 &&
                                           SC_MEMBER_OFFSET(WalkieVars, walkieFlags) == 0x2A0 &&
                                           SC_MEMBER_OFFSET(WalkieVars, walkieItem) == 0x2A4 &&
                                           SC_MEMBER_OFFSET(WalkieVars, walkieAnim) == 0x2A8 &&
                                           SC_MEMBER_OFFSET(WalkieVars, channel) == 0x2B4))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15;
        anim clip;
    } WalkieAnimArgs;
    enum { ChildFrameSize = sizeof(M06_M06_Armedwalkie_PlayWalkieSpeech_Children) };

    WalkieSpeechPacket packet;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WalkieVars *variables = (WalkieVars *)pSS->m_pScriptVariables;
    WalkieFrame *frame = (WalkieFrame *)pFrame;
    volatile WalkieFrame *vframe = (volatile WalkieFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = 7;
    case 1:
        if (ScriptImports.Item__Getowner(variables->walkieItem) == pSS->m_rThis) {
        case 2:
            if ((M06_M06_Armedwalkie_savedWalkieChannelBusy != 0 || !(variables->actorFlags.word & 0x400000)) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
            {
                M06_M06_Armedwalkie_savedWalkieChannelBusy = 1;
                ((volatile WalkieAnimArgs *)pFrame->m_pNextVariables)->clip = variables->walkieAnim;
                M06_M06_Armedwalkie_savedWalkieSpeaker = pSS->m_rThis;
                ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables)->mirror = (u8)((variables->walkieFlags.bits >> 2) & 1);
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
            return SC_CONTINUE;
        }
        goto cleanup_wait;
    case 3:
        variables->actorFlags.bits.walkieReady = 0;
        packet.speaker = pSS->m_rThis;
        packet.speech = vframe->speech;
        packet.walkieItem = variables->walkieItem;
        packet.channel = variables->channel;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_playwalkiespeech, &packet, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        if (!vframe->flags.waitForFinish || variables->speechResult == 0) {
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
            return SC_CONTINUE;
        }
    case 5:
        if (!(variables->actorFlags.word & 0x400000) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 5;
            return SC_YIELD;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 6:
cleanup_wait:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (M06_M06_Armedwalkie_savedWalkieSpeaker == pSS->m_rThis) {
            M06_M06_Armedwalkie_savedWalkieChannelBusy = 0;
        }
        frame->result = variables->speechResult;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Armedwalkie_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M06_M06_Armedwalkie_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_root_enter_fc);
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

void M06_M06_Armedwalkie_StaticImports(ScriptState *pSS) {
}

void M06_M06_Armedwalkie_Initialize(void) {
    M06_M06_Armedwalkie_savedWalkieChannelBusy = 0;
}

typedef union {
    Alllevels_Human_WalkToAndPickUpItemWithLeftHand_Frame Alllevels_Human_WalkToAndPickUpItemWithLeftHand;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Armedwalkie_PickUpWalkieState_run_Children;

f32 M06_M06_Armedwalkie_PickUpWalkieState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Armedwalkie_PickUpWalkieState_run_Frame *frame;
    volatile M06_M06_Armedwalkie_PickUpWalkieState_run_Frame *vframe;
    LocalVarEntry *child;
    sptr idleState;
    M06_M06_Armedwalkie_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Armedwalkie_PickUpWalkieState_run_Frame *)pFrame;
    vframe = (volatile M06_M06_Armedwalkie_PickUpWalkieState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Armedwalkie_PickUpWalkieState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Armedwalkie_PickUpWalkieState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_WalkToAndPickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->walkieItem;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_WalkToAndPickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 2:
        vframe->carriesWalkie = (frame->carriesWalkie & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_WalkToAndPickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        idleState = ((sptr)pScriptVariables->idleState);
        pScriptVariables->carriesWalkie = frame->carriesWalkie;
        if (idleState != 0) {
            *(sptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

void M06_M06_Armedwalkie_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Armedwalkie_UnpackStaticResources(ScriptState *pSS) {
}
