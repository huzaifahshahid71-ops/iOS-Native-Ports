#include "openblood/decompiled.h"
#include "Alllevels/Kissingcouple.h"
#include "payloads.h"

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Kissingcouple_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WalkToKissPointState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WalkToKissPointState_run_fc;
const STATECONTROLLER Alllevels_Kissingcouple_WalkToKissPointState;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_TurnToHitmanState_run_fc;
const STATECONTROLLER Alllevels_Kissingcouple_TurnToHitmanState;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_KissingState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_KissingState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_KissingState_run_fc;
const STATECONTROLLER Alllevels_Kissingcouple_KissingState;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_FinishKissState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_FinishKissState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_FinishKissState_run_fc;
const STATECONTROLLER Alllevels_Kissingcouple_FinishKissState;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_PlayKissLoop_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_InterpolateToKissPointState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_InterpolateToKissPointState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_InterpolateToKissPointState_run_fc;
const STATECONTROLLER Alllevels_Kissingcouple_InterpolateToKissPointState;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WaitForKissGoState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WaitForKissGoState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WaitForKissGoState_run_fc;
const STATECONTROLLER Alllevels_Kissingcouple_WaitForKissGoState;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_root_run_fc;
const STATECONTROLLER Alllevels_Kissingcouple_root;
f32 Alllevels_Kissingcouple_root_enter(ScriptState *pSS);
f32 Alllevels_Kissingcouple_WalkToKissPointState_enter(ScriptState *pSS);
f32 Alllevels_Kissingcouple_WalkToKissPointState_run(ScriptState *pSS);
f32 Alllevels_Kissingcouple_TurnToHitmanState_run(ScriptState *pSS);
void Alllevels_Kissingcouple_Imports(ScriptState *pSS);
f32 Alllevels_Kissingcouple_KissingState_enter(ScriptState *pSS);
f32 Alllevels_Kissingcouple_KissingState_destroy(ScriptState *pSS);
void Alllevels_Kissingcouple_KissingState_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Kissingcouple_KissingState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Kissingcouple_KissingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Kissingcouple_KissingState_run(ScriptState *pSS);
f32 Alllevels_Kissingcouple_FinishKissState_enter(ScriptState *pSS);
f32 Alllevels_Kissingcouple_FinishKissState_destroy(ScriptState *pSS);
f32 Alllevels_Kissingcouple_FinishKissState_run(ScriptState *pSS);
f32 Alllevels_Kissingcouple_PlayKissLoop(ScriptState *pSS);
f32 Alllevels_Kissingcouple_InterpolateToKissPointState_enter(ScriptState *pSS);
f32 Alllevels_Kissingcouple_InterpolateToKissPointState_destroy(ScriptState *pSS);
void Alllevels_Kissingcouple_InterpolateToKissPointState_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Kissingcouple_InterpolateToKissPointState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Kissingcouple_InterpolateToKissPointState_run(ScriptState *pSS);
f32 Alllevels_Kissingcouple_WaitForKissGoState_enter(ScriptState *pSS);
f32 Alllevels_Kissingcouple_WaitForKissGoState_destroy(ScriptState *pSS);
void Alllevels_Kissingcouple_WaitForKissGoState_on_evkissgo(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Kissingcouple_WaitForKissGoState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Kissingcouple_WaitForKissGoState_run(ScriptState *pSS);
void Alllevels_Kissingcouple_on_evkissgoonpathfollow(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Kissingcouple_on_evkisspathfollow(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Kissingcouple_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Kissingcouple_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Kissingcouple_AdjustSoundPerceptionLevel(ScriptState *pSS);
void Alllevels_Kissingcouple_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Kissingcouple_root_run(ScriptState *pSS);
void Alllevels_Kissingcouple_StaticImports(ScriptState *pSS);
void Alllevels_Kissingcouple_Initialize(void);
void Alllevels_Kissingcouple_UnpackResources(ScriptState *pSS);
void Alllevels_Kissingcouple_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Kissingcouple_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_fc,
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
};
static const STATECONTROLLER *const Alllevels_Kissingcouple_virtual_states[] = {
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
    &Alllevels_Kissingcouple_WaitForKissGoState,
    &Alllevels_Kissingcouple_KissingState,
    &Alllevels_Kissingcouple_TurnToHitmanState,
};
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_root_enter_fc = { Alllevels_Kissingcouple_root_enter, sizeof(Alllevels_Kissingcouple_root_enter_Frame), SC_LOCALS_SIZE(Alllevels_Kissingcouple_root_enter_Frame, forwardDistance), 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WalkToKissPointState_enter_fc = { Alllevels_Kissingcouple_WalkToKissPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WalkToKissPointState_run_fc = { Alllevels_Kissingcouple_WalkToKissPointState_run, sizeof(Alllevels_Kissingcouple_WalkToKissPointState_run_Frame), SC_LOCALS_SIZE(Alllevels_Kissingcouple_WalkToKissPointState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_TurnToHitmanState_run_fc = { Alllevels_Kissingcouple_TurnToHitmanState_run, sizeof(Alllevels_Kissingcouple_TurnToHitmanState_run_Frame), SC_LOCALS_SIZE(Alllevels_Kissingcouple_TurnToHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_KissingState_enter_fc = { Alllevels_Kissingcouple_KissingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_KissingState_destroy_fc = { Alllevels_Kissingcouple_KissingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_KissingState_run_fc = { Alllevels_Kissingcouple_KissingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_FinishKissState_enter_fc = { Alllevels_Kissingcouple_FinishKissState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_FinishKissState_destroy_fc = { Alllevels_Kissingcouple_FinishKissState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_FinishKissState_run_fc = { Alllevels_Kissingcouple_FinishKissState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_PlayKissLoop_fc = { Alllevels_Kissingcouple_PlayKissLoop, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_InterpolateToKissPointState_enter_fc = { Alllevels_Kissingcouple_InterpolateToKissPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_InterpolateToKissPointState_destroy_fc = { Alllevels_Kissingcouple_InterpolateToKissPointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_InterpolateToKissPointState_run_fc = { Alllevels_Kissingcouple_InterpolateToKissPointState_run, sizeof(Alllevels_Kissingcouple_InterpolateToKissPointState_run_Frame), SC_LOCALS_SIZE(Alllevels_Kissingcouple_InterpolateToKissPointState_run_Frame, directionX), 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WaitForKissGoState_enter_fc = { Alllevels_Kissingcouple_WaitForKissGoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WaitForKissGoState_destroy_fc = { Alllevels_Kissingcouple_WaitForKissGoState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_WaitForKissGoState_run_fc = { Alllevels_Kissingcouple_WaitForKissGoState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_fc = { Alllevels_Kissingcouple_AdjustSoundPerceptionLevel, sizeof(Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Kissingcouple_root_run_fc = { Alllevels_Kissingcouple_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short Alllevels_Kissingcouple_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Kissingcouple_Variables, returnState2), SC_MEMBER_END(Alllevels_Kissingcouple_Variables, returnState2), FIXUP_END };
const STATECONTROLLER Alllevels_Kissingcouple_root = { &Alllevels_Kissingcouple_root_run_fc, &Alllevels_Kissingcouple_root_enter_fc, 0, 0, Alllevels_Kissingcouple_functions, 1, 5, &Alllevels_Civilian_root, Alllevels_Kissingcouple_root_strings };
const STATECONTROLLER Alllevels_Kissingcouple_WalkToKissPointState = { &Alllevels_Kissingcouple_WalkToKissPointState_run_fc, &Alllevels_Kissingcouple_WalkToKissPointState_enter_fc, 0, 0, Alllevels_Kissingcouple_functions, 2, 5, &Alllevels_Kissingcouple_root, 0 };
const STATECONTROLLER Alllevels_Kissingcouple_TurnToHitmanState = { &Alllevels_Kissingcouple_TurnToHitmanState_run_fc, 0, 0, 0, Alllevels_Kissingcouple_functions, 2, 5, &Alllevels_Kissingcouple_root, 0 };
const STATECONTROLLER Alllevels_Kissingcouple_KissingState = { &Alllevels_Kissingcouple_KissingState_run_fc, &Alllevels_Kissingcouple_KissingState_enter_fc, &Alllevels_Kissingcouple_KissingState_destroy_fc, Alllevels_Kissingcouple_KissingState_messages, Alllevels_Kissingcouple_functions, 2, 5, &Alllevels_Kissingcouple_root, 0 };
const STATECONTROLLER Alllevels_Kissingcouple_FinishKissState = { &Alllevels_Kissingcouple_FinishKissState_run_fc, &Alllevels_Kissingcouple_FinishKissState_enter_fc, &Alllevels_Kissingcouple_FinishKissState_destroy_fc, 0, Alllevels_Kissingcouple_functions, 2, 5, &Alllevels_Kissingcouple_root, 0 };
const STATECONTROLLER Alllevels_Kissingcouple_InterpolateToKissPointState = { &Alllevels_Kissingcouple_InterpolateToKissPointState_run_fc, &Alllevels_Kissingcouple_InterpolateToKissPointState_enter_fc, &Alllevels_Kissingcouple_InterpolateToKissPointState_destroy_fc, Alllevels_Kissingcouple_InterpolateToKissPointState_messages, Alllevels_Kissingcouple_functions, 2, 5, &Alllevels_Kissingcouple_root, 0 };
const STATECONTROLLER Alllevels_Kissingcouple_WaitForKissGoState = { &Alllevels_Kissingcouple_WaitForKissGoState_run_fc, &Alllevels_Kissingcouple_WaitForKissGoState_enter_fc, &Alllevels_Kissingcouple_WaitForKissGoState_destroy_fc, Alllevels_Kissingcouple_WaitForKissGoState_messages, Alllevels_Kissingcouple_functions, 2, 5, &Alllevels_Kissingcouple_root, 0 };
static const SCRIPTIMPORT Alllevels_Kissingcouple_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Kissingcouple_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Kissingcouple = {
    "Alllevels_Kissingcouple",
    sizeof(Alllevels_Kissingcouple_Variables),
    sizeof(Alllevels_Kissingcouple_StateVariables),
    &Alllevels_Kissingcouple_root,
    &__ob_script_Alllevels_Civilian,
    Alllevels_Kissingcouple_virtual_states,
    Alllevels_Kissingcouple_ProcessMessage,
    Alllevels_Kissingcouple_Initialize,
    Alllevels_Kissingcouple_statics,
    Alllevels_Kissingcouple_Imports,
    Alllevels_Kissingcouple_StaticImports,
    Alllevels_Kissingcouple_UnpackResources,
    Alllevels_Kissingcouple_UnpackStaticResources,
    Alllevels_Kissingcouple_properties
};


f32 Alllevels_Kissingcouple_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 beforeCivilianPerception;
        u8 : 1;
        u8 civilianPerception : 1;
        u8 : 6;
        u8 beforeIdleState[SC_MEMBER_OFFSET(Alllevels_Kissingcouple_Variables, idleState) - (SC_MEMBER_OFFSET(Alllevels_Kissingcouple_Variables, flags) + 0x2)];
        const STATECONTROLLER *idleState;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(Alllevels_Kissingcouple_Variables, civFlags) - SC_MEMBER_END(Alllevels_Kissingcouple_Variables, idleState)];
        u8 : 2;
        u8 armedResponse : 1;
        u8 : 5;
        u8 beforeAnimationSet[SC_MEMBER_OFFSET(Alllevels_Kissingcouple_Variables, gender) - (SC_MEMBER_OFFSET(Alllevels_Kissingcouple_Variables, civFlags) + 0x1)];
        s32 animationSet;
        u8 followPath : 1;
        u8 kissing : 1;
        u8 : 6;
        u8 beforeKissLimit[SC_MEMBER_OFFSET(Alllevels_Kissingcouple_Variables, intervalsBeforePath) - (SC_MEMBER_OFFSET(Alllevels_Kissingcouple_Variables, kissingCoupleFlags) + 0x1)];
        s32 intervalsBeforePath;
        REF partner;
        const STATECONTROLLER *returnState
        SC_HOST_ALIGN4;
        REF partnerScript;
        s32 placementVariant;
        anim kissEnd;
        anim kissLoop;
        anim kissStart;
        REF positionedActor;
        REF placementMarker;
    } CoupleVariables;
    typedef struct {
        LocalVarEntry header;
        volatile f32 forwardDistance;
        volatile f32 sideDistance;
        v3 sideDirection;
        v3 forwardOffset;
        v3 sideOffset;
        v3 direction;
        v3 position;
    } KissPlacementFrame;
    enum { GirlPairAnimation = 1 };
    enum { CenteredPlacement, OffsetPlacement };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Kissingcouple_Variables *variables = pSS->m_pScriptVariables;
    KissPlacementFrame *frame = (KissPlacementFrame *)pFrame;
    volatile KissPlacementFrame *placement = frame;
    ScriptState *partner;
    CoupleVariables *partnerVariables;
    s32 placementVariant;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(LocalVarEntry));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->kissStart = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_Start");
        variables->kissLoop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_Loop");
        variables->kissEnd = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_End");
        variables->returnState2 = NULL;
        variables->partnerScript = 0;
        variables->kissing = 0;
        variables->followPath = 0;
        variables->partnerScript = SF.FindScriptStateByRef(variables->partner2, "alllevels.kissingcouple");
        variables->civilianPerception = 1;
        variables->armedResponse = 0;
        variables->idleState = &Alllevels_Kissingcouple_WalkToKissPointState;
        variables->returnState2 = &Alllevels_Kissingcouple_WalkToKissPointState;
        if (variables->positionedActor == 0) {
            break;
        }
        if (variables->gender == GirlPairAnimation) {
            variables->kissStart = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_Start_Girl_Girl_01");
            variables->kissLoop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_Loop_Girl_Girl_01");
            variables->kissEnd = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_End_Girl_Girl_01");
            partner = SF.GetAlienScriptState(variables->partnerScript);
            if (partner == NULL) {
                return SC_TERMINATE;
            }
            partnerVariables = partner->m_pScriptVariables;
            partnerVariables->kissStart = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_Start_Girl_Girl_02");
            partnerVariables = partner->m_pScriptVariables;
            partnerVariables->kissLoop = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_Loop_Girl_Girl_02");
            partnerVariables = partner->m_pScriptVariables;
            partnerVariables->kissEnd = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_End_Girl_Girl_02");
        }
        frame->forwardDistance = 0.0f;
        placementVariant = variables->placementVariant;
        frame->sideDistance = 0.0f;
        switch (placementVariant) {
        case OffsetPlacement:
            frame->forwardDistance = -56.632f;
            frame->sideDistance = 15.0f;
            break;
        case CenteredPlacement:
            frame->forwardDistance = -54.632f;
            break;
        }
        ScriptImports.Zgeom__Getposdir((REF)variables->kissPoint, &frame->position, &frame->direction);
        placement->sideDirection.z = placement->direction.x;
        placement->sideDirection.x = placement->direction.z;
        placement->sideDirection.y = placement->direction.y;
        placement->sideDirection.z = -placement->sideDirection.z;
        ScriptImports.Math__Vreset(&frame->forwardOffset);
        ScriptImports.Math__Vscalar(&frame->forwardOffset, &frame->direction, frame->forwardDistance);
        ScriptImports.Math__Vreset(&frame->sideOffset);
        ScriptImports.Math__Vscalar(&frame->sideOffset, &frame->sideDirection, frame->sideDistance);
        ScriptImports.Math__Vadd(&frame->forwardOffset, &frame->forwardOffset, &frame->sideOffset);
        ScriptImports.Math__Vadd(&frame->position, &frame->position, &frame->forwardOffset);
        ScriptImports.Math__Vneg(&frame->direction);
        ScriptImports.Zgeom__Setposdir(variables->positionedActor, &frame->position, &frame->direction);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Kissingcouple_WalkToKissPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->followPath = 0;
        pScriptVariables->idleState = (const STATECONTROLLER *) pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Kissingcouple_WalkToKissPointState_run_Children;

f32 Alllevels_Kissingcouple_WalkToKissPointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_WalkToKissPointState_run_Frame *frame;
    LocalVarEntry *child;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Kissingcouple_WalkToKissPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Kissingcouple_WalkToKissPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Kissingcouple_WalkToKissPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)(const STATECONTROLLER *) pScriptVariables->kissPoint;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Kissingcouple_WaitForKissGoState;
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Kissingcouple_TurnToHitmanState_run_Children;

f32 Alllevels_Kissingcouple_TurnToHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_TurnToHitmanState_run_Frame *frame;
    volatile Alllevels_Kissingcouple_TurnToHitmanState_run_Frame *vframe;
    LocalVarEntry *child;
    uptr returnState2;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Kissingcouple_TurnToHitmanState_run_Frame *)pFrame;
    vframe = (volatile Alllevels_Kissingcouple_TurnToHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Kissingcouple_TurnToHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Kissingcouple_TurnToHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 6:
        if (!(150.0f <= ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman))) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (u32) Alllevels_Perceptionconverter_savedHitman;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        } else {
        case 7:
            returnState2 = ((uptr)pScriptVariables->returnState2);
            if (returnState2 != 0) {
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = (const STATECONTROLLER *)returnState2;
                __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 8:
        default:
            pFrame->m_lFunctionIndex = 1;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
        }
        return 0.0f;
    case 5:
        frame->turnResult = (u8) ((vframe->turnResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1));
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void Alllevels_Kissingcouple_Imports(ScriptState *pSS) {
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->kissPoint, sizeof(pScriptVariables->kissPoint));
    SF.Input(&pScriptVariables->positionedActor, sizeof(pScriptVariables->positionedActor));
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
    SF.Input(&pScriptVariables->intervalsBeforePath, sizeof(pScriptVariables->intervalsBeforePath));
    SF.Input(&pScriptVariables->placementVariant, sizeof(pScriptVariables->placementVariant));
}

typedef union {
    LocalVarEntry header;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} Alllevels_Kissingcouple_KissingState_enter_Children;

f32 Alllevels_Kissingcouple_KissingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Kissingcouple_Variables *pScriptVariables;
    Alllevels_Kissingcouple_KissingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Kissingcouple_KissingState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Kissingcouple_KissingState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->kissing = 1;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pStateVariables->intervals = 0;
        pStateVariables->completedKisses = 0;
        pScriptVariables->lookAtEnabled = 0;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 500.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        if (pScriptVariables->positionedActor != 0) {
            pSS->m_Flags |= SC_KEEP_RUNNING;
            return __ob_rt_alien_call(pSS, pScriptVariables->partnerScript, pFrame, 3U, &Alllevels_Kissingcouple_PlayKissLoop_fc);
        }
        break;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Kissingcouple_PlayKissLoop_fc);
        return SC_CONTINUE;
    case 4:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Kissingcouple_KissingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->kissingCoupleFlags & 1)) {
            SF.SendScriptCommand(pScriptVariables->partner2, MSG_evkissinterrupt, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        pScriptVariables->kissing = 0;
        pScriptVariables->followPath = 0;
        pScriptVariables->lookAtEnabled = 1;
        pScriptVariables->idleState = pScriptVariables->returnState2;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Kissingcouple_KissingState_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    sptr returnState2;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    returnState2 = ((sptr)pScriptVariables->returnState2);
    pScriptVariables->kissing = 0;
    if (returnState2 != 0) {
        *(sptr *)&((ScriptStateChangeArguments *)callFrame)->target = returnState2;
        __ob_rt_call_state(pSS, callFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(callFrame);
}

void Alllevels_Kissingcouple_KissingState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    u32 visibleObject;
    void (*process)(ScriptState *, u16, void *);
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    visibleObject = payload->subject;
    if ((visibleObject == ((s32) Alllevels_Perceptionconverter_savedHitman)) && (pScriptVariables->perception.level == eInterestlevel_Neutral) && (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, visibleObject) < 120.0f)) {
        pScriptVariables->kissing = 0;
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Kissingcouple_TurnToHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    } else if (pSS->m_pMessageHandler != NULL) {
loop_8:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process == NULL) {
            if (parent == NULL) {

            } else {
                goto loop_8;
            }
        } else {
            process(pSS, msg, pData);
        }
    }
    SF.Free(stateFrame);
}

void Alllevels_Kissingcouple_KissingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evkissinterrupt:
        Alllevels_Kissingcouple_KissingState_on_evkissinterrupt(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        Alllevels_Kissingcouple_KissingState_on_objectvisible(pSS, msg, pData);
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
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Kissingcouple_KissingState_run_Children;

f32 Alllevels_Kissingcouple_KissingState_run(ScriptState *pSS) {
    enum { PartnerCallFrameSize = sizeof(Alllevels_Kissingcouple_KissingState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Kissingcouple_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Kissingcouple_KissingState_Variables *state = pSS->m_pStateVariables;
    s32 intervalsBeforePath;
    s32 intervals;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(PartnerCallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = PartnerCallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        intervalsBeforePath = variables->intervalsBeforePath;
        if (state->completedKisses < intervalsBeforePath || intervalsBeforePath == 0) {
            goto wait_for_next_kiss;
        }
        SF.SendScriptCommand(variables->partner2, MSG_evkisspathfollow, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        variables->followPath = 1;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Kissingcouple_FinishKissState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
wait_for_next_kiss:
        variables->followPath = 0;
        pFrame->m_lFunctionIndex = 4;
        return 7.3199997f;
    case 4:
        if (variables->intervalsBeforePath > 0) {
            state->completedKisses++;
        }
        intervals = state->intervals + 1;
        state->intervals = intervals;
        if (intervals >= 5 && variables->positionedActor != 0) {
            pSS->m_Flags |= SC_KEEP_RUNNING;
            return __ob_rt_alien_call(pSS, variables->partnerScript, pFrame, 5, &Alllevels_Kissingcouple_PlayKissLoop_fc);
        }
    default:
restart:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Kissingcouple_PlayKissLoop_fc);
        return SC_CONTINUE;
    case 6:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        goto restart;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Kissingcouple_FinishKissState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->kissing = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Kissingcouple_FinishKissState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Kissingcouple_FinishKissState_run_Children;

f32 Alllevels_Kissingcouple_FinishKissState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Kissingcouple_FinishKissState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Kissingcouple_FinishKissState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = (u16) pScriptVariables->kissEnd;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 Alllevels_Kissingcouple_PlayKissLoop(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&next->clip = (u16) pScriptVariables->kissLoop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Kissingcouple_InterpolateToKissPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->kissing = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Kissingcouple_InterpolateToKissPointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->kissing = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Kissingcouple_InterpolateToKissPointState_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    sptr returnState2;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    returnState2 = ((sptr)pScriptVariables->returnState2);
    pScriptVariables->kissing = 0;
    if (returnState2 != 0) {
        *(sptr *)&((ScriptStateChangeArguments *)callFrame)->target = returnState2;
        __ob_rt_call_state(pSS, callFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(callFrame);
}

void Alllevels_Kissingcouple_InterpolateToKissPointState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evkissinterrupt:
        Alllevels_Kissingcouple_InterpolateToKissPointState_on_evkissinterrupt(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Kissingcouple_InterpolateToKissPointState_run_Children;

f32 Alllevels_Kissingcouple_InterpolateToKissPointState_run(ScriptState *pSS) {
    LocalVarEntry *direction;
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_InterpolateToKissPointState_run_Frame *frame;
    const volatile Alllevels_Kissingcouple_InterpolateToKissPointState_run_Frame *vframe;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *child;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Kissingcouple_InterpolateToKissPointState_run_Frame *)pFrame;
    vframe = (const volatile Alllevels_Kissingcouple_InterpolateToKissPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Kissingcouple_InterpolateToKissPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Kissingcouple_InterpolateToKissPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = (LocalVarEntry *)&frame->directionX;
        ScriptImports.Zgeom__Getposdir((REF)pScriptVariables->kissPoint, (v3 *)&frame->positionX, (v3 *) direction);
        ScriptImports.Math__Vneg((v3 *) direction);
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, pScriptVariables->kissStart, (REF)pScriptVariables->kissPoint, (v3 *)&frame->positionX);
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = pScriptVariables->kissStart;
        *(volatile s32 *)&next->pos.x = (s32) vframe->positionX;
        *(volatile s32 *)&next->pos.y = (s32) vframe->positionY;
        *(volatile s32 *)&next->pos.z = (s32) vframe->positionZ;
        *(volatile s32 *)&next->dir.x = (s32) vframe->directionX;
        *(volatile s32 *)&next->dir.y = (s32) vframe->directionY;
        *(volatile s32 *)&next->dir.z = (s32) vframe->directionZ;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->blendOut = -1.0f;
        *(volatile s32 *)&next->start = 0;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = 1;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Kissingcouple_KissingState;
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

f32 Alllevels_Kissingcouple_WaitForKissGoState_enter(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->kissing = 1;
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = (u16) (*(volatile u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Kissingcouple_WaitForKissGoState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->kissing = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Kissingcouple_WaitForKissGoState_on_evkissgo(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Kissingcouple_InterpolateToKissPointState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Kissingcouple_WaitForKissGoState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evkissgo:
        Alllevels_Kissingcouple_WaitForKissGoState_on_evkissgo(pSS, msg, pData);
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

f32 Alllevels_Kissingcouple_WaitForKissGoState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    ScriptState *alien;
    f32 result;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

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
        alien = SF.GetAlienScriptState(pScriptVariables->partnerScript);
        result = SC_TERMINATE;
        if (alien == NULL) {
            return result;
        }
        if (pScriptVariables->positionedActor != 0 && ((((Alllevels_Kissingcouple_Variables *)alien->m_pScriptVariables)->kissingCoupleFlags) & 2)) {
            pFrame->m_lFunctionIndex = 2;
            return 1.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 1.0f;
    case 2:
        SF.SendScriptCommand(pScriptVariables->partner2, MSG_evkissgo, NULL, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return result;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Kissingcouple_InterpolateToKissPointState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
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

void Alllevels_Kissingcouple_on_evkissgoonpathfollow(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->positionedActor != 0) {
        SF.SendScriptCommand(pScriptVariables->partner2, MSG_evkisspathfollow, NULL, pSS->m_rThis);
        if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
            pScriptVariables->followPath = 1;
            ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Kissingcouple_FinishKissState;
            __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

void Alllevels_Kissingcouple_on_evkisspathfollow(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        pScriptVariables->followPath = 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Kissingcouple_FinishKissState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void Alllevels_Kissingcouple_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if ((u32) payload->level >= eInterestlevel_Strange) {
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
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

void Alllevels_Kissingcouple_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    Alllevels_Kissingcouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (payload->event == 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Kissingcouple_WalkToKissPointState;
        __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 Alllevels_Kissingcouple_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile Alllevels_Kissingcouple_AdjustSoundPerceptionLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32) vframe->level >= 2U || vframe->perception.type != ePerceptionType_Sound_FootStep) {
            frame->result = vframe->level;
        }
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Kissingcouple_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        Alllevels_Kissingcouple_on_perception(pSS, msg, pData);
        return;
    case MSG_evkissgoonpathfollow:
        Alllevels_Kissingcouple_on_evkissgoonpathfollow(pSS, msg, pData);
        return;
    case MSG_evkisspathfollow:
        Alllevels_Kissingcouple_on_evkisspathfollow(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        Alllevels_Kissingcouple_on_waypointnotify(pSS, msg, pData);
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

f32 Alllevels_Kissingcouple_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(Alllevels_Kissingcouple_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Kissingcouple_root_enter_fc);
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

void Alllevels_Kissingcouple_StaticImports(ScriptState *pSS) {

}

void Alllevels_Kissingcouple_Initialize(void) {

}

void Alllevels_Kissingcouple_UnpackResources(ScriptState *pSS) {

}

void Alllevels_Kissingcouple_UnpackStaticResources(ScriptState *pSS) {

}
