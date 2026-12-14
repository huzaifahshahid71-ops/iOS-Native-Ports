#include "openblood/decompiled.h"
#include "M11_M11_Friskguard.h"
#include "M11_M11_Baseguard.h"

#define M11_M11_FRISKGUARDVIP_VARIABLES \
    M11_M11_FRISKGUARD_VARIABLES \
    REF distanceCheckTarget; \
    REF projectorRef; \
    REF projectorController; \
    REF helpTarget; \
    REF friskTarget2;

typedef struct {
    M11_M11_FRISKGUARDVIP_VARIABLES
} M11_M11_Friskguardvip_Variables;
typedef char check_m11_m11_friskguardvip_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguardvip_Variables) == 0x334) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 alertAnimationCount;
    s32 approachResult;
} M11_M11_Friskguardvip_RunToFriskTargetState_run_Frame;
typedef char check_m11_m11_friskguardvip_runtofrisktargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguardvip_RunToFriskTargetState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 alienHandle;
    s32 moveResult;
} M11_M11_Friskguardvip_CheckProjectorState_run_Frame;
typedef char check_m11_m11_friskguardvip_checkprojectorstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Friskguardvip_CheckProjectorState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakAttackingPain_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguard_EnterIdle_fc;
extern const FUNCTIONCONTROLLER M11_M11_Friskguard_FindMatchingSuit_fc;
extern const FUNCTIONCONTROLLER M11_M11_Friskguard_root_enter_fc;
extern const STATECONTROLLER M11_M11_Friskguard_WalkToFriskPostState;
extern const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayGarageElevatorOneLiner_fc;
extern const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsGuardRemark_fc;
extern const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanAsWorkerRemark_fc;
extern const FUNCTIONCONTROLLER M11_M11_Friskguard_PlayHitmanBackstageRemark_fc;
extern const FUNCTIONCONTROLLER M11_M11_Friskguard_SpeakTrespassWarning_fc;
extern const SCRIPTCREATOR __ob_script_M11_M11_Friskguard;
extern const STATECONTROLLER M11_M11_Friskguard_root;
void M11_M11_Friskguard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
extern anim Alllevels_Human_savedAnim_Hero_Generic_PushButtonLeft;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M11_M11_Friskguardvip_savedIdleStarted;
extern u8 M11_M11_Friskguardvip_savedInterceptionActive;
extern u8 M11_M11_Friskguardvip_savedHitmanInside;
extern u8 M11_M11_Friskguardvip_savedProjectorOn;
extern u8 M11_M11_Friskguardvip_savedArrangerInVipRoom;

