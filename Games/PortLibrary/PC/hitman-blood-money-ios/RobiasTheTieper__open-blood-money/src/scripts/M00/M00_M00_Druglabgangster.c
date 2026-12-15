#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M00_M00_DRUGLABGANGSTER_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 flags2DC; \
        struct { \
            u8 utilBoxIntact : 1; \
            u8 flag2DC_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 repairDeadline; \
    REF perceptionBox; \
    REF importedRef2E8; \
    REF returnPostWaypoint; \
    REF utilBox; \
    REF repairPoint; \
    s16 animation; \
    anim panicAnim;

typedef struct {
    M00_M00_DRUGLABGANGSTER_VARIABLES
} M00_M00_Druglabgangster_Variables;
typedef char check_m00_m00_druglabgangster_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Druglabgangster_Variables) == 0x2fc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_Frame;
typedef char check_m00_m00_druglabgangster_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
} M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_Frame;
typedef char check_m00_m00_druglabgangster_playblackoutreactionspeech_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_REPORTCORPSEVISIBLE_ARGUMENTS
} M00_M00_Druglabgangster_ReportCorpseVisible_Frame;
typedef char check_m00_m00_druglabgangster_reportcorpsevisible_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Druglabgangster_ReportCorpseVisible_Frame) == 0x18) ? 1 : -1];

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
    s32 speechResult;
    s32 moveResult;
} M00_M00_Druglabgangster_RepairUtilityBoxState_run_Frame;
typedef char check_m00_m00_druglabgangster_repairutilityboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Druglabgangster_RepairUtilityBoxState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M00_M00_Druglabgangster_BlackoutReactionState_run_Frame;
typedef char check_m00_m00_druglabgangster_blackoutreactionstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Druglabgangster_BlackoutReactionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M00_M00_Druglabgangster_ReturnToPostState_run_Frame;
typedef char check_m00_m00_druglabgangster_returntopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Druglabgangster_ReturnToPostState_run_Frame) == 0x18) ? 1 : -1];

