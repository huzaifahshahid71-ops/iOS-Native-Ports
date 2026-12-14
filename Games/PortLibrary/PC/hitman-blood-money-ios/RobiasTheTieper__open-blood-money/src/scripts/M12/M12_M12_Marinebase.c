#include "openblood/decompiled.h"
#include "payloads.h"
#include "M12_M12_Marinebase.h"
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectRunning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER M12_M12_Guardbase_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M12_M12_Guardbase;
extern const STATECONTROLLER M12_M12_Guardbase_root;
void M12_M12_Guardbase_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_Cough;
extern anim Alllevels_Human_savedAnim_UpperBody_Grumble;
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
extern anim Alllevels_Human_savedAnim_UpperBody_LookWatch;
extern anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u32 M12_M12_Marinebase_savedArmingMarineCount;
extern u32 M12_M12_Marinebase_savedFirstLadySeeker;

extern u8 M12_M12_Marinebase_savedStatic0;

const FUNCTIONCONTROLLER M12_M12_Marinebase_SetScriptPriority_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_ClearPriorityOverride_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_FindFirstLadyState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_FindFirstLadyState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_EscortFirstLadyState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_EscortFirstLadyState_run_fc;
const STATECONTROLLER M12_M12_Marinebase_EscortFirstLadyState;
const FUNCTIONCONTROLLER M12_M12_Marinebase_FindFirstLadyState_run_fc;
const STATECONTROLLER M12_M12_Marinebase_FindFirstLadyState;
const FUNCTIONCONTROLLER M12_M12_Marinebase_GuardMainHallState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_GuardMainHallState_run_fc;
const STATECONTROLLER M12_M12_Marinebase_GuardMainHallState;
const FUNCTIONCONTROLLER M12_M12_Marinebase_GoToMainHallState_run_fc;
const STATECONTROLLER M12_M12_Marinebase_GoToMainHallState;
const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayRandomTalkGesture_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayTalkingAnimation_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_root_run_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_RespondToAlarmState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_RespondToAlarmState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Marinebase_RespondToAlarmState_run_fc;
const STATECONTROLLER M12_M12_Marinebase_RespondToAlarmState;
const STATECONTROLLER M12_M12_Marinebase_root;
const FUNCTIONCONTROLLER M12_M12_Marinebase_SetAlertLevel_fc;
f32 M12_M12_Marinebase_SetScriptPriority(ScriptState *pSS);
f32 M12_M12_Marinebase_ClearPriorityOverride(ScriptState *pSS);
f32 M12_M12_Marinebase_root_enter(ScriptState *pSS);
f32 M12_M12_Marinebase_FindFirstLadyState_enter(ScriptState *pSS);
f32 M12_M12_Marinebase_FindFirstLadyState_destroy(ScriptState *pSS);
f32 M12_M12_Marinebase_EscortFirstLadyState_destroy(ScriptState *pSS);
f32 M12_M12_Marinebase_EscortFirstLadyState_run(ScriptState *pSS);
void M12_M12_Marinebase_EscortFirstLadyState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinebase_EscortFirstLadyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Marinebase_FindFirstLadyState_run(ScriptState *pSS);
void M12_M12_Marinebase_Imports(ScriptState *pSS);
void M12_M12_Marinebase_on_m12_attackhitman(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinebase_on_m12_doneescorting(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinebase_on_m12_mainhall(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinebase_on_m12_montrealarm(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinebase_GuardMainHallState_on_m12_mainhallactivate(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Marinebase_GuardMainHallState_destroy(ScriptState *pSS);
f32 M12_M12_Marinebase_GuardMainHallState_run(ScriptState *pSS);
void M12_M12_Marinebase_GuardMainHallState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Marinebase_GoToMainHallState_run(ScriptState *pSS);
void M12_M12_Marinebase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Marinebase_PlayRandomTalkGesture(ScriptState *pSS);
f32 M12_M12_Marinebase_PlayTalkingAnimation(ScriptState *pSS);
f32 M12_M12_Marinebase_root_run(ScriptState *pSS);
f32 M12_M12_Marinebase_RespondToAlarmState_enter(ScriptState *pSS);
f32 M12_M12_Marinebase_RespondToAlarmState_destroy(ScriptState *pSS);
f32 M12_M12_Marinebase_RespondToAlarmState_run(ScriptState *pSS);
void M12_M12_Marinebase_StaticImports(ScriptState *pSS);
void M12_M12_Marinebase_Initialize(void);
f32 M12_M12_Marinebase_SetAlertLevel(ScriptState *pSS);
void M12_M12_Marinebase_UnpackResources(ScriptState *pSS);
void M12_M12_Marinebase_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Marinebase_functions[] = {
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
    &Alllevels_Guard_MoveToWarnedActor_fc,
    &Alllevels_Guard_StartFrisk_fc,
    &Alllevels_Guard_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
};
static const STATECONTROLLER *const M12_M12_Marinebase_virtual_states[] = {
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
};
enum {
    VState_AttackTargetState = 8
};
const FUNCTIONCONTROLLER M12_M12_Marinebase_SetScriptPriority_fc = { M12_M12_Marinebase_SetScriptPriority, sizeof(M12_M12_Marinebase_SetScriptPriority_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_ClearPriorityOverride_fc = { M12_M12_Marinebase_ClearPriorityOverride, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_root_enter_fc = { M12_M12_Marinebase_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_FindFirstLadyState_enter_fc = { M12_M12_Marinebase_FindFirstLadyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_FindFirstLadyState_destroy_fc = { M12_M12_Marinebase_FindFirstLadyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_EscortFirstLadyState_destroy_fc = { M12_M12_Marinebase_EscortFirstLadyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_EscortFirstLadyState_run_fc = { M12_M12_Marinebase_EscortFirstLadyState_run, sizeof(M12_M12_Marinebase_EscortFirstLadyState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinebase_EscortFirstLadyState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_FindFirstLadyState_run_fc = { M12_M12_Marinebase_FindFirstLadyState_run, sizeof(M12_M12_Marinebase_FindFirstLadyState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinebase_FindFirstLadyState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_GuardMainHallState_destroy_fc = { M12_M12_Marinebase_GuardMainHallState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_GuardMainHallState_run_fc = { M12_M12_Marinebase_GuardMainHallState_run, sizeof(M12_M12_Marinebase_GuardMainHallState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinebase_GuardMainHallState_run_Frame, waitStart), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_GoToMainHallState_run_fc = { M12_M12_Marinebase_GoToMainHallState_run, sizeof(M12_M12_Marinebase_GoToMainHallState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinebase_GoToMainHallState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayRandomTalkGesture_fc = { M12_M12_Marinebase_PlayRandomTalkGesture, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayTalkingAnimation_fc = { M12_M12_Marinebase_PlayTalkingAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_root_run_fc = { M12_M12_Marinebase_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_RespondToAlarmState_enter_fc = { M12_M12_Marinebase_RespondToAlarmState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_RespondToAlarmState_destroy_fc = { M12_M12_Marinebase_RespondToAlarmState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_RespondToAlarmState_run_fc = { M12_M12_Marinebase_RespondToAlarmState_run, sizeof(M12_M12_Marinebase_RespondToAlarmState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinebase_RespondToAlarmState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinebase_SetAlertLevel_fc = { M12_M12_Marinebase_SetAlertLevel, sizeof(M12_M12_Marinebase_SetAlertLevel_Frame), 0, 0 };
static unsigned short M12_M12_Marinebase_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, savedMainHallState), SC_MEMBER_END(M12_M12_Marinebase_Variables, stateBeforeArming), FIXUP_END };
const STATECONTROLLER M12_M12_Marinebase_root = { &M12_M12_Marinebase_root_run_fc, &M12_M12_Marinebase_root_enter_fc, 0, 0, M12_M12_Marinebase_functions, 1, 7, &M12_M12_Guardbase_root, M12_M12_Marinebase_root_strings };
const STATECONTROLLER M12_M12_Marinebase_EscortFirstLadyState = { &M12_M12_Marinebase_EscortFirstLadyState_run_fc, 0, &M12_M12_Marinebase_EscortFirstLadyState_destroy_fc, M12_M12_Marinebase_EscortFirstLadyState_messages, M12_M12_Marinebase_functions, 3, 7, &M12_M12_Marinebase_FindFirstLadyState, 0 };
const STATECONTROLLER M12_M12_Marinebase_FindFirstLadyState = { &M12_M12_Marinebase_FindFirstLadyState_run_fc, &M12_M12_Marinebase_FindFirstLadyState_enter_fc, &M12_M12_Marinebase_FindFirstLadyState_destroy_fc, M12_M12_Marinebase_EscortFirstLadyState_messages, M12_M12_Marinebase_functions, 2, 7, &M12_M12_Marinebase_root, 0 };
const STATECONTROLLER M12_M12_Marinebase_GuardMainHallState = { &M12_M12_Marinebase_GuardMainHallState_run_fc, 0, &M12_M12_Marinebase_GuardMainHallState_destroy_fc, M12_M12_Marinebase_GuardMainHallState_messages, M12_M12_Marinebase_functions, 3, 7, &M12_M12_Marinebase_GoToMainHallState, 0 };
const STATECONTROLLER M12_M12_Marinebase_GoToMainHallState = { &M12_M12_Marinebase_GoToMainHallState_run_fc, 0, 0, M12_M12_Marinebase_GuardMainHallState_messages, M12_M12_Marinebase_functions, 2, 7, &M12_M12_Marinebase_root, 0 };
const STATECONTROLLER M12_M12_Marinebase_RespondToAlarmState = { &M12_M12_Marinebase_RespondToAlarmState_run_fc, &M12_M12_Marinebase_RespondToAlarmState_enter_fc, &M12_M12_Marinebase_RespondToAlarmState_destroy_fc, 0, M12_M12_Marinebase_functions, 2, 7, &M12_M12_Marinebase_root, 0 };
static const SCRIPTIMPORT M12_M12_Marinebase_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u32 M12_M12_Marinebase_savedFirstLadySeeker;
extern u32 M12_M12_Marinebase_savedArmingMarineCount;
static const SAVEGAMESTATICS M12_M12_Marinebase_statics[] = { { SGST_RAW, sizeof(M12_M12_Marinebase_savedStatic0), &M12_M12_Marinebase_savedStatic0 }, { SGST_RAW, sizeof(M12_M12_Marinebase_savedFirstLadySeeker), &M12_M12_Marinebase_savedFirstLadySeeker }, { SGST_RAW, sizeof(M12_M12_Marinebase_savedArmingMarineCount), &M12_M12_Marinebase_savedArmingMarineCount }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Marinebase = {
    "M12_M12_Marinebase",
    sizeof(M12_M12_Marinebase_Variables),
    sizeof(M12_M12_Marinebase_StateVariables),
    &M12_M12_Marinebase_root,
    &__ob_script_M12_M12_Guardbase,
    M12_M12_Marinebase_virtual_states,
    M12_M12_Marinebase_ProcessMessage,
    M12_M12_Marinebase_Initialize,
    M12_M12_Marinebase_statics,
    M12_M12_Marinebase_Imports,
    M12_M12_Marinebase_StaticImports,
    M12_M12_Marinebase_UnpackResources,
    M12_M12_Marinebase_UnpackStaticResources,
    M12_M12_Marinebase_properties
};

f32 M12_M12_Marinebase_SetScriptPriority(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 priority;
    } PriorityFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PriorityFrame *frame = (PriorityFrame *)pFrame;
    M12_M12_Marinebase_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (frame->priority < 0) {
            pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
            break;
        }
        if (frame->priority >= 16) {
            pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
            break;
        }
        variables->hasPriorityOverride = 1;
        SF.SetPriority(pSS, frame->priority);
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinebase_ClearPriorityOverride(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinebase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->hasPriorityOverride = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinebase_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        eInterestlevel tension;
    } MarineTensionFrame;

    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    M12_M12_Marinebase_Variables *marine;

    pFrame = __ob_rt_frame(pSS);
    marine = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(MarineTensionFrame));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(MarineTensionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Guardbase_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        marine->escorting = 0;
        marine->shoulderHold = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Gun_ToShoulder");
        marine->readyHold = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Weapon/UB_HoldRifle");
        marine->riverDance = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/River_Dance");
        marine->firstLadyRef = 0;
        marine->armDestination = 0;
        marine->stateBeforeArming = NULL;
        marine->savedMainHallState = NULL;
        ((volatile M12_M12_Marinebase_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Marinebase_SetAlertLevel_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinebase_FindFirstLadyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinebase_Variables *pScriptVariables;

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

f32 M12_M12_Marinebase_FindFirstLadyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        M12_M12_Marinebase_savedFirstLadySeeker = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinebase_EscortFirstLadyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinebase_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinebase_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_M12_Marinebase_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = 0;
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinebase_SetAlertLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinebase_EscortFirstLadyState_run_Children;

f32 M12_M12_Marinebase_EscortFirstLadyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinebase_EscortFirstLadyState_run_Frame *frame;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    Alllevels_Basefunc_FollowObjectWalking_Frame *next2;
    LocalVarEntry *child;
    const STATECONTROLLER *stateBeforeArming2;
    M12_M12_Marinebase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinebase_EscortFirstLadyState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinebase_EscortFirstLadyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinebase_EscortFirstLadyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        ScriptImports.Zlink__Setholdweaponubanim((*(ScriptReference *)&pSS->m_rThis), pScriptVariables->readyHold);
        pScriptVariables->moveSet = eMoveSet_NORMAL;
        SF.SendScriptCommand(pScriptVariables->firstLadyRef, MSG_m12_escortpushladyout, NULL, (*(ScriptReference *)&pSS->m_rThis));
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pScriptVariables->escorting = 1;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 2.0f;
    case 4:
    case 5:
    case 6:
    case 16:
check_escort_progress:
        if (pScriptVariables->marineFlags & 1) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = pScriptVariables->firstLadyRef;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        } else {
        case 17:
            stateBeforeArming2 = pScriptVariables->stateBeforeArming;
            pScriptVariables->idleState = stateBeforeArming2;
            if (stateBeforeArming2 != NULL) {
                *(uptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = (uptr)stateBeforeArming2;
                __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 18:
        default:
            pFrame->m_lFunctionIndex = 1;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
        }
        return 0.0f;
    case 8:
        next2 = (Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_FollowObjectWalking_Frame *vargs = (volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)next2;
            vargs->target = pScriptVariables->firstLadyRef;
            vargs->stopDistance = -200.0f;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_FollowObjectWalking_fc);
        return SC_CONTINUE;
    case 9:
        frame->callResult = (u32)((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 10:
    case 11:
    case 12:
    case 14:
        if (!(500.0f <= ScriptImports.Zgeom__Getdistancetoobject((*(ScriptReference *)&pSS->m_rThis), pScriptVariables->firstLadyRef))) {
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
        case 13:
            pFrame->m_lFunctionIndex = 14;
            return 1.0f;
        } else {
        case 15:
            if (ScriptImports.Engine__Random() < 0.1f) {
                next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
                *(volatile u16 *)&next->clip = Alllevels_Human_savedAnim_UpperBody_LookWatch;
                *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
                __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            } else {
                goto check_escort_progress;
            }
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M12_M12_Marinebase_EscortFirstLadyState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M12_M12_Marinebase_Variables *pScriptVariables = pSS->m_pScriptVariables;

    if (payload->type == ePerceptionType_CorpseVisible) {
        if (payload->source != pScriptVariables->firstLadyRef) {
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

void M12_M12_Marinebase_EscortFirstLadyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M12_M12_Marinebase_EscortFirstLadyState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinebase_FindFirstLadyState_run_Children;

f32 M12_M12_Marinebase_FindFirstLadyState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct MarineVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, idleState) - SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, lastVisualFlags)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, perception.level) - SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, approachSource)];
        s32 walkMode;
        u8 pad_06C[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, firstLadyRef) - SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, perception.dress)];
        REF firstLadyRef;
        u8 pad_2FC[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, stateBeforeArming) - SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, destination2)];
        const STATECONTROLLER *savedPatrolState;
    };
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct MarineState1Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        f32 waitStart;
        enum MoveResult moveResult;
    };
    struct PipCamArgs {
        LocalVarEntry header;
        s32 show;
        f32 duration;
        REF target;
        REF sender;
        s32 camType;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct FoundLadyPayload {
        REF sender;
        u8 count;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct MarineVars) == 0x30C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct MarineVars *vars = (struct MarineVars *)pSS->m_pScriptVariables;
    struct MarineState1Frame *frame = (struct MarineState1Frame *)pFrame;
    volatile struct MarineState1Frame *vframe = (volatile struct MarineState1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Marinebase_FindFirstLadyState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinebase_FindFirstLadyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vars->walkMode = 0;
        if (!vars->baseFlags.bits.b15 && *(s8 *)&M12_M12_Marinebase_savedStatic0 == 0) {
            volatile struct PipCamArgs *pip;
            ScriptImports.Hm3Gui__Displaypipinfo("/M12/Info/PIP_LadyFound");
            pip = (volatile struct PipCamArgs *)pFrame->m_pNextVariables;
            pip->sender = pSS->m_rThis;
            pip->camType = 1;
            pip->show = 1;
            pip->duration = 3.0f;
            pip->target = vars->firstLadyRef;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 2:
        if (100.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->firstLadyRef)) {
            volatile struct MoveObjArgs *move;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
            move->target = vars->firstLadyRef;
            move->followUp = NULL;
            move->faceTarget = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 3:
            vframe->moveResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        }
        {
            volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = vars->firstLadyRef;
            ((volatile FlagBits8 *)&turn->options)->b0 = 0;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 4: {
        const STATECONTROLLER *nextState;
        ((FlagBits8 *)&frame->flags)->b0 = ((volatile FlagBits8 *)&((volatile struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
        M12_M12_Marinebase_savedStatic0++;
        if ((s8)M12_M12_Marinebase_savedStatic0 < 3) {
            nextState = vars->savedPatrolState;
        } else {
            nextState = &M12_M12_Marinebase_EscortFirstLadyState;
        }
        {
            struct FoundLadyPayload payload = { pSS->m_rThis, M12_M12_Marinebase_savedStatic0 };
            vars->returnState = nextState;
            SF.SendScriptCommand(vars->firstLadyRef, MSG_m12_montrealarmtalk, &payload, pSS->m_rThis);
        }
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    }
    case 5:
        frame->waitStart = ScriptImports.Engine__Gettime();
    case 6:
    case 7:
    case 9:
        if (!(15.0f <= ScriptImports.Engine__Gettime() - vframe->waitStart)) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8: {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        } else {
        case 10:
            if (vars->returnState != NULL) {
                ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = vars->returnState;
                __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 11:
        default:
            pFrame->m_lFunctionIndex = 1;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
            return 0.0f;
        }
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M12_M12_Marinebase_Imports(ScriptState *pSS) {
    M12_M12_Marinebase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M12_M12_Guardbase_Imports(pSS);
    SF.Input(&pScriptVariables->useWeaponHold, sizeof(pScriptVariables->useWeaponHold));
    SF.Input(&pScriptVariables->canRespondToArmRequest, sizeof(pScriptVariables->canRespondToArmRequest));
}

typedef union {
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinebase_on_m12_attackhitman_Children;

void M12_M12_Marinebase_on_m12_attackhitman(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(M12_M12_Marinebase_on_m12_attackhitman_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    *(u32 *)&((Alllevels_Perceptionconverter_SetFightTarget_Frame *)stateFrame)->target = Alllevels_Perceptionconverter_savedHitman;
    *(u32 *)&((Alllevels_Perceptionconverter_SetFightTarget_Frame *)stateFrame)->dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
    __ob_rt_call(pSS, stateFrame, 4, &Alllevels_Perceptionconverter_SetFightTarget_fc);
    *(s32 *)&((Alllevels_Perceptionconverter_StorePerception_Frame *)stateFrame)->type = ePerceptionType_HitmanVisible;
    *(s32 *)&((Alllevels_Perceptionconverter_StorePerception_Frame *)stateFrame)->level = eInterestlevel_Threatening;
    {
        volatile Alllevels_Perceptionconverter_StorePerception_Frame *vargs = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)stateFrame;
        vargs->target = Alllevels_Perceptionconverter_savedHitman;
        vargs->info = ePerceptionInfo_NONE;
    }
    __ob_rt_call(pSS, stateFrame, 5, &Alllevels_Perceptionconverter_StorePerception_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_AttackTargetState);
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Marinebase_on_m12_doneescorting(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Marinebase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->escorting = 0;
}

void M12_M12_Marinebase_on_m12_mainhall(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m12_mainhall_Payload *payload = pData;
    struct {
        u32 word0;
        s32 word1;
    } messageData;
    LocalVarEntry *stateFrame;
    u32 self;
    M12_M12_Marinebase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->mainHallRef = payload->mainHallRef;
    pScriptVariables->savedMainHallState = (const STATECONTROLLER *)pScriptVariables->idleState;
    pScriptVariables->idleState = &M12_M12_Marinebase_GoToMainHallState;
    pScriptVariables->destination2 = payload->destination2;
    self = pSS->m_rThis;
    messageData.word0 = self;
    messageData.word1 = pScriptVariables->destination2;
    SF.SendScriptCommand(pScriptVariables->mainHallRef, MSG_m12_mainhall, &messageData, self);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Marinebase_GoToMainHallState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Marinebase_on_m12_montrealarm(ScriptState *pSS, ZMSG msg, void *pData) {

    typedef enum {
        MarineResponse_Available = 0,
        MarineResponse_Arming = 3
    } MarineResponse;

    typedef struct {
        REF requester;
        REF destination;
    } MontrealArmMessage;
    enum { MaxArmingMarines = 4 };
    u32 *const armingCount = &M12_M12_Marinebase_savedArmingMarineCount;
    M12_M12_Marinebase_Variables *marine;
    ScriptStateTransitionFrame *frame;
    const MontrealArmMessage *request = pData;

    marine = pSS->m_pScriptVariables;
    frame = SF.Alloc(sizeof(*frame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (((MarineResponse)marine->perception.level) == MarineResponse_Available &&
        (s32)*armingCount < MaxArmingMarines &&
        marine->canRespondToArmRequest) {
        marine->stateBeforeArming = pSS->m_pStateController;
        marine->perception.level = MarineResponse_Arming;
        ++*armingCount;
        marine->firstLadyRef = request->requester;
        marine->armDestination = request->destination;
        ScriptImports.Zlink__Setholdweaponubanim(pSS->m_rThis, marine->readyHold);
        frame->target = &M12_M12_Marinebase_RespondToAlarmState;
        __ob_rt_call_state(pSS, &frame->header, 7, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinebase_GuardMainHallState_on_m12_mainhallactivate_Children;

void M12_M12_Marinebase_GuardMainHallState_on_m12_mainhallactivate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Marinebase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M12_M12_Marinebase_GuardMainHallState_on_m12_mainhallactivate_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    {
        Alllevels_Basefunc_StartAnimationSegment_Frame *args = (Alllevels_Basefunc_StartAnimationSegment_Frame *)stateFrame;
        args->clip = pScriptVariables->riverDance;
        args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
    }
    __ob_rt_call(pSS, stateFrame, 0xC, &Alllevels_Basefunc_StartAnimationSegment_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Marinebase_GuardMainHallState;
    __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M12_M12_Marinebase_GuardMainHallState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Marinebase_Variables *pScriptVariables;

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
        pScriptVariables->visionSuppressed = 0;
        pScriptVariables->hearingSuppressed = 0;
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinebase_ClearPriorityOverride_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M12_M12_Marinebase_SetAlertLevel_Frame M12_M12_Marinebase_SetAlertLevel;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinebase_GuardMainHallState_run_Children;

f32 M12_M12_Marinebase_GuardMainHallState_run(ScriptState *pSS) {
    struct MarineState4Vars {
        ScriptFlagWord baseFlags;
        u8 pad_004[0x24];
        const STATECONTROLLER *returnState;
        u8 pad_02C[0x2D8];
        const STATECONTROLLER *postHoldState;
        u8 pad_308[6];
        anim holdWeaponAnim;
        u8 pad_310[8];
        v3 holdPos;
    };
    struct MarineState4Frame {
        LocalVarEntry header;
        f32 waitStart;
        s32 moveResult;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct MovePosArgs {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *onTick;
        v3 pos;
    };
    struct ClearAlertArgs {
        LocalVarEntry header;
        s32 level;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct MarineState4Vars) == 0x324 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Marinebase_Variables *vars = pSS->m_pScriptVariables;
    M12_M12_Marinebase_GuardMainHallState_run_Frame *frame = (M12_M12_Marinebase_GuardMainHallState_run_Frame *)pFrame;
    volatile M12_M12_Marinebase_GuardMainHallState_run_Frame *vframe = (volatile M12_M12_Marinebase_GuardMainHallState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Marinebase_GuardMainHallState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinebase_GuardMainHallState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vars->visionSuppressed = 1;
        vars->hearingSuppressed = 1;
        frame->waitStart = ScriptImports.Engine__Gettime();
    case 2:
    case 3:
    case 5:
        if (!(20.0f <= ScriptImports.Engine__Gettime() - vframe->waitStart)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 1.0f;
        }
    case 6: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return ScriptImports.Engine__Random() + 2.0f;
    case 8: {
        volatile struct MovePosArgs *move;
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
        ScriptImports.Zlink__Setholdweaponubanim(pSS->m_rThis, vars->readyHold);
        move = (volatile struct MovePosArgs *)pFrame->m_pNextVariables;
        move->pos = vars->holdPos;
        move->onTick = NULL;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    }
    case 9:
        frame->moveResult = ((Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile struct ClearAlertArgs *)pFrame->m_pNextVariables)->level = 0;
        __ob_rt_call(pSS, pFrame, 10, &M12_M12_Marinebase_SetAlertLevel_fc);
        return SC_CONTINUE;
    case 10: {
        const STATECONTROLLER *nextState = vars->savedMainHallState;
        vars->idleState = nextState;
        if (nextState != NULL) {
            ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = nextState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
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

void M12_M12_Marinebase_GuardMainHallState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_mainhallactivate:
        M12_M12_Marinebase_GuardMainHallState_on_m12_mainhallactivate(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    LocalVarEntry header;
    M12_M12_Marinebase_SetScriptPriority_Frame M12_M12_Marinebase_SetScriptPriority;
} M12_M12_Marinebase_GoToMainHallState_run_Children;

f32 M12_M12_Marinebase_GoToMainHallState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinebase_GoToMainHallState_run_Frame *frame;
    volatile Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;
    M12_M12_Marinebase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinebase_GoToMainHallState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinebase_GoToMainHallState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinebase_GoToMainHallState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M12_M12_Marinebase_SetScriptPriority_Frame *)pFrame->m_pNextVariables)->priority = 0;
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinebase_SetScriptPriority_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zgeom__Getposition(&pScriptVariables->holdPos, pSS->m_rThis);
        {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            const M12_M12_Marinebase_Variables *marine = pScriptVariables;
            REF destination = marine->destination2;
            pScriptVariables->moveSet = eMoveSet_NORMAL;
            arguments->target = destination;
            arguments->followUp = NULL;
            arguments->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zlink__Setholdweaponubanim(pSS->m_rThis, 0);
        ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 4:
        next = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        SF.SendScriptCommand(pScriptVariables->mainHallRef, MSG_m12_mainhallactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 6)) {
        case 6:
        case 7:
        case 8:
        case 10:
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            pFrame->m_lFunctionIndex = 10;
            return 1.0f;
        }
        return 0.0f;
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

void M12_M12_Marinebase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_mainhall:
        M12_M12_Marinebase_on_m12_mainhall(pSS, msg, pData);
        return;
    case MSG_m12_montrealarm:
        M12_M12_Marinebase_on_m12_montrealarm(pSS, msg, pData);
        return;
    case MSG_m12_doneescorting:
        M12_M12_Marinebase_on_m12_doneescorting(pSS, msg, pData);
        return;
    case MSG_m12_attackhitman:
        M12_M12_Marinebase_on_m12_attackhitman(pSS, msg, pData);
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

f32 M12_M12_Marinebase_PlayRandomTalkGesture(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinebase_PlayTalkingAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinebase_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Marinebase_root_enter_fc);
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

f32 M12_M12_Marinebase_RespondToAlarmState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinebase_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinebase_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M12_M12_Marinebase_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = 3;
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinebase_SetAlertLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Marinebase_RespondToAlarmState_destroy(ScriptState *pSS) {
    u32 *const armingCount = &M12_M12_Marinebase_savedArmingMarineCount;
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        --*armingCount;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinebase_RespondToAlarmState_run_Children;

f32 M12_M12_Marinebase_RespondToAlarmState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct MarineState5Vars {
        u8 pad_000[0x28];
        const STATECONTROLLER *returnState;
        u8 pad_02C[0x2C4];
        REF guardPointRef;
        u8 pad_2F4[4];
        REF firstLadyRef;
    };
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct MarineState5Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        f32 idleRoll;
        enum MoveResult moveResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct MarineState5Vars) == 0x2FC ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Marinebase_Variables *vars = pSS->m_pScriptVariables;
    struct MarineState5Frame *frame = (struct MarineState5Frame *)pFrame;
    volatile struct MarineState5Frame *vframe = (volatile struct MarineState5Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Marinebase_RespondToAlarmState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinebase_RespondToAlarmState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveObjArgs *move;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -(ScriptImports.Engine__Random() * 50.0f + 50.0f));
        move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->armDestination;
        move->followUp = NULL;
        move->faceTarget = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->moveResult = ((struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        if (vars->firstLadyRef != 0U) {
            pSS->m_Flags |= SC_KEEP_RUNNING;
            if (*(REF *)&M12_M12_Marinebase_savedFirstLadySeeker == 0U) {
                ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M12_M12_Marinebase_FindFirstLadyState;
                *(REF *)&M12_M12_Marinebase_savedFirstLadySeeker = pSS->m_rThis;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 3: {
            volatile struct TurnArgs *turn;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = vars->firstLadyRef;
            ((volatile FlagBits8 *)&turn->options)->b0 = 1;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 4:
            ((FlagBits8 *)&frame->flags)->b0 = ((volatile FlagBits8 *)&((volatile struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
            vframe->idleRoll = 2.0f * ScriptImports.Engine__Random();
            if (vframe->idleRoll < 0.5f) {
                if (vframe->idleRoll < 0.375f) {
                    if (vframe->idleRoll < 0.25f) {
                        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                        animArgs->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
                        animArgs->mode = ANIMCON_StopMatching;
                        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    } else {
                        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                        animArgs->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                        animArgs->mode = ANIMCON_StopMatching;
                        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    }
                } else {
                    volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = Alllevels_Human_savedAnim_UpperBody_LookWatch;
                    animArgs->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
            } else {
                if (vframe->idleRoll < 0.875f) {
                    if (vframe->idleRoll < 0.625f) {
                        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                        animArgs->clip = Alllevels_Human_savedAnim_UpperBody_Cough;
                        animArgs->mode = ANIMCON_StopMatching;
                        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    } else {
                        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                        animArgs->clip = Alllevels_Human_savedAnim_UpperBody_Grumble;
                        animArgs->mode = ANIMCON_StopMatching;
                        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    }
                } else {
                    volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
                    animArgs->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
            }
        }
    case 5:
        goto after_idle5;
    case 6:
        goto after_idle6;
    case 7:
        goto after_idle7;
    case 8:
        goto after_idle8;
    case 9:
        goto after_idle9;
    case 10:
after_idle5:
after_idle6:
after_idle7:
after_idle8:
after_idle9:
        if (vars->idleState != NULL) {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = vars->idleState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

void M12_M12_Marinebase_StaticImports(ScriptState *pSS) {
}

void M12_M12_Marinebase_Initialize(void) {
    M12_M12_Marinebase_savedStatic0 = 0;
    M12_M12_Marinebase_savedFirstLadySeeker = 0;
    M12_M12_Marinebase_savedArmingMarineCount = 0;
}

f32 M12_M12_Marinebase_SetAlertLevel(ScriptState *pSS) {

    typedef enum {
        MarineHoldWeapon_Default = 0,
        MarineHoldWeapon_Shoulder = 7
    } MarineHoldWeaponMode;

    typedef enum {
        MarineResponse_Available = 0,
        MarineResponse_Arming = 3
    } MarineResponse;

    typedef struct {
        u8 inheritedBeforeWeaponHoldFlag;
        u8 : 4;
        u8 holdRifleAtReady : 1;
        u8 : 3;
        u8 inheritedBeforeTension[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, alertLevel) - (SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, flags) + 0x2)];
        eInterestlevel tension;
        u8 inheritedBeforeWeaponHoldMode[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, moveSet) - SC_MEMBER_END(M12_M12_Marinebase_Variables, alertLevel)];
        MarineHoldWeaponMode weaponHoldMode;
        u8 inheritedBeforeResponse[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, perception.level) - SC_MEMBER_END(M12_M12_Marinebase_Variables, moveSet)];
        MarineResponse response;
        u8 inheritedBeforeShoulderHold[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, status) - SC_MEMBER_END(M12_M12_Marinebase_Variables, perception.level)];
        u8 : 7;
        u8 allowShoulderHold : 1;
        u8 inheritedBeforeEscorting[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, marineFlags) - (SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, status) + 0x1)];
        u8 escorting : 1;
        u8 : 7;
        u8 paddingBeforeArmDestination[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, armDestination) - (SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, marineFlags) + 0x1)];
        REF armDestination;
        s32 canRespondToArmRequest;
        REF armRequester;
        u8 beforeSavedMainHallState[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, savedMainHallState) - SC_MEMBER_END(M12_M12_Marinebase_Variables, firstLadyRef)];
        const STATECONTROLLER *savedMainHallState;
        const STATECONTROLLER *stateBeforeArming;
        anim shoulderHold;
        anim readyHold;
        anim riverDance;
        u8 paddingBeforeWeaponHoldSetting[SC_MEMBER_OFFSET(M12_M12_Marinebase_Variables, useWeaponHold) - SC_MEMBER_END(M12_M12_Marinebase_Variables, riverDance)];
        s32 useWeaponHold;
    } MarineBaseVariables;

    LocalVarEntry *pFrame;
    volatile M12_M12_Marinebase_SetAlertLevel_Frame *arguments;
    MarineBaseVariables *marine;

    pFrame = __ob_rt_frame(pSS);
    marine = pSS->m_pScriptVariables;
    arguments = (volatile M12_M12_Marinebase_SetAlertLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (marine->useWeaponHold == 1) {
            if (arguments->tension == eInterestlevel_Neutral && marine->allowShoulderHold) {
                anim holdAnimation;
                marine->holdRifleAtReady = 0;
                holdAnimation = marine->shoulderHold;
                marine->weaponHoldMode = MarineHoldWeapon_Shoulder;
                ScriptImports.Zlink__Setholdweaponubanim(pSS->m_rThis, holdAnimation);
            } else {
                anim holdAnimation;
                marine->holdRifleAtReady = 1;
                holdAnimation = marine->readyHold;
                marine->weaponHoldMode = MarineHoldWeapon_Default;
                ScriptImports.Zlink__Setholdweaponubanim(pSS->m_rThis, holdAnimation);
            }
        }
        ScriptImports.Zhm3Actor__Releasetension(pSS->m_rThis, marine->tension);
        ScriptImports.Zhm3Actor__Settension(pSS->m_rThis, arguments->tension);
        marine->tension = arguments->tension;
        break;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Marinebase_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Marinebase_UnpackStaticResources(ScriptState *pSS) {
}
