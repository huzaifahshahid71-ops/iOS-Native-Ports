#include "openblood/decompiled.h"
#include "Alllevels/Cameraguard.h"
#include "M11_M11_Levelcontrol.h"
#include "module-support.h"
#include "Alllevels/Guard.h"

#define M11_M11_CAMERAGUARD_VARIABLES \
    ALLLEVELS_CAMERAGUARD_VARIABLES \
    union { \
        u32 flags300; \
        struct { \
            u8 intruderConfronted : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF allowedSuits;

typedef struct {
    M11_M11_CAMERAGUARD_VARIABLES
} M11_M11_Cameraguard_Variables;
typedef char check_m11_m11_cameraguard_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Cameraguard_Variables) == 0x308) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 suitAllowed;
    s8 index;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame;
typedef char check_m11_m11_cameraguard_ishitmansuitallowed_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame) == 0x18) ? 1 : -1];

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
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveResult;
} M11_M11_Cameraguard_ConfrontIntruderState_run_Frame;
typedef char check_m11_m11_cameraguard_confrontintruderstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Cameraguard_ConfrontIntruderState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_DisableUpperBodyHoldAnimations_fc;
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_OnStandUp_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Cameraguard;
extern const STATECONTROLLER Alllevels_Cameraguard_root;
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_PlaySeatedAnimation_fc;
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
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Cameraguard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M11_M11_Cameraguard_savedHitmanInRestrictedZone;

