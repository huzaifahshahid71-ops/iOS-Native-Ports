#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "payloads.h"

#define M03_M03_WARDROBEGUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 wardrobeFlags; \
        struct { \
            u8 inWardrobeArea : 1; \
            u8 isWatching : 1; \
            u8 cutSceneEnded : 1; \
            u8 : 5; \
            s8 wardrobeStep; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF cutSequence; \
    REF hiddenItem; \
    REF wardrobeArea; \
    REF firstWatchPoint; \
    REF secondWatchPoint; \
    REF thirdWatchPoint; \
    REF clothes; \
    s32 entrySuit; \
    REF watchTarget;

typedef struct {
    M03_M03_WARDROBEGUARD_VARIABLES
} M03_M03_Wardrobeguard_Variables;
typedef char check_m03_m03_wardrobeguard_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Wardrobeguard_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_Frame;
typedef char check_m03_m03_wardrobeguard_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad[3];
    s32 nearestPoint;
    s32 watchPoint;
} M03_M03_Wardrobeguard_UpdateWatchTarget_Frame;
typedef char check_m03_m03_wardrobeguard_updatewatchtarget_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Wardrobeguard_UpdateWatchTarget_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF nearestPoint;
    f32 distancebetweenobjects;
    f32 nearestDistance;
    REF nearest;
} M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame;
typedef char check_m03_m03_wardrobeguard_findnearestwatchpoint_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 detachResult;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Wardrobeguard_CutSceneState_destroy_Frame;
typedef char check_m03_m03_wardrobeguard_cutscenestate_destroy_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Wardrobeguard_CutSceneState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 nearestPoint;
} M03_M03_Wardrobeguard_WatchNearestPointState_run_Frame;
typedef char check_m03_m03_wardrobeguard_watchnearestpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Wardrobeguard_WatchNearestPointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 flag14_1 : 1;
            u16 : 14;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M03_M03_Wardrobeguard_UpdateWatchTargetState_run_Frame;
