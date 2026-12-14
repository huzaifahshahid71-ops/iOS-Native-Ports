#include "openblood/decompiled.h"
#include "M11_M11_Friskguard.h"

extern f32 M11_M11_Friskguard_savedStatic0;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER M11_M11_Baseguard_root_enter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguard_EnterIdle_fc;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguard;
extern const STATECONTROLLER M11_M11_Baseguard_root;
void M11_M11_Baseguard_Imports(ScriptState *pSS);
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;

const FUNCTIONCONTROLLER M11_M11_Friskguard_IsWearingListedSuit_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_FindMatchingSuit_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_WalkToFriskPostState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_WalkToFriskPostState_run_fc;
const STATECONTROLLER M11_M11_Friskguard_WalkToFriskPostState;
const FUNCTIONCONTROLLER M11_M11_Friskguard_GuardFriskPostState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_GuardFriskPostState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_GuardFriskPostState_run_fc;
const STATECONTROLLER M11_M11_Friskguard_GuardFriskPostState;
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlaySuitcaseSearchOneLiner_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayGarageElevatorOneLiner_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsGuardLine_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsGuardRemark_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsGuestRemark_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsWorkerRemark_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanBackstageLine_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanBackstageRemark_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_SpeakTrespassWarning_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguard_root_run_fc;
const STATECONTROLLER M11_M11_Friskguard_root;
f32 M11_M11_Friskguard_IsWearingListedSuit(ScriptState *pSS);
f32 M11_M11_Friskguard_FindMatchingSuit(ScriptState *pSS);
f32 M11_M11_Friskguard_root_enter(ScriptState *pSS);
void M11_M11_Friskguard_Imports(ScriptState *pSS);
f32 M11_M11_Friskguard_WalkToFriskPostState_enter(ScriptState *pSS);
f32 M11_M11_Friskguard_WalkToFriskPostState_run(ScriptState *pSS);
f32 M11_M11_Friskguard_GuardFriskPostState_enter(ScriptState *pSS);
f32 M11_M11_Friskguard_GuardFriskPostState_destroy(ScriptState *pSS);
f32 M11_M11_Friskguard_GuardFriskPostState_run(ScriptState *pSS);
f32 M11_M11_Friskguard_PlaySuitcaseSearchOneLiner(ScriptState *pSS);
f32 M11_M11_Friskguard_PlayGarageElevatorOneLiner(ScriptState *pSS);
f32 M11_M11_Friskguard_PlayHitmanAsGuardLine(ScriptState *pSS);
f32 M11_M11_Friskguard_PlayHitmanAsGuardRemark(ScriptState *pSS);
f32 M11_M11_Friskguard_PlayHitmanAsGuestRemark(ScriptState *pSS);
f32 M11_M11_Friskguard_PlayHitmanAsWorkerRemark(ScriptState *pSS);
f32 M11_M11_Friskguard_PlayHitmanBackstageLine(ScriptState *pSS);
f32 M11_M11_Friskguard_PlayHitmanBackstageRemark(ScriptState *pSS);
f32 M11_M11_Friskguard_SpeakTrespassWarning(ScriptState *pSS);
f32 M11_M11_Friskguard_root_run(ScriptState *pSS);
void M11_M11_Friskguard_StaticImports(ScriptState *pSS);
void M11_M11_Friskguard_Initialize(void);
void M11_M11_Friskguard_UnpackResources(ScriptState *pSS);
void M11_M11_Friskguard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Friskguard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M11_M11_Baseguard_EnterIdle_fc,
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
    &M11_M11_Friskguard_SpeakTrespassWarning_fc,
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
    &M11_M11_Friskguard_PlayGarageElevatorOneLiner_fc,
    &M11_M11_Friskguard_PlayHitmanAsGuardRemark_fc,
    &M11_M11_Friskguard_PlayHitmanAsWorkerRemark_fc,
    &M11_M11_Friskguard_PlayHitmanBackstageRemark_fc,
    &M11_M11_Friskguard_FindMatchingSuit_fc,
};
static const STATECONTROLLER *const M11_M11_Friskguard_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M11_M11_Friskguard_IsWearingListedSuit_fc = { M11_M11_Friskguard_IsWearingListedSuit, sizeof(M11_M11_Friskguard_IsWearingListedSuit_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_IsWearingListedSuit_Frame, unknown1E), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_FindMatchingSuit_fc = { M11_M11_Friskguard_FindMatchingSuit, sizeof(M11_M11_Friskguard_FindMatchingSuit_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_FindMatchingSuit_Frame, unknown1B), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_root_enter_fc = { M11_M11_Friskguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_WalkToFriskPostState_enter_fc = { M11_M11_Friskguard_WalkToFriskPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_WalkToFriskPostState_run_fc = { M11_M11_Friskguard_WalkToFriskPostState_run, sizeof(M11_M11_Friskguard_WalkToFriskPostState_run_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_WalkToFriskPostState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_GuardFriskPostState_enter_fc = { M11_M11_Friskguard_GuardFriskPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_GuardFriskPostState_destroy_fc = { M11_M11_Friskguard_GuardFriskPostState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_GuardFriskPostState_run_fc = { M11_M11_Friskguard_GuardFriskPostState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlaySuitcaseSearchOneLiner_fc = { M11_M11_Friskguard_PlaySuitcaseSearchOneLiner, sizeof(M11_M11_Friskguard_PlaySuitcaseSearchOneLiner_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_PlaySuitcaseSearchOneLiner_Frame, roll), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayGarageElevatorOneLiner_fc = { M11_M11_Friskguard_PlayGarageElevatorOneLiner, sizeof(M11_M11_Friskguard_PlayGarageElevatorOneLiner_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_PlayGarageElevatorOneLiner_Frame, roll), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsGuardLine_fc = { M11_M11_Friskguard_PlayHitmanAsGuardLine, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsGuardRemark_fc = { M11_M11_Friskguard_PlayHitmanAsGuardRemark, sizeof(M11_M11_Friskguard_PlayHitmanAsGuardRemark_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_PlayHitmanAsGuardRemark_Frame, roll), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsGuestRemark_fc = { M11_M11_Friskguard_PlayHitmanAsGuestRemark, sizeof(M11_M11_Friskguard_PlayHitmanAsGuestRemark_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_PlayHitmanAsGuestRemark_Frame, roll), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsWorkerRemark_fc = { M11_M11_Friskguard_PlayHitmanAsWorkerRemark, sizeof(M11_M11_Friskguard_PlayHitmanAsWorkerRemark_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_PlayHitmanAsWorkerRemark_Frame, roll), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanBackstageLine_fc = { M11_M11_Friskguard_PlayHitmanBackstageLine, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanBackstageRemark_fc = { M11_M11_Friskguard_PlayHitmanBackstageRemark, sizeof(M11_M11_Friskguard_PlayHitmanBackstageRemark_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_PlayHitmanBackstageRemark_Frame, roll), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_SpeakTrespassWarning_fc = { M11_M11_Friskguard_SpeakTrespassWarning, sizeof(M11_M11_Friskguard_SpeakTrespassWarning_Frame), SC_LOCALS_SIZE(M11_M11_Friskguard_SpeakTrespassWarning_Frame, randomRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguard_root_run_fc = { M11_M11_Friskguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Friskguard_root = { &M11_M11_Friskguard_root_run_fc, &M11_M11_Friskguard_root_enter_fc, 0, 0, M11_M11_Friskguard_functions, 1, 7, &M11_M11_Baseguard_root, 0 };
const STATECONTROLLER M11_M11_Friskguard_WalkToFriskPostState = { &M11_M11_Friskguard_WalkToFriskPostState_run_fc, &M11_M11_Friskguard_WalkToFriskPostState_enter_fc, 0, 0, M11_M11_Friskguard_functions, 2, 7, &M11_M11_Friskguard_root, 0 };
const STATECONTROLLER M11_M11_Friskguard_GuardFriskPostState = { &M11_M11_Friskguard_GuardFriskPostState_run_fc, &M11_M11_Friskguard_GuardFriskPostState_enter_fc, &M11_M11_Friskguard_GuardFriskPostState_destroy_fc, 0, M11_M11_Friskguard_functions, 3, 7, &M11_M11_Friskguard_WalkToFriskPostState, 0 };
static const SCRIPTIMPORT M11_M11_Friskguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Friskguard_statics[] = { { SGST_RAW, sizeof(M11_M11_Friskguard_savedStatic0), &M11_M11_Friskguard_savedStatic0 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Friskguard = {
    "M11_M11_Friskguard",
    sizeof(M11_M11_Friskguard_Variables),
    sizeof(M11_M11_Friskguard_StateVariables),
    &M11_M11_Friskguard_root,
    &__ob_script_M11_M11_Baseguard,
    M11_M11_Friskguard_virtual_states,
    0,
    M11_M11_Friskguard_Initialize,
    M11_M11_Friskguard_statics,
    M11_M11_Friskguard_Imports,
    M11_M11_Friskguard_StaticImports,
    M11_M11_Friskguard_UnpackResources,
    M11_M11_Friskguard_UnpackStaticResources,
    M11_M11_Friskguard_properties
};

f32 M11_M11_Friskguard_IsWearingListedSuit(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s8 wearingListedSuit;
        u8 pad15[3];
        REF suits;
        s8 index;
        s8 count;
    } SuitCheckFrame;
    typedef char check_suit_check_frame[(sizeof(void *) != 4 || sizeof(SuitCheckFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame;
    SuitCheckFrame *frame;
    volatile SuitCheckFrame *current;

    pFrame = __ob_rt_frame(pSS);
    frame = (SuitCheckFrame *)pFrame;
    current = frame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->count = ScriptImports.Zlist__Getcount(current->suits);
        frame->index = 0;
        for (;;) {
        case 2:
        case 4:
            if (current->index >= current->count) {
                break;
            }
            if (ScriptImports.Zlist__Getref(current->suits, current->index) == ScriptImports.Silevelcontrol__Getcurrenthitmansuit()) {
                frame->wearingListedSuit = 1;
finished:
                return __ob_rt_return(pSS);
            }
        case 3:
            frame->index = current->index + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->wearingListedSuit = 0;
        goto finished;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_FindMatchingSuit(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct FriskGuardSuitVars {
        u8 pad_000[0x2EC];
        REF suit5;
        REF suit0;
        REF suit1;
        REF suit3;
        REF suit4;
        REF suit2;
        REF suit6;
    };
    struct SuitMatchFrame {
        LocalVarEntry header;
        s32 matchedIndex;
        volatile FlagBits8 matchedFlags;
    };
    struct CheckSuitArgs {
        LocalVarEntry header;
        FlagBits8 matched;
        u8 pad_15[3];
        REF suit;
    };
    typedef char check_frisk_f208_layout[(sizeof(void *) != 4 || (sizeof(struct FriskGuardSuitVars) == 0x308 && sizeof(struct SuitMatchFrame) == 0x1C && sizeof(struct CheckSuitArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Friskguard_Variables *vars = pSS->m_pScriptVariables;
    struct SuitMatchFrame *frame = (struct SuitMatchFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Friskguard_IsWearingListedSuit_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Friskguard_IsWearingListedSuit_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile struct CheckSuitArgs *)pFrame->m_pNextVariables)->suit = vars->suit0;
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Friskguard_IsWearingListedSuit_fc);
        return SC_CONTINUE;
    case 2: {
        struct CheckSuitArgs *args = (struct CheckSuitArgs *)pFrame->m_pNextVariables;
        frame->matchedFlags.b0 = args->matched.b0;
        if (frame->matchedFlags.b0) {
            frame->matchedIndex = 0;
            break;
        }
        args->suit = vars->suit1;
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Friskguard_IsWearingListedSuit_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct CheckSuitArgs *args = (struct CheckSuitArgs *)pFrame->m_pNextVariables;
        frame->matchedFlags.b1 = args->matched.b0;
        if (frame->matchedFlags.b1) {
            frame->matchedIndex = 1;
            break;
        }
        args->suit = vars->suit2;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Friskguard_IsWearingListedSuit_fc);
        return SC_CONTINUE;
    }
    case 4: {
        struct CheckSuitArgs *args = (struct CheckSuitArgs *)pFrame->m_pNextVariables;
        frame->matchedFlags.b2 = args->matched.b0;
        if (frame->matchedFlags.b2) {
            frame->matchedIndex = 2;
            break;
        }
        args->suit = vars->suit3;
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Friskguard_IsWearingListedSuit_fc);
        return SC_CONTINUE;
    }
    case 5: {
        struct CheckSuitArgs *args = (struct CheckSuitArgs *)pFrame->m_pNextVariables;
        frame->matchedFlags.b3 = args->matched.b0;
        if (frame->matchedFlags.b3) {
            frame->matchedIndex = 3;
            break;
        }
        args->suit = vars->suit4;
        __ob_rt_call(pSS, pFrame, 6, &M11_M11_Friskguard_IsWearingListedSuit_fc);
        return SC_CONTINUE;
    }
    case 6: {
        struct CheckSuitArgs *args = (struct CheckSuitArgs *)pFrame->m_pNextVariables;
        frame->matchedFlags.b4 = args->matched.b0;
        if (frame->matchedFlags.b4) {
            frame->matchedIndex = 4;
            break;
        }
        args->suit = vars->suit5;
        __ob_rt_call(pSS, pFrame, 7, &M11_M11_Friskguard_IsWearingListedSuit_fc);
        return SC_CONTINUE;
    }
    case 7: {
        struct CheckSuitArgs *args = (struct CheckSuitArgs *)pFrame->m_pNextVariables;
        frame->matchedFlags.b5 = args->matched.b0;
        if (frame->matchedFlags.b5) {
            frame->matchedIndex = 5;
            break;
        }
        args->suit = vars->suit6;
        __ob_rt_call(pSS, pFrame, 8, &M11_M11_Friskguard_IsWearingListedSuit_fc);
        return SC_CONTINUE;
    }
    case 8:
        frame->matchedFlags.b6 = ((const struct CheckSuitArgs *)pFrame->m_pNextVariables)->matched.b0;
        if (frame->matchedFlags.b6) {
            frame->matchedIndex = 6;
            break;
        }
        frame->matchedIndex = 7;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 roll;
    f32 now;
    M11_M11_Friskguard_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        now = ScriptImports.Engine__Gettime();
        roll = ScriptImports.Engine__Random();
        pScriptVariables->idleState = &M11_M11_Friskguard_WalkToFriskPostState;
        pScriptVariables->nextActionTime = (f32)(now + (roll * 90.0f) + 30.0f);
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &pScriptVariables->vector, &pScriptVariables->vector2);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Friskguard_Imports(ScriptState *pSS) {
    M11_M11_Friskguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M11_M11_Baseguard_Imports(pSS);
    SF.Input(&pScriptVariables->guardStation, sizeof(pScriptVariables->guardStation));
    SF.Input(&pScriptVariables->suit0, sizeof(pScriptVariables->suit0));
    SF.Input(&pScriptVariables->suit1, sizeof(pScriptVariables->suit1));
    SF.Input(&pScriptVariables->suit2, sizeof(pScriptVariables->suit2));
    SF.Input(&pScriptVariables->suit3, sizeof(pScriptVariables->suit3));
    SF.Input(&pScriptVariables->suit4, sizeof(pScriptVariables->suit4));
    SF.Input(&pScriptVariables->suit5, sizeof(pScriptVariables->suit5));
    SF.Input(&pScriptVariables->suit6, sizeof(pScriptVariables->suit6));
}

f32 M11_M11_Friskguard_WalkToFriskPostState_enter(ScriptState *pSS) {
    Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Friskguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_HolsterWeapon_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_HolsterWeapon_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Friskguard_WalkToFriskPostState;
        if (pScriptVariables->weaponType != 0 && (pScriptVariables->actorFlags & 0x10000000)) {
            next = (Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
            *(u8 *)&next->frameFlags = *(u8 *)&next->frameFlags & 0xFE;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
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
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Friskguard_WalkToFriskPostState_run_Children;

f32 M11_M11_Friskguard_WalkToFriskPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Friskguard_WalkToFriskPostState_run_Frame *frame;
    volatile M11_M11_Friskguard_WalkToFriskPostState_run_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Friskguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Friskguard_WalkToFriskPostState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Friskguard_WalkToFriskPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Friskguard_WalkToFriskPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Friskguard_WalkToFriskPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination = pScriptVariables->vector;
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        vframe->secondCallResult = ((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        {
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->direction = pScriptVariables->vector2;
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 3:
        frame->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Friskguard_GuardFriskPostState;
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

f32 M11_M11_Friskguard_GuardFriskPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Friskguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)pScriptVariables->guardStation < 2U) {
            ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 2800.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, 2800.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_GuardFriskPostState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Friskguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)pScriptVariables->guardStation < 2U) {
            ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M11_M11_Friskguard_PlayGarageElevatorOneLiner_Frame M11_M11_Friskguard_PlayGarageElevatorOneLiner;
} M11_M11_Friskguard_GuardFriskPostState_run_Children;

f32 M11_M11_Friskguard_GuardFriskPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 now;
    M11_M11_Friskguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Friskguard_GuardFriskPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Friskguard_GuardFriskPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        if ((u32)pScriptVariables->guardStation < 2U && pScriptVariables->nextActionTime < ScriptImports.Engine__Gettime()) {
            if (M11_M11_Friskguard_savedStatic0 < ScriptImports.Engine__Gettime()) {
                __ob_rt_call(pSS, pFrame, 3, &M11_M11_Friskguard_PlayGarageElevatorOneLiner_fc);
                return SC_CONTINUE;
            }
        }
    default:
loop_continue:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        M11_M11_Friskguard_savedStatic0 = ScriptImports.Engine__Gettime() + 8.0f;
        now = ScriptImports.Engine__Gettime();
        pScriptVariables->nextActionTime = (f32)(now + (ScriptImports.Engine__Random() * 90.0f) + 30.0f);
        goto loop_continue;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Friskguard_PlaySuitcaseSearchOneLiner(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } OneLinerFrame;
    typedef char check_one_liner_frame[(sizeof(void *) != 4 || sizeof(OneLinerFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    OneLinerFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (OneLinerFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 2.0f;
            if (frame->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/FriskSearchSuitcase/M11_FSS_00PG");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/FriskSearchSuitcase/M11_FSS_01PG");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_PlayGarageElevatorOneLiner(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } OneLinerFrame;
    typedef char check_one_liner_frame[(sizeof(void *) != 4 || sizeof(OneLinerFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    OneLinerFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (OneLinerFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 3.0f;
            if (frame->roll < 2.0f) {
                if (frame->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GarageElevatorGuards/M11_GEG_01PG");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GarageElevatorGuards/M11_GEG_02PG");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GarageElevatorGuards/M11_GEG_03PG");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_PlayHitmanAsGuardLine(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            break;
        }
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsGuard/M11_HAG_01PG");
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_PlayHitmanAsGuardRemark(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } OneLinerFrame;
    typedef char check_one_liner_frame[(sizeof(void *) != 4 || sizeof(OneLinerFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    OneLinerFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (OneLinerFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 4.0f;
            if (frame->roll < 2.0f) {
                if (frame->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsGuard/M11_HAG_02PG");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsGuard/M11_HAG_03PG");
                }
            } else {
                if (frame->roll < 3.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsGuard/M11_HAG_04PG");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsGuard/M11_HAG_05PG");
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_PlayHitmanAsGuestRemark(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } OneLinerFrame;
    typedef char check_one_liner_frame[(sizeof(void *) != 4 || sizeof(OneLinerFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    OneLinerFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (OneLinerFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 3.0f;
            if (frame->roll < 2.0f) {
                if (frame->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsGuestMale/M11_HAGM_01PG");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsGuestMale/M11_HAGM_02PG");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsGuestMale/M11_HAGM_03PG");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_PlayHitmanAsWorkerRemark(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } OneLinerFrame;
    typedef char check_one_liner_frame[(sizeof(void *) != 4 || sizeof(OneLinerFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    OneLinerFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (OneLinerFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 3.0f;
            if (frame->roll < 2.0f) {
                if (frame->roll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsWorker/M11_HAW_01PG");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsWorker/M11_HAW_02PG");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmAsWorker/M11_HAW_03PG");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_PlayHitmanBackstageLine(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            break;
        }
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmBackStage/M11_HBS_01PG");
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguard_PlayHitmanBackstageRemark(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } OneLinerFrame;
    typedef char check_one_liner_frame[(sizeof(void *) != 4 || sizeof(OneLinerFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    OneLinerFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (OneLinerFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->roll = ScriptImports.Engine__Random() * 2.0f;
            if (frame->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmBackStage/M11_HBS_02PG");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HmBackStage/M11_HBS_03PG");
            }
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Guard_SpeakTrespassWarning_Frame Alllevels_Guard_SpeakTrespassWarning;
    M11_M11_Friskguard_FindMatchingSuit_Frame M11_M11_Friskguard_FindMatchingSuit;
    LocalVarEntry header;
    M11_M11_Friskguard_PlayHitmanAsGuardRemark_Frame M11_M11_Friskguard_PlayHitmanAsGuardRemark;
    M11_M11_Friskguard_PlayHitmanAsGuestRemark_Frame M11_M11_Friskguard_PlayHitmanAsGuestRemark;
    M11_M11_Friskguard_PlayHitmanAsWorkerRemark_Frame M11_M11_Friskguard_PlayHitmanAsWorkerRemark;
    M11_M11_Friskguard_PlayHitmanBackstageRemark_Frame M11_M11_Friskguard_PlayHitmanBackstageRemark;
    M11_M11_Friskguard_PlaySuitcaseSearchOneLiner_Frame M11_M11_Friskguard_PlaySuitcaseSearchOneLiner;
} M11_M11_Friskguard_SpeakTrespassWarning_Children;

f32 M11_M11_Friskguard_SpeakTrespassWarning(ScriptState *pSS) {
    struct FriskGuardVars {
        u8 pad_000[0x2E8];
        s32 guardStation;
    };
    struct FriskReactionFrame {
        LocalVarEntry header;
        volatile s32 inputArg;
        volatile f32 randomRoll;
        volatile s32 suitResult;
        volatile s32 suitType;
    };
    struct FriskCallArgs {
        LocalVarEntry header;
        s32 value;
    };
    typedef char check_frisk_f193_layout[(sizeof(void *) != 4 || (sizeof(struct FriskGuardVars) == 0x2EC && sizeof(struct FriskReactionFrame) == 0x24 && sizeof(struct FriskCallArgs) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Friskguard_Variables *vars = pSS->m_pScriptVariables;
    struct FriskReactionFrame *frame = (struct FriskReactionFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Friskguard_SpeakTrespassWarning_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Friskguard_SpeakTrespassWarning_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Friskguard_FindMatchingSuit_fc);
        return SC_CONTINUE;
    case 2: {
        struct FriskCallArgs *child = (struct FriskCallArgs *)pFrame->m_pNextVariables;
        s32 station = vars->guardStation;
        frame->suitResult = child->value;
        frame->suitType = frame->suitResult;
        if (station != 1) {
            if (station != 0) {
                if (station != 2) {
                    if (station != 3) {
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    default:
                        SF.Free(pFrame->m_pNextVariables);
                        pFrame->m_pNextVariables = NULL;
                        return __ob_rt_return(pSS);
                    } else {
                        if (frame->suitType == 4) {
                            __ob_rt_call(pSS, pFrame, 11, &M11_M11_Friskguard_PlayHitmanBackstageLine_fc);
                            return SC_CONTINUE;
                        }
                        frame->randomRoll = ScriptImports.Engine__Random() * 3.0f;
                        if (frame->randomRoll < 1.0f) {
                            __ob_rt_call(pSS, pFrame, 12, &M11_M11_Friskguard_PlayHitmanBackstageLine_fc);
                            return SC_CONTINUE;
                        }
                        __ob_rt_call(pSS, pFrame, 13, &M11_M11_Friskguard_PlayHitmanBackstageRemark_fc);
                        return SC_CONTINUE;
                    }
                } else {
                    __ob_rt_call(pSS, pFrame, 10, &M11_M11_Friskguard_PlaySuitcaseSearchOneLiner_fc);
                    return SC_CONTINUE;
                }
            } else {
                if (frame->suitType == 1) {
                    __ob_rt_call(pSS, pFrame, 3, &M11_M11_Friskguard_PlayHitmanAsGuardLine_fc);
                    return SC_CONTINUE;
                }
                if (frame->suitType == 4) {
                    __ob_rt_call(pSS, pFrame, 4, &M11_M11_Friskguard_PlayHitmanAsGuestRemark_fc);
                    return SC_CONTINUE;
                }
                child->value = frame->inputArg;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Guard_SpeakTrespassWarning_fc);
                return SC_CONTINUE;
            }
        } else {
            if (frame->suitType == 0) {
                __ob_rt_call(pSS, pFrame, 6, &M11_M11_Friskguard_PlayHitmanAsGuardRemark_fc);
                return SC_CONTINUE;
            }
            if (frame->suitType == 3) {
                __ob_rt_call(pSS, pFrame, 7, &M11_M11_Friskguard_PlayHitmanAsGuestRemark_fc);
                return SC_CONTINUE;
            }
            if (frame->suitType == 6) {
                __ob_rt_call(pSS, pFrame, 8, &M11_M11_Friskguard_PlayHitmanAsWorkerRemark_fc);
                return SC_CONTINUE;
            }
            child->value = frame->inputArg;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Guard_SpeakTrespassWarning_fc);
            return SC_CONTINUE;
        }
    }
    }
}

f32 M11_M11_Friskguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Friskguard_root_enter_fc);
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

void M11_M11_Friskguard_StaticImports(ScriptState *pSS) {
}

void M11_M11_Friskguard_Initialize(void) {
    M11_M11_Friskguard_savedStatic0 = 0.0f;
}

void M11_M11_Friskguard_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Friskguard_UnpackStaticResources(ScriptState *pSS) {
}
