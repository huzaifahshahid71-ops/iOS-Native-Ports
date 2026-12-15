#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "payloads.h"
#include "Alllevels/Armedbartender.h"
#include "Alllevels/Armed.h"
#include "Alllevels/Useable_Useable_Barguest.h"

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
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
extern const STATECONTROLLER Alllevels_Human_AttackTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MakeActorVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SaveInterruptedState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartEatingBites_fc;
extern const STATECONTROLLER Alllevels_Human_ConsumeItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayWaitingIdle_fc;
extern const STATECONTROLLER Alllevels_Human_DropRightHandItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);

extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_RunBartenderRoutine_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_CheckReadyToServeGuest_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_CleanGlassWithCloth_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_CleanTableWithCloth_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_RequestGlass_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_ServeDrinkToGuest_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_RunBartenderRoutineState_run_fc;
const STATECONTROLLER Alllevels_Armedbartender_RunBartenderRoutineState;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_F186_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_SignalGuestTrigger_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_FinishServing_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_GreetGuest_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_ServeDrink_fc;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_root_run_fc;
const STATECONTROLLER Alllevels_Armedbartender_root;
const FUNCTIONCONTROLLER Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_fc;
#ifndef ALLLEVELS_BARTENDER_ROUTINE_IN_MODULE_SUPPORT
f32 Alllevels_Armedbartender_RunBartenderRoutine(ScriptState *pSS);
#endif
f32 Alllevels_Armedbartender_CheckReadyToServeGuest(ScriptState *pSS);
f32 Alllevels_Armedbartender_PutAwayGlassesAndCloths(ScriptState *pSS);
f32 Alllevels_Armedbartender_CleanGlassWithCloth(ScriptState *pSS);
f32 Alllevels_Armedbartender_CleanTableWithCloth(ScriptState *pSS);
f32 Alllevels_Armedbartender_root_enter(ScriptState *pSS);
f32 Alllevels_Armedbartender_RequestGlass(ScriptState *pSS);
f32 Alllevels_Armedbartender_ServeDrinkToGuest(ScriptState *pSS);
void Alllevels_Armedbartender_Imports(ScriptState *pSS);
f32 Alllevels_Armedbartender_RunBartenderRoutineState_run(ScriptState *pSS);
void Alllevels_Armedbartender_on_evguestleavingbar(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Armedbartender_on_ev_bartenderallready(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Armedbartender_on_ev_giveglass(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Armedbartender_F186(ScriptState *pSS);
f32 Alllevels_Armedbartender_SignalGuestTrigger(ScriptState *pSS);
f32 Alllevels_Armedbartender_FinishServing(ScriptState *pSS);
f32 Alllevels_Armedbartender_GreetGuest(ScriptState *pSS);
void Alllevels_Armedbartender_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Armedbartender_ServeDrink(ScriptState *pSS);
f32 Alllevels_Armedbartender_root_run(ScriptState *pSS);
void Alllevels_Armedbartender_StaticImports(ScriptState *pSS);
void Alllevels_Armedbartender_Initialize(void);
f32 Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker(ScriptState *pSS);
void Alllevels_Armedbartender_UnpackResources(ScriptState *pSS);
void Alllevels_Armedbartender_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Armedbartender_functions[] = {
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
    &Alllevels_Armedbartender_GreetGuest_fc,
    &Alllevels_Armedbartender_FinishServing_fc,
    &Alllevels_Armedbartender_ServeDrink_fc,
    &Alllevels_Armedbartender_F186_fc,
    &Alllevels_Armedbartender_RequestGlass_fc,
    &Alllevels_Armedbartender_CleanGlassWithCloth_fc,
    &Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc,
    &Alllevels_Armedbartender_CheckReadyToServeGuest_fc,
};
static const STATECONTROLLER *const Alllevels_Armedbartender_virtual_states[] = {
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
#ifndef ALLLEVELS_BARTENDER_ROUTINE_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Armedbartender_RunBartenderRoutine_fc = { Alllevels_Armedbartender_RunBartenderRoutine, sizeof(Alllevels_Armedbartender_RunBartenderRoutine_Frame), SC_LOCALS_SIZE(Alllevels_Armedbartender_RunBartenderRoutine_Frame, unknown14), 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Armedbartender_CheckReadyToServeGuest_fc = { Alllevels_Armedbartender_CheckReadyToServeGuest, sizeof(Alllevels_Armedbartender_CheckReadyToServeGuest_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc = { Alllevels_Armedbartender_PutAwayGlassesAndCloths, sizeof(Alllevels_Armedbartender_PutAwayGlassesAndCloths_Frame), SC_LOCALS_SIZE(Alllevels_Armedbartender_PutAwayGlassesAndCloths_Frame, detachedFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_CleanGlassWithCloth_fc = { Alllevels_Armedbartender_CleanGlassWithCloth, sizeof(Alllevels_Armedbartender_CleanGlassWithCloth_Frame), SC_LOCALS_SIZE(Alllevels_Armedbartender_CleanGlassWithCloth_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_CleanTableWithCloth_fc = { Alllevels_Armedbartender_CleanTableWithCloth, sizeof(Alllevels_Armedbartender_CleanTableWithCloth_Frame), SC_LOCALS_SIZE(Alllevels_Armedbartender_CleanTableWithCloth_Frame, metakeyframenr), 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_root_enter_fc = { Alllevels_Armedbartender_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_RequestGlass_fc = { Alllevels_Armedbartender_RequestGlass, sizeof(Alllevels_Armedbartender_RequestGlass_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_ServeDrinkToGuest_fc = { Alllevels_Armedbartender_ServeDrinkToGuest, sizeof(Alllevels_Armedbartender_ServeDrinkToGuest_Frame), SC_LOCALS_SIZE(Alllevels_Armedbartender_ServeDrinkToGuest_Frame, unknown1C), 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_RunBartenderRoutineState_run_fc = { Alllevels_Armedbartender_RunBartenderRoutineState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_F186_fc = { Alllevels_Armedbartender_F186, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_SignalGuestTrigger_fc = { Alllevels_Armedbartender_SignalGuestTrigger, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_FinishServing_fc = { Alllevels_Armedbartender_FinishServing, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_GreetGuest_fc = { Alllevels_Armedbartender_GreetGuest, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_ServeDrink_fc = { Alllevels_Armedbartender_ServeDrink, sizeof(Alllevels_Armedbartender_ServeDrink_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_root_run_fc = { Alllevels_Armedbartender_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_fc = { Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker, sizeof(Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame), SC_LOCALS_SIZE(Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame, x), 0 };
const STATECONTROLLER Alllevels_Armedbartender_root = { &Alllevels_Armedbartender_root_run_fc, &Alllevels_Armedbartender_root_enter_fc, 0, 0, Alllevels_Armedbartender_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER Alllevels_Armedbartender_RunBartenderRoutineState = { &Alllevels_Armedbartender_RunBartenderRoutineState_run_fc, 0, 0, 0, Alllevels_Armedbartender_functions, 2, 6, &Alllevels_Armedbartender_root, 0 };
static const SCRIPTIMPORT Alllevels_Armedbartender_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Armedbartender_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Armedbartender = {
    "Alllevels_Armedbartender",
    sizeof(Alllevels_Armedbartender_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &Alllevels_Armedbartender_root,
    &__ob_script_Alllevels_Armed,
    Alllevels_Armedbartender_virtual_states,
    Alllevels_Armedbartender_ProcessMessage,
    Alllevels_Armedbartender_Initialize,
    Alllevels_Armedbartender_statics,
    Alllevels_Armedbartender_Imports,
    Alllevels_Armedbartender_StaticImports,
    Alllevels_Armedbartender_UnpackResources,
    Alllevels_Armedbartender_UnpackStaticResources,
    Alllevels_Armedbartender_properties
};

#ifndef ALLLEVELS_BARTENDER_ROUTINE_IN_MODULE_SUPPORT
typedef union {
    Alllevels_Armedbartender_CleanGlassWithCloth_Frame Alllevels_Armedbartender_CleanGlassWithCloth;
    Alllevels_Armedbartender_CleanTableWithCloth_Frame Alllevels_Armedbartender_CleanTableWithCloth;
    Alllevels_Armedbartender_PutAwayGlassesAndCloths_Frame Alllevels_Armedbartender_PutAwayGlassesAndCloths;
    Alllevels_Armedbartender_ServeDrinkToGuest_Frame Alllevels_Armedbartender_ServeDrinkToGuest;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} Alllevels_Armedbartender_RunBartenderRoutine_Children;

f32 Alllevels_Armedbartender_RunBartenderRoutine(ScriptState *pSS) {
    typedef enum { DrinkFromGlass,
        DrinkChampagne } DrinkAnimation;
    typedef struct {
        u8 : 8;
        u8 : 1;
        u8 civilianPerception : 1;
        u8 : 2;
        u8 automaticLookAt : 1;
        u8 : 3;
        u8 beforeNextState[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, idleState) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, flags) + 0x2)];
        const STATECONTROLLER *nextState;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, civFlags) - SC_MEMBER_END(Alllevels_Armedbartender_Variables, idleState)];
        u8 : 2;
        u8 armedResponse : 1;
        u8 : 5;
        u8 beforeBartenderFlags[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, bartenderFlags) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, civFlags) + 0x1)];
        u8 servingGuest : 1;
        u8 glassRequested : 1;
        u8 readyToServe : 1;
        u8 : 5;
        u8 glassRequestOption;
        u8 padding[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, glassCloth) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, bartenderFlags) + 0x2)];
        REF glassCloth;
        REF glassRequester;
        REF tableCloth;
        REF guestScript;
        DrinkAnimation drinkAnimation;
        anim cleanGlass;
        anim cleanTable;
        anim pourDrink;
        anim stand;
        REF barMarker;
        REF firstGlass;
        REF firstGlassRest;
        REF secondGlass;
        REF secondGlassRest;
        REF guestTrigger;
    } __attribute__((aligned(4))) BartenderVariables;
    typedef char check_bartender_variables[(sizeof(void *) != 4 || sizeof(BartenderVariables) == 0x2D8) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        union {
            u8 outcomes;
            struct {
                u8 turned : 1;
                u8 : 7;
            };
        };
        u8 padding[3];
        f32 roll;
        s32 moveResult;
    } BartenderIdleFrame;
    typedef char check_bartender_idle_frame[(sizeof(void *) != 4 || sizeof(BartenderIdleFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 turnOptions;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    enum { TurnToWaypointSlot = 50,
        QuickTurn = 1,
        TurnedToWaypoint = 1,
        PlayOnce = 1 };
    u16 frameSize = sizeof(Alllevels_Armedbartender_RunBartenderRoutine_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BartenderIdleFrame *frame = (BartenderIdleFrame *)pFrame;
    volatile BartenderIdleFrame *saved = frame;
    BartenderVariables *variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next;
        u16 requiredSize;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        next = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->guestScript = 0;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = variables->barMarker;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        REF marker = variables->barMarker;
        frame->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->target = marker;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->turnOptions &= ~QuickTurn;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot));
        return SC_CONTINUE;
    }
    case 3:
        frame->outcomes = (saved->outcomes & ~TurnedToWaypoint) |
            ((Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc);
        return SC_CONTINUE;
    case 4:
        if (variables->glassRequested) {
            {
                volatile Alllevels_Armedbartender_ServeDrinkToGuest_Frame *args = (volatile Alllevels_Armedbartender_ServeDrinkToGuest_Frame *)pFrame->m_pNextVariables;
                args->requester = variables->glassRequester;
                args->option = variables->glassRequestOption;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Armedbartender_ServeDrinkToGuest_fc);
            return SC_CONTINUE;
        }
    case 5:
        frame->roll = ScriptImports.Engine__Random();
        if (saved->roll < 0.15f) {
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Armedbartender_CleanGlassWithCloth_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Armedbartender_CleanTableWithCloth_fc);
        return SC_CONTINUE;
    case 6:
    case 7:
        if (variables->glassRequested) {
            {
                volatile Alllevels_Armedbartender_ServeDrinkToGuest_Frame *args = (volatile Alllevels_Armedbartender_ServeDrinkToGuest_Frame *)pFrame->m_pNextVariables;
                args->requester = variables->glassRequester;
                args->option = variables->glassRequestOption;
            }
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Armedbartender_ServeDrinkToGuest_fc);
            return SC_CONTINUE;
        }
    case 8: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->stand;
        args->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Armedbartender_CheckReadyToServeGuest(ScriptState *pSS) {
    enum { ServingGuest = 1,
        ReadyToServe = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Armedbartender_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Armedbartender_CheckReadyToServeGuest_Frame *readiness = (Alllevels_Armedbartender_CheckReadyToServeGuest_Frame *)pFrame;
    const f32 distanceLimit = 100.0f;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(variables->bartenderFlags & ReadyToServe) || (variables->bartenderFlags & ServingGuest) ||
            distanceLimit < ScriptImports.Scene__Getdistancebetweenobjects(
                                variables->secondGlass, variables->secondGlassRest) ||
            distanceLimit < ScriptImports.Scene__Getdistancebetweenobjects(
                                variables->firstGlass, variables->firstGlassRest) ||
            ScriptImports.Item__Getowner(variables->secondGlass) != 0 ||
            ScriptImports.Item__Getowner(variables->firstGlass) != 0 ||
            ScriptImports.Dialog__Isplaying() != 0) {
            readiness->ready = 0;
        } else {
            readiness->ready = 1;
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armedbartender_PutAwayGlassesAndCloths(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 detachedFlags;
        volatile REF leftHandItem;
        volatile REF rightHandItem;
    } BartenderCleanupFrame;
    typedef struct {
        LocalVarEntry header;
        volatile u8 detached;
        volatile REF actor;
        volatile REF prop;
    } DetachArguments;
    enum { DetachedTableCloth = 1,
        DetachedGlassCloth = 2,
        ChildFrameSize = sizeof(Alllevels_Human_DetachItemFromLeftHand_Frame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BartenderCleanupFrame *cleanup = (BartenderCleanupFrame *)pFrame;
    const Alllevels_Armedbartender_Variables *variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        cleanup->rightHandItem = ScriptImports.Item__Getrhanditem(pSS->m_rThis);
        cleanup->leftHandItem = ScriptImports.Item__Getlhanditem(pSS->m_rThis);
        if (cleanup->rightHandItem == variables->firstGlass) {
            ScriptImports.Zgeom__Copyobjectposdir(variables->secondGlass, variables->secondGlassRest);
        }
        if (cleanup->leftHandItem == variables->tableCloth) {
            {
                DetachArguments *args = (DetachArguments *)pFrame->m_pNextVariables;
                args->actor = pSS->m_rThis;
                args->prop = variables->tableCloth;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
        if (cleanup->leftHandItem == variables->glassCloth) {
            {
                DetachArguments *args = (DetachArguments *)pFrame->m_pNextVariables;
                args->actor = pSS->m_rThis;
                args->prop = variables->glassCloth;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
        REF heldItem = cleanup->leftHandItem;
        if (heldItem == variables->secondGlass) {
            ScriptImports.Zgeom__Copyobjectposdir(heldItem, variables->secondGlassRest);
        }
        break;
    }
    case 2:
        ((volatile BartenderCleanupFrame *)cleanup)->detachedFlags =
            (cleanup->detachedFlags & ~DetachedTableCloth) | (((const DetachArguments *)pFrame->m_pNextVariables)->detached & 1);
        ScriptImports.Item__Hideitem(variables->tableCloth);
        break;
    case 3:
        ((volatile BartenderCleanupFrame *)cleanup)->detachedFlags =
            (cleanup->detachedFlags & ~DetachedGlassCloth) | ((((const DetachArguments *)pFrame->m_pNextVariables)->detached & 1) * DetachedGlassCloth);
        ScriptImports.Item__Hideitem(variables->glassCloth);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} Alllevels_Armedbartender_CleanGlassWithCloth_Children;

f32 Alllevels_Armedbartender_CleanGlassWithCloth(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Armedbartender_CleanGlassWithCloth_Frame *frame;
    LocalVarEntry *child;
    LocalVarEntry *next;
    Alllevels_Armedbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Armedbartender_CleanGlassWithCloth_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Armedbartender_CleanGlassWithCloth_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Armedbartender_CleanGlassWithCloth_Children);
        pFrame->m_lExitFunctionIndex = 7;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->cleanGlass;
            args->playbackMode = ANIMCON_StopMatching;
            args->from = 0.0f;
            args->to = 27.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        {
            Alllevels_Human_AttachItemToLeftHand_Frame *args = (Alllevels_Human_AttachItemToLeftHand_Frame *)next;
            args->actor = pSS->m_rThis;
            args->item = pScriptVariables->glassCloth;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->itemHandlingFlags = (frame->itemHandlingFlags & ~1) | ((volatile Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Item__Showitem(pScriptVariables->glassCloth);
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->cleanGlass;
            args->playbackMode = ANIMCON_StopMatching;
            args->from = 28.0f;
            args->to = 195.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        next = pFrame->m_pNextVariables;
        {
            Alllevels_Human_DetachItemFromLeftHand_Frame *args = (Alllevels_Human_DetachItemFromLeftHand_Frame *)next;
            args->actor = pSS->m_rThis;
            args->item = pScriptVariables->glassCloth;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 5:
        frame->itemHandlingFlags = (frame->itemHandlingFlags & ~2) | (((volatile Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->result << 1);
        ScriptImports.Item__Hideitem(pScriptVariables->glassCloth);
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->cleanGlass;
            args->playbackMode = ANIMCON_StopMatching;
            args->from = 196.0f;
            args->to = 219.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 6:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            next = pFrame->m_pNextVariables;
            {
                Alllevels_Human_DetachItemFromLeftHand_Frame *args = (Alllevels_Human_DetachItemFromLeftHand_Frame *)next;
                args->actor = pSS->m_rThis;
                args->item = pScriptVariables->glassCloth;
            }
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
lock_upper_body_anim:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        break;
    case 8:
        frame->itemHandlingFlags = (frame->itemHandlingFlags & ~4) | (((volatile Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->result << 2);
        ScriptImports.Item__Hideitem(pScriptVariables->glassCloth);
        goto lock_upper_body_anim;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
} Alllevels_Armedbartender_CleanTableWithCloth_Children;

f32 Alllevels_Armedbartender_CleanTableWithCloth(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *next3;
    LocalVarEntry *pFrame;
    Alllevels_Armedbartender_CleanTableWithCloth_Frame *frame;
    volatile Alllevels_Armedbartender_CleanTableWithCloth_Frame *vframe;
    LocalVarEntry *child;
    LocalVarEntry *next4;
    Alllevels_Armedbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Armedbartender_CleanTableWithCloth_Frame *)pFrame;
    vframe = (volatile Alllevels_Armedbartender_CleanTableWithCloth_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Armedbartender_CleanTableWithCloth_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Armedbartender_CleanTableWithCloth_Children);
        pFrame->m_lExitFunctionIndex = 7;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->cleanTable, eMeta_PICKUP);
        frame->metakeyframenr2 = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->cleanTable, eMeta_PUT_DOWN);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->cleanTable;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)(s16)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Item__Showitem(pScriptVariables->tableCloth);
        next4 = pFrame->m_pNextVariables;
        *(volatile u32 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)next4)->actor = pSS->m_rThis;
        *(volatile u32 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)next4)->item = pScriptVariables->tableCloth;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        frame->itemHandlingFlags = (frame->itemHandlingFlags & ~1) | (((Alllevels_Human_AttachItemToLeftHand_Frame *)next)->frameFlags & 1);
        *(volatile u16 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->clip = pScriptVariables->cleanTable;
        *(volatile u32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->playbackMode = ANIMCON_StopMatching;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->from = (f32)(s16)vframe->metakeyframenr;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->to = (f32)(s16)vframe->metakeyframenr2;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        next4 = pFrame->m_pNextVariables;
        *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)next4)->actor = pSS->m_rThis;
        *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)next4)->item = pScriptVariables->tableCloth;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 5:
        frame->itemHandlingFlags = (frame->itemHandlingFlags & ~2) | ((*(volatile u8 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) << 1);
        ScriptImports.Item__Hideitem(pScriptVariables->tableCloth);
        next3 = (Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next3->clip = pScriptVariables->cleanTable;
        *(volatile s32 *)&next3->playbackMode = ANIMCON_StopMatching;
        *(volatile f32 *)&next3->from = (f32)(s16)vframe->metakeyframenr2;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->to = -1.0f;
        *(volatile f32 *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 6:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            next4 = pFrame->m_pNextVariables;
            *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)next4)->actor = pSS->m_rThis;
            *(volatile u32 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)next4)->item = pScriptVariables->tableCloth;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
lock_upper_body_anim:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        break;
    case 8:
        frame->itemHandlingFlags = (frame->itemHandlingFlags & ~4) | ((*(volatile u8 *)&((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) << 2);
        ScriptImports.Item__Hideitem(pScriptVariables->tableCloth);
        goto lock_upper_body_anim;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker;
} Alllevels_Armedbartender_root_enter_Children;

f32 Alllevels_Armedbartender_root_enter(ScriptState *pSS) {
    typedef enum { DrinkFromGlass,
        DrinkChampagne } DrinkAnimation;
    typedef struct {
        u8 : 8;
        u8 : 1;
        u8 civilianPerception : 1;
        u8 : 2;
        u8 automaticLookAt : 1;
        u8 : 3;
        u8 beforeNextState[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, idleState) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, flags) + 0x2)];
        const STATECONTROLLER *nextState;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, civFlags) - SC_MEMBER_END(Alllevels_Armedbartender_Variables, idleState)];
        u8 : 2;
        u8 armedResponse : 1;
        u8 : 5;
        u8 beforeBartenderFlags[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, bartenderFlags) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, civFlags) + 0x1)];
        u8 servingGuest : 1;
        u8 glassRequested : 1;
        u8 readyToServe : 1;
        u8 : 5;
        u8 glassRequestOption;
        u8 padding[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, glassCloth) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, bartenderFlags) + 0x2)];
        REF glassCloth;
        REF glassRequester;
        REF tableCloth;
        REF guestScript;
        DrinkAnimation drinkAnimation;
        anim cleanGlass;
        anim cleanTable;
        anim pourDrink;
        anim stand;
        REF barMarker;
        REF firstGlass;
        REF firstGlassRest;
        REF secondGlass;
        REF secondGlassRest;
        REF guestTrigger;
    } __attribute__((aligned(4))) BartenderVariables;
    typedef char check_bartender_variables[(sizeof(void *) != 4 || sizeof(BartenderVariables) == 0x2D8) ? 1 : -1];
    enum { ChildFrameSize = sizeof(Alllevels_Armedbartender_root_enter_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BartenderVariables *variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->cleanTable = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Clean_Table");
        variables->cleanGlass = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Clean_Glass");
        variables->stand = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Stand");
        variables->pourDrink = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pour_Drink_Normal_Bars");
        variables->glassRequester = 0;
        variables->guestScript = 0;
        variables->readyToServe = 1;
        variables->servingGuest = 0;
        variables->glassRequested = 0;
        variables->armedResponse = 1;
        variables->civilianPerception = 0;
        variables->glassRequestOption = 0;
        variables->nextState = &Alllevels_Armedbartender_RunBartenderRoutineState;
        {
            volatile Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame *args = (volatile Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame *)pFrame->m_pNextVariables;
            args->subject = variables->firstGlass;
            args->forward = -50.87f;
            args->sideways = -32.0f;
            args->reverse = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame *args = (volatile Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame *)pFrame->m_pNextVariables;
        args->subject = variables->secondGlass;
        args->forward = -63.0f;
        args->sideways = -10.0f;
        args->reverse = 0;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_fc);
        return SC_CONTINUE;
    case 4: {
        volatile Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame *args = (volatile Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame *)pFrame->m_pNextVariables;
        args->subject = variables->guestTrigger;
        args->forward = -113.0f;
        args->sideways = -12.0f;
        args->reverse = 1;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_fc);
        return SC_CONTINUE;
    case 5:
        ScriptImports.Zgeom__Copyobjectposdir(variables->firstGlassRest, variables->firstGlass);
        ScriptImports.Zgeom__Copyobjectposdir(variables->secondGlassRest, variables->secondGlass);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armedbartender_RequestGlass(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Armedbartender_RequestGlass_Frame *vframe;
    Alllevels_Armedbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Armedbartender_RequestGlass_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->glassRequester = vframe->glassRequester;
        pScriptVariables->glassRequestOption = vframe->hasGlass;
        pScriptVariables->glassRequested = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Armedbartender_PutAwayGlassesAndCloths_Frame Alllevels_Armedbartender_PutAwayGlassesAndCloths;
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
} Alllevels_Armedbartender_ServeDrinkToGuest_Children;

f32 Alllevels_Armedbartender_ServeDrinkToGuest(ScriptState *pSS) {
    typedef enum { DrinkFromGlass,
        DrinkChampagne } DrinkAnimation;
    typedef struct {
        u8 : 8;
        u8 : 1;
        u8 civilianPerception : 1;
        u8 : 2;
        u8 automaticLookAt : 1;
        u8 : 3;
        u8 beforeNextState[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, idleState) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, flags) + 0x2)];
        const STATECONTROLLER *nextState;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, civFlags) - SC_MEMBER_END(Alllevels_Armedbartender_Variables, idleState)];
        u8 : 2;
        u8 armedResponse : 1;
        u8 : 5;
        u8 beforeBartenderFlags[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, bartenderFlags) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, civFlags) + 0x1)];
        u8 servingGuest : 1;
        u8 glassRequested : 1;
        u8 readyToServe : 1;
        u8 : 5;
        u8 glassRequestOption;
        u8 padding[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, glassCloth) - (SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, bartenderFlags) + 0x2)];
        REF glassCloth;
        REF glassRequester;
        REF tableCloth;
        REF guestScript;
        DrinkAnimation drinkAnimation;
        anim cleanGlass;
        anim cleanTable;
        anim pourDrink;
        anim stand;
        REF barMarker;
        REF firstGlass;
        REF firstGlassRest;
        REF secondGlass;
        REF secondGlassRest;
        REF guestTrigger;
    } __attribute__((aligned(4))) BartenderVariables;
    typedef char check_bartender_variables[(sizeof(void *) != 4 || sizeof(BartenderVariables) == 0x2D8) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 option;
        REF requester;
        union {
            u8 outcomes;
            struct {
                u8 placedSecondGlass : 1;
                u8 placedFirstGlass : 1;
                u8 droppedSecondGlass : 1;
                u8 droppedFirstGlass : 1;
                u8 tookFirstGlass : 1;
                u8 tookSecondGlass : 1;
                u8 : 2;
            };
        };
        s32 moveResult;
        volatile REF marker;
        v3 direction;
        v3 position;
    } ServeFrame;
    typedef char check_serve_frame[(sizeof(void *) != 4 || sizeof(ServeFrame) == 0x40) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 done;
        REF actor;
        REF item;
    } HandItemArguments;
    typedef struct {
        REF drink;
        REF drinkPosition;
        DrinkAnimation animation;
    } TakeDrinkMessage;
    enum {
        GreetGuestSlot = 183,
        FinishServingSlot = 184,
        ServeDrinkSlot = 185,
        PlacedSecondGlass = 1 << 0,
        PlacedFirstGlass = 1 << 1,
        DroppedSecondGlass = 1 << 2,
        DroppedFirstGlass = 1 << 3,
        TookFirstGlass = 1 << 4,
        TookSecondGlass = 1 << 5,
        PlayOnce = 1,
        CleanupIndex = 17
    };
    u16 frameSize = sizeof(Alllevels_Armedbartender_ServeDrinkToGuest_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ServeFrame *frame = (ServeFrame *)pFrame;
    volatile ServeFrame *saved = frame;
    BartenderVariables *variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        const FUNCTIONCONTROLLER *const *table = (const FUNCTIONCONTROLLER *const *)pSS->m_pFunctionsVirtualTable;
        LocalVarEntry *next;
        u16 requiredSize;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        requiredSize = table[ServeDrinkSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = table[GreetGuestSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = table[FinishServingSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        next = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = CleanupIndex;
    }
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc);
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = variables->barMarker;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        frame->moveResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        variables->servingGuest = 1;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, GreetGuestSlot));
        return SC_CONTINUE;
    case 4: {
        v3 *direction;
        volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *pour;
        frame->marker = variables->barMarker;
        direction = &frame->direction;
        ScriptImports.Zgeom__Getposdir(frame->marker, &frame->position, direction);
        ScriptImports.Math__Vneg(direction);
        variables->automaticLookAt = 0;
        pour = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        pour->clip = variables->pourDrink;
        pour->pos = saved->position;
        pour->dir = saved->direction;
        pour->blendOut = 5.0f;
        pour->start = 0.0f;
        pour->blendIn = 19.0f;
        pour->blendInFrames = 1.0f;
        pour->flags = PlayOnce;
        pour->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile Alllevels_Human_AttachItemToRightHand_Frame *args = (volatile Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->firstGlass;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 6:
        frame->outcomes = (saved->outcomes & ~TookFirstGlass) |
            ((((const HandItemArguments *)pFrame->m_pNextVariables)->done & 1) * TookFirstGlass);
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->pourDrink;
            args->playbackMode = PlayOnce;
            args->from = 20.0f;
            args->to = 34.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 7: {
        volatile Alllevels_Human_AttachItemToLeftHand_Frame *args = (volatile Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->secondGlass;
    }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 8:
        saved->outcomes = (saved->outcomes & ~TookSecondGlass) |
            ((((const HandItemArguments *)pFrame->m_pNextVariables)->done & 1) * TookSecondGlass);
        ((Alllevels_Armedbartender_ServeDrink_Frame *)pFrame->m_pNextVariables)->option = saved->option;
        __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, ServeDrinkSlot));
        return SC_CONTINUE;
    case 9: {
        volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->pourDrink;
        args->playbackMode = PlayOnce;
        args->from = 35.0f;
        args->to = 126.0f;
        args->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 10: {
        volatile Alllevels_Human_DetachItemFromLeftHand_Frame *args = (volatile Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->secondGlass;
    }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 11:
        frame->outcomes = (saved->outcomes & ~PlacedSecondGlass) |
            (((const HandItemArguments *)pFrame->m_pNextVariables)->done & 1);
        ScriptImports.Zgeom__Copyobjectposdir(variables->secondGlass, variables->secondGlassRest);
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->pourDrink;
            args->playbackMode = PlayOnce;
            args->from = 126.0f;
            args->to = 148.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 12: {
        volatile Alllevels_Human_DetachItemFromRightHand_Frame *args = (volatile Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->firstGlass;
    }
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    case 13:
        frame->outcomes = (saved->outcomes & ~PlacedFirstGlass) |
            ((((const HandItemArguments *)pFrame->m_pNextVariables)->done & 1) * PlacedFirstGlass);
        ScriptImports.Zgeom__Copyobjectposdir(variables->firstGlass, variables->firstGlassRest);
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->pourDrink;
            args->playbackMode = PlayOnce;
            args->from = 148.0f;
            args->to = 180.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 14: {
        TakeDrinkMessage message = { variables->secondGlass, variables->secondGlassRest, variables->drinkAnimation };
        SF.SendScriptCommand(variables->guestTrigger, MSG_ev_takedrink, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 15)) {
            return 0.0f;
        }
    }
    case 15:
        variables->automaticLookAt = 1;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->stand;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 16:
        variables->servingGuest = 0;
        variables->glassRequested = 0;
        if (__ob_rt_check_timeout(pSS, CleanupIndex)) {
            return 0.0f;
        }
    case CleanupIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis)) {
            {
                volatile Alllevels_Human_DetachItemFromLeftHand_Frame *args = (volatile Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables;
                args->actor = pSS->m_rThis;
                args->item = variables->secondGlass;
            }
            __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        case 18:
            frame->outcomes = (saved->outcomes & ~DroppedSecondGlass) |
                ((((const HandItemArguments *)pFrame->m_pNextVariables)->done & 1) * DroppedSecondGlass);
            ScriptImports.Zgeom__Copyobjectposdir(variables->secondGlass, variables->secondGlassRest);
        }
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis)) {
            {
                volatile Alllevels_Human_DetachItemFromRightHand_Frame *args = (volatile Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables;
                args->actor = pSS->m_rThis;
                args->item = variables->firstGlass;
            }
            __ob_rt_call(pSS, pFrame, 19, &Alllevels_Human_DetachItemFromRightHand_fc);
            return SC_CONTINUE;
        case 19:
            frame->outcomes = (saved->outcomes & ~DroppedFirstGlass) |
                ((((const HandItemArguments *)pFrame->m_pNextVariables)->done & 1) * DroppedFirstGlass);
            ScriptImports.Zgeom__Copyobjectposdir(variables->firstGlass, variables->firstGlassRest);
        }
        __ob_rt_call(pSS, pFrame, 20, SC_VIRTUAL_FUNCTION(pSS, FinishServingSlot));
        return SC_CONTINUE;
    case 20:
        variables->servingGuest = 0;
        variables->glassRequested = 0;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        variables->automaticLookAt = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Armedbartender_Imports(ScriptState *pSS) {
    Alllevels_Armedbartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->barMarker, sizeof(pScriptVariables->barMarker));
    SF.Input(&pScriptVariables->guestTrigger, sizeof(pScriptVariables->guestTrigger));
    SF.Input(&pScriptVariables->secondGlass, sizeof(pScriptVariables->secondGlass));
    SF.Input(&pScriptVariables->secondGlassRest, sizeof(pScriptVariables->secondGlassRest));
    SF.Input(&pScriptVariables->firstGlass, sizeof(pScriptVariables->firstGlass));
    SF.Input(&pScriptVariables->firstGlassRest, sizeof(pScriptVariables->firstGlassRest));
    SF.Input(&pScriptVariables->tableCloth, sizeof(pScriptVariables->tableCloth));
    SF.Input(&pScriptVariables->glassCloth, sizeof(pScriptVariables->glassCloth));
    SF.Input(&pScriptVariables->importedInt2B4, sizeof(pScriptVariables->importedInt2B4));
}

