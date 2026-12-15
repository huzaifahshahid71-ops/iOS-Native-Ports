#include "openblood/decompiled.h"
#include "M13_M13_Guard.h"
#include "M13_Secretservice.h"

#define M13_SECRETSERVICE_VARIABLES \
    M13_M13_GUARD_VARIABLES \
    REF chair; \
    const STATECONTROLLER *alertState; \
    REF patrolWaypoint; \
    REF controllerObject; \
    REF panicTarget; \
    anim lookWatch; \
    anim relaxedPatrol; \
    anim turn180Anim; \
    u8 unknown30A[2]; \
    REF positionController; \
    REF radioCheckActors;

typedef struct {
    M13_SECRETSERVICE_VARIABLES
} M13_Secretservice_Variables;
typedef char check_m13_secretservice_variables[(sizeof(void *) != 4 || sizeof(M13_Secretservice_Variables) == 0x314) ? 1 : -1];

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
} M13_Secretservice_FollowLeader_Frame;
typedef char check_m13_secretservice_followleader_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_FollowLeader_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    s32 slotEnabled;
    REF checkedActor;
    u32 alienHandle;
    REF awakeCheckActor;
} M13_Secretservice_PerformRadioCheck_Frame;
typedef char check_m13_secretservice_performradiocheck_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_PerformRadioCheck_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 count;
    s32 index;
} M13_Secretservice_PlayPatrolAnimationsWithTurn_Frame;
typedef char check_m13_secretservice_playpatrolanimationswithturn_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_PlayPatrolAnimationsWithTurn_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 radioCheckFlags;
    u8 unknown15[2];
    u8 unknown17;
} M13_Secretservice_RadioCheckAndPlayIdleAnimation_Frame;
typedef char check_m13_secretservice_radiocheckandplayidleanimation_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_RadioCheckAndPlayIdleAnimation_Frame) == 0x18) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    s32 radioCheckIndex;
} M13_Secretservice_root_enter_Frame;
typedef char check_m13_secretservice_root_enter_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 radioCheckResult;
    u8 unknown15[2];
    u8 unknown17;
} M13_Secretservice_ReactToPathNotifyState_run_Frame;
typedef char check_m13_secretservice_reacttopathnotifystate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_ReactToPathNotifyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M13_Secretservice_RunToAlertState_run_Frame;
typedef char check_m13_secretservice_runtoalertstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_RunToAlertState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
} M13_Secretservice_FollowLeaderState_run_Frame;
typedef char check_m13_secretservice_followleaderstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_FollowLeaderState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 chaseResult;
} M13_Secretservice_ChasePanicTargetState_run_Frame;
typedef char check_m13_secretservice_chasepanictargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_ChasePanicTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
    REF pathFollower;
} M13_Secretservice_PatrolState_run_Frame;
typedef char check_m13_secretservice_patrolstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Secretservice_PatrolState_run_Frame) == 0x1c) ? 1 : -1];

extern f32 M13_Secretservice_savedStatic4;
extern f32 M13_Secretservice_savedStatic5;
extern f32 M13_Secretservice_savedStatic6;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_MirrorSitAnimationsForBodyPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_RegisterRadioChannel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_LoadWeaponSettings_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAnxiousMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDownWithAnimations_fc;
extern const STATECONTROLLER Alllevels_Human_SittingIdleState;
extern const STATECONTROLLER Alllevels_Human_SitState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySeatedAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayStandAnimationByTension_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayScaredStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayTenseStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_MoveToSitPositionAndSit_fc;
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
extern const FUNCTIONCONTROLLER M13_M13_Guard_SearchZoneListsForHitman_fc;
extern const STATECONTROLLER M13_M13_Guard_SearchForHitmanState;
extern const FUNCTIONCONTROLLER M13_M13_Guard_PullBombFromPocket_fc;
extern const FUNCTIONCONTROLLER M13_M13_Guard_root_enter_fc;
extern const FUNCTIONCONTROLLER M13_M13_Guard_F121_fc;
extern const FUNCTIONCONTROLLER M13_M13_Guard_IsPositionInsideBox_fc;
extern const FUNCTIONCONTROLLER M13_M13_Guard_RemoveShatteredObjectFromList_fc;
extern const SCRIPTCREATOR __ob_script_M13_M13_Guard;
extern const STATECONTROLLER M13_M13_Guard_root;
extern const FUNCTIONCONTROLLER M13_M13_Guard_StartHuntingTarget_fc;
extern const STATECONTROLLER M13_M13_Guard_ThrowBombState;
extern const FUNCTIONCONTROLLER M13_M13_Guard_TurnAndStrafeLeft_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M13_M13_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Sit_GetUpFront;
extern anim Alllevels_Human_savedAnim_Sit_GetUpFrontFast;
extern anim Alllevels_Human_savedAnim_UpperBody_Headset;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M13_Secretservice_savedRadioCheckBusy;
extern u32 M13_Secretservice_savedRadioCheckIndex;
extern u32 M13_Secretservice_savedRadioCheckActorCount;

extern s32 M13_Secretservice_savedRadioChecksEnabled[10];