extern f32 M00_M00_Druglabgangster_savedStatic0;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M00_M00_Druglabgangster_root_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_fc;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_root_run_fc;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_ReportCorpseVisible_fc;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_RepairUtilityBoxState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_RepairUtilityBoxState_run_fc;
const STATECONTROLLER M00_M00_Druglabgangster_RepairUtilityBoxState;
const STATECONTROLLER M00_M00_Druglabgangster_root;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_BlackoutReactionState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_BlackoutReactionState_run_fc;
const STATECONTROLLER M00_M00_Druglabgangster_BlackoutReactionState;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_ReturnToPostState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_ReturnToPostState_run_fc;
const STATECONTROLLER M00_M00_Druglabgangster_ReturnToPostState;
f32 M00_M00_Druglabgangster_root_enter(ScriptState *pSS);
void M00_M00_Druglabgangster_Imports(ScriptState *pSS);
void M00_M00_Druglabgangster_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Druglabgangster_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Druglabgangster_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Druglabgangster_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M00_M00_Druglabgangster_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Druglabgangster_PlayBlackoutReactionSpeech(ScriptState *pSS);
f32 M00_M00_Druglabgangster_root_run(ScriptState *pSS);
f32 M00_M00_Druglabgangster_ReportCorpseVisible(ScriptState *pSS);
f32 M00_M00_Druglabgangster_RepairUtilityBoxState_enter(ScriptState *pSS);
f32 M00_M00_Druglabgangster_RepairUtilityBoxState_run(ScriptState *pSS);
void M00_M00_Druglabgangster_StaticImports(ScriptState *pSS);
void M00_M00_Druglabgangster_Initialize(void);
f32 M00_M00_Druglabgangster_BlackoutReactionState_enter(ScriptState *pSS);
f32 M00_M00_Druglabgangster_BlackoutReactionState_run(ScriptState *pSS);
void M00_M00_Druglabgangster_UnpackResources(ScriptState *pSS);
void M00_M00_Druglabgangster_UnpackStaticResources(ScriptState *pSS);
f32 M00_M00_Druglabgangster_ReturnToPostState_enter(ScriptState *pSS);
f32 M00_M00_Druglabgangster_ReturnToPostState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_M00_Druglabgangster_functions[] = {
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
    &M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_fc,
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
    &M00_M00_Druglabgangster_ReportCorpseVisible_fc,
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
    VSlot_CopyActorToReference = 50
};
static const STATECONTROLLER *const M00_M00_Druglabgangster_virtual_states[] = {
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
    &M00_M00_Druglabgangster_BlackoutReactionState,
};
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_root_enter_fc = { M00_M00_Druglabgangster_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_fc = { M00_M00_Druglabgangster_AdjustFinalPerceptionLevel, sizeof(M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_fc = { M00_M00_Druglabgangster_PlayBlackoutReactionSpeech, sizeof(M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_Frame), SC_LOCALS_SIZE(M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_Frame, speechRoll), 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_root_run_fc = { M00_M00_Druglabgangster_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_ReportCorpseVisible_fc = { M00_M00_Druglabgangster_ReportCorpseVisible, sizeof(M00_M00_Druglabgangster_ReportCorpseVisible_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_RepairUtilityBoxState_enter_fc = { M00_M00_Druglabgangster_RepairUtilityBoxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_RepairUtilityBoxState_run_fc = { M00_M00_Druglabgangster_RepairUtilityBoxState_run, sizeof(M00_M00_Druglabgangster_RepairUtilityBoxState_run_Frame), SC_LOCALS_SIZE(M00_M00_Druglabgangster_RepairUtilityBoxState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_BlackoutReactionState_enter_fc = { M00_M00_Druglabgangster_BlackoutReactionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_BlackoutReactionState_run_fc = { M00_M00_Druglabgangster_BlackoutReactionState_run, sizeof(M00_M00_Druglabgangster_BlackoutReactionState_run_Frame), SC_LOCALS_SIZE(M00_M00_Druglabgangster_BlackoutReactionState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_ReturnToPostState_enter_fc = { M00_M00_Druglabgangster_ReturnToPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Druglabgangster_ReturnToPostState_run_fc = { M00_M00_Druglabgangster_ReturnToPostState_run, sizeof(M00_M00_Druglabgangster_ReturnToPostState_run_Frame), SC_LOCALS_SIZE(M00_M00_Druglabgangster_ReturnToPostState_run_Frame, walkToWaypointResult), 0 };
const STATECONTROLLER M00_M00_Druglabgangster_root = { &M00_M00_Druglabgangster_root_run_fc, &M00_M00_Druglabgangster_root_enter_fc, 0, 0, M00_M00_Druglabgangster_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M00_M00_Druglabgangster_RepairUtilityBoxState = { &M00_M00_Druglabgangster_RepairUtilityBoxState_run_fc, &M00_M00_Druglabgangster_RepairUtilityBoxState_enter_fc, 0, 0, M00_M00_Druglabgangster_functions, 2, 6, &M00_M00_Druglabgangster_root, 0 };
const STATECONTROLLER M00_M00_Druglabgangster_BlackoutReactionState = { &M00_M00_Druglabgangster_BlackoutReactionState_run_fc, &M00_M00_Druglabgangster_BlackoutReactionState_enter_fc, 0, 0, M00_M00_Druglabgangster_functions, 2, 6, &M00_M00_Druglabgangster_root, 0 };
const STATECONTROLLER M00_M00_Druglabgangster_ReturnToPostState = { &M00_M00_Druglabgangster_ReturnToPostState_run_fc, &M00_M00_Druglabgangster_ReturnToPostState_enter_fc, 0, 0, M00_M00_Druglabgangster_functions, 2, 6, &M00_M00_Druglabgangster_root, 0 };
static const SCRIPTIMPORT M00_M00_Druglabgangster_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_M00_Druglabgangster_statics[] = { { SGST_RAW, sizeof(M00_M00_Druglabgangster_savedStatic0), &M00_M00_Druglabgangster_savedStatic0 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_M00_Druglabgangster = {
    "M00_M00_Druglabgangster",
    sizeof(M00_M00_Druglabgangster_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M00_M00_Druglabgangster_root,
    &__ob_script_Alllevels_Guard,
    M00_M00_Druglabgangster_virtual_states,
    M00_M00_Druglabgangster_ProcessMessage,
    M00_M00_Druglabgangster_Initialize,
    M00_M00_Druglabgangster_statics,
    M00_M00_Druglabgangster_Imports,
    M00_M00_Druglabgangster_StaticImports,
    M00_M00_Druglabgangster_UnpackResources,
    M00_M00_Druglabgangster_UnpackStaticResources,
    M00_M00_Druglabgangster_properties
};

f32 M00_M00_Druglabgangster_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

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
        pScriptVariables->panicAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Panic");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Tumble_InDark");
        pScriptVariables->idleState = &M00_M00_Druglabgangster_ReturnToPostState;
        pScriptVariables->animation = anim;
        pScriptVariables->utilBoxIntact = 1;
        pScriptVariables->repairDeadline = 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_M00_Druglabgangster_Imports(ScriptState *pSS) {
    u8 importedValue;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->utilBox, sizeof(pScriptVariables->utilBox));
    SF.Input(&pScriptVariables->repairPoint, sizeof(pScriptVariables->repairPoint));
    SF.Input(&pScriptVariables->returnPostWaypoint, sizeof(pScriptVariables->returnPostWaypoint));
    SF.Input(&pScriptVariables->importedRef2E8, sizeof(pScriptVariables->importedRef2E8));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag2DC_1 = importedValue;
    SF.Input(&pScriptVariables->perceptionBox, sizeof(pScriptVariables->perceptionBox));
}

void M00_M00_Druglabgangster_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->utilBoxIntact = 0;
    ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 100.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, 150.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    if (pScriptVariables->utilBox != 0) {
        pScriptVariables->repairDeadline = (f32)(ScriptImports.Engine__Gettime() + 30.0f);
    }
    pScriptVariables->idleState = &M00_M00_Druglabgangster_BlackoutReactionState;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M00_M00_Druglabgangster_BlackoutReactionState;
        __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M00_M00_Druglabgangster_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptPerception *payload = pData;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (((u32)pScriptVariables->perception.level >= eInterestlevel_Suspicious) || (ScriptImports.Scene__Isposinsidebox(pScriptVariables->perceptionBox, &payload->pos) == 0)) {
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

void M00_M00_Druglabgangster_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->utilBoxIntact = 1;
    ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    if (pScriptVariables->utilBox == 0) {
        pScriptVariables->idleState = &M00_M00_Druglabgangster_ReturnToPostState;
        if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M00_M00_Druglabgangster_ReturnToPostState;
            __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

f32 M00_M00_Druglabgangster_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M00_M00_Druglabgangster_AdjustFinalPerceptionLevel_Frame *)pFrame;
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

void M00_M00_Druglabgangster_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_breakutilbox:
        M00_M00_Druglabgangster_on_breakutilbox(pSS, msg, pData);
        return;
    case MSG_perception:
        M00_M00_Druglabgangster_on_perception(pSS, msg, pData);
        return;
    case MSG_utilboxrepaired:
        M00_M00_Druglabgangster_on_utilboxrepaired(pSS, msg, pData);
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

f32 M00_M00_Druglabgangster_PlayBlackoutReactionSpeech(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_Frame *frame = (M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_Frame *)pFrame;
    const volatile M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_Frame *saved = frame;
    f32 *const nextReactionTime = &M00_M00_Druglabgangster_savedStatic0;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (*nextReactionTime < ScriptImports.Engine__Gettime()) {
            *nextReactionTime = ScriptImports.Engine__Gettime() + 7.0f;
            frame->speechRoll = ScriptImports.Engine__Random() * 3.0f;
            if (saved->speechRoll < 2.0f) {
                if (saved->speechRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M00/Oneliners/BlackoutReactionInitial/M00_BRI_01GB");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M00/Oneliners/BlackoutReactionInitial/M00_BRI_02GB");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M00/Oneliners/BlackoutReactionInitial/M00_BRI_03GB");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M00_M00_Druglabgangster_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_M00_Druglabgangster_root_enter_fc);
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

f32 M00_M00_Druglabgangster_ReportCorpseVisible(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M00_M00_Druglabgangster_ReportCorpseVisible_Frame *frame;
    f32 result;
    s32 resume;
    u32 self;
    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Druglabgangster_ReportCorpseVisible_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(*(volatile u32 *)&frame->body, MSG_revive, &messageData, self);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

f32 M00_M00_Druglabgangster_RepairUtilityBoxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Druglabgangster_RepairUtilityBoxState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    ScriptSendPerceptionFrame SendPerception;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Druglabgangster_RepairUtilityBoxState_run_Children;

f32 M00_M00_Druglabgangster_RepairUtilityBoxState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum RepairState { REPAIR_STATE_IDLE = 0,
        REPAIR_STATE_REPAIRING = 4 };
    struct DruglabVars {
        u8 pad_000[SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, perception.level) - SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, approachSource)];
        enum RepairState repairState;
        u8 pad_06C[SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, flags2DC) - SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, perception.dress)];
        ScriptFlagWord flags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, utilBox) - SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, repairDeadline)];
        REF utilBox;
        REF repairPoint;
    };
    struct State1Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 speechResult;
        s32 moveResult;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *resource;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct BoolArg {
        LocalVarEntry header;
        u8 flag;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        REF target;
    };
    struct AlertArgs {
        LocalVarEntry header;
        REF target;
        s32 info;
        sptr level;
        sptr type;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckDruglabVars[sizeof(void *) != 4 || sizeof(struct DruglabVars) == 0x2F8 ? 1 : -1];

    u16 allocSize = sizeof(M00_M00_Druglabgangster_RepairUtilityBoxState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct DruglabVars *vars = (struct DruglabVars *)pSS->m_pScriptVariables;
    struct State1Frame *frame = (struct State1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 need = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        LocalVarEntry *next;
        if (allocSize < need) {
            allocSize = need;
        }
        next = SF.Alloc(allocSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = allocSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct PlayAnimArgs *play = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        play->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        play->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->resource =
            "/M00/Oneliners/BlackoutReactionInitial/M00_BRI_07GB";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        ((volatile struct State1Frame *)frame)->speechResult = ((const struct PlaySpeechArgs *)args)->result;
        args->target = vars->repairPoint;
        args->callback = NULL;
        ((volatile FlagBits8 *)&args->flags)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 4: {
        struct BoolArg *args = (struct BoolArg *)pFrame->m_pNextVariables;
        frame->moveResult = ((const struct MoveToArgs *)args)->result;
        ((FlagBits8 *)&args->flag)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = vars->repairPoint;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 6:
        ((volatile FlagBits8 *)&frame->flags)->b0 =
            ((const FlagBits8 *)&((const struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 150.0f) {
            volatile struct AlertArgs *args = (volatile struct AlertArgs *)pFrame->m_pNextVariables;
            args->type = 6;
            args->level = 3;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            args->info = 0;
            __ob_rt_call(pSS, pFrame, 7, &SendPerception_fc);
            return SC_CONTINUE;
        }
    case 7: {
        volatile struct PlayAnimArgs *play = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        play->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        ((volatile struct PlayAnimArgs *)pFrame->m_pNextVariables)->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        vars->repairState = REPAIR_STATE_REPAIRING;
        ScriptImports.Zhm3Actor__Repairutilbox(pSS->m_rThis, vars->utilBox);
    case 9:
        if (!vars->flags.bits.b0 && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 9;
            return SC_YIELD;
        }
        vars->returnState = &M00_M00_Druglabgangster_ReturnToPostState;
        vars->repairState = REPAIR_STATE_IDLE;
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M00_M00_Druglabgangster_ReturnToPostState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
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

void M00_M00_Druglabgangster_StaticImports(ScriptState *pSS) {
}

void M00_M00_Druglabgangster_Initialize(void) {
    M00_M00_Druglabgangster_savedStatic0 = 0.0f;
}

f32 M00_M00_Druglabgangster_BlackoutReactionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Druglabgangster_BlackoutReactionState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_Frame M00_M00_Druglabgangster_PlayBlackoutReactionSpeech;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Druglabgangster_BlackoutReactionState_run_Children;

f32 M00_M00_Druglabgangster_BlackoutReactionState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DruglabVars {
        u8 pad_000[SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, flags2DC)];
        ScriptFlagWord flags;
        f32 timeoutTime;
        u8 pad_2E4[SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, importedRef2E8) - SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, perceptionBox)];
        REF guardPoint;
        u8 pad_2EC[SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, utilBox) - SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, returnPostWaypoint)];
        REF utilBox;
        u8 pad_2F4[SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, animation) - SC_MEMBER_OFFSET(M00_M00_Druglabgangster_Variables, repairPoint)];
        anim standAnim;
    };
    struct State2Frame {
        LocalVarEntry header;
        s32 moveResult;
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
    struct BoolArg {
        LocalVarEntry header;
        u8 flag;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckDruglabVars[sizeof(void *) != 4 || sizeof(struct DruglabVars) == 0x2FC ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct DruglabVars *vars = (const struct DruglabVars *)pSS->m_pScriptVariables;
    struct State2Frame *frame = (struct State2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Druglabgangster_BlackoutReactionState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Druglabgangster_BlackoutReactionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (100.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->guardPoint)) {
            volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
            args->target = vars->guardPoint;
            args->callback = NULL;
            ((volatile FlagBits8 *)&args->flags)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            ((volatile struct State2Frame *)frame)->moveResult = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        }
        if (vars->flags.bits.b1) {
            volatile struct PlayAnimArgs *play = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            play->clip = vars->standAnim;
            play->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        } else {
            ((FlagBits8 *)&((struct BoolArg *)pFrame->m_pNextVariables)->flag)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile struct PlayAnimArgs *play = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        play->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
        play->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 5:
    case 6:
    case 7:
    case 10:
        if (vars->utilBox != 0 && vars->timeoutTime <= ScriptImports.Engine__Gettime()) {
            goto check_utilbox;
        }
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            if (95.0f < ScriptImports.Engine__Random() * 100.0f) {
                __ob_rt_call(pSS, pFrame, 9, &M00_M00_Druglabgangster_PlayBlackoutReactionSpeech_fc);
                return SC_CONTINUE;
            }
        }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 1.0f;
    case 11:
check_utilbox:
        if (vars->utilBox != 0) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M00_M00_Druglabgangster_RepairUtilityBoxState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 12:
            goto restart_12;
        } else {
            pFrame->m_lFunctionIndex = 13;
            return 3.0f;
        case 13:
            goto restart_13;
        }
restart_12:
restart_13:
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

void M00_M00_Druglabgangster_UnpackResources(ScriptState *pSS) {
}

void M00_M00_Druglabgangster_UnpackStaticResources(ScriptState *pSS) {
}

f32 M00_M00_Druglabgangster_ReturnToPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Druglabgangster_ReturnToPostState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M00_M00_Druglabgangster_ReturnToPostState_run_Children;

f32 M00_M00_Druglabgangster_ReturnToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Druglabgangster_ReturnToPostState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M00_M00_Druglabgangster_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Druglabgangster_ReturnToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Druglabgangster_ReturnToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Druglabgangster_ReturnToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->returnPostWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next2)->duration = 0;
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
