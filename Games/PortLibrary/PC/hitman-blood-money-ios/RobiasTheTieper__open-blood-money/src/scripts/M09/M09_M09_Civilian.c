#include "openblood/decompiled.h"
#include "payloads.h"
#include "M09_M09_Civilian.h"
#include "module-support.h"
#include "M09_M09_Levelcontrol.h"

extern ScriptPerception M09_M09_Civilian_savedHitmanPerception;
extern f32 M09_M09_Civilian_savedStatic7;
extern f32 M09_M09_Civilian_savedStatic8;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_InterruptConsumeObjectThread_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayHitReaction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartDialogue_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRelaxedStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SpeakSeeBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern anim M09_M09_Civilian_savedAnim__Special_Clap;
extern anim M09_M09_Civilian_savedAnim_Eat_Drink_UB_Drink_Drink;
extern anim M09_M09_Civilian_savedAnim_AI_Point_Direction;
extern u32 M09_M09_Civilian_savedLevelControl;
extern u8 M09_M09_Civilian_savedWalkingToToilet;
extern u32 M09_M09_Civilian_savedBlackWidow;
extern u32 M09_M09_Civilian_savedFirstTarget;

const FUNCTIONCONTROLLER M09_M09_Civilian_AcceptDrinkState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_AcceptDrinkState_run_fc;
const STATECONTROLLER M09_M09_Civilian_AcceptDrinkState;
const FUNCTIONCONTROLLER M09_M09_Civilian_CoupleChatState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_CoupleChatState_run_fc;
const STATECONTROLLER M09_M09_Civilian_CoupleChatState;
const FUNCTIONCONTROLLER M09_M09_Civilian_DeclineDrinkState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_DeclineDrinkState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_DeclineDrinkState_run_fc;
const STATECONTROLLER M09_M09_Civilian_DeclineDrinkState;
const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtTargetUnlessFighting_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_PlayStandAnimation_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_HandOverEmptyGlassState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_HandOverEmptyGlassState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_HandOverEmptyGlassState_run_fc;
const STATECONTROLLER M09_M09_Civilian_HandOverEmptyGlassState;
const FUNCTIONCONTROLLER M09_M09_Civilian_WalkToToiletState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WalkToToiletState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WalkToToiletState_run_fc;
const STATECONTROLLER M09_M09_Civilian_WalkToToiletState;
const FUNCTIONCONTROLLER M09_M09_Civilian_PlayGestureAnimations_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtHitmanState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtHitmanState_run_fc;
const STATECONTROLLER M09_M09_Civilian_LookAtHitmanState;
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchCheerState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchCheerState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchCheerState_run_fc;
const STATECONTROLLER M09_M09_Civilian_WatchCheerState;
const FUNCTIONCONTROLLER M09_M09_Civilian_StartPriestGuestChat_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_root_run_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WarnHitmanState_run_fc;
const STATECONTROLLER M09_M09_Civilian_WarnHitmanState;
const FUNCTIONCONTROLLER M09_M09_Civilian_WarnHitman_fc;
const STATECONTROLLER M09_M09_Civilian_root;
const FUNCTIONCONTROLLER M09_M09_Civilian_UseObjectState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_UseObjectState_run_fc;
const STATECONTROLLER M09_M09_Civilian_UseObjectState;
const FUNCTIONCONTROLLER M09_M09_Civilian_DrinkState_run_fc;
const STATECONTROLLER M09_M09_Civilian_DrinkState;
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitForWaiterState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitForWaiterState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitForWaiterState_run_fc;
const STATECONTROLLER M09_M09_Civilian_WaitForWaiterState;
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitAtWeddingSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitAtWeddingSpotState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitAtWeddingSpotState_run_fc;
const STATECONTROLLER M09_M09_Civilian_WaitAtWeddingSpotState;
const FUNCTIONCONTROLLER M09_M09_Civilian_ClapState_run_fc;
const STATECONTROLLER M09_M09_Civilian_ClapState;
const FUNCTIONCONTROLLER M09_M09_Civilian_WeddingGuestState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WeddingGuestState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_ReturnGlassAndWalkToSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_fc;
const STATECONTROLLER M09_M09_Civilian_ReturnGlassAndWalkToSpotState;
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchShootingTargetState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchShootingTargetState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchShootingTargetState_run_fc;
const STATECONTROLLER M09_M09_Civilian_WatchShootingTargetState;
const STATECONTROLLER M09_M09_Civilian_WeddingGuestState;
f32 M09_M09_Civilian_AcceptDrinkState_destroy(ScriptState *pSS);
void M09_M09_Civilian_AcceptDrinkState_on_m09_nevermind(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_AcceptDrinkState_on_m09_takethedrink(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_AcceptDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_AcceptDrinkState_run(ScriptState *pSS);
f32 M09_M09_Civilian_CoupleChatState_destroy(ScriptState *pSS);
void M09_M09_Civilian_CoupleChatState_on_m09_chatcouple(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_CoupleChatState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_CoupleChatState_run(ScriptState *pSS);
f32 M09_M09_Civilian_DeclineDrinkState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_DeclineDrinkState_destroy(ScriptState *pSS);
f32 M09_M09_Civilian_DeclineDrinkState_run(ScriptState *pSS);
f32 M09_M09_Civilian_LookAtTargetUnlessFighting(ScriptState *pSS);
f32 M09_M09_Civilian_PlayStandAnimation(ScriptState *pSS);
f32 M09_M09_Civilian_root_enter(ScriptState *pSS);
f32 M09_M09_Civilian_HandOverEmptyGlassState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_HandOverEmptyGlassState_destroy(ScriptState *pSS);
f32 M09_M09_Civilian_HandOverEmptyGlassState_run(ScriptState *pSS);
f32 M09_M09_Civilian_WalkToToiletState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_WalkToToiletState_destroy(ScriptState *pSS);
void M09_M09_Civilian_WalkToToiletState_on_m09_youshouldtakeapiss(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_WalkToToiletState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_WalkToToiletState_run(ScriptState *pSS);
void M09_M09_Civilian_Imports(ScriptState *pSS);
f32 M09_M09_Civilian_PlayGestureAnimations(ScriptState *pSS);
f32 M09_M09_Civilian_LookAtHitmanState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_LookAtHitmanState_destroy(ScriptState *pSS);
f32 M09_M09_Civilian_LookAtHitmanState_run(ScriptState *pSS);
f32 M09_M09_Civilian_WatchCheerState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_WatchCheerState_destroy(ScriptState *pSS);
f32 M09_M09_Civilian_WatchCheerState_run(ScriptState *pSS);
void M09_M09_Civilian_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_abortwedding(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_chatcouple(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_drinkoffer(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_fireworksend(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_heretopickupemptyglass(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_stoplookat(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_waitforme(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_m09_youshouldtakeapiss(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_StartPriestGuestChat(ScriptState *pSS);
f32 M09_M09_Civilian_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M09_M09_Civilian_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_root_run(ScriptState *pSS);
void M09_M09_Civilian_WarnHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_WarnHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_WarnHitmanState_run(ScriptState *pSS);
f32 M09_M09_Civilian_WarnHitman(ScriptState *pSS);
void M09_M09_Civilian_StaticImports(ScriptState *pSS);
void M09_M09_Civilian_Initialize(void);
f32 M09_M09_Civilian_UseObjectState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_UseObjectState_run(ScriptState *pSS);
f32 M09_M09_Civilian_DrinkState_run(ScriptState *pSS);
void M09_M09_Civilian_UnpackResources(ScriptState *pSS);
void M09_M09_Civilian_UnpackStaticResources(ScriptState *pSS);
f32 M09_M09_Civilian_WaitForWaiterState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_WaitForWaiterState_destroy(ScriptState *pSS);
void M09_M09_Civilian_WaitForWaiterState_on_m09_nevermind(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_WaitForWaiterState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_WaitForWaiterState_run(ScriptState *pSS);
f32 M09_M09_Civilian_WaitAtWeddingSpotState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_WaitAtWeddingSpotState_destroy(ScriptState *pSS);
void M09_M09_Civilian_WaitAtWeddingSpotState_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_WaitAtWeddingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_WaitAtWeddingSpotState_run(ScriptState *pSS);
void M09_M09_Civilian_ClapState_on_m09_fireworksbegin(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_ClapState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_ClapState_run(ScriptState *pSS);
f32 M09_M09_Civilian_WeddingGuestState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_WeddingGuestState_destroy(ScriptState *pSS);
f32 M09_M09_Civilian_ReturnGlassAndWalkToSpotState_enter(ScriptState *pSS);
void M09_M09_Civilian_ReturnGlassAndWalkToSpotState_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_ReturnGlassAndWalkToSpotState_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Civilian_ReturnGlassAndWalkToSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run(ScriptState *pSS);
f32 M09_M09_Civilian_WatchShootingTargetState_enter(ScriptState *pSS);
f32 M09_M09_Civilian_WatchShootingTargetState_destroy(ScriptState *pSS);
f32 M09_M09_Civilian_WatchShootingTargetState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Civilian_functions[] = {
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
    &M09_M09_Civilian_AdjustFinalPerceptionLevel_fc,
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
    &M09_M09_Civilian_PlayGestureAnimations_fc,
    &M09_M09_Civilian_PlayStandAnimation_fc,
    &M09_M09_Civilian_LookAtTargetUnlessFighting_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_PlayStandAnimation = 184
};
static const STATECONTROLLER *const M09_M09_Civilian_virtual_states[] = {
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
    &M09_M09_Civilian_WeddingGuestState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
};
const FUNCTIONCONTROLLER M09_M09_Civilian_AcceptDrinkState_destroy_fc = { M09_M09_Civilian_AcceptDrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_AcceptDrinkState_run_fc = { M09_M09_Civilian_AcceptDrinkState_run, sizeof(M09_M09_Civilian_AcceptDrinkState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_AcceptDrinkState_run_Frame, frameFlags), 0 };
static unsigned short M09_M09_Civilian_CoupleChatState_destroy_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Civilian_CoupleChatState_destroy_Frame, zmsg), SC_MEMBER_END(M09_M09_Civilian_CoupleChatState_destroy_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Civilian_CoupleChatState_destroy_fc = { M09_M09_Civilian_CoupleChatState_destroy, sizeof(M09_M09_Civilian_CoupleChatState_destroy_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_CoupleChatState_destroy_Frame, zmsg), M09_M09_Civilian_CoupleChatState_destroy_fc_strings };
static unsigned short M09_M09_Civilian_CoupleChatState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Civilian_CoupleChatState_run_Frame, msgId), SC_MEMBER_END(M09_M09_Civilian_CoupleChatState_run_Frame, msgData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Civilian_CoupleChatState_run_fc = { M09_M09_Civilian_CoupleChatState_run, sizeof(M09_M09_Civilian_CoupleChatState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_CoupleChatState_run_Frame, speechResult2_0), M09_M09_Civilian_CoupleChatState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Civilian_DeclineDrinkState_enter_fc = { M09_M09_Civilian_DeclineDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_DeclineDrinkState_destroy_fc = { M09_M09_Civilian_DeclineDrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_DeclineDrinkState_run_fc = { M09_M09_Civilian_DeclineDrinkState_run, sizeof(M09_M09_Civilian_DeclineDrinkState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_DeclineDrinkState_run_Frame, speechRoll), 0 };
static unsigned short M09_M09_Civilian_LookAtTargetUnlessFighting_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M09_M09_Civilian_LookAtTargetUnlessFighting_Frame, sendResult), SC_MEMBER_END(M09_M09_Civilian_LookAtTargetUnlessFighting_Frame, sendResult), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Civilian_LookAtTargetUnlessFighting_Frame, message), SC_MEMBER_END(M09_M09_Civilian_LookAtTargetUnlessFighting_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtTargetUnlessFighting_fc = { M09_M09_Civilian_LookAtTargetUnlessFighting, sizeof(M09_M09_Civilian_LookAtTargetUnlessFighting_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_LookAtTargetUnlessFighting_Frame, sendResult), M09_M09_Civilian_LookAtTargetUnlessFighting_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Civilian_PlayStandAnimation_fc = { M09_M09_Civilian_PlayStandAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_root_enter_fc = { M09_M09_Civilian_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_HandOverEmptyGlassState_enter_fc = { M09_M09_Civilian_HandOverEmptyGlassState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_HandOverEmptyGlassState_destroy_fc = { M09_M09_Civilian_HandOverEmptyGlassState_destroy, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Civilian_HandOverEmptyGlassState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Civilian_HandOverEmptyGlassState_run_Frame, glassEvent.zmsg), SC_MEMBER_END(M09_M09_Civilian_HandOverEmptyGlassState_run_Frame, glassEvent.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Civilian_HandOverEmptyGlassState_run_fc = { M09_M09_Civilian_HandOverEmptyGlassState_run, sizeof(M09_M09_Civilian_HandOverEmptyGlassState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_HandOverEmptyGlassState_run_Frame, frameFlags), M09_M09_Civilian_HandOverEmptyGlassState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Civilian_WalkToToiletState_enter_fc = { M09_M09_Civilian_WalkToToiletState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WalkToToiletState_destroy_fc = { M09_M09_Civilian_WalkToToiletState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WalkToToiletState_run_fc = { M09_M09_Civilian_WalkToToiletState_run, sizeof(M09_M09_Civilian_WalkToToiletState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_WalkToToiletState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_PlayGestureAnimations_fc = { M09_M09_Civilian_PlayGestureAnimations, sizeof(M09_M09_Civilian_PlayGestureAnimations_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_PlayGestureAnimations_Frame, clapAnim), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtHitmanState_enter_fc = { M09_M09_Civilian_LookAtHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtHitmanState_destroy_fc = { M09_M09_Civilian_LookAtHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtHitmanState_run_fc = { M09_M09_Civilian_LookAtHitmanState_run, sizeof(M09_M09_Civilian_LookAtHitmanState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_LookAtHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchCheerState_enter_fc = { M09_M09_Civilian_WatchCheerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchCheerState_destroy_fc = { M09_M09_Civilian_WatchCheerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchCheerState_run_fc = { M09_M09_Civilian_WatchCheerState_run, sizeof(M09_M09_Civilian_WatchCheerState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_WatchCheerState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_StartPriestGuestChat_fc = { M09_M09_Civilian_StartPriestGuestChat, sizeof(M09_M09_Civilian_StartPriestGuestChat_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_StartPriestGuestChat_Frame, firstChatResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc = { M09_M09_Civilian_AdjustFinalPerceptionLevel, sizeof(M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame, flagsMask), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_root_run_fc = { M09_M09_Civilian_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WarnHitmanState_run_fc = { M09_M09_Civilian_WarnHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WarnHitman_fc = { M09_M09_Civilian_WarnHitman, sizeof(M09_M09_Civilian_WarnHitman_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_WarnHitman_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_UseObjectState_enter_fc = { M09_M09_Civilian_UseObjectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_UseObjectState_run_fc = { M09_M09_Civilian_UseObjectState_run, sizeof(M09_M09_Civilian_UseObjectState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_UseObjectState_run_Frame, returnMoveResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_DrinkState_run_fc = { M09_M09_Civilian_DrinkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitForWaiterState_enter_fc = { M09_M09_Civilian_WaitForWaiterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitForWaiterState_destroy_fc = { M09_M09_Civilian_WaitForWaiterState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitForWaiterState_run_fc = { M09_M09_Civilian_WaitForWaiterState_run, sizeof(M09_M09_Civilian_WaitForWaiterState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_WaitForWaiterState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitAtWeddingSpotState_enter_fc = { M09_M09_Civilian_WaitAtWeddingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitAtWeddingSpotState_destroy_fc = { M09_M09_Civilian_WaitAtWeddingSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WaitAtWeddingSpotState_run_fc = { M09_M09_Civilian_WaitAtWeddingSpotState_run, sizeof(M09_M09_Civilian_WaitAtWeddingSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_WaitAtWeddingSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_ClapState_run_fc = { M09_M09_Civilian_ClapState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WeddingGuestState_enter_fc = { M09_M09_Civilian_WeddingGuestState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WeddingGuestState_destroy_fc = { M09_M09_Civilian_WeddingGuestState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_ReturnGlassAndWalkToSpotState_enter_fc = { M09_M09_Civilian_ReturnGlassAndWalkToSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Frame, zmsg), SC_MEMBER_END(M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_fc = { M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run, sizeof(M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Frame, zmsg), M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchShootingTargetState_enter_fc = { M09_M09_Civilian_WatchShootingTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchShootingTargetState_destroy_fc = { M09_M09_Civilian_WatchShootingTargetState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Civilian_WatchShootingTargetState_run_fc = { M09_M09_Civilian_WatchShootingTargetState_run, sizeof(M09_M09_Civilian_WatchShootingTargetState_run_Frame), SC_LOCALS_SIZE(M09_M09_Civilian_WatchShootingTargetState_run_Frame, unknown17), 0 };
static unsigned short M09_M09_Civilian_root_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, savedResult), SC_MEMBER_END(M09_M09_Civilian_Variables, savedResult), FIXUP_END };
const STATECONTROLLER M09_M09_Civilian_root = { &M09_M09_Civilian_root_run_fc, &M09_M09_Civilian_root_enter_fc, 0, 0, M09_M09_Civilian_functions, 1, 6, &Alllevels_Armed_root, M09_M09_Civilian_root_strings };
const STATECONTROLLER M09_M09_Civilian_AcceptDrinkState = { &M09_M09_Civilian_AcceptDrinkState_run_fc, 0, &M09_M09_Civilian_AcceptDrinkState_destroy_fc, M09_M09_Civilian_AcceptDrinkState_messages, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_CoupleChatState = { &M09_M09_Civilian_CoupleChatState_run_fc, 0, &M09_M09_Civilian_CoupleChatState_destroy_fc, M09_M09_Civilian_CoupleChatState_messages, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_DeclineDrinkState = { &M09_M09_Civilian_DeclineDrinkState_run_fc, &M09_M09_Civilian_DeclineDrinkState_enter_fc, &M09_M09_Civilian_DeclineDrinkState_destroy_fc, 0, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_HandOverEmptyGlassState = { &M09_M09_Civilian_HandOverEmptyGlassState_run_fc, &M09_M09_Civilian_HandOverEmptyGlassState_enter_fc, &M09_M09_Civilian_HandOverEmptyGlassState_destroy_fc, 0, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_WalkToToiletState = { &M09_M09_Civilian_WalkToToiletState_run_fc, &M09_M09_Civilian_WalkToToiletState_enter_fc, &M09_M09_Civilian_WalkToToiletState_destroy_fc, M09_M09_Civilian_WalkToToiletState_messages, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_LookAtHitmanState = { &M09_M09_Civilian_LookAtHitmanState_run_fc, &M09_M09_Civilian_LookAtHitmanState_enter_fc, &M09_M09_Civilian_LookAtHitmanState_destroy_fc, 0, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_WatchCheerState = { &M09_M09_Civilian_WatchCheerState_run_fc, &M09_M09_Civilian_WatchCheerState_enter_fc, &M09_M09_Civilian_WatchCheerState_destroy_fc, 0, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_WarnHitmanState = { &M09_M09_Civilian_WarnHitmanState_run_fc, 0, 0, M09_M09_Civilian_WarnHitmanState_messages, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_UseObjectState = { &M09_M09_Civilian_UseObjectState_run_fc, &M09_M09_Civilian_UseObjectState_enter_fc, 0, 0, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_DrinkState = { &M09_M09_Civilian_DrinkState_run_fc, 0, 0, 0, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_WaitForWaiterState = { &M09_M09_Civilian_WaitForWaiterState_run_fc, &M09_M09_Civilian_WaitForWaiterState_enter_fc, &M09_M09_Civilian_WaitForWaiterState_destroy_fc, M09_M09_Civilian_WaitForWaiterState_messages, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Civilian_WaitAtWeddingSpotState = { &M09_M09_Civilian_WaitAtWeddingSpotState_run_fc, &M09_M09_Civilian_WaitAtWeddingSpotState_enter_fc, &M09_M09_Civilian_WaitAtWeddingSpotState_destroy_fc, M09_M09_Civilian_WaitAtWeddingSpotState_messages, M09_M09_Civilian_functions, 3, 6, &M09_M09_Civilian_WeddingGuestState, 0 };
const STATECONTROLLER M09_M09_Civilian_ClapState = { &M09_M09_Civilian_ClapState_run_fc, 0, 0, M09_M09_Civilian_ClapState_messages, M09_M09_Civilian_functions, 3, 6, &M09_M09_Civilian_WeddingGuestState, 0 };
const STATECONTROLLER M09_M09_Civilian_ReturnGlassAndWalkToSpotState = { &M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_fc, &M09_M09_Civilian_ReturnGlassAndWalkToSpotState_enter_fc, 0, M09_M09_Civilian_ReturnGlassAndWalkToSpotState_messages, M09_M09_Civilian_functions, 3, 6, &M09_M09_Civilian_WeddingGuestState, 0 };
const STATECONTROLLER M09_M09_Civilian_WatchShootingTargetState = { &M09_M09_Civilian_WatchShootingTargetState_run_fc, &M09_M09_Civilian_WatchShootingTargetState_enter_fc, &M09_M09_Civilian_WatchShootingTargetState_destroy_fc, 0, M09_M09_Civilian_functions, 3, 6, &M09_M09_Civilian_WeddingGuestState, 0 };
const STATECONTROLLER M09_M09_Civilian_WeddingGuestState = { &SuspendState_run_fc, &M09_M09_Civilian_WeddingGuestState_enter_fc, &M09_M09_Civilian_WeddingGuestState_destroy_fc, 0, M09_M09_Civilian_functions, 2, 6, &M09_M09_Civilian_root, 0 };
static const SCRIPTIMPORT M09_M09_Civilian_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern anim M09_M09_Civilian_savedAnim_AI_Point_Direction;
extern anim M09_M09_Civilian_savedAnim__Special_Clap;
extern anim M09_M09_Civilian_savedAnim_Eat_Drink_UB_Drink_Drink;
extern u32 M09_M09_Civilian_savedFirstTarget;
extern u32 M09_M09_Civilian_savedBlackWidow;
extern u8 M09_M09_Civilian_savedWalkingToToilet;
extern u32 M09_M09_Civilian_savedLevelControl;
static const SAVEGAMESTATICS M09_M09_Civilian_statics[] = { { SGST_RAW, sizeof(M09_M09_Civilian_savedAnim_AI_Point_Direction), &M09_M09_Civilian_savedAnim_AI_Point_Direction }, { SGST_RAW, sizeof(M09_M09_Civilian_savedAnim__Special_Clap), &M09_M09_Civilian_savedAnim__Special_Clap }, { SGST_RAW, sizeof(M09_M09_Civilian_savedAnim_Eat_Drink_UB_Drink_Drink), &M09_M09_Civilian_savedAnim_Eat_Drink_UB_Drink_Drink }, { SGST_RAW, sizeof(M09_M09_Civilian_savedFirstTarget), &M09_M09_Civilian_savedFirstTarget }, { SGST_RAW, sizeof(M09_M09_Civilian_savedBlackWidow), &M09_M09_Civilian_savedBlackWidow }, { SGST_RAW, sizeof(M09_M09_Civilian_savedWalkingToToilet), &M09_M09_Civilian_savedWalkingToToilet }, { SGST_RAW, sizeof(M09_M09_Civilian_savedLevelControl), &M09_M09_Civilian_savedLevelControl }, { SGST_RAW, sizeof(M09_M09_Civilian_savedStatic7), &M09_M09_Civilian_savedStatic7 }, { SGST_RAW, sizeof(M09_M09_Civilian_savedStatic8), &M09_M09_Civilian_savedStatic8 }, { SGST_RAW, sizeof(M09_M09_Civilian_savedHitmanPerception), &M09_M09_Civilian_savedHitmanPerception }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Civilian = {
    "M09_M09_Civilian",
    sizeof(M09_M09_Civilian_Variables),
    sizeof(M09_M09_Civilian_StateVariables),
    &M09_M09_Civilian_root,
    &__ob_script_Alllevels_Armed,
    M09_M09_Civilian_virtual_states,
    M09_M09_Civilian_ProcessMessage,
    M09_M09_Civilian_Initialize,
    M09_M09_Civilian_statics,
    M09_M09_Civilian_Imports,
    M09_M09_Civilian_StaticImports,
    M09_M09_Civilian_UnpackResources,
    M09_M09_Civilian_UnpackStaticResources,
    M09_M09_Civilian_properties
};


enum { VState_DeclineDrinkState = 28 };

f32 M09_M09_Civilian_AcceptDrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Civilian_AcceptDrinkState_on_m09_nevermind(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Civilian_AcceptDrinkState_on_m09_takethedrink(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct SC_GCC_LAYOUT {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, emptyGlass)];
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *)returnState;
    } CivilianVariables;
    typedef char check_civilian_variables[(sizeof(void *) != 4 || sizeof(CivilianVariables) == 0x2B8) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 beforeDrinker[3];
        REF drinker;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *)returnState;
    } DrinkArguments;
    typedef char check_drink_arguments[(sizeof(void *) != 4 || sizeof(DrinkArguments) == 0x20) ? 1 : -1];
    const volatile CivilianVariables *variables = pSS->m_pScriptVariables;
    volatile u8 drank;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    ((volatile Alllevels_Human_AttachItemToLeftHand_Frame *)frame)->actor = pSS->m_rThis;
    ((volatile DrinkArguments *)frame)->returnState = variables->returnState;
    __ob_rt_call(pSS, frame, 2, &Alllevels_Human_AttachItemToLeftHand_fc);
    drank = ((const DrinkArguments *)frame)->result;
    ((ScriptStateTransitionFrame *)frame)->target = &M09_M09_Civilian_DrinkState;
    __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
    SF.Free(frame);
}

void M09_M09_Civilian_AcceptDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_takethedrink:
        M09_M09_Civilian_AcceptDrinkState_on_m09_takethedrink(pSS, msg, pData);
        return;
    case MSG_m09_nevermind:
        M09_M09_Civilian_AcceptDrinkState_on_m09_nevermind(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Civilian_AcceptDrinkState_run_Children;

f32 M09_M09_Civilian_AcceptDrinkState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CivilianVars {
        ScriptFlagWord flags;
        u8 pad_004[0x288];
        s32 gender;
        u8 pad_290[0x24];
        REF drinkGlass;
        u8 pad_2B8[8];
        REF drinkWaiter;
    };
    struct AcceptDrinkFrame {
        LocalVarEntry header;
        volatile FlagBits8 lookFlags;
        volatile u8 waitCount;
        u8 pad_16[2];
        volatile f32 speechRoll;
    };
    struct LookAtWaiterArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        volatile uptr target;
    };
    struct WaitIdleArgs {
        LocalVarEntry header;
        s32 mode;
    };
    typedef char check_civ_s1_layout[(sizeof(void *) != 4 || (sizeof(struct CivilianVars) == 0x2C4 && sizeof(struct AcceptDrinkFrame) == 0x1C && sizeof(struct LookAtWaiterArgs) == 0x20 && sizeof(struct WaitIdleArgs) == 0x18)) ? 1 : -1];
    enum { MSG_DrinkAcceptDone = MSG_m09_nevermind };

    u16 frameSize = sizeof(M09_M09_Civilian_AcceptDrinkState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Civilian_Variables *vars = pSS->m_pScriptVariables;
    struct AcceptDrinkFrame *frame = (struct AcceptDrinkFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        if (vars->drinkWaiter == 0 || vars->emptyGlass == 0) {
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 2: {
        struct LookAtWaiterArgs *lookArgs;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, vars->drinkWaiter);
        vars->lookAtEnabled = 0;
        lookArgs = (struct LookAtWaiterArgs *)pFrame->m_pNextVariables;
        lookArgs->target = vars->drinkWaiter;
        lookArgs->flags.b0 = 0;
        ((struct LookAtWaiterArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->lookFlags.b0 = ((const struct LookAtWaiterArgs *)pFrame->m_pNextVariables)->result.b0;
        if (vars->gender == 0) {
            frame->speechRoll = ScriptImports.Engine__Random();
            if (frame->speechRoll < 0.6f) {
                if (frame->speechRoll < 0.3f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/M09/Oneliners/GuestsAcceptDrinks/M09_GAD_01CRGM");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/M09/Oneliners/GuestsAcceptDrinks/M09_GAD_02CRGM");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis,
                    "/M09/Oneliners/GuestsAcceptDrinks/M09_GAD_03CRGM");
            }
        } else {
            frame->speechRoll = ScriptImports.Engine__Random();
            if (frame->speechRoll < 0.6f) {
                if (frame->speechRoll < 0.3f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/M09/Oneliners/GuestsAcceptDrinks/M09_GAD_01CRGF");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/M09/Oneliners/GuestsAcceptDrinks/M09_GAD_02CRGF");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis,
                    "/M09/Oneliners/GuestsAcceptDrinks/M09_GAD_03CRGF");
            }
        }
        SF.SendCommand(vars->drinkWaiter, MSG_m09_yesplease, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        frame->waitCount = 0;
    case 5:
    case 8:
wait_loop:
        if ((s8)frame->waitCount < 3) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 9:
        SF.SendScriptCommand(vars->drinkWaiter, MSG_DrinkAcceptDone, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 6:
    case 7:
        frame->waitCount++;
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
        goto wait_loop;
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

f32 M09_M09_Civilian_CoupleChatState_destroy(ScriptState *pSS) {
    typedef struct {
        u8 beforeGuestVariant[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, gender)];
        s32 guestVariant;
        u8 beforeChatLine[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, civilianWeddingFlags) + 3 - SC_MEMBER_END(M09_M09_Civilian_Variables, gender)];
        s8 chatLine;
    } ChatVariables;
    typedef char check_chat_variables[(sizeof(void *) != 4 || sizeof(ChatVariables) == 0x2A4) ? 1 : -1];
    typedef struct {
        s32 line;
        s32 conversation;
    } ChatCoupleMessage;
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT chatEvent;
        volatile ChatCoupleMessage chat;
    } ChatEndFrame;
    typedef char check_chat_end_frame[(sizeof(void *) != 4 || sizeof(ChatEndFrame) == 0x24) ? 1 : -1];
    enum { NoChatLine = -1 };
#define savedBlackWidow M09_M09_Civilian_savedBlackWidow
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ChatEndFrame *frame = (ChatEndFrame *)pFrame;
    const ChatVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->chatLine == NoChatLine && variables->guestVariant == 1) {
            frame->chat.line = 3;
            frame->chat.conversation = 0;
            frame->chatEvent.pData = (void *)&frame->chat;
            frame->chatEvent.zmsg = MSG_m09_chatcouple;
            SF.SendCommand(savedBlackWidow, frame->chatEvent.zmsg, frame->chatEvent.pData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
#undef savedBlackWidow
}

void M09_M09_Civilian_CoupleChatState_on_m09_chatcouple(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeConversation[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, civilianWeddingFlags) + 2];
        s8 conversation;
        s8 chatLine;
    } ChatVariables;
    typedef char check_chat_variables[(sizeof(void *) != 4 || sizeof(ChatVariables) == 0x2A4) ? 1 : -1];
    typedef struct {
        s32 line;
        s32 conversation;
    } ChatCoupleMessage;
    enum { ChatEnded = 99 };
    ChatVariables *variables = pSS->m_pScriptVariables;
    const ChatCoupleMessage *chat = pData;
    u16 size = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (size != 0) {
        frame = SF.Alloc(size);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    variables->chatLine = chat->line;
    variables->conversation = chat->conversation;
    if (variables->chatLine == ChatEnded) {
        __ob_rt_call(pSS, frame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (size != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Civilian_CoupleChatState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_chatcouple:
        M09_M09_Civilian_CoupleChatState_on_m09_chatcouple(pSS, msg, pData);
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
} M09_M09_Civilian_CoupleChatState_run_Children;

f32 M09_M09_Civilian_CoupleChatState_run(ScriptState *pSS) {
    struct CivilianVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, civilianWeddingFlags) + 2];
        s8 coupleChatIndex;
        s8 coupleChatPhase;
    };
    struct CoupleChatPayload {
        volatile s32 phase;
        volatile s32 chatIndex;
    };
    struct CoupleChatFrame {
        LocalVarEntry header;
        volatile s32 speechResult2_0;
        volatile s32 speechResult2_1;
        volatile s32 speechResult2_2;
        volatile s32 speechResult4;
        volatile s32 speechResult0_0;
        volatile s32 speechResult0_1;
        volatile s32 speechResult0_2;
        volatile ZMSG msgId;
        u8 pad_32[2];
        void *volatile msgData;
        struct CoupleChatPayload replyPhase3;
        struct CoupleChatPayload replyPhase5;
        struct CoupleChatPayload replyPhase1;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    typedef char check_civ_s2_layout[(sizeof(void *) != 4 || (sizeof(struct CivilianVars) == 0x2A4 && sizeof(struct CoupleChatPayload) == 0x8 && sizeof(struct CoupleChatFrame) == 0x50 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct PlaySpeechArgs) == 0x1C)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Civilian_CoupleChatState_run_Children),
        MSG_CoupleChatSync = MSG_m09_chatcouple };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct CivilianVars *vars = (struct CivilianVars *)pSS->m_pScriptVariables;
    struct CoupleChatFrame *frame = (struct CoupleChatFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
    case 3:
    case 4:
wait_tick:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 0.2f;
    case 6: {
        s8 phase = vars->coupleChatPhase;
        if (phase == 0) {
            switch (vars->coupleChatIndex) {
            case 0:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat1/M09_BWGCC1_01CRGM";
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 1:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat2/M09_BWGCC2_01CRGF";
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 2:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat3/M09_BWGCC3_01CRGM";
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
reply_phase1:
            frame->replyPhase1.phase = 1;
            frame->replyPhase1.chatIndex = 0;
            frame->msgData = &frame->replyPhase1;
            frame->msgId = MSG_CoupleChatSync;
            SF.SendCommand(M09_M09_Civilian_savedBlackWidow, frame->msgId, frame->msgData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
            goto clear_phase;
        } else if (phase == 2) {
            switch (vars->coupleChatIndex) {
            case 0:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat1/M09_BWGCC1_03CRGF";
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 1:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat2/M09_BWGCC2_03CRGF";
                __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 2:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat3/M09_BWGCC3_03CRGM";
                __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
reply_phase3:
            frame->replyPhase3.phase = 3;
            frame->replyPhase3.chatIndex = 0;
            frame->msgData = &frame->replyPhase3;
            frame->msgId = MSG_CoupleChatSync;
            SF.SendCommand(M09_M09_Civilian_savedBlackWidow, frame->msgId, frame->msgData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 14)) {
                return 0.0f;
            }
            goto clear_phase;
        } else if (phase == 4) {
            ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M09/Dialogue/BlackWidowGuestCoupleChat3/M09_BWGCC3_04CRGF";
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        } else {
            goto wait_tick;
        }
    }
    case 7:
        frame->speechResult0_0 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto reply_phase1;
    case 8:
        frame->speechResult0_1 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto reply_phase1;
    case 9:
        frame->speechResult0_2 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto reply_phase1;
    case 11:
        frame->speechResult2_0 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto reply_phase3;
    case 12:
        frame->speechResult2_1 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto reply_phase3;
    case 13:
        frame->speechResult2_2 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto reply_phase3;
    case 15:
        frame->speechResult4 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        frame->replyPhase5.phase = 5;
        frame->replyPhase5.chatIndex = 0;
        frame->msgData = &frame->replyPhase5;
        frame->msgId = MSG_CoupleChatSync;
        SF.SendCommand(M09_M09_Civilian_savedBlackWidow, frame->msgId, frame->msgData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 16)) {
            return 0.0f;
        }
    case 10:
    case 14:
    case 16:
clear_phase:
        vars->coupleChatPhase = -1;
        goto wait_tick;
    case 17:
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

f32 M09_M09_Civilian_DeclineDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->drinkWaiter);
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_DeclineDrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_DeclineDrinkState_run(ScriptState *pSS) {
    struct CivilianVars {
        u8 pad_000[0x28C];
        s32 gender;
        u8 pad_290[0x30];
        REF drinkWaiter;
    };
    struct DeclineDrinkFrame {
        LocalVarEntry header;
        volatile f32 speechRoll;
    };
    typedef char check_civ_s3_layout[(sizeof(void *) != 4 || (sizeof(struct CivilianVars) == 0x2C4 && sizeof(struct DeclineDrinkFrame) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Civilian_Variables *vars = pSS->m_pScriptVariables;
    struct DeclineDrinkFrame *frame = (struct DeclineDrinkFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (virtualSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(virtualSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = virtualSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->gender == 0) {
            frame->speechRoll = ScriptImports.Engine__Random();
            if (frame->speechRoll < 0.6f) {
                if (frame->speechRoll < 0.3f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/M09/Oneliners/GuestsAcceptDrinks/M09_GDD_01CRGM");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/M09/Oneliners/GuestsAcceptDrinks/M09_GDD_02CRGM");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis,
                    "/M09/Oneliners/GuestsAcceptDrinks/M09_GDD_03CRGM");
            }
        } else {
            frame->speechRoll = ScriptImports.Engine__Random();
            if (frame->speechRoll < 0.6f) {
                if (frame->speechRoll < 0.3f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/M09/Oneliners/GuestsAcceptDrinks/M09_GDD_01CRGF");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis,
                        "/M09/Oneliners/GuestsAcceptDrinks/M09_GDD_02CRGF");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis,
                    "/M09/Oneliners/GuestsAcceptDrinks/M09_GDD_03CRGF");
            }
        }
        SF.SendCommand(vars->drinkWaiter, MSG_m09_nothanks, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 3:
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

f32 M09_M09_Civilian_LookAtTargetUnlessFighting(ScriptState *pSS) {
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame *next;
    LocalVarEntry *pFrame;
    M09_M09_Civilian_LookAtTargetUnlessFighting_Frame *frame;
    volatile M09_M09_Civilian_LookAtTargetUnlessFighting_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Civilian_LookAtTargetUnlessFighting_Frame *)pFrame;
    vframe = (volatile M09_M09_Civilian_LookAtTargetUnlessFighting_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_SendDelayedMessageInFork_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_SendDelayedMessageInFork_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Fightcontroller__Iscombathappening()) {
            break;
        }
        ScriptImports.Zactor__Lookat(pSS->m_rThis, vframe->target);
        if (pScriptVariables->savedResult == 0) {
            vframe->messageData = 0;
            next = (Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables;
            vframe->message = MSG_m09_stoplookat;
            ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next)->target = pSS->m_rThis;
            *(volatile s32 *)&next->event.zmsg = *(volatile s32 *)&frame->message;
            *(volatile sptr *)&next->event.pData = (sptr)vframe->messageData;
            ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next)->delay = 3.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        vframe->sendResult = (sptr)((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables)->result;
        pScriptVariables->savedResult = (sptr)vframe->sendResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_PlayStandAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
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
    M09_M09_Civilian_PlayGestureAnimations_Frame M09_M09_Civilian_PlayGestureAnimations;
} M09_M09_Civilian_root_enter_Children;

f32 M09_M09_Civilian_root_enter(ScriptState *pSS) {
    typedef struct SC_GCC_LAYOUT {
        u8 beforeNextState[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, idleState)];
        const STATECONTROLLER *nextState;
        uptr beforeResponses[3];
        u8 beforeResponsesTail[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, impactLevel) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, alertLevel)];
        s32 responseD4;
        u8 beforeResponseE0[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, shotLevel) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, moaningLevel)];
        s32 responseE0;
        s32 responseE4;
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, civilianWeddingFlags) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, strangulatedLevel)];
        u32 reactionEnabled : 1;
        u32 reactionDone : 1;
        u32 : 6;
        s8 repeatCount;
        s8 conversation;
        s8 chatLine;
        s8 complaintCount;
        u8 padding[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, lastComplaintTime) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, unknown2A5)];
        f32 lastComplaintTime;
        f32 reactionChance;
        REF lookAtTarget;
        REF emptyGlass;
        REF useableObject;
        u8 beforeGlassCollector[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, drinkWaiter) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, shootingTarget)];
        REF glassCollector;
        u32 beforeSavedResult;
        sptr savedResult;
    } CivilianVariables;
    typedef char check_civilian_variables[(sizeof(void *) != 4 || sizeof(CivilianVariables) == 0x2CC) ? 1 : -1];
    typedef struct {
        u8 beforeBlackWidow[SC_MEMBER_OFFSET(M09_M09_Levelcontrol_Variables, weddingTarget)];
        REF blackWidow;
        u8 beforeFirstTarget[SC_MEMBER_OFFSET(M09_M09_Levelcontrol_Variables, firstTarget) - SC_MEMBER_END(M09_M09_Levelcontrol_Variables, weddingTarget)];
        ScriptReference firstTarget;
    } M09LevelControlVariables;
    enum { NoChat = -1,
        DefaultResponse = 3 };
    REF *const levelControl = (REF *)&M09_M09_Civilian_savedLevelControl;
#define savedBlackWidow M09_M09_Civilian_savedBlackWidow
#define savedFirstTarget M09_M09_Civilian_savedFirstTarget
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    CivilianVariables *variables = pSS->m_pScriptVariables;
    const M09LevelControlVariables *levelVariables;
    ScriptState *levelControlState;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M09_M09_Civilian_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Civilian_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->reactionEnabled = 1;
        variables->reactionDone = 0;
        variables->reactionChance = 0.7f;
        variables->glassCollector = 0;
        variables->emptyGlass = 0;
        variables->repeatCount = 0;
        variables->savedResult = 0;
        variables->chatLine = NoChat;
        variables->conversation = NoChat;
        variables->lookAtTarget = 0;
        variables->lastComplaintTime = 0.0f;
        variables->complaintCount = 0;
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Civilian_PlayGestureAnimations_fc);
        return SC_CONTINUE;
    case 3:
        if (*levelControl == 0) {
            *levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m09.m09_levelcontrol");
        }
        levelControlState = SF.GetAlienScriptState(*levelControl);
        if (levelControlState == NULL) {
            return SC_TERMINATE;
        }
        levelVariables = levelControlState->m_pScriptVariables;
        savedFirstTarget = levelVariables->firstTarget;
        savedBlackWidow = levelVariables->blackWidow;
        if (variables->useableObject != 0) {
            variables->nextState = &M09_M09_Civilian_UseObjectState;
        }
        variables->responseD4 = DefaultResponse;
        variables->responseE0 = DefaultResponse;
        variables->responseE4 = DefaultResponse;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
#undef savedBlackWidow
#undef savedFirstTarget
}

f32 M09_M09_Civilian_HandOverEmptyGlassState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->drinkWaiter);
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_HandOverEmptyGlassState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Civilian_HandOverEmptyGlassState_run_Children;

f32 M09_M09_Civilian_HandOverEmptyGlassState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned;
        u8 animate : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        u8 handedOver : 1;
        u8 : 7;
        u8 padding[3];
        REF actor;
        REF glass;
    } HandOverArguments;
    typedef struct {
        LocalVarEntry header;
        volatile u8 turned : 1;
        volatile u8 handedOver : 1;
        u8 : 6;
        u8 padding[SC_MEMBER_OFFSET(M09_M09_Civilian_HandOverEmptyGlassState_run_Frame, glassEvent) - (SC_MEMBER_OFFSET(M09_M09_Civilian_HandOverEmptyGlassState_run_Frame, frameFlags) + 1)];
        volatile ZSC_EVENT glassEvent;
        volatile REF glass;
    } HandOverFrame;
    typedef char check_hand_over_frame[(sizeof(void *) != 4 || sizeof(HandOverFrame) == 0x24) ? 1 : -1];
    enum { MinimumFrameSize = sizeof(M09_M09_Civilian_HandOverEmptyGlassState_run_Children),
        Idle = 3 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    HandOverFrame *frame;
    M09_M09_Civilian_Variables *variables;
    u16 requiredSize;
    u16 frameSize = MinimumFrameSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (HandOverFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, Idle)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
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
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = variables->drinkWaiter;
        turn->animate = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        HandOverArguments *handOver = (HandOverArguments *)pFrame->m_pNextVariables;
        frame->turned = ((const TurnArguments *)handOver)->turned;
        handOver->actor = pSS->m_rThis;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        handOver->glass = variables->emptyGlass;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->handedOver = ((const HandOverArguments *)pFrame->m_pNextVariables)->handedOver;
        frame->glass = variables->emptyGlass;
        frame->glassEvent.pData = (void *)&frame->glass;
        frame->glassEvent.zmsg = MSG_m09_hereisemptyglass;
        SF.SendCommand(variables->drinkWaiter, frame->glassEvent.zmsg, frame->glassEvent.pData, pSS->m_rThis);
        variables->emptyGlass = 0;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        variables->drinkWaiter = 0;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, Idle));
        return SC_CONTINUE;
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

f32 M09_M09_Civilian_WalkToToiletState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        M09_M09_Civilian_savedWalkingToToilet = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_WalkToToiletState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        M09_M09_Civilian_savedWalkingToToilet = 0;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Civilian_WalkToToiletState_on_m09_youshouldtakeapiss(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Civilian_WalkToToiletState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_youshouldtakeapiss:
        M09_M09_Civilian_WalkToToiletState_on_m09_youshouldtakeapiss(pSS, msg, pData);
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

f32 M09_M09_Civilian_WalkToToiletState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct LevelControlVars {
        u8 pad_000[0x4C];
        REF targetSpot;
    };
    struct MoveToSpotFrame {
        LocalVarEntry header;
        s32 moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        REF spot;
        const FUNCTIONCONTROLLER *callback;
    };
    typedef char check_civ_s5_layout[(sizeof(void *) != 4 || (sizeof(struct LevelControlVars) == 0x50 && sizeof(struct MoveToSpotFrame) == 0x18 && sizeof(struct MoveToSpotArgs) == 0x24)) ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Civilian_WalkToToiletState_run_Frame *frame = (M09_M09_Civilian_WalkToToiletState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        ScriptState *levelControl;
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *moveArgs;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
        levelControl = SF.GetAlienScriptState(M09_M09_Civilian_savedLevelControl);
        if (levelControl == NULL) {
            return SC_TERMINATE;
        }
        moveArgs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        moveArgs->waypoint = ((const struct LevelControlVars *)levelControl->m_pScriptVariables)->targetSpot;
        moveArgs->followUp = NULL;
        moveArgs->faceWaypoint = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

void M09_M09_Civilian_Imports(ScriptState *pSS) {
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->spot, sizeof(pScriptVariables->spot));
    SF.Input(&pScriptVariables->shootingTarget, sizeof(pScriptVariables->shootingTarget));
    SF.Input(&pScriptVariables->loungeSpot, sizeof(pScriptVariables->loungeSpot));
}

f32 M09_M09_Civilian_PlayGestureAnimations(ScriptState *pSS) {
    Alllevels_Basefunc_ResolveAnimationId_Frame *next;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next2;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next3;
    LocalVarEntry *pFrame;
    volatile M09_M09_Civilian_PlayGestureAnimations_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M09_M09_Civilian_PlayGestureAnimations_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next3 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next3->name = "/AI/Point_Direction";
        next3->currentClip = M09_M09_Civilian_savedAnim_AI_Point_Direction;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next->name = "/_Special/Clap";
        vframe->shrug = next->result;
        M09_M09_Civilian_savedAnim_AI_Point_Direction = vframe->shrug;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Civilian_savedAnim__Special_Clap;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next2->name = "/Eat_Drink/UB_Drink_Drink";
        vframe->clapAnim = (u16)next2->result;
        M09_M09_Civilian_savedAnim__Special_Clap = vframe->clapAnim;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Civilian_savedAnim_Eat_Drink_UB_Drink_Drink;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 4:
        vframe->drinkAnim = ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->result;
        M09_M09_Civilian_savedAnim_Eat_Drink_UB_Drink_Drink = vframe->drinkAnim;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_LookAtHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Strange;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_LookAtHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Civilian_LookAtHitmanState_run_Children;

f32 M09_M09_Civilian_LookAtHitmanState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Civilian_LookAtHitmanState_run_Frame *frame;
    volatile M09_M09_Civilian_LookAtHitmanState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Civilian_LookAtHitmanState_run_Children);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Civilian_LookAtHitmanState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Civilian_LookAtHitmanState_run_Frame *)pFrame;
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
        ScriptImports.Zactor__Lookat(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnFlags = (vframe->turnFlags & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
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

f32 M09_M09_Civilian_WatchCheerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_WatchCheerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Civilian_WatchCheerState_run_Children;

f32 M09_M09_Civilian_WatchCheerState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CivilianVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, shootingTarget)];
        REF watchTarget;
    };
    struct WatchCheerFrame {
        LocalVarEntry header;
        volatile FlagBits8 lookFlags;
        volatile u8 clapCount;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        volatile uptr target;
    };
    struct PlayPointArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlayClapArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15;
        volatile anim clip;
    };
    typedef char check_civ_s7_layout[(sizeof(void *) != 4 || (sizeof(struct CivilianVars) == 0x2C0 && sizeof(struct WatchCheerFrame) == 0x18 && sizeof(struct LookAtArgs) == 0x20 && sizeof(struct PlayPointArgs) == 0x1C && sizeof(struct PlayClapArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Civilian_WatchCheerState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct CivilianVars *vars = (const struct CivilianVars *)pSS->m_pScriptVariables;
    struct WatchCheerFrame *frame = (struct WatchCheerFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        struct LookAtArgs *lookArgs = (struct LookAtArgs *)pFrame->m_pNextVariables;
        lookArgs->target = vars->watchTarget;
        lookArgs->flags.b0 = 0;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->lookFlags.b0 = ((const struct LookAtArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, vars->watchTarget);
        if (0.5f < ScriptImports.Engine__Random()) {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *pointArgs =
                (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            pointArgs->clip = M09_M09_Civilian_savedAnim_AI_Point_Direction;
            pointArgs->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 3:;
        } else {
            struct PlayClapArgs *clapArgs = (struct PlayClapArgs *)pFrame->m_pNextVariables;
            clapArgs->clip = M09_M09_Civilian_savedAnim__Special_Clap;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)clapArgs)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 4:;
        }
        frame->clapCount = 0;
    case 5:
    case 8:
clap_loop:
        if ((s8)frame->clapCount < 3) {
            struct PlayClapArgs *clapArgs = (struct PlayClapArgs *)pFrame->m_pNextVariables;
            clapArgs->clip = M09_M09_Civilian_savedAnim__Special_Clap;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)clapArgs)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 6:
    case 7:
        frame->clapCount++;
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
        goto clap_loop;
    case 10:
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

void M09_M09_Civilian_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData) {
    const M09_M09_Civilian_Variables *variables = pSS->m_pScriptVariables;
    ZSC_EVENT event;
    REF guest;

    event.zmsg = MSG_m09_comegetemptyglass;
    guest = pSS->m_rThis;
    event.pData = &guest;
    SF.SendCommand(variables->drinkWaiter, event.zmsg, event.pData, pSS->m_rThis);
}

void M09_M09_Civilian_on_m09_abortwedding(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    if (pScriptVariables->loungeSpot != 0) {
        pScriptVariables->idleState = &M09_M09_Civilian_UseObjectState;
        if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
            __ob_rt_call(pSS, frame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        }
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Civilian_on_m09_chatcouple(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m09_chatcouple_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        pScriptVariables->chatLine = payload->chatFlagA;
        pScriptVariables->conversation = payload->chatFlagB;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Civilian_CoupleChatState;
        __ob_rt_call_state(pSS, stateFrame, 0xF, &__ob_rt_change_state);
    } else {
        SF.SendCommand(M09_M09_Civilian_savedBlackWidow, MSG_goneutral, NULL, pSS->m_rThis);
    }
    SF.Free(stateFrame);
}

void M09_M09_Civilian_on_m09_drinkoffer(ScriptState *pSS, ZMSG msg, void *pData) {
    struct CivilianVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, perception.level)];
        u32 alertState;
        u8 pad_06C[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, civilianWeddingFlags) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, perception.dress)];
        ScriptFlagWord behaviorFlags;
        u8 pad_2A4[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, reactionChance) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, complaintCount)];
        f32 acceptChance;
        u8 pad_2B0[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, emptyGlass) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, lookAtTarget)];
        REF drinkGlass;
        u8 pad_2B8[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, drinkWaiter) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, loungeSpot)];
        REF drinkWaiter;
    };
    struct DrinkOfferData {
        REF waiter;
        REF glass;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char check_civ_offer_layout[(sizeof(void *) != 4 || (sizeof(struct CivilianVars) == 0x2C4 && sizeof(struct DrinkOfferData) == 0x8 && sizeof(struct StateChangeArgs) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(ScriptStateTransitionFrame) };

    struct CivilianVars *vars = (struct CivilianVars *)pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (vars->alertState < 3U) {
        const struct DrinkOfferData *offer = (const struct DrinkOfferData *)pData;
        vars->drinkWaiter = offer->waiter;
        vars->drinkGlass = offer->glass;
        if (vars->behaviorFlags.bits.b0 && ScriptImports.Engine__Random() < vars->acceptChance) {
            ((struct StateChangeArgs *)frame)->state = &M09_M09_Civilian_AcceptDrinkState;
            __ob_rt_call_state(pSS, frame, 0xC, &__ob_rt_change_state);
        } else {
            ((struct StateChangeArgs *)frame)->state =
                SC_VIRTUAL_STATE(pSS, VState_DeclineDrinkState);
            __ob_rt_call_state(pSS, frame, 0xD, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M09_M09_Civilian_on_m09_fireworksend(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 0x11, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Civilian_on_m09_heretopickupemptyglass(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Civilian_HandOverEmptyGlassState;
        __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Civilian_on_m09_stoplookat(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
    pScriptVariables->savedResult = 0;
}

void M09_M09_Civilian_on_m09_waitforme(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m09_waitforme_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        pScriptVariables->lookAtTarget = payload->lookAtTarget;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Civilian_WaitForWaiterState;
        __ob_rt_call_state(pSS, stateFrame, 0x10, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Civilian_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 lSize;
    LocalVarEntry *stateFrame;
    s32 civilianWeddingFlags2;
    u32 inputSize;
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    lSize = sizeof(ScriptStateTransitionFrame);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    stateFrame = SF.Alloc(lSize);
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    civilianWeddingFlags2 = pScriptVariables->civilianWeddingFlags;
    if (!(civilianWeddingFlags2 & 2)) {
        if (((sptr)pScriptVariables->spot) != 0) {
            pScriptVariables->civilianWeddingFlags = civilianWeddingFlags2 | 2;
            pScriptVariables->idleState = &M09_M09_Civilian_ReturnGlassAndWalkToSpotState;
            if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
                __ob_rt_call(pSS, stateFrame, 9, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            }
        } else if ((pScriptVariables->shootingTarget != 0) && ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious)) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Civilian_WatchCheerState;
            __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

void M09_M09_Civilian_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->loungeSpot != 0) {
        pScriptVariables->idleState = &M09_M09_Civilian_UseObjectState;
        if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Civilian_ClapState;
            __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

void M09_M09_Civilian_on_m09_youshouldtakeapiss(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Civilian_WalkToToiletState;
        __ob_rt_call_state(pSS, stateFrame, 0x12, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

typedef union {
    M09_M09_Civilian_LookAtTargetUnlessFighting_Frame M09_M09_Civilian_LookAtTargetUnlessFighting;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Civilian_on_perception_Children;

void M09_M09_Civilian_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    struct CivilianVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, perception.level)];
        u32 alertState;
        u8 pad_06C[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, civilianWeddingFlags) + 1 - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, perception.dress)];
        s8 warningLevel;
        u8 pad_2A2[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, complaintCount) - (SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, civilianWeddingFlags) + 2)];
        u8 seenWeaponCount;
        u8 pad_2A5[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, lastComplaintTime) - SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, unknown2A5)];
        f32 lastSeenWeaponTime;
    };
    struct LevelControlVars {
        u8 pad_000[4];
        ScriptFlagWord flags;
    };
    struct PerceptionEvent {
        s32 type;
        f32 distance;
        u8 pad_08[0xC];
        REF actor;
        u8 pad_18[8];
        f32 timestamp;
        s32 subtype;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct ReactTargetArgs {
        LocalVarEntry header;
        volatile REF target;
    };
    typedef char check_civ_perc_layout[(sizeof(void *) != 4 || (sizeof(struct CivilianVars) == 0x2AC && sizeof(struct LevelControlVars) == 0x8 && sizeof(struct PerceptionEvent) == 0x28 && sizeof(struct StateChangeArgs) == 0x20 && sizeof(struct ReactTargetArgs) == 0x18)) ? 1 : -1];
    enum {
        CallFrameSize = sizeof(M09_M09_Civilian_on_perception_Children),
        PERC_WeaponA = 0x13,
        PERC_Trespass = 0x15,
        PERC_WeaponB = 0x19,
        PERC_SubtypeAlert = 0xB
    };

    struct CivilianVars *vars = (struct CivilianVars *)pSS->m_pScriptVariables;
    const struct PerceptionEvent *ev = (const struct PerceptionEvent *)pData;
    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    s32 percType;

    if (frame == NULL) {
        ZDebugBreak();
    }
    percType = ev->type;
    if (percType == PERC_WeaponA || percType == PERC_WeaponB) {
        REF actor;
        if (ScriptImports.Fightcontroller__Iscombathappening()) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                void (*processMsg)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                pSS->m_pMessageHandler = handler->m_pParentCreator;
                if (processMsg != NULL) {
                    processMsg(pSS, msg, pData);
                    break;
                }
            }
        }
        actor = ev->actor;
        if (actor == Alllevels_Perceptionconverter_savedHitman) {
            v3 pos;
            ScriptImports.Scene__Getobjectposition(&pos, actor);
            if (!(1000.0f < pos.y)) {
                ScriptState *levelControl;
                *(struct PerceptionEvent *)&M09_M09_Civilian_savedHitmanPerception = *ev;
                levelControl = SF.GetAlienScriptState(M09_M09_Civilian_savedLevelControl);
                if (levelControl == NULL) {
                    SF.Sleep(-2.0f);
                    return;
                }
                if (ScriptImports.Scene__Getisinoutsidelocation(pSS->m_rThis) == 0 &&
                    ScriptImports.Silevelcontrol__Ishitmaninoutsidelocation() == 0 &&
                    !((const struct LevelControlVars *)levelControl->m_pScriptVariables)->flags.bits.b7) {
                    while (pSS->m_pMessageHandler != NULL) {
                        const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                        void (*processMsg)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                        pSS->m_pMessageHandler = handler->m_pParentCreator;
                        if (processMsg != NULL) {
                            processMsg(pSS, msg, pData);
                            break;
                        }
                    }
                } else if (ev->distance < 1500.0f) {
                    if (ScriptImports.Engine__Gettime() - vars->lastSeenWeaponTime < 5.0f) {
                        vars->seenWeaponCount++;
                    } else {
                        vars->seenWeaponCount = 0;
                    }
                    vars->lastSeenWeaponTime = ScriptImports.Engine__Gettime();
                    if (ev->distance < 200.0f) {
                        if (vars->alertState < 3U &&
                            3.0f < ScriptImports.Engine__Gettime() - M09_M09_Civilian_savedStatic7) {
                            M09_M09_Civilian_savedStatic7 = ScriptImports.Engine__Gettime();
                            ((struct StateChangeArgs *)frame)->state = &M09_M09_Civilian_WarnHitmanState;
                            __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
                        }
                    } else if (vars->alertState < 2U) {
                        if ((s8)vars->seenWeaponCount >= 3) {
                            ((struct StateChangeArgs *)frame)->state = &M09_M09_Civilian_LookAtHitmanState;
                            __ob_rt_call_state(pSS, frame, 4, &__ob_rt_change_state);
                        } else {
                            ((volatile M09_M09_Civilian_LookAtTargetUnlessFighting_Frame *)frame)->target =
                                Alllevels_Perceptionconverter_savedHitman;
                            __ob_rt_call_any(pSS, frame, 5, &M09_M09_Civilian_LookAtTargetUnlessFighting_fc);
                        }
                    }
                }
            }
        } else {
            ((volatile M09_M09_Civilian_LookAtTargetUnlessFighting_Frame *)frame)->target = actor;
            __ob_rt_call_any(pSS, frame, 6, &M09_M09_Civilian_LookAtTargetUnlessFighting_fc);
        }
    } else if (percType == PERC_Trespass) {
        ScriptState *levelControl;
        if (ScriptImports.Fightcontroller__Iscombathappening()) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                void (*processMsg)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                pSS->m_pMessageHandler = handler->m_pParentCreator;
                if (processMsg != NULL) {
                    processMsg(pSS, msg, pData);
                    break;
                }
            }
        } else {
            levelControl = SF.GetAlienScriptState(M09_M09_Civilian_savedLevelControl);
            if (levelControl == NULL) {
                SF.Sleep(-2.0f);
                return;
            }
            if (ScriptImports.Scene__Getisinoutsidelocation(pSS->m_rThis) == 0 &&
                ScriptImports.Scene__Getisinoutsidelocation(M09_M09_Civilian_savedHitmanPerception.source) == 0 &&
                ScriptImports.Silevelcontrol__Ishitmaninoutsidelocation() == 0 &&
                !((const struct LevelControlVars *)levelControl->m_pScriptVariables)->flags.bits.b7) {
                while (pSS->m_pMessageHandler != NULL) {
                    const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                    void (*processMsg)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                    pSS->m_pMessageHandler = handler->m_pParentCreator;
                    if (processMsg != NULL) {
                        processMsg(pSS, msg, pData);
                        break;
                    }
                }
            } else if (ev->distance < 500.0f) {
                levelControl = SF.GetAlienScriptState(M09_M09_Civilian_savedLevelControl);
                if (levelControl == NULL) {
                    SF.Sleep(-2.0f);
                    return;
                }
                if (ev->distance < 200.0f ||
                    (ScriptImports.Scene__Getisinoutsidelocation(ev->actor) == 0 &&
                        ScriptImports.Silevelcontrol__Ishitmaninoutsidelocation() == 0 &&
                        !((const struct LevelControlVars *)levelControl->m_pScriptVariables)->flags.bits.b7)) {
                    if (ScriptImports.Engine__Gettime() - M09_M09_Civilian_savedHitmanPerception.time < 5.0f) {
                        if (vars->alertState < 3U &&
                            3.0f < ScriptImports.Engine__Gettime() - M09_M09_Civilian_savedStatic7) {
                            M09_M09_Civilian_savedStatic7 = ScriptImports.Engine__Gettime();
                            ((struct StateChangeArgs *)frame)->state = &M09_M09_Civilian_WarnHitmanState;
                            __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
                        }
                    } else {
                        vars->warningLevel = 0;
                    }
                    if (vars->alertState < 2U) {
                        ((volatile M09_M09_Civilian_LookAtTargetUnlessFighting_Frame *)frame)->target = ev->actor;
                        __ob_rt_call_any(pSS, frame, 8, &M09_M09_Civilian_LookAtTargetUnlessFighting_fc);
                    }
                }
            }
        }
    } else if ((percType == 1 || percType == 2) && ev->subtype == PERC_SubtypeAlert) {
        if (vars->alertState >= 3U) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                void (*processMsg)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                pSS->m_pMessageHandler = handler->m_pParentCreator;
                if (processMsg != NULL) {
                    processMsg(pSS, msg, pData);
                    break;
                }
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
            void (*processMsg)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
            pSS->m_pMessageHandler = handler->m_pParentCreator;
            if (processMsg != NULL) {
                processMsg(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

typedef union {
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M09_M09_Civilian_LookAtTargetUnlessFighting_Frame M09_M09_Civilian_LookAtTargetUnlessFighting;
} M09_M09_Civilian_StartPriestGuestChat_Children;

f32 M09_M09_Civilian_StartPriestGuestChat(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Levelcontrol_Variables, listeners)];
        u32 flags;
    } M09LevelControlVariables;
    typedef struct {
        LocalVarEntry header;
        s32 firstChatResult;
        s32 secondChatResult;
        volatile f32 timeSinceLastChat;
    } PriestChatFrame;
    typedef char check_priest_chat_frame[(sizeof(void *) != 4 || sizeof(PriestChatFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } SpeechArguments;
    enum { HitmanInPriestSuit = 1 << 10 };
    REF *const levelControl = (REF *)&M09_M09_Civilian_savedLevelControl;
    f32 *const lastChatTime = &M09_M09_Civilian_savedStatic8;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PriestChatFrame *frame = (PriestChatFrame *)pFrame;
    const M09_M09_Civilian_Variables *variables = pSS->m_pScriptVariables;
    ScriptState *levelControlState;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M09_M09_Civilian_StartPriestGuestChat_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Civilian_StartPriestGuestChat_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        levelControlState = SF.GetAlienScriptState(*levelControl);
        if (levelControlState == NULL) {
            return SC_TERMINATE;
        }
        if (!(((M09LevelControlVariables *)levelControlState->m_pScriptVariables)->flags & HitmanInPriestSuit)) {
            break;
        }
        frame->timeSinceLastChat = ScriptImports.Engine__Gettime() - *lastChatTime;
        if (20.0f < frame->timeSinceLastChat) {
            *lastChatTime = ScriptImports.Engine__Gettime();
            ((LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call_any(pSS, pFrame, 2, &M09_M09_Civilian_LookAtTargetUnlessFighting_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        if (variables->gender == 0) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M09/Dialogue/PriestGuestChat1/M09_PGC1_01CRGM";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M09/Dialogue/PriestGuestChat2/M09_PGC2_01CRGF";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        frame->firstChatResult = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        frame->secondChatResult = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *frame;
    volatile M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *vframe;
    LocalVarEntry *child;
    u32 perceptionLevel;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (volatile M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Civilian_StartPriestGuestChat_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Civilian_StartPriestGuestChat_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->flagsMask = 0xF3000000;
        if ((vframe->flagsLo & VISIBLE_Attacking) && (vframe->flagsHi & vframe->flagsMask) == ATTACK_Firing) {
            frame->result = pScriptVariables->perception.level;
cleanup_next_frame:
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
        if (!(vframe->flagsHi & vframe->flagsMask)) {
            if (!(vframe->flagsLo & VISIBLE_VisiblyArmed)) {
            } else {
                perceptionLevel = pScriptVariables->perception.level;
                if (perceptionLevel < 3U) {
                    frame->result = perceptionLevel;
                    goto cleanup_next_frame;
                }
            }
            if (pScriptVariables->perception.level == eInterestlevel_Neutral && vframe->level == 0) {
                if (vframe->perception.type == ePerceptionType_HitmanVisible && vframe->perception.distance < 400.0f) {
                    __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_StartPriestGuestChat_fc);
                    return SC_CONTINUE;
                }
            }
        }
    case 2:
        frame->result = vframe->level;
        goto cleanup_next_frame;
    }
    goto cleanup_next_frame;
}

void M09_M09_Civilian_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingover:
        M09_M09_Civilian_on_m09_weddingover(pSS, msg, pData);
        return;
    case MSG_m09_weddingbell:
        M09_M09_Civilian_on_m09_weddingbell(pSS, msg, pData);
        return;
    case MSG_consumeobjectthreadinterrupted:
        M09_M09_Civilian_on_consumeobjectthreadinterrupted(pSS, msg, pData);
        return;
    case MSG_perception:
        M09_M09_Civilian_on_perception(pSS, msg, pData);
        return;
    case MSG_m09_stoplookat:
        M09_M09_Civilian_on_m09_stoplookat(pSS, msg, pData);
        return;
    case MSG_m09_heretopickupemptyglass:
        M09_M09_Civilian_on_m09_heretopickupemptyglass(pSS, msg, pData);
        return;
    case MSG_m09_drinkoffer:
        M09_M09_Civilian_on_m09_drinkoffer(pSS, msg, pData);
        return;
    case MSG_m09_youshouldtakeapiss:
        M09_M09_Civilian_on_m09_youshouldtakeapiss(pSS, msg, pData);
        return;
    case MSG_m09_abortwedding:
        M09_M09_Civilian_on_m09_abortwedding(pSS, msg, pData);
        return;
    case MSG_m09_chatcouple:
        M09_M09_Civilian_on_m09_chatcouple(pSS, msg, pData);
        return;
    case MSG_m09_fireworksend:
        M09_M09_Civilian_on_m09_fireworksend(pSS, msg, pData);
        return;
    case MSG_m09_waitforme:
        M09_M09_Civilian_on_m09_waitforme(pSS, msg, pData);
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

f32 M09_M09_Civilian_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Civilian_root_enter_fc);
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

void M09_M09_Civilian_WarnHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    s32 perceptionType;

    perceptionType = payload->type;
    if ((perceptionType != ePerceptionType_Sound_Shot) && (perceptionType != ePerceptionType_Sound_SilentShot)) {
        if (perceptionType != ePerceptionType_Sound_Impact) {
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
}

void M09_M09_Civilian_WarnHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M09_M09_Civilian_WarnHitmanState_on_perception(pSS, msg, pData);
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

f32 M09_M09_Civilian_WarnHitmanState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Civilian_WarnHitman_Frame);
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_WarnHitman_fc);
        return SC_CONTINUE;
    case 2:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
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

typedef union {
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptSendPerceptionFrame SendPerception;
} M09_M09_Civilian_WarnHitman_Children;

f32 M09_M09_Civilian_WarnHitman(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CivilianVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, gender)];
        s32 gender;
        u8 pad_290[0x11];
        u8 warningLevel;
    };
    struct WarnHitmanFrame {
        LocalVarEntry header;
        volatile FlagBits8 lookFlags;
        u8 pad_15[3];
        volatile s32 speechResult1;
        volatile s32 speechResult2;
        volatile f32 speechRoll;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        volatile uptr target;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    struct DrawWeaponArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    struct AlertGuardsArgs {
        LocalVarEntry header;
        REF target;
        SC_POINTER_TYPED_WORD(const void *)extraData;
        s32 alertLevel;
        s32 alertType;
    };
    typedef char check_civ_warn_layout[(sizeof(void *) != 4 || (sizeof(struct CivilianVars) == 0x2A4 && sizeof(struct WarnHitmanFrame) == 0x24 && sizeof(struct LookAtArgs) == 0x20 && sizeof(struct PlaySpeechArgs) == 0x1C && sizeof(struct DrawWeaponArgs) == 0x18 && sizeof(struct AlertGuardsArgs) == 0x24)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Civilian_WarnHitman_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct CivilianVars *vars = (struct CivilianVars *)pSS->m_pScriptVariables;
    struct WarnHitmanFrame *frame = (struct WarnHitmanFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        struct LookAtArgs *lookArgs = (struct LookAtArgs *)pFrame->m_pNextVariables;
        lookArgs->target = Alllevels_Perceptionconverter_savedHitman;
        lookArgs->flags.b0 = 1;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        s8 level;
        frame->lookFlags.b0 = ((const struct LookAtArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->warningLevel++;
        level = (s8)vars->warningLevel;
        switch (level) {
        case 1:
            if (vars->gender == 0) {
                frame->speechRoll = ScriptImports.Engine__Random();
                if (frame->speechRoll < 0.5f) {
                    ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                        "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_02WGM";
                    __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
                    return SC_CONTINUE;
                }
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_03WGM";
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            break;
        case 2:
            if (vars->gender == 0) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis,
                    "/M09/Oneliners/RedNeckWarningLevel2/M09_RNWS2_02WGM");
                if (ScriptImports.Zhm3Actor__Getweapon(pSS->m_rThis) != 0) {
                    ((struct DrawWeaponArgs *)pFrame->m_pNextVariables)->flags.b0 = 1;
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_DrawWeapon_fc);
                    return SC_CONTINUE;
                }
            }
            break;
        default: {
            volatile struct AlertGuardsArgs *alertArgs;
            if (vars->gender == 0) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis,
                    "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_01WGM");
            }
            alertArgs = (volatile struct AlertGuardsArgs *)pFrame->m_pNextVariables;
            alertArgs->alertType = 2;
            alertArgs->alertLevel = eInterestlevel_Threatening;
            alertArgs->target = Alllevels_Perceptionconverter_savedHitman;
            alertArgs->extraData = 0;
            __ob_rt_call(pSS, pFrame, 6, &SendPerception_fc);
            return SC_CONTINUE;
        }
        }
        break;
    }
    case 3:
        frame->speechResult1 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        frame->speechResult2 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        break;
    case 5:
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Civilian_StaticImports(ScriptState *pSS) {
}

void M09_M09_Civilian_Initialize(void) {
    M09_M09_Civilian_savedAnim_AI_Point_Direction = 0;
    M09_M09_Civilian_savedStatic8 = -99.0f;
    M09_M09_Civilian_savedAnim__Special_Clap = 0;
    M09_M09_Civilian_savedAnim_Eat_Drink_UB_Drink_Drink = 0;
    M09_M09_Civilian_savedFirstTarget = 0;
    M09_M09_Civilian_savedBlackWidow = 0;
    M09_M09_Civilian_savedWalkingToToilet = 0;
    M09_M09_Civilian_savedLevelControl = 0;
    M09_M09_Civilian_savedStatic7 = 0.0f;
}

f32 M09_M09_Civilian_UseObjectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u8 stateFlags;
    M09_M09_Civilian_UseObjectState_Variables *pStateVariables;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        stateFlags = *(u8 *)&pStateVariables->useFlags | 1;
        *(u8 *)&pStateVariables->useFlags = stateFlags;
        if (pScriptVariables->loungeSpot != 0) {
            *(u8 *)&pStateVariables->useFlags = stateFlags | 1;
            break;
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
} M09_M09_Civilian_UseObjectState_run_Children;

f32 M09_M09_Civilian_UseObjectState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CivilianVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Civilian_Variables, loungeSpot)];
        REF usableTarget;
    };
    struct UseObjectStateVars {
        FlagBits8 flags;
    };
    struct UseObjectFrame {
        LocalVarEntry header;
        volatile s32 returnMoveResult;
        volatile REF usableScript;
        volatile s32 approachMoveResult;
    };
    struct MoveToTargetArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    typedef char check_civ_s9_layout[(sizeof(void *) != 4 || (sizeof(struct CivilianVars) == 0x2BC && sizeof(struct UseObjectStateVars) == 0x1 && sizeof(struct UseObjectFrame) == 0x20 && sizeof(struct MoveToTargetArgs) == 0x24)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Civilian_UseObjectState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct CivilianVars *vars = (const struct CivilianVars *)pSS->m_pScriptVariables;
    struct UseObjectStateVars *state = (struct UseObjectStateVars *)pSS->m_pStateVariables;
    struct UseObjectFrame *frame = (struct UseObjectFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayStandAnimation)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        if (state->flags.b0) {
            volatile struct MoveToTargetArgs *moveArgs;
            state->flags.b0 = 0;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            moveArgs = (volatile struct MoveToTargetArgs *)pFrame->m_pNextVariables;
            moveArgs->target = vars->usableTarget;
            moveArgs->callback = NULL;
            moveArgs->moveFlags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
call_use:
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayStandAnimation));
        return SC_CONTINUE;
    case 2:
        frame->approachMoveResult = ((const struct MoveToTargetArgs *)pFrame->m_pNextVariables)->result;
        goto call_use;
    case 3:
        frame->usableScript =
            SF.FindScriptStateByRef(vars->usableTarget, "alllevels.useable.useable_object");
        if (frame->usableScript != 0) {
            volatile struct MoveToTargetArgs *moveArgs =
                (volatile struct MoveToTargetArgs *)pFrame->m_pNextVariables;
            moveArgs->target = vars->usableTarget;
            moveArgs->callback = NULL;
            moveArgs->moveFlags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        }
        goto loop_end;
    case 4:
        frame->returnMoveResult = ((const struct MoveToTargetArgs *)pFrame->m_pNextVariables)->result;
    default:
loop_end:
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

f32 M09_M09_Civilian_DrinkState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 biteLimit;
        s32 bitesPerServing;
        REF item;
    } DrinkArguments;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(DrinkArguments);
    u16 requiredSize;
    M09_M09_Civilian_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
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
        Alllevels_Human_StartEatingBites_Frame *arguments = (Alllevels_Human_StartEatingBites_Frame *)pFrame->m_pNextVariables;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        arguments->item = variables->emptyGlass;
        arguments->biteLimit = 0;
        variables->eatDrinkAnim = M09_M09_Civilian_savedAnim_Eat_Drink_UB_Drink_Drink;
        arguments->bites = (s32)(ScriptImports.Engine__Random() * 3.0f + 2.0f);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_StartEatingBites_fc);
        return SC_CONTINUE;
    }
    case 2:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

void M09_M09_Civilian_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Civilian_UnpackStaticResources(ScriptState *pSS) {
}

f32 M09_M09_Civilian_WaitForWaiterState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->lookAtTarget);
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_WaitForWaiterState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Civilian_WaitForWaiterState_on_m09_nevermind(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Civilian_WaitForWaiterState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_nevermind:
        M09_M09_Civilian_WaitForWaiterState_on_m09_nevermind(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Civilian_WaitForWaiterState_run_Children;

f32 M09_M09_Civilian_WaitForWaiterState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Civilian_WaitForWaiterState_run_Frame *frame;
    volatile M09_M09_Civilian_WaitForWaiterState_run_Frame *vframe;
    volatile Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Civilian_WaitForWaiterState_run_Children);
    u16 inputSize;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Civilian_WaitForWaiterState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Civilian_WaitForWaiterState_run_Frame *)pFrame;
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
        next = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        next->target = pScriptVariables->lookAtTarget;
        next->quickTurnByte &= 0xFE;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->turnFlags = (frame->turnFlags & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        vframe->loopIndex = 0;
    case 3:
    case 6:
loop_check:
        if ((s8)vframe->loopIndex < 5) {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 7:
        SF.SendScriptCommand(pScriptVariables->lookAtTarget, MSG_m09_nevermind, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 9, virtualFunction);
        return SC_CONTINUE;
    case 4:
    case 5:
        vframe->loopIndex = vframe->loopIndex + 1;
        if (!__ob_rt_check_timeout(pSS, 6)) {
            goto loop_check;
        }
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

f32 M09_M09_Civilian_WaitAtWeddingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 0;
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->idleState = &M09_M09_Civilian_WaitAtWeddingSpotState;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_WaitAtWeddingSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 1;
        pScriptVariables->upperBodyLocked = 0;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Civilian_WaitAtWeddingSpotState_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Civilian_WaitAtWeddingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingbell:
        M09_M09_Civilian_WaitAtWeddingSpotState_on_m09_weddingbell(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M09_M09_Civilian_WaitAtWeddingSpotState_run_Children;

f32 M09_M09_Civilian_WaitAtWeddingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_WaitAtWeddingSpotState_run_Frame *frame;
    LocalVarEntry *child;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Civilian_WaitAtWeddingSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Civilian_WaitAtWeddingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Civilian_WaitAtWeddingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M09_M09_Civilian_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = ((uptr)variables->spot);
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M09_M09_Civilian_ClapState_on_m09_fireworksbegin(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Civilian_WatchShootingTargetState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Civilian_ClapState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_fireworksbegin:
        M09_M09_Civilian_ClapState_on_m09_fireworksbegin(pSS, msg, pData);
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

f32 M09_M09_Civilian_ClapState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = (u16)M09_M09_Civilian_savedAnim__Special_Clap;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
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

f32 M09_M09_Civilian_WeddingGuestState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->reactionEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_WeddingGuestState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->reactionEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_ReturnGlassAndWalkToSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Civilian_ReturnGlassAndWalkToSpotState;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Civilian_ReturnGlassAndWalkToSpotState_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Civilian_ReturnGlassAndWalkToSpotState_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Civilian_ReturnGlassAndWalkToSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingbell:
        M09_M09_Civilian_ReturnGlassAndWalkToSpotState_on_m09_weddingbell(pSS, MSG_m09_weddingbell, pData);
        return;
    case MSG_consumeobjectthreadinterrupted:
        M09_M09_Civilian_ReturnGlassAndWalkToSpotState_on_consumeobjectthreadinterrupted(pSS, MSG_consumeobjectthreadinterrupted, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    Alllevels_Human_PlaceLeftHandItem_Frame Alllevels_Human_PlaceLeftHandItem;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Children;

f32 M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 beforeTarget[3];
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT glassEvent;
        volatile REF glass;
        ScriptArgumentWord approachResult;
    } DropGlassFrame;
    typedef char check_drop_glass_frame[(sizeof(void *) != 4 || sizeof(DropGlassFrame) == 0x24) ? 1 : -1];
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    DropGlassFrame *frame;
    M09_M09_Civilian_Variables *variables;
    REF glass;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (DropGlassFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Civilian_ReturnGlassAndWalkToSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        glass = variables->emptyGlass;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (glass != 0 && ScriptImports.Item__Getowner(glass) == pSS->m_rThis) {
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_InterruptConsumeObjectThread_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = ((uptr)variables->spot);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        approach->followUp = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((Alllevels_Human_PlaceLeftHandItem_Frame *)pFrame->m_pNextVariables)->glass = variables->emptyGlass;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItem_fc);
        return SC_CONTINUE;
    case 3:
        frame->glass = variables->emptyGlass;
        frame->glassEvent.pData = (void *)&frame->glass;
        frame->glassEvent.zmsg = MSG_m09_comegetemptyglass;
        SF.SendCommand(variables->drinkWaiter, frame->glassEvent.zmsg, frame->glassEvent.pData, pSS->m_rThis);
        variables->emptyGlass = 0;
        variables->drinkWaiter = 0;
        pFrame->m_lFunctionIndex = 4;
        return SC_SUSPEND;
    case 5: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Civilian_WaitAtWeddingSpotState;
        frame->approachResult = ((const ApproachArguments *)next)->result;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 6:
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

f32 M09_M09_Civilian_WatchShootingTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 0;
        pScriptVariables->upperBodyLocked = 1;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->shootingTarget);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Civilian_WatchShootingTargetState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 1;
        pScriptVariables->upperBodyLocked = 0;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Civilian_WatchShootingTargetState_run_Children;

f32 M09_M09_Civilian_WatchShootingTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Civilian_WatchShootingTargetState_run_Frame *frame;
    LocalVarEntry *child;
    M09_M09_Civilian_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Civilian_WatchShootingTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Civilian_WatchShootingTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Civilian_WatchShootingTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->shootingTarget;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnResultFlags = (frame->turnResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    case 3:
    case 4:
    case 7:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->shootingTarget;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        frame->turnResultFlags = (frame->turnResultFlags & ~2) | ((((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) << 1);
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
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
