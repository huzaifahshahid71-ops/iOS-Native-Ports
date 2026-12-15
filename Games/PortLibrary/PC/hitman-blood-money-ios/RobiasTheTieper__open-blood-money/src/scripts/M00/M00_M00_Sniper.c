#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "payloads.h"

#define M00_M00_SNIPER_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 flags2DC; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF turnTarget; \
    s16 scriptAnim; \
    u8 unknown2E6[2];

typedef struct {
    M00_M00_SNIPER_VARIABLES
} M00_M00_Sniper_Variables;
typedef char check_m00_m00_sniper_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Sniper_Variables) == 0x2e8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_GETAIMDELAY_ARGUMENTS
} M00_M00_Sniper_GetAimDelay_Frame;
typedef char check_m00_m00_sniper_getaimdelay_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Sniper_GetAimDelay_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 applied;
    u8 unknown15;
    u16 ubAnimvhIndex;
} M00_M00_Sniper_SetScriptAnimation_Frame;
typedef char check_m00_m00_sniper_setscriptanimation_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Sniper_SetScriptAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M00_M00_Sniper_AimAtTargetState_run_Frame;
typedef char check_m00_m00_sniper_aimattargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Sniper_AimAtTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 animSetResult;
    u8 unknown15[2];
    u8 unknown17;
} M00_M00_Sniper_IdleState_enter_Frame;
typedef char check_m00_m00_sniper_idlestate_enter_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Sniper_IdleState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M00_M00_Sniper_IdleState_run_Frame;
typedef char check_m00_m00_sniper_idlestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Sniper_IdleState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsVisualPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern eEventCameraType Alllevels_Basefunc_savedEventCameraType;
extern REF Alllevels_Basefunc_savedEventCameraSubject;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M00_M00_Sniper_SetScriptAnimation_fc;
const FUNCTIONCONTROLLER M00_M00_Sniper_root_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Sniper_GetAimDelay_fc;
const FUNCTIONCONTROLLER M00_M00_Sniper_HandleDeath_fc;
const FUNCTIONCONTROLLER M00_M00_Sniper_root_run_fc;
const STATECONTROLLER M00_M00_Sniper_root;
const FUNCTIONCONTROLLER M00_M00_Sniper_AimAtTargetState_run_fc;
const STATECONTROLLER M00_M00_Sniper_AimAtTargetState;
const FUNCTIONCONTROLLER M00_M00_Sniper_IdleState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Sniper_IdleState_destroy_fc;
const FUNCTIONCONTROLLER M00_M00_Sniper_IdleState_run_fc;
const STATECONTROLLER M00_M00_Sniper_IdleState;
const FUNCTIONCONTROLLER M00_M00_Sniper_ReturnToIdleState_run_fc;
const STATECONTROLLER M00_M00_Sniper_ReturnToIdleState;
f32 M00_M00_Sniper_SetScriptAnimation(ScriptState *pSS);
f32 M00_M00_Sniper_root_enter(ScriptState *pSS);
f32 M00_M00_Sniper_GetAimDelay(ScriptState *pSS);
void M00_M00_Sniper_Imports(ScriptState *pSS);
void M00_M00_Sniper_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Sniper_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Sniper_HandleDeath(ScriptState *pSS);
void M00_M00_Sniper_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Sniper_root_run(ScriptState *pSS);
void M00_M00_Sniper_StaticImports(ScriptState *pSS);
void M00_M00_Sniper_Initialize(void);
void M00_M00_Sniper_AimAtTargetState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Sniper_AimAtTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Sniper_AimAtTargetState_run(ScriptState *pSS);
f32 M00_M00_Sniper_IdleState_enter(ScriptState *pSS);
f32 M00_M00_Sniper_IdleState_destroy(ScriptState *pSS);
f32 M00_M00_Sniper_IdleState_run(ScriptState *pSS);
f32 M00_M00_Sniper_ReturnToIdleState_run(ScriptState *pSS);
void M00_M00_Sniper_UnpackResources(ScriptState *pSS);
void M00_M00_Sniper_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_M00_Sniper_functions[] = {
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
    &M00_M00_Sniper_HandleDeath_fc,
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
    &M00_M00_Sniper_GetAimDelay_fc,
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
    VSlot_SetAlertLevel = 0
};
static const STATECONTROLLER *const M00_M00_Sniper_virtual_states[] = {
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
    &M00_M00_Sniper_AimAtTargetState,
};
const FUNCTIONCONTROLLER M00_M00_Sniper_SetScriptAnimation_fc = { M00_M00_Sniper_SetScriptAnimation, sizeof(M00_M00_Sniper_SetScriptAnimation_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_root_enter_fc = { M00_M00_Sniper_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_GetAimDelay_fc = { M00_M00_Sniper_GetAimDelay, sizeof(M00_M00_Sniper_GetAimDelay_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_HandleDeath_fc = { M00_M00_Sniper_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_root_run_fc = { M00_M00_Sniper_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_AimAtTargetState_run_fc = { M00_M00_Sniper_AimAtTargetState_run, sizeof(M00_M00_Sniper_AimAtTargetState_run_Frame), SC_LOCALS_SIZE(M00_M00_Sniper_AimAtTargetState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_IdleState_enter_fc = { M00_M00_Sniper_IdleState_enter, sizeof(M00_M00_Sniper_IdleState_enter_Frame), SC_LOCALS_SIZE(M00_M00_Sniper_IdleState_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_IdleState_destroy_fc = { M00_M00_Sniper_IdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_IdleState_run_fc = { M00_M00_Sniper_IdleState_run, sizeof(M00_M00_Sniper_IdleState_run_Frame), SC_LOCALS_SIZE(M00_M00_Sniper_IdleState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M00_M00_Sniper_ReturnToIdleState_run_fc = { M00_M00_Sniper_ReturnToIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M00_M00_Sniper_root = { &M00_M00_Sniper_root_run_fc, &M00_M00_Sniper_root_enter_fc, 0, 0, M00_M00_Sniper_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M00_M00_Sniper_AimAtTargetState = { &M00_M00_Sniper_AimAtTargetState_run_fc, 0, 0, M00_M00_Sniper_AimAtTargetState_messages, M00_M00_Sniper_functions, 2, 6, &M00_M00_Sniper_root, 0 };
const STATECONTROLLER M00_M00_Sniper_IdleState = { &M00_M00_Sniper_IdleState_run_fc, &M00_M00_Sniper_IdleState_enter_fc, &M00_M00_Sniper_IdleState_destroy_fc, 0, M00_M00_Sniper_functions, 2, 6, &M00_M00_Sniper_root, 0 };
const STATECONTROLLER M00_M00_Sniper_ReturnToIdleState = { &M00_M00_Sniper_ReturnToIdleState_run_fc, 0, 0, 0, M00_M00_Sniper_functions, 2, 6, &M00_M00_Sniper_root, 0 };
static const SCRIPTIMPORT M00_M00_Sniper_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_M00_Sniper_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_M00_Sniper = {
    "M00_M00_Sniper",
    sizeof(M00_M00_Sniper_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M00_M00_Sniper_root,
    &__ob_script_Alllevels_Guard,
    M00_M00_Sniper_virtual_states,
    M00_M00_Sniper_ProcessMessage,
    M00_M00_Sniper_Initialize,
    M00_M00_Sniper_statics,
    M00_M00_Sniper_Imports,
    M00_M00_Sniper_StaticImports,
    M00_M00_Sniper_UnpackResources,
    M00_M00_Sniper_UnpackStaticResources,
    M00_M00_Sniper_properties
};

f32 M00_M00_Sniper_SetScriptAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Sniper_SetScriptAnimation_Frame *frame;
    const volatile M00_M00_Sniper_SetScriptAnimation_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Sniper_SetScriptAnimation_Frame *)pFrame;
    vframe = (const volatile M00_M00_Sniper_SetScriptAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        if (ScriptImports.Zhm3Actor__Setscriptubanim(pSS->m_rThis, (s16)vframe->ubAnimvhIndex) != 0) {
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            frame->applied = 1;
            break;
        }
        frame->applied = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M00_M00_Sniper_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M00_M00_Sniper_Variables *pScriptVariables;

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
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Weapon/UB_HoldRifle");
        pScriptVariables->flag2DC_0 = 1;
        pScriptVariables->scriptAnim = anim;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 10000.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov, 20000.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        pScriptVariables->idleState = &M00_M00_Sniper_IdleState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Sniper_GetAimDelay(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Sniper_GetAimDelay_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Sniper_GetAimDelay_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->precision = 1.0f;
    }
    return __ob_rt_return(pSS);
}

void M00_M00_Sniper_Imports(ScriptState *pSS) {
    Alllevels_Guard_Imports(pSS);
}

void M00_M00_Sniper_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        union {
            ScriptBool accepted;
            REF target;
        } value;
        ScriptPerception perception;
    } SniperPerceptionFrame;

    M00_M00_Sniper_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(SniperPerceptionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    SniperPerceptionFrame *args = (SniperPerceptionFrame *)frame;
    args->perception = *perception;
    __ob_rt_call(pSS, frame, 5, &Alllevels_Perceptionconverter_IsVisualPerception_fc);

    volatile ScriptBool accepted = args->value.accepted;
    if (accepted && perception->source == Alllevels_Perceptionconverter_savedHitman) {
        vars->target = perception->source;
        ((ScriptStateTransitionFrame *)frame)->target = &M00_M00_Sniper_AimAtTargetState;
        __ob_rt_call_state(pSS, frame, 6, &__ob_rt_change_state);
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M00_M00_Sniper_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M00_M00_Sniper_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 9) {
        pScriptVariables->turnTarget = payload->waypoint;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M00_M00_Sniper_IdleState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M00_M00_Sniper_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (Alllevels_Basefunc_savedEventCameraSubject != pSS->m_rThis) {
            break;
        }
        SF.SendScriptCommand(Alllevels_Basefunc_savedEventCameraSubject, MSG_canceleventcamera, NULL, Alllevels_Basefunc_savedEventCameraSubject);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M00_M00_Sniper_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M00_M00_Sniper_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_perception:
        M00_M00_Sniper_on_perception(pSS, msg, pData);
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

f32 M00_M00_Sniper_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_M00_Sniper_root_enter_fc);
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

void M00_M00_Sniper_StaticImports(ScriptState *pSS) {
}

void M00_M00_Sniper_Initialize(void) {
}

void M00_M00_Sniper_AimAtTargetState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        s32 aimMode;
        uptr target;
    } AimArguments;
    typedef char check_sniper_lost_layout[(sizeof(void *) != 4 || (sizeof(AimArguments) == 0x1c && sizeof(ScriptStateTransitionFrame) == 0x24)) ? 1 : -1];

    const ScriptPerception *perception = (const ScriptPerception *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_SourceNotVisible &&
        perception->source == Alllevels_Perceptionconverter_savedHitman) {
        volatile AimArguments *aim = (volatile AimArguments *)frame;
        aim->target = 0;
        aim->aimMode = 0;
        __ob_rt_call(pSS, frame, 14, &Alllevels_Human_AimWeaponAtObject_fc);
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
        ((ScriptStateTransitionFrame *)frame)->target = &M00_M00_Sniper_ReturnToIdleState;
        __ob_rt_call_state(pSS, frame, 15, &__ob_rt_change_state);
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M00_M00_Sniper_AimAtTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M00_M00_Sniper_AimAtTargetState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
} M00_M00_Sniper_AimAtTargetState_run_Children;

f32 M00_M00_Sniper_AimAtTargetState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforeTarget[SC_MEMBER_OFFSET(M00_M00_Sniper_Variables, target)];
        ScriptReference target;
        u8 beforeFlags[SC_MEMBER_OFFSET(M00_M00_Sniper_Variables, flags2DC) - SC_MEMBER_OFFSET(M00_M00_Sniper_Variables, perception)];
        ScriptFlagWord sniperFlags;
    } SniperVariables;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 fireResult;
    } SniperState1Frame;
    typedef struct {
        LocalVarEntry header;
        s32 eventType;
        f32 duration;
        s32 extraParam;
        ScriptReference target;
        s32 cameraMode;
    } EventCameraArguments;
    typedef struct {
        LocalVarEntry header;
        s32 aimMode;
        SC_POINTER_SLOT(ScriptReference) target;
    } AimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 stanceMode;
    } StanceArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 skipAimCheck : 1, turnToTarget : 1; } options;
        u8 pad16[2];
        f32 maxRange;
        uptr target;
    } FireArguments;
    typedef char check_sniper_s1_layout[(sizeof(void *) != 4 || (sizeof(SniperVariables) == 0x2e0 && sizeof(EventCameraArguments) == 0x28 && sizeof(AimArguments) == 0x1c && sizeof(FireArguments) == 0x20)) ? 1 : -1];
    enum { BaseCallFrameSize = sizeof(M00_M00_Sniper_AimAtTargetState_run_Children) };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SniperVariables *vars = (SniperVariables *)pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        if (vars->sniperFlags.bits.b0 && *(const s32 *)&Alllevels_Basefunc_savedEventCameraType == 0) {
            volatile EventCameraArguments *cam;
            ScriptImports.Hm3Gui__Displaypipwarning("/M00/Info/SniperHasTarget");
            cam = (volatile EventCameraArguments *)pFrame->m_pNextVariables;
            cam->target = *(const ScriptReference *)&pSS->m_rThis;
            cam->cameraMode = 4;
            cam->eventType = 15;
            cam->duration = 4.0f;
            cam->extraParam = 0;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        case 2:
            vars->sniperFlags.bits.b0 = 0;
        }
        {
            volatile AimArguments *aim = (volatile AimArguments *)pFrame->m_pNextVariables;
            aim->target = vars->target;
            aim->aimMode = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
            return SC_CONTINUE;
        }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 3.0f;
    case 4:
        ((StanceArguments *)pFrame->m_pNextVariables)->stanceMode = 4;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1.0f;
    case 6:
        ScriptImports.Fightcontroller__Attackingtarget(pSS->m_rThis, -1, vars->target);
    case 7:
    case 8:
    case 12:
        if (!ScriptImports.Zactor__Isdead(vars->target)) {
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            if (vars->sniperFlags.bits.b0 && *(const s32 *)&Alllevels_Basefunc_savedEventCameraType == 0) {
                volatile EventCameraArguments *cam = (volatile EventCameraArguments *)pFrame->m_pNextVariables;
                cam->target = *(const ScriptReference *)&pSS->m_rThis;
                cam->cameraMode = 4;
                cam->eventType = 15;
                cam->duration = 4.0f;
                cam->extraParam = 0;
                __ob_rt_call_any(pSS, pFrame, 10, &Alllevels_Basefunc_StartEventCamera_fc);
                return SC_CONTINUE;
            case 10:
                vars->sniperFlags.bits.b0 = 0;
            }
            {
                volatile FireArguments *fire = (volatile FireArguments *)pFrame->m_pNextVariables;
                fire->target = vars->target;
                fire->maxRange = 999.0f;
                fire->options.skipAimCheck = 0;
                ((volatile FireArguments *)pFrame->m_pNextVariables)->options.turnToTarget = 1;
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_AimAtTargetOrPosition_fc);
                return SC_CONTINUE;
            }
        case 11:
            ((SniperState1Frame *)pFrame)->fireResult.b0 =
                ((const FireArguments *)pFrame->m_pNextVariables)->result.b0;
            pFrame->m_lFunctionIndex = 12;
            return 2.0f;
        }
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

f32 M00_M00_Sniper_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Sniper_IdleState_enter_Frame *frame;
    LocalVarEntry *child;
    M00_M00_Sniper_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Sniper_IdleState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Sniper_SetScriptAnimation_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Sniper_SetScriptAnimation_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Sniper_IdleState;
        ((M00_M00_Sniper_SetScriptAnimation_Frame *)pFrame->m_pNextVariables)->ubAnimvhIndex = (u16)pScriptVariables->scriptAnim;
        __ob_rt_call(pSS, pFrame, 2, &M00_M00_Sniper_SetScriptAnimation_fc);
        return SC_CONTINUE;
    case 2:
        frame->animSetResult = (frame->animSetResult & 0xFE) | (((u8)((M00_M00_Sniper_SetScriptAnimation_Frame *)pFrame->m_pNextVariables)->applied) & 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Sniper_IdleState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Sniper_IdleState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
    } TurnFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } IdleArguments;
    enum { FaceTarget = 50,
        Turned = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_M00_Sniper_Variables *variables = pSS->m_pScriptVariables;
    M00_M00_Sniper_IdleState_run_Frame *frame = (M00_M00_Sniper_IdleState_run_Frame *)pFrame;
    u16 frameSize = sizeof(IdleArguments);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 faceSize = SC_VIRTUAL_FUNCTION(pSS, FaceTarget)->m_lInputSize;
        LocalVarEntry *allocated;
        if (frameSize < faceSize) {
            frameSize = faceSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_CopyActorToReference_Frame *arguments = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->turnTarget;
        arguments->quickTurn = 0;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, FaceTarget));
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *idle = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)child;
        frame->turnFlags = (frame->turnFlags & ~Turned) |
            (((const TurnFrame *)child)->turnFlags & Turned);
        idle->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        idle->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 30.0f;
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

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Sniper_ReturnToIdleState_run_Children;

f32 M00_M00_Sniper_ReturnToIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Sniper_ReturnToIdleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Sniper_ReturnToIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_M00_Sniper_IdleState;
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

void M00_M00_Sniper_UnpackResources(ScriptState *pSS) {
}

void M00_M00_Sniper_UnpackStaticResources(ScriptState *pSS) {
}
