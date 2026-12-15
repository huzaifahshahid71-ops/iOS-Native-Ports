#include "openblood/decompiled.h"
#include "M09_M09_Guard.h"
#include "module-support.h"
#include "Alllevels/Guard.h"

#define M09_M09_GUARDWEDDINGBELL_VARIABLES \
    M09_M09_GUARD_VARIABLES \
    union { \
        u32 bellFlags; \
        struct { \
            u8 active : 1; \
            u8 requestedActive : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 warningCount; \
    REF relaxPostWaypoint; \
    REF excludedSuit; \
    REF bell; \
    REF bellSpot; \
    u16 relaxed02Anim; \
    u8 unknown302[2];

typedef struct {
    M09_M09_GUARDWEDDINGBELL_VARIABLES
} M09_M09_Guardweddingbell_Variables;
typedef char check_m09_m09_guardweddingbell_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Guardweddingbell_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResultA;
    s32 speechResultB;
    f32 randomRoll;
} M09_M09_Guardweddingbell_WarnIntruder_Frame;
typedef char check_m09_m09_guardweddingbell_warnintruder_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardweddingbell_WarnIntruder_Frame) == 0x20) ? 1 : -1];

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
    s32 approachResult;
} M09_M09_Guardweddingbell_BellInactiveState_run_Frame;
typedef char check_m09_m09_guardweddingbell_bellinactivestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardweddingbell_BellInactiveState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 approachResult;
} M09_M09_Guardweddingbell_BellActiveState_run_Frame;
typedef char check_m09_m09_guardweddingbell_bellactivestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardweddingbell_BellActiveState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M09_M09_Guardweddingbell_RelaxAtPostState_run_Frame;
typedef char check_m09_m09_guardweddingbell_relaxatpoststate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardweddingbell_RelaxAtPostState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 moveResult;
} M09_M09_Guardweddingbell_RingWeddingBellState_run_Frame;
typedef char check_m09_m09_guardweddingbell_ringweddingbellstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardweddingbell_RingWeddingBellState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PushButtonWithLeftHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guard_root_enter_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guard_PlaySmokingIdleAnimations_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guard_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Guard_WarnHitmanState;
extern const FUNCTIONCONTROLLER M09_M09_Guard_SpeakWarningLine_fc;
extern const SCRIPTCREATOR __ob_script_M09_M09_Guard;
extern const STATECONTROLLER M09_M09_Guard_root;
void M09_M09_Guard_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_BellInactiveState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_BellInactiveState_run_fc;
const STATECONTROLLER M09_M09_Guardweddingbell_BellInactiveState;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_BellActiveState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_BellActiveState_run_fc;
const STATECONTROLLER M09_M09_Guardweddingbell_BellActiveState;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_RelaxAtPostState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_RelaxAtPostState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_RelaxAtPostState_run_fc;
const STATECONTROLLER M09_M09_Guardweddingbell_RelaxAtPostState;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_root_run_fc;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_WarnIntruder_fc;
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_RingWeddingBellState_run_fc;
const STATECONTROLLER M09_M09_Guardweddingbell_RingWeddingBellState;
const STATECONTROLLER M09_M09_Guardweddingbell_root;
f32 M09_M09_Guardweddingbell_BellInactiveState_destroy(ScriptState *pSS);
void M09_M09_Guardweddingbell_BellInactiveState_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardweddingbell_BellInactiveState_on_deactivate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardweddingbell_BellInactiveState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardweddingbell_BellInactiveState_run(ScriptState *pSS);
f32 M09_M09_Guardweddingbell_BellActiveState_destroy(ScriptState *pSS);
void M09_M09_Guardweddingbell_BellActiveState_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardweddingbell_BellActiveState_on_deactivate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardweddingbell_BellActiveState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardweddingbell_BellActiveState_run(ScriptState *pSS);
f32 M09_M09_Guardweddingbell_root_enter(ScriptState *pSS);
void M09_M09_Guardweddingbell_Imports(ScriptState *pSS);
f32 M09_M09_Guardweddingbell_RelaxAtPostState_enter(ScriptState *pSS);
f32 M09_M09_Guardweddingbell_RelaxAtPostState_destroy(ScriptState *pSS);
f32 M09_M09_Guardweddingbell_RelaxAtPostState_run(ScriptState *pSS);
void M09_M09_Guardweddingbell_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardweddingbell_on_deactivate(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardweddingbell_on_m09_ringthebell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardweddingbell_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardweddingbell_root_run(ScriptState *pSS);
f32 M09_M09_Guardweddingbell_WarnIntruder(ScriptState *pSS);
f32 M09_M09_Guardweddingbell_RingWeddingBellState_run(ScriptState *pSS);
void M09_M09_Guardweddingbell_StaticImports(ScriptState *pSS);
void M09_M09_Guardweddingbell_Initialize(void);
void M09_M09_Guardweddingbell_UnpackResources(ScriptState *pSS);
void M09_M09_Guardweddingbell_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Guardweddingbell_functions[] = {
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
    &M09_M09_Guard_AdjustFinalPerceptionLevel_fc,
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
    &M09_M09_Guard_PlaySmokingIdleAnimations_fc,
    &M09_M09_Guard_SpeakWarningLine_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_CopyActorToReference = 50
};
static const STATECONTROLLER *const M09_M09_Guardweddingbell_virtual_states[] = {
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
    &M09_M09_Guard_WarnHitmanState,
    &M09_M09_Guardweddingbell_RingWeddingBellState,
    &M09_M09_Guardweddingbell_BellInactiveState,
};
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_BellInactiveState_destroy_fc = { M09_M09_Guardweddingbell_BellInactiveState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_BellInactiveState_run_fc = { M09_M09_Guardweddingbell_BellInactiveState_run, sizeof(M09_M09_Guardweddingbell_BellInactiveState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardweddingbell_BellInactiveState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_BellActiveState_destroy_fc = { M09_M09_Guardweddingbell_BellActiveState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_BellActiveState_run_fc = { M09_M09_Guardweddingbell_BellActiveState_run, sizeof(M09_M09_Guardweddingbell_BellActiveState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardweddingbell_BellActiveState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_root_enter_fc = { M09_M09_Guardweddingbell_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_RelaxAtPostState_enter_fc = { M09_M09_Guardweddingbell_RelaxAtPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_RelaxAtPostState_destroy_fc = { M09_M09_Guardweddingbell_RelaxAtPostState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_RelaxAtPostState_run_fc = { M09_M09_Guardweddingbell_RelaxAtPostState_run, sizeof(M09_M09_Guardweddingbell_RelaxAtPostState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardweddingbell_RelaxAtPostState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_root_run_fc = { M09_M09_Guardweddingbell_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_WarnIntruder_fc = { M09_M09_Guardweddingbell_WarnIntruder, sizeof(M09_M09_Guardweddingbell_WarnIntruder_Frame), SC_LOCALS_SIZE(M09_M09_Guardweddingbell_WarnIntruder_Frame, speechResultA), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardweddingbell_RingWeddingBellState_run_fc = { M09_M09_Guardweddingbell_RingWeddingBellState_run, sizeof(M09_M09_Guardweddingbell_RingWeddingBellState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardweddingbell_RingWeddingBellState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M09_M09_Guardweddingbell_root = { &M09_M09_Guardweddingbell_root_run_fc, &M09_M09_Guardweddingbell_root_enter_fc, 0, 0, M09_M09_Guardweddingbell_functions, 1, 7, &M09_M09_Guard_root, 0 };
const STATECONTROLLER M09_M09_Guardweddingbell_BellInactiveState = { &M09_M09_Guardweddingbell_BellInactiveState_run_fc, 0, &M09_M09_Guardweddingbell_BellInactiveState_destroy_fc, M09_M09_Guardweddingbell_BellInactiveState_messages, M09_M09_Guardweddingbell_functions, 2, 7, &M09_M09_Guardweddingbell_root, 0 };
const STATECONTROLLER M09_M09_Guardweddingbell_BellActiveState = { &M09_M09_Guardweddingbell_BellActiveState_run_fc, 0, &M09_M09_Guardweddingbell_BellActiveState_destroy_fc, M09_M09_Guardweddingbell_BellActiveState_messages, M09_M09_Guardweddingbell_functions, 2, 7, &M09_M09_Guardweddingbell_root, 0 };
const STATECONTROLLER M09_M09_Guardweddingbell_RelaxAtPostState = { &M09_M09_Guardweddingbell_RelaxAtPostState_run_fc, &M09_M09_Guardweddingbell_RelaxAtPostState_enter_fc, &M09_M09_Guardweddingbell_RelaxAtPostState_destroy_fc, 0, M09_M09_Guardweddingbell_functions, 2, 7, &M09_M09_Guardweddingbell_root, 0 };
const STATECONTROLLER M09_M09_Guardweddingbell_RingWeddingBellState = { &M09_M09_Guardweddingbell_RingWeddingBellState_run_fc, 0, 0, 0, M09_M09_Guardweddingbell_functions, 2, 7, &M09_M09_Guardweddingbell_root, 0 };
static const SCRIPTIMPORT M09_M09_Guardweddingbell_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Guardweddingbell_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Guardweddingbell = {
    "M09_M09_Guardweddingbell",
    sizeof(M09_M09_Guardweddingbell_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M09_M09_Guardweddingbell_root,
    &__ob_script_M09_M09_Guard,
    M09_M09_Guardweddingbell_virtual_states,
    M09_M09_Guardweddingbell_ProcessMessage,
    M09_M09_Guardweddingbell_Initialize,
    M09_M09_Guardweddingbell_statics,
    M09_M09_Guardweddingbell_Imports,
    M09_M09_Guardweddingbell_StaticImports,
    M09_M09_Guardweddingbell_UnpackResources,
    M09_M09_Guardweddingbell_UnpackStaticResources,
    M09_M09_Guardweddingbell_properties
};

f32 M09_M09_Guardweddingbell_BellInactiveState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Guardweddingbell_BellInactiveState_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Guardweddingbell_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    pScriptVariables->requestedActive = 1;
    __ob_rt_call(pSS, frame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Guardweddingbell_BellInactiveState_on_deactivate(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Guardweddingbell_BellInactiveState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_activate:
        M09_M09_Guardweddingbell_BellInactiveState_on_activate(pSS, MSG_activate, pData);
        return;
    case MSG_deactivate:
        M09_M09_Guardweddingbell_BellInactiveState_on_deactivate(pSS, MSG_deactivate, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_PressButton_Frame Alllevels_Human_PressButton;
    Alllevels_Human_PushButtonWithLeftHand_Frame Alllevels_Human_PushButtonWithLeftHand;
    M09_M09_Guardweddingbell_WarnIntruder_Frame M09_M09_Guardweddingbell_WarnIntruder;
} M09_M09_Guardweddingbell_BellInactiveState_run_Children;

f32 M09_M09_Guardweddingbell_BellInactiveState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 padding[3];
        s32 approachResult;
    } BellGuardFrame;
    typedef struct {
        LocalVarEntry header;
        s32 movementResult;
        u8 useFollowupApproach : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *approachOverride;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        sptr timeLimit;
    } GuardArguments;
    typedef char check_bell_guard_frames[(sizeof(void *) != 4 || (sizeof(BellGuardFrame) == 0x1C && sizeof(ApproachArguments) == 0x24 && sizeof(TurnArguments) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Guardweddingbell_BellInactiveState_run_Children),
        TurnToWaypointSlot = 50,
        NoTimeLimit = 0 };
    const f32 turnTolerance = 10.0f;
    u16 frameSize = CallFrameSize;
    LocalVarEntry *pFrame;
    BellGuardFrame *frame;
    volatile BellGuardFrame *vframe;
    const M09_M09_Guardweddingbell_Variables *variables;
    u16 turnFrameSize;
    LocalVarEntry *allocated;
    LocalVarEntry *child;
    volatile ApproachArguments *approach;
    volatile TurnArguments *turn;
    REF bellSpot;

    pFrame = __ob_rt_frame(pSS);
    frame = (BellGuardFrame *)pFrame;
    vframe = (volatile BellGuardFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        turnFrameSize = SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot)->m_lInputSize;
        if (frameSize < turnFrameSize) {
            frameSize = turnFrameSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guardweddingbell_WarnIntruder_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
        approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->bellSpot;
        approach->approachOverride = NULL;
        approach->useFollowupApproach = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        child = pFrame->m_pNextVariables;
        bellSpot = variables->bellSpot;
        frame->approachResult = ((ApproachArguments *)child)->movementResult;
        turn = (volatile TurnArguments *)child;
        turn->waypoint = bellSpot;
        turn->quickTurn = 1;
        ((TurnArguments *)pFrame->m_pNextVariables)->tolerance = turnTolerance;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot));
        return SC_CONTINUE;
    case 4:
        vframe->turned = ((TurnArguments *)pFrame->m_pNextVariables)->turned;
        ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PushButtonWithLeftHand_fc);
        return SC_CONTINUE;
    case 5:
        SF.SendCommand(variables->bell, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PressButton_fc);
        return SC_CONTINUE;
    case 7:
        ((GuardArguments *)pFrame->m_pNextVariables)->timeLimit = NoTimeLimit;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Guardweddingbell_BellActiveState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Guardweddingbell_BellActiveState_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Guardweddingbell_BellActiveState_on_deactivate(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Guardweddingbell_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    pScriptVariables->requestedActive = 0;
    __ob_rt_call(pSS, frame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Guardweddingbell_BellActiveState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_activate:
        M09_M09_Guardweddingbell_BellActiveState_on_activate(pSS, MSG_activate, pData);
        return;
    case MSG_deactivate:
        M09_M09_Guardweddingbell_BellActiveState_on_deactivate(pSS, MSG_deactivate, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_PressButton_Frame Alllevels_Human_PressButton;
    Alllevels_Human_PushButtonWithLeftHand_Frame Alllevels_Human_PushButtonWithLeftHand;
    M09_M09_Guardweddingbell_WarnIntruder_Frame M09_M09_Guardweddingbell_WarnIntruder;
} M09_M09_Guardweddingbell_BellActiveState_run_Children;

f32 M09_M09_Guardweddingbell_BellActiveState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 padding[3];
        s32 approachResult;
    } BellGuardFrame;
    typedef struct {
        LocalVarEntry header;
        s32 movementResult;
        u8 useFollowupApproach : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *approachOverride;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        sptr timeLimit;
    } GuardArguments;
    typedef char check_bell_guard_frames[(sizeof(void *) != 4 || (sizeof(BellGuardFrame) == 0x1C && sizeof(ApproachArguments) == 0x24 && sizeof(TurnArguments) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Guardweddingbell_BellActiveState_run_Children),
        TurnToWaypointSlot = 50,
        NoTimeLimit = 0 };
    const f32 turnTolerance = 10.0f;
    u16 frameSize = CallFrameSize;
    LocalVarEntry *pFrame;
    BellGuardFrame *frame;
    volatile BellGuardFrame *vframe;
    const M09_M09_Guardweddingbell_Variables *variables;
    u16 turnFrameSize;
    LocalVarEntry *allocated;
    LocalVarEntry *child;
    volatile ApproachArguments *approach;
    volatile TurnArguments *turn;
    REF bellSpot;

    pFrame = __ob_rt_frame(pSS);
    frame = (BellGuardFrame *)pFrame;
    vframe = (volatile BellGuardFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        turnFrameSize = SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot)->m_lInputSize;
        if (frameSize < turnFrameSize) {
            frameSize = turnFrameSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guardweddingbell_WarnIntruder_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
        approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->bellSpot;
        approach->approachOverride = NULL;
        approach->useFollowupApproach = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        child = pFrame->m_pNextVariables;
        bellSpot = variables->bellSpot;
        frame->approachResult = ((ApproachArguments *)child)->movementResult;
        turn = (volatile TurnArguments *)child;
        turn->waypoint = bellSpot;
        turn->quickTurn = 1;
        ((TurnArguments *)pFrame->m_pNextVariables)->tolerance = turnTolerance;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot));
        return SC_CONTINUE;
    case 4:
        vframe->turned = ((TurnArguments *)pFrame->m_pNextVariables)->turned;
        ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PushButtonWithLeftHand_fc);
        return SC_CONTINUE;
    case 5:
        SF.SendCommand(variables->bell, MSG_deactivate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PressButton_fc);
        return SC_CONTINUE;
    case 7:
        ((GuardArguments *)pFrame->m_pNextVariables)->timeLimit = NoTimeLimit;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Guardweddingbell_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Guardweddingbell_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->relaxed02Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Relaxed_02");
        pScriptVariables->requestedActive = 0;
        pScriptVariables->active = 0;
        pScriptVariables->warningCount = 0;
        pScriptVariables->idleState = &M09_M09_Guardweddingbell_RelaxAtPostState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Guardweddingbell_Imports(ScriptState *pSS) {
    M09_M09_Guardweddingbell_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->relaxPostWaypoint, sizeof(pScriptVariables->relaxPostWaypoint));
    SF.Input(&pScriptVariables->bellSpot, sizeof(pScriptVariables->bellSpot));
    SF.Input(&pScriptVariables->bell, sizeof(pScriptVariables->bell));
    SF.Input(&pScriptVariables->excludedSuit, sizeof(pScriptVariables->excludedSuit));
}

f32 M09_M09_Guardweddingbell_RelaxAtPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Guardweddingbell_RelaxAtPostState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M09_M09_Guardweddingbell_RelaxAtPostState_run_Children;

f32 M09_M09_Guardweddingbell_RelaxAtPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guardweddingbell_RelaxAtPostState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *next3;
    LocalVarEntry *child;
    M09_M09_Guardweddingbell_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guardweddingbell_RelaxAtPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Guardweddingbell_RelaxAtPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardweddingbell_RelaxAtPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->relaxPostWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
        next3 = (Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)next3)->clip = pScriptVariables->relaxed02Anim;
        *(volatile SC_ARGUMENT_SLOT *)&next3->spot = SC_ARGUMENT_WORD(pScriptVariables->relaxPostWaypoint);
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)next3;
            vargs->landing = 10.0f;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        next2 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next2->clip = pScriptVariables->relaxed02Anim;
        next2->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

void M09_M09_Guardweddingbell_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { BELL_ACTIVE = 1 << 0,
        BELL_REQUEST_ACTIVE = 1 << 1 };
    M09_M09_Guardweddingbell_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!(variables->bellFlags & BELL_ACTIVE)) {
        variables->bellFlags |= BELL_REQUEST_ACTIVE;
        if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() != variables->excludedSuit) {
            ((ScriptStateChangeArguments *)frame)->target = &M09_M09_Guardweddingbell_BellActiveState;
            __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
        } else {
            variables->active = variables->requestedActive;
        }
    }
    SF.Free(frame);
}

void M09_M09_Guardweddingbell_on_deactivate(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { BELL_ACTIVE = 1 << 0,
        BELL_REQUEST_ACTIVE = 1 << 1 };
    M09_M09_Guardweddingbell_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (variables->bellFlags & BELL_ACTIVE) {
        variables->bellFlags &= ~BELL_REQUEST_ACTIVE;
        if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() != variables->excludedSuit) {
            ((ScriptStateChangeArguments *)frame)->target = &M09_M09_Guardweddingbell_BellInactiveState;
            __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
        } else {
            variables->active = variables->requestedActive;
        }
    }
    SF.Free(frame);
}

void M09_M09_Guardweddingbell_on_m09_ringthebell(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Guardweddingbell_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->bellFlags & 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Guardweddingbell_RingWeddingBellState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Guardweddingbell_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_activate:
        M09_M09_Guardweddingbell_on_activate(pSS, msg, pData);
        return;
    case MSG_m09_ringthebell:
        M09_M09_Guardweddingbell_on_m09_ringthebell(pSS, msg, pData);
        return;
    case MSG_deactivate:
        M09_M09_Guardweddingbell_on_deactivate(pSS, msg, pData);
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

f32 M09_M09_Guardweddingbell_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Guardweddingbell_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Guardweddingbell_RelaxAtPostState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

typedef union {
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptSendPerceptionFrame SendPerception;
} M09_M09_Guardweddingbell_WarnIntruder_Children;

f32 M09_M09_Guardweddingbell_WarnIntruder(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GuardWeddingBellVars {
        u8 pad_000[0x2EC];
        s32 warningCount;
    };
    struct WarnIntruderFrame {
        LocalVarEntry header;
        s32 speechResultA;
        s32 speechResultB;
        volatile f32 randomRoll;
    };
    struct SpeakResourceArgs {
        LocalVarEntry header;
        s32 result;
        const char *resource;
    };
    struct DrawWeaponArgs {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    struct AlertGuardsArgs {
        LocalVarEntry header;
        REF target;
        SC_POINTER_TYPED_WORD(void *)unused;
        s32 level;
        s32 reason;
    };
    typedef char check_gwb_d038_layout[(sizeof(void *) != 4 || (sizeof(struct GuardWeddingBellVars) == 0x2F0 && sizeof(struct WarnIntruderFrame) == 0x20 && sizeof(struct SpeakResourceArgs) == 0x1C && sizeof(struct DrawWeaponArgs) == 0x18 && sizeof(struct AlertGuardsArgs) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Guardweddingbell_Variables *vars = pSS->m_pScriptVariables;
    struct WarnIntruderFrame *frame = (struct WarnIntruderFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Guardweddingbell_WarnIntruder_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardweddingbell_WarnIntruder_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        s32 count = vars->warningCount + 1;
        vars->warningCount = count;
        switch (count) {
        case 1:
            frame->randomRoll = ScriptImports.Engine__Random();
            if (frame->randomRoll < 0.5f) {
                ((volatile struct SpeakResourceArgs *)pFrame->m_pNextVariables)->resource =
                    "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_02WGM";
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((volatile struct SpeakResourceArgs *)pFrame->m_pNextVariables)->resource =
                "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_03WGM";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/RedNeckWarningLevel2/M09_RNWS2_02WGM");
            if (ScriptImports.Zhm3Actor__Getweapon(pSS->m_rThis) != 0) {
                ((volatile struct DrawWeaponArgs *)pFrame->m_pNextVariables)->flags.b0 = 1;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DrawWeapon_fc);
                return SC_CONTINUE;
            }
            break;
        default: {
            volatile struct AlertGuardsArgs *alertArgs;
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_01WGM");
            alertArgs = (volatile struct AlertGuardsArgs *)pFrame->m_pNextVariables;
            alertArgs->reason = 2;
            alertArgs->level = 4;
            alertArgs->target = Alllevels_Perceptionconverter_savedHitman;
            alertArgs->unused = 0;
            __ob_rt_call(pSS, pFrame, 5, &SendPerception_fc);
            return SC_CONTINUE;
        }
        }
        break;
    }
    case 2:
        frame->speechResultA = ((const struct SpeakResourceArgs *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        frame->speechResultB = ((const struct SpeakResourceArgs *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PressButton_Frame Alllevels_Human_PressButton;
    Alllevels_Human_PushButtonWithLeftHand_Frame Alllevels_Human_PushButtonWithLeftHand;
} M09_M09_Guardweddingbell_RingWeddingBellState_run_Children;

f32 M09_M09_Guardweddingbell_RingWeddingBellState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GuardWeddingBellVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Guardweddingbell_Variables, bellFlags)];
        ScriptFlagWord bellFlags;
        u8 pad_2EC[SC_MEMBER_OFFSET(M09_M09_Guardweddingbell_Variables, bell) - SC_MEMBER_OFFSET(M09_M09_Guardweddingbell_Variables, warningCount)];
        REF bellObject;
        REF bellSpot;
    };
    struct RingBellFrame {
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
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FaceSpotArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        REF target;
    };
    typedef char check_gwb_s4_layout[(sizeof(void *) != 4 || (sizeof(struct GuardWeddingBellVars) == 0x300 && sizeof(struct RingBellFrame) == 0x1C && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct FaceSpotArgs) == 0x20)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Guardweddingbell_RingWeddingBellState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct GuardWeddingBellVars *vars = (struct GuardWeddingBellVars *)pSS->m_pScriptVariables;
    struct RingBellFrame *frame = (struct RingBellFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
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
        if (!vars->bellFlags.bits.b0) {
            volatile struct MoveToSpotArgs *moveArgs;
            vars->bellFlags.bits.b0 = 1;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
            moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->bellSpot;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2: {
            volatile struct FaceSpotArgs *faceArgs = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
            REF spot = vars->bellSpot;
            frame->moveResult = ((const struct MoveToSpotArgs *)faceArgs)->result;
            faceArgs->target = spot;
            faceArgs->flags.b0 = 0;
            ((volatile struct FaceSpotArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
            return SC_CONTINUE;
        }
        case 3:
            frame->flags.b0 = ((const struct FaceSpotArgs *)pFrame->m_pNextVariables)->result.b0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PushButtonWithLeftHand_fc);
            return SC_CONTINUE;
        case 4:
            SF.SendCommand(vars->bellObject, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PressButton_fc);
            return SC_CONTINUE;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

void M09_M09_Guardweddingbell_StaticImports(ScriptState *pSS) {
}

void M09_M09_Guardweddingbell_Initialize(void) {
}

void M09_M09_Guardweddingbell_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Guardweddingbell_UnpackStaticResources(ScriptState *pSS) {
}
