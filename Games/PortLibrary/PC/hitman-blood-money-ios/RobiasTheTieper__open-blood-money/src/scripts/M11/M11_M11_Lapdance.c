#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M11_M11_LAPDANCE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 lapdanceFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 womanSummoned : 1; \
            u8 inPosition : 1; \
            u8 danceStarted : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF approachSpot; \
    REF danceSpot; \
    REF waitSpot; \
    REF customer; \
    anim danceClip; \
    anim blendPose;

typedef struct {
    M11_M11_LAPDANCE_VARIABLES
} M11_M11_Lapdance_Variables;
typedef char check_m11_m11_lapdance_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Lapdance_Variables) == 0x2a8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 idleWaits;
    u8 unknown15[3];
    s32 approachResult;
} M11_M11_Lapdance_WaitForLapDanceRequestState_run_Frame;
typedef char check_m11_m11_lapdance_waitforlapdancerequeststate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Lapdance_WaitForLapDanceRequestState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M11_M11_Lapdance_WaitForCustomerReadyState_run_Frame;
typedef char check_m11_m11_lapdance_waitforcustomerreadystate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Lapdance_WaitForCustomerReadyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 approachResult;
    u8 unknown1C[4];
    REF danceSpot;
    u8 unknown24[12];
    v3 position;
} M11_M11_Lapdance_LapDanceState_run_Frame;
typedef char check_m11_m11_lapdance_lapdancestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Lapdance_LapDanceState_run_Frame) == 0x3c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SitDownWithAnimations_fc;
extern const STATECONTROLLER Alllevels_Human_SitState;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed;