const FUNCTIONCONTROLLER M11_M11_Friskguardvip_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_RunToFriskTargetState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_RunToFriskTargetState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_RunToFriskTargetState_run_fc;
const STATECONTROLLER M11_M11_Friskguardvip_RunToFriskTargetState;
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_AfterFriskTurn_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_root_run_fc;
const STATECONTROLLER M11_M11_Friskguardvip_root;
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_CheckProjectorState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_CheckProjectorState_run_fc;
const STATECONTROLLER M11_M11_Friskguardvip_CheckProjectorState;
f32 M11_M11_Friskguardvip_root_enter(ScriptState *pSS);
f32 M11_M11_Friskguardvip_RunToFriskTargetState_enter(ScriptState *pSS);
f32 M11_M11_Friskguardvip_RunToFriskTargetState_destroy(ScriptState *pSS);
void M11_M11_Friskguardvip_RunToFriskTargetState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Friskguardvip_RunToFriskTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Friskguardvip_RunToFriskTargetState_run(ScriptState *pSS);
void M11_M11_Friskguardvip_Imports(ScriptState *pSS);
void M11_M11_Friskguardvip_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Friskguardvip_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Friskguardvip_on_evm11projectorturnedonhelparrangerandcia(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Friskguardvip_on_evm11_arrangerinviproomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Friskguardvip_on_evm11_arrangerinviproomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Friskguardvip_on_evm11_projectorturnedoff(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Friskguardvip_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Friskguardvip_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Friskguardvip_AfterFriskTurn(ScriptState *pSS);
f32 M11_M11_Friskguardvip_root_run(ScriptState *pSS);
void M11_M11_Friskguardvip_StaticImports(ScriptState *pSS);
void M11_M11_Friskguardvip_Initialize(void);
f32 M11_M11_Friskguardvip_CheckProjectorState_enter(ScriptState *pSS);
f32 M11_M11_Friskguardvip_CheckProjectorState_run(ScriptState *pSS);
void M11_M11_Friskguardvip_UnpackResources(ScriptState *pSS);
void M11_M11_Friskguardvip_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Friskguardvip_functions[] = {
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
    &M11_M11_Friskguardvip_AfterFriskTurn_fc,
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
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M11_M11_Friskguardvip_virtual_states[] = {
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
    &M11_M11_Friskguardvip_CheckProjectorState,
};
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_root_enter_fc = { M11_M11_Friskguardvip_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_RunToFriskTargetState_enter_fc = { M11_M11_Friskguardvip_RunToFriskTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_RunToFriskTargetState_destroy_fc = { M11_M11_Friskguardvip_RunToFriskTargetState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_RunToFriskTargetState_run_fc = { M11_M11_Friskguardvip_RunToFriskTargetState_run, sizeof(M11_M11_Friskguardvip_RunToFriskTargetState_run_Frame), SC_LOCALS_SIZE(M11_M11_Friskguardvip_RunToFriskTargetState_run_Frame, alertAnimationCount), 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_AfterFriskTurn_fc = { M11_M11_Friskguardvip_AfterFriskTurn, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_root_run_fc = { M11_M11_Friskguardvip_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_CheckProjectorState_enter_fc = { M11_M11_Friskguardvip_CheckProjectorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Friskguardvip_CheckProjectorState_run_fc = { M11_M11_Friskguardvip_CheckProjectorState_run, sizeof(M11_M11_Friskguardvip_CheckProjectorState_run_Frame), SC_LOCALS_SIZE(M11_M11_Friskguardvip_CheckProjectorState_run_Frame, alienHandle), 0 };
const STATECONTROLLER M11_M11_Friskguardvip_root = { &M11_M11_Friskguardvip_root_run_fc, &M11_M11_Friskguardvip_root_enter_fc, 0, 0, M11_M11_Friskguardvip_functions, 1, 8, &M11_M11_Friskguard_root, 0 };
const STATECONTROLLER M11_M11_Friskguardvip_RunToFriskTargetState = { &M11_M11_Friskguardvip_RunToFriskTargetState_run_fc, &M11_M11_Friskguardvip_RunToFriskTargetState_enter_fc, &M11_M11_Friskguardvip_RunToFriskTargetState_destroy_fc, M11_M11_Friskguardvip_RunToFriskTargetState_messages, M11_M11_Friskguardvip_functions, 2, 8, &M11_M11_Friskguardvip_root, 0 };
const STATECONTROLLER M11_M11_Friskguardvip_CheckProjectorState = { &M11_M11_Friskguardvip_CheckProjectorState_run_fc, &M11_M11_Friskguardvip_CheckProjectorState_enter_fc, 0, 0, M11_M11_Friskguardvip_functions, 2, 8, &M11_M11_Friskguardvip_root, 0 };
static const SCRIPTIMPORT M11_M11_Friskguardvip_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M11_M11_Friskguardvip_savedIdleStarted;
extern u8 M11_M11_Friskguardvip_savedInterceptionActive;
extern u8 M11_M11_Friskguardvip_savedProjectorOn;
extern u8 M11_M11_Friskguardvip_savedHitmanInside;
extern u8 M11_M11_Friskguardvip_savedArrangerInVipRoom;
static const SAVEGAMESTATICS M11_M11_Friskguardvip_statics[] = { { SGST_RAW, sizeof(M11_M11_Friskguardvip_savedIdleStarted), &M11_M11_Friskguardvip_savedIdleStarted }, { SGST_RAW, sizeof(M11_M11_Friskguardvip_savedInterceptionActive), &M11_M11_Friskguardvip_savedInterceptionActive }, { SGST_RAW, sizeof(M11_M11_Friskguardvip_savedProjectorOn), &M11_M11_Friskguardvip_savedProjectorOn }, { SGST_RAW, sizeof(M11_M11_Friskguardvip_savedHitmanInside), &M11_M11_Friskguardvip_savedHitmanInside }, { SGST_RAW, sizeof(M11_M11_Friskguardvip_savedArrangerInVipRoom), &M11_M11_Friskguardvip_savedArrangerInVipRoom }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Friskguardvip = {
    "M11_M11_Friskguardvip",
    sizeof(M11_M11_Friskguardvip_Variables),
    sizeof(M11_M11_Baseguard_StateVariables),
    &M11_M11_Friskguardvip_root,
    &__ob_script_M11_M11_Friskguard,
    M11_M11_Friskguardvip_virtual_states,
    M11_M11_Friskguardvip_ProcessMessage,
    M11_M11_Friskguardvip_Initialize,
    M11_M11_Friskguardvip_statics,
    M11_M11_Friskguardvip_Imports,
    M11_M11_Friskguardvip_StaticImports,
    M11_M11_Friskguardvip_UnpackResources,
    M11_M11_Friskguardvip_UnpackStaticResources,
    M11_M11_Friskguardvip_properties
};

f32 M11_M11_Friskguardvip_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    M11_M11_Friskguardvip_Variables *variables;
    ScriptBool *idleStarted = (ScriptBool *)&M11_M11_Friskguardvip_savedIdleStarted;
    ScriptBool *interceptionActive = (ScriptBool *)&M11_M11_Friskguardvip_savedInterceptionActive;
    ScriptBool *projectorOn = (ScriptBool *)&M11_M11_Friskguardvip_savedProjectorOn;
    ScriptBool *arrangerInVipRoom = (ScriptBool *)&M11_M11_Friskguardvip_savedArrangerInVipRoom;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Friskguard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->idleState = &M11_M11_Friskguard_WalkToFriskPostState;
        *idleStarted = 0;
        *interceptionActive = 0;
        *projectorOn = 0;
        *arrangerInVipRoom = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguardvip_RunToFriskTargetState_enter(ScriptState *pSS) {
    volatile Alllevels_Perceptionconverter_StorePerception_Frame *perception;
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    M11_M11_Friskguardvip_Variables *variables;
    f32 allocationFailure;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(ScriptPerceptionArguments));
        pFrame->m_pNextVariables = childFrame;
        allocationFailure = 0.0f;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return allocationFailure;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptPerceptionArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        perception = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        variables->idleState = pSS->m_pStateController;
        perception->type = ePerceptionType_InterestPoint;
        perception->level = eInterestlevel_Suspicious;
        perception->target = 0;
        M11_M11_Friskguardvip_savedInterceptionActive = 1;
        perception->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguardvip_RunToFriskTargetState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        (M11_M11_Friskguardvip_savedInterceptionActive) = 0;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Friskguardvip_RunToFriskTargetState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF visible;
        s32 data;
        s32 extraData;
    } ObjectVisibleMessage;
    typedef struct {
        ScriptPerceptionArguments arguments;
        ScriptPerception result;
    } PerceptionCallFrame;
    LocalVarEntry *frame = SF.Alloc(sizeof(PerceptionCallFrame));
    const ObjectVisibleMessage *payload = pData;
    REF visible;

    if (frame == NULL) {
        ZDebugBreak();
    }
    visible = payload->visible;
    if (visible == Alllevels_Perceptionconverter_savedHitman) {
        volatile ScriptPerceptionArguments *perception = (volatile ScriptPerceptionArguments *)frame;
        perception->type = ePerceptionType_HitmanVisible;
        perception->level = eInterestlevel_Threatening;
        perception->source = visible;
        perception->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, frame, 10, &SendPerception_fc);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*processMessage)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (processMessage != NULL) {
                processMessage(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M11_M11_Friskguardvip_RunToFriskTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M11_M11_Friskguardvip_RunToFriskTargetState_on_objectvisible(pSS, msg, pData);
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

f32 M11_M11_Friskguardvip_RunToFriskTargetState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry entry;
        s32 result;
        u8 turnTowardTarget : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *onArrival;
        u8 approachLocals[0x10];
    } ApproachFrame;
    enum { WeaponDrawn = 1 << 28,
        AlertAnimationMode = 1,
        AlertAnimationLimit = 6 };
    const FUNCTIONCONTROLLER *friskUpdate;
    LocalVarEntry *pFrame;
    volatile M11_M11_Friskguardvip_RunToFriskTargetState_run_Frame *intercept;
    volatile Alllevels_Human_DrawWeapon_Frame *draw;
    volatile Alllevels_Basefunc_RunToWaypoint_Frame *approach;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *alert;
    LocalVarEntry *childFrame;
    u16 frameSize = sizeof(ApproachFrame);
    u16 updateSize;
    M11_M11_Friskguardvip_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    intercept = (volatile M11_M11_Friskguardvip_RunToFriskTargetState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        updateSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < updateSize) {
            frameSize = updateSize;
        }
        childFrame = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->weaponType != 0) {
            if (!(variables->actorFlags & WeaponDrawn)) {
                draw = (volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables;
                draw->waitForLinkAction = 1;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
                return SC_CONTINUE;
            }
        }
    case 2:
        approach = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->friskTarget2;
        approach->followUp = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        variables->idleState = &M11_M11_Friskguard_WalkToFriskPostState;
        intercept->approachResult = ((s32)((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        intercept->alertAnimationCount = 0;
    case 4:
    case 7:
playAlertAnimation:
        if (intercept->alertAnimationCount < AlertAnimationLimit) {
            alert = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            alert->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
            alert->playbackMode = AlertAnimationMode;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 8:
        friskUpdate = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 9, friskUpdate);
        return SC_CONTINUE;
    case 5:
    case 6:
        intercept->alertAnimationCount += 1;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto playAlertAnimation;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 9:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

void M11_M11_Friskguardvip_Imports(ScriptState *pSS) {
    M11_M11_Friskguardvip_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M11_M11_Friskguard_Imports(pSS);
    SF.Input(&pScriptVariables->friskTarget2, sizeof(pScriptVariables->friskTarget2));
    SF.Input(&pScriptVariables->helpTarget, sizeof(pScriptVariables->helpTarget));
    SF.Input(&pScriptVariables->projectorRef, sizeof(pScriptVariables->projectorRef));
    SF.Input(&pScriptVariables->projectorController, sizeof(pScriptVariables->projectorController));
    SF.Input(&pScriptVariables->distanceCheckTarget, sizeof(pScriptVariables->distanceCheckTarget));
}

void M11_M11_Friskguardvip_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    (M11_M11_Friskguardvip_savedHitmanInside) = 1;
}

void M11_M11_Friskguardvip_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    (M11_M11_Friskguardvip_savedHitmanInside) = 0;
}

void M11_M11_Friskguardvip_on_evm11projectorturnedonhelparrangerandcia(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptBool *interceptionActive = (ScriptBool *)&M11_M11_Friskguardvip_savedInterceptionActive;
    const M11_M11_Friskguardvip_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (variables->friskTarget2 != 0 && !*interceptionActive && variables->perception.level < eInterestlevel_Threatening) {
        ((ScriptStateChangeArguments *)frame)->target = &M11_M11_Friskguardvip_RunToFriskTargetState;
        __ob_rt_call_state(pSS, frame, 9, &__ob_rt_change_state);
    } else if (variables->helpTarget != 0 && variables->perception.level < eInterestlevel_Threatening) {
        ((ScriptStateChangeArguments *)frame)->target = &M11_M11_Friskguardvip_CheckProjectorState;
        __ob_rt_call_state(pSS, frame, 0xA, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M11_M11_Friskguardvip_on_evm11_arrangerinviproomenter(ScriptState *pSS, ZMSG msg, void *pData) {
    (M11_M11_Friskguardvip_savedArrangerInVipRoom) = 1;
}

void M11_M11_Friskguardvip_on_evm11_arrangerinviproomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    (M11_M11_Friskguardvip_savedArrangerInVipRoom) = 0;
}

void M11_M11_Friskguardvip_on_evm11_projectorturnedoff(ScriptState *pSS, ZMSG msg, void *pData) {
    (M11_M11_Friskguardvip_savedProjectorOn) = 0;
}

void M11_M11_Friskguardvip_on_evm11_projectorturnedon(ScriptState *pSS, ZMSG msg, void *pData) {
    (M11_M11_Friskguardvip_savedProjectorOn) = 1;
}

void M11_M11_Friskguardvip_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Friskguardvip_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_evm11_projectorturnedon:
        M11_M11_Friskguardvip_on_evm11_projectorturnedon(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M11_M11_Friskguardvip_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_evm11_arrangerinviproomenter:
        M11_M11_Friskguardvip_on_evm11_arrangerinviproomenter(pSS, msg, pData);
        return;
    case MSG_evm11projectorturnedonhelparrangerandcia:
        M11_M11_Friskguardvip_on_evm11projectorturnedonhelparrangerandcia(pSS, msg, pData);
        return;
    case MSG_evm11_arrangerinviproomleave:
        M11_M11_Friskguardvip_on_evm11_arrangerinviproomleave(pSS, msg, pData);
        return;
    case MSG_evm11_projectorturnedoff:
        M11_M11_Friskguardvip_on_evm11_projectorturnedoff(pSS, msg, pData);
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

f32 M11_M11_Friskguardvip_AfterFriskTurn(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Friskguardvip_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!((M11_M11_Friskguardvip_savedArrangerInVipRoom) & 0xFF) && 350.0f < ScriptImports.Scene__Getdistancebetweenobjects(Alllevels_Perceptionconverter_savedHitman, pScriptVariables->distanceCheckTarget)) {
            if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
                break;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/FriskSearchSuitcase/M11_FSS_02PG");
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Friskguardvip_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Friskguardvip_root_enter_fc);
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

void M11_M11_Friskguardvip_StaticImports(ScriptState *pSS) {
}

void M11_M11_Friskguardvip_Initialize(void) {
}

f32 M11_M11_Friskguardvip_CheckProjectorState_enter(ScriptState *pSS) {
    volatile Alllevels_Perceptionconverter_StorePerception_Frame *perception;
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    M11_M11_Friskguardvip_Variables *variables;
    f32 allocationFailure;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(ScriptPerceptionArguments));
        pFrame->m_pNextVariables = childFrame;
        allocationFailure = 0.0f;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return allocationFailure;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptPerceptionArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        perception = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        variables->idleState = pSS->m_pStateController;
        perception->type = ePerceptionType_InterestPoint;
        perception->level = eInterestlevel_Suspicious;
        perception->target = 0;
        perception->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
} M11_M11_Friskguardvip_CheckProjectorState_run_Children;

f32 M11_M11_Friskguardvip_CheckProjectorState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct FriskGuardVipVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *defaultState;
        u8 pad_02C[0x2F8];
        REF projectorRef;
        REF projectorController;
        REF projectorWaypoint;
    };
    struct ProjectorCheckFrame {
        LocalVarEntry header;
        volatile u32 alienHandle;
        volatile s32 moveResult;
    };
    struct StandAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct UpperBodyAnimArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    typedef char check_friskvip_s2_layout[(sizeof(void *) != 4 || (sizeof(struct FriskGuardVipVars) == 0x330 && sizeof(struct ProjectorCheckFrame) == 0x1C && sizeof(struct StandAnimArgs) == 0x1C && sizeof(struct MoveToPointArgs) == 0x24 && sizeof(struct UpperBodyAnimArgs) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Friskguardvip_Variables *vars = pSS->m_pScriptVariables;
    struct ProjectorCheckFrame *frame = (struct ProjectorCheckFrame *)pFrame;
    u16 frameSize = sizeof(M11_M11_Friskguardvip_CheckProjectorState_run_Children);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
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
        if (!(*(_Bool *)&M11_M11_Friskguardvip_savedIdleStarted)) {
            volatile struct StandAnimArgs *animArgs = (volatile struct StandAnimArgs *)pFrame->m_pNextVariables;
            *(_Bool *)&M11_M11_Friskguardvip_savedIdleStarted = 1;
            animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        case 2:
            pFrame->m_lFunctionIndex = 3;
            return 2.0f;
        }
    case 3: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->helpTarget;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4: {
        struct MoveToPointArgs *moveArgs = (struct MoveToPointArgs *)pFrame->m_pNextVariables;
        frame->moveResult = moveArgs->result;
        if (*(_Bool *)&M11_M11_Friskguardvip_savedProjectorOn) {
            volatile struct StandAnimArgs *animArgs = (volatile struct StandAnimArgs *)moveArgs;
            animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        case 5: {
            volatile struct UpperBodyAnimArgs *ubArgs = (volatile struct UpperBodyAnimArgs *)pFrame->m_pNextVariables;
            ubArgs->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
            ubArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
        case 6: {
            volatile struct StandAnimArgs *pushArgs = (volatile struct StandAnimArgs *)pFrame->m_pNextVariables;
            pushArgs->clip = Alllevels_Human_savedAnim_Hero_Generic_PushButtonLeft;
            pushArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        case 7: {
            ScriptState *projectorState;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            frame->alienHandle = SF.FindScriptStateByRef(vars->projectorController, "m11.m11_projectorcontroller");
            projectorState = SF.GetAlienScriptState(frame->alienHandle);
            if (projectorState == NULL) {
                return SC_TERMINATE;
            }
            ((ScriptFlagWord *)projectorState->m_pScriptVariables)->bits.b0 = 0;
            SF.SendCommand(vars->projectorRef, MSG_deactivate, NULL, pSS->m_rThis);
            *(_Bool *)&M11_M11_Friskguardvip_savedIdleStarted = 0;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
        }
        vars->idleState = &M11_M11_Friskguard_WalkToFriskPostState;
        __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    }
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

void M11_M11_Friskguardvip_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Friskguardvip_UnpackStaticResources(ScriptState *pSS) {
}
