#include "openblood/decompiled.h"
#include "M09_M09_Civilian.h"
#include "module-support.h"

#define M09_M09_PASSEDOUT_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    REF passOutSpot; \
    REF alarm; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state5NextState; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state6NextState; \
    s32 wakeSound; \
    anim passOutAnim; \
    anim wakeAnimation; \
    anim throwUpFirst; \
    u8 unknown2E6[2];

typedef struct {
    M09_M09_PASSEDOUT_VARIABLES
} M09_M09_Passedout_Variables;
typedef char check_m09_m09_passedout_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Passedout_Variables) == 0x2e8) ? 1 : -1];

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
} M09_M09_Passedout_LieDownState_run_Frame;
typedef char check_m09_m09_passedout_liedownstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Passedout_LieDownState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 attempts;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Passedout_SnoringState_run_Frame;
typedef char check_m09_m09_passedout_snoringstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Passedout_SnoringState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 attempts;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Passedout_ThrowUpState_run_Frame;
typedef char check_m09_m09_passedout_throwupstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Passedout_ThrowUpState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Passedout_WalkToSnoreSpotState_run_Frame;
typedef char check_m09_m09_passedout_walktosnorespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Passedout_WalkToSnoreSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Passedout_WalkToThrowUpSpotState_run_Frame;
typedef char check_m09_m09_passedout_walktothrowupspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Passedout_WalkToThrowUpSpotState_run_Frame) == 0x18) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Civilian_KeyholeReactionState;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandlePickedUpWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_CoupleChatState;
extern const STATECONTROLLER M09_M09_Civilian_DeclineDrinkState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtTargetUnlessFighting_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayStandAnimation_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_root_enter_fc;
extern const STATECONTROLLER M09_M09_Civilian_WalkToToiletState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayGestureAnimations_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_WarnHitmanState;
extern const SCRIPTCREATOR __ob_script_M09_M09_Civilian;
extern const STATECONTROLLER M09_M09_Civilian_root;
extern const STATECONTROLLER M09_M09_Civilian_DrinkState;
extern const STATECONTROLLER M09_M09_Civilian_WeddingGuestState;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M09_M09_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M09_M09_Passedout_PassedOutState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_PassedOutState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_LieDownState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_LieDownState_run_fc;
const STATECONTROLLER M09_M09_Passedout_LieDownState;
const FUNCTIONCONTROLLER M09_M09_Passedout_SnoringState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_SnoringState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_SnoringState_run_fc;
const STATECONTROLLER M09_M09_Passedout_SnoringState;
const FUNCTIONCONTROLLER M09_M09_Passedout_ThrowUpState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_ThrowUpState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_ThrowUpState_run_fc;
const STATECONTROLLER M09_M09_Passedout_ThrowUpState;
const STATECONTROLLER M09_M09_Passedout_PassedOutState;
const FUNCTIONCONTROLLER M09_M09_Passedout_WalkToSnoreSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_WalkToSnoreSpotState_run_fc;
const STATECONTROLLER M09_M09_Passedout_WalkToSnoreSpotState;
const FUNCTIONCONTROLLER M09_M09_Passedout_WalkToThrowUpSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_WalkToThrowUpSpotState_run_fc;
const STATECONTROLLER M09_M09_Passedout_WalkToThrowUpSpotState;
const FUNCTIONCONTROLLER M09_M09_Passedout_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_OnFleeEnded_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M09_M09_Passedout_root_run_fc;
const STATECONTROLLER M09_M09_Passedout_root;
f32 M09_M09_Passedout_PassedOutState_enter(ScriptState *pSS);
f32 M09_M09_Passedout_PassedOutState_destroy(ScriptState *pSS);
f32 M09_M09_Passedout_LieDownState_enter(ScriptState *pSS);
f32 M09_M09_Passedout_LieDownState_run(ScriptState *pSS);
f32 M09_M09_Passedout_SnoringState_enter(ScriptState *pSS);
f32 M09_M09_Passedout_SnoringState_destroy(ScriptState *pSS);
f32 M09_M09_Passedout_SnoringState_run(ScriptState *pSS);
f32 M09_M09_Passedout_ThrowUpState_enter(ScriptState *pSS);
f32 M09_M09_Passedout_ThrowUpState_destroy(ScriptState *pSS);
f32 M09_M09_Passedout_ThrowUpState_run(ScriptState *pSS);
f32 M09_M09_Passedout_WalkToSnoreSpotState_enter(ScriptState *pSS);
f32 M09_M09_Passedout_WalkToSnoreSpotState_run(ScriptState *pSS);
f32 M09_M09_Passedout_WalkToThrowUpSpotState_enter(ScriptState *pSS);
f32 M09_M09_Passedout_WalkToThrowUpSpotState_run(ScriptState *pSS);
f32 M09_M09_Passedout_root_enter(ScriptState *pSS);
void M09_M09_Passedout_Imports(ScriptState *pSS);
f32 M09_M09_Passedout_OnFleeEnded(ScriptState *pSS);
f32 M09_M09_Passedout_OnFleeStarted(ScriptState *pSS);
f32 M09_M09_Passedout_root_run(ScriptState *pSS);
void M09_M09_Passedout_StaticImports(ScriptState *pSS);
void M09_M09_Passedout_Initialize(void);
void M09_M09_Passedout_UnpackResources(ScriptState *pSS);
void M09_M09_Passedout_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Passedout_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M09_M09_Civilian_AdjustFinalPerceptionLevel_fc,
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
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
    &M09_M09_Passedout_OnFleeStarted_fc,
    &M09_M09_Passedout_OnFleeEnded_fc,
    &Alllevels_Armed_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc,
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
    &Alllevels_Armed_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Armed_SetThreatAndObjectResponseStates_fc,
    &Alllevels_Armed_AfterInterestResponse_fc,
    &M09_M09_Civilian_PlayGestureAnimations_fc,
    &M09_M09_Civilian_PlayStandAnimation_fc,
    &M09_M09_Civilian_LookAtTargetUnlessFighting_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_CopyActorToReference = 50
};
static const STATECONTROLLER *const M09_M09_Passedout_virtual_states[] = {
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
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
    &M09_M09_Civilian_WeddingGuestState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
};
const FUNCTIONCONTROLLER M09_M09_Passedout_PassedOutState_enter_fc = { M09_M09_Passedout_PassedOutState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_PassedOutState_destroy_fc = { M09_M09_Passedout_PassedOutState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_LieDownState_enter_fc = { M09_M09_Passedout_LieDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_LieDownState_run_fc = { M09_M09_Passedout_LieDownState_run, sizeof(M09_M09_Passedout_LieDownState_run_Frame), SC_LOCALS_SIZE(M09_M09_Passedout_LieDownState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_SnoringState_enter_fc = { M09_M09_Passedout_SnoringState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_SnoringState_destroy_fc = { M09_M09_Passedout_SnoringState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_SnoringState_run_fc = { M09_M09_Passedout_SnoringState_run, sizeof(M09_M09_Passedout_SnoringState_run_Frame), SC_LOCALS_SIZE(M09_M09_Passedout_SnoringState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_ThrowUpState_enter_fc = { M09_M09_Passedout_ThrowUpState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_ThrowUpState_destroy_fc = { M09_M09_Passedout_ThrowUpState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_ThrowUpState_run_fc = { M09_M09_Passedout_ThrowUpState_run, sizeof(M09_M09_Passedout_ThrowUpState_run_Frame), SC_LOCALS_SIZE(M09_M09_Passedout_ThrowUpState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_WalkToSnoreSpotState_enter_fc = { M09_M09_Passedout_WalkToSnoreSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_WalkToSnoreSpotState_run_fc = { M09_M09_Passedout_WalkToSnoreSpotState_run, sizeof(M09_M09_Passedout_WalkToSnoreSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Passedout_WalkToSnoreSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_WalkToThrowUpSpotState_enter_fc = { M09_M09_Passedout_WalkToThrowUpSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_WalkToThrowUpSpotState_run_fc = { M09_M09_Passedout_WalkToThrowUpSpotState_run, sizeof(M09_M09_Passedout_WalkToThrowUpSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Passedout_WalkToThrowUpSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_root_enter_fc = { M09_M09_Passedout_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_OnFleeEnded_fc = { M09_M09_Passedout_OnFleeEnded, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_OnFleeStarted_fc = { M09_M09_Passedout_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Passedout_root_run_fc = { M09_M09_Passedout_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Passedout_root = { &M09_M09_Passedout_root_run_fc, &M09_M09_Passedout_root_enter_fc, 0, 0, M09_M09_Passedout_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Passedout_LieDownState = { &M09_M09_Passedout_LieDownState_run_fc, &M09_M09_Passedout_LieDownState_enter_fc, 0, 0, M09_M09_Passedout_functions, 3, 7, &M09_M09_Passedout_PassedOutState, 0 };
const STATECONTROLLER M09_M09_Passedout_SnoringState = { &M09_M09_Passedout_SnoringState_run_fc, &M09_M09_Passedout_SnoringState_enter_fc, &M09_M09_Passedout_SnoringState_destroy_fc, 0, M09_M09_Passedout_functions, 3, 7, &M09_M09_Passedout_PassedOutState, 0 };
const STATECONTROLLER M09_M09_Passedout_ThrowUpState = { &M09_M09_Passedout_ThrowUpState_run_fc, &M09_M09_Passedout_ThrowUpState_enter_fc, &M09_M09_Passedout_ThrowUpState_destroy_fc, 0, M09_M09_Passedout_functions, 3, 7, &M09_M09_Passedout_PassedOutState, 0 };
const STATECONTROLLER M09_M09_Passedout_PassedOutState = { &SuspendState_run_fc, &M09_M09_Passedout_PassedOutState_enter_fc, &M09_M09_Passedout_PassedOutState_destroy_fc, 0, M09_M09_Passedout_functions, 2, 7, &M09_M09_Passedout_root, 0 };
const STATECONTROLLER M09_M09_Passedout_WalkToSnoreSpotState = { &M09_M09_Passedout_WalkToSnoreSpotState_run_fc, &M09_M09_Passedout_WalkToSnoreSpotState_enter_fc, 0, 0, M09_M09_Passedout_functions, 3, 7, &M09_M09_Passedout_PassedOutState, 0 };
const STATECONTROLLER M09_M09_Passedout_WalkToThrowUpSpotState = { &M09_M09_Passedout_WalkToThrowUpSpotState_run_fc, &M09_M09_Passedout_WalkToThrowUpSpotState_enter_fc, 0, 0, M09_M09_Passedout_functions, 3, 7, &M09_M09_Passedout_PassedOutState, 0 };
static const SCRIPTIMPORT M09_M09_Passedout_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Passedout_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 wakeSoundHandle;
    u8 unknown4[56];
} M09_M09_Passedout_SnoringState_Variables;
typedef char check_m09_m09_passedout_snoringstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Passedout_SnoringState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 wakeSoundHandle;
    u8 unknown4[56];
} M09_M09_Passedout_ThrowUpState_Variables;
typedef char check_m09_m09_passedout_throwupstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Passedout_ThrowUpState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Passedout_SnoringState_Variables snoringState;
    M09_M09_Passedout_ThrowUpState_Variables throwUpState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Passedout_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Passedout = {
    "M09_M09_Passedout",
    sizeof(M09_M09_Passedout_Variables),
    sizeof(M09_M09_Passedout_StateVariables),
    &M09_M09_Passedout_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Passedout_virtual_states,
    0,
    M09_M09_Passedout_Initialize,
    M09_M09_Passedout_statics,
    M09_M09_Passedout_Imports,
    M09_M09_Passedout_StaticImports,
    M09_M09_Passedout_UnpackResources,
    M09_M09_Passedout_UnpackStaticResources,
    M09_M09_Passedout_properties
};



enum { VState_UnconsciousState = 2 };

f32 M09_M09_Passedout_PassedOutState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        pScriptVariables->lookAtEnabled = 0;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Dangerous;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Passedout_PassedOutState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Passedout_LieDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Passedout_LieDownState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Passedout_LieDownState_run_Children;

f32 M09_M09_Passedout_LieDownState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PassedOutVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Passedout_Variables, idleState)];
        const STATECONTROLLER *resumeState;
        u8 pad_02C[SC_MEMBER_OFFSET(M09_M09_Passedout_Variables, passOutSpot) - SC_MEMBER_OFFSET(M09_M09_Passedout_Variables, approachSource)];
        REF passOutSpot;
        u8 pad_2D0[SC_MEMBER_OFFSET(M09_M09_Passedout_Variables, passOutAnim) - SC_MEMBER_OFFSET(M09_M09_Passedout_Variables, alarm)];
        anim passOutAnim;
    };
    struct PassOutFrame {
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
    struct PlaySpotAnimArgs {
        LocalVarEntry header;
        s32 mode;
        s32 flags;
        volatile anim clip;
        u16 pad_1E;
        uptr spot;
    };
    struct ToggleFlagArgs {
        LocalVarEntry header;
        u32 value;
    };
    struct ClearFacingArgs {
        LocalVarEntry header;
        uptr target;
    };
    typedef char check_po_s2_layout[(sizeof(void *) != 4 || (sizeof(struct PassedOutVars) == 0x2E4 && sizeof(struct PassOutFrame) == 0x1C && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct FaceSpotArgs) == 0x20 && sizeof(struct PlaySpotAnimArgs) == 0x24 && sizeof(struct ToggleFlagArgs) == 0x18 && sizeof(struct ClearFacingArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Passedout_LieDownState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct PassedOutVars *vars = (struct PassedOutVars *)pSS->m_pScriptVariables;
    struct PassOutFrame *frame = (struct PassOutFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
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
    case 1: {
        volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->passOutSpot;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct FaceSpotArgs *faceArgs = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
        REF spot = vars->passOutSpot;
        frame->moveResult = ((const struct MoveToSpotArgs *)faceArgs)->result;
        faceArgs->target = spot;
        faceArgs->flags.b0 = 0;
        ((volatile struct FaceSpotArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct PlaySpotAnimArgs *animArgs = (volatile struct PlaySpotAnimArgs *)pFrame->m_pNextVariables;
        frame->flags.b0 = ((const struct FaceSpotArgs *)animArgs)->result.b0;
        animArgs->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Yawn");
        {
            volatile struct PlaySpotAnimArgs *vargs = (volatile struct PlaySpotAnimArgs *)pFrame->m_pNextVariables;
            vargs->spot = ((const volatile struct PassedOutVars *)vars)->passOutSpot;
            vargs->flags = 0;
            vargs->mode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct PlaySpotAnimArgs *animArgs = (volatile struct PlaySpotAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->passOutAnim;
        animArgs->spot = vars->passOutSpot;
        animArgs->flags = 0;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((struct ToggleFlagArgs *)pFrame->m_pNextVariables)->value = 0;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 6:
        ((struct ClearFacingArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 7:
        ScriptImports.Zhm3Actor__Disableragdollanddieanim(pSS->m_rThis);
        vars->resumeState = &M09_M09_Passedout_SnoringState;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            SC_VIRTUAL_STATE(pSS, VState_UnconsciousState);
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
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

f32 M09_M09_Passedout_SnoringState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Passedout_SnoringState;
        ScriptImports.Zhm3Actor__Addmouthemitter(pSS->m_rThis, pScriptVariables->alarm);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Passedout_SnoringState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_SnoringState_Variables *pStateVariables;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Removemouthemitter(pSS->m_rThis, pScriptVariables->alarm);
        ScriptImports.Audio__Stopsound(pStateVariables->wakeSoundHandle);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Passedout_SnoringState_run_Children;

f32 M09_M09_Passedout_SnoringState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimationArguments;
    typedef struct {
        LocalVarEntry header;
        volatile s8 attempts;
    } WakeFrame;
    enum { PlayOnce = 1,
        MaxAttempts = 2,
        AnimationDone = 1 << 8 };
    LocalVarEntry *pFrame;
    WakeFrame *frame;
    M09_M09_Passedout_Variables *variables;
    M09_M09_Passedout_SnoringState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    frame = (WakeFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M09_M09_Passedout_SnoringState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Passedout_SnoringState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->attempts = 0;
    case 2:
    case 12:
next_attempt:
        if (frame->attempts < MaxAttempts) {
            SF.SendCommand(variables->alarm, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            pFrame->m_lFunctionIndex = 4;
            return 0.2f;
        }
    case 13:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Passedout_LieDownState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4: {
        AnimationArguments *animation = (AnimationArguments *)pFrame->m_pNextVariables;
        animation->mode = PlayOnce;
        animation->clip = variables->wakeAnimation;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        state->wakeSoundHandle = ScriptImports.Audio__Playsound3D(variables->wakeSound, pSS->m_rThis);
        pFrame->m_lFunctionIndex = 6;
        return 0.7f;
    case 6:
        SF.SendCommand(variables->alarm, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 2.3f;
    case 8:
        SF.SendCommand(variables->alarm, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
    case 10:
        if (!(variables->status & AnimationDone) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 10;
            return SC_YIELD;
        }
    case 11:
        frame->attempts++;
        if (!__ob_rt_check_timeout(pSS, 12)) {
            goto next_attempt;
        }
        return 0.0f;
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

f32 M09_M09_Passedout_ThrowUpState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Passedout_ThrowUpState;
        ScriptImports.Zhm3Actor__Addmouthemitter(pSS->m_rThis, pScriptVariables->alarm);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Passedout_ThrowUpState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_ThrowUpState_Variables *pStateVariables;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Removemouthemitter(pSS->m_rThis, pScriptVariables->alarm);
        ScriptImports.Audio__Stopsound(pStateVariables->wakeSoundHandle);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Passedout_ThrowUpState_run_Children;

f32 M09_M09_Passedout_ThrowUpState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 blendTime;
        anim clip;
        REF alignTo;
    } AlignedAnimationArguments;
    typedef char check_aligned_animation[(sizeof(void *) != 4 || sizeof(AlignedAnimationArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile s8 attempts;
    } WakeFrame;
    enum { PlayOnce = 1,
        MaxAttempts = 3,
        AnimationDone = 1 << 8 };
    LocalVarEntry *pFrame;
    WakeFrame *frame;
    M09_M09_Passedout_Variables *variables;
    M09_M09_Passedout_ThrowUpState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    frame = (WakeFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M09_M09_Passedout_ThrowUpState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Passedout_ThrowUpState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->attempts = 0;
    case 2:
    case 12:
next_attempt:
        if (frame->attempts < MaxAttempts) {
            SF.SendCommand(variables->alarm, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
            pFrame->m_lFunctionIndex = 4;
            return 0.2f;
        }
    case 13:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Passedout_LieDownState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4: {
        volatile AlignedAnimationArguments *animation =
            (volatile AlignedAnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = variables->throwUpFirst;
        animation->alignTo = (REF)variables->state6NextState;
        animation->blendTime = 10.0f;
        animation->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc);
        return SC_CONTINUE;
    }
    case 5:
        state->wakeSoundHandle = ScriptImports.Audio__Playsound3D(variables->wakeSound, pSS->m_rThis);
        pFrame->m_lFunctionIndex = 6;
        return 0.7f;
    case 6:
        SF.SendCommand(variables->alarm, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 2.3f;
    case 8:
        SF.SendCommand(variables->alarm, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
    case 10:
        if (!(variables->status & AnimationDone) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 10;
            return SC_YIELD;
        }
    case 11:
        frame->attempts++;
        if (!__ob_rt_check_timeout(pSS, 12)) {
            goto next_attempt;
        }
        return 0.0f;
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

f32 M09_M09_Passedout_WalkToSnoreSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Passedout_WalkToSnoreSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Passedout_WalkToSnoreSpotState_run_Children;

f32 M09_M09_Passedout_WalkToSnoreSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_WalkToSnoreSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Passedout_WalkToSnoreSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Passedout_WalkToSnoreSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Passedout_WalkToSnoreSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state5NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Passedout_SnoringState;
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

f32 M09_M09_Passedout_WalkToThrowUpSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Passedout_WalkToThrowUpSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Passedout_WalkToThrowUpSpotState_run_Children;

f32 M09_M09_Passedout_WalkToThrowUpSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_WalkToThrowUpSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Passedout_WalkToThrowUpSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Passedout_WalkToThrowUpSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Passedout_WalkToThrowUpSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state6NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Passedout_ThrowUpState;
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

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Passedout_root_enter_Children;

f32 M09_M09_Passedout_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Passedout_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Passedout_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2: {
        typedef struct {
            LocalVarEntry header;
            const STATECONTROLLER **enterStates;
            u16 enterCount;
            u16 exitCount;
            const STATECONTROLLER *nextState;
        } StateArguments;
        M09_M09_Passedout_Variables *variables = pScriptVariables;
        anim sleep;

        variables->wakeAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/ThrowUp_02");
        variables->throwUpFirst = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/ThrowUp_01");
        sleep = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sleep_SitDown");
        ((StateArguments *)pFrame->m_pNextVariables)->nextState = &M09_M09_Passedout_WalkToSnoreSpotState;
        variables->passOutAnim = sleep;
        variables->moveSet = resume;
    }
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Passedout_Imports(ScriptState *pSS) {
    M09_M09_Passedout_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->state5NextState, sizeof(pScriptVariables->state5NextState));
    SF.Input(&pScriptVariables->state6NextState, sizeof(pScriptVariables->state6NextState));
    SF.Input(&pScriptVariables->passOutSpot, sizeof(pScriptVariables->passOutSpot));
    SF.Input(&pScriptVariables->alarm, sizeof(pScriptVariables->alarm));
    SF.Input(&pScriptVariables->wakeSound, sizeof(pScriptVariables->wakeSound));
}

f32 M09_M09_Passedout_OnFleeEnded(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = eMoveSet_DRUNK;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Passedout_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Passedout_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = eMoveSet_NORMAL;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Passedout_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Passedout_root_enter_fc);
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

void M09_M09_Passedout_StaticImports(ScriptState *pSS) {
}

void M09_M09_Passedout_Initialize(void) {
}

void M09_M09_Passedout_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Passedout_UnpackStaticResources(ScriptState *pSS) {
}