const FUNCTIONCONTROLLER M11_M11_Lapdance_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Lapdance_state1_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Lapdance_WaitForLapDanceRequestState_run_fc;
const STATECONTROLLER M11_M11_Lapdance_WaitForLapDanceRequestState;
const FUNCTIONCONTROLLER M11_M11_Lapdance_WaitForCustomerReadyState_run_fc;
const STATECONTROLLER M11_M11_Lapdance_WaitForCustomerReadyState;
const FUNCTIONCONTROLLER M11_M11_Lapdance_IgnoreReservationsState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Lapdance_LapDanceState_run_fc;
const STATECONTROLLER M11_M11_Lapdance_LapDanceState;
const STATECONTROLLER M11_M11_Lapdance_IgnoreReservationsState;
const STATECONTROLLER M11_M11_Lapdance_state1;
const FUNCTIONCONTROLLER M11_M11_Lapdance_OnStandUp_fc;
const FUNCTIONCONTROLLER M11_M11_Lapdance_root_run_fc;
const STATECONTROLLER M11_M11_Lapdance_root;
const FUNCTIONCONTROLLER M11_M11_Lapdance_PlaySeatedAnimation_fc;
f32 M11_M11_Lapdance_root_enter(ScriptState *pSS);
void M11_M11_Lapdance_Imports(ScriptState *pSS);
void M11_M11_Lapdance_on_evm11_abortlapdance(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Lapdance_on_evm11_comeandlapdancewoman(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Lapdance_on_evm11_lapdancenow(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Lapdance_state1_enter(ScriptState *pSS);
void M11_M11_Lapdance_WaitForLapDanceRequestState_on_evm11_startlabdancenowifyoucan(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Lapdance_WaitForLapDanceRequestState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Lapdance_WaitForLapDanceRequestState_run(ScriptState *pSS);
f32 M11_M11_Lapdance_WaitForCustomerReadyState_run(ScriptState *pSS);
f32 M11_M11_Lapdance_IgnoreReservationsState_enter(ScriptState *pSS);
f32 M11_M11_Lapdance_LapDanceState_run(ScriptState *pSS);
f32 M11_M11_Lapdance_OnStandUp(ScriptState *pSS);
void M11_M11_Lapdance_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Lapdance_root_run(ScriptState *pSS);
void M11_M11_Lapdance_StaticImports(ScriptState *pSS);
void M11_M11_Lapdance_Initialize(void);
f32 M11_M11_Lapdance_PlaySeatedAnimation(ScriptState *pSS);
void M11_M11_Lapdance_UnpackResources(ScriptState *pSS);
void M11_M11_Lapdance_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Lapdance_functions[] = {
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
    &M11_M11_Lapdance_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M11_M11_Lapdance_OnStandUp_fc,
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
static const STATECONTROLLER *const M11_M11_Lapdance_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M11_M11_Lapdance_root_enter_fc = { M11_M11_Lapdance_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Lapdance_state1_enter_fc = { M11_M11_Lapdance_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Lapdance_WaitForLapDanceRequestState_run_fc = { M11_M11_Lapdance_WaitForLapDanceRequestState_run, sizeof(M11_M11_Lapdance_WaitForLapDanceRequestState_run_Frame), SC_LOCALS_SIZE(M11_M11_Lapdance_WaitForLapDanceRequestState_run_Frame, idleWaits), 0 };
const FUNCTIONCONTROLLER M11_M11_Lapdance_WaitForCustomerReadyState_run_fc = { M11_M11_Lapdance_WaitForCustomerReadyState_run, sizeof(M11_M11_Lapdance_WaitForCustomerReadyState_run_Frame), SC_LOCALS_SIZE(M11_M11_Lapdance_WaitForCustomerReadyState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Lapdance_IgnoreReservationsState_enter_fc = { M11_M11_Lapdance_IgnoreReservationsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Lapdance_LapDanceState_run_fc = { M11_M11_Lapdance_LapDanceState_run, sizeof(M11_M11_Lapdance_LapDanceState_run_Frame), SC_LOCALS_SIZE(M11_M11_Lapdance_LapDanceState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M11_M11_Lapdance_OnStandUp_fc = { M11_M11_Lapdance_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Lapdance_root_run_fc = { M11_M11_Lapdance_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Lapdance_PlaySeatedAnimation_fc = { M11_M11_Lapdance_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Lapdance_root = { &M11_M11_Lapdance_root_run_fc, &M11_M11_Lapdance_root_enter_fc, 0, 0, M11_M11_Lapdance_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M11_M11_Lapdance_WaitForLapDanceRequestState = { &M11_M11_Lapdance_WaitForLapDanceRequestState_run_fc, 0, 0, M11_M11_Lapdance_WaitForLapDanceRequestState_messages, M11_M11_Lapdance_functions, 3, 5, &M11_M11_Lapdance_state1, 0 };
const STATECONTROLLER M11_M11_Lapdance_WaitForCustomerReadyState = { &M11_M11_Lapdance_WaitForCustomerReadyState_run_fc, 0, 0, 0, M11_M11_Lapdance_functions, 3, 5, &M11_M11_Lapdance_state1, 0 };
const STATECONTROLLER M11_M11_Lapdance_LapDanceState = { &M11_M11_Lapdance_LapDanceState_run_fc, 0, 0, 0, M11_M11_Lapdance_functions, 4, 5, &M11_M11_Lapdance_IgnoreReservationsState, 0 };
const STATECONTROLLER M11_M11_Lapdance_IgnoreReservationsState = { &SuspendState_run_fc, &M11_M11_Lapdance_IgnoreReservationsState_enter_fc, 0, 0, M11_M11_Lapdance_functions, 3, 5, &M11_M11_Lapdance_state1, 0 };
const STATECONTROLLER M11_M11_Lapdance_state1 = { &SuspendState_run_fc, &M11_M11_Lapdance_state1_enter_fc, 0, 0, M11_M11_Lapdance_functions, 2, 5, &M11_M11_Lapdance_root, 0 };
static const SCRIPTIMPORT M11_M11_Lapdance_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Lapdance_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Lapdance = {
    "M11_M11_Lapdance",
    sizeof(M11_M11_Lapdance_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M11_M11_Lapdance_root,
    &__ob_script_Alllevels_Civilian,
    M11_M11_Lapdance_virtual_states,
    M11_M11_Lapdance_ProcessMessage,
    M11_M11_Lapdance_Initialize,
    M11_M11_Lapdance_statics,
    M11_M11_Lapdance_Imports,
    M11_M11_Lapdance_StaticImports,
    M11_M11_Lapdance_UnpackResources,
    M11_M11_Lapdance_UnpackStaticResources,
    M11_M11_Lapdance_properties
};

f32 M11_M11_Lapdance_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Lapdance_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->danceClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/LapDance");
        pScriptVariables->blendPose = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Blend_Pose");
        pScriptVariables->danceStarted = 0;
        pScriptVariables->womanSummoned = 0;
        pScriptVariables->civilianPerception = 1;
        pScriptVariables->armedResponse = 0;
        pScriptVariables->idleState = &M11_M11_Lapdance_WaitForLapDanceRequestState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Lapdance_Imports(ScriptState *pSS) {
    M11_M11_Lapdance_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->danceSpot, sizeof(pScriptVariables->danceSpot));
    SF.Input(&pScriptVariables->waitSpot, sizeof(pScriptVariables->waitSpot));
    SF.Input(&pScriptVariables->approachSpot, sizeof(pScriptVariables->approachSpot));
    SF.Input(&pScriptVariables->customer, sizeof(pScriptVariables->customer));
}

void M11_M11_Lapdance_on_evm11_abortlapdance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Lapdance_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->actorFlags & HUMAN_FLAG_IGNORES_RESERVATIONS) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Lapdance_WaitForLapDanceRequestState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Lapdance_on_evm11_comeandlapdancewoman(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Lapdance_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->womanSummoned = 1;
}

void M11_M11_Lapdance_on_evm11_lapdancenow(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Lapdance_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->danceStarted = 1;
}

f32 M11_M11_Lapdance_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Lapdance_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->danceStarted = 0;
        pScriptVariables->womanSummoned = 0;
        pScriptVariables->inPosition = 0;
        pScriptVariables->flag290_0 = 0;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Lapdance_WaitForLapDanceRequestState_on_evm11_startlabdancenowifyoucan(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Lapdance_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->gender == 0) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Lapdance_WaitForCustomerReadyState;
        __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Lapdance_WaitForLapDanceRequestState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_startlabdancenowifyoucan:
        M11_M11_Lapdance_WaitForLapDanceRequestState_on_evm11_startlabdancenowifyoucan(pSS, msg, pData);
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
    ScriptStateTransitionFrame stateChange;
} M11_M11_Lapdance_WaitForLapDanceRequestState_run_Children;

f32 M11_M11_Lapdance_WaitForLapDanceRequestState_run(ScriptState *pSS) {
    enum { Danced = 1,
        Called = 2,
        InPosition = 4,
        DanceRequested = 8 };
    typedef struct {
        u8 inheritedCivilian[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, getUpAnim)];
        anim standUpAnimation;
        anim queuedStandUpAnimation;
        u8 beforeAmbientAnimation[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, sitDownAnim) - SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, pickUpLeft100)];
        anim ambientAnimation;
        u8 beforeDanceMode[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, gender) - SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, seatedClip)];
        enum { DanceImmediately,
            WaitForCall } waitsForCall;
        union {
            u32 flags;
            struct { u32 danced : 1, called : 1, inPosition : 1, danceRequested : 1; } bits;
        } progress;
        REF approachSpot;
        REF danceSpot;
        REF waitSpot;
        REF customer;
        anim danceClip;
        anim blendPose;
    } LapdanceVariables;
    typedef char check_lapdance_layout[(sizeof(void *) != 4 || sizeof(LapdanceVariables) == 0x2a8) ? 1 : -1];
    enum { IdleWaits = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Lapdance_WaitForLapDanceRequestState_run_Frame *frame = (M11_M11_Lapdance_WaitForLapDanceRequestState_run_Frame *)pFrame;
    volatile M11_M11_Lapdance_WaitForLapDanceRequestState_run_Frame *vframe = (volatile M11_M11_Lapdance_WaitForLapDanceRequestState_run_Frame *)pFrame;
    LapdanceVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    LocalVarEntry *childFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Lapdance_WaitForLapDanceRequestState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Lapdance_WaitForLapDanceRequestState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->waitSpot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        childFrame = pFrame->m_pNextVariables;
        vframe->approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)childFrame)->result;
        if (variables->waitsForCall == DanceImmediately) {
            frame->idleWaits = 0;
        } else {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)childFrame)->duration = 0;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 3:
    case 6:
idle:
        if (vframe->idleWaits < IdleWaits) {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
call:
        SF.SendScriptCommand(variables->customer, MSG_evm11_comeandlapdancewoman, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Lapdance_LapDanceState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    case 5:
        frame->idleWaits = vframe->idleWaits + 1;
        if (!__ob_rt_check_timeout(pSS, 6)) {
            goto idle;
        }
        return 0.0f;
    case 7:
        goto call;
    case 9:
    case 12:
    default:
advance:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 10:
        if (variables->progress.flags & Called) {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
        goto advance;
    case 11:
        variables->progress.bits.called = 0;
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Lapdance_LapDanceState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Lapdance_WaitForCustomerReadyState_run_Children;

f32 M11_M11_Lapdance_WaitForCustomerReadyState_run(ScriptState *pSS) {
    enum { Danced = 1,
        Called = 2,
        InPosition = 4,
        DanceRequested = 8 };
    typedef struct {
        u8 inheritedCivilian[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, getUpAnim)];
        anim standUpAnimation;
        anim queuedStandUpAnimation;
        u8 beforeAmbientAnimation[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, sitDownAnim) - SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, pickUpLeft100)];
        anim ambientAnimation;
        u8 beforeDanceMode[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, gender) - SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, seatedClip)];
        enum { DanceImmediately,
            WaitForCall } waitsForCall;
        union {
            u32 flags;
            struct { u32 danced : 1, called : 1, inPosition : 1, danceRequested : 1; } bits;
        } progress;
        REF approachSpot;
        REF danceSpot;
        REF waitSpot;
        REF customer;
        anim danceClip;
        anim blendPose;
    } LapdanceVariables;
    typedef char check_lapdance_layout[(sizeof(void *) != 4 || sizeof(LapdanceVariables) == 0x2a8) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Lapdance_WaitForCustomerReadyState_run_Frame *vframe = (volatile M11_M11_Lapdance_WaitForCustomerReadyState_run_Frame *)pFrame;
    LapdanceVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    LocalVarEntry *childFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Lapdance_WaitForCustomerReadyState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Lapdance_WaitForCustomerReadyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->waitSpot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        childFrame = pFrame->m_pNextVariables;
        vframe->approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)childFrame)->result;
        if (variables->waitsForCall == DanceImmediately) {
            pFrame->m_lFunctionIndex = 3;
            return 1.0f;
        }
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)childFrame)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        SF.SendScriptCommand(variables->customer, MSG_evm11_comeandlapdancewoman, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Lapdance_LapDanceState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
    case 7:
    default:
advance:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 6:
        if (variables->progress.flags & Called) {
            variables->progress.bits.called = 0;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Lapdance_LapDanceState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto advance;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Lapdance_IgnoreReservationsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
} M11_M11_Lapdance_LapDanceState_run_Children;

f32 M11_M11_Lapdance_LapDanceState_run(ScriptState *pSS) {
    enum { Danced = 1,
        Called = 2,
        InPosition = 4,
        DanceRequested = 8 };
    typedef struct {
        u8 inheritedCivilian[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, getUpAnim)];
        anim standUpAnimation;
        anim queuedStandUpAnimation;
        u8 beforeAmbientAnimation[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, sitDownAnim) - SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, pickUpLeft100)];
        anim ambientAnimation;
        u8 beforeDanceMode[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, gender) - SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, seatedClip)];
        enum { DanceImmediately,
            WaitForCall } waitsForCall;
        union {
            u32 flags;
            struct { u32 danced : 1, called : 1, inPosition : 1, danceRequested : 1; } bits;
        } progress;
        REF approachSpot;
        REF danceSpot;
        REF waitSpot;
        REF customer;
        anim danceClip;
        anim blendPose;
    } LapdanceVariables;
    typedef char check_lapdance_layout[(sizeof(void *) != 4 || sizeof(LapdanceVariables) == 0x2a8) ? 1 : -1];
    typedef enum { MovementFailed,
        MovementSucceeded } MovementResult;
    typedef struct {
        LocalVarEntry header;
        MovementResult moveResult;
        s32 approachResult;
        MovementResult danceApproachResult;
        REF danceSpot;
        v3 direction;
        v3 position;
    } DanceFrame;
    enum { StandingBodyPosition = 0,
        LapdanceBodyPosition = 3 };
    const f32 waitDistanceBehindSpot = -130.0f;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    LapdanceVariables *variables = pSS->m_pScriptVariables;
    DanceFrame *dance = (DanceFrame *)pFrame;
    volatile M11_M11_Lapdance_LapDanceState_run_Frame *liveDance = (volatile M11_M11_Lapdance_LapDanceState_run_Frame *)pFrame;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Lapdance_LapDanceState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Lapdance_LapDanceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->waitsForCall == DanceImmediately) {
            dance->danceSpot = variables->danceSpot;
            ScriptImports.Zgeom__Getposdir(liveDance->danceSpot, &dance->position, &dance->direction);
            ScriptImports.Math__Vscalar(&dance->direction, &dance->direction, waitDistanceBehindSpot);
            ScriptImports.Math__Vadd(&dance->position, &dance->position, &dance->direction);
            {
                volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *args = (volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
                args->destination = liveDance->position;
                args->followUp = NULL;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        } else {
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = variables->approachSpot;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 2:
        dance->moveResult = ((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        SF.SendScriptCommand(variables->customer, MSG_evm11_comeandlapdancewoman, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        variables->progress.bits.inPosition = 1;
        variables->progress.bits.danced = 0;
        {
            volatile Alllevels_Human_SitDownWithAnimations_Frame *args = (volatile Alllevels_Human_SitDownWithAnimations_Frame *)pFrame->m_pNextVariables;
            args->duration = 0;
            args->usePoint = variables->danceSpot;
            args->bodyPosition = StandingBodyPosition;
            args->staySeated = 0;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_SitDownWithAnimations_fc);
        return SC_CONTINUE;
    case 4:
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 5:
        dance->approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->danceSpot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 7:
        dance->danceApproachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        variables->ambientAnimation = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        variables->progress.bits.inPosition = 1;
        variables->progress.bits.danced = 0;
        variables->standUpAnimation = variables->blendPose;
        variables->queuedStandUpAnimation = variables->blendPose;
        {
            volatile Alllevels_Human_SitDownWithAnimations_Frame *args = (volatile Alllevels_Human_SitDownWithAnimations_Frame *)pFrame->m_pNextVariables;
            args->duration = 0;
            args->usePoint = variables->danceSpot;
            args->bodyPosition = LapdanceBodyPosition;
            args->staySeated = 0;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_SitDownWithAnimations_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Lapdance_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Lapdance_Variables *pScriptVariables;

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
        pScriptVariables->danceStarted = 0;
        pScriptVariables->womanSummoned = 0;
        pScriptVariables->inPosition = 0;
        pScriptVariables->flag290_0 = 0;
        SF.SendScriptCommand(pScriptVariables->customer, MSG_evm11_abortlapdance, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Lapdance_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_comeandlapdancewoman:
        M11_M11_Lapdance_on_evm11_comeandlapdancewoman(pSS, msg, pData);
        return;
    case MSG_evm11_abortlapdance:
        M11_M11_Lapdance_on_evm11_abortlapdance(pSS, msg, pData);
        return;
    case MSG_evm11_lapdancenow:
        M11_M11_Lapdance_on_evm11_lapdancenow(pSS, msg, pData);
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

f32 M11_M11_Lapdance_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Lapdance_root_enter_fc);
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

void M11_M11_Lapdance_StaticImports(ScriptState *pSS) {
}

void M11_M11_Lapdance_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Lapdance_PlaySeatedAnimation_Children;

f32 M11_M11_Lapdance_PlaySeatedAnimation(ScriptState *pSS) {
    enum { Danced = 1,
        Called = 2,
        InPosition = 4,
        DanceRequested = 8 };
    typedef struct {
        u8 inheritedCivilian[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, getUpAnim)];
        anim standUpAnimation;
        anim queuedStandUpAnimation;
        u8 beforeAmbientAnimation[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, sitDownAnim) - SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, pickUpLeft100)];
        anim ambientAnimation;
        u8 beforeDanceMode[SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, gender) - SC_MEMBER_OFFSET(M11_M11_Lapdance_Variables, seatedClip)];
        enum { DanceImmediately,
            WaitForCall } waitsForCall;
        union {
            u32 flags;
            struct { u32 danced : 1, called : 1, inPosition : 1, danceRequested : 1; } bits;
        } progress;
        REF approachSpot;
        REF danceSpot;
        REF waitSpot;
        REF customer;
        anim danceClip;
        anim blendPose;
    } LapdanceVariables;
    typedef char check_lapdance_layout[(sizeof(void *) != 4 || sizeof(LapdanceVariables) == 0x2a8) ? 1 : -1];
    enum { DancePlaybackMode = 1,
        SitPlaybackMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    LapdanceVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Lapdance_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Lapdance_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->waitsForCall == DanceImmediately) {
            if (variables->progress.flags & InPosition) {
                variables->progress.bits.inPosition = 0;
                {
                    volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
                    args->playbackMode = SitPlaybackMode;
                }
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
                return SC_CONTINUE;
            }
        case 3:
            if (variables->progress.flags & DanceRequested) {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->danceClip;
                    args->playbackMode = DancePlaybackMode;
                }
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
poll:
            pFrame->m_lFunctionIndex = 8;
            return 0.1f;
        } else {
            SF.SendScriptCommand(variables->customer, MSG_evm11_lapdancenow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->danceClip;
            args->playbackMode = DancePlaybackMode;
        }
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 2:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
        args->playbackMode = DancePlaybackMode;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
        args->playbackMode = DancePlaybackMode;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        variables->progress.bits.danced = 1;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Lapdance_WaitForLapDanceRequestState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        goto poll;
    case 10:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        variables->standUpAnimation = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        variables->progress.bits.danced = 1;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Lapdance_WaitForLapDanceRequestState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 11:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Lapdance_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Lapdance_UnpackStaticResources(ScriptState *pSS) {
}
