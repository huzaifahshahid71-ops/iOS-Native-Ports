#include "openblood/decompiled.h"
#include "M09_M09_Guard.h"
#include "module-support.h"
#include "M09_M09_Levelcontrol.h"

extern ScriptPerception M09_M09_Guard_savedHitmanPerception;
extern f32 M09_M09_Guard_savedStatic6;
extern f32 M09_M09_Guard_savedStatic7;
extern s8 M09_M09_Guard_savedStatic5;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_UpperBody_Yawn;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern anim M09_M09_Guard_savedAnim_UpperBody_Cough;
extern anim M09_M09_Guard_savedAnim_UpperBody_LookLeftRight;
extern anim M09_M09_Guard_savedAnim_Ambient_02_Smoking;
extern u32 M09_M09_Guard_savedLevelControl;
extern u32 M09_M09_Guard_savedFirstTarget;

const FUNCTIONCONTROLLER M09_M09_Guard_LookAtTargetUnlessInCombat_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_PlaySmokingIdleAnimations_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_LookAtHitmanState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_LookAtHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_LookAtHitmanState_run_fc;
const STATECONTROLLER M09_M09_Guard_LookAtHitmanState;
const FUNCTIONCONTROLLER M09_M09_Guard_MockHitmanInSuit_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_root_run_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_WarnHitmanState_run_fc;
const STATECONTROLLER M09_M09_Guard_WarnHitmanState;
const FUNCTIONCONTROLLER M09_M09_Guard_SpeakWarningLine_fc;
const STATECONTROLLER M09_M09_Guard_root;
const FUNCTIONCONTROLLER M09_M09_Guard_SetIdleState_fc;
const FUNCTIONCONTROLLER M09_M09_Guard_IdleAnimationState_run_fc;
const STATECONTROLLER M09_M09_Guard_IdleAnimationState;
f32 M09_M09_Guard_LookAtTargetUnlessInCombat(ScriptState *pSS);
f32 M09_M09_Guard_root_enter(ScriptState *pSS);
void M09_M09_Guard_Imports(ScriptState *pSS);
f32 M09_M09_Guard_PlaySmokingIdleAnimations(ScriptState *pSS);
f32 M09_M09_Guard_LookAtHitmanState_enter(ScriptState *pSS);
f32 M09_M09_Guard_LookAtHitmanState_destroy(ScriptState *pSS);
f32 M09_M09_Guard_LookAtHitmanState_run(ScriptState *pSS);
void M09_M09_Guard_on_m09_stoplookat(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guard_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guard_MockHitmanInSuit(ScriptState *pSS);
f32 M09_M09_Guard_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M09_M09_Guard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guard_root_run(ScriptState *pSS);
void M09_M09_Guard_WarnHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guard_WarnHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guard_WarnHitmanState_run(ScriptState *pSS);
f32 M09_M09_Guard_SpeakWarningLine(ScriptState *pSS);
void M09_M09_Guard_StaticImports(ScriptState *pSS);
void M09_M09_Guard_Initialize(void);
f32 M09_M09_Guard_SetIdleState(ScriptState *pSS);
f32 M09_M09_Guard_IdleAnimationState_run(ScriptState *pSS);
void M09_M09_Guard_UnpackResources(ScriptState *pSS);
void M09_M09_Guard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Guard_functions[] = {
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
    &M09_M09_Guard_AdjustFinalPerceptionLevel_fc,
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
    &M09_M09_Guard_PlaySmokingIdleAnimations_fc,
    &M09_M09_Guard_SpeakWarningLine_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Guard_virtual_states[] = {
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
    &M09_M09_Guard_WarnHitmanState,
};
static unsigned short M09_M09_Guard_LookAtTargetUnlessInCombat_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M09_M09_Guard_LookAtTargetUnlessInCombat_Frame, sendResult), SC_MEMBER_END(M09_M09_Guard_LookAtTargetUnlessInCombat_Frame, sendResult), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Guard_LookAtTargetUnlessInCombat_Frame, message), SC_MEMBER_END(M09_M09_Guard_LookAtTargetUnlessInCombat_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Guard_LookAtTargetUnlessInCombat_fc = { M09_M09_Guard_LookAtTargetUnlessInCombat, sizeof(M09_M09_Guard_LookAtTargetUnlessInCombat_Frame), SC_LOCALS_SIZE(M09_M09_Guard_LookAtTargetUnlessInCombat_Frame, sendResult), M09_M09_Guard_LookAtTargetUnlessInCombat_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Guard_root_enter_fc = { M09_M09_Guard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_PlaySmokingIdleAnimations_fc = { M09_M09_Guard_PlaySmokingIdleAnimations, sizeof(M09_M09_Guard_PlaySmokingIdleAnimations_Frame), SC_LOCALS_SIZE(M09_M09_Guard_PlaySmokingIdleAnimations_Frame, coughAnim), 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_LookAtHitmanState_enter_fc = { M09_M09_Guard_LookAtHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_LookAtHitmanState_destroy_fc = { M09_M09_Guard_LookAtHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_LookAtHitmanState_run_fc = { M09_M09_Guard_LookAtHitmanState_run, sizeof(M09_M09_Guard_LookAtHitmanState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guard_LookAtHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_MockHitmanInSuit_fc = { M09_M09_Guard_MockHitmanInSuit, sizeof(M09_M09_Guard_MockHitmanInSuit_Frame), SC_LOCALS_SIZE(M09_M09_Guard_MockHitmanInSuit_Frame, firstMockResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_AdjustFinalPerceptionLevel_fc = { M09_M09_Guard_AdjustFinalPerceptionLevel, sizeof(M09_M09_Guard_AdjustFinalPerceptionLevel_Frame), SC_LOCALS_SIZE(M09_M09_Guard_AdjustFinalPerceptionLevel_Frame, flagsMask), 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_root_run_fc = { M09_M09_Guard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_WarnHitmanState_run_fc = { M09_M09_Guard_WarnHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guard_SpeakWarningLine_fc = { M09_M09_Guard_SpeakWarningLine, sizeof(M09_M09_Guard_SpeakWarningLine_Frame), SC_LOCALS_SIZE(M09_M09_Guard_SpeakWarningLine_Frame, facingFlags), 0 };
static unsigned short M09_M09_Guard_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M09_M09_Guard_SetIdleState_Frame, newIdleState), SC_MEMBER_END(M09_M09_Guard_SetIdleState_Frame, newIdleState), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Guard_SetIdleState_fc = { M09_M09_Guard_SetIdleState, sizeof(M09_M09_Guard_SetIdleState_Frame), 0, M09_M09_Guard_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Guard_IdleAnimationState_run_fc = { M09_M09_Guard_IdleAnimationState_run, sizeof(M09_M09_Guard_IdleAnimationState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guard_IdleAnimationState_run_Frame, cycleCount), 0 };
static unsigned short M09_M09_Guard_root_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M09_M09_Guard_Variables, lookAtResult), SC_MEMBER_END(M09_M09_Guard_Variables, lookAtResult), FIXUP_END };
const STATECONTROLLER M09_M09_Guard_root = { &M09_M09_Guard_root_run_fc, &M09_M09_Guard_root_enter_fc, 0, 0, M09_M09_Guard_functions, 1, 6, &Alllevels_Guard_root, M09_M09_Guard_root_strings };
const STATECONTROLLER M09_M09_Guard_LookAtHitmanState = { &M09_M09_Guard_LookAtHitmanState_run_fc, &M09_M09_Guard_LookAtHitmanState_enter_fc, &M09_M09_Guard_LookAtHitmanState_destroy_fc, 0, M09_M09_Guard_functions, 2, 6, &M09_M09_Guard_root, 0 };
const STATECONTROLLER M09_M09_Guard_WarnHitmanState = { &M09_M09_Guard_WarnHitmanState_run_fc, 0, 0, M09_M09_Guard_WarnHitmanState_messages, M09_M09_Guard_functions, 2, 6, &M09_M09_Guard_root, 0 };
const STATECONTROLLER M09_M09_Guard_IdleAnimationState = { &M09_M09_Guard_IdleAnimationState_run_fc, 0, 0, 0, M09_M09_Guard_functions, 2, 6, &M09_M09_Guard_root, 0 };
static const SCRIPTIMPORT M09_M09_Guard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
extern anim M09_M09_Guard_savedAnim_Ambient_02_Smoking;
extern anim M09_M09_Guard_savedAnim_UpperBody_Cough;
extern anim M09_M09_Guard_savedAnim_UpperBody_LookLeftRight;
extern u32 M09_M09_Guard_savedFirstTarget;
extern u32 M09_M09_Guard_savedLevelControl;
static const SAVEGAMESTATICS M09_M09_Guard_statics[] = { { SGST_RAW, sizeof(M09_M09_Guard_savedAnim_Ambient_02_Smoking), &M09_M09_Guard_savedAnim_Ambient_02_Smoking }, { SGST_RAW, sizeof(M09_M09_Guard_savedAnim_UpperBody_Cough), &M09_M09_Guard_savedAnim_UpperBody_Cough }, { SGST_RAW, sizeof(M09_M09_Guard_savedAnim_UpperBody_LookLeftRight), &M09_M09_Guard_savedAnim_UpperBody_LookLeftRight }, { SGST_RAW, sizeof(M09_M09_Guard_savedFirstTarget), &M09_M09_Guard_savedFirstTarget }, { SGST_RAW, sizeof(M09_M09_Guard_savedLevelControl), &M09_M09_Guard_savedLevelControl }, { SGST_RAW, sizeof(M09_M09_Guard_savedStatic5), &M09_M09_Guard_savedStatic5 }, { SGST_RAW, sizeof(M09_M09_Guard_savedStatic6), &M09_M09_Guard_savedStatic6 }, { SGST_RAW, sizeof(M09_M09_Guard_savedStatic7), &M09_M09_Guard_savedStatic7 }, { SGST_RAW, sizeof(M09_M09_Guard_savedHitmanPerception), &M09_M09_Guard_savedHitmanPerception }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Guard = {
    "M09_M09_Guard",
    sizeof(M09_M09_Guard_Variables),
    sizeof(M09_M09_Guard_StateVariables),
    &M09_M09_Guard_root,
    &__ob_script_Alllevels_Guard,
    M09_M09_Guard_virtual_states,
    M09_M09_Guard_ProcessMessage,
    M09_M09_Guard_Initialize,
    M09_M09_Guard_statics,
    M09_M09_Guard_Imports,
    M09_M09_Guard_StaticImports,
    M09_M09_Guard_UnpackResources,
    M09_M09_Guard_UnpackStaticResources,
    M09_M09_Guard_properties
};

f32 M09_M09_Guard_LookAtTargetUnlessInCombat(ScriptState *pSS) {
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame *next;
    LocalVarEntry *pFrame;
    M09_M09_Guard_LookAtTargetUnlessInCombat_Frame *frame;
    volatile M09_M09_Guard_LookAtTargetUnlessInCombat_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guard_LookAtTargetUnlessInCombat_Frame *)pFrame;
    vframe = (volatile M09_M09_Guard_LookAtTargetUnlessInCombat_Frame *)pFrame;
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
        if (pScriptVariables->lookAtResult == 0) {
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
        pScriptVariables->lookAtResult = (sptr)vframe->sendResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Guard_root_enter_Frame Alllevels_Guard_root_enter;
    M09_M09_Guard_PlaySmokingIdleAnimations_Frame M09_M09_Guard_PlaySmokingIdleAnimations;
} M09_M09_Guard_root_enter_Children;

f32 M09_M09_Guard_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 beforeFirstTarget[SC_MEMBER_OFFSET(M09_M09_Levelcontrol_Variables, firstTarget)];
        ScriptReference firstTarget;
    } M09LevelControlVariables;
    enum { DefaultResponse = 3 };
    REF *const levelControl = (REF *)&M09_M09_Guard_savedLevelControl;
    ScriptReference *const levelFirstTarget = (ScriptReference *)&M09_M09_Guard_savedFirstTarget;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Guard_Variables *variables = pSS->m_pScriptVariables;
    ScriptState *levelControlState;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M09_M09_Guard_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guard_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->warningLevel = 0;
        variables->lookAtResult = 0;
        variables->lastTrespassTime = 0.0f;
        variables->trespassCount = 0;
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Guard_PlaySmokingIdleAnimations_fc);
        return SC_CONTINUE;
    case 3:
        if (*levelControl == 0) {
            *levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m09.m09_levelcontrol");
        }
        levelControlState = SF.GetAlienScriptState(*levelControl);
        if (levelControlState == NULL) {
            return SC_TERMINATE;
        }
        *levelFirstTarget = ((M09LevelControlVariables *)levelControlState->m_pScriptVariables)->firstTarget;
        variables->impactLevel = DefaultResponse;
        variables->shotLevel = DefaultResponse;
        variables->silentShotLevel = DefaultResponse;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Guard_Imports(ScriptState *pSS) {
    Alllevels_Guard_Imports(pSS);
}

f32 M09_M09_Guard_PlaySmokingIdleAnimations(ScriptState *pSS) {
    Alllevels_Basefunc_ResolveAnimationId_Frame *next;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next2;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next3;
    LocalVarEntry *pFrame;
    volatile M09_M09_Guard_PlaySmokingIdleAnimations_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M09_M09_Guard_PlaySmokingIdleAnimations_Frame *)pFrame;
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
        next3->name = "/Ambient_02/Smoking";
        next3->currentClip = M09_M09_Guard_savedAnim_Ambient_02_Smoking;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next->name = "/UpperBody/Cough";
        vframe->smokingAnim = (u16)next->result;
        M09_M09_Guard_savedAnim_Ambient_02_Smoking = vframe->smokingAnim;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Guard_savedAnim_UpperBody_Cough;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next2->name = "/UpperBody/LookLeftRight";
        vframe->coughAnim = next2->result;
        M09_M09_Guard_savedAnim_UpperBody_Cough = vframe->coughAnim;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M09_M09_Guard_savedAnim_UpperBody_LookLeftRight;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 4:
        vframe->lookLeftRightAnim = ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->result;
        M09_M09_Guard_savedAnim_UpperBody_LookLeftRight = vframe->lookLeftRightAnim;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Guard_LookAtHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guard_Variables *pScriptVariables;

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

f32 M09_M09_Guard_LookAtHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guard_Variables *pScriptVariables;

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
} M09_M09_Guard_LookAtHitmanState_run_Children;

f32 M09_M09_Guard_LookAtHitmanState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Guard_LookAtHitmanState_run_Frame *frame;
    volatile M09_M09_Guard_LookAtHitmanState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Guard_LookAtHitmanState_run_Children);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guard_LookAtHitmanState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Guard_LookAtHitmanState_run_Frame *)pFrame;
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

void M09_M09_Guard_on_m09_stoplookat(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Guard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
    pScriptVariables->lookAtResult = 0;
}

typedef union {
    M09_M09_Guard_LookAtTargetUnlessInCombat_Frame M09_M09_Guard_LookAtTargetUnlessInCombat;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Guard_on_perception_Children;

void M09_M09_Guard_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    struct GuardVars {
        u8 pad_000[0x68];
        u32 alertLevel;
        u8 pad_06C[0x270];
        s8 gunshotWarningCount;
        u8 trespassCount;
        u8 pad_2DE[2];
        f32 lastTrespassTime;
    };
    struct LevelControlVars {
        u8 pad_00[4];
        ScriptFlagWord flags;
    };
    struct InvestigateTargetArgs {
        LocalVarEntry header;
        volatile REF target;
    };
    typedef char check_guard_0a0f44_layout[(sizeof(void *) != 4 || (sizeof(struct GuardVars) == 0x2E4 && sizeof(struct LevelControlVars) == 0x8 && sizeof(struct InvestigateTargetArgs) == 0x18)) ? 1 : -1];

    enum {
        PERC_WeaponA = 0x13,
        PERC_Trespass = 0x15,
        PERC_WeaponB = 0x19,
        PERC_SubtypeAlert = 0xB
    };

    M09_M09_Guard_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(M09_M09_Guard_on_perception_Children));
    s32 percType;

    if (callFrame == NULL) {
        ZDebugBreak();
    }
    percType = perception->type;
    if (percType == PERC_WeaponA || percType == PERC_WeaponB) {
        REF source;
        if (ScriptImports.Fightcontroller__Iscombathappening()) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                void (*fn)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                pSS->m_pMessageHandler = handler->m_pParentCreator;
                if (fn != NULL) {
                    fn(pSS, msg, pData);
                    break;
                }
            }
        }
        source = perception->source;
        if (source == Alllevels_Perceptionconverter_savedHitman) {
            v3 hitmanPos;
            ScriptImports.Scene__Getobjectposition(&hitmanPos, source);
            if (!(1000.0f < hitmanPos.y)) {
                ScriptState *levelCtrlState;
                M09_M09_Guard_savedHitmanPerception = *perception;
                levelCtrlState = SF.GetAlienScriptState(M09_M09_Guard_savedLevelControl);
                if (levelCtrlState == NULL) {
                    SF.Sleep(-2.0f);
                    return;
                }
                if (ScriptImports.Scene__Getisinoutsidelocation(pSS->m_rThis) == 0 &&
                    ScriptImports.Silevelcontrol__Ishitmaninoutsidelocation() == 0 &&
                    !((const struct LevelControlVars *)levelCtrlState->m_pScriptVariables)->flags.bits.b7) {
                    while (pSS->m_pMessageHandler != NULL) {
                        const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                        void (*fn)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                        pSS->m_pMessageHandler = handler->m_pParentCreator;
                        if (fn != NULL) {
                            fn(pSS, msg, pData);
                            break;
                        }
                    }
                } else if (perception->distance < 1500.0f) {
                    if (ScriptImports.Engine__Gettime() - vars->lastTrespassTime < 3.0f) {
                        vars->trespassCount++;
                    } else {
                        vars->trespassCount = 0;
                    }
                    vars->lastTrespassTime = ScriptImports.Engine__Gettime();
                    if (perception->distance < 200.0f) {
                        if ((vars->perception.level) < 3U &&
                            3.0f < ScriptImports.Engine__Gettime() - M09_M09_Guard_savedStatic7) {
                            M09_M09_Guard_savedStatic7 = ScriptImports.Engine__Gettime();
                            ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Guard_WarnHitmanState;
                            __ob_rt_call_state(pSS, callFrame, 3, &__ob_rt_change_state);
                        }
                    } else if ((vars->perception.level) < 2U) {
                        if ((s8)vars->trespassCount >= 3) {
                            ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Guard_LookAtHitmanState;
                            __ob_rt_call_state(pSS, callFrame, 4, &__ob_rt_change_state);
                        } else {
                            ((volatile M09_M09_Guard_LookAtTargetUnlessInCombat_Frame *)callFrame)->target =
                                Alllevels_Perceptionconverter_savedHitman;
                            __ob_rt_call_any(pSS, callFrame, 5, &M09_M09_Guard_LookAtTargetUnlessInCombat_fc);
                        }
                    }
                }
            }
        } else {
            ((volatile M09_M09_Guard_LookAtTargetUnlessInCombat_Frame *)callFrame)->target = source;
            __ob_rt_call_any(pSS, callFrame, 6, &M09_M09_Guard_LookAtTargetUnlessInCombat_fc);
        }
    } else if (percType == PERC_Trespass) {
        ScriptState *levelCtrlState;
        if (ScriptImports.Fightcontroller__Iscombathappening()) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                void (*fn)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                pSS->m_pMessageHandler = handler->m_pParentCreator;
                if (fn != NULL) {
                    fn(pSS, msg, pData);
                    break;
                }
            }
        } else {
            levelCtrlState = SF.GetAlienScriptState(M09_M09_Guard_savedLevelControl);
            if (levelCtrlState == NULL) {
                SF.Sleep(-2.0f);
                return;
            }
            if (ScriptImports.Scene__Getisinoutsidelocation(pSS->m_rThis) == 0 &&
                ScriptImports.Scene__Getisinoutsidelocation(M09_M09_Guard_savedHitmanPerception.source) == 0 &&
                ScriptImports.Silevelcontrol__Ishitmaninoutsidelocation() == 0 &&
                !((const struct LevelControlVars *)levelCtrlState->m_pScriptVariables)->flags.bits.b7) {
                while (pSS->m_pMessageHandler != NULL) {
                    const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                    void (*fn)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                    pSS->m_pMessageHandler = handler->m_pParentCreator;
                    if (fn != NULL) {
                        fn(pSS, msg, pData);
                        break;
                    }
                }
            } else if (perception->distance < 500.0f) {
                levelCtrlState = SF.GetAlienScriptState(M09_M09_Guard_savedLevelControl);
                if (levelCtrlState == NULL) {
                    SF.Sleep(-2.0f);
                    return;
                }
                if (perception->distance < 200.0f ||
                    (ScriptImports.Scene__Getisinoutsidelocation(perception->source) == 0 &&
                        ScriptImports.Silevelcontrol__Ishitmaninoutsidelocation() == 0 &&
                        !((const struct LevelControlVars *)levelCtrlState->m_pScriptVariables)->flags.bits.b7)) {
                    if (ScriptImports.Engine__Gettime() - M09_M09_Guard_savedHitmanPerception.time < 5.0f) {
                        if ((vars->perception.level) < 3U &&
                            3.0f < ScriptImports.Engine__Gettime() - M09_M09_Guard_savedStatic7) {
                            M09_M09_Guard_savedStatic7 = ScriptImports.Engine__Gettime();
                            ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Guard_WarnHitmanState;
                            __ob_rt_call_state(pSS, callFrame, 7, &__ob_rt_change_state);
                        }
                    } else {
                        vars->warningLevel = 0;
                    }
                    if ((vars->perception.level) < 2U) {
                        ((volatile M09_M09_Guard_LookAtTargetUnlessInCombat_Frame *)callFrame)->target = perception->source;
                        __ob_rt_call_any(pSS, callFrame, 8, &M09_M09_Guard_LookAtTargetUnlessInCombat_fc);
                    }
                }
            }
        }
    } else if ((percType == ePerceptionType_TargetVisible || percType == ePerceptionType_HitmanVisible) && perception->info == PERC_SubtypeAlert) {
        if ((vars->perception.level) >= 3U) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                void (*fn)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
                pSS->m_pMessageHandler = handler->m_pParentCreator;
                if (fn != NULL) {
                    fn(pSS, msg, pData);
                    break;
                }
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
            void (*fn)(ScriptState *, ZMSG, void *) = handler->ProcessMessage;
            pSS->m_pMessageHandler = handler->m_pParentCreator;
            if (fn != NULL) {
                fn(pSS, msg, pData);
                break;
            }
        }
    }

    SF.Free(callFrame);
}

typedef union {
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M09_M09_Guard_LookAtTargetUnlessInCombat_Frame M09_M09_Guard_LookAtTargetUnlessInCombat;
} M09_M09_Guard_MockHitmanInSuit_Children;

f32 M09_M09_Guard_MockHitmanInSuit(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Levelcontrol_Variables, listeners)];
        u32 flags;
    } M09LevelControlVariables;
    typedef struct {
        LocalVarEntry header;
        s32 firstMockResult;
        s32 secondMockResult;
        s32 thirdMockResult;
        volatile f32 timeSinceLastMock;
    } MockFrame;
    typedef char check_mock_frame[(sizeof(void *) != 4 || sizeof(MockFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } OneLinerArguments;
    enum { HitmanInSuit = 1 << 9 };
    REF *const levelControl = (REF *)&M09_M09_Guard_savedLevelControl;
    f32 *const lastMockTime = &M09_M09_Guard_savedStatic6;
#define mockCount M09_M09_Guard_savedStatic5
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    MockFrame *frame = (MockFrame *)pFrame;
    ScriptState *levelControlState;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M09_M09_Guard_MockHitmanInSuit_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guard_MockHitmanInSuit_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        levelControlState = SF.GetAlienScriptState(*levelControl);
        if (levelControlState == NULL) {
            return SC_TERMINATE;
        }
        if (!(((M09LevelControlVariables *)levelControlState->m_pScriptVariables)->flags & HitmanInSuit)) {
            break;
        }
        frame->timeSinceLastMock = ScriptImports.Engine__Gettime() - *lastMockTime;
        if ((s8)mockCount < 3 && 20.0f < frame->timeSinceLastMock) {
            *lastMockTime = ScriptImports.Engine__Gettime();
            ((LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call_any(pSS, pFrame, 2, &M09_M09_Guard_LookAtTargetUnlessInCombat_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        switch (mockCount) {
        case 0:
            ((OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M09/Oneliners/RednecksMockHMSuit/M09_RMHMS_01WGM";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 1:
            ((OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M09/Oneliners/RednecksMockHMSuit/M09_RMHMS_02WGM";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ((OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M09/Oneliners/RednecksMockHMSuit/M09_RMHMS_03WGM";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
mocked:
        mockCount++;
        break;
    case 3:
        frame->firstMockResult = ((OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto mocked;
    case 4:
        frame->secondMockResult = ((OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto mocked;
    case 5:
        frame->thirdMockResult = ((OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto mocked;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
#undef mockCount
}

f32 M09_M09_Guard_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guard_AdjustFinalPerceptionLevel_Frame *frame;
    volatile M09_M09_Guard_AdjustFinalPerceptionLevel_Frame *vframe;
    LocalVarEntry *child;
    u32 perceptionLevel;
    M09_M09_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guard_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (volatile M09_M09_Guard_AdjustFinalPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Guard_MockHitmanInSuit_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guard_MockHitmanInSuit_Frame);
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
                    __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guard_MockHitmanInSuit_fc);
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

void M09_M09_Guard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M09_M09_Guard_on_perception(pSS, msg, pData);
        return;
    case MSG_m09_stoplookat:
        M09_M09_Guard_on_m09_stoplookat(pSS, msg, pData);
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

f32 M09_M09_Guard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Guard_root_enter_fc);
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

void M09_M09_Guard_WarnHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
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

void M09_M09_Guard_WarnHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M09_M09_Guard_WarnHitmanState_on_perception(pSS, msg, pData);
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

f32 M09_M09_Guard_WarnHitmanState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Guard_SpeakWarningLine_Frame);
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guard_SpeakWarningLine_fc);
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
} M09_M09_Guard_SpeakWarningLine_Children;

f32 M09_M09_Guard_SpeakWarningLine(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 facingFlags;
        u8 padding[3];
        volatile s32 secondLineResult;
        volatile s32 thirdLineResult;
        f32 lineRoll;
    } WarningFrame;
    typedef char check_warning_frame[(sizeof(void *) != 4 || sizeof(WarningFrame) == 0x24) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quick : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } FaceArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } OneLinerArguments;
    typedef volatile struct {
        LocalVarEntry header;
        u8 waitForAction : 1;
        u8 : 7;
    } PullWeaponArguments;
    enum { FacedHitman = 1 << 0 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Guard_Variables *variables = pSS->m_pScriptVariables;
    WarningFrame *frame = (WarningFrame *)pFrame;
    volatile WarningFrame *vframe = (volatile WarningFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(M09_M09_Guard_SpeakWarningLine_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guard_SpeakWarningLine_Children);
        pFrame->m_lExitFunctionIndex = 7;
    }
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ((FaceArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((FaceArguments *)pFrame->m_pNextVariables)->quick = 1;
        ((FaceArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->facingFlags = (frame->facingFlags & ~FacedHitman) | ((FaceArguments *)pFrame->m_pNextVariables)->turned;
        switch (++variables->warningLevel) {
        case 1:
            frame->lineRoll = ScriptImports.Engine__Random();
            if (vframe->lineRoll < 0.5f) {
                ((OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_02WGM";
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_03WGM";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M09/Oneliners/RedNeckWarningLevel2/M09_RNWS2_02WGM");
            if (ScriptImports.Zhm3Actor__Getweapon(pSS->m_rThis) != 0) {
                ((PullWeaponArguments *)pFrame->m_pNextVariables)->waitForAction = 1;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_DrawWeapon_fc);
                return SC_CONTINUE;
            }
            break;
        default:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_01WGM");
            {
                volatile ScriptPerceptionArguments *args = (volatile ScriptPerceptionArguments *)pFrame->m_pNextVariables;
                args->type = ePerceptionType_HitmanVisible;
                args->level = eInterestlevel_Threatening;
                args->source = Alllevels_Perceptionconverter_savedHitman;
                args->info = ePerceptionInfo_NONE;
            }
            __ob_rt_call(pSS, pFrame, 6, &SendPerception_fc);
            return SC_CONTINUE;
        }
    case 5:
    case 6:
wait:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        break;
    case 3:
        frame->secondLineResult = ((OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto wait;
    case 4:
        frame->thirdLineResult = ((OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto wait;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Guard_StaticImports(ScriptState *pSS) {
}

void M09_M09_Guard_Initialize(void) {
    M09_M09_Guard_savedAnim_Ambient_02_Smoking = 0;
    M09_M09_Guard_savedStatic6 = -99.0f;
    M09_M09_Guard_savedAnim_UpperBody_Cough = 0;
    M09_M09_Guard_savedAnim_UpperBody_LookLeftRight = 0;
    M09_M09_Guard_savedFirstTarget = 0;
    M09_M09_Guard_savedLevelControl = 0;
    M09_M09_Guard_savedStatic5 = 0;
    M09_M09_Guard_savedStatic7 = 0.0f;
}

f32 M09_M09_Guard_SetIdleState(ScriptState *pSS) {
    enum { EnterIdle = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Guard_Variables *variables = pSS->m_pScriptVariables;
    M09_M09_Guard_SetIdleState_Frame *arguments = (M09_M09_Guard_SetIdleState_Frame *)pFrame;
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
        pSS->m_Flags |= SC_KEEP_RUNNING;
        variables->idleState = arguments->newIdleState;
        if (variables->perception.level < eInterestlevel_Threatening) {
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

f32 M09_M09_Guard_IdleAnimationState_run(ScriptState *pSS) {
    struct GuardIdleFrame {
        LocalVarEntry header;
        volatile u8 cycleCount;
        u8 pad_15[3];
        volatile f32 randomRoll;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_guard_s3_layout[(sizeof(void *) != 4 || (sizeof(struct GuardIdleFrame) == 0x1C && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct GuardIdleFrame *frame = (struct GuardIdleFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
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
        frame->cycleCount = 0;
        goto idle_loop;
    case 2:
        goto idle_loop_2;
    case 8:
        goto idle_loop_8;
idle_loop_2:
idle_loop_8:
idle_loop:
        if ((s8)frame->cycleCount < 3) {
            frame->randomRoll = ScriptImports.Engine__Random();
            if (frame->randomRoll < 0.4f) {
                if (frame->randomRoll < 0.3f) {
                    volatile struct PlayAnimArgs *animArgs =
                        (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = M09_M09_Guard_savedAnim_UpperBody_LookLeftRight;
                    animArgs->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
                {
                    volatile struct PlayAnimArgs *animArgs =
                        (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = Alllevels_Human_savedAnim_UpperBody_Yawn;
                    animArgs->mode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            } else {
                if (frame->randomRoll < 0.6f) {
                    volatile struct PlayAnimArgs *animArgs =
                        (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = M09_M09_Guard_savedAnim_UpperBody_Cough;
                    animArgs->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
                {
                    volatile struct PlayAnimArgs *animArgs =
                        (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = M09_M09_Guard_savedAnim_Ambient_02_Smoking;
                    animArgs->mode = ANIMCON_StopMatching;
                }
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 3:
        goto next_cycle_3;
    case 4:
        goto next_cycle_4;
    case 5:
        goto next_cycle_5;
    case 6:
    case 7:
        goto next_cycle_67;
next_cycle_3:
next_cycle_4:
next_cycle_5:
next_cycle_67:
        frame->cycleCount = frame->cycleCount + 1;
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
        goto idle_loop;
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

void M09_M09_Guard_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Guard_UnpackStaticResources(ScriptState *pSS) {
}
