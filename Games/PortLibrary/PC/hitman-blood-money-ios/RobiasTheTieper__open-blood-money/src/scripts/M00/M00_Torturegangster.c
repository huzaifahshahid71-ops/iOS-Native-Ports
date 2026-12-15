#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M00_TORTUREGANGSTER_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    ScriptReference gasCanItem; \
    REF gasEmitter; \
    REF pourTarget; \
    REF lawyerActor; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followUpState; \
    s16 bobPourPetrolAnim; \
    anim pourClip;

typedef struct {
    M00_TORTUREGANGSTER_VARIABLES
} M00_Torturegangster_Variables;
typedef char check_m00_torturegangster_variables[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_Variables) == 0x2f4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M00_Torturegangster_AdjustFinalPerceptionLevel_Frame;
typedef char check_m00_torturegangster_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 random;
    anim clip;
    u8 unknown1A[2];
} M00_Torturegangster_PlayTalkingAnimation_Frame;
typedef char check_m00_torturegangster_playtalkinganimation_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_PlayTalkingAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKTRESPASSWARNING_ARGUMENTS
} M00_Torturegangster_SpeakTrespassWarning_Frame;
typedef char check_m00_torturegangster_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad;
    u8 unknown16;
    u8 unknown17;
} M00_Torturegangster_root_enter_Frame;
typedef char check_m00_torturegangster_root_enter_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 lawyerActor;
} M00_Torturegangster_TortureLawyerState_enter_Frame;
typedef char check_m00_torturegangster_torturelawyerstate_enter_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_TortureLawyerState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s16 pourEndFrame;
    u8 unknown1A[2];
    s32 lighterFrame;
    s32 initialMoveResult;
    s32 canMoveResult;
    s32 returnMoveResult;
} M00_Torturegangster_TortureLawyerState_run_Frame;
typedef char check_m00_torturegangster_torturelawyerstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_TortureLawyerState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[2];
    u8 unknown17;
} M00_Torturegangster_PsychoAndLawyerDialogueState_run_Frame;
typedef char check_m00_torturegangster_psychoandlawyerdialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_PsychoAndLawyerDialogueState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointAndUseObjectResult;
} M00_Torturegangster_WalkToWaypointState_run_Frame;
typedef char check_m00_torturegangster_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_WalkToWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveCanResult;
    s32 moveTargetResult;
} M00_Torturegangster_PickUpGasCanState_run_Frame;
typedef char check_m00_torturegangster_pickupgascanstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Torturegangster_PickUpGasCanState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Talk_Listen_Talk_01;
extern anim Alllevels_Human_savedAnim_Talk_Listen_Talk_02;