const STATECONTROLLER M13_Secretservice_state1;
const FUNCTIONCONTROLLER M13_Secretservice_RunToAlertState_enter_fc;
const FUNCTIONCONTROLLER M13_Secretservice_RunToAlertState_run_fc;
const STATECONTROLLER M13_Secretservice_RunToAlertState;
const FUNCTIONCONTROLLER M13_Secretservice_root_enter_fc;
const FUNCTIONCONTROLLER M13_Secretservice_ActiveState_enter_fc;
const FUNCTIONCONTROLLER M13_Secretservice_ActiveState_destroy_fc;
const STATECONTROLLER M13_Secretservice_state4;
const STATECONTROLLER M13_Secretservice_state5;
const FUNCTIONCONTROLLER M13_Secretservice_FollowLeaderState_enter_fc;
const FUNCTIONCONTROLLER M13_Secretservice_FollowLeaderState_destroy_fc;
const FUNCTIONCONTROLLER M13_Secretservice_FollowLeaderState_run_fc;
const STATECONTROLLER M13_Secretservice_FollowLeaderState;
const FUNCTIONCONTROLLER M13_Secretservice_ChasePanicTargetState_run_fc;
const STATECONTROLLER M13_Secretservice_ChasePanicTargetState;
const STATECONTROLLER M13_Secretservice_ActiveState;
const FUNCTIONCONTROLLER M13_Secretservice_FollowLeader_fc;
const FUNCTIONCONTROLLER M13_Secretservice_PatrolState_enter_fc;
const FUNCTIONCONTROLLER M13_Secretservice_PatrolState_run_fc;
const FUNCTIONCONTROLLER M13_Secretservice_RadioCheckState_run_fc;
const STATECONTROLLER M13_Secretservice_RadioCheckState;
const STATECONTROLLER M13_Secretservice_PatrolState;
const FUNCTIONCONTROLLER M13_Secretservice_PlayLookWatchAnimation_fc;
const FUNCTIONCONTROLLER M13_Secretservice_PlayPatrolAnimationsWithTurn_fc;
const FUNCTIONCONTROLLER M13_Secretservice_root_run_fc;
const FUNCTIONCONTROLLER M13_Secretservice_ReactToPathNotifyState_run_fc;
const STATECONTROLLER M13_Secretservice_ReactToPathNotifyState;
const FUNCTIONCONTROLLER M13_Secretservice_PerformRadioCheck_fc;
const STATECONTROLLER M13_Secretservice_root;
const FUNCTIONCONTROLLER M13_Secretservice_RadioCheckAndPlayIdleAnimation_fc;
const FUNCTIONCONTROLLER M13_Secretservice_IdleState_enter_fc;
const FUNCTIONCONTROLLER M13_Secretservice_IdleState_run_fc;
const STATECONTROLLER M13_Secretservice_IdleState;
f32 Alllevels_Human_SitDownWithAnimations(ScriptState *pSS);
f32 M13_Secretservice_RunToAlertState_enter(ScriptState *pSS);
f32 M13_Secretservice_RunToAlertState_run(ScriptState *pSS);
f32 M13_Secretservice_root_enter(ScriptState *pSS);
f32 M13_Secretservice_ActiveState_enter(ScriptState *pSS);
f32 M13_Secretservice_ActiveState_destroy(ScriptState *pSS);
f32 M13_Secretservice_FollowLeaderState_enter(ScriptState *pSS);
f32 M13_Secretservice_FollowLeaderState_destroy(ScriptState *pSS);
f32 M13_Secretservice_FollowLeaderState_run(ScriptState *pSS);
f32 M13_Secretservice_ChasePanicTargetState_run(ScriptState *pSS);
f32 M13_Secretservice_FollowLeader(ScriptState *pSS);
void M13_Secretservice_Imports(ScriptState *pSS);
f32 M13_Secretservice_PatrolState_enter(ScriptState *pSS);
void M13_Secretservice_RadioCheckState_on_radiocheck(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Secretservice_RadioCheckState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Secretservice_PatrolState_run(ScriptState *pSS);
f32 M13_Secretservice_RadioCheckState_run(ScriptState *pSS);
f32 M13_Secretservice_PlayLookWatchAnimation(ScriptState *pSS);
void M13_Secretservice_on_pathnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Secretservice_on_walktorefcommand(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Secretservice_on_wcgpanic(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Secretservice_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Secretservice_PlayPatrolAnimationsWithTurn(ScriptState *pSS);
f32 M13_Secretservice_root_run(ScriptState *pSS);
f32 M13_Secretservice_ReactToPathNotifyState_run(ScriptState *pSS);
f32 M13_Secretservice_PerformRadioCheck(ScriptState *pSS);
void M13_Secretservice_StaticImports(ScriptState *pSS);
void M13_Secretservice_Initialize(void);
f32 M13_Secretservice_RadioCheckAndPlayIdleAnimation(ScriptState *pSS);
void M13_Secretservice_UnpackResources(ScriptState *pSS);
void M13_Secretservice_UnpackStaticResources(ScriptState *pSS);
f32 M13_Secretservice_IdleState_enter(ScriptState *pSS);
f32 M13_Secretservice_IdleState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M13_Secretservice_functions[] = {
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
    &M13_Secretservice_PerformRadioCheck_fc,
    &M13_Secretservice_PlayLookWatchAnimation_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_WalkToPosition = 23,
    VSlot_RunToPosition = 28
};
static const STATECONTROLLER *const M13_Secretservice_virtual_states[] = {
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
    &M13_Secretservice_ReactToPathNotifyState,
    &M13_Secretservice_RunToAlertState,
    &M13_Secretservice_state1,
};
const FUNCTIONCONTROLLER M13_Secretservice_RunToAlertState_enter_fc = { M13_Secretservice_RunToAlertState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_RunToAlertState_run_fc = { M13_Secretservice_RunToAlertState_run, sizeof(M13_Secretservice_RunToAlertState_run_Frame), SC_LOCALS_SIZE(M13_Secretservice_RunToAlertState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER M13_Secretservice_root_enter_fc = { M13_Secretservice_root_enter, sizeof(M13_Secretservice_root_enter_Frame), SC_LOCALS_SIZE(M13_Secretservice_root_enter_Frame, radioCheckIndex), 0 };
const FUNCTIONCONTROLLER M13_Secretservice_ActiveState_enter_fc = { M13_Secretservice_ActiveState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_ActiveState_destroy_fc = { M13_Secretservice_ActiveState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_FollowLeaderState_enter_fc = { M13_Secretservice_FollowLeaderState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_FollowLeaderState_destroy_fc = { M13_Secretservice_FollowLeaderState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_FollowLeaderState_run_fc = { M13_Secretservice_FollowLeaderState_run, sizeof(M13_Secretservice_FollowLeaderState_run_Frame), SC_LOCALS_SIZE(M13_Secretservice_FollowLeaderState_run_Frame, followResult), 0 };
const FUNCTIONCONTROLLER M13_Secretservice_ChasePanicTargetState_run_fc = { M13_Secretservice_ChasePanicTargetState_run, sizeof(M13_Secretservice_ChasePanicTargetState_run_Frame), SC_LOCALS_SIZE(M13_Secretservice_ChasePanicTargetState_run_Frame, chaseResult), 0 };
static unsigned short M13_Secretservice_FollowLeader_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M13_Secretservice_FollowLeader_Frame, callback), SC_MEMBER_END(M13_Secretservice_FollowLeader_Frame, callback), FIXUP_END };
const FUNCTIONCONTROLLER M13_Secretservice_FollowLeader_fc = { M13_Secretservice_FollowLeader, sizeof(M13_Secretservice_FollowLeader_Frame), SC_LOCALS_SIZE(M13_Secretservice_FollowLeader_Frame, extraFlags), M13_Secretservice_FollowLeader_fc_strings };
const FUNCTIONCONTROLLER M13_Secretservice_PatrolState_enter_fc = { M13_Secretservice_PatrolState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_PatrolState_run_fc = { M13_Secretservice_PatrolState_run, sizeof(M13_Secretservice_PatrolState_run_Frame), SC_LOCALS_SIZE(M13_Secretservice_PatrolState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M13_Secretservice_RadioCheckState_run_fc = { M13_Secretservice_RadioCheckState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_PlayLookWatchAnimation_fc = { M13_Secretservice_PlayLookWatchAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_PlayPatrolAnimationsWithTurn_fc = { M13_Secretservice_PlayPatrolAnimationsWithTurn, sizeof(M13_Secretservice_PlayPatrolAnimationsWithTurn_Frame), SC_LOCALS_SIZE(M13_Secretservice_PlayPatrolAnimationsWithTurn_Frame, index), 0 };
const FUNCTIONCONTROLLER M13_Secretservice_root_run_fc = { M13_Secretservice_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_ReactToPathNotifyState_run_fc = { M13_Secretservice_ReactToPathNotifyState_run, sizeof(M13_Secretservice_ReactToPathNotifyState_run_Frame), SC_LOCALS_SIZE(M13_Secretservice_ReactToPathNotifyState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M13_Secretservice_PerformRadioCheck_fc = { M13_Secretservice_PerformRadioCheck, sizeof(M13_Secretservice_PerformRadioCheck_Frame), SC_LOCALS_SIZE(M13_Secretservice_PerformRadioCheck_Frame, slotEnabled), 0 };
const FUNCTIONCONTROLLER M13_Secretservice_RadioCheckAndPlayIdleAnimation_fc = { M13_Secretservice_RadioCheckAndPlayIdleAnimation, sizeof(M13_Secretservice_RadioCheckAndPlayIdleAnimation_Frame), SC_LOCALS_SIZE(M13_Secretservice_RadioCheckAndPlayIdleAnimation_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M13_Secretservice_IdleState_enter_fc = { M13_Secretservice_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Secretservice_IdleState_run_fc = { M13_Secretservice_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M13_Secretservice_root = { &M13_Secretservice_root_run_fc, &M13_Secretservice_root_enter_fc, 0, 0, M13_Secretservice_functions, 1, 7, &M13_M13_Guard_root, 0 };
const STATECONTROLLER M13_Secretservice_state1 = { &SuspendState_run_fc, 0, 0, 0, M13_Secretservice_functions, 2, 7, &M13_Secretservice_root, 0 };
const STATECONTROLLER M13_Secretservice_RunToAlertState = { &M13_Secretservice_RunToAlertState_run_fc, &M13_Secretservice_RunToAlertState_enter_fc, 0, 0, M13_Secretservice_functions, 2, 7, &M13_Secretservice_root, 0 };
const STATECONTROLLER M13_Secretservice_state4 = { &SuspendState_run_fc, 0, 0, 0, M13_Secretservice_functions, 3, 7, &M13_Secretservice_ActiveState, 0 };
const STATECONTROLLER M13_Secretservice_state5 = { &SuspendState_run_fc, 0, 0, 0, M13_Secretservice_functions, 3, 7, &M13_Secretservice_ActiveState, 0 };
const STATECONTROLLER M13_Secretservice_FollowLeaderState = { &M13_Secretservice_FollowLeaderState_run_fc, &M13_Secretservice_FollowLeaderState_enter_fc, &M13_Secretservice_FollowLeaderState_destroy_fc, 0, M13_Secretservice_functions, 3, 7, &M13_Secretservice_ActiveState, 0 };
const STATECONTROLLER M13_Secretservice_ChasePanicTargetState = { &M13_Secretservice_ChasePanicTargetState_run_fc, 0, 0, 0, M13_Secretservice_functions, 3, 7, &M13_Secretservice_ActiveState, 0 };
const STATECONTROLLER M13_Secretservice_ActiveState = { &SuspendState_run_fc, &M13_Secretservice_ActiveState_enter_fc, &M13_Secretservice_ActiveState_destroy_fc, 0, M13_Secretservice_functions, 2, 7, &M13_Secretservice_root, 0 };
const STATECONTROLLER M13_Secretservice_RadioCheckState = { &M13_Secretservice_RadioCheckState_run_fc, 0, 0, M13_Secretservice_RadioCheckState_messages, M13_Secretservice_functions, 3, 7, &M13_Secretservice_PatrolState, 0 };
const STATECONTROLLER M13_Secretservice_PatrolState = { &M13_Secretservice_PatrolState_run_fc, &M13_Secretservice_PatrolState_enter_fc, 0, M13_Secretservice_RadioCheckState_messages, M13_Secretservice_functions, 2, 7, &M13_Secretservice_root, 0 };
const STATECONTROLLER M13_Secretservice_ReactToPathNotifyState = { &M13_Secretservice_ReactToPathNotifyState_run_fc, 0, 0, 0, M13_Secretservice_functions, 2, 7, &M13_Secretservice_root, 0 };
const STATECONTROLLER M13_Secretservice_IdleState = { &M13_Secretservice_IdleState_run_fc, &M13_Secretservice_IdleState_enter_fc, 0, 0, M13_Secretservice_functions, 2, 7, &M13_Secretservice_root, 0 };
static const SCRIPTIMPORT M13_Secretservice_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u32 M13_Secretservice_savedRadioCheckActorCount;
extern u32 M13_Secretservice_savedRadioCheckIndex;
extern u8 M13_Secretservice_savedRadioCheckBusy;
static const SAVEGAMESTATICS M13_Secretservice_statics[] = { { SGST_RAW, sizeof(M13_Secretservice_savedRadioCheckActorCount), &M13_Secretservice_savedRadioCheckActorCount }, { SGST_RAW, sizeof(M13_Secretservice_savedRadioChecksEnabled), M13_Secretservice_savedRadioChecksEnabled }, { SGST_RAW, sizeof(M13_Secretservice_savedRadioCheckIndex), &M13_Secretservice_savedRadioCheckIndex }, { SGST_RAW, sizeof(M13_Secretservice_savedRadioCheckBusy), &M13_Secretservice_savedRadioCheckBusy }, { SGST_RAW, sizeof(M13_Secretservice_savedStatic4), &M13_Secretservice_savedStatic4 }, { SGST_RAW, sizeof(M13_Secretservice_savedStatic5), &M13_Secretservice_savedStatic5 }, { SGST_RAW, sizeof(M13_Secretservice_savedStatic6), &M13_Secretservice_savedStatic6 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M13_Secretservice = {
    "M13_Secretservice",
    sizeof(M13_Secretservice_Variables),
    sizeof(M13_M13_Guard_StateVariables),
    &M13_Secretservice_root,
    &__ob_script_M13_M13_Guard,
    M13_Secretservice_virtual_states,
    M13_Secretservice_ProcessMessage,
    M13_Secretservice_Initialize,
    M13_Secretservice_statics,
    M13_Secretservice_Imports,
    M13_Secretservice_StaticImports,
    M13_Secretservice_UnpackResources,
    M13_Secretservice_UnpackStaticResources,
    M13_Secretservice_properties
};

typedef union {
    Alllevels_Human_FindSitDownPosition_Frame Alllevels_Human_FindSitDownPosition;
    LocalVarEntry header;
    Alllevels_Human_MoveToSitPositionAndSit_Frame Alllevels_Human_MoveToSitPositionAndSit;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Human_SitDownWithAnimations_Children;

f32 Alllevels_Human_SitDownWithAnimations(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M13_Secretservice_Variables, actorFlags)];
        u32 flags;
        u8 beforeBodyPos[SC_MEMBER_OFFSET(M13_Secretservice_Variables, requestedBodyPosition) - SC_MEMBER_OFFSET(M13_Secretservice_Variables, seatIndex)];
        s8 requestedBodyPos;
        s8 savedBodyPos;
        u8 beforeSitUntil[SC_MEMBER_OFFSET(M13_Secretservice_Variables, wakeTime) - SC_MEMBER_OFFSET(M13_Secretservice_Variables, weaponOperations)];
        s16 sitUntil;
        u8 beforeUnk1E0[SC_MEMBER_OFFSET(M13_Secretservice_Variables, pendingState) - SC_MEMBER_OFFSET(M13_Secretservice_Variables, invalidAnimId)];
        sptr clearOnSit;
        u8 beforeGetUpAnim[SC_MEMBER_OFFSET(M13_Secretservice_Variables, getUpAnim) - SC_MEMBER_OFFSET(M13_Secretservice_Variables, returnState)];
        anim standUpAnimation;
        anim queuedStandUpAnimation;
    } HumanSitVariables;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 staySeated : 1;
        } options;
        u8 pad15[3];
        s32 bodyPosition;
        s32 delaySeconds;
        REF chair;
        union {
            u8 flags;
            struct {
                u8 maySit : 1;
                u8 preservePose : 1;
            } bits;
        } result;
        u8 pad25[3];
        s32 prevBodyPos;
    } SitDownFrame;
    enum {
        SitIndefinitely = -1,
        IsSeated = 1 << 19,
        AlternateSitHandler = 1 << 17,
        NeedsSitTransition = 1 << 21,
        PendingActivity = 1 << 5,
        MaySit = 1,
        PreservePose = 1 << 1
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    HumanSitVariables *variables = pSS->m_pScriptVariables;
    SitDownFrame *frame = (SitDownFrame *)pFrame;
    volatile SitDownFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(Alllevels_Human_SitDownWithAnimations_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_SitDownWithAnimations_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->requestedBodyPos = (s8)vframe->bodyPosition;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_MirrorSitAnimationsForBodyPosition_fc);
        return SC_CONTINUE;
    case 2:
        if (variables->standUpAnimation != Alllevels_Human_savedAnim_Sit_GetUpFront &&
            variables->queuedStandUpAnimation == Alllevels_Human_savedAnim_Sit_GetUpFrontFast) {
            variables->queuedStandUpAnimation = variables->standUpAnimation;
        }
        frame->result.flags = vframe->result.flags & ~PreservePose;
        frame->prevBodyPos = ScriptImports.Zhm3Actor__Getbodyposition(pSS->m_rThis);
        {
            Alllevels_Human_FindSitDownPosition_Frame *chairArgs = (Alllevels_Human_FindSitDownPosition_Frame *)pFrame->m_pNextVariables;
            chairArgs->posture = variables->requestedBodyPos;
            chairArgs->checkMode = vframe->chair;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_FindSitDownPosition_fc);
        return SC_CONTINUE;
    case 3:
        frame->result.flags = (frame->result.flags & ~MaySit) |
            ((volatile Alllevels_Human_FindSitDownPosition_Frame *)pFrame->m_pNextVariables)->found;
        if (!vframe->result.bits.maySit) {
            break;
        }
        variables->savedBodyPos = ScriptImports.Zhm3Actor__Getbodyposition(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Setbodypositionunknown(pSS->m_rThis);
        if (vframe->delaySeconds == 0) {
            variables->sitUntil = SitIndefinitely;
        } else {
            variables->sitUntil = (s16)(ScriptImports.Engine__Gettime() + (f32)vframe->delaySeconds);
        }
        {
            u32 flags = (variables->flags & ~IsSeated) | ((u32)(vframe->options.staySeated) << 19);
            variables->flags = flags;
            if ((flags & (IsSeated | AlternateSitHandler)) == IsSeated) {
                variables->clearOnSit = 0;
                variables->flags = (flags & ~PendingActivity) | NeedsSitTransition;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_MoveToSitPositionAndSit_fc);
                return SC_CONTINUE;
            }
        }
    case 5: {
        REF self = pSS->m_rThis;
        SF.SendCommand(self, MSG_sitdown, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 6)) {
            break;
        }
        return 0.0f;
    }
    case 4:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Human_SittingIdleState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Secretservice_RunToAlertState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Secretservice_RunToAlertState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M13_Secretservice_RunToAlertState_run_Children;

f32 M13_Secretservice_RunToAlertState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_RunToAlertState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M13_Secretservice_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Secretservice_RunToAlertState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Secretservice_RunToAlertState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Secretservice_RunToAlertState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->alertState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M13_Secretservice_PatrolState;
        frame->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next)->result;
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

typedef union {
    LocalVarEntry header;
    M13_Secretservice_SitDown_Frame Alllevels_Human_SitDownWithAnimations;
} M13_Secretservice_root_enter_Children;

f32 M13_Secretservice_root_enter(ScriptState *pSS) {
#if defined(__GNUC__) && __GNUC__ == 3
#define SECRETSERVICE_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define SECRETSERVICE_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
#undef SECRETSERVICE_OFFSET

    typedef struct {
        LocalVarEntry header;
        u8 seatFlags;
        s32 bodyPosition;
        s32 delaySeconds;
        REF chair;
    } SecretserviceSeatArguments;
#if defined(__GNUC__) && __GNUC__ == 3
#define SECRETSERVICE_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define SECRETSERVICE_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
#undef SECRETSERVICE_OFFSET

    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    M13_Secretservice_Variables *pScriptVariables;
    M13_Secretservice_root_enter_Frame *initFrame;
    volatile M13_Secretservice_root_enter_Frame *resumableInitFrame;
    volatile SecretserviceSeatArguments *seatArguments;
    u32 *const radioCheckActorCount = &M13_Secretservice_savedRadioCheckActorCount;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    initFrame = (M13_Secretservice_root_enter_Frame *)pFrame;
    resumableInitFrame = initFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(M13_Secretservice_root_enter_Children));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Secretservice_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M13_M13_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->positionController = 0;
        pScriptVariables->alertState = NULL;
        pScriptVariables->relaxedPatrol = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Patrol/Relaxed");
        pScriptVariables->turn180Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Patrol/Turn180");
        pScriptVariables->lookWatch = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
        *radioCheckActorCount = ScriptImports.Zlist__Getcount(pScriptVariables->radioCheckActors);
        initFrame->radioCheckIndex = 0;
    case 3:
    case 5:
initialize_radio_checks:
        if (resumableInitFrame->radioCheckIndex < 10) {
            s32 *radioCheckEnabled = M13_Secretservice_savedRadioChecksEnabled;
            radioCheckEnabled[resumableInitFrame->radioCheckIndex] = 1;
        case 4:
            initFrame->radioCheckIndex = resumableInitFrame->radioCheckIndex + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
            goto initialize_radio_checks;
        } else {
        case 6:
            if (ScriptImports.Scene__Objecthascontroller(pScriptVariables->controllerObject, "M13PosController") != 0) {
                pScriptVariables->positionController = ScriptImports.Scene__Getcontrolleronobject(
                    pScriptVariables->controllerObject, "M13PosController");
            }
            pScriptVariables->idleState = &M13_Secretservice_IdleState;
            if (pScriptVariables->chair != 0) {
                seatArguments = (volatile SecretserviceSeatArguments *)pFrame->m_pNextVariables;
                {
                    volatile M13_Secretservice_SitDown_Frame *vargs = (volatile M13_Secretservice_SitDown_Frame *)seatArguments;
                    vargs->delaySeconds = 10;
                    vargs->chair = pScriptVariables->chair;
                    vargs->bodyPosition = 0;
                }
                seatArguments->seatFlags |= 1;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_SitDownWithAnimations_fc);
                return SC_CONTINUE;
            }
            break;
        }
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Secretservice_ActiveState_enter(ScriptState *pSS) {
    typedef struct {
        u8 : 5;
        u8 ignoreHelpRequests : 1;
        u8 beforeActiveState[SC_MEMBER_OFFSET(M13_Secretservice_Variables, idleState) - (SC_MEMBER_OFFSET(M13_Secretservice_Variables, flags) + 0x1)];
        const STATECONTROLLER *activeState;
        u8 beforePerception[SC_MEMBER_OFFSET(M13_Secretservice_Variables, perception) - SC_MEMBER_END(M13_Secretservice_Variables, idleState)];
        ScriptPerception perception;
        u8 afterPerception[SC_MEMBER_OFFSET(M13_Secretservice_Variables, chair) - SC_MEMBER_END(M13_Secretservice_Variables, perception)];
        REF chair;
        const STATECONTROLLER *alertState;
        u8 beforeControllerObject[SC_MEMBER_OFFSET(M13_Secretservice_Variables, controllerObject) - SC_MEMBER_END(M13_Secretservice_Variables, alertState)];
        REF controllerObject;
        REF panicTarget;
        anim lookWatch;
        anim relaxedPatrol;
        anim turn180;
        REF positionController;
        REF radioCheckActors;
    } SecretserviceVariables;
#if defined(__GNUC__) && __GNUC__ == 3
#define SECRETSERVICE_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define SECRETSERVICE_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef char CheckVariables[(sizeof(void *) != 4 ||
                                    (sizeof(SecretserviceVariables) == 0x314 &&
                                        SECRETSERVICE_OFFSET(SecretserviceVariables, activeState) == 0x28 &&
                                        SECRETSERVICE_OFFSET(SecretserviceVariables, perception) == 0x50 &&
                                        SECRETSERVICE_OFFSET(ScriptPerception, level) == 0x18 &&
                                        SECRETSERVICE_OFFSET(SecretserviceVariables, chair) == 0x2f0 &&
                                        SECRETSERVICE_OFFSET(SecretserviceVariables, controllerObject) == 0x2fc &&
                                        SECRETSERVICE_OFFSET(SecretserviceVariables, panicTarget) == 0x300 &&
                                        SECRETSERVICE_OFFSET(SecretserviceVariables, lookWatch) == 0x304 &&
                                        SECRETSERVICE_OFFSET(SecretserviceVariables, positionController) == 0x30c &&
                                        SECRETSERVICE_OFFSET(SecretserviceVariables, radioCheckActors) == 0x310))
            ? 1
            : -1];
#undef SECRETSERVICE_OFFSET

    LocalVarEntry *pFrame;
    SecretserviceVariables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->activeState = &M13_Secretservice_ActiveState;
        pScriptVariables->ignoreHelpRequests = 1;
        ScriptImports.Zhm3Actor__Setignorehelprequests(pSS->m_rThis,
            pScriptVariables->ignoreHelpRequests != 0);
    }
    return __ob_rt_return(pSS);
}

f32 M13_Secretservice_ActiveState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_Variables *pScriptVariables;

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

f32 M13_Secretservice_FollowLeaderState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_Variables *pScriptVariables;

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

f32 M13_Secretservice_FollowLeaderState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_Variables *pScriptVariables;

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

f32 M13_Secretservice_FollowLeaderState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_FollowLeaderState_run_Frame *frame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Secretservice_FollowLeaderState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Secretservice_FollowLeader_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Secretservice_FollowLeader_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M13_Secretservice_FollowLeader_Frame *)pFrame->m_pNextVariables)->callback = 0;
        __ob_rt_call(pSS, pFrame, 2, &M13_Secretservice_FollowLeader_fc);
        return SC_CONTINUE;
    case 2:
        frame->followResult = ((volatile M13_Secretservice_FollowLeader_Frame *)pFrame->m_pNextVariables)->result;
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
} M13_Secretservice_ChasePanicTargetState_run_Children;

f32 M13_Secretservice_ChasePanicTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_ChasePanicTargetState_run_Frame *frame;
    volatile Alllevels_Human_DrawWeapon_Frame *next;
    LocalVarEntry *next2;
    Alllevels_Basefunc_FollowObjectRunning_Frame *next3;
    LocalVarEntry *child;
    M13_Secretservice_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Secretservice_ChasePanicTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Secretservice_ChasePanicTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Secretservice_ChasePanicTargetState_run_Children);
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
        ((ScriptStateChangeArguments *)next2)->target = &M13_Secretservice_FollowLeaderState;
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

f32 M13_Secretservice_FollowLeader(ScriptState *pSS) {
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
    const M13_Secretservice_Variables *variables = pSS->m_pScriptVariables;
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
            frame->leaderSpeed = ScriptImports.Zactor__Getactorspeed(pSS->m_rThis, variables->controllerObject);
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

void M13_Secretservice_Imports(ScriptState *pSS) {
    M13_Secretservice_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M13_M13_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->panicTarget, sizeof(pScriptVariables->panicTarget));
    SF.Input(&pScriptVariables->controllerObject, sizeof(pScriptVariables->controllerObject));
    SF.Input(&pScriptVariables->patrolWaypoint, sizeof(pScriptVariables->patrolWaypoint));
    SF.Input(&pScriptVariables->chair, sizeof(pScriptVariables->chair));
    SF.Input(&pScriptVariables->radioCheckActors, sizeof(pScriptVariables->radioCheckActors));
}

f32 M13_Secretservice_PatrolState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Secretservice_PatrolState;
    }
    return __ob_rt_return(pSS);
}

void M13_Secretservice_RadioCheckState_on_radiocheck(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Secretservice_RadioCheckState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Secretservice_RadioCheckState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_radiocheck:
        M13_Secretservice_RadioCheckState_on_radiocheck(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M13_Secretservice_RadioCheckAndPlayIdleAnimation_Frame M13_Secretservice_RadioCheckAndPlayIdleAnimation;
} M13_Secretservice_PatrolState_run_Children;

f32 M13_Secretservice_PatrolState_run(ScriptState *pSS) {

    u16 frameSize = sizeof(M13_Secretservice_PatrolState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M13_Secretservice_Variables *variables = pSS->m_pScriptVariables;
    M13_Secretservice_PatrolState_run_Frame *frame = (M13_Secretservice_PatrolState_run_Frame *)pFrame;
    volatile M13_Secretservice_PatrolState_run_Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 vSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < vSize) {
            frameSize = vSize;
        }
        LocalVarEntry *next = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (50.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->patrolWaypoint)) {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *moveArgs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            moveArgs->target = variables->patrolWaypoint;
            moveArgs->followUp = NULL;
            moveArgs->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            frame->moveResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        }
        {
            const char *pathFollowerName = "PathFollower";
            if (ScriptImports.Scene__Objecthascontroller(pSS->m_rThis, pathFollowerName) != 0) {
                frame->pathFollower = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, pathFollowerName);
                if (ScriptImports.Pathfollower__Ispathfollowervalid(vframe->pathFollower)) {
                    variables->idleState = &Alllevels_Basefunc_FollowPathState;
                }
                __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
                return SC_CONTINUE;
            case 3:
                goto patrol_loop;
            }
        }
    case 4:
    case 5:
    case 7:
patrol_loop:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M13_Secretservice_RadioCheckAndPlayIdleAnimation_fc);
        return SC_CONTINUE;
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

f32 M13_Secretservice_RadioCheckState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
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
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Human_savedAnim_UpperBody_Headset;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

f32 M13_Secretservice_PlayLookWatchAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M13_Secretservice_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->lookWatch;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Secretservice_on_pathnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (M13_Secretservice_savedStatic5 < ScriptImports.Engine__Gettime()) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Secretservice_ReactToPathNotifyState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M13_Secretservice_on_walktorefcommand(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Secretservice_PatrolState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} M13_Secretservice_on_wcgpanic_Children;

void M13_Secretservice_on_wcgpanic(ScriptState *pSS, ZMSG msg, void *pData) {
#if defined(__GNUC__) && __GNUC__ == 3
#define SECRETSERVICE_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define SECRETSERVICE_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
#undef SECRETSERVICE_OFFSET

    typedef struct {
        REF actor;
        REF outfit;
    } PanicMessage;
    typedef struct {
        LocalVarEntry header;
        REF outfit;
        REF target;
    } TargetInfoArguments;
#if defined(__GNUC__) && __GNUC__ == 3
#define SECRETSERVICE_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define SECRETSERVICE_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef char CheckMessage[(sizeof(void *) != 4 || (sizeof(PanicMessage) == 8 && SECRETSERVICE_OFFSET(PanicMessage, outfit) == 4)) ? 1 : -1];
    typedef char CheckArguments[(sizeof(void *) != 4 ||
                                    (SECRETSERVICE_OFFSET(TargetInfoArguments, outfit) == 0x14 &&
                                        SECRETSERVICE_OFFSET(TargetInfoArguments, target) == 0x18))
            ? 1
            : -1];
#undef SECRETSERVICE_OFFSET

    LocalVarEntry *callFrame;
    const PanicMessage *message = pData;
    M13_Secretservice_Variables *pScriptVariables;
    REF actor;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M13_Secretservice_on_wcgpanic_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level < eInterestlevel_Threatening) {
        volatile ScriptPerceptionArguments *perception = (volatile ScriptPerceptionArguments *)callFrame;

        perception->type = ePerceptionType_SourceNotVisible;
        perception->level = eInterestlevel_Suspicious;
        perception->source = pScriptVariables->panicTarget;
        perception->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, callFrame, 3, &Alllevels_Perceptionconverter_StorePerception_fc);

        actor = message->actor;
        if (actor == Alllevels_Perceptionconverter_savedHitman) {
            TargetInfoArguments *target = (TargetInfoArguments *)callFrame;
            target->target = actor;
            target->outfit = message->outfit;
            __ob_rt_call(pSS, callFrame, 4, &Alllevels_Perceptionconverter_SetFightTarget_fc);
        }
        ((ScriptStateChangeArguments *)callFrame)->target = &M13_Secretservice_ChasePanicTargetState;
        __ob_rt_call_state(pSS, callFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(callFrame);
}

void M13_Secretservice_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_pathnotify:
        M13_Secretservice_on_pathnotify(pSS, msg, pData);
        return;
    case MSG_wcgpanic:
        M13_Secretservice_on_wcgpanic(pSS, msg, pData);
        return;
    case MSG_walktorefcommand:
        M13_Secretservice_on_walktorefcommand(pSS, msg, pData);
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

f32 M13_Secretservice_PlayPatrolAnimationsWithTurn(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M13_Secretservice_PlayPatrolAnimationsWithTurn_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    M13_Secretservice_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M13_Secretservice_PlayPatrolAnimationsWithTurn_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        vframe->index = 0;
    case 2:
    case 5:
try_next_outbound_patrol_animation:
        if (vframe->index < vframe->count) {
            animationClip = pScriptVariables->relaxedPatrol;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 6:
        animationClip = pScriptVariables->turn180Anim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
        vframe->index++;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto try_next_outbound_patrol_animation;
    case 7:
        vframe->index = 0;
    case 8:
    case 11:
try_next_return_patrol_animation:
        if (vframe->index < vframe->count) {
            animationClip = pScriptVariables->relaxedPatrol;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        break;
    case 9:
    case 10:
        vframe->index++;
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
        goto try_next_return_patrol_animation;
    case 12:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Secretservice_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M13_Secretservice_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M13_Secretservice_root_enter_fc);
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

f32 M13_Secretservice_ReactToPathNotifyState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M13_Secretservice_ReactToPathNotifyState_run_Frame *frame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M13_Secretservice_PerformRadioCheck_Frame);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Secretservice_ReactToPathNotifyState_run_Frame *)pFrame;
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
        __ob_rt_call(pSS, pFrame, 2, &M13_Secretservice_PerformRadioCheck_fc);
        return SC_CONTINUE;
    case 2:
        frame->radioCheckResult = (frame->radioCheckResult & 0xFE) | (((M13_Secretservice_PerformRadioCheck_Frame *)pFrame->m_pNextVariables)->result & 1);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M13_Secretservice_PerformRadioCheck_Children;

f32 M13_Secretservice_PerformRadioCheck(ScriptState *pSS) {
    typedef struct {
        u8 beforeTarget[SC_MEMBER_OFFSET(M13_Secretservice_Variables, alertState)];
        uptr investigateWaypoint;
        REF patrolWaypoint;
        u8 beforeRadioActors[SC_MEMBER_OFFSET(M13_Secretservice_Variables, radioCheckActors) - SC_MEMBER_OFFSET(M13_Secretservice_Variables, controllerObject)];
        REF radioCheckActors;
    } SecretserviceRadioVariables;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SecretserviceRadioVariables *variables = pSS->m_pScriptVariables;
    M13_Secretservice_PerformRadioCheck_Frame *frame = (M13_Secretservice_PerformRadioCheck_Frame *)pFrame;
    volatile M13_Secretservice_PerformRadioCheck_Frame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_Secretservice_PerformRadioCheck_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Secretservice_PerformRadioCheck_Children);
        pFrame->m_lExitFunctionIndex = 5;
    }
    case 1: {
        u8 busy = *(_Bool *)&M13_Secretservice_savedRadioCheckBusy;
        u16 lockedFlags = pSS->m_Flags | SC_KEEP_RUNNING;
        pSS->m_Flags = lockedFlags;
        if (busy) {
            frame->result = 0;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            break;
        }
        *(_Bool *)&M13_Secretservice_savedRadioCheckBusy = 1;
        pSS->m_Flags = lockedFlags & ~SC_KEEP_RUNNING;
        {
            s32 index = *(s32 *)&M13_Secretservice_savedRadioCheckIndex;
            frame->slotEnabled = M13_Secretservice_savedRadioChecksEnabled[index];
            if (vframe->slotEnabled == 1) {
                frame->checkedActor = ScriptImports.Zlist__Getref(variables->radioCheckActors, index);
                if (vframe->checkedActor != 0) {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animArgs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    animArgs->clip = Alllevels_Human_savedAnim_UpperBody_Headset;
                    animArgs->playbackMode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
            }
        }
    }
    case 3:
    case 4:
advance_slot:
        {
            s32 nextIndex = *(s32 *)&M13_Secretservice_savedRadioCheckIndex + 1;
            *(u32 *)&M13_Secretservice_savedRadioCheckIndex = (u32)(nextIndex >= *(s32 *)&M13_Secretservice_savedRadioCheckActorCount ? 0 : nextIndex);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 5:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        {
            f32 now = ScriptImports.Engine__Gettime();
            *(_Bool *)&M13_Secretservice_savedRadioCheckBusy = 0;
            M13_Secretservice_savedStatic5 = now + M13_Secretservice_savedStatic4;
        }
        frame->result = 1;
        break;
    case 2:
        frame->awakeCheckActor = vframe->checkedActor;
        if (ScriptImports.Zactor__Isawake(vframe->awakeCheckActor)) {
            SF.SendCommand(vframe->checkedActor, MSG_radiocheck, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
            goto advance_slot;
        } else {
            ScriptState *alien;
            frame->alienHandle = SF.FindScriptStateByRef(vframe->checkedActor, "m13.secretservice");
            M13_Secretservice_savedRadioChecksEnabled[*(u32 *)&M13_Secretservice_savedRadioCheckIndex] = 0;
            alien = SF.GetAlienScriptState(vframe->alienHandle);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            variables->investigateWaypoint = ((const SecretserviceRadioVariables *)alien->m_pScriptVariables)->patrolWaypoint;
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M13_Secretservice_RunToAlertState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Secretservice_StaticImports(ScriptState *pSS) {
}

void M13_Secretservice_Initialize(void) {
    M13_Secretservice_savedRadioCheckActorCount = 6;
    M13_Secretservice_savedRadioCheckIndex = 0;
    M13_Secretservice_savedStatic4 = 20.0f;
    *(_Bool *)&M13_Secretservice_savedRadioCheckBusy = 0;
    M13_Secretservice_savedStatic5 = ScriptImports.Engine__Gettime() + M13_Secretservice_savedStatic4;
    M13_Secretservice_savedStatic6 = ScriptImports.Engine__Gettime() + 100.0f;
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M13_Secretservice_PerformRadioCheck_Frame M13_Secretservice_PerformRadioCheck;
    LocalVarEntry header;
} M13_Secretservice_RadioCheckAndPlayIdleAnimation_Children;

f32 M13_Secretservice_RadioCheckAndPlayIdleAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        union {
            sptr tensionUpdateSeconds;
            u8 radioCheckFlags;
        } value;
    } SecretserviceRadioCheckFrame;
#if defined(__GNUC__) && __GNUC__ == 3
#define SECRETSERVICE_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define SECRETSERVICE_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef char CheckFrame[(sizeof(void *) != 4 ||
                                SECRETSERVICE_OFFSET(SecretserviceRadioCheckFrame, value) == 0x14)
            ? 1
            : -1];
    enum { RadioCheckCompleted = 1 };
#undef SECRETSERVICE_OFFSET

    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    const f32 *nextRadioCheck = (const f32 *)&M13_Secretservice_savedStatic5;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(sizeof(M13_Secretservice_RadioCheckAndPlayIdleAnimation_Children));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Secretservice_RadioCheckAndPlayIdleAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (*nextRadioCheck < ScriptImports.Engine__Gettime()) {
            __ob_rt_call(pSS, pFrame, 2, &M13_Secretservice_PerformRadioCheck_fc);
            return SC_CONTINUE;
        }
        goto update_tension;
    case 2: {
        M13_Secretservice_RadioCheckAndPlayIdleAnimation_Frame *radioCheck = (M13_Secretservice_RadioCheckAndPlayIdleAnimation_Frame *)pFrame;
        volatile M13_Secretservice_PerformRadioCheck_Frame *result = (volatile M13_Secretservice_PerformRadioCheck_Frame *)pFrame->m_pNextVariables;
        ((volatile SecretserviceRadioCheckFrame *)radioCheck)->value.radioCheckFlags =
            (radioCheck->radioCheckFlags & ~RadioCheckCompleted) |
            (result->result & RadioCheckCompleted);
    }
update_tension:
        ((SecretserviceRadioCheckFrame *)pFrame->m_pNextVariables)->value.tensionUpdateSeconds = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        if (ScriptImports.Engine__Random() < 0.03f) {
            __ob_rt_call(pSS, pFrame, 4, &M13_Secretservice_PlayLookWatchAnimation_fc);
            return SC_CONTINUE;
        }
        break;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Secretservice_UnpackResources(ScriptState *pSS) {
}

void M13_Secretservice_UnpackStaticResources(ScriptState *pSS) {
}

f32 M13_Secretservice_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Secretservice_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Secretservice_IdleState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M13_Secretservice_IdleState_run_Children;

f32 M13_Secretservice_IdleState_run(ScriptState *pSS) {

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_Secretservice_IdleState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Secretservice_IdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
    case 2:
    case 3:
    case 5:
        if (M13_Secretservice_savedStatic6 <= ScriptImports.Engine__Gettime()) {
            goto transition_to_patrol;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
transition_to_patrol:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M13_Secretservice_PatrolState;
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
