#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Cameraguard.h"
#include "module-support.h"
#include "Alllevels/Guard.h"

enum {
    AlienUseableTryReserveOffset = 0,
    AlienUseableUseObjectOffset = 0x18
};

#define M04_M04_METALDOORGUARD_VARIABLES \
    ALLLEVELS_CAMERAGUARD_VARIABLES \
    union { \
        u32 mask; \
        struct { \
            u8 commentOnTheft : 1; \
            u8 flag300_1 : 1; \
            u8 flag300_2 : 1; \
            u8 narrowedVision : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    anim grumble; \
    anim scratchHead; \
    anim shrugShoulder; \
    u8 unknown30A[2]; \
    REF utilBox; \
    REF usePointObj; \
    REF utilBoxSpot; \
    REF keycard;

typedef struct {
    M04_M04_METALDOORGUARD_VARIABLES
} M04_M04_Metaldoorguard_Variables;
typedef char check_m04_m04_metaldoorguard_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Metaldoorguard_Variables) == 0x31c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M04_M04_Metaldoorguard_F118_Frame;
typedef char check_m04_m04_metaldoorguard_f118_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Metaldoorguard_F118_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 duration;
    f32 startTime;
    f32 roll;
} M04_M04_Metaldoorguard_PlayIdleAnimation_Frame;
typedef char check_m04_m04_metaldoorguard_playidleanimation_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Metaldoorguard_PlayIdleAnimation_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[7];
} M04_M04_Metaldoorguard_MoveToObjectState_run_Frame;
typedef char check_m04_m04_metaldoorguard_movetoobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Metaldoorguard_MoveToObjectState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 interactionResult;
} M04_M04_Metaldoorguard_RepairUtilBoxState_run_Frame;
typedef char check_m04_m04_metaldoorguard_repairutilboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Metaldoorguard_RepairUtilBoxState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_DisableUpperBodyHoldAnimations_fc;
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_OnStandUp_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Cameraguard;
extern const STATECONTROLLER Alllevels_Cameraguard_root;
extern const STATECONTROLLER Alllevels_Cameraguard_MonitorCameraState;
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_PlayStandAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Cameraguard_Imports(ScriptState *pSS);
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_MoveToObjectState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_MoveToObjectState_run_fc;
const STATECONTROLLER M04_M04_Metaldoorguard_MoveToObjectState;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_F118_fc;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_PlayIdleAnimation_fc;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_root_run_fc;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_RepairUtilBoxState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_RepairUtilBoxState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_RepairUtilBoxState_run_fc;
const STATECONTROLLER M04_M04_Metaldoorguard_RepairUtilBoxState;
const STATECONTROLLER M04_M04_Metaldoorguard_root;
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_PlaySeatedAnimation_fc;
f32 M04_M04_Metaldoorguard_root_enter(ScriptState *pSS);
f32 M04_M04_Metaldoorguard_MoveToObjectState_enter(ScriptState *pSS);
f32 M04_M04_Metaldoorguard_MoveToObjectState_run(ScriptState *pSS);
void M04_M04_Metaldoorguard_Imports(ScriptState *pSS);
void M04_M04_Metaldoorguard_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Metaldoorguard_on_m04_hitmanpickedupkeycard(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Metaldoorguard_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Metaldoorguard_F118(ScriptState *pSS);
f32 M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations(ScriptState *pSS);
void M04_M04_Metaldoorguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Metaldoorguard_PlayIdleAnimation(ScriptState *pSS);
f32 M04_M04_Metaldoorguard_root_run(ScriptState *pSS);
f32 M04_M04_Metaldoorguard_RepairUtilBoxState_enter(ScriptState *pSS);
f32 M04_M04_Metaldoorguard_RepairUtilBoxState_destroy(ScriptState *pSS);
f32 M04_M04_Metaldoorguard_RepairUtilBoxState_run(ScriptState *pSS);
void M04_M04_Metaldoorguard_StaticImports(ScriptState *pSS);
void M04_M04_Metaldoorguard_Initialize(void);
f32 M04_M04_Metaldoorguard_PlaySeatedAnimation(ScriptState *pSS);
void M04_M04_Metaldoorguard_UnpackResources(ScriptState *pSS);
void M04_M04_Metaldoorguard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Metaldoorguard_functions[] = {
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
    &M04_M04_Metaldoorguard_F118_fc,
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
    &M04_M04_Metaldoorguard_PlaySeatedAnimation_fc,
    &M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations_fc,
    &Alllevels_Cameraguard_OnStandUp_fc,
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
    &Alllevels_Cameraguard_PlayStandAnimation_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M04_M04_Metaldoorguard_virtual_states[] = {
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
    &Alllevels_Cameraguard_MonitorCameraState,
    &M04_M04_Metaldoorguard_RepairUtilBoxState,
};
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_root_enter_fc = { M04_M04_Metaldoorguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_MoveToObjectState_enter_fc = { M04_M04_Metaldoorguard_MoveToObjectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_MoveToObjectState_run_fc = { M04_M04_Metaldoorguard_MoveToObjectState_run, sizeof(M04_M04_Metaldoorguard_MoveToObjectState_run_Frame), SC_LOCALS_SIZE(M04_M04_Metaldoorguard_MoveToObjectState_run_Frame, flags), 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_F118_fc = { M04_M04_Metaldoorguard_F118, sizeof(M04_M04_Metaldoorguard_F118_Frame), SC_LOCALS_SIZE(M04_M04_Metaldoorguard_F118_Frame, roll), 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations_fc = { M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_PlayIdleAnimation_fc = { M04_M04_Metaldoorguard_PlayIdleAnimation, sizeof(M04_M04_Metaldoorguard_PlayIdleAnimation_Frame), SC_LOCALS_SIZE(M04_M04_Metaldoorguard_PlayIdleAnimation_Frame, startTime), 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_root_run_fc = { M04_M04_Metaldoorguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_RepairUtilBoxState_enter_fc = { M04_M04_Metaldoorguard_RepairUtilBoxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_RepairUtilBoxState_destroy_fc = { M04_M04_Metaldoorguard_RepairUtilBoxState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_RepairUtilBoxState_run_fc = { M04_M04_Metaldoorguard_RepairUtilBoxState_run, sizeof(M04_M04_Metaldoorguard_RepairUtilBoxState_run_Frame), SC_LOCALS_SIZE(M04_M04_Metaldoorguard_RepairUtilBoxState_run_Frame, interactionResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Metaldoorguard_PlaySeatedAnimation_fc = { M04_M04_Metaldoorguard_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M04_M04_Metaldoorguard_root = { &M04_M04_Metaldoorguard_root_run_fc, &M04_M04_Metaldoorguard_root_enter_fc, 0, 0, M04_M04_Metaldoorguard_functions, 1, 7, &Alllevels_Cameraguard_root, 0 };
const STATECONTROLLER M04_M04_Metaldoorguard_MoveToObjectState = { &M04_M04_Metaldoorguard_MoveToObjectState_run_fc, &M04_M04_Metaldoorguard_MoveToObjectState_enter_fc, 0, 0, M04_M04_Metaldoorguard_functions, 2, 7, &M04_M04_Metaldoorguard_root, 0 };
const STATECONTROLLER M04_M04_Metaldoorguard_RepairUtilBoxState = { &M04_M04_Metaldoorguard_RepairUtilBoxState_run_fc, &M04_M04_Metaldoorguard_RepairUtilBoxState_enter_fc, &M04_M04_Metaldoorguard_RepairUtilBoxState_destroy_fc, 0, M04_M04_Metaldoorguard_functions, 2, 7, &M04_M04_Metaldoorguard_root, 0 };
static const SCRIPTIMPORT M04_M04_Metaldoorguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Metaldoorguard_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    u32 useableScriptRef;
    u8 unknown4[56];
} M04_M04_Metaldoorguard_MoveToObjectState_Variables;
typedef char check_m04_m04_metaldoorguard_movetoobjectstate_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Metaldoorguard_MoveToObjectState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M04_M04_Metaldoorguard_MoveToObjectState_Variables moveToObjectState;
    Alllevels_Guard_StateVariables inherited;
} M04_M04_Metaldoorguard_StateVariables;

const SCRIPTCREATOR __ob_script_M04_M04_Metaldoorguard = {
    "M04_M04_Metaldoorguard",
    sizeof(M04_M04_Metaldoorguard_Variables),
    sizeof(M04_M04_Metaldoorguard_StateVariables),
    &M04_M04_Metaldoorguard_root,
    &__ob_script_Alllevels_Cameraguard,
    M04_M04_Metaldoorguard_virtual_states,
    M04_M04_Metaldoorguard_ProcessMessage,
    M04_M04_Metaldoorguard_Initialize,
    M04_M04_Metaldoorguard_statics,
    M04_M04_Metaldoorguard_Imports,
    M04_M04_Metaldoorguard_StaticImports,
    M04_M04_Metaldoorguard_UnpackResources,
    M04_M04_Metaldoorguard_UnpackStaticResources,
    M04_M04_Metaldoorguard_properties
};


f32 M04_M04_Metaldoorguard_root_enter(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(LocalVarEntry);
    u32 inputSize;
    M04_M04_Metaldoorguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Cameraguard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->commentOnTheft = 0;
        pScriptVariables->flag300_1 = 0;
        pScriptVariables->narrowedVision = 0;
        pScriptVariables->flag300_2 = 1;
        pScriptVariables->grumble = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Grumble");
        pScriptVariables->scratchHead = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        pScriptVariables->shrugShoulder = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Shrug_Shoulder");
        ((s16 *)&pScriptVariables->mask)[1] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/GetUpFront");
        pScriptVariables->idleState = &M04_M04_Metaldoorguard_MoveToObjectState;
        pScriptVariables->commentOnTheft = 0;
        pScriptVariables->flag300_1 = 0;
        pScriptVariables->flag300_2 = 1;
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 3, virtualFunction);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Metaldoorguard_MoveToObjectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Metaldoorguard_Variables *pScriptVariables;
    M04_M04_Metaldoorguard_MoveToObjectState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->useableScriptRef = 0;
        pScriptVariables->idleState = &M04_M04_Metaldoorguard_MoveToObjectState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Metaldoorguard_MoveToObjectState_run_Children;

f32 M04_M04_Metaldoorguard_MoveToObjectState_run(ScriptState *pSS) {
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct MetalDoorGuardVars {
        u8 pad_000[0x300];
        u32 flags;
        u8 pad_304[0xC];
        REF usePointObj;
    };
    struct MetalDoorStateVars {
        u32 useableScriptRef;
    };
    struct MetalDoorFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult moveResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct LockUseableArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        u32 actorScriptRef;
    };
    struct RunUseableArgs {
        LocalVarEntry header;
        u32 actorScriptRef;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct MetalDoorGuardVars) == 0x314 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct MetalDoorFrame) == 0x1C ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Metaldoorguard_MoveToObjectState_run_Children);
    const FUNCTIONCONTROLLER *fc;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Metaldoorguard_Variables *vars = pSS->m_pScriptVariables;
    M04_M04_Metaldoorguard_MoveToObjectState_Variables *stateVars = pSS->m_pStateVariables;
    struct MetalDoorFrame *frame = (struct MetalDoorFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars;
        if (stateVars->useableScriptRef != 0) {
            u16 slotSize = SF.GetAlienVirtualTableEntry(stateVars->useableScriptRef, AlienUseableTryReserveOffset)->m_lInputSize;
            if (frameSize < slotSize) {
                frameSize = slotSize;
            }
        }
        if (stateVars->useableScriptRef != 0) {
            u16 slotSize = SF.GetAlienVirtualTableEntry(stateVars->useableScriptRef, AlienUseableUseObjectOffset)->m_lInputSize;
            if (frameSize < slotSize) {
                frameSize = slotSize;
            }
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->mask & 4U) {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            move->target = vars->usePointObj;
            move->followUp = NULL;
            move->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M04_M04_Metaldoorguard_RepairUtilBoxState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        struct LockUseableArgs *lockArgs;
        u32 useableRef;
        frame->moveResult = ((enum MoveResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        useableRef = SF.FindScriptStateByRef(vars->usePointObj, "alllevels.useable.useable_object");
        stateVars->useableScriptRef = useableRef;
        fc = SF.GetAlienVirtualTableEntry(useableRef, AlienUseableTryReserveOffset);
        if (stateVars->useableScriptRef != 0) {
            u16 req = fc->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < req) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, req);
            }
        }
        lockArgs = (struct LockUseableArgs *)pFrame->m_pNextVariables;
        lockArgs->actorScriptRef = SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
        return __ob_rt_alien_call(pSS, stateVars->useableScriptRef, pFrame, 3, fc);
    }
    case 3: {
        struct RunUseableArgs *runArgs;
        frame->flags = (frame->flags & 0xFEU) | (((volatile struct LockUseableArgs *)pFrame->m_pNextVariables)->result & 1U);
        fc = SF.GetAlienVirtualTableEntry(stateVars->useableScriptRef, AlienUseableUseObjectOffset);
        if (stateVars->useableScriptRef != 0) {
            u16 req = fc->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < req) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, req);
            }
        }
        runArgs = (struct RunUseableArgs *)pFrame->m_pNextVariables;
        runArgs->actorScriptRef = SF.GetRootScriptStateRef();
        return __ob_rt_alien_call(pSS, stateVars->useableScriptRef, pFrame, 4, fc);
    }
    case 4:
        goto done4;
    case 5:
    default:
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

void M04_M04_Metaldoorguard_Imports(ScriptState *pSS) {
    M04_M04_Metaldoorguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Cameraguard_Imports(pSS);
    SF.Input(&pScriptVariables->utilBoxSpot, sizeof(pScriptVariables->utilBoxSpot));
    SF.Input(&pScriptVariables->usePointObj, sizeof(pScriptVariables->usePointObj));
    SF.Input(&pScriptVariables->keycard, sizeof(pScriptVariables->keycard));
}

void M04_M04_Metaldoorguard_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_breakutilbox_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 mask;
    M04_M04_Metaldoorguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    mask = pScriptVariables->mask;
    pScriptVariables->mask = mask & ~4;
    pScriptVariables->utilBox = payload->utilityBox;
    if (mask & 8) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Metaldoorguard_RepairUtilBoxState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M04_M04_Metaldoorguard_on_m04_hitmanpickedupkeycard(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { CommentOnTheft = 1,
        SawKeycardTheft = 2 };
    M04_M04_Metaldoorguard_Variables *variables = pSS->m_pScriptVariables;
    const REF *pickedUpKeycard = pData;
    Alllevels_Human_MakeActorVisible_Frame *frame = SF.Alloc(sizeof(Alllevels_Human_MakeActorVisible_Frame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (*pickedUpKeycard == variables->keycard && ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
        if (!(variables->mask & SawKeycardTheft)) {
            variables->mask |= SawKeycardTheft | CommentOnTheft;
            frame->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, &frame->header, 2, &Alllevels_Human_MakeActorVisible_fc);
        }
    }
    SF.Free(frame);
}

void M04_M04_Metaldoorguard_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Metaldoorguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->flag300_2 = 1;
}

f32 M04_M04_Metaldoorguard_F118(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(LocalVarEntry),
        CommentOnTheft = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Metaldoorguard_F118_Frame *frame = (M04_M04_Metaldoorguard_F118_Frame *)pFrame;
    const volatile M04_M04_Metaldoorguard_F118_Frame *vframe = (const volatile M04_M04_Metaldoorguard_F118_Frame *)pFrame;
    M04_M04_Metaldoorguard_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (variables->mask & CommentOnTheft) {
            variables->commentOnTheft = 0;
            frame->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.66f) {
                if (vframe->roll < 0.33f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male01/All_G_G_E_HMSI_M1_01G");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male01/All_G_G_E_HMSI_M1_02G");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male01/All_G_G_E_HMSI_M1_03G");
            }
            break;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_F118_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M04_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations_Children;

f32 M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Metaldoorguard_DisableUpperBodyHoldAnimations_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Cameraguard_DisableUpperBodyHoldAnimations_fc);
        return SC_CONTINUE;
    case 2:
        ((M04_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Metaldoorguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_breakutilbox:
        M04_M04_Metaldoorguard_on_breakutilbox(pSS, msg, pData);
        return;
    case MSG_m04_hitmanpickedupkeycard:
        M04_M04_Metaldoorguard_on_m04_hitmanpickedupkeycard(pSS, msg, pData);
        return;
    case MSG_utilboxrepaired:
        M04_M04_Metaldoorguard_on_utilboxrepaired(pSS, msg, pData);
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

f32 M04_M04_Metaldoorguard_PlayIdleAnimation(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame),
        PlayOnce = 1,
        FinishIdle = 9 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M04_M04_Metaldoorguard_Variables *variables = pSS->m_pScriptVariables;
    M04_M04_Metaldoorguard_PlayIdleAnimation_Frame *frame = (M04_M04_Metaldoorguard_PlayIdleAnimation_Frame *)pFrame;
    const volatile M04_M04_Metaldoorguard_PlayIdleAnimation_Frame *liveFrame = (const volatile M04_M04_Metaldoorguard_PlayIdleAnimation_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = FinishIdle;
    }
    case 1:
        frame->startTime = ScriptImports.Engine__Gettime();
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
        if (!(ScriptImports.Engine__Gettime() >= liveFrame->startTime + liveFrame->duration)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            frame->roll = ScriptImports.Engine__Random();
            if (liveFrame->roll < 0.9f) {
                if (liveFrame->roll < 0.5f) {
                    {
                        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = variables->grumble;
                        args->playbackMode = PlayOnce;
                    }
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                } else {
                    {
                        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = variables->scratchHead;
                        args->playbackMode = PlayOnce;
                    }
                    __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
            } else {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->shrugShoulder;
                    args->playbackMode = PlayOnce;
                }
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        } else {
        case 8:
            if (__ob_rt_check_timeout(pSS, FinishIdle)) {
                return 0.0f;
            }
        case FinishIdle:
            frame->startTime = 0.0f;
            pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
            break;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Metaldoorguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Metaldoorguard_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Metaldoorguard_MoveToObjectState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 M04_M04_Metaldoorguard_RepairUtilBoxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Metaldoorguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M04_M04_Metaldoorguard_RepairUtilBoxState;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Metaldoorguard_RepairUtilBoxState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M04_M04_Metaldoorguard_PlayIdleAnimation_Frame M04_M04_Metaldoorguard_PlayIdleAnimation;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Metaldoorguard_RepairUtilBoxState_run_Children;

f32 M04_M04_Metaldoorguard_RepairUtilBoxState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M04_M04_Metaldoorguard_RepairUtilBoxState_run_Children),
        UtilBoxWorking = 4 };
    const f32 waitForEvent = SC_YIELD;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M04_M04_Metaldoorguard_RepairUtilBoxState_run_Frame *vframe = (volatile M04_M04_Metaldoorguard_RepairUtilBoxState_run_Frame *)pFrame;
    M04_M04_Metaldoorguard_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (150.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->utilBoxSpot)) {
            ((volatile M04_M04_Metaldoorguard_PlayIdleAnimation_Frame *)pFrame->m_pNextVariables)->duration = 5.0f;
            __ob_rt_call(pSS, pFrame, 2, &M04_M04_Metaldoorguard_PlayIdleAnimation_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *interaction = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        interaction->target = variables->utilBoxSpot;
        interaction->followUp = NULL;
        interaction->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->interactionResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M04_M04_Metaldoorguard_PlayIdleAnimation_Frame *)pFrame->m_pNextVariables)->duration = 7.0f;
        __ob_rt_call(pSS, pFrame, 4, &M04_M04_Metaldoorguard_PlayIdleAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ScriptImports.Zhm3Actor__Repairutilbox(pSS->m_rThis, variables->utilBox);
    case 5:
        if (!(variables->mask & UtilBoxWorking) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 5;
            return waitForEvent;
        }
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Metaldoorguard_MoveToObjectState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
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

void M04_M04_Metaldoorguard_StaticImports(ScriptState *pSS) {
}

void M04_M04_Metaldoorguard_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    LocalVarEntry header;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Metaldoorguard_PlaySeatedAnimation_Children;

f32 M04_M04_Metaldoorguard_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        anim clip;
    } UpperBodyAnimationArguments;
    enum { ChildFrameSize = sizeof(M04_M04_Metaldoorguard_PlaySeatedAnimation_Children),
        UtilBoxWorking = 4,
        PlayOnce = 1,
        RestoreVision = 10 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Metaldoorguard_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = RestoreVision;
    }
    case 1:
        variables->narrowedVision = 1;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis,
            Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, 150.0f,
            Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, 150.0f);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    case 2:
    case 3:
    case 8:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        if (ScriptImports.Zhm3Actor__Isanimubanim(pSS->m_rThis, variables->seatedClip)) {
            volatile UpperBodyAnimationArguments *upperBody = (volatile UpperBodyAnimationArguments *)pFrame->m_pNextVariables;
            upperBody->clip = variables->seatedClip;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)upperBody)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        } else {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animation = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            animation->clip = variables->seatedClip;
            animation->playbackMode = PlayOnce;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 5:
    case 6:
        if (!(variables->mask & UtilBoxWorking)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Metaldoorguard_RepairUtilBoxState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 9:
        if (__ob_rt_check_timeout(pSS, RestoreVision)) {
            return 0.0f;
        }
    case RestoreVision:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 11:
        variables->narrowedVision = 0;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis,
            Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange,
            Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov,
            Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange,
            Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Metaldoorguard_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Metaldoorguard_UnpackStaticResources(ScriptState *pSS) {
}