const FUNCTIONCONTROLLER M00_Torturegangster_OnKnockedUnconscious_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_TortureLawyerState_enter_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_TortureLawyerState_destroy_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_TortureLawyerState_run_fc;
const STATECONTROLLER M00_Torturegangster_TortureLawyerState;
const FUNCTIONCONTROLLER M00_Torturegangster_PsychoAndLawyerDialogueState_enter_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_PsychoAndLawyerDialogueState_run_fc;
const STATECONTROLLER M00_Torturegangster_PsychoAndLawyerDialogueState;
const FUNCTIONCONTROLLER M00_Torturegangster_root_enter_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_WalkToWaypointState_run_fc;
const STATECONTROLLER M00_Torturegangster_WalkToWaypointState;
const FUNCTIONCONTROLLER M00_Torturegangster_HandleDeath_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_PlayTalkingAnimation_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_SpeakTrespassWarning_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_root_run_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_PickUpGasCanState_enter_fc;
const FUNCTIONCONTROLLER M00_Torturegangster_PickUpGasCanState_run_fc;
const STATECONTROLLER M00_Torturegangster_PickUpGasCanState;
const STATECONTROLLER M00_Torturegangster_root;
f32 M00_Torturegangster_OnKnockedUnconscious(ScriptState *pSS);
f32 M00_Torturegangster_TortureLawyerState_enter(ScriptState *pSS);
f32 M00_Torturegangster_TortureLawyerState_destroy(ScriptState *pSS);
f32 M00_Torturegangster_TortureLawyerState_run(ScriptState *pSS);
f32 M00_Torturegangster_PsychoAndLawyerDialogueState_enter(ScriptState *pSS);
f32 M00_Torturegangster_PsychoAndLawyerDialogueState_run(ScriptState *pSS);
f32 M00_Torturegangster_root_enter(ScriptState *pSS);
f32 M00_Torturegangster_WalkToWaypointState_enter(ScriptState *pSS);
f32 M00_Torturegangster_WalkToWaypointState_run(ScriptState *pSS);
void M00_Torturegangster_Imports(ScriptState *pSS);
void M00_Torturegangster_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Torturegangster_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Torturegangster_HandleDeath(ScriptState *pSS);
f32 M00_Torturegangster_OnFleeStarted(ScriptState *pSS);
f32 M00_Torturegangster_ReactToSuspiciousPerception(ScriptState *pSS);
f32 M00_Torturegangster_ReactToThreateningPerception(ScriptState *pSS);
f32 M00_Torturegangster_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M00_Torturegangster_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Torturegangster_PlayTalkingAnimation(ScriptState *pSS);
f32 M00_Torturegangster_SpeakTrespassWarning(ScriptState *pSS);
f32 M00_Torturegangster_root_run(ScriptState *pSS);
f32 M00_Torturegangster_PickUpGasCanState_enter(ScriptState *pSS);
f32 M00_Torturegangster_PickUpGasCanState_run(ScriptState *pSS);
void M00_Torturegangster_StaticImports(ScriptState *pSS);
void M00_Torturegangster_Initialize(void);
void M00_Torturegangster_UnpackResources(ScriptState *pSS);
void M00_Torturegangster_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_Torturegangster_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &M00_Torturegangster_ReactToSuspiciousPerception_fc,
    &M00_Torturegangster_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M00_Torturegangster_AdjustFinalPerceptionLevel_fc,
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
    &M00_Torturegangster_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &M00_Torturegangster_HandleDeath_fc,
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
    &M00_Torturegangster_PlayTalkingAnimation_fc,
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
    &M00_Torturegangster_OnFleeStarted_fc,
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
    &M00_Torturegangster_SpeakTrespassWarning_fc,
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
static const STATECONTROLLER *const M00_Torturegangster_virtual_states[] = {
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
    &M00_Torturegangster_PsychoAndLawyerDialogueState,
    &M00_Torturegangster_WalkToWaypointState,
};
const FUNCTIONCONTROLLER M00_Torturegangster_OnKnockedUnconscious_fc = { M00_Torturegangster_OnKnockedUnconscious, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_TortureLawyerState_enter_fc = { M00_Torturegangster_TortureLawyerState_enter, sizeof(M00_Torturegangster_TortureLawyerState_enter_Frame), SC_LOCALS_SIZE(M00_Torturegangster_TortureLawyerState_enter_Frame, lawyerActor), 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_TortureLawyerState_destroy_fc = { M00_Torturegangster_TortureLawyerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_TortureLawyerState_run_fc = { M00_Torturegangster_TortureLawyerState_run, sizeof(M00_Torturegangster_TortureLawyerState_run_Frame), SC_LOCALS_SIZE(M00_Torturegangster_TortureLawyerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_PsychoAndLawyerDialogueState_enter_fc = { M00_Torturegangster_PsychoAndLawyerDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_PsychoAndLawyerDialogueState_run_fc = { M00_Torturegangster_PsychoAndLawyerDialogueState_run, sizeof(M00_Torturegangster_PsychoAndLawyerDialogueState_run_Frame), SC_LOCALS_SIZE(M00_Torturegangster_PsychoAndLawyerDialogueState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_root_enter_fc = { M00_Torturegangster_root_enter, sizeof(M00_Torturegangster_root_enter_Frame), SC_LOCALS_SIZE(M00_Torturegangster_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_WalkToWaypointState_enter_fc = { M00_Torturegangster_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_WalkToWaypointState_run_fc = { M00_Torturegangster_WalkToWaypointState_run, sizeof(M00_Torturegangster_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M00_Torturegangster_WalkToWaypointState_run_Frame, walkToWaypointAndUseObjectResult), 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_HandleDeath_fc = { M00_Torturegangster_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_OnFleeStarted_fc = { M00_Torturegangster_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_ReactToSuspiciousPerception_fc = { M00_Torturegangster_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_ReactToThreateningPerception_fc = { M00_Torturegangster_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_AdjustFinalPerceptionLevel_fc = { M00_Torturegangster_AdjustFinalPerceptionLevel, sizeof(M00_Torturegangster_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_PlayTalkingAnimation_fc = { M00_Torturegangster_PlayTalkingAnimation, sizeof(M00_Torturegangster_PlayTalkingAnimation_Frame), SC_LOCALS_SIZE(M00_Torturegangster_PlayTalkingAnimation_Frame, random), 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_SpeakTrespassWarning_fc = { M00_Torturegangster_SpeakTrespassWarning, sizeof(M00_Torturegangster_SpeakTrespassWarning_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_root_run_fc = { M00_Torturegangster_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_PickUpGasCanState_enter_fc = { M00_Torturegangster_PickUpGasCanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Torturegangster_PickUpGasCanState_run_fc = { M00_Torturegangster_PickUpGasCanState_run, sizeof(M00_Torturegangster_PickUpGasCanState_run_Frame), SC_LOCALS_SIZE(M00_Torturegangster_PickUpGasCanState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M00_Torturegangster_root = { &M00_Torturegangster_root_run_fc, &M00_Torturegangster_root_enter_fc, 0, 0, M00_Torturegangster_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M00_Torturegangster_TortureLawyerState = { &M00_Torturegangster_TortureLawyerState_run_fc, &M00_Torturegangster_TortureLawyerState_enter_fc, &M00_Torturegangster_TortureLawyerState_destroy_fc, 0, M00_Torturegangster_functions, 2, 6, &M00_Torturegangster_root, 0 };
const STATECONTROLLER M00_Torturegangster_PsychoAndLawyerDialogueState = { &M00_Torturegangster_PsychoAndLawyerDialogueState_run_fc, &M00_Torturegangster_PsychoAndLawyerDialogueState_enter_fc, 0, 0, M00_Torturegangster_functions, 2, 6, &M00_Torturegangster_root, 0 };
const STATECONTROLLER M00_Torturegangster_WalkToWaypointState = { &M00_Torturegangster_WalkToWaypointState_run_fc, &M00_Torturegangster_WalkToWaypointState_enter_fc, 0, 0, M00_Torturegangster_functions, 2, 6, &M00_Torturegangster_root, 0 };
const STATECONTROLLER M00_Torturegangster_PickUpGasCanState = { &M00_Torturegangster_PickUpGasCanState_run_fc, &M00_Torturegangster_PickUpGasCanState_enter_fc, 0, 0, M00_Torturegangster_functions, 2, 6, &M00_Torturegangster_root, 0 };
static const SCRIPTIMPORT M00_Torturegangster_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_Torturegangster_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_Torturegangster = {
    "M00_Torturegangster",
    sizeof(M00_Torturegangster_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M00_Torturegangster_root,
    &__ob_script_Alllevels_Guard,
    M00_Torturegangster_virtual_states,
    M00_Torturegangster_ProcessMessage,
    M00_Torturegangster_Initialize,
    M00_Torturegangster_statics,
    M00_Torturegangster_Imports,
    M00_Torturegangster_StaticImports,
    M00_Torturegangster_UnpackResources,
    M00_Torturegangster_UnpackStaticResources,
    M00_Torturegangster_properties
};

f32 M00_Torturegangster_OnKnockedUnconscious(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m00_psychobobunconscious, NULL, pSS->m_rThis);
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
    M00_SetSpeechContext_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M00_Torturegangster_TortureLawyerState_enter_Children;

f32 M00_Torturegangster_TortureLawyerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Torturegangster_TortureLawyerState_enter_Frame *frame;
    const volatile M00_Torturegangster_TortureLawyerState_enter_Frame *vframe;
    LocalVarEntry *child;
    M00_Torturegangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Torturegangster_TortureLawyerState_enter_Frame *)pFrame;
    vframe = (const volatile M00_Torturegangster_TortureLawyerState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Torturegangster_TortureLawyerState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Torturegangster_TortureLawyerState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Torturegangster_TortureLawyerState;
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 3;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        frame->lawyerActor = pScriptVariables->lawyerActor;
        if (ScriptImports.Zactor__Isdead(vframe->lawyerActor) != 0 || ScriptImports.Item__Isitemactive(pScriptVariables->gasCanItem) == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Torturegangster_WalkToWaypointState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_TortureLawyerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Torturegangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_SetSpeechContext_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_SetSpeechContext_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->gasEmitter, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    ScriptStateTransitionFrame stateChange;
} M00_Torturegangster_TortureLawyerState_run_Children;

f32 M00_Torturegangster_TortureLawyerState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 pickupResult;
        u8 pad15;
        volatile s16 pourStartFrame;
        volatile s16 pourEndFrame;
        u8 pad1a[2];
        volatile s32 lighterFrame;
        s32 initialMoveResult;
        s32 canMoveResult;
        volatile s32 returnMoveResult;
    } TortureState1Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        struct { u8 runFollowUp : 1; } moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        uptr item;
    } PickupArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    } PlaySegmentArguments;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    } SetAnimArguments;
    enum { CallFrameSize = sizeof(M00_Torturegangster_TortureLawyerState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M00_Torturegangster_Variables *vars = pSS->m_pScriptVariables;
    TortureState1Frame *frame = (TortureState1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->pourTarget;
        move->callback = NULL;
        move->moveFlags.runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->initialMoveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        if (ScriptImports.Item__Getowner(vars->gasCanItem) != pSS->m_rThis) {
            volatile MoveArguments *move;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->gasCanItem;
            move->callback = NULL;
            move->moveFlags.runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 3: {
            PickupArguments *pick = (PickupArguments *)pFrame->m_pNextVariables;
            frame->canMoveResult = ((const MoveArguments *)pick)->moveResult;
            pick->item = vars->gasCanItem;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        }
        case 4: {
            volatile MoveArguments *move;
            frame->pickupResult.b0 = ((const PickupArguments *)pFrame->m_pNextVariables)->result.b0;
            ScriptImports.Zhm3Actor__Setisholdingshootableiteml(pSS->m_rThis, 1);
            move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->pourTarget;
            move->callback = NULL;
            move->moveFlags.runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        case 5:
            frame->returnMoveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        }
        {
            volatile PlaySegmentArguments *seg;
            frame->pourStartFrame = 31;
            frame->pourEndFrame = 168;
            seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
            seg->clip = vars->pourClip;
            seg->mode = ANIMCON_StopMatching;
            seg->startFrame = 1.0f;
            seg->endFrame = frame->pourStartFrame;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 6: {
        REF emitter = vars->gasEmitter;
        SF.SendCommand(
            ScriptImports.Silevelcontrol__Getlevelcontrol(),
            MSG_m00_sendacticaterecursive,
            &emitter,
            pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    }
    case 7:
        SF.SendCommand(vars->gasEmitter, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        SF.SendScriptCommand(vars->lawyerActor, MSG_evm00_gasolinepouredonlawyer, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9: {
        volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        seg->clip = vars->pourClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = frame->pourStartFrame + 1;
        seg->endFrame = frame->pourEndFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        SF.SendCommand(vars->gasEmitter, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11: {
        volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        seg->clip = vars->pourClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = frame->pourEndFrame + 1;
        seg->endFrame = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 12: {
        volatile PlaySegmentArguments *seg;
        ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Setisholdingshootableiteml(pSS->m_rThis, 0);
        frame->lighterFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->pickUpLeft75, eMeta_PICKUP);
        if (frame->lighterFrame == -1) {
            frame->lighterFrame = 21;
        }
        seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        seg->clip = vars->pickUpLeft75;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = 0.0f;
        seg->endFrame = (f32)frame->lighterFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 13:
        SF.SendScriptCommand(vars->lawyerActor, MSG_evm00_burnlawyer, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 14)) {
            return 0.0f;
        }
    case 14:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_evm00_burnlawyer, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 15)) {
            return 0.0f;
        }
    case 15: {
        volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        seg->clip = vars->pickUpLeft75;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = (f32)frame->lighterFrame;
        seg->endFrame = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 16: {
        volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
        vars->idleState = &M00_Torturegangster_WalkToWaypointState;
        animArgs->clip = (anim)(*(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed);
        animArgs->mode = 5;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 17:
        pFrame->m_lFunctionIndex = 18;
        return 15.0f;
    case 18:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Torturegangster_WalkToWaypointState;
        __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 19:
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

f32 M00_Torturegangster_PsychoAndLawyerDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Torturegangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Torturegangster_TortureLawyerState;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_PsychoAndLawyerDialogueState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 dialogueOption : 1;
        const char *prefix;
        const char *speakerPostfix;
        const char *partnerPostfix;
        REF partner;
        u8 dialogueState;
    } DialogueArguments;
    enum { DialogueResult = 1 };
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } IdleArguments;
    typedef char check_idle_arguments[(sizeof(void *) != 4 ||
                                          SC_MEMBER_OFFSET(IdleArguments, clip) == 0x18)
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_Torturegangster_Variables *variables = pSS->m_pScriptVariables;
    M00_Torturegangster_PsychoAndLawyerDialogueState_run_Frame *run = (M00_Torturegangster_PsychoAndLawyerDialogueState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(DialogueArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(DialogueArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2: {
        volatile IdleArguments *idle = (volatile IdleArguments *)pFrame->m_pNextVariables;
        idle->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        idle->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3: {
        DialogueArguments *arguments = (DialogueArguments *)pFrame->m_pNextVariables;
        arguments->prefix = "/M00/Dialogue/PsychoAndLawyer/M00_PAL_";
        REF partner = SF.FindScriptStateByRef(variables->lawyerActor, "alllevels.human");
        DialogueArguments *next = (DialogueArguments *)pFrame->m_pNextVariables;
        arguments->partner = partner;
        next->speakerPostfix = "Psycho";
        next->partnerPostfix = "Lawyer";
        next->dialogueOption = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 4:
        run->result = (run->result & ~DialogueResult) |
            (((const volatile DialogueArguments *)pFrame->m_pNextVariables)->result & DialogueResult);
    case 5:
    case 6:
    case 8:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 1.0f;
    case 9:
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
    Alllevels_Guard_root_enter_Frame Alllevels_Guard_root_enter;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M00_Torturegangster_root_enter_Children;

f32 M00_Torturegangster_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M00_Torturegangster_root_enter_Frame *frame;
    LocalVarEntry *child;
    s16 anim;
    M00_Torturegangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Torturegangster_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Torturegangster_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Torturegangster_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        *(s16 *)&pScriptVariables->bobPourPetrolAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Bob_PourPetrol");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Put_Gasoline_On_Lawyer");
        *(const STATECONTROLLER **)&pScriptVariables->idleState = &M00_Torturegangster_PickUpGasCanState;
        *(s16 *)&pScriptVariables->pourClip = anim;
        ScriptImports.Zhm3Actor__Setisholdingshootableiteml(pSS->m_rThis, 1);
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        *(s32 *)&next->item = (s32) * (s32 *)&pScriptVariables->gasCanItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Torturegangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Torturegangster_WalkToWaypointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M00_Torturegangster_WalkToWaypointState_run_Children;

f32 M00_Torturegangster_WalkToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Torturegangster_WalkToWaypointState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M00_Torturegangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Torturegangster_WalkToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Torturegangster_WalkToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Torturegangster_WalkToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        args->waypoint = (uptr)pScriptVariables->followUpState;
        args->followUp = NULL;
        args->faceWaypoint = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M00_Torturegangster_WalkToWaypointState;
        frame->walkToWaypointAndUseObjectResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next)->result;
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

void M00_Torturegangster_Imports(ScriptState *pSS) {
    M00_Torturegangster_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->lawyerActor, sizeof(pScriptVariables->lawyerActor));
    SF.Input(&pScriptVariables->pourTarget, sizeof(pScriptVariables->pourTarget));
    SF.Input(&pScriptVariables->followUpState, sizeof(pScriptVariables->followUpState));
    SF.Input(&pScriptVariables->gasCanItem, sizeof(pScriptVariables->gasCanItem));
    SF.Input(&pScriptVariables->gasEmitter, sizeof(pScriptVariables->gasEmitter));
}

void M00_Torturegangster_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Torturegangster_PsychoAndLawyerDialogueState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_Torturegangster_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if (payload->source != ((s32)((M00_Torturegangster_Variables *)pSS->m_pScriptVariables)->lawyerActor)) {
        if ((u32)(payload->type - 0xC) >= 2U) {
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

f32 M00_Torturegangster_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Torturegangster_Variables *pScriptVariables;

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
        SF.SendScriptCommand(pScriptVariables->lawyerActor, MSG_psychobobdies, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_OnFleeStarted(ScriptState *pSS) {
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
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Zhm3Actor__Setisholdingshootableiteml(pSS->m_rThis, 0);
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_ReactToSuspiciousPerception(ScriptState *pSS) {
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
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Zhm3Actor__Setisholdingshootableiteml(pSS->m_rThis, 0);
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToSuspiciousPerception_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToSuspiciousPerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_ReactToThreateningPerception(ScriptState *pSS) {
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
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Zhm3Actor__Setisholdingshootableiteml(pSS->m_rThis, 0);
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Torturegangster_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M00_Torturegangster_AdjustFinalPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Torturegangster_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M00_Torturegangster_AdjustFinalPerceptionLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.type == ePerceptionType_HitmanTrespasing) {
            frame->result = 4;
            break;
        }
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

void M00_Torturegangster_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M00_Torturegangster_on_perception(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M00_Torturegangster_on_checkinsideenter(pSS, msg, pData);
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

f32 M00_Torturegangster_PlayTalkingAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 random;
        anim clip;
    } TalkFrame;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        anim clip;
    } UpperBodyArguments;
    typedef char check_talk_frame_layout[(sizeof(void *) != 4 ||
                                             (sizeof(TalkFrame) == 0x1C && sizeof(UpperBodyArguments) == 0x18))
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TalkFrame *frame = (TalkFrame *)pFrame;
    volatile TalkFrame *vframe = (volatile TalkFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(UpperBodyArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(UpperBodyArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->random = ScriptImports.Engine__Random();
        vframe->clip = vframe->random < 0.5f ? Alllevels_Human_savedAnim_Talk_Listen_Talk_01 : Alllevels_Human_savedAnim_Talk_Listen_Talk_02;
        volatile UpperBodyArguments *arguments = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
        arguments->clip = frame->clip;
        arguments->mirror = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_SpeakTrespassWarning(ScriptState *pSS) {

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const volatile M00_Torturegangster_SpeakTrespassWarning_Frame *vframe = (const volatile M00_Torturegangster_SpeakTrespassWarning_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (vframe->warning) {
        case 0:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M00/Oneliners/PsychoBobAlarms/M00_PBA_01Psycho");
            break;
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M00/Oneliners/PsychoBobAlarms/M00_PBA_02Psycho");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M00/Oneliners/PsychoBobAlarms/M00_PBA_03Psycho");
            break;
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Torturegangster_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M00_Torturegangster_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M00_Torturegangster_root_enter_fc);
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

f32 M00_Torturegangster_PickUpGasCanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Torturegangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Torturegangster_PickUpGasCanState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
} M00_Torturegangster_PickUpGasCanState_run_Children;

f32 M00_Torturegangster_PickUpGasCanState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 pickupResult;
        u8 pad15[3];
        s32 moveCanResult;
        volatile s32 moveTargetResult;
    } TortureState4Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        struct { u8 runFollowUp : 1; } moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        uptr item;
    } PickupArguments;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    } SetAnimArguments;
    enum { CallFrameSize = sizeof(M00_Torturegangster_PickUpGasCanState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_Torturegangster_Variables *vars = pSS->m_pScriptVariables;
    TortureState4Frame *frame = (TortureState4Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(vars->gasCanItem) != pSS->m_rThis) {
            volatile MoveArguments *move;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->gasCanItem;
            move->callback = NULL;
            move->moveFlags.runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2: {
            PickupArguments *pick = (PickupArguments *)pFrame->m_pNextVariables;
            frame->moveCanResult = ((const MoveArguments *)pick)->moveResult;
            pick->item = vars->gasCanItem;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        }
        case 3:
            frame->pickupResult.b0 = ((const PickupArguments *)pFrame->m_pNextVariables)->result.b0;
            ScriptImports.Zhm3Actor__Setisholdingshootableiteml(pSS->m_rThis, 1);
        }
        {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->pourTarget;
            move->callback = NULL;
            move->moveFlags.runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
        frame->moveTargetResult = ((const MoveArguments *)animArgs)->moveResult;
        animArgs->clip = (anim)(*(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed);
        animArgs->mode = 5;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 2.0f;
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

void M00_Torturegangster_StaticImports(ScriptState *pSS) {
}

void M00_Torturegangster_Initialize(void) {
}

void M00_Torturegangster_UnpackResources(ScriptState *pSS) {
}

void M00_Torturegangster_UnpackStaticResources(ScriptState *pSS) {
}
