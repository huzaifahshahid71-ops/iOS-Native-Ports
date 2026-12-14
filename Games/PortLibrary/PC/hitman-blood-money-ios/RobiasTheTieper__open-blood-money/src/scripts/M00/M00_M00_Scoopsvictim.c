#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M00_M00_SCOOPSVICTIM_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 flags2DC; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 : 7; \
            s8 victimState; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF targetRef; \
    REF importedRef2E4; \
    anim shotAnim; \
    anim tripFrontAnim; \
    REF importedRef2EC; \
    REF importedRef2F0;

typedef struct {
    M00_M00_SCOOPSVICTIM_VARIABLES
} M00_M00_Scoopsvictim_Variables;
typedef char check_m00_m00_scoopsvictim_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Scoopsvictim_Variables) == 0x2f4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_Frame;
typedef char check_m00_m00_scoopsvictim_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[12];
    REF targetRef;
    u8 unknown24[12];
} M00_M00_Scoopsvictim_ShotAndDieState_enter_Frame;
typedef char check_m00_m00_scoopsvictim_shotanddiestate_enter_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Scoopsvictim_ShotAndDieState_enter_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 frameImpact;
    u16 frameShoot;
    u16 frameEnd;
    u8 unknown1A[2];
    REF savedGuard;
} M00_M00_Scoopsvictim_ShotAndDieState_run_Frame;
typedef char check_m00_m00_scoopsvictim_shotanddiestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Scoopsvictim_ShotAndDieState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M00_M00_Scoopsvictim_WalkToSafePointState_run_Frame;
typedef char check_m00_m00_scoopsvictim_walktosafepointstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Scoopsvictim_WalkToSafePointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 endTime;
    s32 moveResult;
    REF savedGuard;
} M00_M00_Scoopsvictim_WalkToWaypointState_run_Frame;
typedef char check_m00_m00_scoopsvictim_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Scoopsvictim_WalkToWaypointState_run_Frame) == 0x20) ? 1 : -1];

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
    REF savedGuard;
} M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Frame;
typedef char check_m00_m00_scoopsvictim_dialoguewithtroopsstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Frame) == 0x20) ? 1 : -1];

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
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;

