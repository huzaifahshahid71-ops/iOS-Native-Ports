#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "payloads.h"
#include "Alllevels/Cameraguard.h"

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
extern const FUNCTIONCONTROLLER Alllevels_Guard_root_enter_fc;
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
extern const SCRIPTCREATOR __ob_script_Alllevels_Guard;
extern const STATECONTROLLER Alllevels_Guard_root;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDownWithAnimations_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_CopyActorToReference_fc;
extern const STATECONTROLLER Alllevels_Human_UnconsciousState;
extern const STATECONTROLLER Alllevels_Human_ZombieState;
extern const STATECONTROLLER Alllevels_Human_RagdollWaitState;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyVisualPerception_fc;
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
void Alllevels_Guard_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Cameraguard_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_OnStandUp_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_root_run_fc;
const STATECONTROLLER Alllevels_Cameraguard_root;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_ReportBrokenCamera_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_ChangeIdleState_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_MonitorCameraState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_MonitorCameraState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_MonitorCameraState_run_fc;
const STATECONTROLLER Alllevels_Cameraguard_MonitorCameraState;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_SitDownState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_SitDownState_run_fc;
const STATECONTROLLER Alllevels_Cameraguard_SitDownState;
const FUNCTIONCONTROLLER Alllevels_Cameraguard_PlayStandAnimation_fc;
f32 Alllevels_Cameraguard_root_enter(ScriptState *pSS);
void Alllevels_Cameraguard_Imports(ScriptState *pSS);
void Alllevels_Cameraguard_on_cameraperception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Cameraguard_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Cameraguard_on_securitycamera_activate(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Cameraguard_on_securitycamera_deactivate(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Cameraguard_on_securitycamera_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Cameraguard_on_securitycamera_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Cameraguard_on_securitycamera_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Cameraguard_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 Alllevels_Cameraguard_OnStandUp(ScriptState *pSS);
void Alllevels_Cameraguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Cameraguard_root_run(ScriptState *pSS);
void Alllevels_Cameraguard_StaticImports(ScriptState *pSS);
void Alllevels_Cameraguard_Initialize(void);
f32 Alllevels_Cameraguard_ReportBrokenCamera(ScriptState *pSS);
f32 Alllevels_Cameraguard_ChangeIdleState(ScriptState *pSS);
f32 Alllevels_Cameraguard_PlaySeatedAnimation(ScriptState *pSS);
f32 Alllevels_Cameraguard_MonitorCameraState_enter(ScriptState *pSS);
f32 Alllevels_Cameraguard_MonitorCameraState_destroy(ScriptState *pSS);
f32 Alllevels_Cameraguard_MonitorCameraState_run(ScriptState *pSS);
f32 Alllevels_Cameraguard_SitDownState_enter(ScriptState *pSS);
f32 Alllevels_Cameraguard_SitDownState_run(ScriptState *pSS);
void Alllevels_Cameraguard_UnpackResources(ScriptState *pSS);
void Alllevels_Cameraguard_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Cameraguard_PlayStandAnimation(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Cameraguard_functions[] = {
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
    &Alllevels_Cameraguard_PlaySeatedAnimation_fc,
    &Alllevels_Cameraguard_DisableUpperBodyHoldAnimations_fc,
    &Alllevels_Cameraguard_OnStandUp_fc,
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
    &Alllevels_Cameraguard_PlayStandAnimation_fc,
};
enum {
    VSlot_PlayStandAnimation = 204
};
static const STATECONTROLLER *const Alllevels_Cameraguard_virtual_states[] = {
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
    &Alllevels_Cameraguard_MonitorCameraState,
};
const FUNCTIONCONTROLLER Alllevels_Cameraguard_root_enter_fc = { Alllevels_Cameraguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_DisableUpperBodyHoldAnimations_fc = { Alllevels_Cameraguard_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_OnStandUp_fc = { Alllevels_Cameraguard_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_root_run_fc = { Alllevels_Cameraguard_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short Alllevels_Cameraguard_ReportBrokenCamera_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(Alllevels_Cameraguard_ReportBrokenCamera_Frame, report), SC_MEMBER_END(Alllevels_Cameraguard_ReportBrokenCamera_Frame, report.pData), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_ReportBrokenCamera_fc = { Alllevels_Cameraguard_ReportBrokenCamera, sizeof(Alllevels_Cameraguard_ReportBrokenCamera_Frame), SC_LOCALS_SIZE(Alllevels_Cameraguard_ReportBrokenCamera_Frame, radioChannel), Alllevels_Cameraguard_ReportBrokenCamera_fc_strings };
static unsigned short Alllevels_Cameraguard_ChangeIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Cameraguard_ChangeIdleState_Frame, newIdleState), SC_MEMBER_END(Alllevels_Cameraguard_ChangeIdleState_Frame, newIdleState), FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Cameraguard_ChangeIdleState_Frame, previousState), SC_MEMBER_END(Alllevels_Cameraguard_ChangeIdleState_Frame, previousState), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_ChangeIdleState_fc = { Alllevels_Cameraguard_ChangeIdleState, sizeof(Alllevels_Cameraguard_ChangeIdleState_Frame), SC_LOCALS_SIZE(Alllevels_Cameraguard_ChangeIdleState_Frame, callFlags), Alllevels_Cameraguard_ChangeIdleState_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_PlaySeatedAnimation_fc = { Alllevels_Cameraguard_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_MonitorCameraState_enter_fc = { Alllevels_Cameraguard_MonitorCameraState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_MonitorCameraState_destroy_fc = { Alllevels_Cameraguard_MonitorCameraState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_MonitorCameraState_run_fc = { Alllevels_Cameraguard_MonitorCameraState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_SitDownState_enter_fc = { Alllevels_Cameraguard_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_SitDownState_run_fc = { Alllevels_Cameraguard_SitDownState_run, sizeof(Alllevels_Cameraguard_SitDownState_run_Frame), SC_LOCALS_SIZE(Alllevels_Cameraguard_SitDownState_run_Frame, results), 0 };
const FUNCTIONCONTROLLER Alllevels_Cameraguard_PlayStandAnimation_fc = { Alllevels_Cameraguard_PlayStandAnimation, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER Alllevels_Cameraguard_root = { &Alllevels_Cameraguard_root_run_fc, &Alllevels_Cameraguard_root_enter_fc, 0, 0, Alllevels_Cameraguard_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER Alllevels_Cameraguard_MonitorCameraState = { &Alllevels_Cameraguard_MonitorCameraState_run_fc, &Alllevels_Cameraguard_MonitorCameraState_enter_fc, &Alllevels_Cameraguard_MonitorCameraState_destroy_fc, 0, Alllevels_Cameraguard_functions, 2, 6, &Alllevels_Cameraguard_root, 0 };
const STATECONTROLLER Alllevels_Cameraguard_SitDownState = { &Alllevels_Cameraguard_SitDownState_run_fc, &Alllevels_Cameraguard_SitDownState_enter_fc, 0, 0, Alllevels_Cameraguard_functions, 2, 6, &Alllevels_Cameraguard_root, 0 };
static const SCRIPTIMPORT Alllevels_Cameraguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Cameraguard_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_Alllevels_Cameraguard = {
    "Alllevels_Cameraguard",
    sizeof(Alllevels_Cameraguard_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &Alllevels_Cameraguard_root,
    &__ob_script_Alllevels_Guard,
    Alllevels_Cameraguard_virtual_states,
    Alllevels_Cameraguard_ProcessMessage,
    Alllevels_Cameraguard_Initialize,
    Alllevels_Cameraguard_statics,
    Alllevels_Cameraguard_Imports,
    Alllevels_Cameraguard_StaticImports,
    Alllevels_Cameraguard_UnpackResources,
    Alllevels_Cameraguard_UnpackStaticResources,
    Alllevels_Cameraguard_properties
};

f32 Alllevels_Cameraguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Cameraguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Guard_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Guard_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->sitDownFrontAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitDownFront");
        pScriptVariables->getUpFrontAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/GetUpFront");
        pScriptVariables->sitRelaxedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitRelaxed");
        pScriptVariables->standTenseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Tense");
        pScriptVariables->standAlertAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Alert");
        pScriptVariables->flag2DC_4 = 0;
        pScriptVariables->watchingCameras = 0;
        pScriptVariables->flag2DC_2 = 0;
        pScriptVariables->idleState = &Alllevels_Cameraguard_SitDownState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Cameraguard_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Cameraguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->primaryState, sizeof(pScriptVariables->primaryState));
    SF.Input(&pScriptVariables->fallbackState, sizeof(pScriptVariables->fallbackState));
    SF.Input(&pScriptVariables->secondaryState, sizeof(pScriptVariables->secondaryState));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->secondary = importedValue;
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->reportDirectly = importedValue;
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
}

void Alllevels_Cameraguard_on_cameraperception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF camera;
        ScriptPerception perception;
    } CameraPerception;
    typedef char check_camera_perception[(sizeof(void *) != 4 || sizeof(CameraPerception) == 0x2C) ? 1 : -1];
    enum { ReportDirectly = 2,
        WatchingCameras = 8 };
    const Alllevels_Cameraguard_Variables *variables = pSS->m_pScriptVariables;
    const CameraPerception *seen = pData;
    ZSC_EVENT report;
    ScriptPerception targetSeen;
    ScriptPerception suspicion;

    if ((variables->cameraGuardFlags & WatchingCameras) && variables->perception.level == eInterestlevel_Neutral) {
        if (seen->perception.level >= eInterestlevel_Strange) {
            if (seen->perception.level >= eInterestlevel_Threatening &&
                seen->perception.source == Alllevels_Perceptionconverter_savedHitman) {
                f32 perceivedAt = seen->perception.time;

                targetSeen.type = ePerceptionType_Radio_TargetLost;
                targetSeen.distance = 0.0f;
                targetSeen.pos = seen->perception.pos;
                targetSeen.source = seen->perception.source;
                targetSeen.level = seen->perception.level;
                targetSeen.dress = seen->perception.dress;
                targetSeen.time = perceivedAt;
                targetSeen.info = ePerceptionInfo_NONE;
                report.pData = &targetSeen;
                report.zmsg = MSG_perception;
            } else {
                f32 perceivedAt = seen->perception.time;

                suspicion.type = ePerceptionType_Radio_TargetLost;
                suspicion.distance = 0.0f;
                suspicion.pos = seen->perception.pos;
                suspicion.source = seen->perception.source;
                suspicion.level = eInterestlevel_Suspicious;
                suspicion.dress = 0;
                suspicion.time = perceivedAt;
                suspicion.info = ePerceptionInfo_NONE;
                report.pData = &suspicion;
                report.zmsg = MSG_perception;
            }
            if (variables->cameraGuardFlags & ReportDirectly) {
                SF.SendCommand(pSS->m_rThis, report.zmsg, report.pData, pSS->m_rThis);
            } else {
                ScriptImports.Actorcommunication__Sendradiomessage_with_event(
                    pSS->m_rThis, ScriptImports.Zhm3Securitycamera__Getradiochannel(seen->camera), report);
            }
        }
    }
}

void Alllevels_Cameraguard_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if ((((Alllevels_Cameraguard_Variables *)pSS->m_pScriptVariables)->cameraGuardFlags & 2) || ((u32)(payload->type - 0x24) >= 2U)) {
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

void Alllevels_Cameraguard_on_securitycamera_activate(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Cameraguard_on_securitycamera_deactivate(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_securitycamera_deactivate_Payload *payload = pData;
    Alllevels_Cameraguard_ReportBrokenCamera_Frame *callFrame;
    Alllevels_Cameraguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Cameraguard_ReportBrokenCamera_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->cameraGuardFlags & 8) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((volatile Alllevels_Cameraguard_ReportBrokenCamera_Frame *)callFrame)->camera = payload->camera;
        __ob_rt_call(pSS, &callFrame->header, 4, &Alllevels_Cameraguard_ReportBrokenCamera_fc);
    }
    SF.Free(callFrame);
}

void Alllevels_Cameraguard_on_securitycamera_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Cameraguard_on_securitycamera_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_securitycamera_objectvisible_Payload *payload = pData;
    Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *callFrame;
    Alllevels_Cameraguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->cameraGuardFlags & 8) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        {
            Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *args = (Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *)callFrame;
            args->subject = payload->subject;
            args->flags = payload->flags;
            args->extraFlags = payload->extraFlags;
            args->cameraRef = payload->cameraRef;
        }
        __ob_rt_call(pSS, &callFrame->header, 2, &Alllevels_Perceptionconverter_ClassifyVisualPerception_fc);
    }
    SF.Free(callFrame);
}

void Alllevels_Cameraguard_on_securitycamera_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_securitycamera_objectvisibleupdate_Payload *payload = pData;
    Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *callFrame;
    Alllevels_Cameraguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->cameraGuardFlags & 8) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        {
            Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *args = (Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *)callFrame;
            args->subject = payload->subject;
            args->flags = payload->flags;
            args->extraFlags = payload->extraFlags;
            args->cameraRef = payload->cameraRef;
        }
        __ob_rt_call(pSS, &callFrame->header, 3, &Alllevels_Perceptionconverter_ClassifyVisualPerception_fc);
    }
    SF.Free(callFrame);
}

f32 Alllevels_Cameraguard_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Cameraguard_Variables *pScriptVariables;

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
        pScriptVariables->flag2DC_2 = 1;
        pScriptVariables->watchingCameras = 1;
        pScriptVariables->flag2DC_4 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DisableUpperBodyHoldAnimations_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Cameraguard_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Cameraguard_Variables *pScriptVariables;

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
        pScriptVariables->flag2DC_4 = 0;
        pScriptVariables->flag2DC_2 = 0;
        pScriptVariables->watchingCameras = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Cameraguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_securitycamera_objectvisible:
        Alllevels_Cameraguard_on_securitycamera_objectvisible(pSS, msg, pData);
        return;
    case MSG_securitycamera_objectvisibleupdate:
        Alllevels_Cameraguard_on_securitycamera_objectvisibleupdate(pSS, msg, pData);
        return;
    case MSG_securitycamera_objectnotvisible:
        Alllevels_Cameraguard_on_securitycamera_objectnotvisible(pSS, msg, pData);
        return;
    case MSG_securitycamera_deactivate:
        Alllevels_Cameraguard_on_securitycamera_deactivate(pSS, msg, pData);
        return;
    case MSG_cameraperception:
        Alllevels_Cameraguard_on_cameraperception(pSS, msg, pData);
        return;
    case MSG_perception:
        Alllevels_Cameraguard_on_perception(pSS, msg, pData);
        return;
    case MSG_securitycamera_activate:
        Alllevels_Cameraguard_on_securitycamera_activate(pSS, msg, pData);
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

f32 Alllevels_Cameraguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Cameraguard_root_enter_fc);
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

void Alllevels_Cameraguard_StaticImports(ScriptState *pSS) {
}

void Alllevels_Cameraguard_Initialize(void) {
}

f32 Alllevels_Cameraguard_ReportBrokenCamera(ScriptState *pSS) {
    typedef struct {
        u8 beforeIdleState[SC_MEMBER_OFFSET(Alllevels_Cameraguard_Variables, idleState)];
        const STATECONTROLLER *idleState;
        u8 beforeInterest[SC_MEMBER_OFFSET(Alllevels_Cameraguard_Variables, perception.level) - SC_MEMBER_OFFSET(Alllevels_Cameraguard_Variables, approachSource)];
        eInterestlevel interest;
        u8 beforeFlags[SC_MEMBER_OFFSET(Alllevels_Cameraguard_Variables, cameraGuardFlags) - SC_MEMBER_OFFSET(Alllevels_Cameraguard_Variables, perception.dress)];
        volatile u32 flags;
    } CameraGuardVariables;
    typedef char check_camera_guard_variables[(sizeof(void *) != 4 || sizeof(CameraGuardVariables) == 0x2E0) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF camera;
        int radioChannel;
        REF brokenCamera;
        ZSC_EVENT report;
        ScriptPerception perception;
        v3 footPoint;
    } BrokenCameraFrame;
    typedef char check_broken_camera_frame[(sizeof(void *) != 4 || sizeof(BrokenCameraFrame) == 0x5C) ? 1 : -1];
    enum { ReportDirectly = 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    CameraGuardVariables *variables = pSS->m_pScriptVariables;
    volatile BrokenCameraFrame *frame = (volatile BrokenCameraFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->brokenCamera = frame->camera;
        ScriptImports.Zhm3Securitycamera__Getfootpoint((v3 *)&frame->footPoint, frame->brokenCamera);
        frame->perception.type = ePerceptionType_Radio_TargetLost;
        frame->perception.distance = 0.0f;
        variables->idleState = &Alllevels_Cameraguard_SitDownState;
        frame->perception.pos = frame->footPoint;
        frame->perception.source = frame->camera;
        frame->perception.level = eInterestlevel_Suspicious;
        frame->perception.dress = 0;
        frame->perception.time = ScriptImports.Engine__Gettime();
        frame->perception.info = ePerceptionInfo_BROKENCAMERA;
        frame->report.pData = (void *)&frame->perception;
        frame->report.zmsg = MSG_perception;
        if (variables->flags & ReportDirectly) {
            SF.SendCommand(pSS->m_rThis, frame->report.zmsg, frame->report.pData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        } else {
            void (*const *sendRadioMessage)(REF rSender, int channel, ScriptEventArgument event) =
                &ScriptImports.Actorcommunication__Sendradiomessage_with_event;

            frame->radioChannel = ScriptImports.Zhm3Securitycamera__Getradiochannel(frame->camera);
            (*sendRadioMessage)(pSS->m_rThis, frame->radioChannel, frame->report);
        }
        break;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Cameraguard_ChangeIdleState(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *volatile newIdleState;
        volatile u8 wasIdle : 1;
        u8 : 7;
        u8 padding[3];
        const STATECONTROLLER *volatile previousState;
    } IdleStateArguments;
    enum { EnterIdle = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Cameraguard_Variables *variables = pSS->m_pScriptVariables;
    IdleStateArguments *arguments = (IdleStateArguments *)pFrame;
    u16 frameSize;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frameSize = SC_VIRTUAL_FUNCTION(pSS, EnterIdle)->m_lInputSize;
        if (frameSize != 0) {
            LocalVarEntry *child = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arguments->previousState = pSS->m_pStateController;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        arguments->wasIdle = variables->idleState == arguments->previousState;
        variables->idleState = arguments->newIdleState;
        if (arguments->wasIdle) {
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, EnterIdle));
            return SC_CONTINUE;
        }
    case 2:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Cameraguard_PlaySeatedAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySeatedAnimation_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Cameraguard_MonitorCameraState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Cameraguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->watchingCameras = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Cameraguard_MonitorCameraState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Cameraguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Cameraguard_SitDownState;
        pScriptVariables->flag2DC_2 = 0;
        pScriptVariables->watchingCameras = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Cameraguard_MonitorCameraState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayStandAnimation)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayStandAnimation));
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

f32 Alllevels_Cameraguard_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Cameraguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Cameraguard_SitDownState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Cameraguard_ChangeIdleState_Frame Alllevels_Cameraguard_ChangeIdleState;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Cameraguard_SitDownState_run_Children;

f32 Alllevels_Cameraguard_SitDownState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 results;
        u8 pad[3];
        s32 savedResult;
        volatile s32 savedSecond;
    } CameraguardFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        volatile u8 flags;
        u8 pad[3];
        volatile uptr state;
        const STATECONTROLLER *volatile other;
    } SelectArgs;
    typedef struct {
        LocalVarEntry header;
        volatile u8 flags;
        volatile u8 sitFlags;
        u8 pad[2];
        volatile s32 value;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *volatile) state;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *volatile) other;
    } ApproachArgs;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 flags;
        u8 pad[2];
        f32 timeout;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *volatile) state;
    } ReactArgs;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *target;
    } TargetArgs;
    enum {
        MinimumChildFrameSize = sizeof(Alllevels_Cameraguard_SitDownState_run_Children),
        VirtualReactSlot = 50,
    };

    u16 childSize = MinimumChildFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile CameraguardFrame *vframe = (volatile CameraguardFrame *)pFrame;
    Alllevels_Cameraguard_Variables *variables = pSS->m_pScriptVariables;
    CameraguardFrame *frame = (CameraguardFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VirtualReactSlot)->m_lInputSize;
        if (childSize < slotSize) {
            childSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(childSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = childSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *)primary = variables->primaryState;
        if (primary != 0) {
            SelectArgs *args = (SelectArgs *)pFrame->m_pNextVariables;
            args->state = (uptr)primary;
            args->other = NULL;
            args->flags |= 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            SelectArgs *args = (SelectArgs *)pFrame->m_pNextVariables;
            args->state = variables->fallbackState;
            args->other = NULL;
            args->flags &= 0xFE;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    }
    case 2: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        frame->savedResult = ((SelectArgs *)next)->result;
        if (variables->secondary) {
            {
                ApproachArgs *args = (ApproachArgs *)next;
                args->state = 0;
                args->value = variables->target3;
                args->sitFlags &= 0xFE;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
            return SC_CONTINUE;
        }
        {
            ApproachArgs *args = (ApproachArgs *)next;
            args->state = 0;
            args->other = variables->primaryState;
            args->value = variables->target3;
            args->flags &= 0xFE;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_SitDownWithAnimations_fc);
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        frame->results = (frame->results & 0xFE) | (((ApproachArgs *)next)->flags & 1);
        if (!(u8)(vframe->results & 1)) {
            ((ScriptStateChangeArguments *)next)->target = &Alllevels_Cameraguard_MonitorCameraState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto tail4;
    }
    case 6: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SC_POINTER_TYPED_WORD(const STATECONTROLLER *)secondary = variables->secondaryState;
        frame->savedSecond = ((SelectArgs *)next)->result;
        if (secondary != 0) {
            {
                ReactArgs *args = (ReactArgs *)next;
                args->state = secondary;
                args->flags &= 0xFE;
            }
            ((ReactArgs *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VirtualReactSlot));
            return SC_CONTINUE;
        case 7:
            vframe->results =
                (vframe->results & 0xFD) |
                ((((ReactArgs *)pFrame->m_pNextVariables)->result & 1) * 2);
        }
        variables->flag2DC_2 = 1;
        ((TargetArgs *)pFrame->m_pNextVariables)->target = &Alllevels_Cameraguard_MonitorCameraState;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Cameraguard_ChangeIdleState_fc);
        return SC_CONTINUE;
    }
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 4:
        goto tail4;
    case 5:
        goto tail5;
    case 8:
        goto tail8;
tail4:
tail5:
tail8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    }
}

void Alllevels_Cameraguard_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Cameraguard_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Cameraguard_PlayStandAnimation(ScriptState *pSS) {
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