f32 Alllevels_Armedbartender_RunBartenderRoutineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Armedbartender_RunBartenderRoutine_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Armedbartender_RunBartenderRoutine_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armedbartender_RunBartenderRoutine_fc);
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

void Alllevels_Armedbartender_on_evguestleavingbar(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Armedbartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->glassRequested = 0;
}

void Alllevels_Armedbartender_on_ev_bartenderallready(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeGuestScript[SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Barguest_Variables, guestScript)];
        REF guestScript;
    } BarguestVariables;
    typedef struct {
        LocalVarEntry header;
        ScriptBool ready;
    } BartenderReadyFrame;
    Alllevels_Armedbartender_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Armedbartender_CheckReadyToServeGuest_Frame *frame = SF.Alloc(sizeof(BartenderReadyFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, &frame->header, 4, &Alllevels_Armedbartender_CheckReadyToServeGuest_fc);
    volatile ScriptBool ready = frame->ready;
    if (ready) {
        ScriptState *guest = SF.GetAlienScriptState(SF.FindScriptStateByRef(
            variables->guestTrigger, "alllevels.useable.useable_barguest"));
        if (guest == NULL) {
            SF.Sleep(SC_TERMINATE);
            return;
        }
        variables->guestScript = ((const BarguestVariables *)guest->m_pScriptVariables)->guestScript;
        __ob_rt_call_any(pSS, &frame->header, 5, &Alllevels_Armedbartender_SignalGuestTrigger_fc);
    }
    SF.Free(frame);
}

