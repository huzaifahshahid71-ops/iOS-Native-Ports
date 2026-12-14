#include "openblood/decompiled.h"
#include "M11_M11_Baseguard.h"
#include "payloads.h"

#define M11_M11_RECEPTIONOFFICEGUARD_VARIABLES \
    M11_M11_BASEGUARD_VARIABLES \
    union { \
        s32 receptionFlags; \
        struct { \
            u8 flag2E4_0 : 1; \
            u8 : 1; \
            u8 diversionDialogStarted : 1; \
            u8 flag2E4_3 : 1; \
            u8 flag2E4_4 : 1; \
            u8 : 3; \
            u8 lobbyWarnings; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF actionMarker; \
    s32 expectedSuit; \
    REF importedRef2F0; \
    REF importedRef2F4; \
    REF importedRef2F8; \
    REF admittedSuit; \
    REF guardSpot;

typedef struct {
    M11_M11_RECEPTIONOFFICEGUARD_VARIABLES
} M11_M11_Receptionofficeguard_Variables;
typedef char check_m11_m11_receptionofficeguard_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Receptionofficeguard_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomRoll;
} M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_Frame;
typedef char check_m11_m11_receptionofficeguard_playboredlobbyguardline_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWarningResult;
    s32 secondWarningResult;
} M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Frame;
typedef char check_m11_m11_receptionofficeguard_playlobbywarninglines_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 flag14_4 : 1;
            u8 flag14_5 : 1;
            u8 flag14_6 : 1;
            u8 : 1;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 speechResult;
    s32 moveResult;
} M11_M11_Receptionofficeguard_WarnTrespasserState_run_Frame;
typedef char check_m11_m11_receptionofficeguard_warntrespasserstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Receptionofficeguard_WarnTrespasserState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveResult;
} M11_M11_Receptionofficeguard_ReturnToPostState_run_Frame;
typedef char check_m11_m11_receptionofficeguard_returntopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Receptionofficeguard_ReturnToPostState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Frame;
typedef char check_m11_m11_receptionofficeguard_donotenterwarningstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult0;
    s32 moveResult1;
    s32 moveResult2;
} M11_M11_Receptionofficeguard_DiversionDialogState_run_Frame;
typedef char check_m11_m11_receptionofficeguard_diversiondialogstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Receptionofficeguard_DiversionDialogState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguard_root_enter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguard_EnterIdle_fc;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguard;
extern const STATECONTROLLER M11_M11_Baseguard_root;
void M11_M11_Baseguard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_WarnTrespasserState_run_fc;
const STATECONTROLLER M11_M11_Receptionofficeguard_WarnTrespasserState;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_ReturnToPostState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_ReturnToPostState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_ReturnToPostState_run_fc;
const STATECONTROLLER M11_M11_Receptionofficeguard_ReturnToPostState;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_fc;
const STATECONTROLLER M11_M11_Receptionofficeguard_DoNotEnterWarningState;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_HandleDeath_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_PlayLobbyWarningLines_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_root_run_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_DiversionDialogState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_DiversionDialogState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_DiversionDialogState_run_fc;
const STATECONTROLLER M11_M11_Receptionofficeguard_DiversionDialogState;
const STATECONTROLLER M11_M11_Receptionofficeguard_root;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_IdleState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_IdleState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_IdleState_run_fc;
const STATECONTROLLER M11_M11_Receptionofficeguard_IdleState;
void M11_M11_Receptionofficeguard_WarnTrespasserState_on_m11_beyondborderleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Receptionofficeguard_WarnTrespasserState_on_m11_donotenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Receptionofficeguard_WarnTrespasserState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Receptionofficeguard_WarnTrespasserState_run(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_root_enter(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_ReturnToPostState_enter(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_ReturnToPostState_destroy(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_ReturnToPostState_run(ScriptState *pSS);
void M11_M11_Receptionofficeguard_Imports(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_DoNotEnterWarningState_run(ScriptState *pSS);
void M11_M11_Receptionofficeguard_on_m11_beyondborderenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Receptionofficeguard_on_m11_beyondborderleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Receptionofficeguard_on_m11_lobbyentry(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Receptionofficeguard_on_m11_talkwithreceptionist(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Receptionofficeguard_HandleDeath(ScriptState *pSS);
void M11_M11_Receptionofficeguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_PlayLobbyWarningLines(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_root_run(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_DiversionDialogState_enter(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_DiversionDialogState_destroy(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_DiversionDialogState_run(ScriptState *pSS);
void M11_M11_Receptionofficeguard_StaticImports(ScriptState *pSS);
void M11_M11_Receptionofficeguard_Initialize(void);
f32 M11_M11_Receptionofficeguard_PlaySeatedAnimation(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_IdleState_enter(ScriptState *pSS);
f32 M11_M11_Receptionofficeguard_IdleState_destroy(ScriptState *pSS);
void M11_M11_Receptionofficeguard_IdleState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Receptionofficeguard_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Receptionofficeguard_IdleState_run(ScriptState *pSS);
void M11_M11_Receptionofficeguard_UnpackResources(ScriptState *pSS);
void M11_M11_Receptionofficeguard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Receptionofficeguard_functions[] = {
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
    &M11_M11_Receptionofficeguard_HandleDeath_fc,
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
    &M11_M11_Receptionofficeguard_PlaySeatedAnimation_fc,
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
    &M11_M11_Receptionofficeguard_PlayLobbyWarningLines_fc,
};
static const STATECONTROLLER *const M11_M11_Receptionofficeguard_virtual_states[] = {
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
    &M11_M11_Receptionofficeguard_IdleState,
    &M11_M11_Receptionofficeguard_DoNotEnterWarningState,
};
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_WarnTrespasserState_run_fc = { M11_M11_Receptionofficeguard_WarnTrespasserState_run, sizeof(M11_M11_Receptionofficeguard_WarnTrespasserState_run_Frame), SC_LOCALS_SIZE(M11_M11_Receptionofficeguard_WarnTrespasserState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_root_enter_fc = { M11_M11_Receptionofficeguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_ReturnToPostState_enter_fc = { M11_M11_Receptionofficeguard_ReturnToPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_ReturnToPostState_destroy_fc = { M11_M11_Receptionofficeguard_ReturnToPostState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_ReturnToPostState_run_fc = { M11_M11_Receptionofficeguard_ReturnToPostState_run, sizeof(M11_M11_Receptionofficeguard_ReturnToPostState_run_Frame), SC_LOCALS_SIZE(M11_M11_Receptionofficeguard_ReturnToPostState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_fc = { M11_M11_Receptionofficeguard_DoNotEnterWarningState_run, sizeof(M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Frame), SC_LOCALS_SIZE(M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_HandleDeath_fc = { M11_M11_Receptionofficeguard_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_fc = { M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine, sizeof(M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_Frame), SC_LOCALS_SIZE(M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_Frame, randomRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_PlayLobbyWarningLines_fc = { M11_M11_Receptionofficeguard_PlayLobbyWarningLines, sizeof(M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Frame), SC_LOCALS_SIZE(M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Frame, firstWarningResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_root_run_fc = { M11_M11_Receptionofficeguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_DiversionDialogState_enter_fc = { M11_M11_Receptionofficeguard_DiversionDialogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_DiversionDialogState_destroy_fc = { M11_M11_Receptionofficeguard_DiversionDialogState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_DiversionDialogState_run_fc = { M11_M11_Receptionofficeguard_DiversionDialogState_run, sizeof(M11_M11_Receptionofficeguard_DiversionDialogState_run_Frame), SC_LOCALS_SIZE(M11_M11_Receptionofficeguard_DiversionDialogState_run_Frame, moveResult0), 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_PlaySeatedAnimation_fc = { M11_M11_Receptionofficeguard_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_IdleState_enter_fc = { M11_M11_Receptionofficeguard_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_IdleState_destroy_fc = { M11_M11_Receptionofficeguard_IdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Receptionofficeguard_IdleState_run_fc = { M11_M11_Receptionofficeguard_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Receptionofficeguard_root = { &M11_M11_Receptionofficeguard_root_run_fc, &M11_M11_Receptionofficeguard_root_enter_fc, 0, 0, M11_M11_Receptionofficeguard_functions, 1, 7, &M11_M11_Baseguard_root, 0 };
const STATECONTROLLER M11_M11_Receptionofficeguard_WarnTrespasserState = { &M11_M11_Receptionofficeguard_WarnTrespasserState_run_fc, 0, 0, M11_M11_Receptionofficeguard_WarnTrespasserState_messages, M11_M11_Receptionofficeguard_functions, 2, 7, &M11_M11_Receptionofficeguard_root, 0 };
const STATECONTROLLER M11_M11_Receptionofficeguard_ReturnToPostState = { &M11_M11_Receptionofficeguard_ReturnToPostState_run_fc, &M11_M11_Receptionofficeguard_ReturnToPostState_enter_fc, &M11_M11_Receptionofficeguard_ReturnToPostState_destroy_fc, 0, M11_M11_Receptionofficeguard_functions, 2, 7, &M11_M11_Receptionofficeguard_root, 0 };
const STATECONTROLLER M11_M11_Receptionofficeguard_DoNotEnterWarningState = { &M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_fc, 0, 0, 0, M11_M11_Receptionofficeguard_functions, 2, 7, &M11_M11_Receptionofficeguard_root, 0 };
const STATECONTROLLER M11_M11_Receptionofficeguard_DiversionDialogState = { &M11_M11_Receptionofficeguard_DiversionDialogState_run_fc, &M11_M11_Receptionofficeguard_DiversionDialogState_enter_fc, &M11_M11_Receptionofficeguard_DiversionDialogState_destroy_fc, 0, M11_M11_Receptionofficeguard_functions, 2, 7, &M11_M11_Receptionofficeguard_root, 0 };
const STATECONTROLLER M11_M11_Receptionofficeguard_IdleState = { &M11_M11_Receptionofficeguard_IdleState_run_fc, &M11_M11_Receptionofficeguard_IdleState_enter_fc, &M11_M11_Receptionofficeguard_IdleState_destroy_fc, M11_M11_Receptionofficeguard_IdleState_messages, M11_M11_Receptionofficeguard_functions, 2, 7, &M11_M11_Receptionofficeguard_root, 0 };
static const SCRIPTIMPORT M11_M11_Receptionofficeguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Receptionofficeguard_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Receptionofficeguard = {
    "M11_M11_Receptionofficeguard",
    sizeof(M11_M11_Receptionofficeguard_Variables),
    sizeof(M11_M11_Baseguard_StateVariables),
    &M11_M11_Receptionofficeguard_root,
    &__ob_script_M11_M11_Baseguard,
    M11_M11_Receptionofficeguard_virtual_states,
    M11_M11_Receptionofficeguard_ProcessMessage,
    M11_M11_Receptionofficeguard_Initialize,
    M11_M11_Receptionofficeguard_statics,
    M11_M11_Receptionofficeguard_Imports,
    M11_M11_Receptionofficeguard_StaticImports,
    M11_M11_Receptionofficeguard_UnpackResources,
    M11_M11_Receptionofficeguard_UnpackStaticResources,
    M11_M11_Receptionofficeguard_properties
};

void M11_M11_Receptionofficeguard_WarnTrespasserState_on_m11_beyondborderleave(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parentCreator;
    void (*parentProcessMessage)(ScriptState *, u16, void *);

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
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
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Receptionofficeguard_ReturnToPostState;
    __ob_rt_call_state(pSS, stateFrame, 0x1A, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Receptionofficeguard_WarnTrespasserState_on_m11_donotenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Receptionofficeguard_DoNotEnterWarningState;
    __ob_rt_call_state(pSS, stateFrame, 0x1B, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Receptionofficeguard_WarnTrespasserState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m11_beyondborderleave:
        M11_M11_Receptionofficeguard_WarnTrespasserState_on_m11_beyondborderleave(pSS, MSG_m11_beyondborderleave, pData);
        return;
    case MSG_m11_donotenter:
        M11_M11_Receptionofficeguard_WarnTrespasserState_on_m11_donotenter(pSS, MSG_m11_donotenter, pData);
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Receptionofficeguard_WarnTrespasserState_run_Children;

f32 M11_M11_Receptionofficeguard_WarnTrespasserState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ReceptionGuardVars {
        u8 pad_000[0x17C];
        ScriptFlagWord actorFlags;
        u8 pad_180[0x180];
        REF guardSpot;
    };
    struct ReceptionWarnFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        s32 speechResult;
        s32 moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct DrawWeaponArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    struct StandAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    struct TargetRefArgs {
        LocalVarEntry header;
        REF target;
    };
    typedef char check_reception_s1_layout[(sizeof(void *) != 4 || (sizeof(struct ReceptionGuardVars) == 0x304 && sizeof(struct ReceptionWarnFrame) == 0x20 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct StandAnimArgs) == 0x1C && sizeof(struct PlaySpeechArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Receptionofficeguard_Variables *vars = pSS->m_pScriptVariables;
    struct ReceptionWarnFrame *frame = (struct ReceptionWarnFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Receptionofficeguard_WarnTrespasserState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Receptionofficeguard_WarnTrespasserState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToSpotArgs *moveArgs;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
            pSS->m_rThis, "/M11/Oneliners/LobbyGuardHM/M11_LGHM_03ST");
        moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->guardSpot;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        frame->moveResult = ((const struct MoveToSpotArgs *)faceArgs)->result;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        frame->flags.b4 = faceArgs->result.b0;
        if (!(vars->actorFlags & 0x10000000U)) {
            ((volatile struct DrawWeaponArgs *)faceArgs)->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    }
    case 4: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b5 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 2.0f;
    case 7: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 8: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b6 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 2.0f;
    case 10: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 11: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b0 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 12:
        pFrame->m_lFunctionIndex = 13;
        return 2.0f;
    case 13:
        ((volatile struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath = "/M11/Oneliners/LobbyGuardHM/M11_LGHM_04ST";
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 14: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        frame->speechResult = ((const struct PlaySpeechArgs *)faceArgs)->result;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 15: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b1 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 16:
        pFrame->m_lFunctionIndex = 17;
        return 2.0f;
    case 17: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 18: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b2 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 19:
        pFrame->m_lFunctionIndex = 20;
        return 2.0f;
    case 20: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 21: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b3 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 22:
        pFrame->m_lFunctionIndex = 23;
        return 2.0f;
    case 23:
        ((volatile struct TargetRefArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 24, &Alllevels_Human_MakeActorVisible_fc);
        return SC_CONTINUE;
    case 24:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Receptionofficeguard_IdleState;
        __ob_rt_call_state(pSS, pFrame, 25, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 25:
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

f32 M11_M11_Receptionofficeguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M11_M11_Receptionofficeguard_ReturnToPostState;
        pScriptVariables->flag2E4_4 = 1;
        SF.SendCommand(pScriptVariables->actionMarker, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            pScriptVariables->flag2E4_3 = 0;
            pScriptVariables->diversionDialogStarted = 0;
            pScriptVariables->flag2E4_0 = 1;
            pScriptVariables->lobbyWarnings = 0;
            break;
        }
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Receptionofficeguard_ReturnToPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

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

f32 M11_M11_Receptionofficeguard_ReturnToPostState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Receptionofficeguard_ReturnToPostState_run_Children;

f32 M11_M11_Receptionofficeguard_ReturnToPostState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ReceptionGuardVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, receptionFlags)];
        ScriptFlagWord officeFlags;
        u8 pad_2E8[SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, guardSpot) - SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, actionMarker)];
        REF guardSpot;
    };
    struct ReturnPostFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        s32 moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct HolsterArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        s32 slot;
        SC_POINTER_TYPED_WORD(const void *)item;
    };
    typedef char check_reception_s2_layout[(sizeof(void *) != 4 || (sizeof(struct ReceptionGuardVars) == 0x304 && sizeof(struct ReturnPostFrame) == 0x1C && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct HolsterArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ReceptionGuardVars *vars = (struct ReceptionGuardVars *)pSS->m_pScriptVariables;
    struct ReturnPostFrame *frame = (struct ReturnPostFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Receptionofficeguard_ReturnToPostState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Receptionofficeguard_ReturnToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->guardSpot;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        if (vars->officeFlags.bits.b0) {
            vars->officeFlags.bits.b0 = 0;
            if (vars->officeFlags.bits.b4) {
                volatile struct HolsterArgs *holsterArgs = (volatile struct HolsterArgs *)pFrame->m_pNextVariables;
                holsterArgs->item = 0;
                holsterArgs->slot = 0;
                holsterArgs->flags.b0 = 1;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
                return SC_CONTINUE;
            } else {
                volatile struct HolsterArgs *holsterArgs = (volatile struct HolsterArgs *)pFrame->m_pNextVariables;
                holsterArgs->item = 0;
                holsterArgs->slot = 0;
                holsterArgs->flags.b0 = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_SitDown_fc);
                return SC_CONTINUE;
            }
        }
        goto to_state5;
    case 3:
        frame->flags.b0 = ((const struct HolsterArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->officeFlags.bits.b4 = 0;
        goto to_state5;
    case 4:
        frame->flags.b1 = ((const struct HolsterArgs *)pFrame->m_pNextVariables)->result.b0;
to_state5:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Receptionofficeguard_IdleState;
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

void M11_M11_Receptionofficeguard_Imports(ScriptState *pSS) {
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M11_M11_Baseguard_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2F0, sizeof(pScriptVariables->importedRef2F0));
    SF.Input(&pScriptVariables->importedRef2F4, sizeof(pScriptVariables->importedRef2F4));
    SF.Input(&pScriptVariables->importedRef2F8, sizeof(pScriptVariables->importedRef2F8));
    SF.Input(&pScriptVariables->guardSpot, sizeof(pScriptVariables->guardSpot));
    SF.Input(&pScriptVariables->expectedSuit, sizeof(pScriptVariables->expectedSuit));
    SF.Input(&pScriptVariables->admittedSuit, sizeof(pScriptVariables->admittedSuit));
    SF.Input(&pScriptVariables->actionMarker, sizeof(pScriptVariables->actionMarker));
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Children;

f32 M11_M11_Receptionofficeguard_DoNotEnterWarningState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Frame *frame;
    volatile M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Frame *)pFrame;
    vframe = (volatile M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Receptionofficeguard_DoNotEnterWarningState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/LobbyGuardHM/M11_LGHM_04ST");
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = (vframe->callResult & 0xFE) | (*(u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 2.0f;
    case 4:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        frame->callResult = (vframe->callResult & 0xFD) | ((*(u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) * 2);
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = resume2;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 2.0f;
    case 7:
        if (pScriptVariables->receptionFlags & 8) {
            ((volatile Alllevels_Human_MakeActorVisible_Frame *)pFrame->m_pNextVariables)->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_MakeActorVisible_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Receptionofficeguard_ReturnToPostState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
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

void M11_M11_Receptionofficeguard_on_m11_beyondborderenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef union {
        u32 flags;
        struct {
            u32 : 2;
            u32 admitted : 1;
            u32 hitmanInside : 1;
        } bits;
    } LobbyControl;
    typedef struct {
        u8 beforeInterest[SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, perception.level)];
        eInterestlevel interest;
        u8 beforeControl[SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, receptionFlags) - SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, perception.dress)];
        LobbyControl control;
        u8 beforeAdmittedSuit[SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, admittedSuit) - SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, actionMarker)];
        REF admittedSuit;
    } LobbyGuardVariables;
    typedef char check_lobby_layout[(sizeof(void *) != 4 || sizeof(LobbyGuardVariables) == 0x300) ? 1 : -1];
    LobbyGuardVariables *guard = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    if (guard->interest == eInterestlevel_Neutral && !(guard->control.flags & 8)) {
        if (!(guard->control.flags & 4) && ScriptImports.Silevelcontrol__Getcurrenthitmansuit() != guard->admittedSuit) {
            ((ScriptStateChangeArguments *)pFrame)->target = &M11_M11_Receptionofficeguard_WarnTrespasserState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        }
    }
    guard->control.bits.hitmanInside = 1;
    SF.Free(pFrame);
}

void M11_M11_Receptionofficeguard_on_m11_beyondborderleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->flag2E4_3 = 0;
}

void M11_M11_Receptionofficeguard_on_m11_lobbyentry(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() != pScriptVariables->expectedSuit)) {
        SF.SendCommand(pScriptVariables->actionMarker, MSG_actionhide, NULL, pSS->m_rThis);
    }
    if (pScriptVariables->actorFlags & 0x100000) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Receptionofficeguard_IdleState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Receptionofficeguard_on_m11_talkwithreceptionist(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Receptionofficeguard_DiversionDialogState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M11_M11_Receptionofficeguard_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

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
        SF.SendCommand(pScriptVariables->actionMarker, MSG_actionhide, NULL, pSS->m_rThis);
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

void M11_M11_Receptionofficeguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m11_lobbyentry:
        M11_M11_Receptionofficeguard_on_m11_lobbyentry(pSS, msg, pData);
        return;
    case MSG_m11_talkwithreceptionist:
        M11_M11_Receptionofficeguard_on_m11_talkwithreceptionist(pSS, msg, pData);
        return;
    case MSG_m11_beyondborderleave:
        M11_M11_Receptionofficeguard_on_m11_beyondborderleave(pSS, msg, pData);
        return;
    case MSG_m11_beyondborderenter:
        M11_M11_Receptionofficeguard_on_m11_beyondborderenter(pSS, msg, pData);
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

f32 M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine(ScriptState *pSS) {
    struct BoredSpeechFrame {
        LocalVarEntry header;
        volatile f32 randomRoll;
    };
    typedef char check_reception_bored_layout[(sizeof(void *) != 4 ||
                                                  sizeof(struct BoredSpeechFrame) == 0x18)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BoredSpeechFrame *frame = (struct BoredSpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            frame->randomRoll = ScriptImports.Engine__Random() * 3.0f;
            if (frame->randomRoll < 2.0f) {
                if (frame->randomRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M11/Oneliners/LobbyGuardBored/M11_LGB_01ST");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M11/Oneliners/LobbyGuardBored/M11_LGB_02ST");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M11/Oneliners/LobbyGuardBored/M11_LGB_03ST");
            }
        }
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
} M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Children;

f32 M11_M11_Receptionofficeguard_PlayLobbyWarningLines(ScriptState *pSS) {
    typedef struct {
        u8 inheritedGuard[SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, receptionFlags) + 1];
        s8 lobbyWarnings;
    } ReceptionGuardVariables;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } OnelinerArguments;
    enum { AmbientPlaybackMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Frame *frame = (M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Frame *)pFrame;
    const ReceptionGuardVariables *guard = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            volatile AmbientArguments *ambient = (volatile AmbientArguments *)pFrame->m_pNextVariables;
            ambient->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            ambient->mode = AmbientPlaybackMode;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        if (guard->lobbyWarnings == 1) {
            ((volatile OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M11/Oneliners/LobbyGuardHM/M11_LGHM_01ST";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        ((volatile OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M11/Oneliners/LobbyGuardHM/M11_LGHM_02ST";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        frame->firstWarningResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        frame->secondWarningResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Receptionofficeguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Receptionofficeguard_root_enter_fc);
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

f32 M11_M11_Receptionofficeguard_DiversionDialogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->diversionDialogStarted = 1;
        SF.SendCommand(pScriptVariables->actionMarker, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pScriptVariables->upperBodyLocked = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Receptionofficeguard_DiversionDialogState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lobbyWarnings = pScriptVariables->lobbyWarnings + 1;
        pScriptVariables->upperBodyLocked = 0;
        pScriptVariables->diversionDialogStarted = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    M11_M11_Receptionofficeguard_PlayLobbyWarningLines_Frame M11_M11_Receptionofficeguard_PlayLobbyWarningLines;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Receptionofficeguard_DiversionDialogState_run_Children;

f32 M11_M11_Receptionofficeguard_DiversionDialogState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ReceptionGuardVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, receptionFlags) + 1];
        s8 diversionMode;
        u8 pad_2E6[SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, importedRef2F0) - (SC_MEMBER_OFFSET(M11_M11_Receptionofficeguard_Variables, receptionFlags) + 2)];
        REF diversionPoint0;
        REF diversionPoint1;
        REF diversionPoint2;
    };
    struct DiversionFrame {
        LocalVarEntry header;
        s32 moveResult0;
        s32 moveResult1;
        s32 moveResult2;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    typedef char check_reception_s4_layout[(sizeof(void *) != 4 || (sizeof(struct ReceptionGuardVars) == 0x2FC && sizeof(struct DiversionFrame) == 0x20 && sizeof(struct MoveToSpotArgs) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct ReceptionGuardVars *vars = (const struct ReceptionGuardVars *)pSS->m_pScriptVariables;
    M11_M11_Receptionofficeguard_DiversionDialogState_run_Frame *frame = (M11_M11_Receptionofficeguard_DiversionDialogState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Receptionofficeguard_DiversionDialogState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Receptionofficeguard_DiversionDialogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->diversionMode == 0) {
            ScriptImports.Dialog__Startdialog(
                Alllevels_Perceptionconverter_savedHitman,
                pSS->m_rThis,
                "/M11/Dialogue/LobbyGuardDiversion/M11_LGD_",
                "HM",
                "ST");
        case 2:
        case 3:
        case 5:
            if (ScriptImports.Dialog__Isplaying()) {
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            case 4:
                pFrame->m_lFunctionIndex = 5;
                return 0.2f;
            }
        case 6: {
            volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)moveArgs;
                vargs->waypoint = vars->diversionPoint0;
                vargs->followUp = NULL;
                vargs->faceWaypoint = 1;
            }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        }
        } else {
            __ob_rt_call(pSS, pFrame, 11, &M11_M11_Receptionofficeguard_PlayLobbyWarningLines_fc);
            return SC_CONTINUE;
        }
    case 7: {
        volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        frame->moveResult0 = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)moveArgs)->result;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)moveArgs;
            vargs->waypoint = vars->diversionPoint1;
            vargs->followUp = NULL;
            vargs->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        frame->moveResult1 = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)moveArgs)->result;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)moveArgs;
            vargs->waypoint = vars->diversionPoint2;
            vargs->followUp = NULL;
            vargs->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 9: {
        struct MoveToSpotArgs *moveArgs = (struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        ((ScriptStateTransitionFrame *)moveArgs)->target = &M11_M11_Receptionofficeguard_ReturnToPostState;
        frame->moveResult2 = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)moveArgs)->result;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 11:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Receptionofficeguard_ReturnToPostState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
    case 12:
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

void M11_M11_Receptionofficeguard_StaticImports(ScriptState *pSS) {
}

void M11_M11_Receptionofficeguard_Initialize(void) {
}

typedef union {
    LocalVarEntry header;
    M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_Frame M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine;
} M11_M11_Receptionofficeguard_PlaySeatedAnimation_Children;

f32 M11_M11_Receptionofficeguard_PlaySeatedAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Receptionofficeguard_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Receptionofficeguard_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySeatedAnimation_fc);
        return SC_CONTINUE;
    case 2:
        if (ScriptImports.Engine__Random() > 0.7f) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_fc);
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

f32 M11_M11_Receptionofficeguard_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() != pScriptVariables->expectedSuit) {
            break;
        }
        SF.SendCommand(pScriptVariables->actionMarker, MSG_actionshow, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Receptionofficeguard_IdleState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->actionMarker, MSG_actionhide, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Receptionofficeguard_IdleState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->subject == Alllevels_Perceptionconverter_savedHitman) && (pScriptVariables->receptionFlags & 8) && (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() != pScriptVariables->admittedSuit)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Receptionofficeguard_WarnTrespasserState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Receptionofficeguard_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M11_M11_Receptionofficeguard_IdleState_on_objectvisible(pSS, msg, pData);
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
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_Frame M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine;
} M11_M11_Receptionofficeguard_IdleState_run_Children;

f32 M11_M11_Receptionofficeguard_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *child;
    M11_M11_Receptionofficeguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Receptionofficeguard_IdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Receptionofficeguard_IdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->actorFlags & 0x10000000) {
            next = (volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
            next->flag = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
            return SC_CONTINUE;
        }
    case 2:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        if (ScriptImports.Engine__Random() > 0.7f) {
            __ob_rt_call(pSS, pFrame, 4, &M11_M11_Receptionofficeguard_PlayBoredLobbyGuardLine_fc);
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

void M11_M11_Receptionofficeguard_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Receptionofficeguard_UnpackStaticResources(ScriptState *pSS) {
}
