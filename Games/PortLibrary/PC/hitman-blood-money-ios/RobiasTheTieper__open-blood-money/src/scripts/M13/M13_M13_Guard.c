#include "openblood/decompiled.h"
#include "payloads.h"
#include "M13_M13_Guard.h"
#include "module-support.h"

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 direction;
    s32 leftResult;
    s32 rightResult;
    s32 strafeStatus;
} M13_M13_Guard_PlayStrafeAnimation_Args;
typedef char check_m13_m13_guard_playstrafeanimation_args[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_PlayStrafeAnimation_Args) == 0x28) ? 1 : -1];

extern f32 M13_M13_Guard_savedStatic0;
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
extern const STATECONTROLLER Alllevels_Human_HuntTargetState;
extern const STATECONTROLLER Alllevels_Human_AttackTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MakeActorVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SaveInterruptedState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_UpdateAimCooldownByWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartEatingBites_fc;
extern const STATECONTROLLER Alllevels_Human_ConsumeItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayWaitingIdle_fc;
extern const STATECONTROLLER Alllevels_Human_DropRightHandItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayScaredStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayTenseStandAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsVisualPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Movement_Run_Barrelroll;
extern anim Alllevels_Human_savedAnim_Movement_Walk_Left;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u32 M13_M13_Guard_savedBombTarget;
extern u32 M13_M13_Guard_savedThrownBomb;
extern u32 M13_M13_Guard_savedHitmanZoneList;
extern u32 M13_M13_Guard_savedGuardPosts;
extern u32 M13_M13_Guard_savedWaitingGuardCount;
extern u32 M13_M13_Guard_savedGuardPostCount;
extern u32 M13_M13_Guard_savedPostingGuardCount;