const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_StandIdleState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_StandIdleState_destroy_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_StandIdleState_run_fc;
const STATECONTROLLER M00_M00_Scoopsvictim_StandIdleState;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_root_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_ShotAndDieState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_ShotAndDieState_destroy_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_ShotAndDieState_run_fc;
const STATECONTROLLER M00_M00_Scoopsvictim_ShotAndDieState;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToSafePointState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToSafePointState_run_fc;
const STATECONTROLLER M00_M00_Scoopsvictim_WalkToSafePointState;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_root_run_fc;
const STATECONTROLLER M00_M00_Scoopsvictim_root;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_RelaxedStandState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_RelaxedStandState_run_fc;
const STATECONTROLLER M00_M00_Scoopsvictim_RelaxedStandState;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToWaypointState_destroy_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToWaypointState_run_fc;
const STATECONTROLLER M00_M00_Scoopsvictim_WalkToWaypointState;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_DialogueWithTroopsState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_DialogueWithTroopsState_run_fc;
const STATECONTROLLER M00_M00_Scoopsvictim_DialogueWithTroopsState;
f32 M00_M00_Scoopsvictim_StandIdleState_enter(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_StandIdleState_destroy(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_StandIdleState_run(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_root_enter(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_ShotAndDieState_enter(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_ShotAndDieState_destroy(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_ShotAndDieState_run(ScriptState *pSS);
void M00_M00_Scoopsvictim_Imports(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_WalkToSafePointState_enter(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_WalkToSafePointState_run(ScriptState *pSS);
void M00_M00_Scoopsvictim_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Scoopsvictim_on_m00_scoopshoot(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M00_M00_Scoopsvictim_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Scoopsvictim_root_run(ScriptState *pSS);
void M00_M00_Scoopsvictim_StaticImports(ScriptState *pSS);
void M00_M00_Scoopsvictim_Initialize(void);
f32 M00_M00_Scoopsvictim_RelaxedStandState_enter(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_RelaxedStandState_run(ScriptState *pSS);
void M00_M00_Scoopsvictim_UnpackResources(ScriptState *pSS);
void M00_M00_Scoopsvictim_UnpackStaticResources(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_WalkToWaypointState_enter(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_WalkToWaypointState_destroy(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_WalkToWaypointState_run(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_DialogueWithTroopsState_enter(ScriptState *pSS);
f32 M00_M00_Scoopsvictim_DialogueWithTroopsState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_M00_Scoopsvictim_functions[] = {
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
    &M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_fc,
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
static const STATECONTROLLER *const M00_M00_Scoopsvictim_virtual_states[] = {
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
    &M00_M00_Scoopsvictim_DialogueWithTroopsState,
    &M00_M00_Scoopsvictim_WalkToWaypointState,
    &M00_M00_Scoopsvictim_ShotAndDieState,
};
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_StandIdleState_enter_fc = { M00_M00_Scoopsvictim_StandIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_StandIdleState_destroy_fc = { M00_M00_Scoopsvictim_StandIdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_StandIdleState_run_fc = { M00_M00_Scoopsvictim_StandIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_root_enter_fc = { M00_M00_Scoopsvictim_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_ShotAndDieState_enter_fc = { M00_M00_Scoopsvictim_ShotAndDieState_enter, sizeof(M00_M00_Scoopsvictim_ShotAndDieState_enter_Frame), SC_LOCALS_SIZE(M00_M00_Scoopsvictim_ShotAndDieState_enter_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_ShotAndDieState_destroy_fc = { M00_M00_Scoopsvictim_ShotAndDieState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_ShotAndDieState_run_fc = { M00_M00_Scoopsvictim_ShotAndDieState_run, sizeof(M00_M00_Scoopsvictim_ShotAndDieState_run_Frame), SC_LOCALS_SIZE(M00_M00_Scoopsvictim_ShotAndDieState_run_Frame, frameImpact), 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToSafePointState_enter_fc = { M00_M00_Scoopsvictim_WalkToSafePointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToSafePointState_run_fc = { M00_M00_Scoopsvictim_WalkToSafePointState_run, sizeof(M00_M00_Scoopsvictim_WalkToSafePointState_run_Frame), SC_LOCALS_SIZE(M00_M00_Scoopsvictim_WalkToSafePointState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_fc = { M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel, sizeof(M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_root_run_fc = { M00_M00_Scoopsvictim_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_RelaxedStandState_enter_fc = { M00_M00_Scoopsvictim_RelaxedStandState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_RelaxedStandState_run_fc = { M00_M00_Scoopsvictim_RelaxedStandState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToWaypointState_enter_fc = { M00_M00_Scoopsvictim_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToWaypointState_destroy_fc = { M00_M00_Scoopsvictim_WalkToWaypointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_WalkToWaypointState_run_fc = { M00_M00_Scoopsvictim_WalkToWaypointState_run, sizeof(M00_M00_Scoopsvictim_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M00_M00_Scoopsvictim_WalkToWaypointState_run_Frame, endTime), 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_DialogueWithTroopsState_enter_fc = { M00_M00_Scoopsvictim_DialogueWithTroopsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Scoopsvictim_DialogueWithTroopsState_run_fc = { M00_M00_Scoopsvictim_DialogueWithTroopsState_run, sizeof(M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Frame), SC_LOCALS_SIZE(M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M00_M00_Scoopsvictim_root = { &M00_M00_Scoopsvictim_root_run_fc, &M00_M00_Scoopsvictim_root_enter_fc, 0, 0, M00_M00_Scoopsvictim_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M00_M00_Scoopsvictim_StandIdleState = { &M00_M00_Scoopsvictim_StandIdleState_run_fc, &M00_M00_Scoopsvictim_StandIdleState_enter_fc, &M00_M00_Scoopsvictim_StandIdleState_destroy_fc, 0, M00_M00_Scoopsvictim_functions, 2, 6, &M00_M00_Scoopsvictim_root, 0 };
const STATECONTROLLER M00_M00_Scoopsvictim_ShotAndDieState = { &M00_M00_Scoopsvictim_ShotAndDieState_run_fc, &M00_M00_Scoopsvictim_ShotAndDieState_enter_fc, &M00_M00_Scoopsvictim_ShotAndDieState_destroy_fc, 0, M00_M00_Scoopsvictim_functions, 2, 6, &M00_M00_Scoopsvictim_root, 0 };
const STATECONTROLLER M00_M00_Scoopsvictim_WalkToSafePointState = { &M00_M00_Scoopsvictim_WalkToSafePointState_run_fc, &M00_M00_Scoopsvictim_WalkToSafePointState_enter_fc, 0, 0, M00_M00_Scoopsvictim_functions, 2, 6, &M00_M00_Scoopsvictim_root, 0 };
const STATECONTROLLER M00_M00_Scoopsvictim_RelaxedStandState = { &M00_M00_Scoopsvictim_RelaxedStandState_run_fc, &M00_M00_Scoopsvictim_RelaxedStandState_enter_fc, 0, 0, M00_M00_Scoopsvictim_functions, 2, 6, &M00_M00_Scoopsvictim_root, 0 };
const STATECONTROLLER M00_M00_Scoopsvictim_WalkToWaypointState = { &M00_M00_Scoopsvictim_WalkToWaypointState_run_fc, &M00_M00_Scoopsvictim_WalkToWaypointState_enter_fc, &M00_M00_Scoopsvictim_WalkToWaypointState_destroy_fc, 0, M00_M00_Scoopsvictim_functions, 2, 6, &M00_M00_Scoopsvictim_root, 0 };
const STATECONTROLLER M00_M00_Scoopsvictim_DialogueWithTroopsState = { &M00_M00_Scoopsvictim_DialogueWithTroopsState_run_fc, &M00_M00_Scoopsvictim_DialogueWithTroopsState_enter_fc, 0, 0, M00_M00_Scoopsvictim_functions, 2, 6, &M00_M00_Scoopsvictim_root, 0 };
static const SCRIPTIMPORT M00_M00_Scoopsvictim_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_M00_Scoopsvictim_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_M00_Scoopsvictim = {
    "M00_M00_Scoopsvictim",
    sizeof(M00_M00_Scoopsvictim_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M00_M00_Scoopsvictim_root,
    &__ob_script_Alllevels_Guard,
    M00_M00_Scoopsvictim_virtual_states,
    M00_M00_Scoopsvictim_ProcessMessage,
    M00_M00_Scoopsvictim_Initialize,
    M00_M00_Scoopsvictim_statics,
    M00_M00_Scoopsvictim_Imports,
    M00_M00_Scoopsvictim_StaticImports,
    M00_M00_Scoopsvictim_UnpackResources,
    M00_M00_Scoopsvictim_UnpackStaticResources,
    M00_M00_Scoopsvictim_properties
};

f32 M00_M00_Scoopsvictim_StandIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 5;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Scoopsvictim_StandIdleState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((volatile M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Scoopsvictim_StandIdleState_run(ScriptState *pSS) {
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

f32 M00_M00_Scoopsvictim_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Scoopsvictim_Variables *pScriptVariables;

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
        pScriptVariables->victimState = 0;
        pScriptVariables->tripFrontAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Push/Trip_Front");
        pScriptVariables->shotAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shot");
        pScriptVariables->idleState = &M00_M00_Scoopsvictim_StandIdleState;
        pScriptVariables->flag2DC_0 = 1;
        pScriptVariables->ignoreDamageChance = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Scoopsvictim_ShotAndDieState_enter(ScriptState *pSS) {
    struct VictimVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *returnState;
        u8 pad_02C[0x2B4];
        REF targetRef;
    };
    struct VictimStateVars {
        v3 direction;
    };
    struct EnterFrame {
        LocalVarEntry header;
        v3 selfPos;
        REF targetRef;
        v3 targetPos;
    };
    struct SetupArgs {
        LocalVarEntry header;
        s32 mode;
    };
    typedef char CheckVictimVars[sizeof(void *) != 4 || sizeof(struct VictimVars) == 0x2E4 ? 1 : -1];
    typedef char CheckEnterFrame[sizeof(void *) != 4 || sizeof(struct EnterFrame) == 0x30 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M00_M00_Scoopsvictim_Variables *vars = pSS->m_pScriptVariables;
    struct VictimStateVars *state = (struct VictimStateVars *)pSS->m_pStateVariables;
    struct EnterFrame *frame = (struct EnterFrame *)pFrame;
    volatile M00_M00_Scoopsvictim_ShotAndDieState_enter_Frame *vframe = (volatile M00_M00_Scoopsvictim_ShotAndDieState_enter_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(struct SetupArgs));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct SetupArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((struct SetupArgs *)pFrame->m_pNextVariables)->mode = 5;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        vars->idleState = &M00_M00_Scoopsvictim_ShotAndDieState;
        ScriptImports.Zgeom__Getposition(&frame->selfPos, pSS->m_rThis);
        frame->targetRef = vars->targetRef;
        ScriptImports.Zgeom__Getposition(&frame->targetPos, vframe->targetRef);
        ScriptImports.Math__Vsub(&state->direction, &frame->selfPos, &frame->targetPos);
        ScriptImports.Math__Vnorm(&state->direction);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Scoopsvictim_ShotAndDieState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Scoopsvictim_ShotAndDieState_run_Children;

f32 M00_M00_Scoopsvictim_ShotAndDieState_run(ScriptState *pSS) {
    struct VictimVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, targetRef) - SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, lastVisualFlags)];
        REF guardRef;
        u8 pad_2E4[SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, shotAnim) - SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, importedRef2E4)];
        anim deathAnim;
    };
    struct VictimStateVars {
        v3 bloodDir;
    };
    struct State2Frame {
        LocalVarEntry header;
        s16 frameImpact;
        s16 frameShoot;
        s16 frameEnd;
        u8 pad_1A[2];
        REF savedGuard;
    };
    struct PlaySegmentArgs {
        LocalVarEntry header;
        s32 mode;
        f32 start;
        f32 speed;
        f32 end;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVictimVars[sizeof(void *) != 4 || sizeof(struct VictimVars) == 0x2EC ? 1 : -1];
    typedef char CheckState2Frame[sizeof(void *) != 4 || sizeof(struct State2Frame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct VictimVars *vars = (struct VictimVars *)pSS->m_pScriptVariables;
    struct VictimStateVars *state = (struct VictimStateVars *)pSS->m_pStateVariables;
    struct State2Frame *frame = (struct State2Frame *)pFrame;
    volatile struct State2Frame *vframe = (volatile struct State2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Scoopsvictim_ShotAndDieState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Scoopsvictim_ShotAndDieState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->savedGuard = vars->guardRef;
        if (ScriptImports.Zactor__Isdead(vframe->savedGuard)) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M00_M00_Scoopsvictim_RelaxedStandState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        volatile struct PlaySegmentArgs *seg;
        frame->frameImpact = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->deathAnim, eMeta_IMPACT_BLOOD_CLOUD);
        frame->frameShoot = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->deathAnim, eMeta_SHOOT_START);
        frame->frameEnd = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->deathAnim, eMeta_END);
        seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->deathAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->start = 1.0f;
        seg->end = (f32)(s16)(*(volatile u16 *)&frame->frameImpact);
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct PlaySegmentArgs *seg;
        ScriptImports.Zhm3Actor__Activatebloodspurt(pSS->m_rThis, 0x11, &state->bloodDir);
        seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->deathAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->start = (f32)((s16)(*(volatile u16 *)&frame->frameImpact) + 1);
        seg->end = (f32)(s16)(*(volatile u16 *)&frame->frameShoot);
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct PlaySegmentArgs *seg;
        ScriptImports.Zhm3Actor__Activatebloodspurt(pSS->m_rThis, 0x16, &state->bloodDir);
        seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->deathAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->start = (f32)((s16)(*(volatile u16 *)&frame->frameShoot) + 1);
        seg->end = (f32)(s16)(*(volatile u16 *)&frame->frameEnd);
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile struct PlaySegmentArgs *seg;
        ScriptImports.Zhm3Actor__Activatebloodspurt(pSS->m_rThis, 7, &state->bloodDir);
        seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->deathAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->start = (f32)((s16)(*(volatile u16 *)&frame->frameEnd) + 1);
        seg->end = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        ScriptImports.Zhm3Actor__Dropbloodstain(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Die(pSS->m_rThis);
    case 7:
    case 8:
wait_loop:
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 1.0f;
    case 10:
        if (ScriptImports.Zactor__Isdead(vframe->savedGuard)) {
            vars->baseFlags.bits.b2 = 0;
        }
        goto wait_loop;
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

void M00_M00_Scoopsvictim_Imports(ScriptState *pSS) {
    M00_M00_Scoopsvictim_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2E4, sizeof(pScriptVariables->importedRef2E4));
    SF.Input(&pScriptVariables->targetRef, sizeof(pScriptVariables->targetRef));
    SF.Input(&pScriptVariables->importedRef2EC, sizeof(pScriptVariables->importedRef2EC));
    SF.Input(&pScriptVariables->importedRef2F0, sizeof(pScriptVariables->importedRef2F0));
}

f32 M00_M00_Scoopsvictim_WalkToSafePointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Scoopsvictim_Variables *pScriptVariables;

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
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M00_M00_Scoopsvictim_WalkToSafePointState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M00_M00_Scoopsvictim_WalkToSafePointState_run_Children;

f32 M00_M00_Scoopsvictim_WalkToSafePointState_run(ScriptState *pSS) {
    struct VictimVars {
        u8 pad_000[SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, importedRef2E4)];
        REF safePoint;
    };
    struct WaitFrame {
        LocalVarEntry header;
        s32 moveResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad_19[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct IdleArgs {
        LocalVarEntry header;
        s32 mode;
    };
    typedef char CheckVictimVars[sizeof(void *) != 4 || sizeof(struct VictimVars) == 0x2E8 ? 1 : -1];
    typedef char CheckMoveToArgs[sizeof(void *) != 4 || sizeof(struct MoveToArgs) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct VictimVars *vars = (const struct VictimVars *)pSS->m_pScriptVariables;
    volatile M00_M00_Scoopsvictim_WalkToSafePointState_run_Frame *vframe = (volatile M00_M00_Scoopsvictim_WalkToSafePointState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Scoopsvictim_WalkToSafePointState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Scoopsvictim_WalkToSafePointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (200.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->safePoint)) {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = vars->safePoint;
            args->followUp = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            vframe->moveResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        }
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M00_M00_Scoopsvictim_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    struct VictimVars {
        u8 pad_000[SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, importedRef2EC)];
        REF guard1;
        REF guard2;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVictimVars[sizeof(void *) != 4 || sizeof(struct VictimVars) == 0x2F4 ? 1 : -1];
    typedef char CheckStateChangeArgs[sizeof(void *) != 4 || sizeof(struct StateChangeArgs) == 0x20 ? 1 : -1];

    const struct VictimVars *vars = (const struct VictimVars *)pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (ScriptImports.Zactor__Isdead(vars->guard1) ||
        ScriptImports.Zactor__Isunconscious(vars->guard1) ||
        ScriptImports.Zactor__Isdead(vars->guard2) ||
        ScriptImports.Zactor__Isunconscious(vars->guard2)) {
        ((struct StateChangeArgs *)frame)->state = &M00_M00_Scoopsvictim_WalkToSafePointState;
        __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
    } else {
        ((struct StateChangeArgs *)frame)->state = &M00_M00_Scoopsvictim_DialogueWithTroopsState;
        __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M00_M00_Scoopsvictim_on_m00_scoopshoot(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_M00_Scoopsvictim_ShotAndDieState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M00_M00_Scoopsvictim_AdjustFinalPerceptionLevel_Frame *)pFrame;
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

void M00_M00_Scoopsvictim_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M00_M00_Scoopsvictim_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_m00_scoopshoot:
        M00_M00_Scoopsvictim_on_m00_scoopshoot(pSS, MSG_m00_scoopshoot, pData);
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

f32 M00_M00_Scoopsvictim_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_M00_Scoopsvictim_root_enter_fc);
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

void M00_M00_Scoopsvictim_StaticImports(ScriptState *pSS) {
}

void M00_M00_Scoopsvictim_Initialize(void) {
}

f32 M00_M00_Scoopsvictim_RelaxedStandState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Scoopsvictim_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->hearingSuppressed = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M00_M00_Scoopsvictim_RelaxedStandState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
start_animation:
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 1:
        goto start_animation;
    case 2:
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1.0f;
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

void M00_M00_Scoopsvictim_UnpackResources(ScriptState *pSS) {
}

void M00_M00_Scoopsvictim_UnpackStaticResources(ScriptState *pSS) {
}

f32 M00_M00_Scoopsvictim_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Scoopsvictim_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M00_M00_Scoopsvictim_WalkToWaypointState;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 350.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 3;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Scoopsvictim_WalkToWaypointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Scoopsvictim_WalkToWaypointState_run_Children;

f32 M00_M00_Scoopsvictim_WalkToWaypointState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct VictimVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, targetRef) - SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, lastVisualFlags)];
        REF guardRef;
        REF safePoint;
    };
    struct State5Frame {
        LocalVarEntry header;
        f32 endTime;
        s32 moveResult;
        REF savedGuard;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVictimVars[sizeof(void *) != 4 || sizeof(struct VictimVars) == 0x2E8 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct VictimVars *vars = (struct VictimVars *)pSS->m_pScriptVariables;
    M00_M00_Scoopsvictim_WalkToWaypointState_run_Frame *frame = (M00_M00_Scoopsvictim_WalkToWaypointState_run_Frame *)pFrame;
    volatile M00_M00_Scoopsvictim_WalkToWaypointState_run_Frame *vframe = (volatile M00_M00_Scoopsvictim_WalkToWaypointState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Scoopsvictim_WalkToWaypointState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Scoopsvictim_WalkToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->savedGuard = vars->guardRef;
        if (ScriptImports.Zactor__Isdead(vframe->savedGuard)) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M00_M00_Scoopsvictim_RelaxedStandState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        if (200.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->safePoint)) {
            volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
            args->target = vars->safePoint;
            args->callback = NULL;
            ((volatile FlagBits8 *)&args->flags)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 3:
            vframe->moveResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        }
        {
            volatile struct PlayAnimArgs *play = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            play->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            play->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 4:
        frame->endTime = ScriptImports.Engine__Gettime() + 360.0f;
    case 5:
    case 6:
wait_loop:
        if (!(vframe->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            pFrame->m_lFunctionIndex = 8;
            return 5.0f;
        }
    case 9:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M00_M00_Scoopsvictim_WalkToSafePointState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
        if (ScriptImports.Zactor__Isdead(vframe->savedGuard)) {
            vars->baseFlags.bits.b2 = 0;
        }
        goto wait_loop;
    case 10:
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

f32 M00_M00_Scoopsvictim_DialogueWithTroopsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Scoopsvictim_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Scoopsvictim_DialogueWithTroopsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Children;

f32 M00_M00_Scoopsvictim_DialogueWithTroopsState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct VictimVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, idleState) - SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, lastVisualFlags)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, targetRef) - SC_MEMBER_OFFSET(M00_M00_Scoopsvictim_Variables, approachSource)];
        REF guardRef;
        REF talkPoint;
    };
    struct State6Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 moveResult;
        REF savedGuard;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct DialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *prefix;
        const char *speakerA;
        const char *speakerB;
        REF partner;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVictimVars[sizeof(void *) != 4 || sizeof(struct VictimVars) == 0x2E8 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct VictimVars *vars = (struct VictimVars *)pSS->m_pScriptVariables;
    struct State6Frame *frame = (struct State6Frame *)pFrame;
    volatile M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Frame *vframe = (volatile M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Scoopsvictim_DialogueWithTroopsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = vars->talkPoint;
        args->callback = NULL;
        ((volatile FlagBits8 *)&args->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF guard = vars->guardRef;
        unsigned char (*isDead)(REF);
        vframe->moveResult = ((const struct MoveToArgs *)pFrame->m_pNextVariables)->result;
        isDead = ScriptImports.Zactor__Isdead;
        vframe->savedGuard = guard;
        if ((*isDead)(vframe->savedGuard) != 0) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M00_M00_Scoopsvictim_RelaxedStandState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 3: {
        volatile struct PlayAnimArgs *play;
        vars->baseFlags.bits.b2 = 1;
        play = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        play->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        play->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4: {
        void (*sendCmd)(REF, ZMSG, void *, REF);
        vars->returnState = &M00_M00_Scoopsvictim_WalkToWaypointState;
        sendCmd = SF.SendScriptCommand;
        (*sendCmd)(vars->guardRef, MSG_m00_scoopshoot, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    }
    case 5: {
        struct DialogArgs *args = (struct DialogArgs *)pFrame->m_pNextVariables;
        struct DialogArgs *reloaded;
        args->prefix = "/M00/Dialogue/SnoopWithTroops/M00_SWT_";
        args->partner = SF.FindScriptStateByRef(vars->guardRef, "alllevels.human");
        reloaded = (struct DialogArgs *)pFrame->m_pNextVariables;
        reloaded->speakerA = "GB";
        reloaded->speakerB = "Snoop";
        ((FlagBits8 *)&reloaded->options)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 6:
        ((volatile FlagBits8 *)&frame->flags)->b0 =
            ((const FlagBits8 *)&((const struct DialogArgs *)pFrame->m_pNextVariables)->result)->b0;
    case 7:
    case 8:
wait_loop:
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 1.0f;
    case 10:
        if (ScriptImports.Zactor__Isdead(vframe->savedGuard)) {
            vars->baseFlags.bits.b2 = 0;
        }
        goto wait_loop;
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