typedef char check_m03_m03_wardrobeguard_updatewatchtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Wardrobeguard_UpdateWatchTargetState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_UpdateWatchTarget_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_FindNearestWatchPoint_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_root_run_fc;
const STATECONTROLLER M03_M03_Wardrobeguard_root;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_StartFollowPathState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_StartFollowPathState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_CutSceneState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_CutSceneState_run_fc;
const STATECONTROLLER M03_M03_Wardrobeguard_CutSceneState;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_StandRelaxedState_run_fc;
const STATECONTROLLER M03_M03_Wardrobeguard_StandRelaxedState;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_StartFollowPathState_run_fc;
const STATECONTROLLER M03_M03_Wardrobeguard_StartFollowPathState;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_HitmanAsksQuestionState_run_fc;
const STATECONTROLLER M03_M03_Wardrobeguard_HitmanAsksQuestionState;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_WatchNearestPointState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_WatchNearestPointState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_WatchNearestPointState_run_fc;
const STATECONTROLLER M03_M03_Wardrobeguard_WatchNearestPointState;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_UpdateWatchTargetState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_UpdateWatchTargetState_run_fc;
const STATECONTROLLER M03_M03_Wardrobeguard_UpdateWatchTargetState;
f32 M03_M03_Wardrobeguard_UpdateWatchTarget(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_root_enter(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_FindNearestWatchPoint(ScriptState *pSS);
void M03_M03_Wardrobeguard_Imports(ScriptState *pSS);
void M03_M03_Wardrobeguard_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Wardrobeguard_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel(ScriptState *pSS);
void M03_M03_Wardrobeguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Wardrobeguard_root_run(ScriptState *pSS);
void M03_M03_Wardrobeguard_StaticImports(ScriptState *pSS);
void M03_M03_Wardrobeguard_Initialize(void);
void M03_M03_Wardrobeguard_UnpackResources(ScriptState *pSS);
void M03_M03_Wardrobeguard_UnpackStaticResources(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_StartFollowPathState_enter(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_StartFollowPathState_destroy(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_CutSceneState_destroy(ScriptState *pSS);
void M03_M03_Wardrobeguard_CutSceneState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Wardrobeguard_CutSceneState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Wardrobeguard_CutSceneState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Wardrobeguard_CutSceneState_run(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_StandRelaxedState_run(ScriptState *pSS);
void M03_M03_Wardrobeguard_StandRelaxedState_on_m03_talklobby(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Wardrobeguard_StandRelaxedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Wardrobeguard_StartFollowPathState_run(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_HitmanAsksQuestionState_run(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_WatchNearestPointState_enter(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_WatchNearestPointState_destroy(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_WatchNearestPointState_run(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_UpdateWatchTargetState_enter(ScriptState *pSS);
f32 M03_M03_Wardrobeguard_UpdateWatchTargetState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Wardrobeguard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_fc,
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
    &M03_M03_Wardrobeguard_UpdateWatchTarget_fc,
};
enum {
    VSlot_WalkToLocation = 20
};
static const STATECONTROLLER *const M03_M03_Wardrobeguard_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_UpdateWatchTarget_fc = { M03_M03_Wardrobeguard_UpdateWatchTarget, sizeof(M03_M03_Wardrobeguard_UpdateWatchTarget_Frame), SC_LOCALS_SIZE(M03_M03_Wardrobeguard_UpdateWatchTarget_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_root_enter_fc = { M03_M03_Wardrobeguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_FindNearestWatchPoint_fc = { M03_M03_Wardrobeguard_FindNearestWatchPoint, sizeof(M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame), SC_LOCALS_SIZE(M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame, distancebetweenobjects), 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_fc = { M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel, sizeof(M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_root_run_fc = { M03_M03_Wardrobeguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_StartFollowPathState_enter_fc = { M03_M03_Wardrobeguard_StartFollowPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_StartFollowPathState_destroy_fc = { M03_M03_Wardrobeguard_StartFollowPathState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_CutSceneState_destroy_fc = { M03_M03_Wardrobeguard_CutSceneState_destroy, sizeof(M03_M03_Wardrobeguard_CutSceneState_destroy_Frame), SC_LOCALS_SIZE(M03_M03_Wardrobeguard_CutSceneState_destroy_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_CutSceneState_run_fc = { M03_M03_Wardrobeguard_CutSceneState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_StandRelaxedState_run_fc = { M03_M03_Wardrobeguard_StandRelaxedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_StartFollowPathState_run_fc = { M03_M03_Wardrobeguard_StartFollowPathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_HitmanAsksQuestionState_run_fc = { M03_M03_Wardrobeguard_HitmanAsksQuestionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_WatchNearestPointState_enter_fc = { M03_M03_Wardrobeguard_WatchNearestPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_WatchNearestPointState_destroy_fc = { M03_M03_Wardrobeguard_WatchNearestPointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_WatchNearestPointState_run_fc = { M03_M03_Wardrobeguard_WatchNearestPointState_run, sizeof(M03_M03_Wardrobeguard_WatchNearestPointState_run_Frame), SC_LOCALS_SIZE(M03_M03_Wardrobeguard_WatchNearestPointState_run_Frame, nearestPoint), 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_UpdateWatchTargetState_enter_fc = { M03_M03_Wardrobeguard_UpdateWatchTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Wardrobeguard_UpdateWatchTargetState_run_fc = { M03_M03_Wardrobeguard_UpdateWatchTargetState_run, sizeof(M03_M03_Wardrobeguard_UpdateWatchTargetState_run_Frame), SC_LOCALS_SIZE(M03_M03_Wardrobeguard_UpdateWatchTargetState_run_Frame, unknown17), 0 };
const STATECONTROLLER M03_M03_Wardrobeguard_root = { &M03_M03_Wardrobeguard_root_run_fc, &M03_M03_Wardrobeguard_root_enter_fc, 0, 0, M03_M03_Wardrobeguard_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M03_M03_Wardrobeguard_CutSceneState = { &M03_M03_Wardrobeguard_CutSceneState_run_fc, 0, &M03_M03_Wardrobeguard_CutSceneState_destroy_fc, M03_M03_Wardrobeguard_CutSceneState_messages, M03_M03_Wardrobeguard_functions, 3, 6, &M03_M03_Wardrobeguard_StartFollowPathState, 0 };
const STATECONTROLLER M03_M03_Wardrobeguard_StandRelaxedState = { &M03_M03_Wardrobeguard_StandRelaxedState_run_fc, 0, 0, M03_M03_Wardrobeguard_StandRelaxedState_messages, M03_M03_Wardrobeguard_functions, 3, 6, &M03_M03_Wardrobeguard_StartFollowPathState, 0 };
const STATECONTROLLER M03_M03_Wardrobeguard_StartFollowPathState = { &M03_M03_Wardrobeguard_StartFollowPathState_run_fc, &M03_M03_Wardrobeguard_StartFollowPathState_enter_fc, &M03_M03_Wardrobeguard_StartFollowPathState_destroy_fc, M03_M03_Wardrobeguard_StandRelaxedState_messages, M03_M03_Wardrobeguard_functions, 2, 6, &M03_M03_Wardrobeguard_root, 0 };
const STATECONTROLLER M03_M03_Wardrobeguard_HitmanAsksQuestionState = { &M03_M03_Wardrobeguard_HitmanAsksQuestionState_run_fc, 0, 0, M03_M03_Wardrobeguard_StandRelaxedState_messages, M03_M03_Wardrobeguard_functions, 3, 6, &M03_M03_Wardrobeguard_StartFollowPathState, 0 };
const STATECONTROLLER M03_M03_Wardrobeguard_WatchNearestPointState = { &M03_M03_Wardrobeguard_WatchNearestPointState_run_fc, &M03_M03_Wardrobeguard_WatchNearestPointState_enter_fc, &M03_M03_Wardrobeguard_WatchNearestPointState_destroy_fc, M03_M03_Wardrobeguard_StandRelaxedState_messages, M03_M03_Wardrobeguard_functions, 3, 6, &M03_M03_Wardrobeguard_StartFollowPathState, 0 };
const STATECONTROLLER M03_M03_Wardrobeguard_UpdateWatchTargetState = { &M03_M03_Wardrobeguard_UpdateWatchTargetState_run_fc, &M03_M03_Wardrobeguard_UpdateWatchTargetState_enter_fc, 0, M03_M03_Wardrobeguard_StandRelaxedState_messages, M03_M03_Wardrobeguard_functions, 3, 6, &M03_M03_Wardrobeguard_StartFollowPathState, 0 };
static const SCRIPTIMPORT M03_M03_Wardrobeguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Wardrobeguard_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Wardrobeguard = {
    "M03_M03_Wardrobeguard",
    sizeof(M03_M03_Wardrobeguard_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M03_M03_Wardrobeguard_root,
    &__ob_script_Alllevels_Guard,
    M03_M03_Wardrobeguard_virtual_states,
    M03_M03_Wardrobeguard_ProcessMessage,
    M03_M03_Wardrobeguard_Initialize,
    M03_M03_Wardrobeguard_statics,
    M03_M03_Wardrobeguard_Imports,
    M03_M03_Wardrobeguard_StaticImports,
    M03_M03_Wardrobeguard_UnpackResources,
    M03_M03_Wardrobeguard_UnpackStaticResources,
    M03_M03_Wardrobeguard_properties
};

f32 M03_M03_Wardrobeguard_UpdateWatchTarget(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Wardrobeguard_UpdateWatchTarget_Frame *frame;
    const volatile M03_M03_Wardrobeguard_UpdateWatchTarget_Frame *vframe;
    LocalVarEntry *child;
    s32 watchPoint;
    u16 frameSize = sizeof(M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame);
    u16 inputSize;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Wardrobeguard_UpdateWatchTarget_Frame *)pFrame;
    vframe = (const volatile M03_M03_Wardrobeguard_UpdateWatchTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Wardrobeguard_FindNearestWatchPoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame *)pFrame->m_pNextVariables;
        frame->nearestPoint = next->nearestPoint;
        frame->watchPoint = vframe->nearestPoint;
        if (pScriptVariables->watchTarget != vframe->watchPoint) {
            watchPoint = vframe->watchPoint;
            pScriptVariables->watchTarget = watchPoint;
            virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation);
            ((Alllevels_Basefunc_WalkToLocation_Frame *)next)->target = watchPoint;
            __ob_rt_call(pSS, pFrame, 3, virtualFunction);
            return SC_CONTINUE;
        }
        break;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Basefunc_WalkToLocation_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Wardrobeguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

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
        pScriptVariables->wardrobeStep = 1;
        pScriptVariables->watchTarget = 0;
        pScriptVariables->isWatching = 0;
        pScriptVariables->inWardrobeArea = 0;
        pScriptVariables->cutSceneEnded = 0;
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionhide, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            ScriptImports.Scene__Makeinactive(pScriptVariables->hiddenItem);
            pScriptVariables->idleState = &M03_M03_Wardrobeguard_StartFollowPathState;
            pScriptVariables->ignoreNotoriety = 1;
            pScriptVariables->noRagdollDeath = 1;
            break;
        }
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Wardrobeguard_FindNearestWatchPoint(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame *search = (M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame *)pFrame;
    volatile M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame *live = (volatile M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame *)pFrame;
    const M03_M03_Wardrobeguard_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        live->nearestDistance = ScriptImports.Scene__Getdistancebetweenobjects(Alllevels_Perceptionconverter_savedHitman, variables->secondWatchPoint);
        live->nearest = variables->secondWatchPoint;
        live->distancebetweenobjects = ScriptImports.Scene__Getdistancebetweenobjects(Alllevels_Perceptionconverter_savedHitman, variables->firstWatchPoint);
        if (live->distancebetweenobjects < live->nearestDistance) {
            live->nearestDistance = live->distancebetweenobjects;
            live->nearest = variables->firstWatchPoint;
        }
        live->distancebetweenobjects = ScriptImports.Scene__Getdistancebetweenobjects(Alllevels_Perceptionconverter_savedHitman, variables->thirdWatchPoint);
        if (live->distancebetweenobjects < live->nearestDistance) {
            live->nearestDistance = live->distancebetweenobjects;
            live->nearest = variables->thirdWatchPoint;
        }
        search->nearestPoint = live->nearest;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Wardrobeguard_Imports(ScriptState *pSS) {
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->hiddenItem, sizeof(pScriptVariables->hiddenItem));
    SF.Input(&pScriptVariables->clothes, sizeof(pScriptVariables->clothes));
    SF.Input(&pScriptVariables->wardrobeArea, sizeof(pScriptVariables->wardrobeArea));
    SF.Input(&pScriptVariables->secondWatchPoint, sizeof(pScriptVariables->secondWatchPoint));
    SF.Input(&pScriptVariables->firstWatchPoint, sizeof(pScriptVariables->firstWatchPoint));
    SF.Input(&pScriptVariables->thirdWatchPoint, sizeof(pScriptVariables->thirdWatchPoint));
    SF.Input(&pScriptVariables->entrySuit, sizeof(pScriptVariables->entrySuit));
    SF.Input(&pScriptVariables->cutSequence, sizeof(pScriptVariables->cutSequence));
}

void M03_M03_Wardrobeguard_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    typedef struct { REF area; } AreaEvent;
    const AreaEvent *event = pData;
    M03_M03_Wardrobeguard_Variables *guard;
    REF firstArea, wardrobeArea;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    guard = pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    firstArea = event->area;
    wardrobeArea = guard->wardrobeArea;
    if (firstArea == wardrobeArea) {
        guard->inWardrobeArea = 1;
    }
    if ((event->area == wardrobeArea) && (pScriptVariables->perception.level == eInterestlevel_Neutral) && (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == pScriptVariables->entrySuit)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Wardrobeguard_UpdateWatchTargetState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Wardrobeguard_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    typedef struct { REF area; } AreaEvent;
    const AreaEvent *event = pData;
    M03_M03_Wardrobeguard_Variables *guard;
    REF firstArea, wardrobeArea;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    guard = pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    firstArea = event->area;
    wardrobeArea = guard->wardrobeArea;
    if (firstArea == wardrobeArea) {
        guard->inWardrobeArea = 0;
    }
    if ((event->area == wardrobeArea) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Wardrobeguard_StandRelaxedState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_Frame *filter = (M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_Frame *)pFrame;
    const volatile M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_Frame *input = (const volatile M03_M03_Wardrobeguard_AdjustSoundPerceptionLevel_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!((input->level == eInterestlevel_Neutral || input->level == eInterestlevel_Interesting) &&
                input->perception.type == ePerceptionType_Sound_FootStep)) {
            filter->result = input->level;
        }
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Wardrobeguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M03_M03_Wardrobeguard_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M03_M03_Wardrobeguard_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M03_M03_Wardrobeguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Wardrobeguard_root_enter_fc);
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

void M03_M03_Wardrobeguard_StaticImports(ScriptState *pSS) {
}

void M03_M03_Wardrobeguard_Initialize(void) {
}

void M03_M03_Wardrobeguard_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Wardrobeguard_UnpackStaticResources(ScriptState *pSS) {
}

f32 M03_M03_Wardrobeguard_StartFollowPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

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

f32 M03_M03_Wardrobeguard_StartFollowPathState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->watchTarget = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Wardrobeguard_CutSceneState_destroy(ScriptState *pSS) {
    Alllevels_Human_DetachItemFromLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Wardrobeguard_CutSceneState_destroy_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Wardrobeguard_CutSceneState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_DetachItemFromLeftHand_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_DetachItemFromLeftHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        pScriptVariables->cutSceneEnded = 0;
        ScriptImports.Scene__Makeactive(pScriptVariables->hiddenItem);
        ScriptImports.Item__Setowner(Alllevels_Perceptionconverter_savedHitman, pScriptVariables->hiddenItem);
        if (ScriptImports.Item__Getlhanditem(Alllevels_Perceptionconverter_savedHitman) != 0) {
            next = (Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables;
            next->actor = Alllevels_Perceptionconverter_savedHitman;
            next->item = pScriptVariables->clothes;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
restore_clothes_owner:
        ScriptImports.Item__Setowner(pSS->m_rThis, pScriptVariables->clothes);
        pScriptVariables->wardrobeStep = 1;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    case 2:
        frame->detachResult = (frame->detachResult & 0xFE) | (((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto restore_clothes_owner;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Wardrobeguard_CutSceneState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->wardrobeArea) {
        pScriptVariables->inWardrobeArea = 0;
    }
}

void M03_M03_Wardrobeguard_CutSceneState_on_cutend(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->cutSceneEnded = 1;
}

void M03_M03_Wardrobeguard_CutSceneState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cutend:
        M03_M03_Wardrobeguard_CutSceneState_on_cutend(pSS, MSG_cutend, pData);
        return;
    case MSG_checkinsideleave:
        M03_M03_Wardrobeguard_CutSceneState_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
        return;
    }
    M03_M03_Wardrobeguard_StandRelaxedState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M03_M03_Wardrobeguard_CutSceneState_run(ScriptState *pSS) {
    enum { CutSceneEnded = 1 << 2 };
    const f32 waitForEvent = SC_YIELD;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M03_M03_Wardrobeguard_Variables *variables;
    REF self;
    REF sceneActor;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        self = pSS->m_rThis;
        sceneActor = self;
        SF.SendCommand(variables->cutSequence, MSG_cutsequence_startscene, &sceneActor, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
    case 3:
        if (!(variables->wardrobeFlags & CutSceneEnded) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 3;
            return waitForEvent;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Wardrobeguard_WatchNearestPointState;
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Wardrobeguard_StandRelaxedState_run_Children;

f32 M03_M03_Wardrobeguard_StandRelaxedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Wardrobeguard_StandRelaxedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Wardrobeguard_StandRelaxedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->watchTarget = 0;
        pScriptVariables->isWatching = 0;
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 1.5f;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M03_M03_Wardrobeguard_StandRelaxedState_on_m03_talklobby(ScriptState *pSS, ZMSG msg, void *pData) {
    const M03_M03_Wardrobeguard_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (ScriptImports.Item__Getowner(variables->clothes) == Alllevels_Perceptionconverter_savedHitman) {
        ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Wardrobeguard_CutSceneState;
        __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
    } else {
        ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Wardrobeguard_HitmanAsksQuestionState;
        __ob_rt_call_state(pSS, frame, 6, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M03_M03_Wardrobeguard_StandRelaxedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m03_talklobby:
        M03_M03_Wardrobeguard_StandRelaxedState_on_m03_talklobby(pSS, msg, pData);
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

f32 M03_M03_Wardrobeguard_StartFollowPathState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 M03_M03_Wardrobeguard_HitmanAsksQuestionState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeDialogStage[SC_MEMBER_OFFSET(M03_M03_Wardrobeguard_Variables, wardrobeFlags) + 1];
        s8 dialogStage;
    } WardrobeGuardVariables;
    typedef char check_wardrobe_s4_layout[(sizeof(void *) != 4 ||
                                              sizeof(WardrobeGuardVariables) == 0x2de)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WardrobeGuardVariables *vars = (WardrobeGuardVariables *)pSS->m_pScriptVariables;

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
    case 1:
        switch (vars->dialogStage) {
        case 1:
            ScriptImports.Dialog__Startdialog(
                Alllevels_Perceptionconverter_savedHitman,
                pSS->m_rThis,
                "M03/Dialogue/HMQuestionWardrobe1/M03_HQW1_",
                "HM",
                "OpWork");
            vars->dialogStage++;
            break;
        case 2:
            ScriptImports.Dialog__Startdialog(
                Alllevels_Perceptionconverter_savedHitman,
                pSS->m_rThis,
                "M03/Dialogue/HMQuestionWardrobe2/M03_HQW2_",
                "HM",
                "OpWork");
            vars->dialogStage++;
            break;
        default:
            ScriptImports.Dialog__Startdialog(
                Alllevels_Perceptionconverter_savedHitman,
                pSS->m_rThis,
                "M03/Dialogue/HMQuestionWardrobe3/M03_HQW3_",
                "HM",
                "OpWork");
            break;
        }
    case 2:
    case 3:
    case 5:
        if (!ScriptImports.Dialog__Isplaying()) {
            goto dialog_finished;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.2f;
    case 6:
dialog_finished:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Wardrobeguard_WatchNearestPointState;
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

f32 M03_M03_Wardrobeguard_WatchNearestPointState_enter(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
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
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionshow, NULL, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Wardrobeguard_WatchNearestPointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionhide, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame M03_M03_Wardrobeguard_FindNearestWatchPoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Wardrobeguard_WatchNearestPointState_run_Children;

f32 M03_M03_Wardrobeguard_WatchNearestPointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Wardrobeguard_WatchNearestPointState_run_Frame *frame;
    const volatile M03_M03_Wardrobeguard_WatchNearestPointState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Wardrobeguard_WatchNearestPointState_run_Frame *)pFrame;
    vframe = (const volatile M03_M03_Wardrobeguard_WatchNearestPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Wardrobeguard_WatchNearestPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Wardrobeguard_WatchNearestPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->wardrobeFlags & 1)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Wardrobeguard_StandRelaxedState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Wardrobeguard_FindNearestWatchPoint_fc);
        return SC_CONTINUE;
    case 3:
        frame->nearestPoint = ((volatile M03_M03_Wardrobeguard_FindNearestWatchPoint_Frame *)pFrame->m_pNextVariables)->nearestPoint;
        if (vframe->nearestPoint != pScriptVariables->watchTarget) {
            pScriptVariables->isWatching = 1;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Wardrobeguard_UpdateWatchTargetState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M03_M03_Wardrobeguard_UpdateWatchTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Wardrobeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Wardrobeguard_UpdateWatchTargetState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M03_M03_Wardrobeguard_UpdateWatchTarget_Frame M03_M03_Wardrobeguard_UpdateWatchTarget;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Wardrobeguard_UpdateWatchTargetState_run_Children;

f32 M03_M03_Wardrobeguard_UpdateWatchTargetState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforeAbortFlag[SC_MEMBER_OFFSET(M03_M03_Wardrobeguard_Variables, pathStatus)];
        s32 abortFlag;
        u8 beforeGuardFlags[SC_MEMBER_OFFSET(M03_M03_Wardrobeguard_Variables, wardrobeFlags) - SC_MEMBER_OFFSET(M03_M03_Wardrobeguard_Variables, speechReason)];
        ScriptFlagWord guardFlags;
        u8 beforeWatchTarget[SC_MEMBER_OFFSET(M03_M03_Wardrobeguard_Variables, watchTarget) - SC_MEMBER_OFFSET(M03_M03_Wardrobeguard_Variables, cutSequence)];
        REF watchTarget;
    } WardrobeGuardVariables;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepResults;
    } WardrobeState6Frame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } SetAnimArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF target;
    } MoveToTargetArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 options;
        u8 pad16[2];
        f32 turnSpeed;
        REF target;
    } TurnToTargetArguments;
    typedef char check_wardrobe_s6_layout[(sizeof(void *) != 4 || (sizeof(WardrobeGuardVariables) == 0x304 && sizeof(SetAnimArguments) == 0x1c && sizeof(MoveToTargetArguments) == 0x1c && sizeof(TurnToTargetArguments) == 0x20)) ? 1 : -1];
    enum { BaseCallFrameSize = sizeof(M03_M03_Wardrobeguard_UpdateWatchTargetState_run_Children),
        SlotMove = 20,
        SlotTurn = 50 };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WardrobeGuardVariables *vars = (WardrobeGuardVariables *)pSS->m_pScriptVariables;
    WardrobeState6Frame *frame = (WardrobeState6Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotMove)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotTurn)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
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
        if (!vars->guardFlags.bits.b0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Wardrobeguard_StandRelaxedState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        if (!vars->guardFlags.bits.b1) {
            volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = *(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        case 3:
            pFrame->m_lFunctionIndex = 4;
            return 0.8f;
        case 4:
            vars->guardFlags.bits.b1 = 0;
        }
        __ob_rt_call(pSS, pFrame, 5, &M03_M03_Wardrobeguard_UpdateWatchTarget_fc);
        return SC_CONTINUE;
    case 5:
        ((MoveToTargetArguments *)pFrame->m_pNextVariables)->target = vars->watchTarget;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, SlotMove));
        return SC_CONTINUE;
    case 6:
        frame->stepResults.b1 = ((const MoveToTargetArguments *)pFrame->m_pNextVariables)->result.b0;
    case 7:
    case 8:
    case 10:
        if (vars->abortFlag != 0) {
            goto finish_watch;
        }
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M03_M03_Wardrobeguard_UpdateWatchTarget_fc);
        return SC_CONTINUE;
    case 11:
finish_watch:
        {
            volatile TurnToTargetArguments *turn = (volatile TurnToTargetArguments *)pFrame->m_pNextVariables;
            turn->target = vars->watchTarget;
            turn->options.b0 = 0;
            ((volatile TurnToTargetArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, SlotTurn));
            return SC_CONTINUE;
        }
    case 12:
        frame->stepResults.b0 = ((const TurnToTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Wardrobeguard_WatchNearestPointState;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 13:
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
