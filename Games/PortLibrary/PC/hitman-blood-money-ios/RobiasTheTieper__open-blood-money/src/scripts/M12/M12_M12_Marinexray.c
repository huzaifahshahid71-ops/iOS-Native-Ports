#include "openblood/decompiled.h"
#include "M12_M12_Marinexray.h"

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_FollowTargetWithOffset_fc;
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
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskHitmanState;
extern const STATECONTROLLER Alllevels_Guard_WalkToBodyToBagState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_WarnActor_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Guard_OnFriskWeaponWaitFailed_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_EnterIdle_fc;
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
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_root_enter_fc;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayRandomTalkGesture_fc;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayTalkingAnimation_fc;
extern const STATECONTROLLER M12_M12_Marinebase_RespondToAlarmState;
extern const SCRIPTCREATOR __ob_script_M12_M12_Marinebase;
extern const STATECONTROLLER M12_M12_Marinebase_root;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M12_M12_Marinexray_IsFirstFlagSet_fc;
void M12_M12_Marinebase_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_01;
extern anim Alllevels_Human_savedAnim_FriskSearch_SearchOKShort;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M12_M12_Marinexray_NoticeHitmanWhenFarAway_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_ScreenVisitorState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_ScreenVisitorState_run_fc;
const STATECONTROLLER M12_M12_Marinexray_ScreenVisitorState;
const FUNCTIONCONTROLLER M12_M12_Marinexray_StoreHitmanPosition_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_WaitForVisitorState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_WaitForVisitorState_run_fc;
const STATECONTROLLER M12_M12_Marinexray_WaitForVisitorState;
const FUNCTIONCONTROLLER M12_M12_Marinexray_QueryCheckpointFirstFlag_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_GetDistanceToHitman_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_IsSuitNotAllowed_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_QueryCheckpointSecondFlag_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_MoveToWarnedActor_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_PlayFriskOkAnimation_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_StartFrisk_fc;
const FUNCTIONCONTROLLER M12_M12_Marinexray_root_run_fc;
const STATECONTROLLER M12_M12_Marinexray_root;
const FUNCTIONCONTROLLER M12_M12_Marinexray_IsSecondFlagSet_fc;
f32 M12_M12_Marinexray_NoticeHitmanWhenFarAway(ScriptState *pSS);
f32 M12_M12_Marinexray_root_enter(ScriptState *pSS);
f32 M12_M12_Marinexray_ScreenVisitorState_enter(ScriptState *pSS);
f32 M12_M12_Marinexray_ScreenVisitorState_run(ScriptState *pSS);
f32 M12_M12_Marinexray_StoreHitmanPosition(ScriptState *pSS);
f32 M12_M12_Marinexray_WaitForVisitorState_enter(ScriptState *pSS);
f32 M12_M12_Marinexray_WaitForVisitorState_run(ScriptState *pSS);
f32 M12_M12_Marinexray_QueryCheckpointFirstFlag(ScriptState *pSS);
f32 M12_M12_Marinexray_GetDistanceToHitman(ScriptState *pSS);
f32 M12_M12_Marinexray_IsSuitNotAllowed(ScriptState *pSS);
void M12_M12_Marinexray_Imports(ScriptState *pSS);
f32 M12_M12_Marinexray_QueryCheckpointSecondFlag(ScriptState *pSS);
void M12_M12_Marinexray_on_metaldetectoralarm(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Marinexray_MoveToWarnedActor(ScriptState *pSS);
f32 M12_M12_Marinexray_PlayFriskOkAnimation(ScriptState *pSS);
f32 M12_M12_Marinexray_StartFrisk(ScriptState *pSS);
void M12_M12_Marinexray_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Marinexray_root_run(ScriptState *pSS);
void M12_M12_Marinexray_StaticImports(ScriptState *pSS);
void M12_M12_Marinexray_Initialize(void);
void M12_M12_Marinexray_UnpackResources(ScriptState *pSS);
void M12_M12_Marinexray_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Marinexray_IsFirstFlagSet(ScriptState *pSS);
f32 M12_M12_Marinexray_IsSecondFlagSet(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Marinexray_functions[] = {
    &M12_M12_Marinebase_SetAlertLevel_fc,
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
    &M12_M12_Marinebase_PlayTalkingAnimation_fc,
    &M12_M12_Marinebase_PlayRandomTalkGesture_fc,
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
    &M12_M12_Marinexray_MoveToWarnedActor_fc,
    &M12_M12_Marinexray_StartFrisk_fc,
    &M12_M12_Marinexray_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
    &M12_M12_Marinexray_QueryCheckpointSecondFlag_fc,
    &M12_M12_Marinexray_StoreHitmanPosition_fc,
    &M12_M12_Marinexray_NoticeHitmanWhenFarAway_fc,
};
enum {
    VSlot_SpeakFriskStart = 187
};
static const STATECONTROLLER *const M12_M12_Marinexray_virtual_states[] = {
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
    &M12_M12_Marinebase_RespondToAlarmState,
    &M12_M12_Marinexray_ScreenVisitorState,
};
const FUNCTIONCONTROLLER M12_M12_Marinexray_NoticeHitmanWhenFarAway_fc = { M12_M12_Marinexray_NoticeHitmanWhenFarAway, sizeof(M12_M12_Marinexray_NoticeHitmanWhenFarAway_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_NoticeHitmanWhenFarAway_Frame, dist), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_root_enter_fc = { M12_M12_Marinexray_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_ScreenVisitorState_enter_fc = { M12_M12_Marinexray_ScreenVisitorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_ScreenVisitorState_run_fc = { M12_M12_Marinexray_ScreenVisitorState_run, sizeof(M12_M12_Marinexray_ScreenVisitorState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_ScreenVisitorState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_StoreHitmanPosition_fc = { M12_M12_Marinexray_StoreHitmanPosition, sizeof(M12_M12_Marinexray_StoreHitmanPosition_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_StoreHitmanPosition_Frame, hitmanRef), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_WaitForVisitorState_enter_fc = { M12_M12_Marinexray_WaitForVisitorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_WaitForVisitorState_run_fc = { M12_M12_Marinexray_WaitForVisitorState_run, sizeof(M12_M12_Marinexray_WaitForVisitorState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_WaitForVisitorState_run_Frame, followResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_QueryCheckpointFirstFlag_fc = { M12_M12_Marinexray_QueryCheckpointFirstFlag, sizeof(M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame, queryFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_GetDistanceToHitman_fc = { M12_M12_Marinexray_GetDistanceToHitman, sizeof(M12_M12_Marinexray_GetDistanceToHitman_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_GetDistanceToHitman_Frame, dist2), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_IsSuitNotAllowed_fc = { M12_M12_Marinexray_IsSuitNotAllowed, sizeof(M12_M12_Marinexray_IsSuitNotAllowed_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_IsSuitNotAllowed_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_QueryCheckpointSecondFlag_fc = { M12_M12_Marinexray_QueryCheckpointSecondFlag, sizeof(M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame, queryFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_MoveToWarnedActor_fc = { M12_M12_Marinexray_MoveToWarnedActor, sizeof(M12_M12_Marinexray_MoveToWarnedActor_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_MoveToWarnedActor_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_PlayFriskOkAnimation_fc = { M12_M12_Marinexray_PlayFriskOkAnimation, sizeof(M12_M12_Marinexray_PlayFriskOkAnimation_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_PlayFriskOkAnimation_Frame, friskBox), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_StartFrisk_fc = { M12_M12_Marinexray_StartFrisk, sizeof(M12_M12_Marinexray_StartFrisk_Frame), SC_LOCALS_SIZE(M12_M12_Marinexray_StartFrisk_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_root_run_fc = { M12_M12_Marinexray_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinexray_IsSecondFlagSet_fc = { M12_M12_Marinexray_IsSecondFlagSet, sizeof(M12_M12_Marinexray_IsSecondFlagSet_Frame), 0, 0 };
const STATECONTROLLER M12_M12_Marinexray_root = { &M12_M12_Marinexray_root_run_fc, &M12_M12_Marinexray_root_enter_fc, 0, 0, M12_M12_Marinexray_functions, 1, 8, &M12_M12_Marinebase_root, 0 };
const STATECONTROLLER M12_M12_Marinexray_ScreenVisitorState = { &M12_M12_Marinexray_ScreenVisitorState_run_fc, &M12_M12_Marinexray_ScreenVisitorState_enter_fc, 0, 0, M12_M12_Marinexray_functions, 2, 8, &M12_M12_Marinexray_root, 0 };
const STATECONTROLLER M12_M12_Marinexray_WaitForVisitorState = { &M12_M12_Marinexray_WaitForVisitorState_run_fc, &M12_M12_Marinexray_WaitForVisitorState_enter_fc, 0, 0, M12_M12_Marinexray_functions, 2, 8, &M12_M12_Marinexray_root, 0 };
static const SCRIPTIMPORT M12_M12_Marinexray_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Marinexray_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Marinexray = {
    "M12_M12_Marinexray",
    sizeof(M12_M12_Marinexray_Variables),
    sizeof(M12_M12_Marinexray_StateVariables),
    &M12_M12_Marinexray_root,
    &__ob_script_M12_M12_Marinebase,
    M12_M12_Marinexray_virtual_states,
    M12_M12_Marinexray_ProcessMessage,
    M12_M12_Marinexray_Initialize,
    M12_M12_Marinexray_statics,
    M12_M12_Marinexray_Imports,
    M12_M12_Marinexray_StaticImports,
    M12_M12_Marinexray_UnpackResources,
    M12_M12_Marinexray_UnpackStaticResources,
    M12_M12_Marinexray_properties
};

typedef union {
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    M12_M12_Marinexray_GetDistanceToHitman_Frame M12_M12_Marinexray_GetDistanceToHitman;
} M12_M12_Marinexray_NoticeHitmanWhenFarAway_Children;

f32 M12_M12_Marinexray_NoticeHitmanWhenFarAway(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M12_M12_Marinexray_NoticeHitmanWhenFarAway_Frame *current = (volatile M12_M12_Marinexray_NoticeHitmanWhenFarAway_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M12_M12_Marinexray_NoticeHitmanWhenFarAway_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinexray_NoticeHitmanWhenFarAway_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinexray_GetDistanceToHitman_fc);
        return SC_CONTINUE;
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        current->dist = ((M12_M12_Marinexray_GetDistanceToHitman_Frame *)child)->dist;
        if (300.0f < current->dist) {
            ((Alllevels_Human_MakeActorVisible_Frame *)child)->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_MakeActorVisible_fc);
            return SC_CONTINUE;
        }
        break;
    }
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinexray_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Marinexray_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinebase_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->atXray = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinexray_ScreenVisitorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_Variables *pScriptVariables;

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
    Alllevels_Guard_SetupFriskOperation_Frame Alllevels_Guard_SetupFriskOperation;
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    M12_M12_Marinexray_IsSuitNotAllowed_Frame M12_M12_Marinexray_IsSuitNotAllowed;
    M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame M12_M12_Marinexray_QueryCheckpointFirstFlag;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinexray_ScreenVisitorState_run_Children;

f32 M12_M12_Marinexray_ScreenVisitorState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_ScreenVisitorState_run_Frame *frame;
    volatile M12_M12_Marinexray_ScreenVisitorState_run_Frame *vframe;
    M12_M12_Marinexray_IsSuitNotAllowed_Frame *next;
    LocalVarEntry *child;
    M12_M12_Marinexray_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinexray_ScreenVisitorState_run_Frame *)pFrame;
    vframe = (volatile M12_M12_Marinexray_ScreenVisitorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinexray_ScreenVisitorState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinexray_ScreenVisitorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinexray_QueryCheckpointFirstFlag_fc);
        return SC_CONTINUE;
    case 2:
        frame->frameFlags = (frame->frameFlags & ~1) | (((volatile M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame *)pFrame->m_pNextVariables)->callResult & 1);
        if (vframe->frameFlags & 1) {
            __ob_rt_call(pSS, pFrame, 3, &M12_M12_Marinexray_IsSuitNotAllowed_fc);
            return SC_CONTINUE;
        }
    case 5:
change_state:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Marinexray_WaitForVisitorState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        next = (M12_M12_Marinexray_IsSuitNotAllowed_Frame *)pFrame->m_pNextVariables;
        frame->frameFlags = (frame->frameFlags & ~2) | ((next->notAllowed & 1) << 1);
        if (vframe->frameFlags & 2) {
            {
                Alllevels_Guard_SetupFriskOperation_Frame *args = (Alllevels_Guard_SetupFriskOperation_Frame *)next;
                args->actor = (s32)(Alllevels_Perceptionconverter_savedHitman);
                args->op = 0;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Guard_SetupFriskOperation_fc);
            return SC_CONTINUE;
        } else {
            goto change_state;
        }
    case 4:
        if (!(pScriptVariables->xrayFlags & 1)) {
            ((Alllevels_Human_MakeActorVisible_Frame *)pFrame->m_pNextVariables)->actor = (s32)(Alllevels_Perceptionconverter_savedHitman);
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_MakeActorVisible_fc);
            return SC_CONTINUE;
        } else {
            goto change_state;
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

f32 M12_M12_Marinexray_StoreHitmanPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_StoreHitmanPosition_Frame *frame;
    const volatile M12_M12_Marinexray_StoreHitmanPosition_Frame *vframe;
    v3 *position;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinexray_StoreHitmanPosition_Frame *)pFrame;
    vframe = (const volatile M12_M12_Marinexray_StoreHitmanPosition_Frame *)pFrame;
    position = &((M12_M12_Marinexray_Variables *)pSS->m_pScriptVariables)->storedHitmanPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->hitmanRef = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Math__Vreset(position);
        ScriptImports.Zgeom__Getposdir(vframe->hitmanRef, position, &frame->hitmanDirection);
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinexray_WaitForVisitorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_Variables *pScriptVariables;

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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinexray_WaitForVisitorState_run_Children;

f32 M12_M12_Marinexray_WaitForVisitorState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M12_M12_Marinexray_WaitForVisitorState_run_Children) };
    LocalVarEntry *pFrame;
    volatile M12_M12_Marinexray_WaitForVisitorState_run_Frame *vframe;
    const M12_M12_Marinexray_Variables *variables;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *follow;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Marinexray_WaitForVisitorState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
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
        if (!variables->atXray) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Marinexray_ScreenVisitorState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        if (20.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, variables->escortTarget)) {
            follow = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            follow->target = variables->escortTarget;
            follow->followUp = NULL;
            follow->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 3:
            vframe->followResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        }
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M12_M12_Marinexray_QueryCheckpointFirstFlag(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame *frame;
    const volatile M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Marinexray_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame *)pFrame;
    vframe = (const volatile M12_M12_Marinexray_QueryCheckpointFirstFlag_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinexray_IsFirstFlagSet_Frame));
        pFrame->m_pNextVariables = child;
        if (child != NULL) {
            pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinexray_IsFirstFlagSet_Frame);
            pFrame->m_lExitFunctionIndex = SC_EXIT;
        case 1:
            frame->checkpointScript = SF.FindScriptStateByRef(pScriptVariables->checkpointRef, "m12.m12_securitycheckpoint");
            return __ob_rt_alien_call(pSS, vframe->checkpointScript, pFrame, 2U, &M12_M12_Marinexray_IsFirstFlagSet_fc);
        }
        pFrame->m_lFunctionIndex = 0;
        return 0.0f;
    case 2:
        frame->queryFlags = (frame->queryFlags & ~1) | (((volatile M12_M12_Marinexray_IsFirstFlagSet_Frame *)pFrame->m_pNextVariables)->result & 1);
        frame->callResult = vframe->queryFlags & 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinexray_GetDistanceToHitman(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M12_M12_Marinexray_GetDistanceToHitman_Frame *vframe;
    typedef struct {
        LocalVarEntry header;
        f32 result, distance;
        v3 position;
    } DistanceFrame;
    typedef struct {
        u8 unknown[SC_MEMBER_OFFSET(M12_M12_Marinexray_Variables, storedHitmanPosition)];
        v3 position;
    } MarineVariables;
    typedef s32 CoordinateWord __attribute__((may_alias));
    DistanceFrame *distanceFrame;
    MarineVariables *marine;
    LocalVarEntry *child;
    M12_M12_Marinexray_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Marinexray_GetDistanceToHitman_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    distanceFrame = (DistanceFrame *)pFrame;
    marine = (MarineVariables *)pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinexray_StoreHitmanPosition_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinexray_StoreHitmanPosition_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->hitmanX = *(CoordinateWord *)&marine->position.x;
        vframe->hitmanY = *(CoordinateWord *)&marine->position.y;
        vframe->hitmanZ = *(CoordinateWord *)&marine->position.z;
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinexray_StoreHitmanPosition_fc);
        return SC_CONTINUE;
    case 2:
        vframe->dist2 = ScriptImports.Math__Vdist(&distanceFrame->position, &marine->position);
        *(volatile CoordinateWord *)&marine->position.x = *(const volatile CoordinateWord *)&distanceFrame->position.x;
        *(volatile CoordinateWord *)&marine->position.y = *(const volatile CoordinateWord *)&distanceFrame->position.y;
        *(volatile CoordinateWord *)&marine->position.z = *(const volatile CoordinateWord *)&distanceFrame->position.z;
        vframe->dist = vframe->dist2;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinexray_IsSuitNotAllowed(ScriptState *pSS) {
    struct SuitListVars {
        u8 pad_000[0x330];
        REF allowedSuitsList;
    };
    struct SuitCheckFrame {
        LocalVarEntry header;
        s8 notAllowed;
        u8 index;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct SuitListVars) == 0x334 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Marinexray_Variables *vars = pSS->m_pScriptVariables;
    M12_M12_Marinexray_IsSuitNotAllowed_Frame *frame = (M12_M12_Marinexray_IsSuitNotAllowed_Frame *)pFrame;
    volatile M12_M12_Marinexray_IsSuitNotAllowed_Frame *vframe = (volatile M12_M12_Marinexray_IsSuitNotAllowed_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        vframe->index = 0;
loop_top:
        if ((s8)vframe->index < ScriptImports.Zlist__Getcount(vars->allowedSuitsList)) {
            if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() ==
                ScriptImports.Zlist__Getref(vars->allowedSuitsList, (s8)vframe->index)) {
                vframe->notAllowed = 0;
                pSS->m_Flags &= ~SC_KEEP_RUNNING;
                break;
            }
            vframe->index = vframe->index + 1;
            goto loop_top;
        }
        frame->notAllowed = 1;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Marinexray_Imports(ScriptState *pSS) {
    M12_M12_Marinexray_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M12_M12_Marinebase_Imports(pSS);
    SF.Input(&pScriptVariables->checkpointRef, sizeof(pScriptVariables->checkpointRef));
    SF.Input(&pScriptVariables->escortTarget, sizeof(pScriptVariables->escortTarget));
    SF.Input(&pScriptVariables->allowedSuitsList, sizeof(pScriptVariables->allowedSuitsList));
}

f32 M12_M12_Marinexray_QueryCheckpointSecondFlag(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame *frame;
    const volatile M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Marinexray_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame *)pFrame;
    vframe = (const volatile M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinexray_IsSecondFlagSet_Frame));
        pFrame->m_pNextVariables = child;
        if (child != NULL) {
            pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinexray_IsSecondFlagSet_Frame);
            pFrame->m_lExitFunctionIndex = SC_EXIT;
        case 1:
            frame->checkpointScript = SF.FindScriptStateByRef(pScriptVariables->checkpointRef, "m12.m12_securitycheckpoint");
            return __ob_rt_alien_call(pSS, vframe->checkpointScript, pFrame, 2U, &M12_M12_Marinexray_IsSecondFlagSet_fc);
        }
        pFrame->m_lFunctionIndex = 0;
        return 0.0f;
    case 2:
        frame->queryFlags = (frame->queryFlags & ~1) | (((volatile M12_M12_Marinexray_IsSecondFlagSet_Frame *)pFrame->m_pNextVariables)->result & 1);
        *(s8 *)&frame->callResult = vframe->queryFlags & 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Marinexray_on_metaldetectoralarm(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 suitNotAllowed;
    } SuitCheckFrame;
    typedef union {
        LocalVarEntry header;
        SuitCheckFrame suitCheck;
        ScriptStateTransitionFrame transition;
    } AlarmFrame;
    typedef char check_alarm_frame[(sizeof(void *) != 4 || sizeof(AlarmFrame) == 0x24) ? 1 : -1];
    AlarmFrame *frame = SF.Alloc(sizeof(AlarmFrame));
    volatile u8 suitNotAllowed;

    if (frame == NULL)
        ZDebugBreak();
    __ob_rt_call(pSS, &frame->header, 5, &M12_M12_Marinexray_IsSuitNotAllowed_fc);
    suitNotAllowed = frame->suitCheck.suitNotAllowed;
    if (suitNotAllowed && !ScriptImports.Fightcontroller__Iscombathappening()) {
        frame->transition.target = &M12_M12_Marinexray_ScreenVisitorState;
        __ob_rt_call_state(pSS, &frame->header, 6, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

typedef union {
    Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame Alllevels_Guard_FollowTargetWithOffset;
    Alllevels_Guard_WarnActor_Frame Alllevels_Guard_WarnActor;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_M12_Marinexray_NoticeHitmanWhenFarAway_Frame M12_M12_Marinexray_NoticeHitmanWhenFarAway;
} M12_M12_Marinexray_MoveToWarnedActor_Children;

f32 M12_M12_Marinexray_MoveToWarnedActor(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_MoveToWarnedActor_Frame *frame;
    volatile M12_M12_Marinexray_MoveToWarnedActor_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Marinexray_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinexray_MoveToWarnedActor_Frame *)pFrame;
    vframe = (volatile M12_M12_Marinexray_MoveToWarnedActor_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinexray_MoveToWarnedActor_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinexray_MoveToWarnedActor_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinexray_NoticeHitmanWhenFarAway_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables)->targetArg = (s32)(Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables)->x = 0.0f;
        ((volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables)->y = 0.0f;
        ((volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables)->z = -100.0f;
        ((volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables)->runDistance = 300.0f;
        ((volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables)->tickCallback = &Alllevels_Guard_WarnActor_fc;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Guard_FollowTargetWithOffset_fc);
        return SC_CONTINUE;
    case 3:
        frame->moveResult = ((volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables)->returnStatus;
        __ob_rt_call(pSS, pFrame, 4, &M12_M12_Marinexray_NoticeHitmanWhenFarAway_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->warnedActor;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        vframe->turnResult = (frame->turnResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        __ob_rt_call(pSS, pFrame, 6, &M12_M12_Marinexray_NoticeHitmanWhenFarAway_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
} M12_M12_Marinexray_PlayFriskOkAnimation_Children;

f32 M12_M12_Marinexray_PlayFriskOkAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        anim clip;
    } AnimationArguments;
    enum {
        BeforeFriskOk = 188,
        MinimumFrameSize = sizeof(M12_M12_Marinexray_PlayFriskOkAnimation_Children),
        MirrorClip = 0x8000,
        PlayOnce = 1
    };
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_PlayFriskOkAnimation_Frame *frame;
    const volatile M12_M12_Marinexray_PlayFriskOkAnimation_Frame *vframe;
    LocalVarEntry *allocated;
    M12_M12_Marinexray_Variables *variables;
    u16 frameSize = MinimumFrameSize;
    u16 requiredSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinexray_PlayFriskOkAnimation_Frame *)pFrame;
    vframe = (const volatile M12_M12_Marinexray_PlayFriskOkAnimation_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, BeforeFriskOk)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->idleState = &M12_M12_Marinexray_WaitForVisitorState;
        variables->atXray = 1;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, BeforeFriskOk));
        return SC_CONTINUE;
    case 2:
        frame->friskBox = ScriptImports.Silevelcontrol__Getguardsfriskbox(pSS->m_rThis);
        if (ScriptImports.Friskbox__Playfriskokanimmirrored(vframe->friskBox,
                pSS->m_rThis) != 0) {
            volatile ScriptAnimationSegmentFrame *animation = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)animation;
                vargs->clip = Alllevels_Human_savedAnim_FriskSearch_SearchOKShort;
                vargs->playbackMode = MirrorClip;
                vargs->from = 0.0f;
                vargs->to = -1.0f;
                vargs->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        {
            volatile AnimationArguments *animation = (volatile AnimationArguments *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)animation;
                vargs->clip = Alllevels_Human_savedAnim_FriskSearch_SearchOKShort;
                vargs->playbackMode = PlayOnce;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 3:
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame Alllevels_Guard_FollowTargetWithOffset;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    M12_M12_Marinexray_GetDistanceToHitman_Frame M12_M12_Marinexray_GetDistanceToHitman;
    M12_M12_Marinexray_NoticeHitmanWhenFarAway_Frame M12_M12_Marinexray_NoticeHitmanWhenFarAway;
    M12_M12_Marinexray_QueryCheckpointSecondFlag_Frame M12_M12_Marinexray_QueryCheckpointSecondFlag;
    M12_M12_Marinexray_StoreHitmanPosition_Frame M12_M12_Marinexray_StoreHitmanPosition;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinexray_StartFrisk_Children;

f32 M12_M12_Marinexray_StartFrisk(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct MarineXrayVars {
        ScriptFlagWord baseFlags;
    };
    struct InspectFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 followResult;
        f32 distToHitman;
    };
    struct RelFollowArgs {
        LocalVarEntry header;
        s32 result;
        f32 maxDist;
        f32 relX;
        f32 relY;
        f32 relZ;
        REF target;
        const FUNCTIONCONTROLLER *onTick;
    };
    struct PipCamArgs {
        LocalVarEntry header;
        s32 show;
        f32 duration;
        REF target;
        REF sender;
        s32 camType;
    };
    struct DistOutArgs {
        LocalVarEntry header;
        f32 dist;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct BoolOutArgs {
        LocalVarEntry header;
        u8 result;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };

    u16 frameSize = sizeof(M12_M12_Marinexray_StartFrisk_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct MarineXrayVars *vars = (struct MarineXrayVars *)pSS->m_pScriptVariables;
    struct InspectFrame *frame = (struct InspectFrame *)pFrame;
    volatile struct InspectFrame *vframe = (volatile struct InspectFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SpeakFriskStart)->m_lInputSize;
        LocalVarEntry *nextVars;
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
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinexray_StoreHitmanPosition_fc);
        return SC_CONTINUE;
    case 2:
        if (400.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            volatile struct RelFollowArgs *rel = (volatile struct RelFollowArgs *)pFrame->m_pNextVariables;
            rel->target = Alllevels_Perceptionconverter_savedHitman;
            rel->relX = 0.0f;
            rel->relY = 0.0f;
            rel->relZ = -100.0f;
            rel->maxDist = 300.0f;
            rel->onTick = &M12_M12_Marinexray_NoticeHitmanWhenFarAway_fc;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Guard_FollowTargetWithOffset_fc);
            return SC_CONTINUE;
        case 3:
            vframe->followResult = ((volatile struct RelFollowArgs *)pFrame->m_pNextVariables)->result;
        }
        if (!vars->baseFlags.bits.b15) {
            volatile struct PipCamArgs *pip = (volatile struct PipCamArgs *)pFrame->m_pNextVariables;
            pip->sender = pSS->m_rThis;
            pip->camType = 4;
            pip->show = 1;
            pip->duration = 3.0f;
            pip->target = 0;
            __ob_rt_call_any(pSS, pFrame, 4, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_SpeakFriskStart));
        return SC_CONTINUE;
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M12_M12_Marinexray_GetDistanceToHitman_fc);
        return SC_CONTINUE;
    case 6: {
        struct DistOutArgs *out = (struct DistOutArgs *)pFrame->m_pNextVariables;
        frame->distToHitman = out->dist;
        if (vframe->distToHitman < 300.0f) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)out;
            animArgs->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M12_M12_Marinexray_NoticeHitmanWhenFarAway_fc);
        return SC_CONTINUE;
    case 8:
        __ob_rt_call(pSS, pFrame, 9, &M12_M12_Marinexray_QueryCheckpointSecondFlag_fc);
        return SC_CONTINUE;
    case 9: {
        struct BoolOutArgs *out = (struct BoolOutArgs *)pFrame->m_pNextVariables;
        ((FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&out->result)->b0;
        if (!((volatile FlagBits8 *)&frame->flags)->b0) {
            ((struct ChangeStateArgs *)out)->state = &M12_M12_Marinexray_WaitForVisitorState;
            __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 10:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Marinexray_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_metaldetectoralarm:
        M12_M12_Marinexray_on_metaldetectoralarm(pSS, msg, pData);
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

f32 M12_M12_Marinexray_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Marinexray_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Marinexray_WaitForVisitorState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Marinexray_StaticImports(ScriptState *pSS) {
}

void M12_M12_Marinexray_Initialize(void) {
}

void M12_M12_Marinexray_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Marinexray_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Marinexray_IsFirstFlagSet(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_IsFirstFlagSet_Frame *frame;
    M12_M12_Marinexray_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinexray_IsFirstFlagSet_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = pScriptVariables->flags & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinexray_IsSecondFlagSet(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinexray_IsSecondFlagSet_Frame *frame;
    M12_M12_Marinexray_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinexray_IsSecondFlagSet_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ((u32)pScriptVariables->flags >> 1) & 1;
    }
    return __ob_rt_return(pSS);
}
