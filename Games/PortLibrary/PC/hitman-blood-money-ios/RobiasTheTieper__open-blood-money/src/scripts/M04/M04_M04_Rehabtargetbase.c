#include "openblood/decompiled.h"
#include "M04_M04_Levelcontrol.h"
#include "M04_M04_Rehabtargetbase.h"
#include "M04_M04_Rehabtarget_Fat.h"
#include "Alllevels_Basefunc.h"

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_CheckWaypointUsable_fc;
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_EnterIdle_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HolsterWeaponBeforeMovingToHide_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_TherapistGreetingState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_TherapistGreetingState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_TherapistGreetingState_run_fc;
const STATECONTROLLER M04_M04_Rehabtargetbase_TherapistGreetingState;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_CheckItemInfectionType_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_EndTherapySession_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState_run_fc;
const STATECONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_ReactToDamageStatus_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_CheckAtTherapist_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_root_run_fc;
const STATECONTROLLER M04_M04_Rehabtargetbase_root;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_F181_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SitDownState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SitDownState_run_fc;
const STATECONTROLLER M04_M04_Rehabtargetbase_SitDownState;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState_run_fc;
const STATECONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState;
f32 M04_M04_Rehabtargetbase_TherapistGreetingState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_TherapistGreetingState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_TherapistGreetingState_run(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_CheckItemInfectionType(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_root_enter(ScriptState *pSS);
void M04_M04_Rehabtargetbase_Imports(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_EndTherapySession(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_SeekTherapistState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_SeekTherapistState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_SeekTherapistState_run(ScriptState *pSS);
void M04_M04_Rehabtargetbase_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtargetbase_on_checkdistanceleave(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtargetbase_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtargetbase_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtargetbase_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtargetbase_on_waitforformation(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtargetbase_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Rehabtargetbase_ReactToDamageStatus(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_CheckAtTherapist(ScriptState *pSS);
void M04_M04_Rehabtargetbase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Rehabtargetbase_root_run(ScriptState *pSS);
void M04_M04_Rehabtargetbase_StaticImports(ScriptState *pSS);
void M04_M04_Rehabtargetbase_Initialize(void);
f32 M04_M04_Rehabtargetbase_PlaySeatedAnimation(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_F181(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_SitDownState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_SitDownState_run(ScriptState *pSS);
void M04_M04_Rehabtargetbase_UnpackResources(ScriptState *pSS);
void M04_M04_Rehabtargetbase_UnpackStaticResources(ScriptState *pSS);
f32 M04_M04_Rehabtargetbase_WaitToMoveState_enter(ScriptState *pSS);
void M04_M04_Rehabtargetbase_WaitToMoveState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtargetbase_WaitToMoveState_on_starttomove(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtargetbase_WaitToMoveState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Rehabtargetbase_WaitToMoveState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Rehabtargetbase_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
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
    &M04_M04_Rehabtargetbase_ReactToDamageStatus_fc,
    &Alllevels_Basefunc_ReactToHit_fc,
    &Alllevels_Human_EnterNearDeathState_fc,
    &Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc,
    &Alllevels_Human_PlayHitReaction_fc,
    &Alllevels_Basefunc_ApplyDamage_fc,
    &Alllevels_Basefunc_RecoverFromUnconsciousness_fc,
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
    &M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc,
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
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &M04_M04_Rehabtargetbase_F181_fc,
    &M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc,
    &M04_M04_Rehabtargetbase_CheckAtTherapist_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_ReactToDangerousPerception = 8
};
static const STATECONTROLLER *const M04_M04_Rehabtargetbase_virtual_states[] = {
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
    &M04_M04_Rehabtargetbase_SeekTherapistState,
    &M04_M04_Rehabtargetbase_SitDownState,
};
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_TherapistGreetingState_enter_fc = { M04_M04_Rehabtargetbase_TherapistGreetingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_TherapistGreetingState_destroy_fc = { M04_M04_Rehabtargetbase_TherapistGreetingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_TherapistGreetingState_run_fc = { M04_M04_Rehabtargetbase_TherapistGreetingState_run, sizeof(M04_M04_Rehabtargetbase_TherapistGreetingState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtargetbase_TherapistGreetingState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_CheckItemInfectionType_fc = { M04_M04_Rehabtargetbase_CheckItemInfectionType, sizeof(M04_M04_Rehabtargetbase_CheckItemInfectionType_Frame), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc = { M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation, sizeof(M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame, transferFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_root_enter_fc = { M04_M04_Rehabtargetbase_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_EndTherapySession_fc = { M04_M04_Rehabtargetbase_EndTherapySession, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState_enter_fc = { M04_M04_Rehabtargetbase_SeekTherapistState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState_destroy_fc = { M04_M04_Rehabtargetbase_SeekTherapistState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState_run_fc = { M04_M04_Rehabtargetbase_SeekTherapistState_run, sizeof(M04_M04_Rehabtargetbase_SeekTherapistState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtargetbase_SeekTherapistState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_ReactToDamageStatus_fc = { M04_M04_Rehabtargetbase_ReactToDamageStatus, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_CheckAtTherapist_fc = { M04_M04_Rehabtargetbase_CheckAtTherapist, sizeof(M04_M04_Rehabtargetbase_CheckAtTherapist_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtargetbase_CheckAtTherapist_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_fc = { M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation, sizeof(M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Fat_PlayRandomIdleAnimation_Frame, startTime), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_root_run_fc = { M04_M04_Rehabtargetbase_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc = { M04_M04_Rehabtargetbase_PlaySeatedAnimation, sizeof(M04_M04_Rehabtargetbase_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtargetbase_PlaySeatedAnimation_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_F181_fc = { M04_M04_Rehabtargetbase_F181, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SitDownState_enter_fc = { M04_M04_Rehabtargetbase_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_SitDownState_run_fc = { M04_M04_Rehabtargetbase_SitDownState_run, sizeof(M04_M04_Rehabtargetbase_SitDownState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtargetbase_SitDownState_run_Frame, sitResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState_enter_fc = { M04_M04_Rehabtargetbase_WaitToMoveState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState_run_fc = { M04_M04_Rehabtargetbase_WaitToMoveState_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M04_M04_Rehabtargetbase_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, therapistGreeting), SC_MEMBER_END(M04_M04_Rehabtargetbase_Variables, monologue), FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, returnState2), SC_MEMBER_END(M04_M04_Rehabtargetbase_Variables, stateAfterSession), FIXUP_END };
const STATECONTROLLER M04_M04_Rehabtargetbase_root = { &M04_M04_Rehabtargetbase_root_run_fc, &M04_M04_Rehabtargetbase_root_enter_fc, 0, 0, M04_M04_Rehabtargetbase_functions, 1, 5, &Alllevels_Civilian_root, M04_M04_Rehabtargetbase_root_strings };
const STATECONTROLLER M04_M04_Rehabtargetbase_TherapistGreetingState = { &M04_M04_Rehabtargetbase_TherapistGreetingState_run_fc, &M04_M04_Rehabtargetbase_TherapistGreetingState_enter_fc, &M04_M04_Rehabtargetbase_TherapistGreetingState_destroy_fc, 0, M04_M04_Rehabtargetbase_functions, 2, 5, &M04_M04_Rehabtargetbase_root, 0 };
const STATECONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState = { &M04_M04_Rehabtargetbase_SeekTherapistState_run_fc, &M04_M04_Rehabtargetbase_SeekTherapistState_enter_fc, &M04_M04_Rehabtargetbase_SeekTherapistState_destroy_fc, 0, M04_M04_Rehabtargetbase_functions, 2, 5, &M04_M04_Rehabtargetbase_root, 0 };
const STATECONTROLLER M04_M04_Rehabtargetbase_SitDownState = { &M04_M04_Rehabtargetbase_SitDownState_run_fc, &M04_M04_Rehabtargetbase_SitDownState_enter_fc, 0, 0, M04_M04_Rehabtargetbase_functions, 2, 5, &M04_M04_Rehabtargetbase_root, 0 };
const STATECONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState = { &M04_M04_Rehabtargetbase_WaitToMoveState_run_fc, &M04_M04_Rehabtargetbase_WaitToMoveState_enter_fc, 0, M04_M04_Rehabtargetbase_WaitToMoveState_messages, M04_M04_Rehabtargetbase_functions, 2, 5, &M04_M04_Rehabtargetbase_root, 0 };
static const SCRIPTIMPORT M04_M04_Rehabtargetbase_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Rehabtargetbase_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Rehabtargetbase = {
    "M04_M04_Rehabtargetbase",
    sizeof(M04_M04_Rehabtargetbase_Variables),
    sizeof(M04_M04_Rehabtargetbase_StateVariables),
    &M04_M04_Rehabtargetbase_root,
    &__ob_script_Alllevels_Civilian,
    M04_M04_Rehabtargetbase_virtual_states,
    M04_M04_Rehabtargetbase_ProcessMessage,
    M04_M04_Rehabtargetbase_Initialize,
    M04_M04_Rehabtargetbase_statics,
    M04_M04_Rehabtargetbase_Imports,
    M04_M04_Rehabtargetbase_StaticImports,
    M04_M04_Rehabtargetbase_UnpackResources,
    M04_M04_Rehabtargetbase_UnpackStaticResources,
    M04_M04_Rehabtargetbase_properties
};

f32 M04_M04_Rehabtargetbase_TherapistGreetingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->inSession = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtargetbase_TherapistGreetingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->inSession = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Rehabtargetbase_TherapistGreetingState_run_Children;

f32 M04_M04_Rehabtargetbase_TherapistGreetingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtargetbase_TherapistGreetingState_run_Frame *frame;
    volatile M04_M04_Rehabtargetbase_TherapistGreetingState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Rehabtargetbase_TherapistGreetingState_run_Frame *)pFrame;
    vframe = (volatile M04_M04_Rehabtargetbase_TherapistGreetingState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Rehabtargetbase_TherapistGreetingState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Rehabtargetbase_TherapistGreetingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = (const char *)(sptr)pScriptVariables->therapistGreeting;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M04_M04_Rehabtargetbase_SitDownState;
        frame->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next)->result;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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

f32 M04_M04_Rehabtargetbase_CheckItemInfectionType(ScriptState *pSS) {
    typedef struct {
        u8 beforeInfectionType[SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, status) + 3];
        s8 infectionType;
        u8 beforeRehabFlags[SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, rehabFlags) - SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, secondsUntilDizzy)];
        u32 : 5;
        u32 sedated : 1;
        u32 : 26;
    } RehabTargetVariables;
    typedef char check_rehab_target_layout[(sizeof(void *) != 4 || sizeof(RehabTargetVariables) == 0x294) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 secondsUntilDizzy;
    } InfectionArguments;
    enum { ChildFrameSize = sizeof(Alllevels_Basefunc_BeginInfectionCountdown_Frame) };
    enum { InfectionPoison = 13,
        InfectionSedative = 14 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const volatile M04_M04_Rehabtargetbase_CheckItemInfectionType_Frame *vframe = (const volatile M04_M04_Rehabtargetbase_CheckItemInfectionType_Frame *)pFrame;
    RehabTargetVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        s32 infectionType = ScriptImports.Zhm3Actor__Getiteminfectiontype(pSS->m_rThis, vframe->item);

        variables->infectionType = infectionType;
        if ((s8)infectionType == InfectionPoison) {
            ((InfectionArguments *)pFrame->m_pNextVariables)->secondsUntilDizzy = 3;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
            return SC_CONTINUE;
        }
        if ((s8)infectionType == InfectionSedative) {
            ((InfectionArguments *)pFrame->m_pNextVariables)->secondsUntilDizzy = 10;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
            return SC_CONTINUE;
        }
        break;
    }
    case 3:
        variables->sedated = 1;
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    M04_M04_Rehabtargetbase_CheckItemInfectionType_Frame M04_M04_Rehabtargetbase_CheckItemInfectionType;
} M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Children;

f32 M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 direction;
        v3 position;
        REF item;
        REF seat;
        u8 transferFlags;
        u8 unknown[3];
        v3 seatDirection;
        v3 seatPosition;
    } DrinkFrame;
    typedef char check_drink_frame_layout[(sizeof(void *) != 4 || sizeof(DrinkFrame) == 0x50) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end, landing, speed, start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction, position;
    } InterpolatedAnimationArguments;
    typedef char check_interpolated_layout[(sizeof(void *) != 4 || sizeof(InterpolatedAnimationArguments) == 0x48) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        REF actor;
        REF item;
    } ItemTransferArguments;
    typedef char check_item_transfer_layout[(sizeof(void *) != 4 || sizeof(ItemTransferArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF item;
    } ItemArguments;
    enum { ChildFrameSize = sizeof(M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Children),
        ExitIndex = 8 };
    enum { TookItem = 1,
        PutBackItem = 2,
        TransferSucceeded = 1 };
    enum { PlaybackMode = 1 };
    LocalVarEntry *pFrame;
    DrinkFrame *drink;
    M04_M04_Rehabtargetbase_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    drink = (DrinkFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = ExitIndex;
    }
    case 1: {
        volatile InterpolatedAnimationArguments *animation;

        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 0);
        variables->upperBodyLocked = 1;
        ScriptImports.Zgeom__Getposdir(((volatile DrinkFrame *)drink)->item, &drink->position, &drink->direction);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(((volatile DrinkFrame *)drink)->seat, &drink->seatPosition, &drink->seatDirection);
        {
            volatile DrinkFrame *vargs = (volatile DrinkFrame *)drink;
            vargs->seatDirection.x = -vargs->seatDirection.x;
            vargs->seatDirection.y = -vargs->seatDirection.y;
            vargs->seatDirection.z = -vargs->seatDirection.z;
        }
        animation = (volatile InterpolatedAnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = variables->drinkSecretFloorAnimation;
        animation->position = ((volatile DrinkFrame *)drink)->seatPosition;
        animation->direction = ((volatile DrinkFrame *)drink)->seatDirection;
        animation->landing = 70.0f;
        animation->start = 0.0f;
        animation->end = 72.0f;
        animation->speed = 1.0f;
        animation->mode = PlaybackMode;
        animation->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile ItemTransferArguments *transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = ((volatile DrinkFrame *)drink)->item;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile ScriptAnimationSegmentFrame *segment;
        ((volatile DrinkFrame *)drink)->transferFlags = (((volatile DrinkFrame *)drink)->transferFlags & ~TookItem) |
            (((const ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & TransferSucceeded);
        segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkSecretFloorAnimation;
        segment->mode = PlaybackMode;
        segment->from = 72.0f;
        segment->to = 274.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((volatile ItemArguments *)pFrame->m_pNextVariables)->item = ((volatile DrinkFrame *)drink)->item;
        __ob_rt_call(pSS, pFrame, 5, &M04_M04_Rehabtargetbase_CheckItemInfectionType_fc);
        return SC_CONTINUE;
    case 5: {
        volatile ItemTransferArguments *transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = ((volatile DrinkFrame *)drink)->item;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile ScriptAnimationSegmentFrame *segment;
        ((volatile DrinkFrame *)drink)->transferFlags = (((volatile DrinkFrame *)drink)->transferFlags & ~PutBackItem) |
            (((const ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & TransferSucceeded) * PutBackItem;
        ScriptImports.Zgeom__Setposdir(((volatile DrinkFrame *)drink)->item, &drink->position, &drink->direction);
        segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkSecretFloorAnimation;
        segment->mode = PlaybackMode;
        segment->from = 274.0f;
        segment->to = 300.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        if (__ob_rt_check_timeout(pSS, ExitIndex)) {
            return 0.0f;
        }
    case ExitIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 1);
        variables->upperBodyLocked = 0;
        ScriptImports.Zgeom__Setposdir(((volatile DrinkFrame *)drink)->item, &drink->position, &drink->direction);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtargetbase_root_enter(ScriptState *pSS) {
    struct RehabTargetBaseVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, idleState) - SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, lastVisualFlags)];
        const STATECONTROLLER *defaultState;
        u8 pad_02C[SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, rehabFlags) - SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, approachSource)];
        ScriptFlagWord targetFlags;
        f32 lastDrinkTime;
        f32 lastTherapyTime;
        REF levelControlRef;
        u8 pad_2A0[SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, therapistGreeting) - SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, target3)];
        const char *currentActionName;
        u8 pad_2A8[SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, seekingTherapist) - SC_MEMBER_OFFSET(M04_M04_Rehabtargetbase_Variables, dissatisfaction)];
        const char *pendingActionName;
        const char *activeActionName;
        sptr therapyStep;
        sptr scheduleStep;
        REF levelControlSS;
        anim animCloseGlobe;
        anim animCookingLoop;
        anim animCookingStart;
        anim animCookingStop;
        anim animDrinkSecretGlobe;
        anim animDrinkSecretFloor;
        anim animWeightDrop;
        anim animGetUpFront;
        anim animGrumble;
        anim animWeightLiftLift;
        anim animLookWatch;
        anim animWaiting01;
        anim animWaiting02;
        anim animPoolGetUp;
        anim animPoolSitDown;
        anim animPoolLoop;
        anim animLookMirror;
        anim animScratchHead;
        anim animStandSedated;
        anim animShrugShoulder;
        anim animSitDownFront;
        anim animListen01;
        anim animListen02;
        anim animListen04;
        anim animTherapy01;
        anim animTherapy02;
        anim animWeightLiftLie;
        anim animWeightLiftLieDown;
        anim animWeightLiftStop;
        anim animYawn;
        anim animUpperSedated;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RehabTargetBaseVars) == 0x304 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct RehabTargetBaseVars *vars = (struct RehabTargetBaseVars *)pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2: {
        REF levelControl;
        vars->levelControlRef = 0;
        vars->lastTherapyTime = -1000.0f;
        vars->lastDrinkTime = -1000.0f;
        vars->levelControlSS = 0;
        vars->therapyStep = 0;
        vars->scheduleStep = 0;
        vars->targetFlags.bits.b0 = 0;
        vars->targetFlags.bits.b2 = 0;
        vars->targetFlags.bits.b3 = 0;
        vars->targetFlags.bits.b1 = 0;
        vars->targetFlags.bits.b4 = 0;
        levelControl = ScriptImports.Silevelcontrol__Getlevelcontrol();
        vars->levelControlRef = levelControl;
        vars->levelControlSS = SF.FindScriptStateByRef(levelControl, "m04.m04_levelcontrol");
        vars->baseFlags.bits.b4 = 1;
        vars->pendingActionName = "";
        vars->currentActionName = "";
        vars->activeActionName = "";
        vars->defaultState = &Alllevels_Basefunc_FollowPathState;
        vars->animDrinkSecretFloor = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/DrinkSecretFloor");
        vars->animDrinkSecretGlobe = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/DrinkSecretGlobe");
        vars->animWaiting01 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Waiting_01");
        vars->animWaiting02 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Waiting_02");
        vars->animTherapy01 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Therapy_01");
        vars->animTherapy02 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Therapy_02");
        vars->animPoolGetUp = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pool_GetUp");
        vars->animPoolLoop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pool_Loop");
        vars->animPoolSitDown = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pool_SitDown");
        vars->animWeightDrop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Weight_Drop");
        vars->animWeightLiftLie = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/WeightLift_Lie");
        vars->animWeightLiftLieDown = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/WeightLift_Lie_Down");
        vars->animWeightLiftStop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/WeightLift_Stop");
        vars->animWeightLiftLift = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/WeightLift_Lift_Weight");
        vars->animCookingStart = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cooking_Start");
        vars->animCookingLoop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cooking_Loop");
        vars->animCookingStop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cooking_Stop");
        vars->animGrumble = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Grumble");
        vars->animScratchHead = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        vars->animYawn = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Yawn");
        vars->animLookWatch = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
        vars->animShrugShoulder = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Shrug_Shoulder");
        vars->animListen01 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Talk_Listen/Listen_01");
        vars->animListen02 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Talk_Listen/Listen_02");
        vars->animListen04 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Talk_Listen/Listen_04");
        vars->animSitDownFront = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitDownFront");
        vars->animGetUpFront = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/GetUpFront");
        vars->animCloseGlobe = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CloseGlobe");
        vars->animLookMirror = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/LookMirror");
        vars->animStandSedated = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Sedated");
        vars->animUpperSedated = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Sedated");
        vars->targetFlags.bits.b5 = 0;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Rehabtargetbase_Imports(ScriptState *pSS) {
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef30C, sizeof(pScriptVariables->importedRef30C));
    SF.Input(&pScriptVariables->globeController, sizeof(pScriptVariables->globeController));
    SF.Input(&pScriptVariables->escortGuard, sizeof(pScriptVariables->escortGuard));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
}

f32 M04_M04_Rehabtargetbase_EndTherapySession(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    ScriptState *alien;
    const STATECONTROLLER *nextState;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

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
        alien = SF.GetAlienScriptState(pScriptVariables->levelControlSS);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        ((M04_M04_Levelcontrol_Variables *)alien->m_pScriptVariables)->patient = 0;
        pScriptVariables->lastTherapistCheck = ScriptImports.Engine__Gettime();
        nextState = pScriptVariables->stateAfterSession;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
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

f32 M04_M04_Rehabtargetbase_SeekTherapistState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->inSession = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtargetbase_SeekTherapistState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->inSession = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Rehabtargetbase_SeekTherapistState_run_Children;

f32 M04_M04_Rehabtargetbase_SeekTherapistState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtargetbase_SeekTherapistState_run_Frame *frame;
    volatile M04_M04_Rehabtargetbase_SeekTherapistState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    sptr returnState2;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Rehabtargetbase_SeekTherapistState_run_Frame *)pFrame;
    vframe = (volatile M04_M04_Rehabtargetbase_SeekTherapistState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Rehabtargetbase_SeekTherapistState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Rehabtargetbase_SeekTherapistState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = (const char *)(sptr)pScriptVariables->seekingTherapist;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        returnState2 = ((sptr)pScriptVariables->returnState2);
        vframe->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next)->result;
        if (returnState2 != 0) {
            *(sptr *)&((ScriptStateChangeArguments *)next)->target = returnState2;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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

void M04_M04_Rehabtargetbase_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M04_M04_Rehabtargetbase_CheckAtTherapist_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->hitmanNearby = 1;
    if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
        __ob_rt_call(pSS, callFrame, 6, &M04_M04_Rehabtargetbase_CheckAtTherapist_fc);
    }
    SF.Free(callFrame);
}

void M04_M04_Rehabtargetbase_on_checkdistanceleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanNearby = 0;
}

void M04_M04_Rehabtargetbase_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 1;
}

void M04_M04_Rehabtargetbase_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 0;
}

void M04_M04_Rehabtargetbase_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    LocalVarEntry *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M04_M04_Rehabtargetbase_CheckAtTherapist_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->type == ePerceptionType_HitmanVisible) && (pScriptVariables->rehabFlags & 0x10)) {
        __ob_rt_call(pSS, callFrame, 5, &M04_M04_Rehabtargetbase_CheckAtTherapist_fc);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_6:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_6;
        }
    }
    SF.Free(callFrame);
}

void M04_M04_Rehabtargetbase_on_waitforformation(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtargetbase_WaitToMoveState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M04_M04_Rehabtargetbase_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF waypoint;
        s32 notifyId;
    } WaypointNotifyMessage;
    enum { EscortWaypoint = 100,
        GuardPoint1Waypoint = 101,
        GuardPoint2Waypoint = 102 };
    const M04_M04_Rehabtargetbase_Variables *variables = pSS->m_pScriptVariables;
    const WaypointNotifyMessage *notice = pData;

    if (notice->notifyId == EscortWaypoint) {
        SF.SendCommand(variables->escortGuard, MSG_escort, NULL, pSS->m_rThis);
    } else if (notice->notifyId == GuardPoint1Waypoint) {
        SF.SendCommand(variables->escortGuard, MSG_guardpoint1, NULL, pSS->m_rThis);
    } else if (notice->notifyId == GuardPoint2Waypoint) {
        SF.SendCommand(variables->escortGuard, MSG_guardpoint2, NULL, pSS->m_rThis);
    }
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
} M04_M04_Rehabtargetbase_ReactToDamageStatus_Children;

f32 M04_M04_Rehabtargetbase_ReactToDamageStatus(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 padding;
        anim clip;
    } UpperBodyArguments;
    enum { ChildFrameSize = sizeof(M04_M04_Rehabtargetbase_ReactToDamageStatus_Children) };
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    M04_M04_Rehabtargetbase_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        if (ScriptImports.Zhm3Actor__Canplayanimpf(pSS->m_rThis, variables->sedatedStandAnim, 1)) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = variables->sedatedStandAnim;
                args->playbackMode = PlayOnce;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        } else {
            ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->clip = variables->animUpperSedated;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtargetbase_CheckAtTherapist(ScriptState *pSS) {
    typedef struct {
        u8 beforePatient[SC_MEMBER_OFFSET(M04_M04_Levelcontrol_Variables, patient)];
        REF patient;
    } TherapistVariables;
    typedef struct {
        LocalVarEntry header;
        u8 patientDead : 1;
        u8 : 7;
        u8 padding[3];
        f32 now;
        REF patient;
    } CheckFrame;
    typedef char check_check_frame_layout[(sizeof(void *) != 4 || sizeof(CheckFrame) == 0x20) ? 1 : -1];
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame;
    volatile CheckFrame *check;
    M04_M04_Rehabtargetbase_Variables *variables;
    ScriptState *therapist;

    pFrame = __ob_rt_frame(pSS);
    check = (volatile CheckFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->wasAtTherapist = variables->atTherapist;
        therapist = SF.GetAlienScriptState(variables->levelControlSS);
        if (therapist == NULL) {
            return SC_TERMINATE;
        }
        check->patient = ((const TherapistVariables *)therapist->m_pScriptVariables)->patient;
        check->patientDead = 0;
        if (check->patient != 0) {
            check->patientDead = ScriptImports.Zactor__Isdead(check->patient);
        }
        if (variables->perception.level >= eInterestlevel_Suspicious || variables->inSession) {
            break;
        }
        if (check->patient != 0 && !check->patientDead) {
            break;
        }
        check->now = ScriptImports.Engine__Gettime();
        if (ScriptImports.M04Levelcontrol__Ishmastherapist()) {
            if (60.0f < check->now - variables->lastTherapistCheck) {
                variables->lastTherapistCheck = check->now;
                therapist = SF.GetAlienScriptState(variables->levelControlSS);
                if (therapist == NULL) {
                    return SC_TERMINATE;
                }
                variables->stateAfterSession = &Alllevels_Basefunc_FollowPathState;
                ((TherapistVariables *)therapist->m_pScriptVariables)->patient = pSS->m_rThis;
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Rehabtargetbase_TherapistGreetingState;
                __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        } else {
            if (60.0f < check->now - variables->lastSessionCheck) {
                variables->returnState2 = variables->idleState;
                variables->lastSessionCheck = check->now;
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Rehabtargetbase_SeekTherapistState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
        break;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Rehabtargetbase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M04_M04_Rehabtargetbase_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_checkdistanceenter:
        M04_M04_Rehabtargetbase_on_checkdistanceenter(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M04_M04_Rehabtargetbase_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_waitforformation:
        M04_M04_Rehabtargetbase_on_waitforformation(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M04_M04_Rehabtargetbase_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_perception:
        M04_M04_Rehabtargetbase_on_perception(pSS, msg, pData);
        return;
    case MSG_checkdistanceleave:
        M04_M04_Rehabtargetbase_on_checkdistanceleave(pSS, msg, pData);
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

f32 M04_M04_Rehabtargetbase_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Rehabtargetbase_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Rehabtargetbase_WaitToMoveState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Rehabtargetbase_StaticImports(ScriptState *pSS) {
}

void M04_M04_Rehabtargetbase_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    LocalVarEntry header;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
} M04_M04_Rehabtargetbase_PlaySeatedAnimation_Children;

f32 M04_M04_Rehabtargetbase_PlaySeatedAnimation(ScriptState *pSS) {
    enum { HitmanInsideArea = 1 << 1,
        AtTherapist = 1 << 2 };
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord secondMonologueResult;
        ScriptArgumentWord identificationResult;
        ScriptArgumentWord monologueResult;
        ScriptArgumentWord dissatisfactionResult;
    } SessionFrame;
    typedef char check_session_frame_layout[(sizeof(void *) != 4 || sizeof(SessionFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        const char *oneLiner;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 padding;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        REF dress;
        REF target;
    } TargetInfoArguments;
    enum { ChildFrameSize = sizeof(M04_M04_Rehabtargetbase_PlaySeatedAnimation_Children) };
    enum { LoopAnimation = 5 };
    LocalVarEntry *pFrame;
    u16 frameSize = ChildFrameSize;
    volatile SessionFrame *session;
    M04_M04_Rehabtargetbase_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    session = (volatile SessionFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToDangerousPerception)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!(variables->rehabFlags & AtTherapist)) {
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySeatedAnimation_fc);
            return SC_CONTINUE;
        }
        if (ScriptImports.Zhm3Actor__Isanimubanim(pSS->m_rThis, variables->seatedClip)) {
            ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->clip = variables->seatedClip;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables)->mirror = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
            return SC_CONTINUE;
        } else {
            {
                volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
                args->clip = variables->seatedClip;
                args->playbackMode = LoopAnimation;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 3:
    case 4:
    case 5:
        if (!(variables->rehabFlags & HitmanInsideArea) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 5;
            return SC_YIELD;
        }
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = variables->monologue;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 6:
        pFrame->m_lFunctionIndex = 7;
        session->monologueResult =
            ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->result;
        return 3.0f;
    case 7:
        if (!(variables->rehabFlags & HitmanInsideArea)) {
            __ob_rt_call(pSS, pFrame, 8, &M04_M04_Rehabtargetbase_EndTherapySession_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = variables->dissatisfaction;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 9:
        pFrame->m_lFunctionIndex = 10;
        session->dissatisfactionResult =
            ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->result;
        return 2.0f;
    case 10:
        if (!(variables->rehabFlags & HitmanInsideArea)) {
            __ob_rt_call(pSS, pFrame, 11, &M04_M04_Rehabtargetbase_EndTherapySession_fc);
            return SC_CONTINUE;
        }
    case 11:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = variables->monologue;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 12:
        pFrame->m_lFunctionIndex = 13;
        session->secondMonologueResult =
            ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->result;
        return 1.0f;
    case 13:
        if (!(variables->rehabFlags & HitmanInsideArea)) {
            __ob_rt_call(pSS, pFrame, 14, &M04_M04_Rehabtargetbase_EndTherapySession_fc);
            return SC_CONTINUE;
        }
    case 14:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = variables->identification;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 15: {
        TargetInfoArguments *targetInfo = (TargetInfoArguments *)pFrame->m_pNextVariables;
        session->identificationResult = ((const SpeechArguments *)targetInfo)->result;
        {
            Alllevels_Perceptionconverter_SetFightTarget_Frame *args = (Alllevels_Perceptionconverter_SetFightTarget_Frame *)targetInfo;
            args->target = *(volatile REF *)&Alllevels_Perceptionconverter_savedHitman;
            args->dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        }
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Perceptionconverter_SetFightTarget_fc);
        return SC_CONTINUE;
    }
    case 16:
        __ob_rt_call(pSS, pFrame, 17, SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToDangerousPerception));
        return SC_CONTINUE;
    case 2:
    case 17:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtargetbase_F181(ScriptState *pSS) {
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

f32 M04_M04_Rehabtargetbase_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M04_M04_Rehabtargetbase_SitDownState_run_Children;

f32 M04_M04_Rehabtargetbase_SitDownState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtargetbase_SitDownState_run_Frame *frame;
    volatile M04_M04_Rehabtargetbase_SitDownState_run_Frame *vframe;
    volatile Alllevels_Human_SitDown_Frame *next;
    LocalVarEntry *child;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Rehabtargetbase_SitDownState_run_Frame *)pFrame;
    vframe = (volatile M04_M04_Rehabtargetbase_SitDownState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Rehabtargetbase_SitDownState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Rehabtargetbase_SitDownState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M04_M04_Rehabtargetbase_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->target3;
        arguments->followUp = NULL;
        arguments->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        pScriptVariables->atTherapist = 1;
        next = (volatile Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
        next->duration = 0;
        next->postureArg = 0;
        next->staySeatedByte &= 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 3:
        vframe->sitResult = (frame->sitResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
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

void M04_M04_Rehabtargetbase_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Rehabtargetbase_UnpackStaticResources(ScriptState *pSS) {
}

f32 M04_M04_Rehabtargetbase_WaitToMoveState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Rehabtargetbase_WaitToMoveState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M04_M04_Rehabtargetbase_WaitToMoveState_on_starttomove(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 9, &M04_M04_Rehabtargetbase_F181_fc);
    SF.Free(callFrame);
}

void M04_M04_Rehabtargetbase_WaitToMoveState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_starttomove:
        M04_M04_Rehabtargetbase_WaitToMoveState_on_starttomove(pSS, msg, pData);
        return;
    }
    M04_M04_Rehabtargetbase_WaitToMoveState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M04_M04_Rehabtargetbase_WaitToMoveState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;
    M04_M04_Rehabtargetbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 5.0f;
    case 2:
        self = pSS->m_rThis;
        pScriptVariables->pathNotifyDist = -30.0f;
        SF.SendCommand(self, MSG_activate, NULL, self);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
        return 0.0f;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}
