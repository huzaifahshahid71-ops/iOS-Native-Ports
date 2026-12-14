#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"

#define M13_ALBINO_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    s32 waypointListIndex; \
    REF leader; \
    REF panicTarget; \
    REF positionController; \
    u32 controller;

typedef struct {
    M13_ALBINO_VARIABLES
} M13_Albino_Variables;
typedef char check_m13_albino_variables[(sizeof(void *) != 4 || sizeof(M13_Albino_Variables) == 0x2f0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    const FUNCTIONCONTROLLER *callback;
    union {
        u32 extraFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 flag1C_1 : 1;
            u8 flag1C_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 leaderSpeed;
    f32 selfSpeed;
    f32 distanceToTarget;
    u8 unknown2C[12];
    v3 unknown38;
    s32 walkFailed;
    s32 runFailed;
    v3 unknown4C;
} M13_Albino_FollowLeader_Frame;
typedef char check_m13_albino_followleader_frame[(sizeof(void *) != 4 || sizeof(M13_Albino_FollowLeader_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
} M13_Albino_FollowLeaderState_run_Frame;
typedef char check_m13_albino_followleaderstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Albino_FollowLeaderState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 chaseResult;
} M13_Albino_ChasePanicTargetState_run_Frame;
typedef char check_m13_albino_chasepanictargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Albino_ChasePanicTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF pathFollower;
} M13_Albino_FollowPathState_run_Frame;
typedef char check_m13_albino_followpathstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Albino_FollowPathState_run_Frame) == 0x18) ? 1 : -1];

