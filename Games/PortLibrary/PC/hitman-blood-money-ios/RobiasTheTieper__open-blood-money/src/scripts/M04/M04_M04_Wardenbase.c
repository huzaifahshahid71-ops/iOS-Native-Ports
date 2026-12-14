#include "openblood/decompiled.h"
#include "payloads.h"
#include "M04_M04_Wardenbase.h"
#include "module-support.h"

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayAnimationIfAllowed_fc;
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
extern const STATECONTROLLER Alllevels_Human_HuntTargetState;
extern const STATECONTROLLER Alllevels_Human_StandDownState;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Movement_Walk_Left;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M04_M04_Wardenbase_FollowTargetAtRelativePosition_fc;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AttackTargetState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AttackTargetState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AttackTargetState_run_fc;
const STATECONTROLLER M04_M04_Wardenbase_AttackTargetState;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AimAtTargetState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AimAtTargetState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AimAtTargetState_run_fc;
const STATECONTROLLER M04_M04_Wardenbase_AimAtTargetState;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_StrafeSideways_fc;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_ReactToDamageStatus_fc;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_root_run_fc;
const STATECONTROLLER M04_M04_Wardenbase_root;
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AttackWithStunGun_fc;
f32 M04_M04_Wardenbase_FollowTargetAtRelativePosition(ScriptState *pSS);
f32 M04_M04_Wardenbase_AttackTargetState_enter(ScriptState *pSS);
f32 M04_M04_Wardenbase_AttackTargetState_destroy(ScriptState *pSS);
f32 M04_M04_Wardenbase_AttackTargetState_run(ScriptState *pSS);
f32 M04_M04_Wardenbase_AimAtTargetState_enter(ScriptState *pSS);
f32 M04_M04_Wardenbase_AimAtTargetState_destroy(ScriptState *pSS);
void M04_M04_Wardenbase_AttackTargetState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Wardenbase_AttackTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Wardenbase_AimAtTargetState_run(ScriptState *pSS);
f32 M04_M04_Wardenbase_root_enter(ScriptState *pSS);
f32 M04_M04_Wardenbase_StrafeSideways(ScriptState *pSS);
void M04_M04_Wardenbase_Imports(ScriptState *pSS);
void M04_M04_Wardenbase_on_stungunfinished(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Wardenbase_ReactToDamageStatus(ScriptState *pSS);
void M04_M04_Wardenbase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Wardenbase_root_run(ScriptState *pSS);
void M04_M04_Wardenbase_StaticImports(ScriptState *pSS);
void M04_M04_Wardenbase_Initialize(void);
f32 M04_M04_Wardenbase_AttackWithStunGun(ScriptState *pSS);
void M04_M04_Wardenbase_UnpackResources(ScriptState *pSS);
void M04_M04_Wardenbase_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Wardenbase_functions[] = {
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
    &M04_M04_Wardenbase_ReactToDamageStatus_fc,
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
    &M04_M04_Wardenbase_StrafeSideways_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_RunToPosition = 28
};
static const STATECONTROLLER *const M04_M04_Wardenbase_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Human_UnconsciousState,
    &Alllevels_Basefunc_DeadState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
    &Alllevels_Human_ExitCarState,
    &M04_M04_Wardenbase_AimAtTargetState,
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
};
static unsigned short M04_M04_Wardenbase_FollowTargetAtRelativePosition_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame, onTick), SC_MEMBER_END(M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame, onTick), FIXUP_END };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_FollowTargetAtRelativePosition_fc = { M04_M04_Wardenbase_FollowTargetAtRelativePosition, sizeof(M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame), SC_LOCALS_SIZE(M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame, flags), M04_M04_Wardenbase_FollowTargetAtRelativePosition_fc_strings };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AttackTargetState_enter_fc = { M04_M04_Wardenbase_AttackTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AttackTargetState_destroy_fc = { M04_M04_Wardenbase_AttackTargetState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AttackTargetState_run_fc = { M04_M04_Wardenbase_AttackTargetState_run, sizeof(M04_M04_Wardenbase_AttackTargetState_run_Frame), SC_LOCALS_SIZE(M04_M04_Wardenbase_AttackTargetState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AimAtTargetState_enter_fc = { M04_M04_Wardenbase_AimAtTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AimAtTargetState_destroy_fc = { M04_M04_Wardenbase_AimAtTargetState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AimAtTargetState_run_fc = { M04_M04_Wardenbase_AimAtTargetState_run, sizeof(M04_M04_Wardenbase_AimAtTargetState_run_Frame), SC_LOCALS_SIZE(M04_M04_Wardenbase_AimAtTargetState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_root_enter_fc = { M04_M04_Wardenbase_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_StrafeSideways_fc = { M04_M04_Wardenbase_StrafeSideways, sizeof(M04_M04_Wardenbase_StrafeSideways_Frame), SC_LOCALS_SIZE(M04_M04_Wardenbase_StrafeSideways_Frame, leftResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_ReactToDamageStatus_fc = { M04_M04_Wardenbase_ReactToDamageStatus, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_root_run_fc = { M04_M04_Wardenbase_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Wardenbase_AttackWithStunGun_fc = { M04_M04_Wardenbase_AttackWithStunGun, sizeof(M04_M04_Wardenbase_AttackWithStunGun_Frame), SC_LOCALS_SIZE(M04_M04_Wardenbase_AttackWithStunGun_Frame, unknown1F), 0 };
const STATECONTROLLER M04_M04_Wardenbase_root = { &M04_M04_Wardenbase_root_run_fc, &M04_M04_Wardenbase_root_enter_fc, 0, 0, M04_M04_Wardenbase_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M04_M04_Wardenbase_AttackTargetState = { &M04_M04_Wardenbase_AttackTargetState_run_fc, &M04_M04_Wardenbase_AttackTargetState_enter_fc, &M04_M04_Wardenbase_AttackTargetState_destroy_fc, M04_M04_Wardenbase_AttackTargetState_messages, M04_M04_Wardenbase_functions, 3, 6, &M04_M04_Wardenbase_AimAtTargetState, 0 };
const STATECONTROLLER M04_M04_Wardenbase_AimAtTargetState = { &M04_M04_Wardenbase_AimAtTargetState_run_fc, &M04_M04_Wardenbase_AimAtTargetState_enter_fc, &M04_M04_Wardenbase_AimAtTargetState_destroy_fc, M04_M04_Wardenbase_AttackTargetState_messages, M04_M04_Wardenbase_functions, 2, 6, &M04_M04_Wardenbase_root, 0 };
static const SCRIPTIMPORT M04_M04_Wardenbase_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Wardenbase_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Wardenbase = {
    "M04_M04_Wardenbase",
    sizeof(M04_M04_Wardenbase_Variables),
    sizeof(M04_M04_Wardenbase_StateVariables),
    &M04_M04_Wardenbase_root,
    &__ob_script_Alllevels_Guard,
    M04_M04_Wardenbase_virtual_states,
    M04_M04_Wardenbase_ProcessMessage,
    M04_M04_Wardenbase_Initialize,
    M04_M04_Wardenbase_statics,
    M04_M04_Wardenbase_Imports,
    M04_M04_Wardenbase_StaticImports,
    M04_M04_Wardenbase_UnpackResources,
    M04_M04_Wardenbase_UnpackStaticResources,
    M04_M04_Wardenbase_properties
};

f32 M04_M04_Wardenbase_FollowTargetAtRelativePosition(ScriptState *pSS) {
    struct MoveStatusVars {
        u8 pad_000[0x44];
        s32 moveStatus;
    };
    struct RelFollowFrame {
        LocalVarEntry header;
        s32 result;
        f32 relX;
        f32 relY;
        f32 relZ;
        REF target;
        const FUNCTIONCONTROLLER *onTick;
        u8 flags;
        u8 pad_2D[3];
        f32 stopRadius;
        f32 offsetLen;
        v3 nextPos;
        s32 failedCode;
        REF trackedTarget;
        v3 goalPos;
        v3 targetPos;
        v3 offsetVec;
    };
    struct MoveToPosArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        v3 pos;
    };
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RelFollowFrame) == 0x70 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Wardenbase_Variables *vars = pSS->m_pScriptVariables;
    struct RelFollowFrame *frame = (struct RelFollowFrame *)pFrame;
    volatile M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame *vframe = (volatile M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToPosition)->m_lInputSize;
        if (vframe->onTick != NULL) {
            u16 tickSize = vframe->onTick->m_lInputSize;
            if (frameSize < tickSize) {
                frameSize = tickSize;
            }
        }
        if (frameSize != 0) {
            LocalVarEntry *nextVars = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = nextVars;
            if (nextVars == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        vframe->x = vframe->relX;
        vframe->y = vframe->relY;
        vframe->z = vframe->relZ;
        vframe->offsetLen = ScriptImports.Math__Vlen(&frame->offsetVec);
        vframe->trackedTarget = vframe->target;
        ScriptImports.Zgeom__Getobjectrelpos(&frame->goalPos, vframe->trackedTarget, vframe->relX, vframe->relY, vframe->relZ);
        ScriptImports.Zgeom__Getposition(&frame->targetPos, vframe->trackedTarget);
        if (ScriptImports.Pathfinder__Iswallbetweenpoints(&frame->targetPos, &frame->goalPos) != 0 ||
            ScriptImports.Zhm3Actor__Ispointinsideelevatorarea(pSS->m_rThis, &frame->goalPos) != 0 ||
            ScriptImports.Pathfinder__Isvectinside(&frame->goalPos) == 0) {
            vframe->stopRadius = vframe->offsetLen;
            ScriptImports.Zgeom__Getposition(&frame->goalPos, vframe->trackedTarget);
        } else {
            vframe->stopRadius = 15.0f;
        }
        ((Alllevels_Basefunc_RunToPosition_Frame *)pFrame->m_pNextVariables)->destination = *(volatile v3 *)&frame->goalPos;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToPosition));
        return SC_CONTINUE;
    case 2:
        frame->flags = (frame->flags & 0xFEU) | (((volatile struct MoveToPosArgs *)pFrame->m_pNextVariables)->result & 1U);
        if (!(vframe->flags & 1U)) {
            goto fail_exit;
        }
    case 3:
    case 4:
    case 8:
track_loop:
        if (ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &frame->goalPos) < vframe->stopRadius) {
            goto finish;
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ScriptImports.Zgeom__Getobjectrelpos(&frame->nextPos, vframe->trackedTarget, vframe->relX, vframe->relY, vframe->relZ);
        ScriptImports.Zgeom__Getposition(&frame->targetPos, vframe->trackedTarget);
        if (ScriptImports.Pathfinder__Iswallbetweenpoints(&frame->targetPos, &frame->nextPos) != 0 ||
            ScriptImports.Zhm3Actor__Ispointinsideelevatorarea(pSS->m_rThis, &frame->nextPos) != 0 ||
            ScriptImports.Pathfinder__Isvectinside(&frame->nextPos) == 0) {
            vframe->stopRadius = vframe->offsetLen;
            ScriptImports.Zgeom__Getposition(&frame->nextPos, vframe->trackedTarget);
        } else {
            vframe->stopRadius = 15.0f;
        }
        if (ScriptImports.Math__Vdist(&frame->goalPos, &frame->nextPos) > 15.0f || vars->pathStatus != 0) {
            ScriptImports.Math__Vcpy(&frame->goalPos, &frame->nextPos);
            ((Alllevels_Basefunc_RunToPosition_Frame *)pFrame->m_pNextVariables)->destination = *(volatile v3 *)&frame->goalPos;
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToPosition));
            return SC_CONTINUE;
        }
wait_tick:
        pFrame->m_lFunctionIndex = 7;
        return 0.3f;
    case 9:
finish:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        vframe->result = vars->pathStatus;
        break;
fail_exit:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        vframe->failedCode = 1;
        frame->result = vframe->failedCode;
        break;
    case 6:
        frame->flags = (frame->flags & 0xFDU) | ((((volatile struct MoveToPosArgs *)pFrame->m_pNextVariables)->result & 1U) << 1);
        if (!(vframe->flags & 2U)) {
            goto fail_exit;
        }
        goto wait_tick;
    case 7:
        if (vframe->onTick != NULL) {
            __ob_rt_call(pSS, pFrame, 8, vframe->onTick);
            return SC_CONTINUE;
        }
        goto track_loop;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Wardenbase_AttackTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Wardenbase_AttackTargetState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    M04_M04_Wardenbase_AttackWithStunGun_Frame M04_M04_Wardenbase_AttackWithStunGun;
    M04_M04_Wardenbase_FollowTargetAtRelativePosition_Frame M04_M04_Wardenbase_FollowTargetAtRelativePosition;
    M04_M04_Wardenbase_StrafeSideways_Frame M04_M04_Wardenbase_StrafeSideways;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Wardenbase_AttackTargetState_run_Children;

f32 M04_M04_Wardenbase_AttackTargetState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct WardenVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, target) - SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, lastVisualFlags)];
        REF targetActor;
    };
    struct WardenState2Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        f32 distToTarget;
        f32 offsetX;
        f32 offsetZ;
        s32 circleMoveResult;
        s32 approachMoveResult;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct WeaponFlagArgs {
        LocalVarEntry header;
        u8 flags;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct ClearAlertArgs {
        LocalVarEntry header;
        s32 alertState;
        s32 alertReason;
    };
    struct AttackCheckArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF target;
    };
    struct RelMoveArgs {
        LocalVarEntry header;
        s32 result;
        f32 relX;
        f32 relY;
        f32 relZ;
        REF target;
        const FUNCTIONCONTROLLER *onTick;
    };
    struct StrafeArgs {
        LocalVarEntry header;
        s32 direction;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct WardenVars) == 0x50 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct WardenState2Frame) == 0x2C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct WardenVars *vars = (struct WardenVars *)pSS->m_pScriptVariables;
    struct WardenState2Frame *frame = (struct WardenState2Frame *)pFrame;
    volatile struct WardenState2Frame *vframe = (volatile struct WardenState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M04_M04_Wardenbase_AttackTargetState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Wardenbase_AttackTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = vars->targetActor;
        ((volatile FlagBits8 *)&turn->options)->b0 = 1;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct TurnArgs *prev = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        ((FlagBits8 *)&frame->flags)->b0 = ((volatile FlagBits8 *)&prev->result)->b0;
        ((volatile FlagBits8 *)&((struct WeaponFlagArgs *)prev)->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (!vars->baseFlags.bits.b14) {
            ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_HuntTargetState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:
            goto fight_loop;
        }
    case 5:
    case 6:
fight_loop:
        if (ScriptImports.Zactor__Isdead(vars->targetActor)) {
            goto do_clear;
        }
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        if (ScriptImports.Silevelcontrol__Hashmweaponinhand()) {
            ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_FleeFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
        frame->distToTarget = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->targetActor);
        if (vframe->distToTarget <= 120.0f) {
            ((struct AttackCheckArgs *)pFrame->m_pNextVariables)->target = vars->targetActor;
            __ob_rt_call(pSS, pFrame, 9, &M04_M04_Wardenbase_AttackWithStunGun_fc);
            return SC_CONTINUE;
        } else {
            volatile struct RelMoveArgs *move = (volatile struct RelMoveArgs *)pFrame->m_pNextVariables;
            move->target = vars->targetActor;
            move->relX = 0.0f;
            move->relY = 0.0f;
            move->relZ = 100.0f;
            move->onTick = NULL;
            __ob_rt_call(pSS, pFrame, 13, &M04_M04_Wardenbase_FollowTargetAtRelativePosition_fc);
            return SC_CONTINUE;
        case 13:
            frame->approachMoveResult = ((volatile struct RelMoveArgs *)pFrame->m_pNextVariables)->result;
            goto fight_loop;
        }
    case 14:
do_clear:
        {
            volatile struct ClearAlertArgs *clr = (volatile struct ClearAlertArgs *)pFrame->m_pNextVariables;
            clr->alertReason = 0;
            clr->alertState = 0;
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Perceptionconverter_SetFightTarget_fc);
            return SC_CONTINUE;
        }
    case 9:
        ((FlagBits8 *)&frame->flags)->b1 =
            ((volatile FlagBits8 *)&((struct AttackCheckArgs *)pFrame->m_pNextVariables)->result)->b0;
        if (!((volatile FlagBits8 *)&frame->flags)->b1) {
            f32 half = 0.5f;
            volatile struct RelMoveArgs *move;
            frame->offsetX = ScriptImports.Engine__Random() * 100.0f;
            frame->offsetZ = ScriptImports.Math__Sqrt(10000.0f - vframe->offsetX * vframe->offsetX);
            if (ScriptImports.Engine__Random() > half) {
                frame->offsetX = -vframe->offsetX;
            }
            if (ScriptImports.Engine__Random() < half) {
                frame->offsetZ = -vframe->offsetZ;
            }
            move = (volatile struct RelMoveArgs *)pFrame->m_pNextVariables;
            move->target = vars->targetActor;
            move->relX = vframe->offsetX;
            move->relY = 0.0f;
            move->relZ = vframe->offsetZ;
            move->onTick = NULL;
            __ob_rt_call(pSS, pFrame, 10, &M04_M04_Wardenbase_FollowTargetAtRelativePosition_fc);
            return SC_CONTINUE;
        case 10:
            frame->circleMoveResult = ((volatile struct RelMoveArgs *)pFrame->m_pNextVariables)->result;
            goto fight_loop;
        }
        if (ScriptImports.Engine__Random() < 0.8f) {
            if (ScriptImports.Engine__Random() < 0.5f) {
                ((volatile struct StrafeArgs *)pFrame->m_pNextVariables)->direction = 1;
                __ob_rt_call(pSS, pFrame, 11, &M04_M04_Wardenbase_StrafeSideways_fc);
                return SC_CONTINUE;
            case 11:;
            } else {
                ((volatile struct StrafeArgs *)pFrame->m_pNextVariables)->direction = 0;
                __ob_rt_call(pSS, pFrame, 12, &M04_M04_Wardenbase_StrafeSideways_fc);
                return SC_CONTINUE;
            case 12:;
            }
        }
        goto fight_loop;
    case 15:
        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_StandDownState;
        __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 16:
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

f32 M04_M04_Wardenbase_AimAtTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Wardenbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 0;
        if (pScriptVariables->target == Alllevels_Perceptionconverter_savedHitman) {
            ScriptImports.Zhm3Actor__Setvisibletypes(pSS->m_rThis, SEEABLE_Player);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M04_M04_Wardenbase_AimAtTargetState_destroy_Children;

f32 M04_M04_Wardenbase_AimAtTargetState_destroy(ScriptState *pSS) {
    Alllevels_Human_AimWeaponAtObject_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Wardenbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Wardenbase_AimAtTargetState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Wardenbase_AimAtTargetState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        next->duration = 0;
        next->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 3:
        if (pScriptVariables->target == Alllevels_Perceptionconverter_savedHitman) {
            ScriptImports.Zhm3Actor__Setvisibletypes(pSS->m_rThis, SEEABLE_All);
        }
        pScriptVariables->lookAtEnabled = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Wardenbase_AttackTargetState_on_perception_Children;

void M04_M04_Wardenbase_AttackTargetState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    Alllevels_Human_AimWeaponAtObject_Frame *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    s32 perceptionType;
    u32 humanshieldtarget;
    void (*process)(ScriptState *, u16, void *);
    M04_M04_Wardenbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M04_M04_Wardenbase_AttackTargetState_on_perception_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    perceptionType = payload->type;
    if (perceptionType == ePerceptionType_SourceNotVisible) {
        pScriptVariables->blownDisguise = 0;
        stateFrame->target = 0;
        stateFrame->duration = 0;
        __ob_rt_call(pSS, &stateFrame->header, 4, &Alllevels_Human_AimWeaponAtObject_fc);
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
        ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Human_HuntTargetState;
        __ob_rt_call_state(pSS, &stateFrame->header, 5, &__ob_rt_change_state);
    } else if (perceptionType == ePerceptionType_HitmanHumanShield) {
        humanshieldtarget = ScriptImports.Silevelcontrol__Gethumanshieldtarget();
        if ((humanshieldtarget != 0) && (humanshieldtarget != pScriptVariables->shieldTarget)) {
            ScriptImports.Zgeom__Isinview(pSS->m_rThis);
        }
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_5:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process == NULL) {
            if (parent != NULL) {
                goto loop_5;
            }
        } else {
            process(pSS, msg, pData);
        }
    }
    SF.Free(stateFrame);
}

void M04_M04_Wardenbase_AttackTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M04_M04_Wardenbase_AttackTargetState_on_perception(pSS, msg, pData);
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
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Wardenbase_AimAtTargetState_run_Children;

f32 M04_M04_Wardenbase_AimAtTargetState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct WardenVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, target) - SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, lastVisualFlags)];
        REF targetActor;
        u8 pad_050[SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, status) - SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, perception)];
        ScriptFlagWord combatFlags;
    };
    struct WardenState1Frame {
        LocalVarEntry header;
        u8 flags;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtIfNotAlreadyArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct AlertArgs {
        LocalVarEntry header;
        s32 level;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct WardenVars) == 0xF0 ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Wardenbase_AimAtTargetState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct WardenVars *vars = (struct WardenVars *)pSS->m_pScriptVariables;
    struct WardenState1Frame *frame = (struct WardenState1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, 118)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!vars->combatFlags.bits.b7 || ScriptImports.Silevelcontrol__Hashmweaponinhand() != 0) {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_FleeFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = vars->targetActor;
        ((volatile FlagBits8 *)&turn->options)->b0 = 1;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct LookAtIfNotAlreadyArgs *prev = (volatile struct LookAtIfNotAlreadyArgs *)pFrame->m_pNextVariables;
        ((FlagBits8 *)&frame->flags)->b0 = ((volatile FlagBits8 *)&prev->result)->b0;
        ((volatile struct LookAtArgs *)prev)->target = vars->targetActor;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 4:
        vars->baseFlags.bits.b14 = ScriptImports.Zhm3Actor__Isobjectvisible(pSS->m_rThis, vars->targetActor);
        if (!vars->baseFlags.bits.b14) {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_HuntTargetState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
        ((struct AlertArgs *)pFrame->m_pNextVariables)->level = 4;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 6:
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, 118));
        return SC_CONTINUE;
    case 7:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M04_M04_Wardenbase_AttackTargetState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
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

f32 M04_M04_Wardenbase_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Wardenbase_Variables *pScriptVariables;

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
        pScriptVariables->flag2DC_1 = 0;
        pScriptVariables->flag2DC_0 = 0;
        ((s16 *)&pScriptVariables->wardenFlags)[1] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Sedated");
        pScriptVariables->removalUpperBodyAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Sedated");
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Wardenbase_StrafeSideways(ScriptState *pSS) {
    struct StrafeFrame {
        LocalVarEntry header;
        s32 direction;
        s32 leftResult;
        s32 rightResult;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 result;
        s32 mode;
        anim clip;
    };
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct StrafeFrame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M04_M04_Wardenbase_StrafeSideways_Frame *vframe = (volatile M04_M04_Wardenbase_StrafeSideways_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        nextVars = SF.Alloc(sizeof(M04_PlayAnimationIfAllowed_Frame));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_PlayAnimationIfAllowed_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    }
    case 1:
        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 1);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        switch (vframe->direction) {
        case 0: {
            volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayAnimationIfAllowed_fc);
            return SC_CONTINUE;
        }
        case 1: {
            volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            args->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayAnimationIfAllowed_fc);
            return SC_CONTINUE;
        }
        }
