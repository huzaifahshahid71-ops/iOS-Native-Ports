#include "openblood/decompiled.h"
#include "payloads.h"
#include "M12_M12_Marinebase.h"
#include "module-support.h"
#include "M12_M12_Guardbase.h"

#define M12_M12_SECURITYCHECKPOINTGUARD_VARIABLES \
    M12_M12_MARINEBASE_VARIABLES \
    union { \
        u32 checkpointGuardFlags; \
        struct { \
            u8 walkedBackToPost : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state6NextState; \
    s32 suitcaseItem; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state1NextState; \
    REF guardRef; \
    REF civilianRef; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state5NextState; \
    REF importedRef340; \
    REF suspect;

typedef struct {
    M12_M12_SECURITYCHECKPOINTGUARD_VARIABLES
} M12_M12_Securitycheckpointguard_Variables;
typedef char check_m12_m12_securitycheckpointguard_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpointguard_Variables) == 0x348) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Frame;
typedef char check_m12_m12_securitycheckpointguard_walktocheckpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 guardScript;
    u32 civilianScript;
    u32 suspectScript;
} M12_M12_Securitycheckpointguard_BustTouristState_run_Frame;
typedef char check_m12_m12_securitycheckpointguard_busttouriststate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpointguard_BustTouristState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turned : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF suspectScript;
    u8 unknown1C[4];
} M12_M12_Securitycheckpointguard_ApproachTouristState_run_Frame;
typedef char check_m12_m12_securitycheckpointguard_approachtouriststate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpointguard_ApproachTouristState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pickUpResult;
    u8 unknown15[3];
    ScriptArgumentWord moveResult;
} M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Frame;
typedef char check_m12_m12_securitycheckpointguard_retrievesuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Frame;
typedef char check_m12_m12_securitycheckpointguard_walkbacktopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 turnResultPad;
    u8 unknown16;
    u8 unknown17;
} M12_M12_Securitycheckpointguard_WatchSuspectState_run_Frame;
typedef char check_m12_m12_securitycheckpointguard_watchsuspectstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpointguard_WatchSuspectState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_root_enter_fc;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayRandomTalkGesture_fc;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayTalkingAnimation_fc;
extern const STATECONTROLLER M12_M12_Marinebase_RespondToAlarmState;
extern const SCRIPTCREATOR __ob_script_M12_M12_Marinebase;
extern const STATECONTROLLER M12_M12_Marinebase_root;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_SetAlertLevel_fc;
void M12_M12_Marinebase_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;