const FUNCTIONCONTROLLER M11_M11_Cameraguard_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Cameraguard_ConfrontIntruderState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Cameraguard_ConfrontIntruderState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Cameraguard_ConfrontIntruderState_run_fc;
const STATECONTROLLER M11_M11_Cameraguard_ConfrontIntruderState;
const FUNCTIONCONTROLLER M11_M11_Cameraguard_IsHitmanSuitAllowed_fc;
const FUNCTIONCONTROLLER M11_M11_Cameraguard_EnterIdle_fc;
const FUNCTIONCONTROLLER M11_M11_Cameraguard_root_run_fc;
const STATECONTROLLER M11_M11_Cameraguard_root;
f32 M11_M11_Cameraguard_root_enter(ScriptState *pSS);
f32 M11_M11_Cameraguard_ConfrontIntruderState_enter(ScriptState *pSS);
f32 M11_M11_Cameraguard_ConfrontIntruderState_destroy(ScriptState *pSS);
f32 M11_M11_Cameraguard_ConfrontIntruderState_run(ScriptState *pSS);
void M11_M11_Cameraguard_Imports(ScriptState *pSS);
f32 M11_M11_Cameraguard_IsHitmanSuitAllowed(ScriptState *pSS);
void M11_M11_Cameraguard_on_evm11_specialrestrictedzoneenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Cameraguard_on_evm11_specialrestrictedzoneleave(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Cameraguard_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Cameraguard_EnterIdle(ScriptState *pSS);
void M11_M11_Cameraguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Cameraguard_root_run(ScriptState *pSS);
void M11_M11_Cameraguard_StaticImports(ScriptState *pSS);
void M11_M11_Cameraguard_Initialize(void);
void M11_M11_Cameraguard_UnpackResources(ScriptState *pSS);
void M11_M11_Cameraguard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Cameraguard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M11_M11_Cameraguard_EnterIdle_fc,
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
    &Alllevels_Cameraguard_PlaySeatedAnimation_fc,
    &Alllevels_Cameraguard_DisableUpperBodyHoldAnimations_fc,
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
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M11_M11_Cameraguard_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M11_M11_Cameraguard_root_enter_fc = { M11_M11_Cameraguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cameraguard_ConfrontIntruderState_enter_fc = { M11_M11_Cameraguard_ConfrontIntruderState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cameraguard_ConfrontIntruderState_destroy_fc = { M11_M11_Cameraguard_ConfrontIntruderState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cameraguard_ConfrontIntruderState_run_fc = { M11_M11_Cameraguard_ConfrontIntruderState_run, sizeof(M11_M11_Cameraguard_ConfrontIntruderState_run_Frame), SC_LOCALS_SIZE(M11_M11_Cameraguard_ConfrontIntruderState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Cameraguard_IsHitmanSuitAllowed_fc = { M11_M11_Cameraguard_IsHitmanSuitAllowed, sizeof(M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame), SC_LOCALS_SIZE(M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Cameraguard_EnterIdle_fc = { M11_M11_Cameraguard_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Cameraguard_root_run_fc = { M11_M11_Cameraguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Cameraguard_root = { &M11_M11_Cameraguard_root_run_fc, &M11_M11_Cameraguard_root_enter_fc, 0, 0, M11_M11_Cameraguard_functions, 1, 7, &Alllevels_Cameraguard_root, 0 };
const STATECONTROLLER M11_M11_Cameraguard_ConfrontIntruderState = { &M11_M11_Cameraguard_ConfrontIntruderState_run_fc, &M11_M11_Cameraguard_ConfrontIntruderState_enter_fc, &M11_M11_Cameraguard_ConfrontIntruderState_destroy_fc, 0, M11_M11_Cameraguard_functions, 2, 7, &M11_M11_Cameraguard_root, 0 };
static const SCRIPTIMPORT M11_M11_Cameraguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M11_M11_Cameraguard_savedHitmanInRestrictedZone;
static const SAVEGAMESTATICS M11_M11_Cameraguard_statics[] = { { SGST_RAW, sizeof(M11_M11_Cameraguard_savedHitmanInRestrictedZone), &M11_M11_Cameraguard_savedHitmanInRestrictedZone }, { SGST_END, 0, 0 } };
typedef struct {
    union {
        s32 stateFlags;
        struct {
            u8 warningSpeaker : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF levelControlScript;
    u8 unknown8[52];
} M11_M11_Cameraguard_ConfrontIntruderState_Variables;
typedef char check_m11_m11_cameraguard_confrontintruderstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Cameraguard_ConfrontIntruderState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Cameraguard_ConfrontIntruderState_Variables confrontIntruderState;
    Alllevels_Guard_StateVariables inherited;
} M11_M11_Cameraguard_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Cameraguard = {
    "M11_M11_Cameraguard",
    sizeof(M11_M11_Cameraguard_Variables),
    sizeof(M11_M11_Cameraguard_StateVariables),
    &M11_M11_Cameraguard_root,
    &__ob_script_Alllevels_Cameraguard,
    M11_M11_Cameraguard_virtual_states,
    M11_M11_Cameraguard_ProcessMessage,
    M11_M11_Cameraguard_Initialize,
    M11_M11_Cameraguard_statics,
    M11_M11_Cameraguard_Imports,
    M11_M11_Cameraguard_StaticImports,
    M11_M11_Cameraguard_UnpackResources,
    M11_M11_Cameraguard_UnpackStaticResources,
    M11_M11_Cameraguard_properties
};


f32 M11_M11_Cameraguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Cameraguard_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Cameraguard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->intruderConfronted = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Cameraguard_ConfrontIntruderState_enter(ScriptState *pSS) {
    enum { WeaponDrawn = 1 << 28,
        MinimumFrameSize = sizeof(Alllevels_Human_DrawWeapon_Frame) };
    u16 frameSize = MinimumFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Cameraguard_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Cameraguard_ConfrontIntruderState_Variables *state = pSS->m_pStateVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;

        if (frameSize < SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize) {
            frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
    case 1:
        state->levelControlScript = 0;
        state->levelControlScript = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m11.m11_levelcontrol");
        state->warningSpeaker = 0;
        variables->intruderConfronted = 1;
        if (!(variables->actorFlags & WeaponDrawn)) {
            ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    case 2:
        ((volatile Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Cameraguard_ConfrontIntruderState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    ScriptState *alien;
    M11_M11_Cameraguard_ConfrontIntruderState_Variables *pStateVariables;
    M11_M11_Levelcontrol_Variables *alienVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pStateVariables->stateFlags & 1)) {
            break;
        }
        alien = SF.GetAlienScriptState(pStateVariables->levelControlScript);
        if (alien != NULL) {
            alienVariables = alien->m_pScriptVariables;
            alienVariables->flag4_5 = 0;
            pStateVariables->warningSpeaker = 0;
            break;
        }
        return SC_TERMINATE;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetAlertLevel;
    LocalVarEntry header;
    ScriptSendPerceptionFrame SendPerception;
} M11_M11_Cameraguard_ConfrontIntruderState_run_Children;

f32 M11_M11_Cameraguard_ConfrontIntruderState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CameraGuardState {
        ScriptFlagWord flags;
        u32 alienHandle;
    };
    struct AlienGuardVars {
        u8 pad_00[SC_MEMBER_OFFSET(Alllevels_Guard_Variables, lastVisualFlags)];
        ScriptFlagWord flags;
    };
    struct CameraGuardRunFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        s32 moveResult;
    };
    struct MoveToTargetArgs {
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
    struct StandAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct WarnActionArgs {
        LocalVarEntry header;
        u32 level;
    };
    struct AlertHitmanArgs {
        LocalVarEntry header;
        REF target;
        s32 info;
        s32 level;
        s32 type;
    };
    typedef char check_camguard_s1_layout[(sizeof(void *) != 4 || (sizeof(struct CameraGuardState) == 0x08 && sizeof(struct AlienGuardVars) == 0x08 && sizeof(struct CameraGuardRunFrame) == 0x1C && sizeof(struct MoveToTargetArgs) == 0x24 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct StandAnimArgs) == 0x1C && sizeof(struct AlertHitmanArgs) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Cameraguard_ConfrontIntruderState_Variables *state = pSS->m_pStateVariables;
    struct CameraGuardRunFrame *frame = (struct CameraGuardRunFrame *)pFrame;
    u16 frameSize = sizeof(M11_M11_Cameraguard_ConfrontIntruderState_run_Children);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
        }
        virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ScriptState *alien = SF.GetAlienScriptState(state->levelControlScript);
        volatile struct MoveToTargetArgs *moveArgs;
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (!((struct AlienGuardVars *)alien->m_pScriptVariables)->flags.bits.b5) {
            state->warningSpeaker = 1;
            alien = SF.GetAlienScriptState(state->levelControlScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            ((struct AlienGuardVars *)alien->m_pScriptVariables)->flags.bits.b5 = 1;
        }
        if (state->warningSpeaker) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M11/Oneliners/LobbyGuardHM/M11_LGHM_03ST");
        }
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -75.0f);
        moveArgs = (volatile struct MoveToTargetArgs *)pFrame->m_pNextVariables;
        moveArgs->target = Alllevels_Perceptionconverter_savedHitman;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        frame->moveResult = ((const struct MoveToTargetArgs *)faceArgs)->result;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b3 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 2.0f;
    case 5:
        if (!(*(_Bool *)&M11_M11_Cameraguard_savedHitmanInRestrictedZone)) {
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 6: {
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)pFrame->m_pNextVariables;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 2.0f;
    case 8: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 9: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b4 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return 2.0f;
    case 11: {
        volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 12: {
        struct FaceTargetArgs *faceArgs = (struct FaceTargetArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b0 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return 2.0f;
    case 14:
        if (!(*(_Bool *)&M11_M11_Cameraguard_savedHitmanInRestrictedZone)) {
            __ob_rt_call(pSS, pFrame, 15, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 15:
        if (state->warningSpeaker) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M11/Oneliners/LobbyGuardHM/M11_LGHM_04ST");
        }
        ((volatile struct WarnActionArgs *)pFrame->m_pNextVariables)->level = 3;
        __ob_rt_call(pSS, pFrame, 16, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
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
        frame->flags.b1 = faceArgs->result.b0;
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
        frame->flags.b2 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 22:
        pFrame->m_lFunctionIndex = 23;
        return 2.0f;
    case 23:
        if (!(*(_Bool *)&M11_M11_Cameraguard_savedHitmanInRestrictedZone)) {
            __ob_rt_call(pSS, pFrame, 24, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 24: {
        volatile struct AlertHitmanArgs *alertArgs = (volatile struct AlertHitmanArgs *)pFrame->m_pNextVariables;
        alertArgs->type = ePerceptionType_HitmanTrespasing;
        alertArgs->level = eInterestlevel_Threatening;
        alertArgs->target = Alllevels_Perceptionconverter_savedHitman;
        alertArgs->info = ePerceptionInfo_TRESPASS;
        __ob_rt_call(pSS, pFrame, 25, &SendPerception_fc);
        return SC_CONTINUE;
    }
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

void M11_M11_Cameraguard_Imports(ScriptState *pSS) {
    M11_M11_Cameraguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Cameraguard_Imports(pSS);
    SF.Input(&pScriptVariables->allowedSuits, sizeof(pScriptVariables->allowedSuits));
}

f32 M11_M11_Cameraguard_IsHitmanSuitAllowed(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Cameraguard_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame *frame = (M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame *)pFrame;
    const volatile M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame *saved = (const volatile M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (M11_M11_Cameraguard_savedHitmanInRestrictedZone && !variables->intruderConfronted && variables->perception.level < eInterestlevel_Strange) {
            frame->index = 0;
            for (;;) {
            case 2:
            case 4:
                if (saved->index >= ScriptImports.Zlist__Getcount(variables->allowedSuits)) {
                    frame->suitAllowed = 0;
                    return __ob_rt_return(pSS);
                }
                if (ScriptImports.Zlist__Getref(variables->allowedSuits, saved->index) ==
                    ScriptImports.Silevelcontrol__Getcurrenthitmansuit()) {
                    break;
                }
            case 3:
                frame->index = saved->index + 1;
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            }
        }
        frame->suitAllowed = 1;
        break;
    case 5:
        frame->suitAllowed = 0;
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame M11_M11_Cameraguard_IsHitmanSuitAllowed;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Cameraguard_on_evm11_specialrestrictedzoneenter_Children;

void M11_M11_Cameraguard_on_evm11_specialrestrictedzoneenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 suitAllowed;
        u8 padding[SC_MEMBER_OFFSET(ScriptStateChangeArguments, target) - sizeof(LocalVarEntry) - 1];
        const STATECONTROLLER *target;
    } SuitCheckFrame;
    typedef char check_suit_check_frame[(sizeof(void *) != 4 || sizeof(SuitCheckFrame) == 0x20) ? 1 : -1];
    enum { SuitCheckFrameSize = sizeof(M11_M11_Cameraguard_on_evm11_specialrestrictedzoneenter_Children) };
    SuitCheckFrame *frame = SF.Alloc(SuitCheckFrameSize);
    volatile u8 suitAllowed;

    if (frame == NULL) {
        ZDebugBreak();
    }
    M11_M11_Cameraguard_savedHitmanInRestrictedZone = 1;
    __ob_rt_call(pSS, &frame->header, 6, &M11_M11_Cameraguard_IsHitmanSuitAllowed_fc);
    suitAllowed = frame->suitAllowed;
    if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) && !(u8)suitAllowed) {
        frame->target = &M11_M11_Cameraguard_ConfrontIntruderState;
        __ob_rt_call_state(pSS, &frame->header, 7, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M11_M11_Cameraguard_on_evm11_specialrestrictedzoneleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Cameraguard_savedHitmanInRestrictedZone = 0;
}

typedef union {
    M11_M11_Cameraguard_IsHitmanSuitAllowed_Frame M11_M11_Cameraguard_IsHitmanSuitAllowed;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Cameraguard_on_perception_Children;

void M11_M11_Cameraguard_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 suitAllowed;
        u8 padding[SC_MEMBER_OFFSET(ScriptStateChangeArguments, target) - sizeof(LocalVarEntry) - 1];
        const STATECONTROLLER *target;
    } SuitCheckFrame;
    typedef char check_suit_check_frame[(sizeof(void *) != 4 || sizeof(SuitCheckFrame) == 0x20) ? 1 : -1];
    enum { SuitCheckFrameSize = sizeof(M11_M11_Cameraguard_on_perception_Children) };
    const ScriptPerception *perception = pData;
    SuitCheckFrame *frame = SF.Alloc(SuitCheckFrameSize);
    volatile u8 suitAllowed;

    if (frame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, &frame->header, 8, &M11_M11_Cameraguard_IsHitmanSuitAllowed_fc);
    suitAllowed = frame->suitAllowed;
    if (perception->type == ePerceptionType_HitmanVisible && !(u8)suitAllowed) {
        frame->target = &M11_M11_Cameraguard_ConfrontIntruderState;
        __ob_rt_call_state(pSS, &frame->header, 9, &__ob_rt_change_state);
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
} M11_M11_Cameraguard_EnterIdle_Children;

f32 M11_M11_Cameraguard_EnterIdle(ScriptState *pSS) {
    volatile Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Cameraguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Cameraguard_EnterIdle_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Cameraguard_EnterIdle_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->intruderConfronted = 0;
        if (pScriptVariables->actorFlags & HUMAN_FLAG_WEAPON_DRAWN) {
            next = (volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
            next->flag = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Guard_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Guard_EnterIdle_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Cameraguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M11_M11_Cameraguard_on_perception(pSS, msg, pData);
        return;
    case MSG_evm11_specialrestrictedzoneleave:
        M11_M11_Cameraguard_on_evm11_specialrestrictedzoneleave(pSS, msg, pData);
        return;
    case MSG_evm11_specialrestrictedzoneenter:
        M11_M11_Cameraguard_on_evm11_specialrestrictedzoneenter(pSS, msg, pData);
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

f32 M11_M11_Cameraguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Cameraguard_root_enter_fc);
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

void M11_M11_Cameraguard_StaticImports(ScriptState *pSS) {
}

void M11_M11_Cameraguard_Initialize(void) {
    M11_M11_Cameraguard_savedHitmanInRestrictedZone = 0;
}

void M11_M11_Cameraguard_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Cameraguard_UnpackStaticResources(ScriptState *pSS) {
}