const FUNCTIONCONTROLLER M13_M13_Guard_IsTargetWithinAimAngle_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_GuardPostState_enter_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_GuardPostState_destroy_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_AimFromCoverState_enter_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_AimFromCoverState_destroy_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_AimFromCoverState_run_fc;
const STATECONTROLLER M13_M13_Guard_AimFromCoverState;
const FUNCTIONCONTROLLER M13_M13_Guard_GuardPostState_run_fc;
const STATECONTROLLER M13_M13_Guard_GuardPostState;
const FUNCTIONCONTROLLER M13_M13_Guard_SearchZoneListsForHitman_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_CheckHitmanInAmbushZone_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_SearchForHitmanState_enter_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_SearchForHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_SearchForHitmanState_run_fc;
const STATECONTROLLER M13_M13_Guard_SearchForHitmanState;
const FUNCTIONCONTROLLER M13_M13_Guard_PullBombFromPocket_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_root_enter_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_PlayStrafeAnimation_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_PlayBarrelRollAnimation_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_ReactToBombThrownState_run_fc;
const STATECONTROLLER M13_M13_Guard_ReactToBombThrownState;
const FUNCTIONCONTROLLER M13_M13_Guard_PickRandomObjectFromList_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_F121_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_IsObjectInsideZoneBox_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_IsPositionInsideBox_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_root_run_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_RemoveShatteredObjectFromList_fc;
const STATECONTROLLER M13_M13_Guard_root;
const FUNCTIONCONTROLLER M13_M13_Guard_StartHuntingTarget_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_StartNotorietyResponseState_run_fc;
const STATECONTROLLER M13_M13_Guard_StartNotorietyResponseState;
const FUNCTIONCONTROLLER M13_M13_Guard_ThrowBombState_enter_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_ThrowBombState_run_fc;
const STATECONTROLLER M13_M13_Guard_ThrowBombState;
const FUNCTIONCONTROLLER M13_M13_Guard_ThrowBombAtTarget_fc;
const FUNCTIONCONTROLLER M13_M13_Guard_TurnAndStrafeLeft_fc;
f32 M13_M13_Guard_IsTargetWithinAimAngle(ScriptState *pSS);
f32 M13_M13_Guard_GuardPostState_enter(ScriptState *pSS);
f32 M13_M13_Guard_GuardPostState_destroy(ScriptState *pSS);
f32 M13_M13_Guard_AimFromCoverState_enter(ScriptState *pSS);
f32 M13_M13_Guard_AimFromCoverState_destroy(ScriptState *pSS);
f32 M13_M13_Guard_AimFromCoverState_run(ScriptState *pSS);
f32 M13_M13_Guard_GuardPostState_run(ScriptState *pSS);
f32 M13_M13_Guard_SearchZoneListsForHitman(ScriptState *pSS);
f32 M13_M13_Guard_CheckHitmanInAmbushZone(ScriptState *pSS);
f32 M13_M13_Guard_SearchForHitmanState_enter(ScriptState *pSS);
f32 M13_M13_Guard_SearchForHitmanState_destroy(ScriptState *pSS);
void M13_M13_Guard_SearchForHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M13_M13_Guard_SearchForHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_M13_Guard_SearchForHitmanState_run(ScriptState *pSS);
f32 M13_M13_Guard_PullBombFromPocket(ScriptState *pSS);
f32 M13_M13_Guard_root_enter(ScriptState *pSS);
f32 M13_M13_Guard_PlayStrafeAnimation(ScriptState *pSS);
f32 M13_M13_Guard_PlayBarrelRollAnimation(ScriptState *pSS);
void M13_M13_Guard_ReactToBombThrownState_on_pathnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M13_M13_Guard_ReactToBombThrownState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_M13_Guard_ReactToBombThrownState_run(ScriptState *pSS);
f32 M13_M13_Guard_PickRandomObjectFromList(ScriptState *pSS);
f32 M13_M13_Guard_F121(ScriptState *pSS);
void M13_M13_Guard_Imports(ScriptState *pSS);
f32 M13_M13_Guard_IsObjectInsideBox(ScriptState *pSS);
f32 M13_M13_Guard_IsObjectInsideZoneBox(ScriptState *pSS);
f32 M13_M13_Guard_IsPositionInsideBox(ScriptState *pSS);
void M13_M13_Guard_on_bombthrownevent(ScriptState *pSS, ZMSG msg, void *pData);
void M13_M13_Guard_on_hitmanleaveschurch(ScriptState *pSS, ZMSG msg, void *pData);
void M13_M13_Guard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_M13_Guard_root_run(ScriptState *pSS);
f32 M13_M13_Guard_RemoveShatteredObjectFromList(ScriptState *pSS);
void M13_M13_Guard_StaticImports(ScriptState *pSS);
void M13_M13_Guard_Initialize(void);
f32 M13_M13_Guard_StartHuntingTarget(ScriptState *pSS);
f32 M13_M13_Guard_StartNotorietyResponseState_run(ScriptState *pSS);
f32 M13_M13_Guard_ThrowBombState_enter(ScriptState *pSS);
f32 M13_M13_Guard_ThrowBombState_run(ScriptState *pSS);
f32 M13_M13_Guard_ThrowBombAtTarget(ScriptState *pSS);
f32 M13_M13_Guard_TurnAndStrafeLeft(ScriptState *pSS);
void M13_M13_Guard_UnpackResources(ScriptState *pSS);
void M13_M13_Guard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M13_M13_Guard_functions[] = {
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
    &M13_M13_Guard_StartHuntingTarget_fc,
    &M13_M13_Guard_F121_fc,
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
    &M13_M13_Guard_IsPositionInsideBox_fc,
    &M13_M13_Guard_SearchZoneListsForHitman_fc,
    &M13_M13_Guard_RemoveShatteredObjectFromList_fc,
    &M13_M13_Guard_TurnAndStrafeLeft_fc,
    &M13_M13_Guard_PullBombFromPocket_fc,
};
static const STATECONTROLLER *const M13_M13_Guard_virtual_states[] = {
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
    &M13_M13_Guard_SearchForHitmanState,
    &M13_M13_Guard_ThrowBombState,
};
enum {
    VState_AttackTargetState = 8
};
typedef struct {
    LocalVarEntry header;
    u8 found;
    u8 unknown15[2];
    u8 unknown17;
} M13_M13_Guard_StartHuntingTarget_Frame;
const FUNCTIONCONTROLLER M13_M13_Guard_IsTargetWithinAimAngle_fc = { M13_M13_Guard_IsTargetWithinAimAngle, sizeof(M13_M13_Guard_IsTargetWithinAimAngle_Frame), SC_LOCALS_SIZE(M13_M13_Guard_IsTargetWithinAimAngle_Frame, angleToTarget), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_GuardPostState_enter_fc = { M13_M13_Guard_GuardPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_GuardPostState_destroy_fc = { M13_M13_Guard_GuardPostState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_AimFromCoverState_enter_fc = { M13_M13_Guard_AimFromCoverState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_AimFromCoverState_destroy_fc = { M13_M13_Guard_AimFromCoverState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_AimFromCoverState_run_fc = { M13_M13_Guard_AimFromCoverState_run, sizeof(M13_M13_Guard_AimFromCoverState_run_Frame), SC_LOCALS_SIZE(M13_M13_Guard_AimFromCoverState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_GuardPostState_run_fc = { M13_M13_Guard_GuardPostState_run, sizeof(M13_M13_Guard_GuardPostState_run_Frame), SC_LOCALS_SIZE(M13_M13_Guard_GuardPostState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_SearchZoneListsForHitman_fc = { M13_M13_Guard_SearchZoneListsForHitman, sizeof(M13_M13_Guard_SearchZoneListsForHitman_Frame), SC_LOCALS_SIZE(M13_M13_Guard_SearchZoneListsForHitman_Frame, extraFlags), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_CheckHitmanInAmbushZone_fc = { M13_M13_Guard_CheckHitmanInAmbushZone, sizeof(M13_M13_Guard_CheckHitmanInAmbushZone_Frame), SC_LOCALS_SIZE(M13_M13_Guard_CheckHitmanInAmbushZone_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_SearchForHitmanState_enter_fc = { M13_M13_Guard_SearchForHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_SearchForHitmanState_destroy_fc = { M13_M13_Guard_SearchForHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_SearchForHitmanState_run_fc = { M13_M13_Guard_SearchForHitmanState_run, sizeof(M13_M13_Guard_SearchForHitmanState_run_Frame), SC_LOCALS_SIZE(M13_M13_Guard_SearchForHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_PullBombFromPocket_fc = { M13_M13_Guard_PullBombFromPocket, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_root_enter_fc = { M13_M13_Guard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_PlayStrafeAnimation_fc = { M13_M13_Guard_PlayStrafeAnimation, sizeof(M13_M13_Guard_PlayStrafeAnimation_Frame), SC_LOCALS_SIZE(M13_M13_Guard_PlayStrafeAnimation_Frame, leftResult), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_PlayBarrelRollAnimation_fc = { M13_M13_Guard_PlayBarrelRollAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_ReactToBombThrownState_run_fc = { M13_M13_Guard_ReactToBombThrownState_run, sizeof(M13_M13_Guard_ReactToBombThrownState_run_Frame), SC_LOCALS_SIZE(M13_M13_Guard_ReactToBombThrownState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_PickRandomObjectFromList_fc = { M13_M13_Guard_PickRandomObjectFromList, sizeof(M13_M13_Guard_PickRandomObjectFromList_Frame), SC_LOCALS_SIZE(M13_M13_Guard_PickRandomObjectFromList_Frame, count), 0 };
typedef struct {
    LocalVarEntry header;
    u8 frameFlags;
    u8 unknown15[2];
    u8 unknown17[1];
} M13_M13_Guard_F121_Frame;
typedef char check_m13_m13_guard_f121_frame[(sizeof(void *) != 4 || sizeof(M13_M13_Guard_F121_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M13_M13_Guard_F121_fc = { M13_M13_Guard_F121, sizeof(M13_M13_Guard_F121_Frame), SC_LOCALS_SIZE(M13_M13_Guard_F121_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_IsObjectInsideBox_fc = { M13_M13_Guard_IsObjectInsideBox, sizeof(M13_M13_Guard_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M13_M13_Guard_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_IsObjectInsideZoneBox_fc = { M13_M13_Guard_IsObjectInsideZoneBox, sizeof(M13_M13_Guard_IsObjectInsideZoneBox_Frame), SC_LOCALS_SIZE(M13_M13_Guard_IsObjectInsideZoneBox_Frame, unknown1F), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_IsPositionInsideBox_fc = { M13_M13_Guard_IsPositionInsideBox, sizeof(M13_M13_Guard_IsPositionInsideBox_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_root_run_fc = { M13_M13_Guard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_RemoveShatteredObjectFromList_fc = { M13_M13_Guard_RemoveShatteredObjectFromList, sizeof(M13_M13_Guard_RemoveShatteredObjectFromList_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_StartHuntingTarget_fc = { M13_M13_Guard_StartHuntingTarget, sizeof(M13_M13_Guard_StartHuntingTarget_Frame), SC_LOCALS_SIZE(M13_M13_Guard_StartHuntingTarget_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_StartNotorietyResponseState_run_fc = { M13_M13_Guard_StartNotorietyResponseState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_ThrowBombState_enter_fc = { M13_M13_Guard_ThrowBombState_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M13_M13_Guard_ThrowBombState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M13_M13_Guard_ThrowBombState_run_Frame, packet), SC_MEMBER_END(M13_M13_Guard_ThrowBombState_run_Frame, packet.pData), FIXUP_END };
const FUNCTIONCONTROLLER M13_M13_Guard_ThrowBombState_run_fc = { M13_M13_Guard_ThrowBombState_run, sizeof(M13_M13_Guard_ThrowBombState_run_Frame), SC_LOCALS_SIZE(M13_M13_Guard_ThrowBombState_run_Frame, frameFlags), M13_M13_Guard_ThrowBombState_run_fc_strings };
const FUNCTIONCONTROLLER M13_M13_Guard_ThrowBombAtTarget_fc = { M13_M13_Guard_ThrowBombAtTarget, sizeof(M13_M13_Guard_ThrowBombAtTarget_Frame), SC_LOCALS_SIZE(M13_M13_Guard_ThrowBombAtTarget_Frame, detachResult), 0 };
const FUNCTIONCONTROLLER M13_M13_Guard_TurnAndStrafeLeft_fc = { M13_M13_Guard_TurnAndStrafeLeft, sizeof(M13_M13_Guard_TurnAndStrafeLeft_Frame), SC_LOCALS_SIZE(M13_M13_Guard_TurnAndStrafeLeft_Frame, frameFlags), 0 };
const STATECONTROLLER M13_M13_Guard_root = { &M13_M13_Guard_root_run_fc, &M13_M13_Guard_root_enter_fc, 0, 0, M13_M13_Guard_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M13_M13_Guard_AimFromCoverState = { &M13_M13_Guard_AimFromCoverState_run_fc, &M13_M13_Guard_AimFromCoverState_enter_fc, &M13_M13_Guard_AimFromCoverState_destroy_fc, 0, M13_M13_Guard_functions, 3, 6, &M13_M13_Guard_GuardPostState, 0 };
const STATECONTROLLER M13_M13_Guard_GuardPostState = { &M13_M13_Guard_GuardPostState_run_fc, &M13_M13_Guard_GuardPostState_enter_fc, &M13_M13_Guard_GuardPostState_destroy_fc, 0, M13_M13_Guard_functions, 2, 6, &M13_M13_Guard_root, 0 };
const STATECONTROLLER M13_M13_Guard_SearchForHitmanState = { &M13_M13_Guard_SearchForHitmanState_run_fc, &M13_M13_Guard_SearchForHitmanState_enter_fc, &M13_M13_Guard_SearchForHitmanState_destroy_fc, M13_M13_Guard_SearchForHitmanState_messages, M13_M13_Guard_functions, 2, 6, &M13_M13_Guard_root, 0 };
const STATECONTROLLER M13_M13_Guard_ReactToBombThrownState = { &M13_M13_Guard_ReactToBombThrownState_run_fc, 0, 0, M13_M13_Guard_ReactToBombThrownState_messages, M13_M13_Guard_functions, 2, 6, &M13_M13_Guard_root, 0 };
const STATECONTROLLER M13_M13_Guard_StartNotorietyResponseState = { &M13_M13_Guard_StartNotorietyResponseState_run_fc, 0, 0, 0, M13_M13_Guard_functions, 2, 6, &M13_M13_Guard_root, 0 };
const STATECONTROLLER M13_M13_Guard_ThrowBombState = { &M13_M13_Guard_ThrowBombState_run_fc, &M13_M13_Guard_ThrowBombState_enter_fc, 0, 0, M13_M13_Guard_functions, 2, 6, &M13_M13_Guard_root, 0 };
static const SCRIPTIMPORT M13_M13_Guard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u32 M13_M13_Guard_savedHitmanZoneList;
extern u32 M13_M13_Guard_savedGuardPosts;
extern u32 M13_M13_Guard_savedGuardPostCount;
extern u32 M13_M13_Guard_savedWaitingGuardCount;
extern u32 M13_M13_Guard_savedPostingGuardCount;
extern u32 M13_M13_Guard_savedBombTarget;
extern u32 M13_M13_Guard_savedThrownBomb;
static const SAVEGAMESTATICS M13_M13_Guard_statics[] = { { SGST_RAW, sizeof(M13_M13_Guard_savedStatic0), &M13_M13_Guard_savedStatic0 }, { SGST_RAW, sizeof(M13_M13_Guard_savedHitmanZoneList), &M13_M13_Guard_savedHitmanZoneList }, { SGST_RAW, sizeof(M13_M13_Guard_savedGuardPosts), &M13_M13_Guard_savedGuardPosts }, { SGST_RAW, sizeof(M13_M13_Guard_savedGuardPostCount), &M13_M13_Guard_savedGuardPostCount }, { SGST_RAW, sizeof(M13_M13_Guard_savedWaitingGuardCount), &M13_M13_Guard_savedWaitingGuardCount }, { SGST_RAW, sizeof(M13_M13_Guard_savedPostingGuardCount), &M13_M13_Guard_savedPostingGuardCount }, { SGST_RAW, sizeof(M13_M13_Guard_savedBombTarget), &M13_M13_Guard_savedBombTarget }, { SGST_RAW, sizeof(M13_M13_Guard_savedThrownBomb), &M13_M13_Guard_savedThrownBomb }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M13_M13_Guard = {
    "M13_M13_Guard",
    sizeof(M13_M13_Guard_Variables),
    sizeof(M13_M13_Guard_StateVariables),
    &M13_M13_Guard_root,
    &__ob_script_Alllevels_Guard,
    M13_M13_Guard_virtual_states,
    M13_M13_Guard_ProcessMessage,
    M13_M13_Guard_Initialize,
    M13_M13_Guard_statics,
    M13_M13_Guard_Imports,
    M13_M13_Guard_StaticImports,
    M13_M13_Guard_UnpackResources,
    M13_M13_Guard_UnpackStaticResources,
    M13_M13_Guard_properties
};



f32 M13_M13_Guard_IsTargetWithinAimAngle(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 aimTime;
        volatile uptr target;
    } AimArguments;
    typedef char check_aim_arguments[(sizeof(void *) != 4 ||
                                         (SC_MEMBER_OFFSET(AimArguments, aimTime) == 0x14 &&
                                             SC_MEMBER_OFFSET(AimArguments, target) == 0x18))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        f32 angleToTarget;
    } AimCheckFrame;
    typedef char check_aim_frame[(sizeof(void *) != 4 ||
                                     SC_MEMBER_OFFSET(AimCheckFrame, angleToTarget) == 0x14)
            ? 1
            : -1];
    enum { AimingWeapon = 0x8000,
        ChildFrameSize = sizeof(Alllevels_Human_AimWeaponAtObject_Frame) };
    const f32 maximumAimAngle = 80.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    AimCheckFrame *check;
    const M13_M13_Guard_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    check = (AimCheckFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        check->angleToTarget = ScriptImports.Zgeom__Getangletoobject(pSS->m_rThis, variables->target);
        if (((volatile AimCheckFrame *)check)->angleToTarget < 0.0f) {
            check->angleToTarget = -((volatile AimCheckFrame *)check)->angleToTarget;
        }
        if (maximumAimAngle < ((volatile AimCheckFrame *)check)->angleToTarget && (variables->actorFlags & AimingWeapon)) {
            AimArguments *arguments = (AimArguments *)pFrame->m_pNextVariables;
            arguments->target = 0;
            arguments->aimTime = 0.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
            return SC_CONTINUE;
        }
        if (((volatile AimCheckFrame *)check)->angleToTarget < maximumAimAngle && !(variables->actorFlags & AimingWeapon)) {
            AimArguments *arguments = (AimArguments *)pFrame->m_pNextVariables;
            arguments->target = variables->target;
            arguments->aimTime = 0.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
            return SC_CONTINUE;
        }
    case 2:
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.05f;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_GuardPostState_enter(ScriptState *pSS) {
    u32 *const postingGuardCount = &M13_M13_Guard_savedPostingGuardCount;
    LocalVarEntry *pFrame;
    M13_M13_Guard_GuardPostState_Variables *stateVariables;

    pFrame = __ob_rt_frame(pSS);
    stateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        stateVariables->post = 0;
        *postingGuardCount += 1;
    }
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_GuardPostState_destroy(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(Alllevels_Human_AimWeaponAtObject_Frame) };
    u32 *const postingGuardCount = &M13_M13_Guard_savedPostingGuardCount;
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Human_AimWeaponAtObject_Frame *arguments = (volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        arguments->target = 0;
        arguments->duration = 0.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        *postingGuardCount -= 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_AimFromCoverState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_M13_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = eMoveSet_SNEAK;
    }
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_AimFromCoverState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_M13_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = eMoveSet_NORMAL;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M13_M13_Guard_PlayStrafeAnimation_Frame M13_M13_Guard_PlayStrafeAnimation;
    ScriptStateTransitionFrame stateChange;
} M13_M13_Guard_AimFromCoverState_run_Children;

f32 M13_M13_Guard_AimFromCoverState_run(ScriptState *pSS) {
    typedef struct TargetHandle *TargetRef;
    typedef struct {
        u8 beforeTarget[SC_MEMBER_OFFSET(M13_M13_Guard_Variables, target)];
        SC_POINTER_TYPED_WORD(TargetRef) target;
    } GuardState2Variables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        SC_POINTER_SLOT(TargetRef) target;
    } AimAtTargetArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        SC_POINTER_SLOT(TargetRef) target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad16[2];
        f32 timeout;
        SC_POINTER_SLOT(TargetRef) target;
    } FaceTargetArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        FlagBits8 flags;
        u8 pad19[3];
        SC_POINTER_SLOT(TargetRef) waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveWaypointArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const GuardState2Variables *variables = pSS->m_pScriptVariables;
    const M13_M13_Guard_AimFromCoverState_Variables *state = pSS->m_pStateVariables;
    M13_M13_Guard_AimFromCoverState_run_Frame *frame = (M13_M13_Guard_AimFromCoverState_run_Frame *)pFrame;
    volatile M13_M13_Guard_AimFromCoverState_run_Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_M13_Guard_AimFromCoverState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_AimFromCoverState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        REF coverObject;
        vframe->strafeDirection = 0;
        coverObject = state->coverObject;
        vframe->unknown1C = 0;
        if (coverObject != 0 && ScriptImports.Zgeom__Getangletogeomdir(pSS->m_rThis, coverObject) > 0.0f) {
            vframe->strafeDirection = 1;
        }
        ((volatile AimAtTargetArguments *)pFrame->m_pNextVariables)->target = variables->target;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile LookAtArguments *lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
        lookArgs->target = variables->target;
        lookArgs->mode = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 4:
    case 5:
strafe_loop:
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            goto enter_combat;
        }
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6: {
        SC_POINTER_TYPED_WORD(TargetRef) target = variables->target;
        volatile FaceTargetArguments *faceArgs = (volatile FaceTargetArguments *)pFrame->m_pNextVariables;
        faceArgs->target = target;
        faceArgs->flags.b0 = 1;
        ((volatile FaceTargetArguments *)vframe->header.m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 7:
        vframe->faceTargetResult = ((const FaceTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        ((volatile M13_M13_Guard_PlayStrafeAnimation_Args *)pFrame->m_pNextVariables)->direction = vframe->strafeDirection;
        __ob_rt_call(pSS, pFrame, 8, &M13_M13_Guard_PlayStrafeAnimation_fc);
        return SC_CONTINUE;
    case 8:
        vframe->strafeResult = ((volatile M13_M13_Guard_PlayStrafeAnimation_Args *)pFrame->m_pNextVariables)->result;
        if (vframe->strafeResult == 0) {
            frame->stopDistance = ScriptImports.Zhm3Actor__Calculatestopdistancetoavoidobstacle(pSS->m_rThis);
            if (vframe->stopDistance < 0.0f) {
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, vframe->stopDistance);
            }
            {
                volatile MoveWaypointArguments *moveArgs = (volatile MoveWaypointArguments *)pFrame->m_pNextVariables;
                moveArgs->waypoint = variables->target;
                moveArgs->followUp = NULL;
                moveArgs->flags.b0 = 0;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        goto strafe_loop;
    case 9:
        vframe->moveResult = ((const volatile MoveWaypointArguments *)pFrame->m_pNextVariables)->result;
        goto strafe_loop;
    case 10:
enter_combat:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            ((STATECONTROLLER *const *)pSS->m_pCreator->m_pStatesVirtualTable)[VState_AttackTargetState];
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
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

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M13_M13_Guard_IsTargetWithinAimAngle_Frame M13_M13_Guard_IsTargetWithinAimAngle;
    ScriptStateTransitionFrame stateChange;
} M13_M13_Guard_GuardPostState_run_Children;

f32 M13_M13_Guard_GuardPostState_run(ScriptState *pSS) {
    typedef struct {
        u8 unknown[SC_MEMBER_OFFSET(M13_M13_Guard_Variables, target)];
        ScriptReference aimTarget;
    } GuardTargetVariables;
    typedef struct {
        LocalVarEntry header;
        u8 turnResult;
        u8 : 8;
        s32 postCount;
        s32 moveResult;
    } GuardPostFrame;
    typedef char check_post_frame[(sizeof(void *) != 4 ||
                                      (sizeof(GuardPostFrame) == 0x20 &&
                                          SC_MEMBER_OFFSET(GuardPostFrame, postCount) == 0x18 &&
                                          SC_MEMBER_OFFSET(GuardPostFrame, moveResult) == 0x1C))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        volatile uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        volatile f32 aimTime;
        volatile uptr target;
    } AimArguments;
    typedef char check_aim_arguments[(sizeof(void *) != 4 ||
                                         (SC_MEMBER_OFFSET(AimArguments, aimTime) == 0x14 &&
                                             SC_MEMBER_OFFSET(AimArguments, target) == 0x18))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *whileMoving;
    } WaypointArguments;
    typedef char check_waypoint_arguments[(sizeof(void *) != 4 ||
                                              (SC_MEMBER_OFFSET(WaypointArguments, waypoint) == 0x1C &&
                                                  SC_MEMBER_OFFSET(WaypointArguments, whileMoving) == 0x20))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turned;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 ||
                                          (SC_MEMBER_OFFSET(TurnArguments, tolerance) == 0x18 &&
                                              SC_MEMBER_OFFSET(TurnArguments, target) == 0x1C))
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(M13_M13_Guard_GuardPostState_run_Children),
        TurnSucceeded = 1 };
    const REF *const guardPosts = &M13_M13_Guard_savedGuardPosts;
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    REF post;
    GuardTargetVariables *variables;
    M13_M13_Guard_GuardPostState_Variables *stateVariables;
    GuardPostFrame *frame;
    volatile GuardPostFrame *vframe;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    stateVariables = pSS->m_pStateVariables;
    frame = (GuardPostFrame *)pFrame;
    vframe = (volatile GuardPostFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->postCount = ScriptImports.Zlist__Getcount(*guardPosts);
        if (vframe->postCount > 0) {
            stateVariables->post = ScriptImports.Zlist__Getref(*guardPosts, (s32)(ScriptImports.Engine__Random() * (f32)vframe->postCount));
        }
        ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = variables->aimTarget;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        AimArguments *arguments = (AimArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->aimTarget;
        arguments->aimTime = 0.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        post = stateVariables->post;
        if (post != 0) {
            volatile WaypointArguments *move = (volatile WaypointArguments *)pFrame->m_pNextVariables;
            move->waypoint = post;
            move->whileMoving = &M13_M13_Guard_IsTargetWithinAimAngle_fc;
            move->faceWaypoint = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_M13_Guard_SearchForHitmanState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4: {
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        frame->moveResult = ((const WaypointArguments *)pFrame->m_pNextVariables)->result;
        turn->target = variables->aimTarget;
        turn->quickTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5:
        vframe->turnResult = (frame->turnResult & ~TurnSucceeded) | (((volatile TurnArguments *)pFrame->m_pNextVariables)->turned & TurnSucceeded);
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_M13_Guard_AimFromCoverState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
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

f32 M13_M13_Guard_SearchZoneListsForHitman(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        s8 result;
        FlagBits8 options;
        u8 pad16[2];
        REF zoneLists;
        FlagBits8 checkResult;
        u8 pad1D[3];
        s32 listIndex;
        s32 listCount;
        f32 currentTime;
        REF checkPoint;
        REF currentZoneList;
        v3 hitmanPos;
    } GuardZoneSearchFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 inZone;
        u8 pad15[3];
        REF checkPoint;
        v3 hitmanPos;
    } ZoneCheckArguments;
    typedef char check_guard_f205[(sizeof(void *) != 4 ||
                                      (sizeof(GuardZoneSearchFrame) == 0x40 && sizeof(ZoneCheckArguments) == 0x28))
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    GuardZoneSearchFrame *frame = (GuardZoneSearchFrame *)pFrame;
    volatile GuardZoneSearchFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_M13_Guard_IsPositionInsideBox_Frame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_IsPositionInsideBox_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vframe->currentTime = ScriptImports.Engine__Gettime();
        if (!vframe->options.b0 && (vframe->currentTime - M13_M13_Guard_savedStatic0) < 2.0f) {
            frame->result = 0;
            break;
        }
        {
            M13_M13_Guard_savedStatic0 = vframe->currentTime;
            frame->listCount = ScriptImports.Zlist__Getcount(vframe->zoneLists);
            ScriptImports.Scene__Getobjectposition(&frame->hitmanPos, Alllevels_Perceptionconverter_savedHitman);
            frame->listIndex = 0;
        case 2:
        case 5:
loop_check:
            if (vframe->listIndex >= vframe->listCount) {
                goto not_found;
            }
            frame->currentZoneList = ScriptImports.Zlist__Getref(vframe->zoneLists, vframe->listIndex);
            if (vframe->currentZoneList != 0 && ScriptImports.Zlist__Getcount(vframe->currentZoneList) >= 3) {
                volatile ZoneCheckArguments *args;
                vframe->checkPoint = ScriptImports.Zlist__Getref(vframe->currentZoneList, 0);
                args = (volatile ZoneCheckArguments *)pFrame->m_pNextVariables;
                args->checkPoint = vframe->checkPoint;
                args->hitmanPos = *(const volatile v3 *)&frame->hitmanPos;
                __ob_rt_call(pSS, pFrame, 3, &M13_M13_Guard_IsPositionInsideBox_fc);
                return SC_CONTINUE;
            }
        case 4:
next_entry:
            frame->listIndex = vframe->listIndex + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
            goto loop_check;
        }
    case 6:
not_found:
        frame->result = 0;
        break;
    case 3:
        vframe->checkResult.b0 = ((const ZoneCheckArguments *)pFrame->m_pNextVariables)->inZone.b0;
        if (vframe->checkResult.b0) {
            REF ambushPoints;
            M13_M13_Guard_savedHitmanZoneList = vframe->currentZoneList;
            ambushPoints = ScriptImports.Zlist__Getref(vframe->currentZoneList, 1);
            M13_M13_Guard_savedGuardPosts = ambushPoints;
            M13_M13_Guard_savedGuardPostCount = (u32)ScriptImports.Zlist__Getcount(ambushPoints);
            frame->result = 1;
            break;
        }
        goto next_entry;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M13_M13_Guard_IsObjectInsideZoneBox_Frame M13_M13_Guard_IsObjectInsideZoneBox;
    M13_M13_Guard_SearchZoneListsForHitman_Frame M13_M13_Guard_SearchZoneListsForHitman;
} M13_M13_Guard_CheckHitmanInAmbushZone_Children;

f32 M13_M13_Guard_CheckHitmanInAmbushZone(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        s8 result;
        FlagBits8 flags;
    } GuardAmbushFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
    } AreaCheckArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 options;
        u8 pad16[2];
        REF zoneLists;
    } ZoneSearchArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_M13_Guard_Variables *variables = pSS->m_pScriptVariables;
    GuardAmbushFrame *frame = (GuardAmbushFrame *)pFrame;
    volatile GuardAmbushFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_M13_Guard_CheckHitmanInAmbushZone_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_CheckHitmanInAmbushZone_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((AreaCheckArguments *)pFrame->m_pNextVariables)->actor = variables->target;
        __ob_rt_call(pSS, pFrame, 2, &M13_M13_Guard_IsObjectInsideZoneBox_fc);
        return SC_CONTINUE;
    case 2:
        vframe->flags.b0 = ((const AreaCheckArguments *)pFrame->m_pNextVariables)->result.b0;
        ((AreaCheckArguments *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
        __ob_rt_call(pSS, pFrame, 3, &M13_M13_Guard_IsObjectInsideZoneBox_fc);
        return SC_CONTINUE;
    case 3: {
        vframe->flags.b1 = ((const AreaCheckArguments *)pFrame->m_pNextVariables)->result.b0;
        vframe->flags.b4 = (vframe->flags.b0 && vframe->flags.b1);
        if (vframe->flags.b4 && 300.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            volatile ZoneSearchArguments *searchArgs = (volatile ZoneSearchArguments *)pFrame->m_pNextVariables;
            searchArgs->zoneLists = variables->zoneLists;
            searchArgs->options.b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &M13_M13_Guard_SearchZoneListsForHitman_fc);
            return SC_CONTINUE;
        }
return_false:
        frame->result = 0;
        break;
    }
    case 4:
        vframe->flags.b2 = ((const ZoneSearchArguments *)pFrame->m_pNextVariables)->result.b0;
        vframe->flags.b3 = vframe->flags.b2;
        if (vframe->flags.b3) {
            frame->result = 1;
            break;
        }
        goto return_false;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_SearchForHitmanState_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(Alllevels_Human_UpdateAimCooldownByWeapon_Frame) };
    u32 *const waitingGuardCount = &M13_M13_Guard_savedWaitingGuardCount;
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    M13_M13_Guard_SearchForHitmanState_Variables *stateVariables;

    pFrame = __ob_rt_frame(pSS);
    stateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        stateVariables->ambushPoint = 0;
        stateVariables->atPosition = 0;
        *waitingGuardCount += 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_UpdateAimCooldownByWeapon_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_SearchForHitmanState_destroy(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(Alllevels_Human_AimWeaponAtObject_Frame) };
    u32 *const waitingGuardCount = &M13_M13_Guard_savedWaitingGuardCount;
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Human_AimWeaponAtObject_Frame *arguments;

        *waitingGuardCount -= 1;
        arguments = (volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        arguments->target = 0;
        arguments->duration = 0.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_M13_Guard_SearchForHitmanState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 noticed;
        u8 : 8;
        u8 : 8;
        u8 : 8;
        ScriptPerception perception;
    } PerceptionCheckFrame;
    typedef char check_perception_frame[(sizeof(void *) != 4 ||
                                            (sizeof(PerceptionCheckFrame) == 0x40 &&
                                                SC_MEMBER_OFFSET(PerceptionCheckFrame, perception) == 0x18))
            ? 1
            : -1];
    enum { TargetNoticedState = 8 };
    const M13_M13_Guard_Variables *variables = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    PerceptionCheckFrame *frame = SF.Alloc(sizeof(PerceptionCheckFrame));
    volatile u8 noticed;

    if (frame == NULL) {
        ZDebugBreak();
    }
    ((Alllevels_Perceptionconverter_IsVisualPerception_Frame *)frame)->perception = *perception;
    __ob_rt_call(pSS, &frame->header, 3, &Alllevels_Perceptionconverter_IsVisualPerception_fc);
    noticed = frame->noticed;
    if (noticed && perception->source == variables->target) {
        const STATECONTROLLER *const *states = pSS->m_pCreator->m_pStatesVirtualTable;
        ((ScriptStateChangeArguments *)frame)->target = states[TargetNoticedState];
        __ob_rt_call_state(pSS, &frame->header, 4, &__ob_rt_change_state);
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            break;
        }
    }
    SF.Free(frame);
}

void M13_M13_Guard_SearchForHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M13_M13_Guard_SearchForHitmanState_on_perception(pSS, msg, pData);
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
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M13_M13_Guard_PickRandomObjectFromList_Frame M13_M13_Guard_PickRandomObjectFromList;
    M13_M13_Guard_RemoveShatteredObjectFromList_Frame M13_M13_Guard_RemoveShatteredObjectFromList;
    M13_M13_Guard_SearchZoneListsForHitman_Frame M13_M13_Guard_SearchZoneListsForHitman;
    M13_M13_Guard_TurnAndStrafeLeft_Frame M13_M13_Guard_TurnAndStrafeLeft;
    ScriptStateTransitionFrame stateChange;
} M13_M13_Guard_SearchForHitmanState_run_Children;

f32 M13_M13_Guard_SearchForHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15[3];
        f32 stopDistance;
        REF chosenPoint;
        s32 moveResult;
    } GuardState3Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 options;
        u8 pad16[2];
        REF zoneLists;
    } ZoneSearchArguments;
    typedef struct {
        LocalVarEntry header;
        REF result;
        REF zoneList;
    } PickAmbushPointArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad16[2];
        f32 timeout;
        uptr target;
    } FaceTargetArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad16[2];
        f32 duration;
        uptr target;
    } ShootAtPointArguments;
    typedef struct {
        LocalVarEntry header;
        REF ambushPoint;
        REF zoneList;
    } OccupyPointArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        FlagBits8 flags;
        u8 pad19[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveWaypointArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_M13_Guard_Variables *variables = pSS->m_pScriptVariables;
    M13_M13_Guard_SearchForHitmanState_Variables *state = pSS->m_pStateVariables;
    GuardState3Frame *frame = (GuardState3Frame *)pFrame;
    volatile GuardState3Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_M13_Guard_SearchForHitmanState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_SearchForHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile ZoneSearchArguments *searchArgs = (volatile ZoneSearchArguments *)pFrame->m_pNextVariables;
        state->ambushPoint = 0;
        searchArgs->zoneLists = variables->zoneLists;
        searchArgs->options.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &M13_M13_Guard_SearchZoneListsForHitman_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->flags.b0 = ((const ZoneSearchArguments *)pFrame->m_pNextVariables)->result.b0;
        if (vframe->flags.b0) {
            ((PickAmbushPointArguments *)pFrame->m_pNextVariables)->zoneList = *(REF *)&M13_M13_Guard_savedHitmanZoneList;
            __ob_rt_call(pSS, pFrame, 3, &M13_M13_Guard_PickRandomObjectFromList_fc);
            return SC_CONTINUE;
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            ((STATECONTROLLER *const *)pSS->m_pCreator->m_pStatesVirtualTable)[VState_AttackTargetState];
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        vframe->chosenPoint = ((const volatile PickAmbushPointArguments *)pFrame->m_pNextVariables)->result;
        state->ambushPoint = vframe->chosenPoint;
        if (state->ambushPoint != 0) {
            if (variables->bombObject != 0 && state->ambushPoint == variables->bombPoint) {
                if (500.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
                    REF bombPoint = state->ambushPoint;
                    *(REF *)&M13_M13_Guard_savedBombTarget = bombPoint;
                    ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M13_M13_Guard_ThrowBombState;
                    __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
            }
        case 4: {
            REF ambushPoint = state->ambushPoint;
            volatile FaceTargetArguments *faceArgs = (volatile FaceTargetArguments *)pFrame->m_pNextVariables;
            faceArgs->target = ambushPoint;
            faceArgs->flags.b0 = 1;
            ((volatile FaceTargetArguments *)vframe->header.m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        }
        goto loop_done;
    case 5: {
        volatile LookAtArguments *lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
        vframe->flags.b1 = ((const FaceTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        lookArgs->target = state->ambushPoint;
        lookArgs->mode = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile ShootAtPointArguments *shootArgs = (volatile ShootAtPointArguments *)pFrame->m_pNextVariables;
        shootArgs->target = state->ambushPoint;
        shootArgs->duration = 1.0f;
        shootArgs->flags.b0 = 0;
        ((volatile ShootAtPointArguments *)vframe->header.m_pNextVariables)->flags.b1 = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    }
    case 7:
        vframe->flags.b2 = ((const ShootAtPointArguments *)pFrame->m_pNextVariables)->result.b0;
        state->atPosition = vframe->flags.b2;
        if (!state->atPosition) {
            frame->stopDistance = ScriptImports.Zhm3Actor__Calculatestopdistancetoavoidobstacle(pSS->m_rThis);
            if (vframe->stopDistance < -200.0f) {
                volatile MoveWaypointArguments *moveArgs;
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, vframe->stopDistance);
                moveArgs = (volatile MoveWaypointArguments *)pFrame->m_pNextVariables;
                moveArgs->waypoint = variables->target;
                moveArgs->followUp = NULL;
                moveArgs->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_RunToWaypoint_fc);
                return SC_CONTINUE;
            }
            if (0.8f < ScriptImports.Engine__Random()) {
                ScriptImports.Fightcontroller__Requestnewposition(pSS->m_rThis);
                goto loop_done;
            }
            __ob_rt_call(pSS, pFrame, 9, &M13_M13_Guard_TurnAndStrafeLeft_fc);
            return SC_CONTINUE;
        } else {
            volatile OccupyPointArguments *occArgs = (volatile OccupyPointArguments *)pFrame->m_pNextVariables;
            occArgs->zoneList = *(REF *)&M13_M13_Guard_savedHitmanZoneList;
            occArgs->ambushPoint = state->ambushPoint;
            __ob_rt_call(pSS, pFrame, 10, &M13_M13_Guard_RemoveShatteredObjectFromList_fc);
            return SC_CONTINUE;
        }
    case 8:
        vframe->moveResult = ((const volatile MoveWaypointArguments *)pFrame->m_pNextVariables)->result;
        goto loop_done;
    case 9:
        goto loop_done;
    case 11:
        goto loop_done;
    case 12:
    default:
loop_done:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return ScriptImports.Engine__Random() + 0.5f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M13_M13_Guard_PullBombFromPocket(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_M13_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Pullitemfromrightpocket(pSS->m_rThis, pScriptVariables->bombObject);
    }
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M13_M13_Guard_Variables *pScriptVariables;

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
        pScriptVariables->uBThrowItemReleaseStraightAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Weapon/UB_Throw_Item_Release_Straight");
        pScriptVariables->respondToThreat = &M13_M13_Guard_StartNotorietyResponseState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_PlayStrafeAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        s32 direction;
        s32 leftResult;
        s32 rightResult;
        s32 strafeStatus;
    } GuardStrafeFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        s32 animFlags;
        anim clip;
    } PlayAnimArguments;
    typedef char check_guard_7a20[(sizeof(void *) != 4 ||
                                      (sizeof(GuardStrafeFrame) == 0x28 && sizeof(PlayAnimArguments) == 0x20))
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    GuardStrafeFrame *frame = (GuardStrafeFrame *)pFrame;
    volatile GuardStrafeFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        next = SF.Alloc(sizeof(M13_PlayAnimationIfPossible_Frame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_PlayAnimationIfPossible_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    }
    case 1:
        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 1);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        switch (vframe->direction) {
        case 0: {
            volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            animArgs->animFlags = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayAnimationIfAllowed_fc);
            return SC_CONTINUE;
        }
        case 1: {
            volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            animArgs->animFlags = 0x8001;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayAnimationIfAllowed_fc);
            return SC_CONTINUE;
        }
        }
finish_strafe:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 0);
        vframe->result = vframe->strafeStatus;
        break;
    case 2:
        vframe->leftResult = ((const volatile PlayAnimArguments *)pFrame->m_pNextVariables)->result;
        vframe->strafeStatus = vframe->leftResult;
        goto finish_strafe;
    case 3:
        vframe->rightResult = ((const volatile PlayAnimArguments *)pFrame->m_pNextVariables)->result;
        vframe->strafeStatus = vframe->rightResult;
        goto finish_strafe;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_PlayBarrelRollAnimation(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Human_savedAnim_Movement_Run_Barrelroll;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_M13_Guard_ReactToBombThrownState_on_pathnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (ScriptImports.Zhm3Actor__Canplayanimpf(pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Run_Barrelroll, 1)) {
        __ob_rt_call_any(pSS, callFrame, 6, &M13_M13_Guard_PlayBarrelRollAnimation_fc);
    }
    SF.Free(callFrame);
}

void M13_M13_Guard_ReactToBombThrownState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_pathnotify:
        M13_M13_Guard_ReactToBombThrownState_on_pathnotify(pSS, msg, pData);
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
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M13_M13_Guard_ReactToBombThrownState_run_Children;

f32 M13_M13_Guard_ReactToBombThrownState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        FlagBits8 flags;
        u8 pad19[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveWaypointArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad16[2];
        f32 timeout;
        uptr target;
    } FaceTargetArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_M13_Guard_Variables *variables = pSS->m_pScriptVariables;
    M13_M13_Guard_ReactToBombThrownState_run_Frame *frame = (M13_M13_Guard_ReactToBombThrownState_run_Frame *)pFrame;
    volatile M13_M13_Guard_ReactToBombThrownState_run_Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_M13_Guard_ReactToBombThrownState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_ReactToBombThrownState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile LookAtArguments *lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)lookArgs)->target = 0;
        lookArgs->mode = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        if (0.5f < ScriptImports.Engine__Random()) {
            ScriptImports.Zactor__Setpathnotify(pSS->m_rThis, (ScriptImports.Engine__Random() * 200.0f) + 400.0f);
        } else {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -((ScriptImports.Engine__Random() * 200.0f) + 200.0f));
        }
        {
            volatile MoveWaypointArguments *moveArgs = (volatile MoveWaypointArguments *)pFrame->m_pNextVariables;
            moveArgs->waypoint = *(REF *)&M13_M13_Guard_savedThrownBomb;
            moveArgs->followUp = NULL;
            moveArgs->flags.b0 = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3: {
        REF target = variables->target;
        volatile FaceTargetArguments *faceArgs;
        frame->moveResult = ((const MoveWaypointArguments *)pFrame->m_pNextVariables)->result;
        faceArgs = (volatile FaceTargetArguments *)pFrame->m_pNextVariables;
        faceArgs->target = target;
        faceArgs->flags.b0 = 1;
        ((volatile FaceTargetArguments *)vframe->header.m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 4:
        vframe->faceTargetResult = ((const FaceTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            ((STATECONTROLLER *const *)pSS->m_pCreator->m_pStatesVirtualTable)[VState_AttackTargetState];
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M13_M13_Guard_PickRandomObjectFromList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_M13_Guard_PickRandomObjectFromList_Frame *frame;
    volatile M13_M13_Guard_PickRandomObjectFromList_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_M13_Guard_PickRandomObjectFromList_Frame *)pFrame;
    vframe = (volatile M13_M13_Guard_PickRandomObjectFromList_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->ref = 0;
        vframe->nr = 1;
        vframe->count = ScriptImports.Zlist__Getcount(vframe->zoneList);
        if (vframe->count >= 3) {
            vframe->nr = (s32)((ScriptImports.Engine__Random() * (f32)(vframe->count - 2)) + 2.0f);
            vframe->ref = ScriptImports.Zlist__Getref(vframe->zoneList, vframe->nr);
        }
        frame->result = vframe->ref;
    }
    return __ob_rt_return(pSS);
}


typedef union {
    M13_M13_Guard_CheckHitmanInAmbushZone_Frame M13_M13_Guard_CheckHitmanInAmbushZone;
    ScriptStateTransitionFrame stateChange;
} M13_M13_Guard_F121_Children;

f32 M13_M13_Guard_F121(ScriptState *pSS) {
    M13_M13_Guard_CheckHitmanInAmbushZone_Frame *next;
    LocalVarEntry *pFrame;
    M13_M13_Guard_F121_Frame *frame;
    const volatile M13_M13_Guard_F121_Frame *vframe;
    LocalVarEntry *child;
    M13_M13_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_M13_Guard_F121_Frame *)pFrame;
    vframe = (const volatile M13_M13_Guard_F121_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_M13_Guard_F121_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_F121_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M13_M13_Guard_CheckHitmanInAmbushZone_fc);
        return SC_CONTINUE;
    case 2:
        next = (M13_M13_Guard_CheckHitmanInAmbushZone_Frame *)pFrame->m_pNextVariables;
        frame->frameFlags = (vframe->frameFlags & 0xFE) | (*(u8 *)&next->frameFlags & 1);
        if (!(vframe->frameFlags & 1)) {
            break;
        }
        if (((s32)M13_M13_Guard_savedPostingGuardCount) < ((s32)M13_M13_Guard_savedGuardPostCount) && (*(s32 *)&M13_M13_Guard_savedWaitingGuardCount) > 0) {
            if ((pScriptVariables->bombObject) == 0) {
                ((ScriptStateChangeArguments *)next)->target = &M13_M13_Guard_GuardPostState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
        ((ScriptStateChangeArguments *)next)->target = &M13_M13_Guard_SearchForHitmanState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_M13_Guard_Imports(ScriptState *pSS) {
    M13_M13_Guard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->zoneLists, sizeof(pScriptVariables->zoneLists));
    SF.Input(&pScriptVariables->zoneBox, sizeof(pScriptVariables->zoneBox));
    SF.Input(&pScriptVariables->bombObject, sizeof(pScriptVariables->bombObject));
    SF.Input(&pScriptVariables->bombPoint, sizeof(pScriptVariables->bombPoint));
}

f32 M13_M13_Guard_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_M13_Guard_IsObjectInsideBox_Frame *frame;
    const volatile M13_M13_Guard_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_M13_Guard_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M13_M13_Guard_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->isInside = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_IsObjectInsideZoneBox(ScriptState *pSS) {
    M13_M13_Guard_IsObjectInsideBox_Frame *next;
    LocalVarEntry *pFrame;
    M13_M13_Guard_IsObjectInsideZoneBox_Frame *frame;
    const volatile M13_M13_Guard_IsObjectInsideZoneBox_Frame *vframe;
    LocalVarEntry *child;
    M13_M13_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_M13_Guard_IsObjectInsideZoneBox_Frame *)pFrame;
    vframe = (const volatile M13_M13_Guard_IsObjectInsideZoneBox_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_M13_Guard_IsObjectInsideBox_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_IsObjectInsideBox_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M13_M13_Guard_IsObjectInsideBox_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->box = pScriptVariables->zoneBox;
        *(s32 *)&next->obj = vframe->actor;
        __ob_rt_call(pSS, pFrame, 2, &M13_M13_Guard_IsObjectInsideBox_fc);
        return SC_CONTINUE;
    case 2:
        frame->boxResultFlags = (frame->boxResultFlags & ~1) | (((volatile M13_M13_Guard_IsObjectInsideBox_Frame *)pFrame->m_pNextVariables)->isInside & 1);
        *(s8 *)&frame->isInside = vframe->boxResultFlags & 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_IsPositionInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_M13_Guard_IsPositionInsideBox_Frame *frame;
    const volatile M13_M13_Guard_IsPositionInsideBox_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_M13_Guard_IsPositionInsideBox_Frame *)pFrame;
    vframe = (const volatile M13_M13_Guard_IsPositionInsideBox_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(u8 *)&frame->isInside = ScriptImports.Scene__Isposinsidebox(vframe->checkPoint, &frame->hitmanPos);
    }
    return __ob_rt_return(pSS);
}

void M13_M13_Guard_on_bombthrownevent(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_bombthrownevent_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    M13_M13_Guard_savedThrownBomb = payload->bombRef;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_M13_Guard_ReactToBombThrownState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_M13_Guard_on_hitmanleaveschurch(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    u32 humanshieldtarget;
    M13_M13_Guard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    humanshieldtarget = ScriptImports.Silevelcontrol__Gethumanshieldtarget();
    if (humanshieldtarget != 0) {
        pScriptVariables->shieldTarget = humanshieldtarget;
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_AttackTargetState);
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M13_M13_Guard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hitmanleaveschurch:
        M13_M13_Guard_on_hitmanleaveschurch(pSS, MSG_hitmanleaveschurch, pData);
        return;
    case MSG_bombthrownevent:
        M13_M13_Guard_on_bombthrownevent(pSS, MSG_bombthrownevent, pData);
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

f32 M13_M13_Guard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M13_M13_Guard_root_enter_fc);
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

f32 M13_M13_Guard_RemoveShatteredObjectFromList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M13_M13_Guard_RemoveShatteredObjectFromList_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M13_M13_Guard_RemoveShatteredObjectFromList_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Scene__Isshattered(vframe->ambushPoint)) {
            break;
        }
        ScriptImports.Zlist__Remove(vframe->zoneList, vframe->ambushPoint);
    }
    return __ob_rt_return(pSS);
}

void M13_M13_Guard_StaticImports(ScriptState *pSS) {
}

void M13_M13_Guard_Initialize(void) {
    M13_M13_Guard_savedStatic0 = 0.0f;
    M13_M13_Guard_savedGuardPostCount = 0;
    M13_M13_Guard_savedWaitingGuardCount = 0;
    M13_M13_Guard_savedPostingGuardCount = 0;
    M13_M13_Guard_savedThrownBomb = 0;
}

typedef union {
    M13_M13_Guard_CheckHitmanInAmbushZone_Frame M13_M13_Guard_CheckHitmanInAmbushZone;
    ScriptStateTransitionFrame stateChange;
} M13_M13_Guard_StartHuntingTarget_Children;

f32 M13_M13_Guard_StartHuntingTarget(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M13_M13_Guard_StartHuntingTarget_Children),
        Found = 1 };
    const u32 *const postingGuardCount = &M13_M13_Guard_savedPostingGuardCount;
    const u32 *const guardPostCount = &M13_M13_Guard_savedGuardPostCount;
    const u32 *const waitingGuardCount = &M13_M13_Guard_savedWaitingGuardCount;
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    LocalVarEntry *child;
    const M13_M13_Guard_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    volatile M13_M13_Guard_StartHuntingTarget_Frame *vframe = (volatile M13_M13_Guard_StartHuntingTarget_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M13_M13_Guard_CheckHitmanInAmbushZone_fc);
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        ((M13_M13_Guard_StartHuntingTarget_Frame *)pFrame)->found = (vframe->found & ~Found) | (((M13_M13_Guard_StartHuntingTarget_Frame *)child)->found & Found);
        if (vframe->found & Found) {
            if ((s32)*postingGuardCount < (s32)*guardPostCount && (s32)*waitingGuardCount > 0) {
                if (variables->bombObject == 0) {
                    ((ScriptStateChangeArguments *)child)->target = &M13_M13_Guard_GuardPostState;
                    __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
            }
            ((ScriptStateChangeArguments *)child)->target = &M13_M13_Guard_SearchForHitmanState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HuntTargetState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_M13_Guard_StartNotorietyResponseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Guard_NotorietyResponseState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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

f32 M13_M13_Guard_ThrowBombState_enter(ScriptState *pSS) {
    Alllevels_Human_AimWeaponAtObject_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_AimWeaponAtObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_AimWeaponAtObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        next->duration = 0;
        next->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M13_M13_Guard_ThrowBombAtTarget_Frame M13_M13_Guard_ThrowBombAtTarget;
    ScriptStateTransitionFrame stateChange;
} M13_M13_Guard_ThrowBombState_run_Children;

f32 M13_M13_Guard_ThrowBombState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 aimResult;
        u8 pad15[3];
        ZSC_EVENT packet;
        REF senderRef;
    } GuardState6Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } flags;
        u8 pad16[2];
        f32 timeout;
        uptr target;
    } FaceTargetArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M13_M13_Guard_Variables *variables = pSS->m_pScriptVariables;
    GuardState6Frame *frame = (GuardState6Frame *)pFrame;
    volatile GuardState6Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_M13_Guard_ThrowBombState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_ThrowBombState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables)->flag = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 2: {
        volatile FaceTargetArguments *faceArgs = (volatile FaceTargetArguments *)pFrame->m_pNextVariables;
        faceArgs->target = *(REF *)&M13_M13_Guard_savedBombTarget;
        faceArgs->flags.quickTurn = 1;
        ((volatile FaceTargetArguments *)vframe->header.m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->aimResult.b0 = ((const FaceTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        __ob_rt_call(pSS, pFrame, 4, &M13_M13_Guard_PullBombFromPocket_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 1.0f;
    case 5:
        ((volatile M13_M13_Guard_ThrowBombAtTarget_Frame *)pFrame->m_pNextVariables)->target = *(REF *)&M13_M13_Guard_savedBombTarget;
        __ob_rt_call(pSS, pFrame, 6, &M13_M13_Guard_ThrowBombAtTarget_fc);
        return SC_CONTINUE;
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
    case 7: {
        vframe->senderRef = pSS->m_rThis;
        vframe->packet.pData = (void *)&frame->senderRef;
        vframe->packet.zmsg = MSG_bombthrownevent;
        {
            void (*const *sendRanged)(REF rSender, f32 range, ScriptEventArgument event) =
                &ScriptImports.Actorcommunication__Sendrangedmessage_with_event;
            (*sendRanged)(variables->bombObject, 800.0f, frame->packet);
        }
        ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    }
    case 8:
        SF.SendCommand(variables->bombObject, MSG_hm3explodebomb, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        variables->bombObject = 0;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            ((STATECONTROLLER *const *)pSS->m_pCreator->m_pStatesVirtualTable)[VState_AttackTargetState];
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
} M13_M13_Guard_ThrowBombAtTarget_Children;

f32 M13_M13_Guard_ThrowBombAtTarget(ScriptState *pSS) {
    LocalVarEntry *next;
    Alllevels_Human_DetachItemFromRightHand_Frame *next2;
    LocalVarEntry *next3;
    LocalVarEntry *pFrame;
    M13_M13_Guard_ThrowBombAtTarget_Frame *frame;
    volatile M13_M13_Guard_ThrowBombAtTarget_Frame *vframe;
    LocalVarEntry *child;
    M13_M13_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_M13_Guard_ThrowBombAtTarget_Frame *)pFrame;
    vframe = (volatile M13_M13_Guard_ThrowBombAtTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_M13_Guard_ThrowBombAtTarget_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_ThrowBombAtTarget_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->uBThrowItemReleaseStraightAnim, eMeta_CONTACT);
        if (vframe->metakeyframenr == -1) {
            frame->metakeyframenr = 8;
        }
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->uBThrowItemReleaseStraightAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables;
        next2->actor = pSS->m_rThis;
        next2->item = pScriptVariables->bombObject;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    case 3:
        vframe->detachResult = (frame->detachResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_DetachItemFromRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zhm3Actor__Throwknifeatref(pSS->m_rThis, pScriptVariables->bombObject, vframe->target);
        next3 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next3;
            playback->clip = pScriptVariables->uBThrowItemReleaseStraightAnim;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = 15.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M13_PlayAnimationIfPossible_Frame Alllevels_Human_PlayAnimationIfAllowed;
} M13_M13_Guard_TurnAndStrafeLeft_Children;

f32 M13_M13_Guard_TurnAndStrafeLeft(ScriptState *pSS) {
    M13_PlayAnimationIfPossible_Frame *next;
    M13_PlayAnimationIfPossible_Frame *next2;
    LocalVarEntry *pFrame;
    M13_M13_Guard_TurnAndStrafeLeft_Frame *frame;
    volatile M13_M13_Guard_F207_Frame *vframe;
    LocalVarEntry *child;
    M13_M13_Guard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_M13_Guard_TurnAndStrafeLeft_Frame *)pFrame;
    vframe = (volatile M13_M13_Guard_F207_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(M13_M13_Guard_TurnAndStrafeLeft_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_M13_Guard_TurnAndStrafeLeft_Children);
        pFrame->m_lExitFunctionIndex = 7;
    case 1:
        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 1);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        *(volatile u8 *)&frame->frameFlags = *(volatile u8 *)&frame->frameFlags & 0xFD;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->target;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        *(volatile f32 *)&frame->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.5f) {
            ((volatile M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            ((volatile M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayAnimationIfAllowed_fc);
            return SC_CONTINUE;
        }
        ((volatile M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
        ((volatile M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayAnimationIfAllowed_fc);
        return SC_CONTINUE;
    case 3:
        next = (M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&frame->firstCanPlay = next->canPlay;
        vframe->flag14_1 = vframe->firstCanPlay & 1;
        if (!(*(volatile u8 *)&frame->frameFlags & 2)) {
            *(volatile u16 *)&next->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            *(volatile s32 *)&((M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayAnimationIfAllowed_fc);
            return SC_CONTINUE;
        }
check_timeout:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Setshootintogroundinfullbody(pSS->m_rThis, 0);
        break;
    case 4:
        *(volatile s32 *)&frame->secondCanPlay = (s32) * (volatile u32 *)&((M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables)->canPlay;
        goto check_timeout;
    case 5:
        next2 = (M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&frame->thirdCanPlay = next2->canPlay;
        vframe->flag14_1 = vframe->thirdCanPlay & 1;
        if (!(*(volatile u8 *)&frame->frameFlags & 2)) {
            *(volatile u16 *)&next2->clip = Alllevels_Human_savedAnim_Movement_Walk_Left;
            *(volatile s32 *)&((M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayAnimationIfAllowed_fc);
            return SC_CONTINUE;
        } else {
            goto check_timeout;
        }
    case 6:
        *(volatile s32 *)&frame->fourthCanPlay = (s32) * (volatile u32 *)&((M13_PlayAnimationIfPossible_Frame *)pFrame->m_pNextVariables)->canPlay;
        goto check_timeout;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_M13_Guard_UnpackResources(ScriptState *pSS) {
}

void M13_M13_Guard_UnpackStaticResources(ScriptState *pSS) {
}