const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_root_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_root;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_BustTouristState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_BustTouristState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_BustTouristState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_ApproachTouristState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_ApproachTouristState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_ApproachTouristState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_ApproachTouristState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_StandGuardState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_StandGuardState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_RetrieveSuitcaseState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_WalkToCheckpointState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WalkBackToPostState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WalkBackToPostState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_WalkBackToPostState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WatchSuspectState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WatchSuspectState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WatchSuspectState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_WatchSuspectState;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_NotifySuspectState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_NotifySuspectState_run_fc;
const STATECONTROLLER M12_M12_Securitycheckpointguard_NotifySuspectState;
f32 M12_M12_Securitycheckpointguard_root_enter(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_Imports(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_root_run(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_StaticImports(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_Initialize(void);
f32 M12_M12_Securitycheckpointguard_BustTouristState_destroy(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_BustTouristState_run(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_ApproachTouristState_enter(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_ApproachTouristState_destroy(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_ApproachTouristState_run(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_BustTouristState_on_m12_busttourist(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Securitycheckpointguard_BustTouristState_on_m12_inbasement(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Securitycheckpointguard_BustTouristState_on_m12_takesuitcase(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Securitycheckpointguard_StandGuardState_run(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_BustTouristState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_enter(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_WalkToCheckpointState_run(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_WalkBackToPostState_destroy(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_WalkBackToPostState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Securitycheckpointguard_WalkBackToPostState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Securitycheckpointguard_WalkBackToPostState_run(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_WatchSuspectState_enter(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_WatchSuspectState_destroy(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_WatchSuspectState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Securitycheckpointguard_WatchSuspectState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Securitycheckpointguard_WatchSuspectState_run(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_NotifySuspectState_enter(ScriptState *pSS);
f32 M12_M12_Securitycheckpointguard_NotifySuspectState_run(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_UnpackResources(ScriptState *pSS);
void M12_M12_Securitycheckpointguard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Securitycheckpointguard_functions[] = {
    &M12_M12_Marinebase_SetAlertLevel_fc,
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
    &M12_M12_Marinebase_PlayTalkingAnimation_fc,
    &M12_M12_Marinebase_PlayRandomTalkGesture_fc,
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
static const STATECONTROLLER *const M12_M12_Securitycheckpointguard_virtual_states[] = {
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
    &M12_M12_Marinebase_RespondToAlarmState,
};
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_root_enter_fc = { M12_M12_Securitycheckpointguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_root_run_fc = { M12_M12_Securitycheckpointguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_BustTouristState_destroy_fc = { M12_M12_Securitycheckpointguard_BustTouristState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_BustTouristState_run_fc = { M12_M12_Securitycheckpointguard_BustTouristState_run, sizeof(M12_M12_Securitycheckpointguard_BustTouristState_run_Frame), SC_LOCALS_SIZE(M12_M12_Securitycheckpointguard_BustTouristState_run_Frame, guardScript), 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_ApproachTouristState_enter_fc = { M12_M12_Securitycheckpointguard_ApproachTouristState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_ApproachTouristState_destroy_fc = { M12_M12_Securitycheckpointguard_ApproachTouristState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_ApproachTouristState_run_fc = { M12_M12_Securitycheckpointguard_ApproachTouristState_run, sizeof(M12_M12_Securitycheckpointguard_ApproachTouristState_run_Frame), SC_LOCALS_SIZE(M12_M12_Securitycheckpointguard_ApproachTouristState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_StandGuardState_run_fc = { M12_M12_Securitycheckpointguard_StandGuardState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_enter_fc = { M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_fc = { M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run, sizeof(M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Frame), SC_LOCALS_SIZE(M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Frame, pickUpResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_fc = { M12_M12_Securitycheckpointguard_WalkToCheckpointState_run, sizeof(M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Frame), SC_LOCALS_SIZE(M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WalkBackToPostState_destroy_fc = { M12_M12_Securitycheckpointguard_WalkBackToPostState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WalkBackToPostState_run_fc = { M12_M12_Securitycheckpointguard_WalkBackToPostState_run, sizeof(M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Frame), SC_LOCALS_SIZE(M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WatchSuspectState_enter_fc = { M12_M12_Securitycheckpointguard_WatchSuspectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WatchSuspectState_destroy_fc = { M12_M12_Securitycheckpointguard_WatchSuspectState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_WatchSuspectState_run_fc = { M12_M12_Securitycheckpointguard_WatchSuspectState_run, sizeof(M12_M12_Securitycheckpointguard_WatchSuspectState_run_Frame), SC_LOCALS_SIZE(M12_M12_Securitycheckpointguard_WatchSuspectState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_NotifySuspectState_enter_fc = { M12_M12_Securitycheckpointguard_NotifySuspectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Securitycheckpointguard_NotifySuspectState_run_fc = { M12_M12_Securitycheckpointguard_NotifySuspectState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_root = { &M12_M12_Securitycheckpointguard_root_run_fc, &M12_M12_Securitycheckpointguard_root_enter_fc, 0, 0, M12_M12_Securitycheckpointguard_functions, 1, 8, &M12_M12_Marinebase_root, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_BustTouristState = { &M12_M12_Securitycheckpointguard_BustTouristState_run_fc, 0, &M12_M12_Securitycheckpointguard_BustTouristState_destroy_fc, M12_M12_Securitycheckpointguard_BustTouristState_messages, M12_M12_Securitycheckpointguard_functions, 3, 8, &M12_M12_Securitycheckpointguard_WalkToCheckpointState, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_ApproachTouristState = { &M12_M12_Securitycheckpointguard_ApproachTouristState_run_fc, &M12_M12_Securitycheckpointguard_ApproachTouristState_enter_fc, &M12_M12_Securitycheckpointguard_ApproachTouristState_destroy_fc, M12_M12_Securitycheckpointguard_BustTouristState_messages, M12_M12_Securitycheckpointguard_functions, 3, 8, &M12_M12_Securitycheckpointguard_WalkToCheckpointState, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_StandGuardState = { &M12_M12_Securitycheckpointguard_StandGuardState_run_fc, 0, 0, M12_M12_Securitycheckpointguard_BustTouristState_messages, M12_M12_Securitycheckpointguard_functions, 3, 8, &M12_M12_Securitycheckpointguard_WalkToCheckpointState, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_RetrieveSuitcaseState = { &M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_fc, &M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_enter_fc, 0, M12_M12_Securitycheckpointguard_BustTouristState_messages, M12_M12_Securitycheckpointguard_functions, 3, 8, &M12_M12_Securitycheckpointguard_WalkToCheckpointState, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_WalkToCheckpointState = { &M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_fc, 0, 0, M12_M12_Securitycheckpointguard_BustTouristState_messages, M12_M12_Securitycheckpointguard_functions, 2, 8, &M12_M12_Securitycheckpointguard_root, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_WalkBackToPostState = { &M12_M12_Securitycheckpointguard_WalkBackToPostState_run_fc, 0, &M12_M12_Securitycheckpointguard_WalkBackToPostState_destroy_fc, M12_M12_Securitycheckpointguard_WalkBackToPostState_messages, M12_M12_Securitycheckpointguard_functions, 3, 8, &M12_M12_Securitycheckpointguard_WalkToCheckpointState, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_WatchSuspectState = { &M12_M12_Securitycheckpointguard_WatchSuspectState_run_fc, &M12_M12_Securitycheckpointguard_WatchSuspectState_enter_fc, &M12_M12_Securitycheckpointguard_WatchSuspectState_destroy_fc, M12_M12_Securitycheckpointguard_WatchSuspectState_messages, M12_M12_Securitycheckpointguard_functions, 3, 8, &M12_M12_Securitycheckpointguard_WalkToCheckpointState, 0 };
const STATECONTROLLER M12_M12_Securitycheckpointguard_NotifySuspectState = { &M12_M12_Securitycheckpointguard_NotifySuspectState_run_fc, &M12_M12_Securitycheckpointguard_NotifySuspectState_enter_fc, 0, M12_M12_Securitycheckpointguard_BustTouristState_messages, M12_M12_Securitycheckpointguard_functions, 3, 8, &M12_M12_Securitycheckpointguard_WalkToCheckpointState, 0 };
static const SCRIPTIMPORT M12_M12_Securitycheckpointguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Securitycheckpointguard_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 flags0Pad[3];
    u8 unknown4[56];
} M12_M12_Securitycheckpointguard_WatchSuspectState_Variables;
typedef char check_m12_m12_securitycheckpointguard_watchsuspectstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Securitycheckpointguard_WatchSuspectState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M12_M12_Securitycheckpointguard_WatchSuspectState_Variables watchSuspectState;
    M12_M12_Guardbase_StateVariables inherited;
} M12_M12_Securitycheckpointguard_StateVariables;

const SCRIPTCREATOR __ob_script_M12_M12_Securitycheckpointguard = {
    "M12_M12_Securitycheckpointguard",
    sizeof(M12_M12_Securitycheckpointguard_Variables),
    sizeof(M12_M12_Securitycheckpointguard_StateVariables),
    &M12_M12_Securitycheckpointguard_root,
    &__ob_script_M12_M12_Marinebase,
    M12_M12_Securitycheckpointguard_virtual_states,
    0,
    M12_M12_Securitycheckpointguard_Initialize,
    M12_M12_Securitycheckpointguard_statics,
    M12_M12_Securitycheckpointguard_Imports,
    M12_M12_Securitycheckpointguard_StaticImports,
    M12_M12_Securitycheckpointguard_UnpackResources,
    M12_M12_Securitycheckpointguard_UnpackStaticResources,
    M12_M12_Securitycheckpointguard_properties
};


f32 M12_M12_Securitycheckpointguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinebase_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->walkedBackToPost = 0;
        pScriptVariables->idleState = &M12_M12_Securitycheckpointguard_WalkToCheckpointState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Securitycheckpointguard_Imports(ScriptState *pSS) {
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M12_M12_Marinebase_Imports(pSS);
    SF.Input(&pScriptVariables->suspect, sizeof(pScriptVariables->suspect));
    SF.Input(&pScriptVariables->state6NextState, sizeof(pScriptVariables->state6NextState));
    SF.Input(&pScriptVariables->importedRef340, sizeof(pScriptVariables->importedRef340));
    SF.Input(&pScriptVariables->state5NextState, sizeof(pScriptVariables->state5NextState));
    SF.Input(&pScriptVariables->state1NextState, sizeof(pScriptVariables->state1NextState));
    SF.Input(&pScriptVariables->guardRef, sizeof(pScriptVariables->guardRef));
    SF.Input(&pScriptVariables->civilianRef, sizeof(pScriptVariables->civilianRef));
}

f32 M12_M12_Securitycheckpointguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Securitycheckpointguard_root_enter_fc);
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

void M12_M12_Securitycheckpointguard_StaticImports(ScriptState *pSS) {
}

void M12_M12_Securitycheckpointguard_Initialize(void) {
}

f32 M12_M12_Securitycheckpointguard_BustTouristState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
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
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Securitycheckpointguard_BustTouristState_run_Children;

f32 M12_M12_Securitycheckpointguard_BustTouristState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M12_M12_Securitycheckpointguard_BustTouristState_run_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    ScriptState *alien2;
    ScriptState *alien3;
    ScriptState *alien4;
    ScriptState *alien5;
    ScriptState *alien6;
    f32 result;
    s8 *civilianScriptName;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Securitycheckpointguard_BustTouristState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Securitycheckpointguard_BustTouristState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Securitycheckpointguard_BustTouristState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = pScriptVariables->suspect;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        civilianScriptName = "alllevels.civilian";
        vframe->suspectScript = SF.FindScriptStateByRef(pScriptVariables->suspect, civilianScriptName);
        vframe->guardScript = SF.FindScriptStateByRef(pScriptVariables->guardRef, "alllevels.guard");
        vframe->civilianScript = SF.FindScriptStateByRef(pScriptVariables->civilianRef, civilianScriptName);
        if (vframe->civilianScript != 0) {
            alien6 = SF.GetAlienScriptState(vframe->civilianScript);
            result = SC_TERMINATE;
            if (alien6 == NULL) {
                return result;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(alien6->m_rThis, "/M12/Dialogue/TouristSecurityBust/M12_TSB_01Staff");
        case 3:
        case 4:
        case 6:
            alien = SF.GetAlienScriptState(vframe->civilianScript);
            result = SC_TERMINATE;
            if (alien == NULL) {
                return result;
            }
            if (ScriptImports.Zhm3Actor__Isspeechplaying(alien->m_rThis)) {
                result = 0.0f;
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return result;
                }
            case 5:
                pFrame->m_lFunctionIndex = 6;
                return 0.3f;
            }
        }
play_guard_dialogue:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Dialogue/TouristSecurityBust/M12_TSB_03Guard");
    case 8:
    case 9:
    case 11:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 10)) {
                return result;
            }
            pFrame->m_lFunctionIndex = 11;
            return 0.3f;
        }
    case 12:
        if (vframe->guardScript != 0) {
            alien2 = SF.GetAlienScriptState(vframe->guardScript);
            result = SC_TERMINATE;
            if (alien2 == NULL) {
                return result;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(alien2->m_rThis, "/M12/Dialogue/TouristSecurityBust/M12_TSB_04Guard");
        case 13:
        case 14:
        case 16:
            alien3 = SF.GetAlienScriptState(vframe->guardScript);
            result = SC_TERMINATE;
            if (alien3 == NULL) {
                return result;
            }
            if (ScriptImports.Zhm3Actor__Isspeechplaying(alien3->m_rThis)) {
                result = 0.0f;
                if (__ob_rt_check_timeout(pSS, 15)) {
                    return result;
                }
                pFrame->m_lFunctionIndex = 16;
                return 0.3f;
            }
        }
    case 17:
        if (vframe->suspectScript != 0) {
            alien4 = SF.GetAlienScriptState(vframe->suspectScript);
            result = SC_TERMINATE;
            if (alien4 == NULL) {
                return result;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(alien4->m_rThis, "/M12/Dialogue/TouristSecurityBust/M12_TSB_05Tourist");
        case 18:
        case 19:
        case 21:
            alien5 = SF.GetAlienScriptState(vframe->suspectScript);
            result = SC_TERMINATE;
            if (alien5 == NULL) {
                return result;
            }
            if (ScriptImports.Zhm3Actor__Isspeechplaying(alien5->m_rThis)) {
                result = 0.0f;
                if (__ob_rt_check_timeout(pSS, 20)) {
                    return result;
                }
            case 20:
                pFrame->m_lFunctionIndex = 21;
                return 0.3f;
            }
        }
    case 22:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Dialogue/TouristSecurityBust/M12_TSB_06Guard");
    case 23:
    case 24:
    case 26:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            result = 0.0f;
            if (__ob_rt_check_timeout(pSS, 25)) {
                return result;
            }
            pFrame->m_lFunctionIndex = 26;
            return 0.3f;
        }
    case 27:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Securitycheckpointguard_NotifySuspectState;
        __ob_rt_call_state(pSS, pFrame, 28, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
        goto play_guard_dialogue;
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return 0.3f;
    case 15:
        pFrame->m_lFunctionIndex = 16;
        return 0.3f;
    case 25:
        pFrame->m_lFunctionIndex = 26;
        return 0.3f;
    case 28:
    default:
        pFrame->m_lFunctionIndex = 1;
        result = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return result;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M12_M12_Securitycheckpointguard_ApproachTouristState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Securitycheckpointguard_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->idleState = &M12_M12_Securitycheckpointguard_ApproachTouristState;
        variables->perception.level = eInterestlevel_Threatening;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Securitycheckpointguard_ApproachTouristState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Securitycheckpointguard_ApproachTouristState_run_Children;

f32 M12_M12_Securitycheckpointguard_ApproachTouristState_run(ScriptState *pSS) {
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        REF suspectScript;
        ApproachResult walkResult;
    } BustFrame;
    typedef char check_bust_frame[(sizeof(void *) != 4 ||
                                      sizeof(BustFrame) == 0x20)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookArguments;
    typedef struct {
        LocalVarEntry header;
        ApproachResult result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WalkArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    enum { ChildFrameSize = sizeof(M12_M12_Securitycheckpointguard_ApproachTouristState_run_Children) };
    LocalVarEntry *pFrame;
    volatile M12_M12_Securitycheckpointguard_ApproachTouristState_run_Frame *vframe;
    LocalVarEntry *allocated;
    ScriptState *suspectState;
    const M12_M12_Securitycheckpointguard_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Securitycheckpointguard_ApproachTouristState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile LookArguments *)pFrame->m_pNextVariables)->target = variables->suspect;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Dialogue/TouristSecurityBust/M12_TSB_02Guard");
        vframe->suspectScript = SF.FindScriptStateByRef(variables->suspect, "alllevels.civilian");
        suspectState = SF.GetAlienScriptState(vframe->suspectScript);
        if (suspectState == NULL) {
            return SC_TERMINATE;
        }
        ScriptImports.Zactor__Stoppath(suspectState->m_rThis);
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
        ((volatile WalkArguments *)pFrame->m_pNextVariables)->waypoint = variables->suspect;
        ((volatile WalkArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile WalkArguments *)pFrame->m_pNextVariables)->faceWaypoint = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile BustFrame *)pFrame)->walkResult = ((const WalkArguments *)pFrame->m_pNextVariables)->result;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = variables->suspect;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4:
        vframe->turned = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, variables->suspect);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Securitycheckpointguard_BustTouristState;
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

void M12_M12_Securitycheckpointguard_BustTouristState_on_m12_busttourist(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Securitycheckpointguard_ApproachTouristState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Securitycheckpointguard_BustTouristState_on_m12_inbasement(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Securitycheckpointguard_WalkToCheckpointState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Securitycheckpointguard_BustTouristState_on_m12_takesuitcase(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m12_takesuitcase_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->suitcaseItem = payload->suitcaseItem;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Securitycheckpointguard_RetrieveSuitcaseState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M12_M12_Securitycheckpointguard_StandGuardState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M12_M12_Securitycheckpointguard_BustTouristState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_busttourist:
        M12_M12_Securitycheckpointguard_BustTouristState_on_m12_busttourist(pSS, msg, pData);
        return;
    case MSG_m12_inbasement:
        M12_M12_Securitycheckpointguard_BustTouristState_on_m12_inbasement(pSS, msg, pData);
        return;
    case MSG_m12_takesuitcase:
        M12_M12_Securitycheckpointguard_BustTouristState_on_m12_takesuitcase(pSS, msg, pData);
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

f32 M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Securitycheckpointguard_RetrieveSuitcaseState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Children;

f32 M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Frame *frame;
    volatile M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Frame *)pFrame;
    vframe = (volatile M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Securitycheckpointguard_RetrieveSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.5f);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)pScriptVariables->state5NextState;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = pScriptVariables->suitcaseItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        vframe->pickUpResult = (frame->pickUpResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &M12_M12_Securitycheckpointguard_WalkToCheckpointState;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        pScriptVariables->retrievingSuitcase = 1;
        pScriptVariables->carryItem = pScriptVariables->suitcaseItem;
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Guard_DeliverItemToStorageState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Children;

f32 M12_M12_Securitycheckpointguard_WalkToCheckpointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Securitycheckpointguard_WalkToCheckpointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state1NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M12_M12_Securitycheckpointguard_StandGuardState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M12_M12_Securitycheckpointguard_WalkBackToPostState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Securitycheckpointguard_WalkBackToPostState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Securitycheckpointguard_WatchSuspectState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Securitycheckpointguard_WalkBackToPostState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M12_M12_Securitycheckpointguard_WalkBackToPostState_on_checkinsideleave(pSS, msg, pData);
        return;
    }
    M12_M12_Securitycheckpointguard_BustTouristState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Children;

f32 M12_M12_Securitycheckpointguard_WalkBackToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Frame *frame;
    LocalVarEntry *child;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Securitycheckpointguard_WalkBackToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->walkedBackToPost = 1;
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = (s32)pScriptVariables->suspect;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state6NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Securitycheckpointguard_WalkToCheckpointState;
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

f32 M12_M12_Securitycheckpointguard_WatchSuspectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpointguard_WatchSuspectState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->stateFlags &= 0xFE;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Securitycheckpointguard_WatchSuspectState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Securitycheckpointguard_WatchSuspectState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->stateFlags &= 0xFE;
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
        ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Securitycheckpointguard_WatchSuspectState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Securitycheckpointguard_WatchSuspectState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pStateVariables->stateFlags & 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Securitycheckpointguard_WalkBackToPostState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Securitycheckpointguard_WatchSuspectState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M12_M12_Securitycheckpointguard_WatchSuspectState_on_checkinsideleave(pSS, msg, pData);
        return;
    }
    M12_M12_Securitycheckpointguard_BustTouristState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    LocalVarEntry header;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Securitycheckpointguard_WatchSuspectState_run_Children;

f32 M12_M12_Securitycheckpointguard_WatchSuspectState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *calleeController;
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpointguard_WatchSuspectState_run_Frame *frame;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *child;
    u32 suspect;
    M12_M12_Securitycheckpointguard_WatchSuspectState_Variables *pStateVariables;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Securitycheckpointguard_WatchSuspectState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Securitycheckpointguard_WatchSuspectState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Securitycheckpointguard_WatchSuspectState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->walkedBackToPost = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopMovement_fc);
        return SC_CONTINUE;
    case 2:
        pStateVariables->stateFlags |= 1;
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        *(volatile uptr *)&next->target = (uptr)pScriptVariables->suspect;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next)->quickTurnByte & 0xFE;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        calleeController = &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
        frame->turnResult = (frame->turnResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pStateVariables->stateFlags &= ~1;
        suspect = (pScriptVariables->suspect);
        *(uptr *)&((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = suspect;
        __ob_rt_call(pSS, pFrame, 4, calleeController);
        return SC_CONTINUE;
    case 4:
        if (ScriptImports.Engine__Random() < 0.5f) {
            *(volatile u16 *)&((Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
            *(volatile u32 *)&((Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 5:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, (pScriptVariables->suspect));
    case 6:
    case 7:
    case 10:
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        if (200.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, (pScriptVariables->suspect))) {
            *(uptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = (uptr)&M12_M12_Securitycheckpointguard_WalkBackToPostState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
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

f32 M12_M12_Securitycheckpointguard_NotifySuspectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Securitycheckpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->suspect, MSG_m12_gotoguardquarter, NULL, pSS->m_rThis);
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
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Securitycheckpointguard_NotifySuspectState_run_Children;

f32 M12_M12_Securitycheckpointguard_NotifySuspectState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Securitycheckpointguard_NotifySuspectState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Securitycheckpointguard_NotifySuspectState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 1.0f;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Securitycheckpointguard_WalkBackToPostState;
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

void M12_M12_Securitycheckpointguard_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Securitycheckpointguard_UnpackStaticResources(ScriptState *pSS) {
}