wait_exit:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 0);
        break;
    case 2:
        vframe->leftResult = ((volatile struct PlayAnimArgs *)pFrame->m_pNextVariables)->result;
        goto wait_exit;
    case 3:
        vframe->rightResult = ((volatile struct PlayAnimArgs *)pFrame->m_pNextVariables)->result;
        goto wait_exit;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Wardenbase_Imports(ScriptState *pSS) {
    Alllevels_Guard_Imports(pSS);
}

void M04_M04_Wardenbase_on_stungunfinished(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_stungunfinished_Payload *payload = pData;
    s32 updatedWardenFlags;
    M04_M04_Wardenbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    updatedWardenFlags = pScriptVariables->wardenFlags | 2;
    pScriptVariables->wardenFlags = updatedWardenFlags;
    pScriptVariables->wardenFlags = (updatedWardenFlags & ~1) | (payload->stunGunFinished & 1);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
} M04_M04_Wardenbase_ReactToDamageStatus_Children;

f32 M04_M04_Wardenbase_ReactToDamageStatus(ScriptState *pSS) {
    typedef struct {
        u8 beforeRemovalAnimations[SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, wardenFlags) + 0x2];
        anim removalAnim;
        anim removalUpperBodyAnim;
        u8 tailPadding[sizeof(M04_M04_Wardenbase_Variables) - SC_MEMBER_END(M04_M04_Wardenbase_Variables, removalUpperBodyAnim)];
    } WardenVariables;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 padding;
        anim clip;
    } UpperBodyArguments;
    typedef char check_warden_variables[(sizeof(void *) != 4 || sizeof(WardenVariables) == 0x2E4) ? 1 : -1];
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    WardenVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M04_M04_Wardenbase_ReactToDamageStatus_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Wardenbase_ReactToDamageStatus_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Canplayanimpf(pSS->m_rThis, variables->removalAnim, 1)) {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = variables->removalAnim;
                args->playbackMode = PlayOnce;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        } else {
            ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->clip = variables->removalUpperBodyAnim;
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

void M04_M04_Wardenbase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_stungunfinished:
        M04_M04_Wardenbase_on_stungunfinished(pSS, msg, pData);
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

f32 M04_M04_Wardenbase_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Wardenbase_root_enter_fc);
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

