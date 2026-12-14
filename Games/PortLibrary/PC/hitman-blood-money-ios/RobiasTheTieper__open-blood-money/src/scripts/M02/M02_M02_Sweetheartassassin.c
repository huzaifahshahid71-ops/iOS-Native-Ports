#include "openblood/decompiled.h"
#include "M02_M02_Sweetheartassassin.h"
#include "payloads.h"
#include "module-support.h"
#include "Alllevels/Armed.h"

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 pullFlags;
    u8 unknown16[2];
} M02_M02_Sweetheartassassin_PullItemFromRightPocket_Frame;
typedef char check_m02_m02_sweetheartassassin_pullitemfromrightpocket_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_PullItemFromRightPocket_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
    u32 marker;
} M02_M02_Sweetheartassassin_TeleportToMarker_Frame;
typedef char check_m02_m02_sweetheartassassin_teleporttomarker_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_TeleportToMarker_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 counter;
} M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_Frame;
typedef char check_m02_m02_sweetheartassassin_waitforcutscenereadystate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[7];
} M02_M02_Sweetheartassassin_WalkToWaypointState_run_Frame;
typedef char check_m02_m02_sweetheartassassin_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_WalkToWaypointState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M02_M02_Sweetheartassassin_WatchForHitmanState_run_Frame;
typedef char check_m02_m02_sweetheartassassin_watchforhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_WatchForHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pullResult;
    u8 unknown15[3];
    u32 hitman;
    v3 hitmanOffset;
    v3 direction;
    v3 hitmanDirection;
    v3 position;
    v3 hitmanPosition;
} M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Frame;
typedef char check_m02_m02_sweetheartassassin_pullitemonhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M02_M02_Sweetheartassassin_WalkToSpotState_run_Frame;
typedef char check_m02_m02_sweetheartassassin_walktospotstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_WalkToSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Frame;
typedef char check_m02_m02_sweetheartassassin_walktokissspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    u8 unknown20[12];
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    u8 unknown38[12];
} M02_M02_Sweetheartassassin_EnterKissPositionState_run_Frame;
typedef char check_m02_m02_sweetheartassassin_enterkisspositionstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_EnterKissPositionState_run_Frame) == 0x44) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const STATECONTROLLER Alllevels_Armed_root;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Civilian_KeyholeReactionState;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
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
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_PullItemOnHitmanState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_PullItemOnHitmanState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_OnKnockedUnconscious_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToSpotState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToSpotState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_WalkToSpotState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToKissSpotState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToKissSpotState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_WalkToKissSpotState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_IdleState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_IdleState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_IdleState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissingState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissingState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissingState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_KissingState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissEndState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissEndState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_KissEndState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_EnterKissPositionState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_EnterKissPositionState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_EnterKissPositionState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_EnterKissPositionState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForKissSignalState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForKissSignalState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForKissSignalState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_WaitForKissSignalState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_TeleportToMarker_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KillHitmanCutsceneState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KillHitmanCutsceneState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_KillHitmanCutsceneState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_PullItemFromRightPocket_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_root_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_root;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_WaitForCutsceneReadyState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToWaypointState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_WalkToWaypointState;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WatchForHitmanState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WatchForHitmanState_run_fc;
const STATECONTROLLER M02_M02_Sweetheartassassin_WatchForHitmanState;
f32 M02_M02_Sweetheartassassin_PullItemOnHitmanState_enter(ScriptState *pSS);
void M02_M02_Sweetheartassassin_PullItemOnHitmanState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_PullItemOnHitmanState_on_m02_hitmanleaveassassinroom(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_PullItemOnHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Sweetheartassassin_PullItemOnHitmanState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_OnKnockedUnconscious(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_root_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WalkToSpotState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WalkToSpotState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WalkToKissSpotState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WalkToKissSpotState_run(ScriptState *pSS);
void M02_M02_Sweetheartassassin_Imports(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_IdleState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_IdleState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_KissingState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_KissingState_destroy(ScriptState *pSS);
void M02_M02_Sweetheartassassin_KissingState_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_KissingState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_KissingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Sweetheartassassin_KissingState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_KissEndState_destroy(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_KissEndState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_EnterKissPositionState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_EnterKissPositionState_destroy(ScriptState *pSS);
void M02_M02_Sweetheartassassin_EnterKissPositionState_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_EnterKissPositionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Sweetheartassassin_EnterKissPositionState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WaitForKissSignalState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WaitForKissSignalState_destroy(ScriptState *pSS);
void M02_M02_Sweetheartassassin_WaitForKissSignalState_on_evkissgo(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_WaitForKissSignalState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Sweetheartassassin_WaitForKissSignalState_run(ScriptState *pSS);
void M02_M02_Sweetheartassassin_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_on_evkissgoonpathfollow(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_on_evkisspathfollow(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_on_m02_hitmanenterassassinroom(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_on_m02_hitmanleaveassassinroom(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Sweetheartassassin_TeleportToMarker(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel(ScriptState *pSS);
void M02_M02_Sweetheartassassin_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Sweetheartassassin_KillHitmanCutsceneState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_KillHitmanCutsceneState_destroy(ScriptState *pSS);
void M02_M02_Sweetheartassassin_KillHitmanCutsceneState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_KillHitmanCutsceneState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_PullItemFromRightPocket(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_root_run(ScriptState *pSS);
void M02_M02_Sweetheartassassin_StaticImports(ScriptState *pSS);
void M02_M02_Sweetheartassassin_Initialize(void);
void M02_M02_Sweetheartassassin_UnpackResources(ScriptState *pSS);
void M02_M02_Sweetheartassassin_UnpackStaticResources(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WalkToWaypointState_enter(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WalkToWaypointState_run(ScriptState *pSS);
f32 M02_M02_Sweetheartassassin_WatchForHitmanState_enter(ScriptState *pSS);
void M02_M02_Sweetheartassassin_WatchForHitmanState_on_m02_hmnearkiss(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Sweetheartassassin_WatchForHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Sweetheartassassin_WatchForHitmanState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Sweetheartassassin_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_fc,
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
    &M02_M02_Sweetheartassassin_OnKnockedUnconscious_fc,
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
    &Alllevels_Armed_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc,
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
    &Alllevels_Armed_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Armed_SetThreatAndObjectResponseStates_fc,
    &Alllevels_Armed_AfterInterestResponse_fc,
    &M02_M02_Sweetheartassassin_TeleportToMarker_fc,
};
static const STATECONTROLLER *const M02_M02_Sweetheartassassin_virtual_states[] = {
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
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
    &M02_M02_Sweetheartassassin_WalkToSpotState,
    &M02_M02_Sweetheartassassin_WaitForKissSignalState,
    &M02_M02_Sweetheartassassin_KissingState,
    &M02_M02_Sweetheartassassin_WatchForHitmanState,
    &M02_M02_Sweetheartassassin_WaitForCutsceneReadyState,
    &M02_M02_Sweetheartassassin_PullItemOnHitmanState,
};
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_PullItemOnHitmanState_enter_fc = { M02_M02_Sweetheartassassin_PullItemOnHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_fc = { M02_M02_Sweetheartassassin_PullItemOnHitmanState_run, sizeof(M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Frame), SC_LOCALS_SIZE(M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Frame, pullResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_OnKnockedUnconscious_fc = { M02_M02_Sweetheartassassin_OnKnockedUnconscious, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_root_enter_fc = { M02_M02_Sweetheartassassin_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToSpotState_enter_fc = { M02_M02_Sweetheartassassin_WalkToSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToSpotState_run_fc = { M02_M02_Sweetheartassassin_WalkToSpotState_run, sizeof(M02_M02_Sweetheartassassin_WalkToSpotState_run_Frame), SC_LOCALS_SIZE(M02_M02_Sweetheartassassin_WalkToSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToKissSpotState_enter_fc = { M02_M02_Sweetheartassassin_WalkToKissSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToKissSpotState_run_fc = { M02_M02_Sweetheartassassin_WalkToKissSpotState_run, sizeof(M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Frame), SC_LOCALS_SIZE(M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_IdleState_enter_fc = { M02_M02_Sweetheartassassin_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_IdleState_run_fc = { M02_M02_Sweetheartassassin_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissingState_enter_fc = { M02_M02_Sweetheartassassin_KissingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissingState_destroy_fc = { M02_M02_Sweetheartassassin_KissingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissingState_run_fc = { M02_M02_Sweetheartassassin_KissingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissEndState_destroy_fc = { M02_M02_Sweetheartassassin_KissEndState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KissEndState_run_fc = { M02_M02_Sweetheartassassin_KissEndState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_EnterKissPositionState_enter_fc = { M02_M02_Sweetheartassassin_EnterKissPositionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_EnterKissPositionState_destroy_fc = { M02_M02_Sweetheartassassin_EnterKissPositionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_EnterKissPositionState_run_fc = { M02_M02_Sweetheartassassin_EnterKissPositionState_run, sizeof(M02_M02_Sweetheartassassin_EnterKissPositionState_run_Frame), SC_LOCALS_SIZE(M02_M02_Sweetheartassassin_EnterKissPositionState_run_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForKissSignalState_enter_fc = { M02_M02_Sweetheartassassin_WaitForKissSignalState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForKissSignalState_destroy_fc = { M02_M02_Sweetheartassassin_WaitForKissSignalState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForKissSignalState_run_fc = { M02_M02_Sweetheartassassin_WaitForKissSignalState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_TeleportToMarker_fc = { M02_M02_Sweetheartassassin_TeleportToMarker, sizeof(M02_M02_Sweetheartassassin_TeleportToMarker_Frame), SC_LOCALS_SIZE(M02_M02_Sweetheartassassin_TeleportToMarker_Frame, direction), 0 };
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_Frame;
typedef char check_m02_m02_sweetheartassassin_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_fc = { M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel, sizeof(M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KillHitmanCutsceneState_enter_fc = { M02_M02_Sweetheartassassin_KillHitmanCutsceneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KillHitmanCutsceneState_destroy_fc = { M02_M02_Sweetheartassassin_KillHitmanCutsceneState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run_fc = { M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_PullItemFromRightPocket_fc = { M02_M02_Sweetheartassassin_PullItemFromRightPocket, sizeof(M02_M02_Sweetheartassassin_PullItemFromRightPocket_Frame), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_root_run_fc = { M02_M02_Sweetheartassassin_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_enter_fc = { M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_fc = { M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run, sizeof(M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_Frame), SC_LOCALS_SIZE(M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_Frame, counter), 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToWaypointState_enter_fc = { M02_M02_Sweetheartassassin_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WalkToWaypointState_run_fc = { M02_M02_Sweetheartassassin_WalkToWaypointState_run, sizeof(M02_M02_Sweetheartassassin_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M02_M02_Sweetheartassassin_WalkToWaypointState_run_Frame, resultFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WatchForHitmanState_enter_fc = { M02_M02_Sweetheartassassin_WatchForHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Sweetheartassassin_WatchForHitmanState_run_fc = { M02_M02_Sweetheartassassin_WatchForHitmanState_run, sizeof(M02_M02_Sweetheartassassin_WatchForHitmanState_run_Frame), SC_LOCALS_SIZE(M02_M02_Sweetheartassassin_WatchForHitmanState_run_Frame, unknown17), 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_root = { &M02_M02_Sweetheartassassin_root_run_fc, &M02_M02_Sweetheartassassin_root_enter_fc, 0, 0, M02_M02_Sweetheartassassin_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_PullItemOnHitmanState = { &M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_fc, &M02_M02_Sweetheartassassin_PullItemOnHitmanState_enter_fc, 0, M02_M02_Sweetheartassassin_PullItemOnHitmanState_messages, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_WalkToSpotState = { &M02_M02_Sweetheartassassin_WalkToSpotState_run_fc, &M02_M02_Sweetheartassassin_WalkToSpotState_enter_fc, 0, 0, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_WalkToKissSpotState = { &M02_M02_Sweetheartassassin_WalkToKissSpotState_run_fc, &M02_M02_Sweetheartassassin_WalkToKissSpotState_enter_fc, 0, 0, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_IdleState = { &M02_M02_Sweetheartassassin_IdleState_run_fc, &M02_M02_Sweetheartassassin_IdleState_enter_fc, 0, 0, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_KissingState = { &M02_M02_Sweetheartassassin_KissingState_run_fc, &M02_M02_Sweetheartassassin_KissingState_enter_fc, &M02_M02_Sweetheartassassin_KissingState_destroy_fc, M02_M02_Sweetheartassassin_KissingState_messages, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_KissEndState = { &M02_M02_Sweetheartassassin_KissEndState_run_fc, 0, &M02_M02_Sweetheartassassin_KissEndState_destroy_fc, 0, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_EnterKissPositionState = { &M02_M02_Sweetheartassassin_EnterKissPositionState_run_fc, &M02_M02_Sweetheartassassin_EnterKissPositionState_enter_fc, &M02_M02_Sweetheartassassin_EnterKissPositionState_destroy_fc, M02_M02_Sweetheartassassin_EnterKissPositionState_messages, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_WaitForKissSignalState = { &M02_M02_Sweetheartassassin_WaitForKissSignalState_run_fc, &M02_M02_Sweetheartassassin_WaitForKissSignalState_enter_fc, &M02_M02_Sweetheartassassin_WaitForKissSignalState_destroy_fc, M02_M02_Sweetheartassassin_WaitForKissSignalState_messages, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_KillHitmanCutsceneState = { &M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run_fc, &M02_M02_Sweetheartassassin_KillHitmanCutsceneState_enter_fc, &M02_M02_Sweetheartassassin_KillHitmanCutsceneState_destroy_fc, M02_M02_Sweetheartassassin_KillHitmanCutsceneState_messages, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_WaitForCutsceneReadyState = { &M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_fc, &M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_enter_fc, 0, 0, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_WalkToWaypointState = { &M02_M02_Sweetheartassassin_WalkToWaypointState_run_fc, &M02_M02_Sweetheartassassin_WalkToWaypointState_enter_fc, 0, 0, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
const STATECONTROLLER M02_M02_Sweetheartassassin_WatchForHitmanState = { &M02_M02_Sweetheartassassin_WatchForHitmanState_run_fc, &M02_M02_Sweetheartassassin_WatchForHitmanState_enter_fc, 0, M02_M02_Sweetheartassassin_WatchForHitmanState_messages, M02_M02_Sweetheartassassin_functions, 2, 6, &M02_M02_Sweetheartassassin_root, 0 };
static const SCRIPTIMPORT M02_M02_Sweetheartassassin_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Sweetheartassassin_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 cycleCount;
    u8 unknown4[56];
} M02_M02_Sweetheartassassin_KissingState_Variables;
typedef char check_m02_m02_sweetheartassassin_kissingstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Sweetheartassassin_KissingState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M02_M02_Sweetheartassassin_KissingState_Variables kissingState;
    Alllevels_Armed_StateVariables inherited;
} M02_M02_Sweetheartassassin_StateVariables;

const SCRIPTCREATOR __ob_script_M02_M02_Sweetheartassassin = {
    "M02_M02_Sweetheartassassin",
    sizeof(M02_M02_Sweetheartassassin_Variables),
    sizeof(M02_M02_Sweetheartassassin_StateVariables),
    &M02_M02_Sweetheartassassin_root,
    &__ob_script_Alllevels_Armed,
    M02_M02_Sweetheartassassin_virtual_states,
    M02_M02_Sweetheartassassin_ProcessMessage,
    M02_M02_Sweetheartassassin_Initialize,
    M02_M02_Sweetheartassassin_statics,
    M02_M02_Sweetheartassassin_Imports,
    M02_M02_Sweetheartassassin_StaticImports,
    M02_M02_Sweetheartassassin_UnpackResources,
    M02_M02_Sweetheartassassin_UnpackStaticResources,
    M02_M02_Sweetheartassassin_properties
};



f32 M02_M02_Sweetheartassassin_PullItemOnHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->levelControl, MSG_m02_bunnytarget, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Sweetheartassassin_PullItemOnHitmanState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Sweetheartassassin_Variables *vars = pSS->m_pScriptVariables;

    vars->pullCutsceneEnded = 1;
    ScriptImports.Silevelcontrol__Missionfailed("");
}

void M02_M02_Sweetheartassassin_PullItemOnHitmanState_on_m02_hitmanleaveassassinroom(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Human_MakeActorVisible_Frame *callFrame;
    const SCRIPTCREATOR *parentCreator;
    void (*parentProcessMessage)(ScriptState *, u16, void *);

    callFrame = SF.Alloc(sizeof(Alllevels_Human_MakeActorVisible_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->actor = (s32)(Alllevels_Perceptionconverter_savedHitman);
    __ob_rt_call(pSS, &callFrame->header, 9, &Alllevels_Human_MakeActorVisible_fc);
    if (pSS->m_pMessageHandler != NULL) {
loop_3:
        parentCreator = pSS->m_pMessageHandler->m_pParentCreator;
        parentProcessMessage = pSS->m_pMessageHandler->ProcessMessage;
        pSS->m_pMessageHandler = parentCreator;
        if (parentProcessMessage != NULL) {
            parentProcessMessage(pSS, msg, pData);
        } else if (parentCreator != NULL) {
            goto loop_3;
        }
    }
    SF.Free(callFrame);
}

void M02_M02_Sweetheartassassin_PullItemOnHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cutend:
        M02_M02_Sweetheartassassin_PullItemOnHitmanState_on_cutend(pSS, MSG_cutend, pData);
        return;
    case MSG_m02_hitmanleaveassassinroom:
        M02_M02_Sweetheartassassin_PullItemOnHitmanState_on_m02_hitmanleaveassassinroom(pSS, MSG_m02_hitmanleaveassassinroom, pData);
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
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    M02_M02_Sweetheartassassin_PullItemFromRightPocket_Frame M02_M02_Sweetheartassassin_PullItemFromRightPocket;
} M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Children;

f32 M02_M02_Sweetheartassassin_PullItemOnHitmanState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Frame *frame;
    const volatile M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Frame *vframe;
    v3 *direction;
    LocalVarEntry *next;
    M02_M02_Sweetheartassassin_PullItemFromRightPocket_Frame *next2;
    LocalVarEntry *child;
    s32 resume2;
    s32 assassinFlags2;
    u32 self;
    v3 *hitmanOffset;
    v3 *position;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Sweetheartassassin_PullItemOnHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->hitman = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposdir(vframe->hitman, &frame->hitmanPosition, &frame->hitmanDirection);
        pFrame->m_lFunctionIndex = 2;
        return 1.4f;
    case 2:
        next2 = (M02_M02_Sweetheartassassin_PullItemFromRightPocket_Frame *)pFrame->m_pNextVariables;
        next2->pullFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Sweetheartassassin_PullItemFromRightPocket_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        frame->pullResult = (vframe->pullResult & 0xFE) | (((M02_M02_Sweetheartassassin_PullItemFromRightPocket_Frame *)next)->result & 1);
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)next;
            vargs->clip = pScriptVariables->standRelaxedAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 1.6f;
    case 5:
        position = &frame->position;
        direction = &frame->direction;
        hitmanOffset = &frame->hitmanOffset;
        ScriptImports.Zgeom__Getposdir(vframe->hitman, position, direction);
        ScriptImports.Math__Vsub(hitmanOffset, position, &frame->hitmanPosition);
        if (50.0f < ScriptImports.Math__Vlen(hitmanOffset) || ScriptImports.Math__Vdot(&frame->hitmanDirection, direction) < 0.8f) {
            ((Alllevels_Human_MakeActorVisible_Frame *)pFrame->m_pNextVariables)->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_MakeActorVisible_fc);
            return SC_CONTINUE;
        }
        self = pSS->m_rThis;
        messageData = self;
        SF.SendCommand(pScriptVariables->firstCutsceneTarget, MSG_cutsequence_startscene, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
    case 8:
        assassinFlags2 = pScriptVariables->assassinFlags;
        if (!(assassinFlags2 & 0x20)) {
            if (!(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 8;
                return SC_YIELD;
            }
        }
        pScriptVariables->assassinFlags = assassinFlags2 & ~0x20;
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

f32 M02_M02_Sweetheartassassin_OnKnockedUnconscious(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isConscious = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->kissStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_Start");
        pScriptVariables->kissLoopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_Loop");
        pScriptVariables->kissEndAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_End");
        pScriptVariables->idleClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Flirt");
        pScriptVariables->standRelaxedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        pScriptVariables->couplePartnerScript = 0;
        pScriptVariables->isKissing = 0;
        pScriptVariables->flag2A0_9 = 0;
        pScriptVariables->flag2A0_7 = 0;
        pScriptVariables->flag2A0_6 = 0;
        pScriptVariables->kissPathFollowing = 0;
        pScriptVariables->waitingForCutscene = 0;
        pScriptVariables->killCutsceneEnded = 0;
        pScriptVariables->pullCutsceneEnded = 0;
        pScriptVariables->hitmanInRoom = 0;
        pScriptVariables->isConscious = 1;
        pScriptVariables->couplePartnerScript = SF.FindScriptStateByRef(pScriptVariables->partner2, "m02.m02_kissingcouple");
        pScriptVariables->idleState = &M02_M02_Sweetheartassassin_WalkToKissSpotState;
        pScriptVariables->civilianPerception = 1;
        pScriptVariables->armedResponse = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_WalkToSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->returnState = &M02_M02_Sweetheartassassin_WalkToSpotState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_WalkToSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M02_M02_Sweetheartassassin_WalkToSpotState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next;
    LocalVarEntry *child;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Sweetheartassassin_WalkToSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->waypoint = SC_ARGUMENT_WORD(pScriptVariables->spotUsePoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->callFlags = *(volatile u8 *)&next->callFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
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

f32 M02_M02_Sweetheartassassin_WalkToKissSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->kissPathFollowing = 0;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Children;

f32 M02_M02_Sweetheartassassin_WalkToKissSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Frame *frame;
    LocalVarEntry *child;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Sweetheartassassin_WalkToKissSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->kissPoint;
        args->followCallback = NULL;
        args->flag18_0 = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Sweetheartassassin_WaitForKissSignalState;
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

void M02_M02_Sweetheartassassin_Imports(ScriptState *pSS) {
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2AC, sizeof(pScriptVariables->importedRef2AC));
    SF.Input(&pScriptVariables->importedRef2A8, sizeof(pScriptVariables->importedRef2A8));
    SF.Input(&pScriptVariables->importedRef2F4, sizeof(pScriptVariables->importedRef2F4));
    SF.Input(&pScriptVariables->insideCheckTarget, sizeof(pScriptVariables->insideCheckTarget));
    SF.Input(&pScriptVariables->spotUsePoint, sizeof(pScriptVariables->spotUsePoint));
    SF.Input(&pScriptVariables->waypoint, sizeof(pScriptVariables->waypoint));
    SF.Input(&pScriptVariables->secondCutsceneTarget, sizeof(pScriptVariables->secondCutsceneTarget));
    SF.Input(&pScriptVariables->firstCutsceneTarget, sizeof(pScriptVariables->firstCutsceneTarget));
    SF.Input(&pScriptVariables->item2, sizeof(pScriptVariables->item2));
    SF.Input(&pScriptVariables->lookTarget, sizeof(pScriptVariables->lookTarget));
    SF.Input(&pScriptVariables->levelControl, sizeof(pScriptVariables->levelControl));
    SF.Input(&pScriptVariables->pos, sizeof(pScriptVariables->pos));
    SF.Input(&pScriptVariables->marker, sizeof(pScriptVariables->marker));
    SF.Input(&pScriptVariables->watchedActor, sizeof(pScriptVariables->watchedActor));
    SF.Input(&pScriptVariables->kissPoint, sizeof(pScriptVariables->kissPoint));
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
    SF.Input(&pScriptVariables->maxCycles, sizeof(pScriptVariables->maxCycles));
    SF.Input(&pScriptVariables->importedInt2E0, sizeof(pScriptVariables->importedInt2E0));
}

f32 M02_M02_Sweetheartassassin_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Sweetheartassassin_IdleState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 10000.0f;
    case 2:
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

f32 M02_M02_Sweetheartassassin_KissingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;
    M02_M02_Sweetheartassassin_KissingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isKissing = 1;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pStateVariables->cycleCount = 0;
        pScriptVariables->lookAtEnabled = 0;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 500.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_KissingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->assassinFlags & 8)) {
            SF.SendScriptCommand(pScriptVariables->partner2, MSG_evkissinterrupt, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        pScriptVariables->lookAtEnabled = 1;
        pScriptVariables->isKissing = 0;
        pScriptVariables->kissPathFollowing = 0;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Sweetheartassassin_KissingState_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->isKissing = 0;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Sweetheartassassin_WalkToKissSpotState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Sweetheartassassin_KissingState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    u32 visibleObject;
    void (*process)(ScriptState *, u16, void *);
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    visibleObject = payload->subject;
    if ((visibleObject == Alllevels_Perceptionconverter_savedHitman) && (pScriptVariables->perception.level == eInterestlevel_Neutral) && (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, visibleObject) < 120.0f)) {
        pScriptVariables->isKissing = 0;
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Sweetheartassassin_WatchForHitmanState;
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

void M02_M02_Sweetheartassassin_KissingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evkissinterrupt:
        M02_M02_Sweetheartassassin_KissingState_on_evkissinterrupt(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M02_M02_Sweetheartassassin_KissingState_on_objectvisible(pSS, msg, pData);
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

f32 M02_M02_Sweetheartassassin_KissingState_run(ScriptState *pSS) {
    enum { PartnerDoneMessage = MSG_evkisspathfollow };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Sweetheartassassin_Variables *vars = pSS->m_pScriptVariables;
    M02_M02_Sweetheartassassin_KissingState_Variables *state = pSS->m_pStateVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        s32 limit = vars->maxCycles;
        if (state->cycleCount >= limit && limit != 0) {
            SF.SendScriptCommand(vars->partner2, PartnerDoneMessage, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            vars->kissPathFollowing = 1;
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Sweetheartassassin_KissEndState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 7.3199997f;
    case 4:
        if (vars->maxCycles > 0) {
            state->cycleCount++;
        }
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

f32 M02_M02_Sweetheartassassin_KissEndState_destroy(ScriptState *pSS) {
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
} M02_M02_Sweetheartassassin_KissEndState_run_Children;

f32 M02_M02_Sweetheartassassin_KissEndState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Sweetheartassassin_KissEndState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Sweetheartassassin_KissEndState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->kissEndAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Sweetheartassassin_WatchForHitmanState;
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

f32 M02_M02_Sweetheartassassin_EnterKissPositionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isKissing = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_EnterKissPositionState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isKissing = 0;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Sweetheartassassin_EnterKissPositionState_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->isKissing = 0;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Sweetheartassassin_WalkToKissSpotState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Sweetheartassassin_EnterKissPositionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evkissinterrupt:
        M02_M02_Sweetheartassassin_EnterKissPositionState_on_evkissinterrupt(pSS, msg, pData);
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
} M02_M02_Sweetheartassassin_EnterKissPositionState_run_Children;

f32 M02_M02_Sweetheartassassin_EnterKissPositionState_run(ScriptState *pSS) {
    LocalVarEntry *direction;
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_EnterKissPositionState_run_Frame *frame;
    const volatile M02_M02_Sweetheartassassin_EnterKissPositionState_run_Frame *vframe;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *child;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Sweetheartassassin_EnterKissPositionState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Sweetheartassassin_EnterKissPositionState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Sweetheartassassin_EnterKissPositionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Sweetheartassassin_EnterKissPositionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = (LocalVarEntry *)&frame->directionX;
        ScriptImports.Zgeom__Getposdir((REF)pScriptVariables->kissPoint, (v3 *)&frame->positionX, (v3 *)direction);
        ScriptImports.Math__Vneg((v3 *)direction);
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, pScriptVariables->kissStartAnim, (REF)pScriptVariables->kissPoint, (v3 *)&frame->positionX);
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = pScriptVariables->kissStartAnim;
        *(volatile s32 *)&next->pos.x = vframe->positionX;
        *(volatile s32 *)&next->pos.y = vframe->positionY;
        *(volatile s32 *)&next->pos.z = vframe->positionZ;
        *(volatile s32 *)&next->dir.x = vframe->directionX;
        *(volatile s32 *)&next->dir.y = vframe->directionY;
        *(volatile s32 *)&next->dir.z = vframe->directionZ;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
            vargs->blendOut = -1.0f;
            vargs->start = 0.0f;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = 1;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Sweetheartassassin_KissingState;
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

f32 M02_M02_Sweetheartassassin_WaitForKissSignalState_enter(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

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
        pScriptVariables->isKissing = 1;
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_WaitForKissSignalState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isKissing = 0;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Sweetheartassassin_WaitForKissSignalState_on_evkissgo(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Sweetheartassassin_EnterKissPositionState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Sweetheartassassin_WaitForKissSignalState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evkissgo:
        M02_M02_Sweetheartassassin_WaitForKissSignalState_on_evkissgo(pSS, msg, pData);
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

f32 M02_M02_Sweetheartassassin_WaitForKissSignalState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
    case 2:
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

void M02_M02_Sweetheartassassin_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 assassinFlags2;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    assassinFlags2 = pScriptVariables->assassinFlags;
    if (!(assassinFlags2 & 0x40)) {
        pScriptVariables->assassinFlags = assassinFlags2 | 0x40;
        SF.SendCommand(pScriptVariables->insideCheckTarget, MSG_checkinsideenter, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Sweetheartassassin_WalkToSpotState;
        __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M02_M02_Sweetheartassassin_on_evkissgoonpathfollow(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M02_M02_Sweetheartassassin_on_evkisspathfollow(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        pScriptVariables->kissPathFollowing = 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Sweetheartassassin_KissEndState;
        __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M02_M02_Sweetheartassassin_on_m02_hitmanenterassassinroom(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInRoom = 1;
}

void M02_M02_Sweetheartassassin_on_m02_hitmanleaveassassinroom(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInRoom = 0;
}

void M02_M02_Sweetheartassassin_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    u32 perceivedActor;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if ((u32)payload->level >= eInterestlevel_Strange) {
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    perceivedActor = payload->source;
    if (((perceivedActor != pScriptVariables->watchedActor) || (payload->type != ePerceptionType_CorpseVisible) || (ScriptImports.Zactor__Isunconscious(perceivedActor) == 0)) && ((payload->source != pScriptVariables->watchedActor) || (payload->type != ePerceptionType_Sound_Moaning))) {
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

void M02_M02_Sweetheartassassin_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (payload->event == 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Sweetheartassassin_WalkToKissSpotState;
        __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M02_M02_Sweetheartassassin_TeleportToMarker(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_TeleportToMarker_Frame *frame;
    const volatile M02_M02_Sweetheartassassin_TeleportToMarker_Frame *vframe;
    v3 *position;
    v3 *direction;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Sweetheartassassin_TeleportToMarker_Frame *)pFrame;
    vframe = (const volatile M02_M02_Sweetheartassassin_TeleportToMarker_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    position = &frame->position;
    direction = &frame->direction;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->marker = pScriptVariables->marker;
        ScriptImports.Zgeom__Getposdir(vframe->marker, position, direction);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, position, direction);
        ScriptImports.Pathfinder__Teleportboid(pSS->m_rThis, position);
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M02_M02_Sweetheartassassin_AdjustSoundPerceptionLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)vframe->level >= 2U || vframe->perception.type != ePerceptionType_Sound_FootStep) {
            frame->result = vframe->level;
        }
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Sweetheartassassin_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M02_M02_Sweetheartassassin_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M02_M02_Sweetheartassassin_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_perception:
        M02_M02_Sweetheartassassin_on_perception(pSS, msg, pData);
        return;
    case MSG_evkissgoonpathfollow:
        M02_M02_Sweetheartassassin_on_evkissgoonpathfollow(pSS, msg, pData);
        return;
    case MSG_m02_hitmanleaveassassinroom:
        M02_M02_Sweetheartassassin_on_m02_hitmanleaveassassinroom(pSS, msg, pData);
        return;
    case MSG_m02_hitmanenterassassinroom:
        M02_M02_Sweetheartassassin_on_m02_hitmanenterassassinroom(pSS, msg, pData);
        return;
    case MSG_evkisspathfollow:
        M02_M02_Sweetheartassassin_on_evkisspathfollow(pSS, msg, pData);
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

f32 M02_M02_Sweetheartassassin_KillHitmanCutsceneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isConscious = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_KillHitmanCutsceneState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Sweetheartassassin_KillHitmanCutsceneState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->killCutsceneEnded = 1;
}

void M02_M02_Sweetheartassassin_KillHitmanCutsceneState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cutend:
        M02_M02_Sweetheartassassin_KillHitmanCutsceneState_on_cutend(pSS, msg, pData);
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
    M02_M02_Sweetheartassassin_TeleportToMarker_Frame M02_M02_Sweetheartassassin_TeleportToMarker;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run_Children;

f32 M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Sweetheartassassin_KillHitmanCutsceneState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        ScriptImports.Silevelcontrol__Copyhmtoref(pScriptVariables->pos);
        self = pSS->m_rThis;
        messageData = self;
        SF.SendCommand(pScriptVariables->secondCutsceneTarget, MSG_cutsequence_startscene, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 0.4f;
    case 3:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/SweetheartAssassinKillHM/M02_SAKHM_01SweetAss");
        pFrame->m_lFunctionIndex = 4;
        return 0.5f;
    case 4:
    case 5:
        if (!(pScriptVariables->assassinFlags & 0x10) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 5;
            return SC_YIELD;
        }
        __ob_rt_call(pSS, pFrame, 6, &M02_M02_Sweetheartassassin_TeleportToMarker_fc);
        return SC_CONTINUE;
    case 6:
        ScriptImports.Silevelcontrol__Copyhmtoref(pScriptVariables->pos);
        pScriptVariables->killCutsceneEnded = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Sweetheartassassin_PullItemOnHitmanState;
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

f32 M02_M02_Sweetheartassassin_PullItemFromRightPocket(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Zhm3Actor__Pullitemfromrightpocket(pSS->m_rThis, pScriptVariables->item2);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Sweetheartassassin_root_enter_fc);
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

void M02_M02_Sweetheartassassin_StaticImports(ScriptState *pSS) {
}

void M02_M02_Sweetheartassassin_Initialize(void) {
}

void M02_M02_Sweetheartassassin_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Sweetheartassassin_UnpackStaticResources(ScriptState *pSS) {
}

f32 M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->waitingForCutscene = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_Frame *frame;
    const volatile M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_Frame *vframe;
    LocalVarEntry *child;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Sweetheartassassin_WaitForCutsceneReadyState_run_Frame *)pFrame;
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
        frame->counter = 0;
    case 2:
    case 3:
loop_check:
        if (vframe->counter < 0x1388) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            if ((pScriptVariables->assassinFlags & 3) == 3) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Sweetheartassassin_KillHitmanCutsceneState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 1.5f;
        } else {
        case 7:
        default:
            pFrame->m_lFunctionIndex = 1;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
        }
        return 0.0f;
    case 6:
        frame->counter = vframe->counter + 1;
        goto loop_check;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M02_M02_Sweetheartassassin_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Sweetheartassassin_WalkToWaypointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Sweetheartassassin_WalkToWaypointState_run_Children;

f32 M02_M02_Sweetheartassassin_WalkToWaypointState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 padding[3];
        ScriptArgumentWord moveResult;
    } WaitFrame;
    typedef volatile struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runArrivalCallback : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x24) ? 1 : -1];
    enum { Turned = 1 };
    enum { TurnToTarget = 50 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M02_M02_Sweetheartassassin_WalkToWaypointState_run_Children);
    u16 turnSize;
    const M02_M02_Sweetheartassassin_Variables *variables;
    WaitFrame *wait;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    wait = (WaitFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        turnSize = SC_VIRTUAL_FUNCTION(pSS, TurnToTarget)->m_lInputSize;
        if (frameSize < turnSize) {
            frameSize = turnSize;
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
        ((MoveArguments *)pFrame->m_pNextVariables)->waypoint = variables->waypoint;
        ((MoveArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        ((MoveArguments *)pFrame->m_pNextVariables)->runArrivalCallback = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile WaitFrame *)wait)->moveResult = ((MoveArguments *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->target = variables->lookTarget;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, TurnToTarget));
        return SC_CONTINUE;
    case 3:
        wait->resultFlags = (((volatile WaitFrame *)wait)->resultFlags & ~Turned) |
            (((const WaitFrame *)pFrame->m_pNextVariables)->resultFlags & Turned);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Sweetheartassassin_WaitForCutsceneReadyState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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

f32 M02_M02_Sweetheartassassin_WatchForHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Sweetheartassassin_WaitForCutsceneReadyState;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Sweetheartassassin_WatchForHitmanState_on_m02_hmnearkiss(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Sweetheartassassin_WalkToWaypointState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Sweetheartassassin_WatchForHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m02_hmnearkiss:
        M02_M02_Sweetheartassassin_WatchForHitmanState_on_m02_hmnearkiss(pSS, msg, pData);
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
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Sweetheartassassin_WatchForHitmanState_run_Children;

f32 M02_M02_Sweetheartassassin_WatchForHitmanState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
    } TurnResultFrame;
    enum { TurnedToHitman = 1,
        StopMatchingAnimation = 1 };
    LocalVarEntry *pFrame;
    M02_M02_Sweetheartassassin_WatchForHitmanState_run_Frame *frame;
    volatile M02_M02_Sweetheartassassin_WatchForHitmanState_run_Frame *vframe;
    LocalVarEntry *child;
    const M02_M02_Sweetheartassassin_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Sweetheartassassin_WatchForHitmanState_run_Frame *)pFrame;
    vframe = (volatile M02_M02_Sweetheartassassin_WatchForHitmanState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Sweetheartassassin_WatchForHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Sweetheartassassin_WatchForHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->resultFlags = (frame->resultFlags & ~TurnedToHitman) |
            (((const volatile TurnResultFrame *)pFrame->m_pNextVariables)->resultFlags & TurnedToHitman);
        pFrame->m_lFunctionIndex = 3;
        return 1.0f;
    case 3:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->idleClip;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = StopMatchingAnimation;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Sweetheartassassin_WalkToWaypointState;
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