extern f32 M13_Albino_savedStatic0;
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
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const STATECONTROLLER M13_Albino_state1;
const FUNCTIONCONTROLLER M13_Albino_root_enter_fc;
const FUNCTIONCONTROLLER M13_Albino_ActiveState_enter_fc;
const FUNCTIONCONTROLLER M13_Albino_ActiveState_destroy_fc;
const STATECONTROLLER M13_Albino_state3;
const STATECONTROLLER M13_Albino_state4;
const FUNCTIONCONTROLLER M13_Albino_FollowLeaderState_enter_fc;
const FUNCTIONCONTROLLER M13_Albino_FollowLeaderState_destroy_fc;
const FUNCTIONCONTROLLER M13_Albino_FollowLeaderState_run_fc;
const STATECONTROLLER M13_Albino_FollowLeaderState;
const FUNCTIONCONTROLLER M13_Albino_ChasePanicTargetState_run_fc;
const STATECONTROLLER M13_Albino_ChasePanicTargetState;
const STATECONTROLLER M13_Albino_ActiveState;
const FUNCTIONCONTROLLER M13_Albino_FollowLeader_fc;
const FUNCTIONCONTROLLER M13_Albino_FollowPathState_enter_fc;
const FUNCTIONCONTROLLER M13_Albino_FollowPathState_run_fc;
const STATECONTROLLER M13_Albino_FollowPathState;
const FUNCTIONCONTROLLER M13_Albino_root_run_fc;
const STATECONTROLLER M13_Albino_root;
const FUNCTIONCONTROLLER M13_Albino_IdleState_enter_fc;
const FUNCTIONCONTROLLER M13_Albino_IdleState_run_fc;
const STATECONTROLLER M13_Albino_IdleState;
f32 M13_Albino_root_enter(ScriptState *pSS);
f32 M13_Albino_ActiveState_enter(ScriptState *pSS);
f32 M13_Albino_ActiveState_destroy(ScriptState *pSS);
f32 M13_Albino_FollowLeaderState_enter(ScriptState *pSS);
f32 M13_Albino_FollowLeaderState_destroy(ScriptState *pSS);
f32 M13_Albino_FollowLeaderState_run(ScriptState *pSS);
f32 M13_Albino_ChasePanicTargetState_run(ScriptState *pSS);
f32 M13_Albino_FollowLeader(ScriptState *pSS);
void M13_Albino_Imports(ScriptState *pSS);
f32 M13_Albino_FollowPathState_enter(ScriptState *pSS);
f32 M13_Albino_FollowPathState_run(ScriptState *pSS);
void M13_Albino_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Albino_on_wcgpanic(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Albino_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Albino_root_run(ScriptState *pSS);
void M13_Albino_StaticImports(ScriptState *pSS);
void M13_Albino_Initialize(void);
void M13_Albino_UnpackResources(ScriptState *pSS);
void M13_Albino_UnpackStaticResources(ScriptState *pSS);
f32 M13_Albino_IdleState_enter(ScriptState *pSS);
f32 M13_Albino_IdleState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M13_Albino_functions[] = {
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
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_WalkToPosition = 23,
    VSlot_RunToPosition = 28
};
static const STATECONTROLLER *const M13_Albino_virtual_states[] = {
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
    &M13_Albino_FollowPathState,
    &M13_Albino_state1,
};
const FUNCTIONCONTROLLER M13_Albino_root_enter_fc = { M13_Albino_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Albino_ActiveState_enter_fc = { M13_Albino_ActiveState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Albino_ActiveState_destroy_fc = { M13_Albino_ActiveState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Albino_FollowLeaderState_enter_fc = { M13_Albino_FollowLeaderState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Albino_FollowLeaderState_destroy_fc = { M13_Albino_FollowLeaderState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Albino_FollowLeaderState_run_fc = { M13_Albino_FollowLeaderState_run, sizeof(M13_Albino_FollowLeaderState_run_Frame), SC_LOCALS_SIZE(M13_Albino_FollowLeaderState_run_Frame, followResult), 0 };
const FUNCTIONCONTROLLER M13_Albino_ChasePanicTargetState_run_fc = { M13_Albino_ChasePanicTargetState_run, sizeof(M13_Albino_ChasePanicTargetState_run_Frame), SC_LOCALS_SIZE(M13_Albino_ChasePanicTargetState_run_Frame, chaseResult), 0 };
static unsigned short M13_Albino_FollowLeader_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M13_Albino_FollowLeader_Frame, callback), SC_MEMBER_END(M13_Albino_FollowLeader_Frame, callback), FIXUP_END };
const FUNCTIONCONTROLLER M13_Albino_FollowLeader_fc = { M13_Albino_FollowLeader, sizeof(M13_Albino_FollowLeader_Frame), SC_LOCALS_SIZE(M13_Albino_FollowLeader_Frame, extraFlags), M13_Albino_FollowLeader_fc_strings };
const FUNCTIONCONTROLLER M13_Albino_FollowPathState_enter_fc = { M13_Albino_FollowPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Albino_FollowPathState_run_fc = { M13_Albino_FollowPathState_run, sizeof(M13_Albino_FollowPathState_run_Frame), SC_LOCALS_SIZE(M13_Albino_FollowPathState_run_Frame, pathFollower), 0 };
const FUNCTIONCONTROLLER M13_Albino_root_run_fc = { M13_Albino_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Albino_IdleState_enter_fc = { M13_Albino_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Albino_IdleState_run_fc = { M13_Albino_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M13_Albino_root = { &M13_Albino_root_run_fc, &M13_Albino_root_enter_fc, 0, 0, M13_Albino_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M13_Albino_state1 = { &SuspendState_run_fc, 0, 0, 0, M13_Albino_functions, 2, 6, &M13_Albino_root, 0 };
const STATECONTROLLER M13_Albino_state3 = { &SuspendState_run_fc, 0, 0, 0, M13_Albino_functions, 3, 6, &M13_Albino_ActiveState, 0 };
const STATECONTROLLER M13_Albino_state4 = { &SuspendState_run_fc, 0, 0, 0, M13_Albino_functions, 3, 6, &M13_Albino_ActiveState, 0 };
const STATECONTROLLER M13_Albino_FollowLeaderState = { &M13_Albino_FollowLeaderState_run_fc, &M13_Albino_FollowLeaderState_enter_fc, &M13_Albino_FollowLeaderState_destroy_fc, 0, M13_Albino_functions, 3, 6, &M13_Albino_ActiveState, 0 };
const STATECONTROLLER M13_Albino_ChasePanicTargetState = { &M13_Albino_ChasePanicTargetState_run_fc, 0, 0, 0, M13_Albino_functions, 3, 6, &M13_Albino_ActiveState, 0 };
const STATECONTROLLER M13_Albino_ActiveState = { &SuspendState_run_fc, &M13_Albino_ActiveState_enter_fc, &M13_Albino_ActiveState_destroy_fc, 0, M13_Albino_functions, 2, 6, &M13_Albino_root, 0 };
const STATECONTROLLER M13_Albino_FollowPathState = { &M13_Albino_FollowPathState_run_fc, &M13_Albino_FollowPathState_enter_fc, 0, 0, M13_Albino_functions, 2, 6, &M13_Albino_root, 0 };
const STATECONTROLLER M13_Albino_IdleState = { &M13_Albino_IdleState_run_fc, &M13_Albino_IdleState_enter_fc, 0, 0, M13_Albino_functions, 2, 6, &M13_Albino_root, 0 };
static const SCRIPTIMPORT M13_Albino_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M13_Albino_statics[] = { { SGST_RAW, sizeof(M13_Albino_savedStatic0), &M13_Albino_savedStatic0 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M13_Albino = {
    "M13_Albino",
    sizeof(M13_Albino_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M13_Albino_root,
    &__ob_script_Alllevels_Guard,
    M13_Albino_virtual_states,
    M13_Albino_ProcessMessage,
    M13_Albino_Initialize,
    M13_Albino_statics,
    M13_Albino_Imports,
    M13_Albino_StaticImports,
    M13_Albino_UnpackResources,
    M13_Albino_UnpackStaticResources,
    M13_Albino_properties
};

f32 M13_Albino_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s8 *controllerName;
    M13_Albino_Variables *pScriptVariables;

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
        pScriptVariables->positionController = 0;
        controllerName = "M13PosController";
        pScriptVariables->waypointListIndex = 0;
        if (ScriptImports.Scene__Objecthascontroller(pScriptVariables->leader, controllerName) != 0) {
            pScriptVariables->positionController = ScriptImports.Scene__Getcontrolleronobject(pScriptVariables->leader, controllerName);
        }
        pScriptVariables->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        pScriptVariables->idleState = &M13_Albino_IdleState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Albino_ActiveState_enter(ScriptState *pSS) {
    typedef struct {
        s32 : 5;
        s32 ignoreHelpRequests : 1;
        s32 : 26;
        u8 beforeActiveState[SC_MEMBER_OFFSET(M13_Albino_Variables, idleState) - SC_MEMBER_OFFSET(M13_Albino_Variables, lastVisualFlags)];
        const STATECONTROLLER *activeState;
    } AlbinoStateVariables;
    typedef char CheckVariables[(sizeof(void *) != 4 || sizeof(AlbinoStateVariables) == 0x2c) ? 1 : -1];
    LocalVarEntry *pFrame;
    AlbinoStateVariables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->activeState = &M13_Albino_ActiveState;
        pScriptVariables->ignoreHelpRequests = 1;
        ScriptImports.Zhm3Actor__Setignorehelprequests(pSS->m_rThis,
            pScriptVariables->ignoreHelpRequests != 0);
    }
    return __ob_rt_return(pSS);
}

f32 M13_Albino_ActiveState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Albino_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->ignoreHelpRequests = 0;
        ScriptImports.Zhm3Actor__Setignorehelprequests(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M13_Albino_FollowLeaderState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Albino_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Poscontroller__Addactor(pScriptVariables->positionController, pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M13_Albino_FollowLeaderState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Albino_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Poscontroller__Removeactor(pScriptVariables->positionController, pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M13_Albino_FollowLeaderState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Albino_FollowLeaderState_run_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Albino_FollowLeaderState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Albino_FollowLeader_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Albino_FollowLeader_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M13_Albino_FollowLeader_Frame *)pFrame->m_pNextVariables)->callback = 0;
        __ob_rt_call(pSS, pFrame, 2, &M13_Albino_FollowLeader_fc);
        return SC_CONTINUE;
    case 2:
        frame->followResult = ((volatile M13_Albino_FollowLeader_Frame *)pFrame->m_pNextVariables)->result;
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
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    ScriptStateTransitionFrame stateChange;
} M13_Albino_ChasePanicTargetState_run_Children;

f32 M13_Albino_ChasePanicTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Albino_ChasePanicTargetState_run_Frame *frame;
    volatile Alllevels_Human_DrawWeapon_Frame *next;
    LocalVarEntry *next2;
    Alllevels_Basefunc_FollowObjectRunning_Frame *next3;
    LocalVarEntry *child;
    M13_Albino_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Albino_ChasePanicTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Albino_ChasePanicTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Albino_ChasePanicTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables;
        next->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 2:
        next3 = (Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next3->target = pScriptVariables->panicTarget;
        *(volatile f32 *)&next3->stopDistance = -300.0f;
        *(volatile SC_POINTER_SLOT(s32) *)&next3->followUp = 0;
        *(volatile f32 *)&next3->angleTol = 20.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    case 3:
        next2 = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next2)->target = &M13_Albino_FollowLeaderState;
        frame->chaseResult = ((Alllevels_Basefunc_FollowObjectRunning_Frame *)next2)->result;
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

f32 M13_Albino_FollowLeader(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FollowFlagBits;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *callback;
        FollowFlagBits flags;
        u8 pad1D[3];
        f32 leaderSpeed;
        f32 selfSpeed;
        f32 distanceToTarget;
        v3 actorPos;
        v3 targetPos;
        s32 walkFailed;
        s32 runFailed;
        v3 savedTargetPos;
    } FollowFrame;
    typedef struct {
        LocalVarEntry header;
        FollowFlagBits result;
        u8 pad15[3];
        v3 destination;
    } MoveToPosArguments;
    typedef char check_follow_frames[(sizeof(void *) != 4 ||
                                         (sizeof(FollowFrame) == 0x58 && sizeof(MoveToPosArguments) == 0x24))
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Albino_Variables *variables = pSS->m_pScriptVariables;
    FollowFrame *frame = (FollowFrame *)pFrame;
    volatile FollowFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 runSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToPosition)->m_lInputSize;
        u16 walkSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition)->m_lInputSize;
        u16 nextSize = runSize;
        if (nextSize < walkSize) {
            nextSize = walkSize;
        }
        if (vframe->callback != NULL) {
            u32 cbSize = vframe->callback->m_lInputSize;
            if (nextSize < cbSize) {
                nextSize = cbSize;
            }
        }
        if (nextSize != 0) {
            LocalVarEntry *next = SF.Alloc(nextSize);
            pFrame->m_pNextVariables = next;
            if (next == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = nextSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Poscontroller__Getposition(&frame->savedTargetPos, variables->positionController, pSS->m_rThis);
        ((volatile MoveToPosArguments *)pFrame->m_pNextVariables)->destination = *(const volatile v3 *)&frame->savedTargetPos;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
        return SC_CONTINUE;
    case 2:
        vframe->flags.b0 = ((const MoveToPosArguments *)pFrame->m_pNextVariables)->result.b0;
    case 3:
    case 4:
    case 9:
poll_loop:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ScriptImports.Zgeom__Getposition(&frame->actorPos, pSS->m_rThis);
        ScriptImports.Poscontroller__Getposition(&frame->targetPos, variables->positionController, pSS->m_rThis);
        frame->distanceToTarget = ScriptImports.Math__Vdist(&frame->actorPos, &frame->targetPos);
        if (50.0f < ScriptImports.Math__Vdist(&frame->savedTargetPos, &frame->targetPos) || variables->pathStatus != 0) {
            ScriptImports.Math__Vcpy(&frame->savedTargetPos, &frame->targetPos);
            if (200.0f < frame->distanceToTarget) {
                ((volatile MoveToPosArguments *)pFrame->m_pNextVariables)->destination = *(const volatile v3 *)&frame->targetPos;
                __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToPosition));
                return SC_CONTINUE;
            }
            frame->leaderSpeed = ScriptImports.Zactor__Getactorspeed(pSS->m_rThis, variables->leader);
            frame->selfSpeed = ScriptImports.Zactor__Getactorspeed(pSS->m_rThis, pSS->m_rThis);
            if (vframe->selfSpeed * vframe->selfSpeed < 0.0001f) {
                frame->selfSpeed = 1.0f;
            }
            ScriptImports.Zactor__Setmovespeedmultiplier(pSS->m_rThis, vframe->leaderSpeed / vframe->selfSpeed);
            ((volatile MoveToPosArguments *)pFrame->m_pNextVariables)->destination = *(const volatile v3 *)&frame->targetPos;
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
            return SC_CONTINUE;
        } else {
wait_step:
            pFrame->m_lFunctionIndex = 8;
            return 0.3f;
        }
    case 6:
        vframe->flags.b1 = ((const MoveToPosArguments *)pFrame->m_pNextVariables)->result.b0;
        if (!vframe->flags.b1) {
            frame->runFailed = 1;
            frame->result = vframe->runFailed;
            break;
        }
        goto wait_step;
    case 7:
        vframe->flags.b2 = ((const MoveToPosArguments *)pFrame->m_pNextVariables)->result.b0;
        if (!vframe->flags.b2) {
            frame->walkFailed = 1;
            frame->result = vframe->walkFailed;
            break;
        }
        goto wait_step;
    case 8:
        if (vframe->callback != NULL) {
            __ob_rt_call(pSS, pFrame, 9, vframe->callback);
            return SC_CONTINUE;
        }
        goto poll_loop;
    case 10:
        frame->result = variables->pathStatus;
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

void M13_Albino_Imports(ScriptState *pSS) {
    M13_Albino_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->panicTarget, sizeof(pScriptVariables->panicTarget));
    SF.Input(&pScriptVariables->leader, sizeof(pScriptVariables->leader));
}

f32 M13_Albino_FollowPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Albino_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Albino_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Albino_FollowPathState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Albino_FollowPathState_run_Frame *frame;
    const volatile M13_Albino_FollowPathState_run_Frame *vframe;
    LocalVarEntry *nextFrame;
    const char *pathFollowerName;
    u16 frameSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
    u16 inputSize;
    M13_Albino_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Albino_FollowPathState_run_Frame *)pFrame;
    vframe = (const volatile M13_Albino_FollowPathState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        nextFrame = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pathFollowerName = "PathFollower";
        if (ScriptImports.Scene__Objecthascontroller(pSS->m_rThis, pathFollowerName) != 0) {
            frame->pathFollower = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, pathFollowerName);
            if (ScriptImports.Pathfollower__Ispathfollowervalid(vframe->pathFollower)) {
                pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
            }
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 2:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M13_Albino_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M13_Albino_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Pathfollower__Setwaypointlist(pScriptVariables->controller, pScriptVariables->waypointListIndex);
    pScriptVariables->waypointListIndex++;
}

typedef union {
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} M13_Albino_on_wcgpanic_Children;

void M13_Albino_on_wcgpanic(ScriptState *pSS, ZMSG msg, void *pData) {
#if defined(__GNUC__) && __GNUC__ == 3
#define ALBINO_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define ALBINO_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef struct {
        REF actor;
        REF outfit;
    } PanicMessage;
    typedef struct {
        LocalVarEntry header;
        REF outfit;
        REF target;
    } TargetInfoArguments;
    typedef char CheckMessage[(sizeof(void *) != 4 || (sizeof(PanicMessage) == 8 && ALBINO_OFFSET(PanicMessage, outfit) == 4)) ? 1 : -1];
    typedef char CheckArguments[(sizeof(void *) != 4 ||
                                    (ALBINO_OFFSET(TargetInfoArguments, outfit) == 0x14 &&
                                        ALBINO_OFFSET(TargetInfoArguments, target) == 0x18))
            ? 1
            : -1];
#undef ALBINO_OFFSET

    LocalVarEntry *callFrame;
    const PanicMessage *message = pData;
    M13_Albino_Variables *pScriptVariables;
    REF actor;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M13_Albino_on_wcgpanic_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level < eInterestlevel_Threatening) {
        volatile ScriptPerceptionArguments *perception = (volatile ScriptPerceptionArguments *)callFrame;

        perception->type = ePerceptionType_SourceNotVisible;
        perception->level = eInterestlevel_Suspicious;
        perception->source = pScriptVariables->panicTarget;
        perception->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, callFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);

        actor = message->actor;
        if (actor == Alllevels_Perceptionconverter_savedHitman) {
            TargetInfoArguments *target = (TargetInfoArguments *)callFrame;
            target->target = actor;
            target->outfit = message->outfit;
            __ob_rt_call(pSS, callFrame, 3, &Alllevels_Perceptionconverter_SetFightTarget_fc);
        }
        ((ScriptStateChangeArguments *)callFrame)->target = &M13_Albino_ChasePanicTargetState;
        __ob_rt_call_state(pSS, callFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(callFrame);
}

void M13_Albino_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M13_Albino_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_wcgpanic:
        M13_Albino_on_wcgpanic(pSS, MSG_wcgpanic, pData);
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

f32 M13_Albino_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M13_Albino_root_enter_fc);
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

void M13_Albino_StaticImports(ScriptState *pSS) {
}

void M13_Albino_Initialize(void) {
    M13_Albino_savedStatic0 = ScriptImports.Engine__Gettime() + 15.0f;
}

void M13_Albino_UnpackResources(ScriptState *pSS) {
}

void M13_Albino_UnpackStaticResources(ScriptState *pSS) {
}

f32 M13_Albino_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Albino_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Albino_IdleState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M13_Albino_IdleState_run_Children;

f32 M13_Albino_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    const f32 *idleUntil = (const f32 *)&M13_Albino_savedStatic0;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(M13_Albino_IdleState_run_Children));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Albino_IdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (!(*idleUntil <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Albino_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}