void M04_M04_Wardenbase_StaticImports(ScriptState *pSS) {
}

void M04_M04_Wardenbase_Initialize(void) {
}

typedef union {
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M04_M04_Wardenbase_AttackWithStunGun_Children;

f32 M04_M04_Wardenbase_AttackWithStunGun(ScriptState *pSS) {
    typedef struct {
        u8 beforeStunFlags[SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, wardenFlags)];
        union {
            u32 flags;
            struct {
                u8 succeeded : 1;
                u8 finished : 1;
                u8 : 6;
            } bits;
        } stun;
        u8 tailPadding[sizeof(M04_M04_Wardenbase_Variables) - SC_MEMBER_OFFSET(M04_M04_Wardenbase_Variables, removalUpperBodyAnim)];
    } WardenVariables;
    typedef struct {
        u8 facingTarget : 1;
        u8 : 7;
    } TurnResult;
    typedef struct {
        LocalVarEntry header;
        u8 stunned;
        REF target;
        TurnResult turn;
    } StunFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 turnFlag : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef char check_warden_variables[(sizeof(void *) != 4 || sizeof(WardenVariables) == 0x2E4) ? 1 : -1];
    typedef char check_stun_frame[(sizeof(void *) != 4 || sizeof(StunFrame) == 0x20) ? 1 : -1];
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    enum { StunFinished = 2 };
    const f32 waitForEvent = SC_YIELD;
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    StunFrame *frame;
    volatile StunFrame *vframe;
    TurnResult *turn;
    WardenVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (StunFrame *)pFrame;
    vframe = (volatile StunFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M04_M04_Wardenbase_AttackWithStunGun_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Wardenbase_AttackWithStunGun_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->stun.bits.finished = 0;
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = 0;
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = vframe->target;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->turnFlag = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        turn = &frame->turn;
        turn->facingTarget = ((volatile TurnArguments *)pFrame->m_pNextVariables)->turned;
        ScriptImports.Zhm3Actor__Stungunattack(pSS->m_rThis);
    case 4:
        if (!(variables->stun.flags & StunFinished) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 4;
            return waitForEvent;
        }
        frame->stunned = variables->stun.bits.succeeded;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Wardenbase_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Wardenbase_UnpackStaticResources(ScriptState *pSS) {
}
