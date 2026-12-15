#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M02_M02_WAITER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 eventFlags; \
        struct { \
            u8 drinkAphroReceived : 1; \
            u8 jacuzziCrashed : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF drinkRecipient; \
    REF glass; \
    REF barGlassSpot; \
    REF guestGlassSpot; \
    REF barWaypoint; \
    REF guestWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    walkToPositionWaypoint;

typedef struct {
    M02_M02_WAITER_VARIABLES
} M02_M02_Waiter_Variables;
typedef char check_m02_m02_waiter_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Waiter_Variables) == 0x2b0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M02_M02_Waiter_WalkToPositionState_run_Frame;
typedef char check_m02_m02_waiter_walktopositionstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Waiter_WalkToPositionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pickupFlags;
    u8 unknown15[11];
} M02_M02_Waiter_CollectGlassState_run_Frame;
typedef char check_m02_m02_waiter_collectglassstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Waiter_CollectGlassState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 serviceFlags;
    u8 unknown15[11];
} M02_M02_Waiter_ServeDrinkState_run_Frame;
typedef char check_m02_m02_waiter_servedrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Waiter_ServeDrinkState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RecoverFromUnconsciousness_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ShouldReactToVisibleWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_root_enter_fc;
extern const STATECONTROLLER Alllevels_Civilian_RunToDisturbanceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Civilian_KeyholeReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_WarnAboutTrespassing_fc;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Civilian_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F175_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToThreateningPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakSeeCorpse_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakSuspiciousHitmanBehavior_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakThreateningHitmanBehavior_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_PlayHandGesture_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Civilian;
extern const STATECONTROLLER Alllevels_Civilian_root;
extern const STATECONTROLLER Alllevels_Civilian_IdleState;
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandlePickedUpWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_F158_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DisableUpperBodyHoldAnimations_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnStandUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_BeforeSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AskForHelp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpDrinkWithLeftHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_HandlePickedUpProjectileWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReportDeadBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReportCorpseVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDroppedWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SearchAroundCovers_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAngryMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomHappyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomFriendlyMood_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M02_M02_Waiter_WalkToPositionState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Waiter_WalkToPositionState_run_fc;
const STATECONTROLLER M02_M02_Waiter_WalkToPositionState;
const FUNCTIONCONTROLLER M02_M02_Waiter_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Waiter_root_run_fc;
const FUNCTIONCONTROLLER M02_M02_Waiter_CollectGlassState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Waiter_CollectGlassState_run_fc;
const STATECONTROLLER M02_M02_Waiter_CollectGlassState;
const STATECONTROLLER M02_M02_Waiter_root;
const FUNCTIONCONTROLLER M02_M02_Waiter_ServeDrinkState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Waiter_ServeDrinkState_run_fc;
const STATECONTROLLER M02_M02_Waiter_ServeDrinkState;
const FUNCTIONCONTROLLER M02_M02_Waiter_IdleState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Waiter_IdleState_run_fc;
const STATECONTROLLER M02_M02_Waiter_IdleState;
f32 M02_M02_Waiter_WalkToPositionState_enter(ScriptState *pSS);
f32 M02_M02_Waiter_WalkToPositionState_run(ScriptState *pSS);
f32 M02_M02_Waiter_root_enter(ScriptState *pSS);
void M02_M02_Waiter_Imports(ScriptState *pSS);
void M02_M02_Waiter_on_m02_drinkaphro(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Waiter_on_m02_jacuzzicrash(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Waiter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Waiter_root_run(ScriptState *pSS);
f32 M02_M02_Waiter_CollectGlassState_enter(ScriptState *pSS);
f32 M02_M02_Waiter_CollectGlassState_run(ScriptState *pSS);
void M02_M02_Waiter_StaticImports(ScriptState *pSS);
void M02_M02_Waiter_Initialize(void);
f32 M02_M02_Waiter_ServeDrinkState_enter(ScriptState *pSS);
void M02_M02_Waiter_ServeDrinkState_on_evm02_returnglass(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Waiter_ServeDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Waiter_ServeDrinkState_run(ScriptState *pSS);
void M02_M02_Waiter_UnpackResources(ScriptState *pSS);
void M02_M02_Waiter_UnpackStaticResources(ScriptState *pSS);
f32 M02_M02_Waiter_IdleState_enter(ScriptState *pSS);
void M02_M02_Waiter_IdleState_on_evm02_servedrink(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Waiter_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Waiter_IdleState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Waiter_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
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
    &Alllevels_Basefunc_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Human_SetRandomMood_fc,
    &Alllevels_Human_SetRandomFriendlyMood_fc,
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
    &Alllevels_Human_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Human_ReactToDroppedWeapon_fc,
    &Alllevels_Human_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Human_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &Alllevels_Human_ReportDeadBody_fc,
    &Alllevels_Human_ReportCorpseVisible_fc,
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
    &Alllevels_Civilian_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Civilian_ReactToPerceivedEvent_fc,
    &Alllevels_Civilian_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Civilian_InvestigateDistractionSound_fc,
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
};
static const STATECONTROLLER *const M02_M02_Waiter_virtual_states[] = {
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
    &Alllevels_Civilian_KeyholeReactionState,
    &Alllevels_Civilian_RunToDisturbanceState,
    &Alllevels_Civilian_PerceptionReactionState,
    &Alllevels_Civilian_ThreatReactionState,
    &M02_M02_Waiter_ServeDrinkState,
    &M02_M02_Waiter_CollectGlassState,
};
const FUNCTIONCONTROLLER M02_M02_Waiter_WalkToPositionState_enter_fc = { M02_M02_Waiter_WalkToPositionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_WalkToPositionState_run_fc = { M02_M02_Waiter_WalkToPositionState_run, sizeof(M02_M02_Waiter_WalkToPositionState_run_Frame), SC_LOCALS_SIZE(M02_M02_Waiter_WalkToPositionState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_root_enter_fc = { M02_M02_Waiter_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_root_run_fc = { M02_M02_Waiter_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_CollectGlassState_enter_fc = { M02_M02_Waiter_CollectGlassState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_CollectGlassState_run_fc = { M02_M02_Waiter_CollectGlassState_run, sizeof(M02_M02_Waiter_CollectGlassState_run_Frame), SC_LOCALS_SIZE(M02_M02_Waiter_CollectGlassState_run_Frame, pickupFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_ServeDrinkState_enter_fc = { M02_M02_Waiter_ServeDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_ServeDrinkState_run_fc = { M02_M02_Waiter_ServeDrinkState_run, sizeof(M02_M02_Waiter_ServeDrinkState_run_Frame), SC_LOCALS_SIZE(M02_M02_Waiter_ServeDrinkState_run_Frame, serviceFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_IdleState_enter_fc = { M02_M02_Waiter_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Waiter_IdleState_run_fc = { M02_M02_Waiter_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M02_M02_Waiter_root = { &M02_M02_Waiter_root_run_fc, &M02_M02_Waiter_root_enter_fc, 0, 0, M02_M02_Waiter_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M02_M02_Waiter_WalkToPositionState = { &M02_M02_Waiter_WalkToPositionState_run_fc, &M02_M02_Waiter_WalkToPositionState_enter_fc, 0, 0, M02_M02_Waiter_functions, 2, 5, &M02_M02_Waiter_root, 0 };
const STATECONTROLLER M02_M02_Waiter_CollectGlassState = { &M02_M02_Waiter_CollectGlassState_run_fc, &M02_M02_Waiter_CollectGlassState_enter_fc, 0, 0, M02_M02_Waiter_functions, 2, 5, &M02_M02_Waiter_root, 0 };
const STATECONTROLLER M02_M02_Waiter_ServeDrinkState = { &M02_M02_Waiter_ServeDrinkState_run_fc, &M02_M02_Waiter_ServeDrinkState_enter_fc, 0, M02_M02_Waiter_ServeDrinkState_messages, M02_M02_Waiter_functions, 2, 5, &M02_M02_Waiter_root, 0 };
const STATECONTROLLER M02_M02_Waiter_IdleState = { &M02_M02_Waiter_IdleState_run_fc, &M02_M02_Waiter_IdleState_enter_fc, 0, M02_M02_Waiter_IdleState_messages, M02_M02_Waiter_functions, 2, 5, &M02_M02_Waiter_root, 0 };
static const SCRIPTIMPORT M02_M02_Waiter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Waiter_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M02_M02_Waiter = {
    "M02_M02_Waiter",
    sizeof(M02_M02_Waiter_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M02_M02_Waiter_root,
    &__ob_script_Alllevels_Civilian,
    M02_M02_Waiter_virtual_states,
    M02_M02_Waiter_ProcessMessage,
    M02_M02_Waiter_Initialize,
    M02_M02_Waiter_statics,
    M02_M02_Waiter_Imports,
    M02_M02_Waiter_StaticImports,
    M02_M02_Waiter_UnpackResources,
    M02_M02_Waiter_UnpackStaticResources,
    M02_M02_Waiter_properties
};

f32 M02_M02_Waiter_WalkToPositionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Waiter_WalkToPositionState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Waiter_WalkToPositionState_run_Children;

f32 M02_M02_Waiter_WalkToPositionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Waiter_WalkToPositionState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M02_M02_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Waiter_WalkToPositionState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Waiter_WalkToPositionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Waiter_WalkToPositionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        args->waypoint = (uptr)pScriptVariables->walkToPositionWaypoint;
        args->followUp = NULL;
        args->faceWaypoint = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Waiter_IdleState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next)->result;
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

typedef union {
    LocalVarEntry header;
    M02_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M02_M02_Waiter_root_enter_Children;

f32 M02_M02_Waiter_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume;
    M02_M02_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Waiter_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Waiter_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M02_M02_Waiter_WalkToPositionState;
        pScriptVariables->jacuzziCrashed = 0;
        pScriptVariables->drinkAphroReceived = 0;
        ((M02_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = resume;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Waiter_Imports(ScriptState *pSS) {
    M02_M02_Waiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->glass, sizeof(pScriptVariables->glass));
    SF.Input(&pScriptVariables->barGlassSpot, sizeof(pScriptVariables->barGlassSpot));
    SF.Input(&pScriptVariables->barWaypoint, sizeof(pScriptVariables->barWaypoint));
    SF.Input(&pScriptVariables->guestGlassSpot, sizeof(pScriptVariables->guestGlassSpot));
    SF.Input(&pScriptVariables->guestWaypoint, sizeof(pScriptVariables->guestWaypoint));
    SF.Input(&pScriptVariables->walkToPositionWaypoint, sizeof(pScriptVariables->walkToPositionWaypoint));
}

void M02_M02_Waiter_on_m02_drinkaphro(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Waiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->drinkAphroReceived = 1;
}

void M02_M02_Waiter_on_m02_jacuzzicrash(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Waiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->jacuzziCrashed = 1;
}

void M02_M02_Waiter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m02_jacuzzicrash:
        M02_M02_Waiter_on_m02_jacuzzicrash(pSS, MSG_m02_jacuzzicrash, pData);
        return;
    case MSG_m02_drinkaphro:
        M02_M02_Waiter_on_m02_drinkaphro(pSS, MSG_m02_drinkaphro, pData);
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

f32 M02_M02_Waiter_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Waiter_root_enter_fc);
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

f32 M02_M02_Waiter_CollectGlassState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Waiter_CollectGlassState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame Alllevels_Human_PickUpItemLeftHandDefaultAnimation;
    Alllevels_Human_PutDownDrinkFromLeftHand_Frame Alllevels_Human_PutDownDrinkFromLeftHand;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Waiter_CollectGlassState_run_Children;

f32 M02_M02_Waiter_CollectGlassState_run(ScriptState *pSS) {
    enum { DrankAphrodisiac = 1,
        JacuzziCrashed = 2 };
    typedef struct {
        LocalVarEntry header;
        u8 pickupFlags;
        u8 padding[3];
        ScriptArgumentWord guestApproachResult;
        ScriptArgumentWord barReturnResult;
    } GlassCollectionFrame;
    typedef char check_glass_collection_frame[(sizeof(void *) != 4 || sizeof(GlassCollectionFrame) == 0x20) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runArrivalCallback : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x24) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        u8 copyOrientation : 1;
        u8 useRegularDrinkAnimation : 1;
        u8 : 6;
        u8 padding[3];
        REF drink;
        REF placement;
    } PutDownArguments;
    typedef char check_put_down_arguments[(sizeof(void *) != 4 || sizeof(PutDownArguments) == 0x20) ? 1 : -1];
    enum { GlassPickedUp = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M02_M02_Waiter_Variables *variables;
    GlassCollectionFrame *collection;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    collection = (GlassCollectionFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Waiter_CollectGlassState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Waiter_CollectGlassState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        MoveArguments *args = (MoveArguments *)pFrame->m_pNextVariables;
        args->waypoint = variables->guestWaypoint;
        args->followUp = NULL;
        args->runArrivalCallback = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        collection->guestApproachResult = ((MoveArguments *)pFrame->m_pNextVariables)->result;
        ScriptImports.Item__Enablepickup(variables->glass, 1);
        ((volatile Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame *)pFrame->m_pNextVariables)->item = variables->glass;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemLeftHandDefaultAnimation_fc);
        return SC_CONTINUE;
    case 3:
        collection->pickupFlags = (collection->pickupFlags & ~GlassPickedUp) |
            (((const GlassCollectionFrame *)pFrame->m_pNextVariables)->pickupFlags & GlassPickedUp);
        {
            MoveArguments *args = (MoveArguments *)pFrame->m_pNextVariables;
            args->waypoint = variables->barWaypoint;
            args->followUp = NULL;
            args->runArrivalCallback = 0;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4: {
        PutDownArguments *putDown = (PutDownArguments *)pFrame->m_pNextVariables;
        ((volatile GlassCollectionFrame *)collection)->barReturnResult = ((MoveArguments *)putDown)->result;
        {
            volatile Alllevels_Human_PutDownDrinkFromLeftHand_Frame *vargs = (volatile Alllevels_Human_PutDownDrinkFromLeftHand_Frame *)putDown;
            vargs->item = variables->glass;
            vargs->placement = variables->barGlassSpot;
            vargs->copyOrientation = 1;
        }
        ((volatile Alllevels_Human_PutDownDrinkFromLeftHand_Frame *)pFrame->m_pNextVariables)->useRegularDrinkAnimation = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PutDownDrinkFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 5:
        if (!(variables->eventFlags & DrankAphrodisiac)) {
            SF.SendCommand(variables->glass, MSG_actionshow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        }
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Waiter_WalkToPositionState;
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

void M02_M02_Waiter_StaticImports(ScriptState *pSS) {
}

void M02_M02_Waiter_Initialize(void) {
}

f32 M02_M02_Waiter_ServeDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (pScriptVariables->eventFlags & 2) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Waiter_IdleState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M02_M02_Waiter_ServeDrinkState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Waiter_ServeDrinkState_on_evm02_returnglass(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Waiter_CollectGlassState;
    __ob_rt_call_state(pSS, stateFrame, 0xF, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Waiter_ServeDrinkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_returnglass:
        M02_M02_Waiter_ServeDrinkState_on_evm02_returnglass(pSS, msg, pData);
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
    Alllevels_Human_PickUpDrinkWithLeftHand_Frame Alllevels_Human_PickUpDrinkWithLeftHand;
    Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_Frame Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Waiter_ServeDrinkState_run_Children;

f32 M02_M02_Waiter_ServeDrinkState_run(ScriptState *pSS) {
    enum { DrankAphrodisiac = 1,
        JacuzziCrashed = 2 };
    typedef struct {
        LocalVarEntry header;
        u8 serviceFlags;
        u8 padding[3];
        ScriptArgumentWord barApproachResult;
        ScriptArgumentWord guestApproachResult;
    } DrinkServiceFrame;
    typedef char check_drink_service_frame[(sizeof(void *) != 4 || sizeof(DrinkServiceFrame) == 0x20) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runArrivalCallback : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x24) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        u8 copyOrientation : 1;
        u8 : 7;
        u8 padding[3];
        REF item;
        REF destination;
    } PlaceItemArguments;
    typedef char check_place_item_arguments[(sizeof(void *) != 4 || sizeof(PlaceItemArguments) == 0x20) ? 1 : -1];
    typedef struct { REF glass; } DrinkServedMessage;
    enum { ChildSucceeded = 1 };
    enum { TurnedToGlass = 1,
        GlassPickedUp = 2 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M02_M02_Waiter_Variables *variables;
    DrinkServiceFrame *service;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    service = (DrinkServiceFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Waiter_ServeDrinkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Waiter_ServeDrinkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((MoveArguments *)pFrame->m_pNextVariables)->waypoint = variables->barWaypoint;
        ((MoveArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        ((MoveArguments *)pFrame->m_pNextVariables)->runArrivalCallback = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile DrinkServiceFrame *)service)->barApproachResult = ((MoveArguments *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = variables->glass;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3: {
        LocalVarEntry *pickUp = pFrame->m_pNextVariables;
        service->serviceFlags = (service->serviceFlags & ~TurnedToGlass) |
            (((const DrinkServiceFrame *)pickUp)->serviceFlags & ChildSucceeded);
        {
            volatile Alllevels_Human_PickUpDrinkWithLeftHand_Frame *vargs = (volatile Alllevels_Human_PickUpDrinkWithLeftHand_Frame *)pickUp;
            vargs->item = variables->glass;
            vargs->useRegularDrinkAnimation = 0;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpDrinkWithLeftHand_fc);
        return SC_CONTINUE;
    }
    case 4:
        service->serviceFlags = (service->serviceFlags & ~GlassPickedUp) |
            ((((const DrinkServiceFrame *)pFrame->m_pNextVariables)->serviceFlags & ChildSucceeded) << 1);
        SF.SendCommand(variables->glass, MSG_actionhide, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (variables->eventFlags & JacuzziCrashed) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Waiter_IdleState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6:
        ((MoveArguments *)pFrame->m_pNextVariables)->waypoint = variables->guestWaypoint;
        ((MoveArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        ((MoveArguments *)pFrame->m_pNextVariables)->runArrivalCallback = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 7: {
        PlaceItemArguments *place = (PlaceItemArguments *)pFrame->m_pNextVariables;
        ((volatile DrinkServiceFrame *)service)->guestApproachResult = ((MoveArguments *)place)->result;
        {
            volatile Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_Frame *vargs = (volatile Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_Frame *)place;
            vargs->item = variables->glass;
            vargs->dropPoint = variables->guestGlassSpot;
            vargs->copyDirection = 1;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_fc);
        return SC_CONTINUE;
    }
    case 8:
        ScriptImports.Item__Enablepickup(variables->glass, 0);
        {
            DrinkServedMessage message = { variables->glass };
            SF.SendCommand(variables->drinkRecipient, MSG_evm02_drinkserved, &message, pSS->m_rThis);
        }
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
    case 10:
    case 11:
    case 13:
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 14:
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

void M02_M02_Waiter_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Waiter_UnpackStaticResources(ScriptState *pSS) {
}

f32 M02_M02_Waiter_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M02_M02_Waiter_IdleState;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Waiter_IdleState_on_evm02_servedrink(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_servedrink_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Waiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->eventFlags & 2)) {
        pScriptVariables->drinkRecipient = payload->drinkRecipient;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Waiter_ServeDrinkState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M02_M02_Waiter_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_servedrink:
        M02_M02_Waiter_IdleState_on_evm02_servedrink(pSS, msg, pData);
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

f32 M02_M02_Waiter_IdleState_run(ScriptState *pSS) {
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