void Alllevels_Armedbartender_on_ev_giveglass(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_giveglass_Payload *payload = pData;
    Alllevels_Armedbartender_RequestGlass_Frame *callFrame;
    Alllevels_Armedbartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Armedbartender_RequestGlass_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (pScriptVariables->bartenderFlags & 4)) {
        {
            Alllevels_Armedbartender_RequestGlass_Frame *args = (Alllevels_Armedbartender_RequestGlass_Frame *)callFrame;
            args->glassRequester = payload->requester;
            args->hasGlass = payload->hasGlass;
        }
        __ob_rt_call_any(pSS, &callFrame->header, 3, &Alllevels_Armedbartender_RequestGlass_fc);
    }
    SF.Free(callFrame);
}

f32 Alllevels_Armedbartender_F186(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armedbartender_SignalGuestTrigger(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;
    Alllevels_Armedbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, 186)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, 186));
        return SC_CONTINUE;
    case 2:
        SF.SendScriptCommand(pScriptVariables->guestTrigger, MSG_ev_bartenderallready, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
        break;
    case 3:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armedbartender_FinishServing(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armedbartender_GreetGuest(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Armedbartender_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_ev_bartenderallready:
        Alllevels_Armedbartender_on_ev_bartenderallready(pSS, msg, pData);
        return;
    case MSG_ev_giveglass:
        Alllevels_Armedbartender_on_ev_giveglass(pSS, msg, pData);
        return;
    case MSG_evguestleavingbar:
        Alllevels_Armedbartender_on_evguestleavingbar(pSS, msg, pData);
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

f32 Alllevels_Armedbartender_ServeDrink(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Armedbartender_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armedbartender_root_enter_fc);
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

void Alllevels_Armedbartender_StaticImports(ScriptState *pSS) {
}

void Alllevels_Armedbartender_Initialize(void) {
}

f32 Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reverse;
        u8 padding[3];
        f32 forward, sideways;
        REF subject;
        v3 direction, right, offset, subjectDirection, sideOffset, position, subjectPosition;
    } PositionFrame;
    LocalVarEntry *pFrame;
    PositionFrame *positionFrame;
    volatile PositionFrame *saved;
    const Alllevels_Armedbartender_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    positionFrame = (PositionFrame *)pFrame;
    saved = positionFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposdir(variables->barMarker, &positionFrame->position, &positionFrame->direction);
        ScriptImports.Zgeom__Getposdir(saved->subject, &positionFrame->subjectPosition, &positionFrame->subjectDirection);
        saved->right.z = saved->direction.x;
        saved->right.x = saved->direction.z;
        saved->right.y = saved->direction.y;
        saved->right.z = -saved->right.z;
        ScriptImports.Math__Vreset(&positionFrame->offset);
        ScriptImports.Math__Vscalar(&positionFrame->offset, &positionFrame->direction, saved->forward);
        ScriptImports.Math__Vreset(&positionFrame->sideOffset);
        ScriptImports.Math__Vscalar(&positionFrame->sideOffset, &positionFrame->right, saved->sideways);
        ScriptImports.Math__Vadd(&positionFrame->offset, &positionFrame->offset, &positionFrame->sideOffset);
        ScriptImports.Math__Vadd(&positionFrame->position, &positionFrame->position, &positionFrame->offset);
        if (saved->reverse & 1) {
            ScriptImports.Math__Vneg(&positionFrame->direction);
        }
        saved->position.y = saved->subjectPosition.y;
        ScriptImports.Zgeom__Setposdir(saved->subject, &positionFrame->position, &positionFrame->direction);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Armedbartender_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Armedbartender_UnpackStaticResources(ScriptState *pSS) {
}
