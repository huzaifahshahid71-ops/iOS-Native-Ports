#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Armed.h"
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_PullItemsFromPockets_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_root_enter_fc;
extern const STATECONTROLLER Alllevels_Civilian_RunToDisturbanceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Civilian_KeyholeReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_WarnAboutTrespassing_fc;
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
extern const SCRIPTCREATOR __ob_script_Alllevels_Civilian;
extern const STATECONTROLLER Alllevels_Civilian_root;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ChooseIdleStateFromPathFollower_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_DrawWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayScaredStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayTenseStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartHuntingTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterCarSeat_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReserveCarSeatAndEnter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_FaceTargetAndSpeak_fc;
extern const STATECONTROLLER Alllevels_Human_ReactToBrokenLightState;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnByAngle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceDirection_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_CopyActorToReference_fc;
extern const STATECONTROLLER Alllevels_Human_UnconsciousState;
extern const STATECONTROLLER Alllevels_Human_ZombieState;
extern const STATECONTROLLER Alllevels_Human_RagdollWaitState;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit27_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSoundPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Basefunc_savedCoverList;
extern u32 Alllevels_Civilian_savedTrespassWarner;
extern anim Alllevels_Human_savedAnim_Patrol_UB_Stand_Guard;
extern anim Alllevels_Human_savedAnim_Ambient_02_Startle;
extern anim Alllevels_Human_savedAnim_Movement_Walk_Left;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponAndPullItems_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_PickUpDroppedWeaponState_run_fc;
const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_root_run_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_FightFromCoverState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_FightFromCoverState_run_fc;
const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
const STATECONTROLLER Alllevels_Armed_root;
const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterAfterCombatState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterAfterCombatState_run_fc;
const STATECONTROLLER Alllevels_Armed_HolsterAfterCombatState;
const FUNCTIONCONTROLLER Alllevels_Armed_InterestResponseState_run_fc;
const STATECONTROLLER Alllevels_Armed_InterestResponseState;
f32 Alllevels_Armed_HolsterWeaponAndPullItems(ScriptState *pSS);
f32 Alllevels_Armed_root_enter(ScriptState *pSS);
f32 Alllevels_Armed_PickUpDroppedWeaponState_run(ScriptState *pSS);
f32 Alllevels_Armed_WarnAboutTrespassing(ScriptState *pSS);
void Alllevels_Armed_Imports(ScriptState *pSS);
f32 Alllevels_Armed_HolsterWeaponBeforeHiding(ScriptState *pSS);
f32 Alllevels_Armed_EnterIdle(ScriptState *pSS);
f32 Alllevels_Armed_HolsterWeaponBeforeMovingToHide(ScriptState *pSS);
f32 Alllevels_Armed_RecoverFromUnconsciousness(ScriptState *pSS);
f32 Alllevels_Armed_root_run(ScriptState *pSS);
f32 Alllevels_Armed_FightFromCoverState_destroy(ScriptState *pSS);
f32 Alllevels_Armed_FightFromCoverState_run(ScriptState *pSS);
void Alllevels_Armed_StaticImports(ScriptState *pSS);
void Alllevels_Armed_Initialize(void);
f32 Alllevels_Armed_SetThreatAndObjectResponseStates(ScriptState *pSS);
f32 Alllevels_Armed_AfterInterestResponse(ScriptState *pSS);
f32 Alllevels_Armed_HolsterAfterCombatState_enter(ScriptState *pSS);
f32 Alllevels_Armed_HolsterAfterCombatState_run(ScriptState *pSS);
f32 Alllevels_Armed_InterestResponseState_run(ScriptState *pSS);
void Alllevels_Armed_UnpackResources(ScriptState *pSS);
void Alllevels_Armed_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Armed_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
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
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const Alllevels_Armed_virtual_states[] = {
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
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponAndPullItems_fc = { Alllevels_Armed_HolsterWeaponAndPullItems, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc = { Alllevels_Armed_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_PickUpDroppedWeaponState_run_fc = { Alllevels_Armed_PickUpDroppedWeaponState_run, sizeof(Alllevels_Armed_PickUpDroppedWeaponState_run_Frame), SC_LOCALS_SIZE(Alllevels_Armed_PickUpDroppedWeaponState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc = { Alllevels_Armed_WarnAboutTrespassing, sizeof(Alllevels_Armed_WarnAboutTrespassing_Frame), SC_LOCALS_SIZE(Alllevels_Armed_WarnAboutTrespassing_Frame, trespassFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc = { Alllevels_Armed_HolsterWeaponBeforeHiding, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc = { Alllevels_Armed_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc = { Alllevels_Armed_HolsterWeaponBeforeMovingToHide, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc = { Alllevels_Armed_RecoverFromUnconsciousness, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_root_run_fc = { Alllevels_Armed_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_FightFromCoverState_destroy_fc = { Alllevels_Armed_FightFromCoverState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_FightFromCoverState_run_fc = { Alllevels_Armed_FightFromCoverState_run, sizeof(Alllevels_Armed_FightFromCoverState_run_Frame), SC_LOCALS_SIZE(Alllevels_Armed_FightFromCoverState_run_Frame, turnedFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc = { Alllevels_Armed_SetThreatAndObjectResponseStates, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc = { Alllevels_Armed_AfterInterestResponse, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterAfterCombatState_enter_fc = { Alllevels_Armed_HolsterAfterCombatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_HolsterAfterCombatState_run_fc = { Alllevels_Armed_HolsterAfterCombatState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armed_InterestResponseState_run_fc = { Alllevels_Armed_InterestResponseState_run, sizeof(Alllevels_Armed_InterestResponseState_run_Frame), SC_LOCALS_SIZE(Alllevels_Armed_InterestResponseState_run_Frame, unknown17), 0 };
const STATECONTROLLER Alllevels_Armed_root = { &Alllevels_Armed_root_run_fc, &Alllevels_Armed_root_enter_fc, 0, 0, Alllevels_Armed_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState = { &Alllevels_Armed_PickUpDroppedWeaponState_run_fc, 0, 0, 0, Alllevels_Armed_functions, 2, 5, &Alllevels_Armed_root, 0 };
const STATECONTROLLER Alllevels_Armed_FightFromCoverState = { &Alllevels_Armed_FightFromCoverState_run_fc, 0, &Alllevels_Armed_FightFromCoverState_destroy_fc, 0, Alllevels_Armed_functions, 2, 5, &Alllevels_Armed_root, 0 };
const STATECONTROLLER Alllevels_Armed_HolsterAfterCombatState = { &Alllevels_Armed_HolsterAfterCombatState_run_fc, &Alllevels_Armed_HolsterAfterCombatState_enter_fc, 0, 0, Alllevels_Armed_functions, 2, 5, &Alllevels_Armed_root, 0 };
const STATECONTROLLER Alllevels_Armed_InterestResponseState = { &Alllevels_Armed_InterestResponseState_run_fc, 0, 0, 0, Alllevels_Armed_functions, 2, 5, &Alllevels_Armed_root, 0 };
static const SCRIPTIMPORT Alllevels_Armed_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Armed_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Armed = {
    "Alllevels_Armed",
    sizeof(Alllevels_Armed_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &Alllevels_Armed_root,
    &__ob_script_Alllevels_Civilian,
    Alllevels_Armed_virtual_states,
    0,
    Alllevels_Armed_Initialize,
    Alllevels_Armed_statics,
    Alllevels_Armed_Imports,
    Alllevels_Armed_StaticImports,
    Alllevels_Armed_UnpackResources,
    Alllevels_Armed_UnpackStaticResources,
    Alllevels_Armed_properties
};


typedef union {
    LocalVarEntry header;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
} Alllevels_Armed_HolsterWeaponAndPullItems_Children;

f32 Alllevels_Armed_HolsterWeaponAndPullItems(ScriptState *pSS) {
    volatile Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Armed_HolsterWeaponAndPullItems_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Armed_HolsterWeaponAndPullItems_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
        next->flag = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call_any(pSS, pFrame, 3, &Alllevels_Civilian_PullItemsFromPockets_fc);
        return SC_CONTINUE;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Civilian_ChooseIdleStateFromPathFollower_Frame Alllevels_Civilian_ChooseIdleStateFromPathFollower;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_LoadWeaponSettings_Frame Alllevels_Human_LoadWeaponSettings;
} Alllevels_Armed_root_enter_Children;

f32 Alllevels_Armed_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 : 8;
        u8 : 1;
        u8 useCivilianPerception : 1;
        u8 : 6;
        u16 padding0;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, civFlags) - SC_MEMBER_OFFSET(Alllevels_Armed_Variables, lastVisualFlags)];
        u8 : 2;
        u8 respondToTrespass : 1;
        u8 : 5;
        u8 padding270[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, warnedDress) - (SC_MEMBER_OFFSET(Alllevels_Armed_Variables, civFlags) + 0x1)];
        u8 beforeArmedFlags[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, armedFlags) - SC_MEMBER_OFFSET(Alllevels_Armed_Variables, warnedDress)];
        u8 useArmedResponse : 1;
        u8 : 7;
        u8 padding290[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, closeTargetDistance) - (SC_MEMBER_OFFSET(Alllevels_Armed_Variables, armedFlags) + 0x1)];
        f32 closeTargetDistance;
        REF startingWeapon;
        eWeaponProfile weaponProfile;
    } ArmedVariables;
    enum { EnableRadio = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    ArmedVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(Alllevels_Armed_root_enter_Children));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Armed_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2: {
        REF weapon = variables->startingWeapon;
        if (weapon == 0) {
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ChooseIdleStateFromPathFollower_fc);
            return SC_CONTINUE;
        }
        ScriptImports.Zhm3Actor__Setweapontemplate(pSS->m_rThis, weapon);
        {
            volatile Alllevels_Human_LoadWeaponSettings_Frame *args = (volatile Alllevels_Human_LoadWeaponSettings_Frame *)pFrame->m_pNextVariables;
            args->weaponTemplate = variables->startingWeapon;
            args->profile = variables->weaponProfile;
        }
        ((volatile Alllevels_Human_LoadWeaponSettings_Frame *)pFrame->m_pNextVariables)->optionFlags |= EnableRadio;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_LoadWeaponSettings_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 6:
        if (variables->useArmedResponse) {
            variables->useCivilianPerception = 0;
            variables->respondToTrespass = 1;
        }
        variables->closeTargetDistance = 1000.0f;
        break;
    case 4:
        if (ScriptImports.Zhm3Actor__Currentweaponcanbeholstered(pSS->m_rThis) == 0) {
            ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Armed_SetThreatAndObjectResponseStates_fc);
        return SC_CONTINUE;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
typedef union {
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} Alllevels_Armed_PickUpDroppedWeaponState_run_Children;

f32 Alllevels_Armed_PickUpDroppedWeaponState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    Alllevels_Armed_PickUpDroppedWeaponState_run_Frame *frame;
    volatile Alllevels_Armed_PickUpDroppedWeaponState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Armed_PickUpDroppedWeaponState_run_Children);
    u16 inputSize;
    Alllevels_Armed_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Armed_PickUpDroppedWeaponState_run_Frame *)pFrame;
    vframe = (volatile Alllevels_Armed_PickUpDroppedWeaponState_run_Frame *)pFrame;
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
        if (!(pScriptVariables->status & BASEFUNC_STATUS_IS_ARMED)) {
            frame->weapon = ScriptImports.Zhm3Actor__Getweapon(pSS->m_rThis);
            if (vframe->weapon != 0) {
                frame->owner = ScriptImports.Item__Getowner(vframe->weapon);
                if (vframe->owner == 0) {
                    if (ScriptImports.Scene__Getdistancebetweenobjects(vframe->weapon, pSS->m_rThis) < 500.0f) {
                        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = vframe->weapon;
                        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
                        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
                        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
                        return SC_CONTINUE;
                    }
                }
            }
        }
enter_idle:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 4, virtualFunction);
        return SC_CONTINUE;
    case 2:
        vframe->turnResult = (frame->turnResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PickUpItemWithRightHand_Frame *)pFrame->m_pNextVariables)->item = vframe->weapon;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnResult = (frame->turnResult & ~2) | (((volatile Alllevels_Human_PickUpItemWithRightHand_Frame *)pFrame->m_pNextVariables)->result << 1);
        pScriptVariables->isArmed = 1;
        goto enter_idle;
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
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Civilian_WarnAboutTrespassing_Frame Alllevels_Civilian_WarnAboutTrespassing;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_FaceTargetAndSpeak_Frame Alllevels_Human_FaceTargetAndSpeak;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit27;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry noArguments;
    ScriptSendPerceptionFrame sendPerception;
} Alllevels_Armed_WarnAboutTrespassing_Children;

f32 Alllevels_Armed_WarnAboutTrespassing(ScriptState *pSS) {
    /* Big enough for every frame it calls (WarnAboutTrespassing_Children). */
    enum { MinimumChildFrame = sizeof(Alllevels_Armed_WarnAboutTrespassing_Children),
        Play = 1,
        MaximumWarnings = 3 };
    enum { EnterIdle = 3,
        WalkToLocationSlot = 20,
        RunToLocationSlot = 26,
        SpeakWarning = 166 };
    Alllevels_Armed_WarnAboutTrespassing_Frame *pFrame;
    Alllevels_Armed_Variables *variables;
    const FUNCTIONCONTROLLER *const *controllers;
    u16 frameSize = MinimumChildFrame;
    u16 requiredSize;
    LocalVarEntry *child;
    u32 *const trespassAlert = (u32 *)&Alllevels_Civilian_savedTrespassWarner;

    pFrame = (Alllevels_Armed_WarnAboutTrespassing_Frame *)__ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        controllers = pSS->m_pFunctionsVirtualTable;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        requiredSize = controllers[WalkToLocationSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = controllers[EnterIdle]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = controllers[RunToLocationSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = controllers[SpeakWarning]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->header.m_pNextVariables = child;
        if (child == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = frameSize;
        pFrame->header.m_lExitFunctionIndex = 34;
    case 1:
        if (!variables->useArmedResponse) {
            ((Alllevels_Civilian_WarnAboutTrespassing_Frame *)pFrame->header.m_pNextVariables)->perception = pFrame->perception;
            __ob_rt_call(pSS, &pFrame->header, 2, &Alllevels_Civilian_WarnAboutTrespassing_fc);
            return SC_CONTINUE;
        } else {
            if (((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.source == variables->warnedSource &&
                ((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.dress == variables->warnedDress) {
                variables->repeatedTrespasses++;
            } else {
                variables->warnedSource = ((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.source;
                variables->warnedDress = ((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.dress;
                variables->repeatedTrespasses = 0;
            }
            pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
            if (variables->repeatedTrespasses >= MaximumWarnings) {
                volatile ScriptPerceptionArguments *report = (volatile ScriptPerceptionArguments *)pFrame->header.m_pNextVariables;
                report->type = ePerceptionType_HitmanTrespasing;
                report->level = eInterestlevel_Threatening;
                report->source = Alllevels_Perceptionconverter_savedHitman;
                report->info = ePerceptionInfo_TRESPASS;
                __ob_rt_call(pSS, &pFrame->header, 3, &SendPerception_fc);
                return SC_CONTINUE;
            }
        case 3:
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->header.m_pNextVariables)->quickTurn = 0;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->header.m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, &pFrame->header, 4, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 4:
        pFrame->turnedToTrespasser = ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->header.m_pNextVariables)->result;
        if (!ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -150.0f);
            ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->header.m_pNextVariables)->targetPos = ((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.pos;
            ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->header.m_pNextVariables)->followUp = NULL;
            __ob_rt_call(pSS, &pFrame->header, 5, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_TRESPASS1, eAudioEvent_NONE);
        ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->target = ((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.source;
        ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->stopDistance = -200.0f;
        ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->followUp = NULL;
        ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->angleTol = 20.0f;
        __ob_rt_call(pSS, &pFrame->header, 6, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->walkResult = ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->header.m_pNextVariables)->result;
turnAgain:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->header.m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->header.m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, &pFrame->header, 8, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        pFrame->approachResult = ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->result;
        if (!ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->target = ((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.source;
            ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->stopDistance = -50.0f;
            ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->followUp = NULL;
            ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->angleTol = 20.0f;
            __ob_rt_call(pSS, &pFrame->header, 7, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        }
        goto turnAgain;
    case 7:
        pFrame->closeApproachResult = ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->header.m_pNextVariables)->result;
        goto turnAgain;
    case 8:
        pFrame->turnedBeforeWarning = ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->header.m_pNextVariables)->result;
        __ob_rt_call(pSS, &pFrame->header, 9, &Alllevels_Perceptionconverter_HasLastVisualKindBit27_fc);
        return SC_CONTINUE;
    case 9: {
        LocalVarEntry *result = pFrame->header.m_pNextVariables;
        pFrame->canWarn = ((Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame *)result)->result;
        if (((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->canWarn) {
            ((volatile Alllevels_Human_DrawWeapon_Frame *)result)->waitForLinkAction = 1;
            __ob_rt_call(pSS, &pFrame->header, 10, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
        *trespassAlert = 0;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)result;
            vargs->clip = Alllevels_Human_savedAnim_Patrol_UB_Stand_Guard;
            vargs->playbackMode = Play;
        }
        __ob_rt_call(pSS, &pFrame->header, 31, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        pFrame->warnings = 0;
        if (!(((const volatile Alllevels_Armed_Variables *)variables)->flags & PERCEPTION_FLAG_DISABLE_EVENT_CAMERA)) {
            volatile Alllevels_Basefunc_StartEventCamera_Frame *look = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)pFrame->header.m_pNextVariables;
            look->subject = pSS->m_rThis;
            look->type = eEventCameraType_FrontView;
            look->priority = 1;
            look->duration = 3.0f;
            look->lookAt = 0;
            __ob_rt_call_any(pSS, &pFrame->header, 11, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 11:
        ((Alllevels_Civilian_SpeakTrespassWarning_Frame *)pFrame->header.m_pNextVariables)->warning = pFrame->warnings;
        __ob_rt_call(pSS, &pFrame->header, 12, SC_VIRTUAL_FUNCTION(pSS, SpeakWarning));
        return SC_CONTINUE;
    case 12: {
        LocalVarEntry *speech = pFrame->header.m_pNextVariables;
        {
            Alllevels_Human_FaceTargetAndSpeak_Frame *args = (Alllevels_Human_FaceTargetAndSpeak_Frame *)speech;
            args->target = ((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.source;
            args->warningLevel = pFrame->warnings;
        }
        __ob_rt_call(pSS, &pFrame->header, 13, &Alllevels_Human_FaceTargetAndSpeak_fc);
        return SC_CONTINUE;
    }
    case 13:
        pFrame->warningDuration = 20.0f;
        pFrame->warningInterval = pFrame->warningDuration * 0.3333333f;
        pFrame->warningStart = ScriptImports.Engine__Gettime();
        pFrame->nextWarningTime = pFrame->warningStart + pFrame->warningInterval;
    case 14:
    case 15:
    case 29:
checkTrespass:
        if (ScriptImports.Silevelcontrol__Ishitmantrespassing()) {
            if (__ob_rt_check_timeout(pSS, 16)) {
                return 0.0f;
            }
        case 16:
            if (pFrame->nextWarningTime < ScriptImports.Engine__Gettime()) {
                if (pFrame->warnings < MaximumWarnings) {
                    pFrame->nextWarningTime = pFrame->nextWarningTime + pFrame->warningInterval;
                    pFrame->warnings++;
                    ((Alllevels_Civilian_SpeakTrespassWarning_Frame *)pFrame->header.m_pNextVariables)->warning = pFrame->warnings;
                    __ob_rt_call(pSS, &pFrame->header, 17, SC_VIRTUAL_FUNCTION(pSS, SpeakWarning));
                    return SC_CONTINUE;
                }
                {
                    volatile ScriptPerceptionArguments *report = (volatile ScriptPerceptionArguments *)pFrame->header.m_pNextVariables;
                    report->type = ePerceptionType_HitmanTrespasing;
                    report->level = eInterestlevel_Threatening;
                    report->source = Alllevels_Perceptionconverter_savedHitman;
                    report->info = ePerceptionInfo_TRESPASS;
                    __ob_rt_call(pSS, &pFrame->header, 19, &SendPerception_fc);
                    return SC_CONTINUE;
                }
            }
        case 19:
        case 20:
        case 21:
        case 28:
checkWarningTime:
            if (pFrame->nextWarningTime <= ScriptImports.Engine__Gettime()) {
                goto checkTrespass;
            }
            if (__ob_rt_check_timeout(pSS, 22)) {
                return 0.0f;
            }
        case 22:
            if (!ScriptImports.Silevelcontrol__Ishitmantrespassing()) {
                goto checkTrespass;
            }
            pFrame->hitmanDistance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
            if (300.0f < pFrame->hitmanDistance || !ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
                ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->header.m_pNextVariables)->target = 0;
                __ob_rt_call(pSS, &pFrame->header, 23, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            }
            ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, &pFrame->header, 26, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
    case 30:
    case 31:
        ((volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->header.m_pNextVariables)->flag = 1;
        __ob_rt_call(pSS, &pFrame->header, 32, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 17: {
        LocalVarEntry *speech = pFrame->header.m_pNextVariables;
        {
            Alllevels_Human_FaceTargetAndSpeak_Frame *args = (Alllevels_Human_FaceTargetAndSpeak_Frame *)speech;
            args->target = ((volatile Alllevels_Armed_WarnAboutTrespassing_Frame *)pFrame)->perception.source;
            args->warningLevel = pFrame->warnings;
        }
        __ob_rt_call(pSS, &pFrame->header, 18, &Alllevels_Human_FaceTargetAndSpeak_fc);
        return SC_CONTINUE;
    }
    case 18:
        ScriptImports.Zhm3Actor__Increasetension(pSS->m_rThis, variables->perception.level, 10.0f);
        goto checkWarningTime;
    case 23:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -150.0f);
        if (pFrame->hitmanDistance < 600.0f) {
            ((volatile Alllevels_Basefunc_WalkToLocation_Frame *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, &pFrame->header, 24, SC_VIRTUAL_FUNCTION(pSS, WalkToLocationSlot));
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Basefunc_RunToLocation_Frame *)pFrame->header.m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, &pFrame->header, 25, SC_VIRTUAL_FUNCTION(pSS, RunToLocationSlot));
        return SC_CONTINUE;
    case 24:
        pFrame->walkToHitmanResult = ((Alllevels_Basefunc_WalkToLocation_Frame *)pFrame->header.m_pNextVariables)->result;
    case 27:
waitBeforeChecking:
        pFrame->header.m_lFunctionIndex = 28;
        return 0.25f;
    case 25:
        pFrame->runToHitmanResult = ((Alllevels_Basefunc_RunToLocation_Frame *)pFrame->header.m_pNextVariables)->result;
        goto waitBeforeChecking;
    case 26:
        if (!ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, variables->idleAnimation)) {
            ((volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->header.m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            ((volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->header.m_pNextVariables)->playbackMode = Play;
            __ob_rt_call(pSS, &pFrame->header, 27, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
        goto waitBeforeChecking;
    case 32:
        __ob_rt_call(pSS, &pFrame->header, 33, SC_VIRTUAL_FUNCTION(pSS, EnterIdle));
        return SC_CONTINUE;
    case 33:
        if (__ob_rt_check_timeout(pSS, 34)) {
            return 0.0f;
        }
    case 34:
        *trespassAlert = 0;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Armed_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Armed_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->startingWeapon, sizeof(pScriptVariables->startingWeapon));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->useArmedResponse = importedValue;
    SF.Input(&pScriptVariables->importedInt29C, sizeof(pScriptVariables->importedInt29C));
}

f32 Alllevels_Armed_HolsterWeaponBeforeHiding(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Armed_Variables *pScriptVariables;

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
        if (pScriptVariables->status & BASEFUNC_STATUS_IS_ARMED) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Armed_HolsterAfterCombatState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Armed_EnterIdle_Children;

f32 Alllevels_Armed_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    u16 frameSize = sizeof(Alllevels_Armed_EnterIdle_Children);
    u32 inputSize;
    Alllevels_Armed_Variables *pScriptVariables;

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
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Armed_HolsterWeaponAndPullItems_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 3:
        nextState = pScriptVariables->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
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

f32 Alllevels_Armed_HolsterWeaponBeforeMovingToHide(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Armed_Variables *pScriptVariables;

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
        if (pScriptVariables->status & BASEFUNC_STATUS_IS_ARMED) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Armed_HolsterAfterCombatState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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

f32 Alllevels_Armed_RecoverFromUnconsciousness(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Armed_PickUpDroppedWeaponState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armed_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armed_root_enter_fc);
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

f32 Alllevels_Armed_FightFromCoverState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Armed_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Coverlist__Releasecover(Alllevels_Basefunc_savedCoverList, (sCover *)&pScriptVariables->position);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FindBestCoverFromPosition_Frame Alllevels_Basefunc_FindBestCoverFromPosition;
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_RunToPositionAndFace_Frame Alllevels_Basefunc_RunToPositionAndFace;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_SetRandomDistressedMood_Frame Alllevels_Human_SetRandomDistressedMood;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptSendPerceptionFrame sendPerception;
} Alllevels_Armed_FightFromCoverState_run_Children;

f32 Alllevels_Armed_FightFromCoverState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforePathStatus[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, pathStatus)];
        s32 pathStatus;
        u8 beforePerception[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, perception) - SC_MEMBER_END(Alllevels_Armed_Variables, pathStatus)];
        ePerceptionType perceptionType;
        f32 perceptionDistance;
        v3 perceivedPosition;
        REF perceivedSource;
        u8 beforeCover[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, position) - SC_MEMBER_END(Alllevels_Armed_Variables, perception.source)];
        sCover cover;
        u8 beforeQueryRange[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, closeTargetDistance) - SC_MEMBER_END(Alllevels_Armed_Variables, indx)];
        f32 queryRange;
    } ArmedCoverVariables;
    typedef struct {
        LocalVarEntry header;
        u8 turnedFlags;
        volatile f32 startleDuration;
        volatile REF queryTarget;
        sCover candidateCover;
        volatile s32 moveResult;
        volatile s32 retryResult;
    } ArmedCoverFrame;
    typedef struct {
        LocalVarEntry header;
        sCover result;
        f32 maxDistance;
        eDirection direction;
        v3 threatPosition;
    } CoverSearchFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
        v3 facing;
        v3 destination;
    } MovePoseArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
        ePerceptionInfo info;
        eInterestlevel level;
        ePerceptionType type;
    } ReportArguments;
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
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
    } ChildResult;
    typedef struct {
        LocalVarEntry header;
        sptr seconds;
    } TensionArguments;
    typedef struct {
        LocalVarEntry header;
        u8 allowHolster : 1;
        u8 : 7;
    } HolsterArguments;
    typedef struct {
        LocalVarEntry header;
        volatile u8 forced : 1;
        u8 : 7;
    } DrawArguments;
    enum { ChildFrameSize = sizeof(Alllevels_Armed_FightFromCoverState_run_Children),
        PathFinished = 2,
        Play = 1,
        MirrorPlayback = 0x8000,
        Turned = 1,
        EnterIdle = 3 };
    LocalVarEntry *pFrame;
    ArmedCoverVariables *variables;
    ArmedCoverFrame *frame;
    volatile ArmedCoverFrame *vframe;
    u16 frameSize = ChildFrameSize;
    s32 resumeIndex;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (ArmedCoverFrame *)pFrame;
    vframe = (volatile ArmedCoverFrame *)pFrame;
resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0: {
        u16 requiredSize = SC_VIRTUAL_FUNCTION(pSS, EnterIdle)->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        LocalVarEntry *child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_SetRandomDistressedMood_fc);
        return SC_CONTINUE;
    case 2:
        frame->queryTarget = 0;
        if (variables->perceptionType == ePerceptionType_Sound_Shot ||
            variables->perceptionType == ePerceptionType_Sound_SilentShot) {
            REF source = variables->perceivedSource;
            if (source != Alllevels_Perceptionconverter_savedHitman) {
                if (variables->perceptionDistance < variables->queryRange) {
                    frame->queryTarget = ScriptImports.Fightcontroller__Querytargetclose(source);
                }
                if (frame->queryTarget == Alllevels_Perceptionconverter_savedHitman) {
                    volatile ReportArguments *report = (volatile ReportArguments *)pFrame->m_pNextVariables;
                    report->type = ePerceptionType_HitmanVisible;
                    report->level = eInterestlevel_Threatening;
                    report->target = frame->queryTarget;
                    ((volatile ReportArguments *)pFrame->m_pNextVariables)->info = ePerceptionInfo_NONE;
                    __ob_rt_call(pSS, pFrame, 3, &SendPerception_fc);
                    return SC_CONTINUE;
                }
            }
        }
    case 3:
        ((volatile CoverSearchFrame *)pFrame->m_pNextVariables)->threatPosition = variables->perceivedPosition;
        ((volatile CoverSearchFrame *)pFrame->m_pNextVariables)->maxDistance = 1000.0f;
        ((volatile CoverSearchFrame *)pFrame->m_pNextVariables)->direction = eDirection_TOWARDS;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_FindBestCoverFromPosition_fc);
        return SC_CONTINUE;
    case 4: {
        frame->candidateCover = ((const CoverSearchFrame *)pFrame->m_pNextVariables)->result;
        variables->cover = frame->candidateCover;
        if (variables->cover.indx != -1) {
            ScriptImports.Coverlist__Getcoverposdir_Pos(
                Alllevels_Basefunc_savedCoverList, &variables->cover, &variables->perceivedPosition);
            ((volatile MovePoseArguments *)pFrame->m_pNextVariables)->destination = variables->cover.position;
            ((volatile MovePoseArguments *)pFrame->m_pNextVariables)->facing = variables->cover.facing;
            ((volatile MovePoseArguments *)pFrame->m_pNextVariables)->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToPositionAndFace_fc);
            return SC_CONTINUE;
        }
        frame->startleDuration = ScriptImports.Engine__Random() * 10.0f + 2.0f;
        ((volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_Ambient_02_Startle;
        ((volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables)->mode = Play;
        ((volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables)->from = 0.0f;
        ((volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables)->to = frame->startleDuration;
        ((volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->moveResult = ((const ChildResult *)pFrame->m_pNextVariables)->result;
    case 6:
    case 7:
checkReachedCover:
        if (variables->pathStatus == PathFinished) {
            ((volatile DrawArguments *)pFrame->m_pNextVariables)->forced = 1;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((volatile MovePoseArguments *)pFrame->m_pNextVariables)->destination = variables->cover.position;
        ((volatile MovePoseArguments *)pFrame->m_pNextVariables)->facing = variables->cover.facing;
        ((volatile MovePoseArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_RunToPositionAndFace_fc);
        return SC_CONTINUE;
    case 9:
        frame->retryResult = ((const ChildResult *)pFrame->m_pNextVariables)->result;
        goto checkReachedCover;
    case 10:
        ((volatile DrawArguments *)pFrame->m_pNextVariables)->forced = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 11:
        ScriptImports.Coverlist__Getshootposdir_Pos(
            Alllevels_Basefunc_savedCoverList, &variables->cover, &variables->perceivedPosition, 0);
        switch (variables->cover.movedirection) {
        case eDirection_LEFT:
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->position = variables->cover.position;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->direction = variables->cover.facing;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->landing = -1.0f;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->start = 0.0f;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->end = -1.0f;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->speed = 1.0f;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->mode = Play;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        case eDirection_RIGHT:
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->position = variables->cover.position;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->direction = variables->cover.facing;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->landing = -1.0f;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->start = 0.0f;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->end = -1.0f;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->speed = 1.0f;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->mode = Play | MirrorPlayback;
            ((volatile InterpolatedArguments *)pFrame->m_pNextVariables)->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 12:
    case 13:
        ScriptImports.Coverlist__Releasecover(Alllevels_Basefunc_savedCoverList, &variables->cover);
lowerTension:
        ((volatile TensionArguments *)pFrame->m_pNextVariables)->seconds = 0;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 14:
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = variables->perceivedSource;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 15:
        vframe->turnedFlags = (frame->turnedFlags & ~Turned) |
            (((const TurnArguments *)pFrame->m_pNextVariables)->turned & Turned);
        goto lowerTension;
    case 16:
        ((volatile HolsterArguments *)pFrame->m_pNextVariables)->allowHolster = 1;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 17:
        __ob_rt_call(pSS, pFrame, 18, SC_VIRTUAL_FUNCTION(pSS, EnterIdle));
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

void Alllevels_Armed_StaticImports(ScriptState *pSS) {
}

void Alllevels_Armed_Initialize(void) {
}

f32 Alllevels_Armed_SetThreatAndObjectResponseStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Armed_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->respondToThreat = &Alllevels_Armed_InterestResponseState;
        pScriptVariables->objectInteraction = &Alllevels_Armed_InterestResponseState;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armed_AfterInterestResponse(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Armed_FightFromCoverState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armed_HolsterAfterCombatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Armed_HolsterAfterCombatState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->deadline = ScriptImports.Engine__Gettime() + Alllevels_Perceptionconverter_savedDifficultySettings.fcivilianhidetime;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} Alllevels_Armed_HolsterAfterCombatState_run_Children;

f32 Alllevels_Armed_HolsterAfterCombatState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Armed_HolsterAfterCombatState_run_Children);
    u16 inputSize;
    u8 flagsByte;
    Alllevels_Armed_HolsterAfterCombatState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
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
    case 1:
        flagsByte = *(u8 *)&((Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->frameFlags;
        *(s8 *)&((Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->frameFlags = flagsByte | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 6:
        if (!ScriptImports.Fightcontroller__Iscombathappening()) {
            if (pStateVariables->deadline <= ScriptImports.Engine__Gettime()) {
                flagsByte = *(u8 *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration;
                *(s8 *)&((Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables)->frameFlags = flagsByte | 1;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_HolsterWeapon_fc);
                return SC_CONTINUE;
            }
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 7:
        flagsByte = *(u8 *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration;
        *(s8 *)&((Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables)->frameFlags = flagsByte | 1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 8:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 9, virtualFunction);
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

f32 Alllevels_Armed_InterestResponseState_run(ScriptState *pSS) {
    typedef struct {
        ePerceptionType type;
        f32 distance;
        v3 pos;
        REF source;
        eInterestlevel level;
        REF dress;
        f32 time;
        ePerceptionInfo info;
    } ArmedPerceptionRecord;
    typedef struct {
        u8 beforePerception[SC_MEMBER_OFFSET(Alllevels_Armed_Variables, perception)];
        ArmedPerceptionRecord perception;
    } ArmedPerception;
    typedef struct {
        LocalVarEntry header;
        u8 audible : 1;
        u8 turned : 1;
        u8 verifyAudible : 1;
        u8 : 5;
    } ReactFrame;
    typedef struct {
        LocalVarEntry header;
        u8 heard;
        u8 padding[3];
        ArmedPerceptionRecord perception;
    } ReactionCheck;
    typedef struct {
        LocalVarEntry header;
        u8 heard;
        u8 padding[3];
        ArmedPerceptionRecord perception;
    } TurnToFaceObjectArgs;
    typedef volatile struct {
        LocalVarEntry header;
        u8 beforeOptions;
        u8 animate : 1;
        u8 : 7;
        u8 padding[2];
        f32 threshold;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel level;
    } InterestArguments;
    typedef struct {
        LocalVarEntry header;
        REF dress;
        REF target;
    } TargetArguments;
    enum {
        InterestResponse = 161,
        ResumeAfterTurn = 163,
        NotorietyResponse = 180,
        AfterInterestResponse = 182,
        RespondToPerception = 8
    };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const ArmedPerception *variables;
    const FUNCTIONCONTROLLER *const *virtuals;
    u16 required;
    u32 capacity = sizeof(ReactionCheck);

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        virtuals = pSS->m_pFunctionsVirtualTable;
        required = virtuals[AfterInterestResponse]->m_lInputSize;
        if (required > capacity) {
            capacity = required;
        }
        required = virtuals[InterestResponse]->m_lInputSize;
        if (required > capacity) {
            capacity = required;
        }
        required = virtuals[ResumeAfterTurn]->m_lInputSize;
        if (required > capacity) {
            capacity = required;
        }
        required = virtuals[NotorietyResponse]->m_lInputSize;
        if (required > capacity) {
            capacity = required;
        }
        child = SF.Alloc(capacity);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = capacity;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        ReactionCheck *check = (ReactionCheck *)pFrame->m_pNextVariables;
        check->perception = variables->perception;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    }
    case 2: {
        ReactionCheck *check = (ReactionCheck *)pFrame->m_pNextVariables;
        volatile ReactFrame *reaction = (volatile ReactFrame *)pFrame;
        reaction->audible = check->heard;
        reaction->verifyAudible = reaction->audible;
        if (reaction->verifyAudible) {
            ((InterestArguments *)check)->level = variables->perception.level;
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, InterestResponse));
            return SC_CONTINUE;
        }
    }
    case 4:
        ((TurnArguments *)pFrame->m_pNextVariables)->target = variables->perception.source;
        ((TurnArguments *)pFrame->m_pNextVariables)->animate = 1;
        ((TurnArguments *)pFrame->m_pNextVariables)->threshold = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, AfterInterestResponse));
        return SC_CONTINUE;
    case 5: {
        TurnToFaceObjectArgs *completed = (TurnToFaceObjectArgs *)pFrame->m_pNextVariables;
        volatile ReactFrame *reaction = (volatile ReactFrame *)pFrame;
        reaction->turned = completed->heard;
        if (!reaction->verifyAudible && variables->perception.source != 0) {
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, ResumeAfterTurn));
            return SC_CONTINUE;
        }
        ((ScriptStateChangeArguments *)completed)->target = &Alllevels_Human_FleeFromThreatState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 6:
        if (variables->perception.info == ePerceptionInfo_NOTORIETY) {
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, NotorietyResponse));
            return SC_CONTINUE;
        }
    case 7: {
        REF target = variables->perception.source;
        TargetArguments *arguments = (TargetArguments *)pFrame->m_pNextVariables;
        arguments->target = target;
        arguments->dress = variables->perception.dress;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_SetFightTarget_fc);
        return SC_CONTINUE;
    }
    case 8: {
        const STATECONTROLLER *const *states = pSS->m_pCreator->m_pStatesVirtualTable;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = states[RespondToPerception];
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 9:
        goto retry;
    case 10:
        break;
    }
retry:
    pFrame->m_lFunctionIndex = 1;
    if (!SF.CheckTimeout()) {
        goto resume;
    }
    return 0.0f;
}
void Alllevels_Armed_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Armed_UnpackStaticResources(ScriptState *pSS) {
}
