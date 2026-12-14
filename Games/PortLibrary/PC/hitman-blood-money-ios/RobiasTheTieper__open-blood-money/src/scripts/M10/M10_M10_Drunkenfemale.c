#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M10_M10_DRUNKENFEMALE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 triggerFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 proposalDone : 1; \
            u8 playedSound : 1; \
            u8 hitmanEnteredArea : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 state5Area; \
    s32 state2Area; \
    s32 triggerArea; \
    REF item2; \
    REF sound; \
    s32 wanderWaypointA; \
    s32 wanderWaypointB; \
    REF destination2; \
    REF destination3; \
    s32 state2Sound; \
    s32 state6Sound; \
    REF importedRef2C0; \
    REF activateTarget; \
    REF partner2; \
    anim riseClip; \
    anim listen1; \
    anim listen2; \
    anim listen4; \
    u16 standAnim; \
    anim clip; \
    anim talk1; \
    anim talk2; \
    anim talk4; \
    u8 unknown2DE[2]; \
    REF shown;

typedef struct {
    M10_M10_DRUNKENFEMALE_VARIABLES
} M10_M10_Drunkenfemale_Variables;
typedef char check_m10_m10_drunkenfemale_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_Variables) == 0x2e4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 inside;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Drunkenfemale_IsObjectInsideBox_Frame;
typedef char check_m10_m10_drunkenfemale_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim clip;
    u8 unknown16[2];
} M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame;
typedef char check_m10_m10_drunkenfemale_playidleanimationunlessindialog_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minVal;
    s32 maxVal;
    s32 randomValue;
} M10_M10_Drunkenfemale_RandomIntInRange_Frame;
typedef char check_m10_m10_drunkenfemale_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M10_M10_Drunkenfemale_WalkToDestinationState_run_Frame;
typedef char check_m10_m10_drunkenfemale_walktodestinationstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_WalkToDestinationState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
    s32 secondCallResult;
} M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Frame;
typedef char check_m10_m10_drunkenfemale_wanderbetweenwaypointsstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M10_M10_Drunkenfemale_WalkToActivationSpotState_run_Frame;
typedef char check_m10_m10_drunkenfemale_walktoactivationspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_WalkToActivationSpotState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_IndecentProposalState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_IndecentProposalState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_IndecentProposalState_run_fc;
const STATECONTROLLER M10_M10_Drunkenfemale_IndecentProposalState;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_PlaySoundState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_PlaySoundState_run_fc;
const STATECONTROLLER M10_M10_Drunkenfemale_PlaySoundState;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_run_fc;
const STATECONTROLLER M10_M10_Drunkenfemale_GetUpWhenHitmanNearState;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WalkToDestinationState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WalkToDestinationState_run_fc;
const STATECONTROLLER M10_M10_Drunkenfemale_WalkToDestinationState;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WanderBetweenWaypointsState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_fc;
const STATECONTROLLER M10_M10_Drunkenfemale_WanderBetweenWaypointsState;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_OnFleeEnded_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_root_run_fc;
const STATECONTROLLER M10_M10_Drunkenfemale_root;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_SleepingState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_SleepingState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_SleepingState_run_fc;
const STATECONTROLLER M10_M10_Drunkenfemale_SleepingState;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WalkToActivationSpotState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WalkToActivationSpotState_run_fc;
const STATECONTROLLER M10_M10_Drunkenfemale_WalkToActivationSpotState;
f32 M10_M10_Drunkenfemale_IndecentProposalState_enter(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_IndecentProposalState_destroy(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_IndecentProposalState_run(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_root_enter(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_PlaySoundState_enter(ScriptState *pSS);
void M10_M10_Drunkenfemale_PlaySoundState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_PlaySoundState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Drunkenfemale_PlaySoundState_run(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_enter(ScriptState *pSS);
void M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_on_checkdistanceleave(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_run(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_WalkToDestinationState_enter(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_WalkToDestinationState_run(ScriptState *pSS);
void M10_M10_Drunkenfemale_Imports(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_WanderBetweenWaypointsState_enter(ScriptState *pSS);
void M10_M10_Drunkenfemale_WanderBetweenWaypointsState_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_WanderBetweenWaypointsState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_WanderBetweenWaypointsState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Drunkenfemale_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Drunkenfemale_OnFleeEnded(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_OnFleeStarted(ScriptState *pSS);
void M10_M10_Drunkenfemale_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_root_run(ScriptState *pSS);
void M10_M10_Drunkenfemale_StaticImports(ScriptState *pSS);
void M10_M10_Drunkenfemale_Initialize(void);
f32 M10_M10_Drunkenfemale_SetIdleState(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_SleepingState_enter(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_SleepingState_destroy(ScriptState *pSS);
void M10_M10_Drunkenfemale_SleepingState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_SleepingState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_SleepingState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Drunkenfemale_SleepingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Drunkenfemale_SleepingState_run(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_WalkToActivationSpotState_enter(ScriptState *pSS);
f32 M10_M10_Drunkenfemale_WalkToActivationSpotState_run(ScriptState *pSS);
void M10_M10_Drunkenfemale_UnpackResources(ScriptState *pSS);
void M10_M10_Drunkenfemale_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Drunkenfemale_functions[] = {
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
    &M10_M10_Drunkenfemale_OnFleeStarted_fc,
    &M10_M10_Drunkenfemale_OnFleeEnded_fc,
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
    &M10_M10_Drunkenfemale_IsObjectInsideBox_fc,
    &M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Drunkenfemale_virtual_states[] = {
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
    &M10_M10_Drunkenfemale_PlaySoundState,
    &M10_M10_Drunkenfemale_IndecentProposalState,
    &M10_M10_Drunkenfemale_WalkToActivationSpotState,
};
enum {
    VState_DeadState = 3
};
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_IndecentProposalState_enter_fc = { M10_M10_Drunkenfemale_IndecentProposalState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_IndecentProposalState_destroy_fc = { M10_M10_Drunkenfemale_IndecentProposalState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_IndecentProposalState_run_fc = { M10_M10_Drunkenfemale_IndecentProposalState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_root_enter_fc = { M10_M10_Drunkenfemale_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_PlaySoundState_enter_fc = { M10_M10_Drunkenfemale_PlaySoundState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_PlaySoundState_run_fc = { M10_M10_Drunkenfemale_PlaySoundState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_enter_fc = { M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_run_fc = { M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WalkToDestinationState_enter_fc = { M10_M10_Drunkenfemale_WalkToDestinationState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WalkToDestinationState_run_fc = { M10_M10_Drunkenfemale_WalkToDestinationState_run, sizeof(M10_M10_Drunkenfemale_WalkToDestinationState_run_Frame), SC_LOCALS_SIZE(M10_M10_Drunkenfemale_WalkToDestinationState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WanderBetweenWaypointsState_enter_fc = { M10_M10_Drunkenfemale_WanderBetweenWaypointsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_fc = { M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run, sizeof(M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Frame), SC_LOCALS_SIZE(M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_RandomIntInRange_fc = { M10_M10_Drunkenfemale_RandomIntInRange, sizeof(M10_M10_Drunkenfemale_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Drunkenfemale_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_IsObjectInsideBox_fc = { M10_M10_Drunkenfemale_IsObjectInsideBox, sizeof(M10_M10_Drunkenfemale_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Drunkenfemale_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_OnFleeEnded_fc = { M10_M10_Drunkenfemale_OnFleeEnded, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_OnFleeStarted_fc = { M10_M10_Drunkenfemale_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc = { M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog, sizeof(M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_root_run_fc = { M10_M10_Drunkenfemale_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *state;
} M10_M10_Drunkenfemale_SetIdleState_Frame;
typedef char check_m10_m10_drunkenfemale_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_SetIdleState_Frame) == 0x18) ? 1 : -1];
static unsigned short M10_M10_Drunkenfemale_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Drunkenfemale_SetIdleState_Frame, state), SC_MEMBER_END(M10_M10_Drunkenfemale_SetIdleState_Frame, state), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_SetIdleState_fc = { M10_M10_Drunkenfemale_SetIdleState, sizeof(M10_M10_Drunkenfemale_SetIdleState_Frame), 0, M10_M10_Drunkenfemale_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_SleepingState_enter_fc = { M10_M10_Drunkenfemale_SleepingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_SleepingState_destroy_fc = { M10_M10_Drunkenfemale_SleepingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_SleepingState_run_fc = { M10_M10_Drunkenfemale_SleepingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WalkToActivationSpotState_enter_fc = { M10_M10_Drunkenfemale_WalkToActivationSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Drunkenfemale_WalkToActivationSpotState_run_fc = { M10_M10_Drunkenfemale_WalkToActivationSpotState_run, sizeof(M10_M10_Drunkenfemale_WalkToActivationSpotState_run_Frame), SC_LOCALS_SIZE(M10_M10_Drunkenfemale_WalkToActivationSpotState_run_Frame, unknown14), 0 };
const STATECONTROLLER M10_M10_Drunkenfemale_root = { &M10_M10_Drunkenfemale_root_run_fc, &M10_M10_Drunkenfemale_root_enter_fc, 0, 0, M10_M10_Drunkenfemale_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Drunkenfemale_IndecentProposalState = { &M10_M10_Drunkenfemale_IndecentProposalState_run_fc, &M10_M10_Drunkenfemale_IndecentProposalState_enter_fc, &M10_M10_Drunkenfemale_IndecentProposalState_destroy_fc, 0, M10_M10_Drunkenfemale_functions, 2, 5, &M10_M10_Drunkenfemale_root, 0 };
const STATECONTROLLER M10_M10_Drunkenfemale_PlaySoundState = { &M10_M10_Drunkenfemale_PlaySoundState_run_fc, &M10_M10_Drunkenfemale_PlaySoundState_enter_fc, 0, M10_M10_Drunkenfemale_PlaySoundState_messages, M10_M10_Drunkenfemale_functions, 2, 5, &M10_M10_Drunkenfemale_root, 0 };
const STATECONTROLLER M10_M10_Drunkenfemale_GetUpWhenHitmanNearState = { &M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_run_fc, &M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_enter_fc, 0, M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_messages, M10_M10_Drunkenfemale_functions, 2, 5, &M10_M10_Drunkenfemale_root, 0 };
const STATECONTROLLER M10_M10_Drunkenfemale_WalkToDestinationState = { &M10_M10_Drunkenfemale_WalkToDestinationState_run_fc, &M10_M10_Drunkenfemale_WalkToDestinationState_enter_fc, 0, 0, M10_M10_Drunkenfemale_functions, 2, 5, &M10_M10_Drunkenfemale_root, 0 };
const STATECONTROLLER M10_M10_Drunkenfemale_WanderBetweenWaypointsState = { &M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_fc, &M10_M10_Drunkenfemale_WanderBetweenWaypointsState_enter_fc, 0, M10_M10_Drunkenfemale_WanderBetweenWaypointsState_messages, M10_M10_Drunkenfemale_functions, 2, 5, &M10_M10_Drunkenfemale_root, 0 };
const STATECONTROLLER M10_M10_Drunkenfemale_SleepingState = { &M10_M10_Drunkenfemale_SleepingState_run_fc, &M10_M10_Drunkenfemale_SleepingState_enter_fc, &M10_M10_Drunkenfemale_SleepingState_destroy_fc, M10_M10_Drunkenfemale_SleepingState_messages, M10_M10_Drunkenfemale_functions, 2, 5, &M10_M10_Drunkenfemale_root, 0 };
const STATECONTROLLER M10_M10_Drunkenfemale_WalkToActivationSpotState = { &M10_M10_Drunkenfemale_WalkToActivationSpotState_run_fc, &M10_M10_Drunkenfemale_WalkToActivationSpotState_enter_fc, 0, 0, M10_M10_Drunkenfemale_functions, 2, 5, &M10_M10_Drunkenfemale_root, 0 };
static const SCRIPTIMPORT M10_M10_Drunkenfemale_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Drunkenfemale_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 hitmanNear : 1;
            u8 : 7;
        };
    };
    u8 flags0Pad[3];
    u8 unknown4[56];
} M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_Variables;
typedef char check_m10_m10_drunkenfemale_getupwhenhitmannearstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 sourceRef;
    u8 unknown4[56];
} M10_M10_Drunkenfemale_SleepingState_Variables;
typedef char check_m10_m10_drunkenfemale_sleepingstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Drunkenfemale_SleepingState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_Variables getUpWhenHitmanNearState;
    M10_M10_Drunkenfemale_SleepingState_Variables sleepingState;
    Alllevels_Civilian_StateVariables inherited;
} M10_M10_Drunkenfemale_StateVariables;

const SCRIPTCREATOR __ob_script_M10_M10_Drunkenfemale = {
    "M10_M10_Drunkenfemale",
    sizeof(M10_M10_Drunkenfemale_Variables),
    sizeof(M10_M10_Drunkenfemale_StateVariables),
    &M10_M10_Drunkenfemale_root,
    &__ob_script_Alllevels_Civilian,
    M10_M10_Drunkenfemale_virtual_states,
    M10_M10_Drunkenfemale_ProcessMessage,
    M10_M10_Drunkenfemale_Initialize,
    M10_M10_Drunkenfemale_statics,
    M10_M10_Drunkenfemale_Imports,
    M10_M10_Drunkenfemale_StaticImports,
    M10_M10_Drunkenfemale_UnpackResources,
    M10_M10_Drunkenfemale_UnpackStaticResources,
    M10_M10_Drunkenfemale_properties
};



f32 M10_M10_Drunkenfemale_IndecentProposalState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Interesting;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Drunkenfemale_IndecentProposalState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Dialog__Stopdialog();
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog;
    M10_M10_Drunkenfemale_SetIdleState_Frame M10_M10_Drunkenfemale_SetIdleState;
} M10_M10_Drunkenfemale_IndecentProposalState_run_Children;

f32 M10_M10_Drunkenfemale_IndecentProposalState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M10_M10_Drunkenfemale_IndecentProposalState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    M10_M10_Drunkenfemale_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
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
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m10_drunkfemaleapproaches, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Dialog__Startdialog(pSS->m_rThis, variables->partner2, "/M10/Dialogue/IndecentProposal/M10_ID_", "CFF", "HM");
        ((M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame *)pFrame->m_pNextVariables)->clip = variables->talk1;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    case 3:
        ((M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame *)pFrame->m_pNextVariables)->clip = variables->talk2;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    case 4:
        ((M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame *)pFrame->m_pNextVariables)->clip = variables->listen1;
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    case 5:
        ((M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame *)pFrame->m_pNextVariables)->clip = variables->listen2;
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    case 6:
        ((M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame *)pFrame->m_pNextVariables)->clip = variables->listen4;
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    case 7:
        ((M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame *)pFrame->m_pNextVariables)->clip = variables->talk4;
        __ob_rt_call(pSS, pFrame, 8, &M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    case 8:
    case 9:
    case 10:
    case 12:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        case 11:
            pFrame->m_lFunctionIndex = 12;
            return 0.0f;
        }
    case 13:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Item__Setowner(0, variables->item2);
        ScriptImports.Item__Setowner(variables->partner2, variables->item2);
        variables->proposalDone = 1;
        ((volatile M10_M10_Drunkenfemale_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Drunkenfemale_WalkToDestinationState;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 14, &M10_M10_Drunkenfemale_SetIdleState_fc);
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

typedef union {
    LocalVarEntry header;
    M10_M10_Drunkenfemale_SetIdleState_Frame M10_M10_Drunkenfemale_SetIdleState;
} M10_M10_Drunkenfemale_root_enter_Children;

f32 M10_M10_Drunkenfemale_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Drunkenfemale_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Drunkenfemale_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag290_0 = 1;
        pScriptVariables->clip = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/_Special/StripDance_FallAsleep");
        pScriptVariables->riseClip = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Crouch_Rise/From_Stomach_Fast");
        pScriptVariables->standAnim = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Drunk/Stand");
        pScriptVariables->talk1 = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Talk_Listen/Talk_01");
        pScriptVariables->talk2 = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Talk_Listen/Talk_02");
        pScriptVariables->talk4 = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Talk_Listen/Talk_04");
        pScriptVariables->listen1 = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Talk_Listen/Listen_01");
        pScriptVariables->listen2 = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Talk_Listen/Listen_02");
        pScriptVariables->listen4 = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Talk_Listen/Listen_04");
        pScriptVariables->playedSound = 0;
        pScriptVariables->proposalDone = 0;
        pScriptVariables->hitmanEnteredArea = 0;
        pScriptVariables->moveSet = eMoveSet_DRUNK;
        SF.SendCommand(pScriptVariables->sound, MSG_deactivatesound, NULL, (*(ScriptReference *)&pSS->m_rThis));
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((M10_M10_Drunkenfemale_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Drunkenfemale_WanderBetweenWaypointsState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Drunkenfemale_SetIdleState_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Drunkenfemale_PlaySoundState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Interesting;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Drunkenfemale_PlaySoundState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    M10_M10_Drunkenfemale_SetIdleState_Frame *callFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Drunkenfemale_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->area == pScriptVariables->state2Area) {
        callFrame->state = &M10_M10_Drunkenfemale_GetUpWhenHitmanNearState;
        __ob_rt_call(pSS, &callFrame->header, 4, &M10_M10_Drunkenfemale_SetIdleState_fc);
    }
    SF.Free(callFrame);
}

void M10_M10_Drunkenfemale_PlaySoundState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Drunkenfemale_PlaySoundState_on_checkinsideenter(pSS, msg, pData);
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

f32 M10_M10_Drunkenfemale_PlaySoundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Drunkenfemale_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Drunkenfemale_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->playedSound = 1;
        ScriptImports.Audio__Playsound3D(pScriptVariables->state2Sound, pSS->m_rThis);
        pFrame->m_lFunctionIndex = 2;
        return 10.0f;
    case 2:
        ((M10_M10_Drunkenfemale_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Drunkenfemale_GetUpWhenHitmanNearState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Drunkenfemale_SetIdleState_fc);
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

f32 M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_Variables *pStateVariables;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->stateFlags &= 0xFE;
        pScriptVariables->perception.level = eInterestlevel_Interesting;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->stateFlags |= 1;
}

void M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_on_checkdistanceleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->stateFlags &= 0xFE;
}

void M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkdistanceenter:
        M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_on_checkdistanceenter(pSS, MSG_checkdistanceenter, pData);
        return;
    case MSG_checkdistanceleave:
        M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_on_checkdistanceleave(pSS, MSG_checkdistanceleave, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    M10_M10_Drunkenfemale_SetIdleState_Frame M10_M10_Drunkenfemale_SetIdleState;
} M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_run_Children;

f32 M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_run(ScriptState *pSS) {
    typedef struct {
        u8 hitmanNear : 1;
        u8 : 7;
    } GetUpState;
    enum { ChildFrameSize = sizeof(M10_M10_Drunkenfemale_GetUpWhenHitmanNearState_run_Children),
        PlayOnce = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    const M10_M10_Drunkenfemale_Variables *variables;
    const GetUpState *state;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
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
    case 1: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *rise = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        rise->clip = variables->riseClip;
        rise->playbackMode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 2:
        if (state->hitmanNear) {
            ((M10_M10_Drunkenfemale_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Drunkenfemale_IndecentProposalState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Drunkenfemale_SetIdleState_fc);
            return SC_CONTINUE;
        case 3:;
        } else {
            ((M10_M10_Drunkenfemale_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Drunkenfemale_WanderBetweenWaypointsState;
            __ob_rt_call(pSS, pFrame, 4, &M10_M10_Drunkenfemale_SetIdleState_fc);
            return SC_CONTINUE;
        case 4:;
        }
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

f32 M10_M10_Drunkenfemale_WalkToDestinationState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Interesting;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Drunkenfemale_SetIdleState_Frame M10_M10_Drunkenfemale_SetIdleState;
} M10_M10_Drunkenfemale_WalkToDestinationState_run_Children;

f32 M10_M10_Drunkenfemale_WalkToDestinationState_run(ScriptState *pSS) {
    enum { DRUNKENFEMALE_HitmanInsideTrigger = 1 << 3 };
    enum { CallFrameSize = sizeof(M10_M10_Drunkenfemale_WalkToDestinationState_run_Children) };
    const f32 waitForEvent = SC_YIELD;
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_WalkToDestinationState_run_Frame *frame;
    M10_M10_Drunkenfemale_Variables *variables;
    LocalVarEntry *allocated;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Drunkenfemale_WalkToDestinationState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->destination2;
        approach->followUp = NULL;
        approach->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->approachResult =
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        variables->skipFacingHitman = 1;
    case 3:
        if (!(variables->triggerFlags & DRUNKENFEMALE_HitmanInsideTrigger) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 3;
            return waitForEvent;
        }
        ((M10_M10_Drunkenfemale_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Drunkenfemale_WalkToActivationSpotState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Drunkenfemale_SetIdleState_fc);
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

void M10_M10_Drunkenfemale_Imports(ScriptState *pSS) {
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
    SF.Input(&pScriptVariables->wanderWaypointA, sizeof(pScriptVariables->wanderWaypointA));
    SF.Input(&pScriptVariables->wanderWaypointB, sizeof(pScriptVariables->wanderWaypointB));
    SF.Input(&pScriptVariables->item2, sizeof(pScriptVariables->item2));
    SF.Input(&pScriptVariables->destination2, sizeof(pScriptVariables->destination2));
    SF.Input(&pScriptVariables->destination3, sizeof(pScriptVariables->destination3));
    SF.Input(&pScriptVariables->sound, sizeof(pScriptVariables->sound));
    SF.Input(&pScriptVariables->triggerArea, sizeof(pScriptVariables->triggerArea));
    SF.Input(&pScriptVariables->state5Area, sizeof(pScriptVariables->state5Area));
    SF.Input(&pScriptVariables->state2Area, sizeof(pScriptVariables->state2Area));
    SF.Input(&pScriptVariables->importedRef2C0, sizeof(pScriptVariables->importedRef2C0));
    SF.Input(&pScriptVariables->shown, sizeof(pScriptVariables->shown));
    SF.Input(&pScriptVariables->activateTarget, sizeof(pScriptVariables->activateTarget));
    SF.Input(&pScriptVariables->state6Sound, sizeof(pScriptVariables->state6Sound));
    SF.Input(&pScriptVariables->state2Sound, sizeof(pScriptVariables->state2Sound));
}

f32 M10_M10_Drunkenfemale_WanderBetweenWaypointsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Interesting;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Drunkenfemale_WanderBetweenWaypointsState_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Drunkenfemale_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Drunkenfemale_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->state = &M10_M10_Drunkenfemale_IndecentProposalState;
    __ob_rt_call(pSS, &callFrame->header, 7, &M10_M10_Drunkenfemale_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Drunkenfemale_WanderBetweenWaypointsState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    M10_M10_Drunkenfemale_SetIdleState_Frame *callFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Drunkenfemale_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->area == pScriptVariables->state5Area) && !(pScriptVariables->triggerFlags & 6)) {
        callFrame->state = &M10_M10_Drunkenfemale_PlaySoundState;
        __ob_rt_call(pSS, &callFrame->header, 6, &M10_M10_Drunkenfemale_SetIdleState_fc);
    }
    SF.Free(callFrame);
}

void M10_M10_Drunkenfemale_WanderBetweenWaypointsState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Drunkenfemale_WanderBetweenWaypointsState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkdistanceenter:
        M10_M10_Drunkenfemale_WanderBetweenWaypointsState_on_checkdistanceenter(pSS, MSG_checkdistanceenter, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Children;

f32 M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    s32 waypointTarget;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Drunkenfemale_WanderBetweenWaypointsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = pScriptVariables->wanderWaypointA;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        vframe->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next2;
            vargs->clip = pScriptVariables->standAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        waypointTarget = pScriptVariables->wanderWaypointB;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        next = pFrame->m_pNextVariables;
        vframe->secondCallResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = pScriptVariables->standAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

f32 M10_M10_Drunkenfemale_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Drunkenfemale_RandomIntInRange_Frame *vframe;
    s32 minVal2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Drunkenfemale_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Drunkenfemale_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minVal2 = vframe->minVal;
        frame->randomValue = (s32)((f32)minVal2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxVal - vframe->minVal) + 1)));
        if (vframe->randomValue > vframe->maxVal) {
            frame->randomValue = vframe->maxVal;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Drunkenfemale_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Drunkenfemale_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Drunkenfemale_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Drunkenfemale_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->inside = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Drunkenfemale_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->triggerArea) {
        pScriptVariables->hitmanEnteredArea = 1;
    }
}

void M10_M10_Drunkenfemale_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->triggerArea) {
        pScriptVariables->hitmanEnteredArea = 0;
    }
}

f32 M10_M10_Drunkenfemale_OnFleeEnded(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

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

f32 M10_M10_Drunkenfemale_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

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

void M10_M10_Drunkenfemale_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Drunkenfemale_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M10_M10_Drunkenfemale_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    const volatile M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Drunkenfemale_PlayIdleAnimationUnlessInDialog_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *playback = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)next;
            playback->clip = vframe->clip;
            playback->playbackMode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
        return SC_CONTINUE;
    case 2:
        if (pScriptVariables->idleAnimation != 0) {
        case 3:
        case 4:
        case 6:
            if (!(pScriptVariables->status & BASEFUNC_STATUS_LINK_ANIM_ENDED) && ScriptImports.Dialog__Isplaying() != 0) {
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                pFrame->m_lFunctionIndex = 6;
                return 0.0f;
            } else {
            case 7:
resume_case_7:
                if (!(pScriptVariables->status & BASEFUNC_STATUS_LINK_ANIM_ENDED)) {
                    ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
                }
                break;
            }
        }
        goto resume_case_7;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Drunkenfemale_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Drunkenfemale_root_enter_fc);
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

void M10_M10_Drunkenfemale_StaticImports(ScriptState *pSS) {
}

void M10_M10_Drunkenfemale_Initialize(void) {
}

f32 M10_M10_Drunkenfemale_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Drunkenfemale_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Drunkenfemale_SetIdleState_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->state;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Drunkenfemale_SleepingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;
    M10_M10_Drunkenfemale_SleepingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->sourceRef = 0;
        ScriptImports.Zactor__Setsleeping(pSS->m_rThis);
        pScriptVariables->perception.level = eInterestlevel_Dangerous;
        pScriptVariables->visionSuppressed = 1;
        pScriptVariables->hearingSuppressed = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Drunkenfemale_SleepingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_SleepingState_Variables *pStateVariables;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->visionSuppressed = 0;
        pScriptVariables->hearingSuppressed = 0;
        ScriptImports.Zactor__Setawake(pSS->m_rThis);
        ScriptImports.Audio__Stopsound(pStateVariables->sourceRef);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Drunkenfemale_SleepingState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Drunkenfemale_SleepingState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Drunkenfemale_SleepingState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M10_M10_Drunkenfemale_SleepingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        M10_M10_Drunkenfemale_SleepingState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_lnkanimend:
        M10_M10_Drunkenfemale_SleepingState_on_lnkanimend(pSS, msg, pData);
        return;
    }
    M10_M10_Drunkenfemale_SleepingState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M10_M10_Drunkenfemale_SleepingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;
    M10_M10_Drunkenfemale_SleepingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->sourceRef = ScriptImports.Audio__Playsound3D(pScriptVariables->state6Sound, pSS->m_rThis);
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Drunkenfemale_WalkToActivationSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Drunkenfemale_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Interesting;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M10_M10_Drunkenfemale_SetIdleState_Frame M10_M10_Drunkenfemale_SetIdleState;
} M10_M10_Drunkenfemale_WalkToActivationSpotState_run_Children;

f32 M10_M10_Drunkenfemale_WalkToActivationSpotState_run(ScriptState *pSS) {
    typedef enum { MoveInProgress = 0,
        MoveFailed = 1,
        MoveFinished = 2 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        MoveResult approachResult;
    } ApproachFrame;
    enum { CallFrameSize = sizeof(M10_M10_Drunkenfemale_WalkToActivationSpotState_run_Children),
        FullBody = 0 };
    LocalVarEntry *pFrame;
    const M10_M10_Drunkenfemale_Variables *variables;
    LocalVarEntry *allocated;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach;
    volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *segment;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->destination3;
        approach->followUp = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((ApproachFrame *)pFrame)->approachResult =
            ((MoveResult)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        ScriptImports.Zgeom__Makeactive(variables->shown);
        SF.SendCommand(variables->sound, MSG_activatesound, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendCommand(variables->activateTarget, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 1.0f;
    case 5:
        segment = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
        segment->clip = variables->clip;
        segment->playbackMode = FullBody;
        segment->from = 0.0f;
        segment->to = -1.0f;
        segment->speed = 0.7f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ((M10_M10_Drunkenfemale_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Drunkenfemale_SleepingState;
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Drunkenfemale_SetIdleState_fc);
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

void M10_M10_Drunkenfemale_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Drunkenfemale_UnpackStaticResources(ScriptState *pSS) {
}
