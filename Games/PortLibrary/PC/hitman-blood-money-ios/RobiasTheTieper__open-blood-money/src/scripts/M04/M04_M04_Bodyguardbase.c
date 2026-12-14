#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M04_M04_BODYGUARDBASE_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    u8 unknown2DC[4]; \
    s32 currentGuardPoint; \
    s32 guardPoint1; \
    s32 guardPoint2; \
    sptr unknown2EC; \
    REF pointList; \
    anim rareIdleAnim; \
    anim commonIdleAnim; \
    v3 formationPos; \
    REF vipTarget;

typedef struct {
    M04_M04_BODYGUARDBASE_VARIABLES
} M04_M04_Bodyguardbase_Variables;
typedef char check_m04_m04_bodyguardbase_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Bodyguardbase_Variables) == 0x308) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 resultMode;
    REF target;
    s32 count;
    s32 nr;
    f32 distancetoobject;
    f32 distancetoobject2;
    u32 ref;
    u32 ref2;
} M04_M04_Bodyguardbase_FindNearestPointInList_Frame;
typedef char check_m04_m04_bodyguardbase_findnearestpointinlist_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Bodyguardbase_FindNearestPointInList_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 computedMode;
    s32 targetMode;
    REF vipWaypoint;
} M04_M04_Bodyguardbase_EscortVipState_run_Frame;
typedef char check_m04_m04_bodyguardbase_escortvipstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Bodyguardbase_EscortVipState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
    f32 distToFormation;
    f32 roll;
} M04_M04_Bodyguardbase_FollowVipState_run_Frame;
typedef char check_m04_m04_bodyguardbase_followvipstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Bodyguardbase_FollowVipState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M04_M04_Bodyguardbase_WalkToGuardPointState_run_Frame;
typedef char check_m04_m04_bodyguardbase_walktoguardpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Bodyguardbase_WalkToGuardPointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
    s32 walkResult;
} M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Frame;
typedef char check_m04_m04_bodyguardbase_movetoformationpositionstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToPositionWaitingForElevator_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetPathStatus_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_EscortVipState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_EscortVipState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_EscortVipState_run_fc;
const STATECONTROLLER M04_M04_Bodyguardbase_EscortVipState;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_MoveToPosition_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_FollowVipState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_FollowVipState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_FollowVipState_run_fc;
const STATECONTROLLER M04_M04_Bodyguardbase_FollowVipState;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_FindNearestPointInList_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_WalkToGuardPointState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_WalkToGuardPointState_run_fc;
const STATECONTROLLER M04_M04_Bodyguardbase_WalkToGuardPointState;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_root_run_fc;
const STATECONTROLLER M04_M04_Bodyguardbase_root;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_MoveToFormationPositionState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_MoveToFormationPositionState_run_fc;
const STATECONTROLLER M04_M04_Bodyguardbase_MoveToFormationPositionState;
f32 M04_M04_Bodyguardbase_root_enter(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_EscortVipState_enter(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_EscortVipState_destroy(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_EscortVipState_run(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_MoveToPosition(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_FollowVipState_enter(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_FollowVipState_destroy(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_FollowVipState_run(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_FindNearestPointInList(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_WalkToGuardPointState_enter(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_WalkToGuardPointState_run(ScriptState *pSS);
void M04_M04_Bodyguardbase_Imports(ScriptState *pSS);
void M04_M04_Bodyguardbase_on_escort(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Bodyguardbase_on_guardpoint1(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Bodyguardbase_on_guardpoint2(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Bodyguardbase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Bodyguardbase_root_run(ScriptState *pSS);
void M04_M04_Bodyguardbase_StaticImports(ScriptState *pSS);
void M04_M04_Bodyguardbase_Initialize(void);
f32 M04_M04_Bodyguardbase_MoveToFormationPositionState_enter(ScriptState *pSS);
f32 M04_M04_Bodyguardbase_MoveToFormationPositionState_run(ScriptState *pSS);
void M04_M04_Bodyguardbase_UnpackResources(ScriptState *pSS);
void M04_M04_Bodyguardbase_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Bodyguardbase_functions[] = {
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
    &M04_M04_Bodyguardbase_MoveToPosition_fc,
};
enum {
    VSlot_WalkToLocation = 20
};
static const STATECONTROLLER *const M04_M04_Bodyguardbase_virtual_states[] = {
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
    &M04_M04_Bodyguardbase_MoveToFormationPositionState,
    &M04_M04_Bodyguardbase_WalkToGuardPointState,
};
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_root_enter_fc = { M04_M04_Bodyguardbase_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_EscortVipState_enter_fc = { M04_M04_Bodyguardbase_EscortVipState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_EscortVipState_destroy_fc = { M04_M04_Bodyguardbase_EscortVipState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_EscortVipState_run_fc = { M04_M04_Bodyguardbase_EscortVipState_run, sizeof(M04_M04_Bodyguardbase_EscortVipState_run_Frame), SC_LOCALS_SIZE(M04_M04_Bodyguardbase_EscortVipState_run_Frame, flags), 0 };
typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
    v3 vector;
    union {
        u8 optionFlags;
        struct {
            u8 flag24_0 : 1;
            u8 : 7;
        };
    };
    u8 flags24Pad;
    u8 unknown26;
    u8 unknown27;
} M04_M04_Bodyguardbase_MoveToPosition_Frame;
typedef char check_m04_m04_bodyguardbase_movetoposition_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Bodyguardbase_MoveToPosition_Frame) == 0x28) ? 1 : -1];

const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_MoveToPosition_fc = { M04_M04_Bodyguardbase_MoveToPosition, sizeof(M04_M04_Bodyguardbase_MoveToPosition_Frame), SC_LOCALS_SIZE(M04_M04_Bodyguardbase_MoveToPosition_Frame, unknown27), 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_FollowVipState_enter_fc = { M04_M04_Bodyguardbase_FollowVipState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_FollowVipState_destroy_fc = { M04_M04_Bodyguardbase_FollowVipState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_FollowVipState_run_fc = { M04_M04_Bodyguardbase_FollowVipState_run, sizeof(M04_M04_Bodyguardbase_FollowVipState_run_Frame), SC_LOCALS_SIZE(M04_M04_Bodyguardbase_FollowVipState_run_Frame, followResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_FindNearestPointInList_fc = { M04_M04_Bodyguardbase_FindNearestPointInList, sizeof(M04_M04_Bodyguardbase_FindNearestPointInList_Frame), SC_LOCALS_SIZE(M04_M04_Bodyguardbase_FindNearestPointInList_Frame, count), 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_WalkToGuardPointState_enter_fc = { M04_M04_Bodyguardbase_WalkToGuardPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_WalkToGuardPointState_run_fc = { M04_M04_Bodyguardbase_WalkToGuardPointState_run, sizeof(M04_M04_Bodyguardbase_WalkToGuardPointState_run_Frame), SC_LOCALS_SIZE(M04_M04_Bodyguardbase_WalkToGuardPointState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_root_run_fc = { M04_M04_Bodyguardbase_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_MoveToFormationPositionState_enter_fc = { M04_M04_Bodyguardbase_MoveToFormationPositionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Bodyguardbase_MoveToFormationPositionState_run_fc = { M04_M04_Bodyguardbase_MoveToFormationPositionState_run, sizeof(M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Frame), SC_LOCALS_SIZE(M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Frame, runResult), 0 };
static unsigned short M04_M04_Bodyguardbase_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M04_M04_Bodyguardbase_Variables, unknown2EC), SC_MEMBER_END(M04_M04_Bodyguardbase_Variables, unknown2EC), FIXUP_END };
const STATECONTROLLER M04_M04_Bodyguardbase_root = { &M04_M04_Bodyguardbase_root_run_fc, &M04_M04_Bodyguardbase_root_enter_fc, 0, 0, M04_M04_Bodyguardbase_functions, 1, 6, &Alllevels_Guard_root, M04_M04_Bodyguardbase_root_strings };
const STATECONTROLLER M04_M04_Bodyguardbase_EscortVipState = { &M04_M04_Bodyguardbase_EscortVipState_run_fc, &M04_M04_Bodyguardbase_EscortVipState_enter_fc, &M04_M04_Bodyguardbase_EscortVipState_destroy_fc, 0, M04_M04_Bodyguardbase_functions, 2, 6, &M04_M04_Bodyguardbase_root, 0 };
const STATECONTROLLER M04_M04_Bodyguardbase_FollowVipState = { &M04_M04_Bodyguardbase_FollowVipState_run_fc, &M04_M04_Bodyguardbase_FollowVipState_enter_fc, &M04_M04_Bodyguardbase_FollowVipState_destroy_fc, 0, M04_M04_Bodyguardbase_functions, 2, 6, &M04_M04_Bodyguardbase_root, 0 };
const STATECONTROLLER M04_M04_Bodyguardbase_WalkToGuardPointState = { &M04_M04_Bodyguardbase_WalkToGuardPointState_run_fc, &M04_M04_Bodyguardbase_WalkToGuardPointState_enter_fc, 0, 0, M04_M04_Bodyguardbase_functions, 2, 6, &M04_M04_Bodyguardbase_root, 0 };
const STATECONTROLLER M04_M04_Bodyguardbase_MoveToFormationPositionState = { &M04_M04_Bodyguardbase_MoveToFormationPositionState_run_fc, &M04_M04_Bodyguardbase_MoveToFormationPositionState_enter_fc, 0, 0, M04_M04_Bodyguardbase_functions, 2, 6, &M04_M04_Bodyguardbase_root, 0 };
static const SCRIPTIMPORT M04_M04_Bodyguardbase_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Bodyguardbase_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 lastSpeedMode;
    u32 vipScriptRef;
    u8 unknown8[52];
} M04_M04_Bodyguardbase_EscortVipState_Variables;
typedef char check_m04_m04_bodyguardbase_escortvipstate_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Bodyguardbase_EscortVipState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M04_M04_Bodyguardbase_EscortVipState_Variables escortVipState;
    Alllevels_Guard_StateVariables inherited;
} M04_M04_Bodyguardbase_StateVariables;

const SCRIPTCREATOR __ob_script_M04_M04_Bodyguardbase = {
    "M04_M04_Bodyguardbase",
    sizeof(M04_M04_Bodyguardbase_Variables),
    sizeof(M04_M04_Bodyguardbase_StateVariables),
    &M04_M04_Bodyguardbase_root,
    &__ob_script_Alllevels_Guard,
    M04_M04_Bodyguardbase_virtual_states,
    M04_M04_Bodyguardbase_ProcessMessage,
    M04_M04_Bodyguardbase_Initialize,
    M04_M04_Bodyguardbase_statics,
    M04_M04_Bodyguardbase_Imports,
    M04_M04_Bodyguardbase_StaticImports,
    M04_M04_Bodyguardbase_UnpackResources,
    M04_M04_Bodyguardbase_UnpackStaticResources,
    M04_M04_Bodyguardbase_properties
};



f32 M04_M04_Bodyguardbase_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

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
        pScriptVariables->rareIdleAnim = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/UpperBody/LookWatch");
        pScriptVariables->commonIdleAnim = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/UpperBody/LookLeftRight");
        pScriptVariables->unknown2EC = 0;
        pScriptVariables->formationPos.x = 0.0f;
        pScriptVariables->formationPos.y = 0.0f;
        pScriptVariables->formationPos.z = 0.0f;
        ScriptImports.Zactor__Setnumoftransitions((*(ScriptReference *)&pSS->m_rThis), eMoveSet_SLOW, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Bodyguardbase_EscortVipState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;
    M04_M04_Bodyguardbase_EscortVipState_Variables *pStateVariables;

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
        pStateVariables->lastSpeedMode = 0;
        pStateVariables->vipScriptRef = SF.FindScriptStateByRef(pScriptVariables->vipTarget, "alllevels.human");
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->vipTarget;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Bodyguardbase_EscortVipState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M04_M04_Bodyguardbase_FindNearestPointInList_Frame M04_M04_Bodyguardbase_FindNearestPointInList;
} M04_M04_Bodyguardbase_EscortVipState_run_Children;

f32 M04_M04_Bodyguardbase_EscortVipState_run(ScriptState *pSS) {
    struct BodyguardVars {
        u8 pad_000[0x44];
        s32 moveStatus;
        u8 pad_048[0x2BC];
        REF vipTarget;
    };
    struct VipScriptVars {
        u8 pad_000[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, currentWaypoint)];
        REF currentWaypoint;
    };
    struct BodyguardState1Vars {
        s32 lastSpeedMode;
        u32 vipScriptRef;
    };
    struct BodyguardState1Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 computedMode;
        s32 targetMode;
        REF vipWaypoint;
    };
    struct CalcSpeedArgs {
        LocalVarEntry header;
        s32 resultMode;
        REF target;
    };
    struct SetSpeedArgs {
        LocalVarEntry header;
        u8 ok;
        u8 pad_15[3];
        s32 speedMode;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BodyguardVars) == 0x308 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BodyguardState1Frame) == 0x24 ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Bodyguardbase_EscortVipState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Bodyguardbase_Variables *vars = pSS->m_pScriptVariables;
    M04_M04_Bodyguardbase_EscortVipState_Variables *stateVars = pSS->m_pStateVariables;
    volatile M04_M04_Bodyguardbase_EscortVipState_run_Frame *vframe = (volatile M04_M04_Bodyguardbase_EscortVipState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ScriptState *vipSS = SF.GetAlienScriptState(stateVars->vipScriptRef);
        if (vipSS == NULL) {
            return SC_TERMINATE;
        }
        vframe->vipWaypoint = ((struct VipScriptVars *)vipSS->m_pScriptVariables)->currentWaypoint;
        ((volatile M04_M04_Bodyguardbase_FindNearestPointInList_Frame *)pFrame->m_pNextVariables)->target = vars->vipTarget;
        __ob_rt_call(pSS, pFrame, 2, &M04_M04_Bodyguardbase_FindNearestPointInList_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct CalcSpeedArgs *calc = (struct CalcSpeedArgs *)pFrame->m_pNextVariables;
        vframe->computedMode = ((M04_M04_Bodyguardbase_FindNearestPointInList_Frame *)calc)->resultMode;
        vframe->targetMode = vframe->computedMode;
        if (stateVars->lastSpeedMode != vframe->targetMode) {
            s32 mode = vframe->targetMode;
            stateVars->lastSpeedMode = mode;
            ((Alllevels_Basefunc_WalkToLocation_Frame *)calc)->target = mode;
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
            return SC_CONTINUE;
        }
check_turn:
        if (vars->pathStatus == 2) {
            volatile Alllevels_Human_TurnToFaceObject_Frame *turn = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
            turn->target = vars->vipTarget;
            turn->quickTurn = 0;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 0.2f;
    }
    case 3:
        vframe->flags = (vframe->flags & 0xFEU) | (((struct SetSpeedArgs *)pFrame->m_pNextVariables)->ok & 1U);
        goto check_turn;
    case 4:
        vframe->flags = (vframe->flags & 0xFDU) | ((((struct TurnArgs *)pFrame->m_pNextVariables)->result & 1U) << 1);
        pFrame->m_lFunctionIndex = 5;
        return 1.0f;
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

typedef union {
    LocalVarEntry header;
    M04_MoveToPositionUnlessUsingElevator_Frame Alllevels_Basefunc_MoveToPositionWaitingForElevator;
} M04_M04_Bodyguardbase_MoveToPosition_Children;

f32 M04_M04_Bodyguardbase_MoveToPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Bodyguardbase_MoveToPosition_Frame *frame;
    volatile M04_M04_Bodyguardbase_MoveToPosition_Frame *vframe;
    LocalVarEntry *child;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Bodyguardbase_MoveToPosition_Frame *)pFrame;
    vframe = (volatile M04_M04_Bodyguardbase_MoveToPosition_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Bodyguardbase_MoveToPosition_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Bodyguardbase_MoveToPosition_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->runToPositionActive = 0;
        {
            typedef volatile struct {
                u8 header[sizeof(LocalVarEntry) + 4];
                s32 moveState;
                f32 speed;
                s32 moveSet;
                v3 vector;
            } Arguments;
            ((Arguments *)pFrame->m_pNextVariables)->vector = vframe->vector;
            {
                volatile M04_MoveToPositionUnlessUsingElevator_Frame *args = (volatile M04_MoveToPositionUnlessUsingElevator_Frame *)pFrame->m_pNextVariables;
                args->speed = pScriptVariables->moveSpeedMultiplier;
                args->moveSet = eMoveSet_SLOW;
                args->moveState = -1;
            }
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_MoveToPositionWaitingForElevator_fc);
        return SC_CONTINUE;
    case 3:
        frame->optionFlags = (frame->optionFlags & ~1) | (((volatile M04_MoveToPositionUnlessUsingElevator_Frame *)pFrame->m_pNextVariables)->notUsingElevator & 1);
        frame->result = *(volatile u8 *)&frame->optionFlags & 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Bodyguardbase_FollowVipState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M04_M04_Bodyguardbase_FollowVipState;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Bodyguardbase_FollowVipState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
} M04_M04_Bodyguardbase_FollowVipState_run_Children;

f32 M04_M04_Bodyguardbase_FollowVipState_run(ScriptState *pSS) {
    struct BodyguardIdleVars {
        u8 pad_000[SC_MEMBER_OFFSET(M04_M04_Bodyguardbase_Variables, unknown2DC)];
        struct {
            u32 inFormation : 1;
            u32 pad : 31;
        } flags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M04_M04_Bodyguardbase_Variables, rareIdleAnim) - SC_MEMBER_OFFSET(M04_M04_Bodyguardbase_Variables, currentGuardPoint)];
        anim rareIdleAnim;
        anim commonIdleAnim;
        v3 formationPos;
        REF vipTarget;
    };
    struct BodyguardState2Frame {
        LocalVarEntry header;
        s32 followResult;
        f32 distToFormation;
        f32 roll;
    };
    struct FollowArgs {
        LocalVarEntry header;
        s32 result;
        f32 stopDist;
        REF target;
        sptr mode;
    };
    struct AnimCallArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BodyguardIdleVars) == 0x308 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BodyguardState2Frame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BodyguardIdleVars *vars = (struct BodyguardIdleVars *)pSS->m_pScriptVariables;
    volatile M04_M04_Bodyguardbase_FollowVipState_run_Frame *vframe = (volatile M04_M04_Bodyguardbase_FollowVipState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M04_M04_Bodyguardbase_FollowVipState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Bodyguardbase_FollowVipState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->formationPos.x != 0.0f && vars->formationPos.y != 0.0f && vars->formationPos.z != 0.0f) {
            vframe->distToFormation = ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &vars->formationPos);
            vars->flags.inFormation = 0;
            if (vframe->distToFormation > 300.0f) {
                struct FollowArgs *follow = (struct FollowArgs *)pFrame->m_pNextVariables;
                follow->stopDist = -200.0f;
                follow->target = vars->vipTarget;
                follow->mode = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
                return SC_CONTINUE;
            }
            vframe->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.2f) {
                volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
                args->clip = vars->rareIdleAnim;
                args->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            } else {
                volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
                args->clip = vars->commonIdleAnim;
                args->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        }
        pFrame->m_lFunctionIndex = 5;
        return 0.3f;
    case 2:
        vframe->followResult = ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
        goto done2;
    case 3:
        goto done3;
    case 4:
        goto done4;
    case 5:
    default:
done2:
done3:
done4:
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

f32 M04_M04_Bodyguardbase_FindNearestPointInList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M04_M04_Bodyguardbase_FindNearestPointInList_Frame *vframe;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M04_M04_Bodyguardbase_FindNearestPointInList_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->pointList, 0);
        vframe->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(vframe->target, vframe->ref);
        vframe->count = ScriptImports.Zlist__Getcount(pScriptVariables->pointList);
        vframe->nr = 1;
        for (;;) {
        case 2:
        case 4:
            if (vframe->nr >= vframe->count) {
                break;
            }
            vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->pointList, vframe->nr);
            vframe->distancetoobject2 = ScriptImports.Zgeom__Getdistancetoobject(vframe->target, vframe->ref2);
            if (vframe->distancetoobject2 < vframe->distancetoobject) {
                vframe->ref = vframe->ref2;
                vframe->distancetoobject = vframe->distancetoobject2;
            }
        case 3:
            vframe->nr++;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        vframe->resultMode = vframe->ref;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Bodyguardbase_WalkToGuardPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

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

f32 M04_M04_Bodyguardbase_WalkToGuardPointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Bodyguardbase_WalkToGuardPointState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next;
    LocalVarEntry *child;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Bodyguardbase_WalkToGuardPointState_run_Frame *)pFrame;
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
        *(volatile SC_ARGUMENT_SLOT *)&next->waypoint = SC_ARGUMENT_WORD(pScriptVariables->currentGuardPoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->callFlags = *(volatile u8 *)&next->callFlags | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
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

void M04_M04_Bodyguardbase_Imports(ScriptState *pSS) {
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->vipTarget, sizeof(pScriptVariables->vipTarget));
    SF.Input(&pScriptVariables->pointList, sizeof(pScriptVariables->pointList));
    SF.Input(&pScriptVariables->guardPoint1, sizeof(pScriptVariables->guardPoint1));
    SF.Input(&pScriptVariables->guardPoint2, sizeof(pScriptVariables->guardPoint2));
}

void M04_M04_Bodyguardbase_on_escort(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Bodyguardbase_EscortVipState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M04_M04_Bodyguardbase_on_guardpoint1(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->currentGuardPoint = pScriptVariables->guardPoint1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Bodyguardbase_WalkToGuardPointState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M04_M04_Bodyguardbase_on_guardpoint2(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->currentGuardPoint = pScriptVariables->guardPoint2;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Bodyguardbase_WalkToGuardPointState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M04_M04_Bodyguardbase_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_escort:
        M04_M04_Bodyguardbase_on_escort(pSS, msg, pData);
        return;
    case MSG_guardpoint2:
        M04_M04_Bodyguardbase_on_guardpoint2(pSS, msg, pData);
        return;
    case MSG_guardpoint1:
        M04_M04_Bodyguardbase_on_guardpoint1(pSS, msg, pData);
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

f32 M04_M04_Bodyguardbase_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Bodyguardbase_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Bodyguardbase_EscortVipState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Bodyguardbase_StaticImports(ScriptState *pSS) {
}

void M04_M04_Bodyguardbase_Initialize(void) {
}

f32 M04_M04_Bodyguardbase_MoveToFormationPositionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Bodyguardbase_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M04_M04_Bodyguardbase_MoveToFormationPositionState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Children;

f32 M04_M04_Bodyguardbase_MoveToFormationPositionState_run(ScriptState *pSS) {
    struct BodyguardFormationVars {
        u8 pad_000[0x2F8];
        v3 formationPos;
        REF vipTarget;
    };
    struct BodyguardState4Frame {
        LocalVarEntry header;
        s32 runResult;
        s32 walkResult;
    };
    struct MovePosArgs {
        LocalVarEntry header;
        s32 result;
        sptr mode;
        v3 targetPos;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BodyguardFormationVars) == 0x308 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BodyguardState4Frame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Bodyguardbase_Variables *vars = pSS->m_pScriptVariables;
    volatile M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Frame *vframe = (volatile M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Bodyguardbase_MoveToFormationPositionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &vars->formationPos) > 300.0f) {
            volatile struct MovePosArgs *move = (volatile struct MovePosArgs *)pFrame->m_pNextVariables;
            ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)move)->targetPos = vars->formationPos;
            move->mode = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        } else {
            volatile struct MovePosArgs *move = (volatile struct MovePosArgs *)pFrame->m_pNextVariables;
            ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)move)->destination = vars->formationPos;
            move->mode = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
    case 2:
        vframe->runResult = ((Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        goto notify_vip;
    case 3:
        vframe->walkResult = ((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
notify_vip:
        {
            REF sender = pSS->m_rThis;
            SF.SendCommand(vars->vipTarget, MSG_onformation, &sender, sender);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 4:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M04_M04_Bodyguardbase_FollowVipState;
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

void M04_M04_Bodyguardbase_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Bodyguardbase_UnpackStaticResources(ScriptState *pSS) {
}
