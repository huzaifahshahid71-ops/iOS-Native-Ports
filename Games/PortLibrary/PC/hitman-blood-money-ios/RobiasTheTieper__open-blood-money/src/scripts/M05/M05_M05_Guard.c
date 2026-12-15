#include "openblood/decompiled.h"
#include "M05_M05_Guard.h"
#include "module-support.h"

extern REF M05_M05_Guard_savedRegisteredActors[20];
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectRunning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskOk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ShouldDenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpProjectileWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
extern anim Alllevels_Human_savedAnim_UpperBody_LookWatch;
extern anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
extern anim M05_M05_Guard_savedAnim_Crouch_Ambient;
extern anim M05_M05_Guard_savedAnim__Special_Wave;
extern u8 M05_M05_Guard_savedGuardRunningToDog;

const FUNCTIONCONTROLLER M05_M05_Guard_RegisterActor_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_WatchClownState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_WatchClownState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_WatchClownState_run_fc;
const STATECONTROLLER M05_M05_Guard_WatchClownState;
const FUNCTIONCONTROLLER M05_M05_Guard_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_IsActorRegistered_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_HandleDeath_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_EnterIdle_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_SpeakAttackingPain_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_SpeakTrespassWarning_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_SpeakFriskStart_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_ReactToIntrusion_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_CrouchAndWaveState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_CrouchAndWaveState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_CrouchAndWaveState_run_fc;
const STATECONTROLLER M05_M05_Guard_CrouchAndWaveState;
const FUNCTIONCONTROLLER M05_M05_Guard_root_run_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_ReportDeadBody_fc;
const STATECONTROLLER M05_M05_Guard_root;
const FUNCTIONCONTROLLER M05_M05_Guard_RunToDogState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_RunToDogState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Guard_RunToDogState_run_fc;
const STATECONTROLLER M05_M05_Guard_RunToDogState;
f32 M05_M05_Guard_RegisterActor(ScriptState *pSS);
f32 M05_M05_Guard_WatchClownState_enter(ScriptState *pSS);
f32 M05_M05_Guard_WatchClownState_destroy(ScriptState *pSS);
f32 M05_M05_Guard_WatchClownState_run(ScriptState *pSS);
f32 M05_M05_Guard_root_enter(ScriptState *pSS);
void M05_M05_Guard_Imports(ScriptState *pSS);
f32 M05_M05_Guard_IsActorRegistered(ScriptState *pSS);
void M05_M05_Guard_on_m05_clownentertaining(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Guard_on_m05_guardee(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Guard_on_m05_wifedeadinpool(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Guard_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Guard_HandleDeath(ScriptState *pSS);
f32 M05_M05_Guard_EnterIdle(ScriptState *pSS);
f32 M05_M05_Guard_ReactToSuspiciousPerception(ScriptState *pSS);
f32 M05_M05_Guard_ReactToThreateningPerception(ScriptState *pSS);
void M05_M05_Guard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Guard_SpeakAttackingPain(ScriptState *pSS);
f32 M05_M05_Guard_SpeakTrespassWarning(ScriptState *pSS);
f32 M05_M05_Guard_SpeakFriskWithGunAggressiveWarning(ScriptState *pSS);
f32 M05_M05_Guard_SpeakFriskStart(ScriptState *pSS);
f32 M05_M05_Guard_ReactToIntrusion(ScriptState *pSS);
f32 M05_M05_Guard_CrouchAndWaveState_enter(ScriptState *pSS);
f32 M05_M05_Guard_CrouchAndWaveState_destroy(ScriptState *pSS);
f32 M05_M05_Guard_CrouchAndWaveState_run(ScriptState *pSS);
f32 M05_M05_Guard_root_run(ScriptState *pSS);
f32 M05_M05_Guard_ReportDeadBody(ScriptState *pSS);
void M05_M05_Guard_StaticImports(ScriptState *pSS);
void M05_M05_Guard_Initialize(void);
f32 M05_M05_Guard_RunToDogState_enter(ScriptState *pSS);
f32 M05_M05_Guard_RunToDogState_destroy(ScriptState *pSS);
f32 M05_M05_Guard_RunToDogState_run(ScriptState *pSS);
void M05_M05_Guard_UnpackResources(ScriptState *pSS);
void M05_M05_Guard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Guard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M05_M05_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &M05_M05_Guard_ReactToSuspiciousPerception_fc,
    &M05_M05_Guard_ReactToThreateningPerception_fc,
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
    &M05_M05_Guard_HandleDeath_fc,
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
    &M05_M05_Guard_ReportDeadBody_fc,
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
    &M05_M05_Guard_ReactToIntrusion_fc,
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
    &M05_M05_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &M05_M05_Guard_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &M05_M05_Guard_SpeakTrespassWarning_fc,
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
    &M05_M05_Guard_RegisterActor_fc,
};
static const STATECONTROLLER *const M05_M05_Guard_virtual_states[] = {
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
    &M05_M05_Guard_WatchClownState,
};
const FUNCTIONCONTROLLER M05_M05_Guard_RegisterActor_fc = { M05_M05_Guard_RegisterActor, sizeof(M05_M05_Guard_RegisterActor_Frame), SC_LOCALS_SIZE(M05_M05_Guard_RegisterActor_Frame, unknown1F), 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_WatchClownState_enter_fc = { M05_M05_Guard_WatchClownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_WatchClownState_destroy_fc = { M05_M05_Guard_WatchClownState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_WatchClownState_run_fc = { M05_M05_Guard_WatchClownState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_root_enter_fc = { M05_M05_Guard_root_enter, sizeof(M05_M05_Guard_root_enter_Frame), SC_LOCALS_SIZE(M05_M05_Guard_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_IsActorRegistered_fc = { M05_M05_Guard_IsActorRegistered, sizeof(M05_M05_Guard_IsActorRegistered_Frame), SC_LOCALS_SIZE(M05_M05_Guard_IsActorRegistered_Frame, unknown1F), 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_HandleDeath_fc = { M05_M05_Guard_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_EnterIdle_fc = { M05_M05_Guard_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_ReactToSuspiciousPerception_fc = { M05_M05_Guard_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_ReactToThreateningPerception_fc = { M05_M05_Guard_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_SpeakAttackingPain_fc = { M05_M05_Guard_SpeakAttackingPain, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_SpeakTrespassWarning_fc = { M05_M05_Guard_SpeakTrespassWarning, sizeof(M05_M05_Guard_SpeakTrespassWarning_Frame), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_fc = { M05_M05_Guard_SpeakFriskWithGunAggressiveWarning, sizeof(M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_Frame), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_SpeakFriskStart_fc = { M05_M05_Guard_SpeakFriskStart, sizeof(M05_M05_Guard_SpeakFriskStart_Frame), SC_LOCALS_SIZE(M05_M05_Guard_SpeakFriskStart_Frame, speechRoll), 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_ReactToIntrusion_fc = { M05_M05_Guard_ReactToIntrusion, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_CrouchAndWaveState_enter_fc = { M05_M05_Guard_CrouchAndWaveState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_CrouchAndWaveState_destroy_fc = { M05_M05_Guard_CrouchAndWaveState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_CrouchAndWaveState_run_fc = { M05_M05_Guard_CrouchAndWaveState_run, sizeof(M05_M05_Guard_CrouchAndWaveState_run_Frame), SC_LOCALS_SIZE(M05_M05_Guard_CrouchAndWaveState_run_Frame, crouchAnim), 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_root_run_fc = { M05_M05_Guard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_ReportDeadBody_fc = { M05_M05_Guard_ReportDeadBody, sizeof(M05_M05_Guard_ReportDeadBody_Frame), SC_LOCALS_SIZE(M05_M05_Guard_ReportDeadBody_Frame, unknown1B), 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_RunToDogState_enter_fc = { M05_M05_Guard_RunToDogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_RunToDogState_destroy_fc = { M05_M05_Guard_RunToDogState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Guard_RunToDogState_run_fc = { M05_M05_Guard_RunToDogState_run, sizeof(M05_M05_Guard_RunToDogState_run_Frame), SC_LOCALS_SIZE(M05_M05_Guard_RunToDogState_run_Frame, turnResult), 0 };
const STATECONTROLLER M05_M05_Guard_root = { &M05_M05_Guard_root_run_fc, &M05_M05_Guard_root_enter_fc, 0, 0, M05_M05_Guard_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M05_M05_Guard_WatchClownState = { &M05_M05_Guard_WatchClownState_run_fc, &M05_M05_Guard_WatchClownState_enter_fc, &M05_M05_Guard_WatchClownState_destroy_fc, 0, M05_M05_Guard_functions, 2, 6, &M05_M05_Guard_root, 0 };
const STATECONTROLLER M05_M05_Guard_CrouchAndWaveState = { &M05_M05_Guard_CrouchAndWaveState_run_fc, &M05_M05_Guard_CrouchAndWaveState_enter_fc, &M05_M05_Guard_CrouchAndWaveState_destroy_fc, 0, M05_M05_Guard_functions, 2, 6, &M05_M05_Guard_root, 0 };
const STATECONTROLLER M05_M05_Guard_RunToDogState = { &M05_M05_Guard_RunToDogState_run_fc, &M05_M05_Guard_RunToDogState_enter_fc, &M05_M05_Guard_RunToDogState_destroy_fc, 0, M05_M05_Guard_functions, 2, 6, &M05_M05_Guard_root, 0 };
static const SCRIPTIMPORT M05_M05_Guard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M05_M05_Guard_savedGuardRunningToDog;
extern anim M05_M05_Guard_savedAnim_Crouch_Ambient;
extern anim M05_M05_Guard_savedAnim__Special_Wave;
static const SAVEGAMESTATICS M05_M05_Guard_statics[] = { { SGST_RAW, sizeof(M05_M05_Guard_savedRegisteredActors), M05_M05_Guard_savedRegisteredActors }, { SGST_RAW, sizeof(M05_M05_Guard_savedGuardRunningToDog), &M05_M05_Guard_savedGuardRunningToDog }, { SGST_RAW, sizeof(M05_M05_Guard_savedAnim_Crouch_Ambient), &M05_M05_Guard_savedAnim_Crouch_Ambient }, { SGST_RAW, sizeof(M05_M05_Guard_savedAnim__Special_Wave), &M05_M05_Guard_savedAnim__Special_Wave }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Guard = {
    "M05_M05_Guard",
    sizeof(M05_M05_Guard_Variables),
    sizeof(M05_M05_Guard_StateVariables),
    &M05_M05_Guard_root,
    &__ob_script_Alllevels_Guard,
    M05_M05_Guard_virtual_states,
    M05_M05_Guard_ProcessMessage,
    M05_M05_Guard_Initialize,
    M05_M05_Guard_statics,
    M05_M05_Guard_Imports,
    M05_M05_Guard_StaticImports,
    M05_M05_Guard_UnpackResources,
    M05_M05_Guard_UnpackStaticResources,
    M05_M05_Guard_properties
};



f32 M05_M05_Guard_RegisterActor(ScriptState *pSS) {
    enum { RegistrySlots = 20 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Guard_RegisterActor_Frame *frame = (M05_M05_Guard_RegisterActor_Frame *)pFrame;
    const volatile M05_M05_Guard_RegisterActor_Frame *saved = (const volatile M05_M05_Guard_RegisterActor_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->slot = 0;
        for (;;) {
        case 2:
        case 4:
            if (saved->slot >= RegistrySlots) {
                break;
            }
            if (M05_M05_Guard_savedRegisteredActors[saved->slot] == 0) {
                M05_M05_Guard_savedRegisteredActors[saved->slot] = saved->actor;
                frame->result = 1;
finish:
                return __ob_rt_return(pSS);
            }
        case 3:
            frame->slot = saved->slot + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->result = 0;
        goto finish;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_WatchClownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Guard_WatchClownState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->waitUntil = (f32)(ScriptImports.Engine__Gettime() + 8.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_WatchClownState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Guard_WatchClownState_run_Children;

f32 M05_M05_Guard_WatchClownState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next2;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    const STATECONTROLLER *nextState;
    M05_M05_Guard_Variables *pScriptVariables;
    M05_M05_Guard_WatchClownState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Guard_WatchClownState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Guard_WatchClownState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next2)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile u32 *)&next2->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        timeoutSeconds = ScriptImports.Engine__Random() + 3.0f;
        return timeoutSeconds;
    case 3:
        next = pFrame->m_pNextVariables;
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)next)->clip = (u16)pScriptVariables->upperBodyAnim;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)next)->frameFlags = *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)next)->frameFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (!(pStateVariables->waitUntil <= ScriptImports.Engine__Gettime())) {
            timeoutSeconds = 0.0f;
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            pFrame->m_lFunctionIndex = 8;
            return 0.5f;
        } else {
        case 9:
            nextState = pScriptVariables->idleState;
            if (nextState != NULL) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
                __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 10:
        default:
            pFrame->m_lFunctionIndex = 1;
            timeoutSeconds = 0.0f;
            if (!SF.CheckTimeout()) {
                goto resume;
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

f32 M05_M05_Guard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Guard_root_enter_Frame *frame;
    const volatile M05_M05_Guard_root_enter_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Guard_root_enter_Frame *)pFrame;
    vframe = (const volatile M05_M05_Guard_root_enter_Frame *)pFrame;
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
        pScriptVariables->flag2DC_0 = 0;
        pScriptVariables->flag2DC_1 = 0;
        pScriptVariables->wifeAlive = 1;
        pScriptVariables->upperBodyAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Clap");
        pScriptVariables->backupController = ScriptImports.Silevelcontrol__Getlevelcontrol();
        frame->actorIndex = 0;
    case 3:
    case 5:
check_actor_index:
        if ((s8)vframe->actorIndex >= 0x14) {
            break;
        }
        M05_M05_Guard_savedRegisteredActors[(s8)vframe->actorIndex] = 0;
    case 4:
        frame->actorIndex = vframe->actorIndex + 1;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto check_actor_index;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Guard_Imports(ScriptState *pSS) {
    M05_M05_Guard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2F4, sizeof(pScriptVariables->importedRef2F4));
    SF.Input(&pScriptVariables->witness, sizeof(pScriptVariables->witness));
    SF.Input(&pScriptVariables->lookTarget, sizeof(pScriptVariables->lookTarget));
    SF.Input(&pScriptVariables->dog, sizeof(pScriptVariables->dog));
    SF.Input(&pScriptVariables->patrolTarget, sizeof(pScriptVariables->patrolTarget));
}

f32 M05_M05_Guard_IsActorRegistered(ScriptState *pSS) {
    enum { RegistrySlots = 20 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Guard_IsActorRegistered_Frame *frame = (M05_M05_Guard_IsActorRegistered_Frame *)pFrame;
    const volatile M05_M05_Guard_IsActorRegistered_Frame *saved = (const volatile M05_M05_Guard_IsActorRegistered_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->slot = 0;
        for (;;) {
        case 2:
        case 4:
            if (saved->slot >= RegistrySlots) {
                break;
            }
            if (M05_M05_Guard_savedRegisteredActors[saved->slot] == saved->actor) {
                frame->result = 1;
finish:
                return __ob_rt_return(pSS);
            }
        case 3:
            frame->slot = saved->slot + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->result = 0;
        goto finish;
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Guard_on_m05_clownentertaining(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Guard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Guard_WatchClownState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Guard_on_m05_guardee(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Guard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->patrolTarget != 0) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Guard_CrouchAndWaveState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Guard_on_m05_wifedeadinpool(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Guard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->wifeAlive = 0;
}

void M05_M05_Guard_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Guard_Variables *pScriptVariables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    const ScriptPerception *perception = pData;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->source == pScriptVariables->dog && perception->type == ePerceptionType_Sound_HelpRequest && pScriptVariables->perception.level == eInterestlevel_Neutral) {
        if (M05_M05_Guard_savedGuardRunningToDog == 0) {
            ((ScriptStateChangeArguments *)frame)->target = &M05_M05_Guard_RunToDogState;
            __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
        }
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

f32 M05_M05_Guard_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 flagWord;
    M05_M05_Guard_Variables *pScriptVariables;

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
        flagWord = (*(ScriptFlagWord *)&pScriptVariables->guardFlags).signedWord;
        if (flagWord & 1) {
            (*(ScriptFlagWord *)&pScriptVariables->guardFlags).signedWord = flagWord & ~1;
            SF.SendCommand(pScriptVariables->backupController, MSG_m05_decsuspiciousguard, NULL, pSS->m_rThis);
            if (!__ob_rt_check_timeout(pSS, 2)) {
            case 2:
resume_case_2:
                if ((*(ScriptFlagWord *)&pScriptVariables->guardFlags).signedWord & 2) {
                    (*(ScriptFlagWord *)&pScriptVariables->guardFlags).bits.b1 = 0;
                    SF.SendCommand(pScriptVariables->backupController, MSG_m05_decthreateningguard, NULL, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 3)) {
                        return 0.0f;
                    }
                }
            case 3:
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_HandleDeath_fc);
                return SC_CONTINUE;
            }
            return 0.0f;
        }
        goto resume_case_2;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 flagWord;
    M05_M05_Guard_Variables *pScriptVariables;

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
        flagWord = (*(ScriptFlagWord *)&pScriptVariables->guardFlags).signedWord;
        if (flagWord & 1) {
            (*(ScriptFlagWord *)&pScriptVariables->guardFlags).signedWord = flagWord & ~1;
            SF.SendCommand(pScriptVariables->backupController, MSG_m05_decsuspiciousguard, NULL, pSS->m_rThis);
            if (!__ob_rt_check_timeout(pSS, 2)) {
            case 2:
resume_case_2:
                if ((*(ScriptFlagWord *)&pScriptVariables->guardFlags).signedWord & 2) {
                    (*(ScriptFlagWord *)&pScriptVariables->guardFlags).bits.b1 = 0;
                    SF.SendCommand(pScriptVariables->backupController, MSG_m05_decthreateningguard, NULL, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 3)) {
                        return 0.0f;
                    }
                }
            case 3:
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Guard_EnterIdle_fc);
                return SC_CONTINUE;
            }
            return 0.0f;
        }
        goto resume_case_2;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_ReactToSuspiciousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 guardFlags2;
    M05_M05_Guard_Variables *pScriptVariables;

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
        guardFlags2 = pScriptVariables->guardFlags;
        if (!(guardFlags2 & 1)) {
            pScriptVariables->guardFlags = guardFlags2 | 1;
            SF.SendCommand(pScriptVariables->backupController, MSG_m05_addsuspiciousguard, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToSuspiciousPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 guardFlags2;
    M05_M05_Guard_Variables *pScriptVariables;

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
        guardFlags2 = pScriptVariables->guardFlags;
        if (!(guardFlags2 & 2)) {
            pScriptVariables->guardFlags = guardFlags2 | 2;
            SF.SendCommand(pScriptVariables->backupController, MSG_m05_addthreateningguard, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Guard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M05_M05_Guard_on_perception(pSS, msg, pData);
        return;
    case MSG_m05_clownentertaining:
        M05_M05_Guard_on_m05_clownentertaining(pSS, msg, pData);
        return;
    case MSG_m05_wifedeadinpool:
        M05_M05_Guard_on_m05_wifedeadinpool(pSS, msg, pData);
        return;
    case MSG_m05_guardee:
        M05_M05_Guard_on_m05_guardee(pSS, msg, pData);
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

f32 M05_M05_Guard_SpeakAttackingPain(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/FBIGuardingHouse/M05_FBIGH_03FBout");
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_SpeakTrespassWarning(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M05_M05_Guard_SpeakTrespassWarning_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M05_M05_Guard_SpeakTrespassWarning_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (vframe->stage) {
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/FBIGuardingHouse/M05_FBIGH_01FBout");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/FBIGuardingHouse/M05_FBIGH_02FBout");
            break;
        case 3:
        default:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/FBIGuardingHouse/M05_FBIGH_02FBout");
            break;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_SpeakFriskWithGunAggressiveWarning(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        enum { FirstWarning = 1,
            SecondWarning = 2 };
        const M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_Frame *frisk = (const M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_Frame *)pFrame;
        switch (frisk->warning) {
        case FirstWarning:
            ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_FRISKHMWITHGUNAGGRESSIVE1, eAudioEvent_NONE);
            break;
        case SecondWarning:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/FBIGuardingHouse/M05_FBIGH_03FBout");
            break;
        default:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/FBIGuardingHouse/M05_FBIGH_03FBout");
            break;
        }
        break;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_SpeakFriskStart(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 speechRoll;
    } FriskSpeechFrame;
    typedef char check_witnessguard_f187_layout[(sizeof(void *) != 4 ||
                                                    sizeof(FriskSpeechFrame) == 0x18)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FriskSpeechFrame *frame = (FriskSpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->speechRoll = ScriptImports.Engine__Random() * 5.0f;
        if (frame->speechRoll < 3.0f) {
            if (frame->speechRoll < 2.0f) {
                if (frame->speechRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M05/Oneliners/GuardFriskHM/M05_GFHM_01FBIOut");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M05/Oneliners/GuardFriskHM/M05_GFHM_02FBIOut");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M05/Oneliners/GuardFriskHM/M05_GFHM_03FBIOut");
            }
        } else if (frame->speechRoll < 4.0f) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M05/Oneliners/GuardFriskHM/M05_GFHM_04FBIOut");
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M05/Oneliners/GuardFriskHM/M05_GFHM_05FBIOut");
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_ReactToIntrusion(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M05/Oneliners/FBIGuardingHouse/M05_FBIGH_03FBout");
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_CrouchAndWaveState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 deadline;
    M05_M05_Guard_CrouchAndWaveState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->waitEndTime = (f32)(ScriptImports.Engine__Gettime() + 16.0f);
        deadline = ScriptImports.Engine__Gettime() + 24.0f;
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Dangerous;
        pStateVariables->phaseEndTime = deadline;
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
    LocalVarEntry header;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M05_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M05_M05_Guard_CrouchAndWaveState_destroy_Children;

f32 M05_M05_Guard_CrouchAndWaveState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Guard_CrouchAndWaveState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Guard_CrouchAndWaveState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_ResolveAnimationId_Frame Alllevels_Basefunc_ResolveAnimationId;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    LocalVarEntry header;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Guard_CrouchAndWaveState_run_Children;

f32 M05_M05_Guard_CrouchAndWaveState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile anim crouchAnim;
        volatile anim waveAnim;
        volatile ScriptArgumentWord moveResult;
    } GuardState2Frame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        anim loadedClip;
        u8 pad16[2];
        const char *animName;
        anim currentClip;
    } LoadAnimArguments;

    enum { CallFrameSize = sizeof(M05_M05_Guard_CrouchAndWaveState_run_Children),
        FlagStayCrouched = 0x4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Guard_Variables *vars = pSS->m_pScriptVariables;
    const M05_M05_Guard_CrouchAndWaveState_Variables *state = pSS->m_pStateVariables;
    GuardState2Frame *frame = (GuardState2Frame *)pFrame;
    anim *savedCrouchAnim = &M05_M05_Guard_savedAnim_Crouch_Ambient;
    anim *savedWaveAnim = &M05_M05_Guard_savedAnim__Special_Wave;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)args;
            vargs->target = vars->patrolTarget;
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        frame->moveResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = vars->lookTarget;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->upperBodyAnim;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)args)->mirror = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 5:
    case 6:
    case 7:
    case 9:
        if (!(state->waitEndTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            pFrame->m_lFunctionIndex = 9;
            return 0.2f;
        }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 11: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        if (*savedCrouchAnim == 0) {
            LoadAnimArguments *args = (LoadAnimArguments *)pFrame->m_pNextVariables;
            {
                Alllevels_Basefunc_ResolveAnimationId_Frame *callArgs = (Alllevels_Basefunc_ResolveAnimationId_Frame *)args;
                callArgs->currentClip = *savedCrouchAnim;
                callArgs->name = "/Crouch/Ambient";
            }
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_ResolveAnimationId_fc);
            return SC_CONTINUE;
        }
check_wave_anim:
        if (*savedWaveAnim == 0) {
            LoadAnimArguments *args = (LoadAnimArguments *)pFrame->m_pNextVariables;
            {
                Alllevels_Basefunc_ResolveAnimationId_Frame *callArgs = (Alllevels_Basefunc_ResolveAnimationId_Frame *)args;
                callArgs->currentClip = *savedWaveAnim;
                callArgs->name = "/_Special/Wave";
            }
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_ResolveAnimationId_fc);
            return SC_CONTINUE;
        }
start_crouch_loop:
        {
            volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
                vargs->clip = *savedCrouchAnim;
                vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            }
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 13:
        frame->crouchAnim = ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->result;
        *savedCrouchAnim = frame->crouchAnim;
        goto check_wave_anim;
    case 14:
        frame->waveAnim = ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->result;
        *savedWaveAnim = frame->waveAnim;
        goto start_crouch_loop;
    case 15:
    case 16:
    case 17:
    case 19:
        if ((vars->guardFlags & FlagStayCrouched) &&
            !(state->phaseEndTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 18)) {
                return 0.0f;
            }
        case 18:
            pFrame->m_lFunctionIndex = 19;
            return 0.05f;
        }
    case 20: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = *savedWaveAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 21: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 22: {
        volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        args->clip = vars->upperBodyAnim;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)args)->mirror = 0;
        __ob_rt_call(pSS, pFrame, 23, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 23:
    case 24:
    case 25:
    case 27:
        if (!(state->phaseEndTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 26)) {
                return 0.0f;
            }
        case 26:
            pFrame->m_lFunctionIndex = 27;
            return 0.2f;
        }
    case 28:
        pFrame->m_lFunctionIndex = 29;
        return ScriptImports.Engine__Random() * 4.0f;
    case 29:
        if (ScriptImports.Engine__Random() > 0.5f) {
            volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_LookWatch;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 30, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        } else {
            volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 31, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 30:
        goto after_idle_gesture;
    case 31:
after_idle_gesture:
        if (vars->idleState != NULL) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = vars->idleState;
            __ob_rt_call_state(pSS, pFrame, 32, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 32:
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

f32 M05_M05_Guard_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M05_M05_Guard_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Guard_root_enter_fc);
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

typedef union {
    Alllevels_Guard_ReportDeadBody_Frame Alllevels_Guard_ReportDeadBody;
    M05_M05_Guard_IsActorRegistered_Frame M05_M05_Guard_IsActorRegistered;
    M05_M05_Guard_RegisterActor_Frame M05_M05_Guard_RegisterActor;
} M05_M05_Guard_ReportDeadBody_Children;

f32 M05_M05_Guard_ReportDeadBody(ScriptState *pSS) {
    enum { RegistryResult = 1 << 0 };
    enum { BodyRegistered = 1 << 0,
        BodyReserved = 1 << 1 };
    typedef struct {
        LocalVarEntry header;
        volatile REF body;
        volatile u8 results;
    } ReportBodyFrame;
    typedef char check_report_body_frame[(sizeof(void *) != 4 || sizeof(ReportBodyFrame) == 0x1C) ? 1 : -1];
    LocalVarEntry *pFrame;
    const M05_M05_Guard_Variables *pScriptVariables;
    ReportBodyFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    frame = (ReportBodyFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M05_M05_Guard_ReportDeadBody_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Guard_ReportDeadBody_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((M05_M05_Guard_IsActorRegistered_Frame *)pFrame->m_pNextVariables)->actor = frame->body;
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Guard_IsActorRegistered_fc);
        return SC_CONTINUE;
    case 2:
        frame->results = (frame->results & ~BodyRegistered) | (((u8)((M05_M05_Guard_IsActorRegistered_Frame *)pFrame->m_pNextVariables)->result) & RegistryResult) * BodyRegistered;
        if (!(frame->results & BodyRegistered)) {
            ((M05_M05_Guard_RegisterActor_Frame *)pFrame->m_pNextVariables)->actor = frame->body;
            __ob_rt_call(pSS, pFrame, 3, &M05_M05_Guard_RegisterActor_fc);
            return SC_CONTINUE;
        }
    case 4:
    case 5:
report:
        ((Alllevels_Guard_ReportDeadBody_Frame *)pFrame->m_pNextVariables)->body = frame->body;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Guard_ReportDeadBody_fc);
        return SC_CONTINUE;
    case 3:
        frame->results = (frame->results & ~BodyReserved) | ((((u8)((M05_M05_Guard_RegisterActor_Frame *)pFrame->m_pNextVariables)->result) & RegistryResult) * BodyReserved);
        if (frame->body == pScriptVariables->witness || frame->body == pScriptVariables->lookTarget) {
            SF.SendCommand(pScriptVariables->backupController, MSG_m05_immediatebackup, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        } else {
            SF.SendCommand(pScriptVariables->backupController, MSG_m05_adddeadbodyfound, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
        goto report;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Guard_StaticImports(ScriptState *pSS) {
}

void M05_M05_Guard_Initialize(void) {
    M05_M05_Guard_savedGuardRunningToDog = 0;
    M05_M05_Guard_savedAnim_Crouch_Ambient = 0;
    M05_M05_Guard_savedAnim__Special_Wave = 0;
}

f32 M05_M05_Guard_RunToDogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        M05_M05_Guard_savedGuardRunningToDog = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Guard_RunToDogState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->dog, MSG_m05_guardorderdogrelax, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        M05_M05_Guard_savedGuardRunningToDog = 0;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Guard_RunToDogState_run_Children;

f32 M05_M05_Guard_RunToDogState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Guard_RunToDogState_run_Frame *frame;
    volatile M05_M05_Guard_RunToDogState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    sptr idleState;
    M05_M05_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Guard_RunToDogState_run_Frame *)pFrame;
    vframe = (volatile M05_M05_Guard_RunToDogState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Guard_RunToDogState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Guard_RunToDogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -150.0f);
        {
            const M05_M05_Guard_Variables *variables = pScriptVariables;
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            arguments->target = variables->dog;
            arguments->followUp = NULL;
            arguments->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->dog;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M05/Oneliners/GuardToDog/M05_GTD_03FBIOut";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 4:
        next = pFrame->m_pNextVariables;
        idleState = ((sptr)pScriptVariables->idleState);
        vframe->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next)->result;
        if (idleState != 0) {
            *(sptr *)&((ScriptStateChangeArguments *)next)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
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

void M05_M05_Guard_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Guard_UnpackStaticResources(ScriptState *pSS) {
}
