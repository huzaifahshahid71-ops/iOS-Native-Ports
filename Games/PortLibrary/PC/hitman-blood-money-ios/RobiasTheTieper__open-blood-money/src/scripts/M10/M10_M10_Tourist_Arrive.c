#include "openblood/decompiled.h"
#include "payloads.h"
#include "M10_M10_Civilian.h"
#include "Alllevels/Civilian.h"

#define M10_M10_TOURIST_ARRIVE_VARIABLES \
    M10_M10_CIVILIAN_VARIABLES \
    REF partner2;

typedef struct {
    M10_M10_TOURIST_ARRIVE_VARIABLES
} M10_M10_Tourist_Arrive_Variables;
typedef char check_m10_m10_tourist_arrive_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Tourist_Arrive_Variables) == 0x298) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Tourist_Arrive_IsObjectInsideBox_Frame;
typedef char check_m10_m10_tourist_arrive_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Tourist_Arrive_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Tourist_Arrive_RandomIntInRange_Frame;
typedef char check_m10_m10_tourist_arrive_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Tourist_Arrive_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    s32 approachResult;
} M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Frame;
typedef char check_m10_m10_tourist_arrive_chatwithpartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ShouldReactToVisibleWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ExitCar_fc;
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
extern const FUNCTIONCONTROLLER M10_M10_Civilian_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Civilian;
extern const STATECONTROLLER M10_M10_Civilian_root;
void M10_M10_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_PassengerArrivedState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_PassengerArrivedState_run_fc;
const STATECONTROLLER M10_M10_Tourist_Arrive_PassengerArrivedState;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_ChatWithPartnerState_run_fc;
const STATECONTROLLER M10_M10_Tourist_Arrive_ChatWithPartnerState;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_ExitCarState_run_fc;
const STATECONTROLLER M10_M10_Tourist_Arrive_ExitCarState;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_root_run_fc;
const STATECONTROLLER M10_M10_Tourist_Arrive_root;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_ChangeState_fc;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_RideInCarState_run_fc;
const STATECONTROLLER M10_M10_Tourist_Arrive_RideInCarState;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_TeleportIntoCarState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_TeleportIntoCarState_run_fc;
const STATECONTROLLER M10_M10_Tourist_Arrive_TeleportIntoCarState;
f32 M10_M10_Tourist_Arrive_PassengerArrivedState_enter(ScriptState *pSS);
f32 M10_M10_Tourist_Arrive_PassengerArrivedState_run(ScriptState *pSS);
f32 M10_M10_Tourist_Arrive_ChatWithPartnerState_run(ScriptState *pSS);
f32 M10_M10_Tourist_Arrive_root_enter(ScriptState *pSS);
f32 M10_M10_Tourist_Arrive_ExitCarState_run(ScriptState *pSS);
void M10_M10_Tourist_Arrive_Imports(ScriptState *pSS);
f32 M10_M10_Tourist_Arrive_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Tourist_Arrive_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Tourist_Arrive_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Tourist_Arrive_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Tourist_Arrive_root_run(ScriptState *pSS);
void M10_M10_Tourist_Arrive_StaticImports(ScriptState *pSS);
void M10_M10_Tourist_Arrive_Initialize(void);
f32 M10_M10_Tourist_Arrive_ChangeState(ScriptState *pSS);
void M10_M10_Tourist_Arrive_UnpackResources(ScriptState *pSS);
void M10_M10_Tourist_Arrive_UnpackStaticResources(ScriptState *pSS);
void M10_M10_Tourist_Arrive_RideInCarState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Tourist_Arrive_RideInCarState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Tourist_Arrive_RideInCarState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Tourist_Arrive_RideInCarState_on_m10_teleportintocar(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Tourist_Arrive_RideInCarState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Tourist_Arrive_RideInCarState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Tourist_Arrive_RideInCarState_run(ScriptState *pSS);
f32 M10_M10_Tourist_Arrive_TeleportIntoCarState_enter(ScriptState *pSS);
void M10_M10_Tourist_Arrive_TeleportIntoCarState_on_m10_teleportintocar(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Tourist_Arrive_TeleportIntoCarState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Tourist_Arrive_TeleportIntoCarState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Tourist_Arrive_functions[] = {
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
    &M10_M10_Tourist_Arrive_IsObjectInsideBox_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Tourist_Arrive_virtual_states[] = {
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
    &M10_M10_Tourist_Arrive_ExitCarState,
    &M10_M10_Tourist_Arrive_ChatWithPartnerState,
};
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_PassengerArrivedState_enter_fc = { M10_M10_Tourist_Arrive_PassengerArrivedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_PassengerArrivedState_run_fc = { M10_M10_Tourist_Arrive_PassengerArrivedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_ChatWithPartnerState_run_fc = { M10_M10_Tourist_Arrive_ChatWithPartnerState_run, sizeof(M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Frame), SC_LOCALS_SIZE(M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Frame, resultFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_root_enter_fc = { M10_M10_Tourist_Arrive_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_ExitCarState_run_fc = { M10_M10_Tourist_Arrive_ExitCarState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_RandomIntInRange_fc = { M10_M10_Tourist_Arrive_RandomIntInRange, sizeof(M10_M10_Tourist_Arrive_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Tourist_Arrive_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_IsObjectInsideBox_fc = { M10_M10_Tourist_Arrive_IsObjectInsideBox, sizeof(M10_M10_Tourist_Arrive_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Tourist_Arrive_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_root_run_fc = { M10_M10_Tourist_Arrive_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *idleState;
} M10_M10_Tourist_Arrive_ChangeState_Frame;
typedef char check_m10_m10_tourist_arrive_changestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Tourist_Arrive_ChangeState_Frame) == 0x18) ? 1 : -1];
static unsigned short M10_M10_Tourist_Arrive_ChangeState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Tourist_Arrive_ChangeState_Frame, idleState), SC_MEMBER_END(M10_M10_Tourist_Arrive_ChangeState_Frame, idleState), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_ChangeState_fc = { M10_M10_Tourist_Arrive_ChangeState, sizeof(M10_M10_Tourist_Arrive_ChangeState_Frame), 0, M10_M10_Tourist_Arrive_ChangeState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_RideInCarState_run_fc = { M10_M10_Tourist_Arrive_RideInCarState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_TeleportIntoCarState_enter_fc = { M10_M10_Tourist_Arrive_TeleportIntoCarState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Tourist_Arrive_TeleportIntoCarState_run_fc = { M10_M10_Tourist_Arrive_TeleportIntoCarState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M10_M10_Tourist_Arrive_root = { &M10_M10_Tourist_Arrive_root_run_fc, &M10_M10_Tourist_Arrive_root_enter_fc, 0, 0, M10_M10_Tourist_Arrive_functions, 1, 6, &M10_M10_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Tourist_Arrive_PassengerArrivedState = { &M10_M10_Tourist_Arrive_PassengerArrivedState_run_fc, &M10_M10_Tourist_Arrive_PassengerArrivedState_enter_fc, 0, 0, M10_M10_Tourist_Arrive_functions, 2, 6, &M10_M10_Tourist_Arrive_root, 0 };
const STATECONTROLLER M10_M10_Tourist_Arrive_ChatWithPartnerState = { &M10_M10_Tourist_Arrive_ChatWithPartnerState_run_fc, 0, 0, 0, M10_M10_Tourist_Arrive_functions, 2, 6, &M10_M10_Tourist_Arrive_root, 0 };
const STATECONTROLLER M10_M10_Tourist_Arrive_ExitCarState = { &M10_M10_Tourist_Arrive_ExitCarState_run_fc, 0, 0, 0, M10_M10_Tourist_Arrive_functions, 2, 6, &M10_M10_Tourist_Arrive_root, 0 };
const STATECONTROLLER M10_M10_Tourist_Arrive_RideInCarState = { &M10_M10_Tourist_Arrive_RideInCarState_run_fc, 0, 0, M10_M10_Tourist_Arrive_RideInCarState_messages, M10_M10_Tourist_Arrive_functions, 2, 6, &M10_M10_Tourist_Arrive_root, 0 };
const STATECONTROLLER M10_M10_Tourist_Arrive_TeleportIntoCarState = { &M10_M10_Tourist_Arrive_TeleportIntoCarState_run_fc, &M10_M10_Tourist_Arrive_TeleportIntoCarState_enter_fc, 0, M10_M10_Tourist_Arrive_TeleportIntoCarState_messages, M10_M10_Tourist_Arrive_functions, 3, 6, &M10_M10_Tourist_Arrive_RideInCarState, 0 };
static const SCRIPTIMPORT M10_M10_Tourist_Arrive_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Tourist_Arrive_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 car;
    u8 unknown4[56];
} M10_M10_Tourist_Arrive_RideInCarState_Variables;
typedef char check_m10_m10_tourist_arrive_rideincarstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Tourist_Arrive_RideInCarState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 vehicle;
    u8 unknown4[56];
} M10_M10_Tourist_Arrive_TeleportIntoCarState_Variables;
typedef char check_m10_m10_tourist_arrive_teleportintocarstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Tourist_Arrive_TeleportIntoCarState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M10_M10_Tourist_Arrive_RideInCarState_Variables rideInCarState;
    M10_M10_Tourist_Arrive_TeleportIntoCarState_Variables teleportIntoCarState;
    Alllevels_Civilian_StateVariables inherited;
} M10_M10_Tourist_Arrive_StateVariables;

const SCRIPTCREATOR __ob_script_M10_M10_Tourist_Arrive = {
    "M10_M10_Tourist_Arrive",
    sizeof(M10_M10_Tourist_Arrive_Variables),
    sizeof(M10_M10_Tourist_Arrive_StateVariables),
    &M10_M10_Tourist_Arrive_root,
    &__ob_script_M10_M10_Civilian,
    M10_M10_Tourist_Arrive_virtual_states,
    M10_M10_Tourist_Arrive_ProcessMessage,
    M10_M10_Tourist_Arrive_Initialize,
    M10_M10_Tourist_Arrive_statics,
    M10_M10_Tourist_Arrive_Imports,
    M10_M10_Tourist_Arrive_StaticImports,
    M10_M10_Tourist_Arrive_UnpackResources,
    M10_M10_Tourist_Arrive_UnpackStaticResources,
    M10_M10_Tourist_Arrive_properties
};



f32 M10_M10_Tourist_Arrive_PassengerArrivedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Tourist_Arrive_ChangeState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Tourist_Arrive_ChangeState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m10_passengerarrived, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((M10_M10_Tourist_Arrive_ChangeState_Frame *)pFrame->m_pNextVariables)->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Tourist_Arrive_ChangeState_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Tourist_Arrive_PassengerArrivedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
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

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
} M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Children;

f32 M10_M10_Tourist_Arrive_ChatWithPartnerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 dialogueOption : 1;
        u8 : 7;
        const char *prefix;
        const char *speakerPostfix, *partnerPostfix;
        REF partner;
    } DialogueArguments;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        sptr approachResult;
    } ArrivalFrame;
    enum { ChildFrameSize = sizeof(M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Children),
        DialogueSucceeded = 1 };
    LocalVarEntry *pFrame;
    M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Frame *frame;
    volatile M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Frame *vframe;
    LocalVarEntry *nextFrame;
    M10_M10_Tourist_Arrive_Variables *variables;
    volatile Alllevels_Basefunc_FollowObjectWalking_Frame *approach;
    DialogueArguments *dialogue, *nextDialogue;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Tourist_Arrive_ChatWithPartnerState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        approach = (volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->partner2;
        {
            volatile Alllevels_Basefunc_FollowObjectWalking_Frame *args = (volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables;
            args->stopDistance = -150.0f;
            args->followUp = NULL;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
        return SC_CONTINUE;
    case 2:
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        dialogue = (DialogueArguments *)pFrame->m_pNextVariables;
        ((Alllevels_Human_StartDialogue_Frame *)dialogue)->prefix = "M10/Dialogue/TouristChatMF3/M10_TCMF3_";
        frame->approachResult = ((Alllevels_Basefunc_FollowObjectWalking_Frame *)dialogue)->result;
        ((Alllevels_Human_StartDialogue_Frame *)dialogue)->partner = SF.FindScriptStateByRef(variables->partner2, "alllevels.human");
        nextDialogue = (DialogueArguments *)pFrame->m_pNextVariables;
        {
            Alllevels_Human_StartDialogue_Frame *args = (Alllevels_Human_StartDialogue_Frame *)nextDialogue;
            args->speakerPostfix = "CTM";
            args->partnerPostfix = "CTF";
        }
        ((volatile Alllevels_Human_StartDialogue_Frame *)nextDialogue)->dialogueOption = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    case 3:
        vframe->resultFlags =
            (frame->resultFlags & ~DialogueSucceeded) |
            (((const volatile ArrivalFrame *)pFrame->m_pNextVariables)->resultFlags & DialogueSucceeded);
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
    M10_M10_Tourist_Arrive_ChangeState_Frame M10_M10_Tourist_Arrive_ChangeState;
} M10_M10_Tourist_Arrive_root_enter_Children;

f32 M10_M10_Tourist_Arrive_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Tourist_Arrive_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Tourist_Arrive_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Tourist_Arrive_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->carExitClips[0] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_Out_Front_Left");
        pScriptVariables->carExitClips[2] = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_Out_Back_Left");
        pScriptVariables->seatedAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Car_SitPose_LeftFront");
        ScriptImports.Silevelcontrol__Showonmap(pSS->m_rThis, 0);
        ((M10_M10_Tourist_Arrive_ChangeState_Frame *)pFrame->m_pNextVariables)->idleState = &M10_M10_Tourist_Arrive_RideInCarState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Tourist_Arrive_ChangeState_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Tourist_Arrive_ExitCarState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_ExitCar_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_ExitCar_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_ExitCar_Frame *)pFrame->m_pNextVariables)->returnState = &M10_M10_Tourist_Arrive_PassengerArrivedState;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_ExitCar_fc);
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

void M10_M10_Tourist_Arrive_Imports(ScriptState *pSS) {
    M10_M10_Tourist_Arrive_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
}

f32 M10_M10_Tourist_Arrive_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Tourist_Arrive_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Tourist_Arrive_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Tourist_Arrive_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Tourist_Arrive_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minSec2 = vframe->minSec;
        frame->randomValue = (s32)((f32)minSec2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxSec - vframe->minSec) + 1)));
        if (vframe->randomValue > vframe->maxSec) {
            frame->randomValue = vframe->maxSec;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Tourist_Arrive_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Tourist_Arrive_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Tourist_Arrive_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Tourist_Arrive_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Tourist_Arrive_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->result = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Tourist_Arrive_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Tourist_Arrive_ChangeState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Tourist_Arrive_ChangeState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->idleState = &M10_M10_Tourist_Arrive_ChatWithPartnerState;
    __ob_rt_call(pSS, &callFrame->header, 4, &M10_M10_Tourist_Arrive_ChangeState_fc);
    SF.Free(callFrame);
}

void M10_M10_Tourist_Arrive_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M10_M10_Tourist_Arrive_on_waypointnotify(pSS, msg, pData);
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

f32 M10_M10_Tourist_Arrive_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Tourist_Arrive_root_enter_fc);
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

void M10_M10_Tourist_Arrive_StaticImports(ScriptState *pSS) {
}

void M10_M10_Tourist_Arrive_Initialize(void) {
}

f32 M10_M10_Tourist_Arrive_ChangeState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Tourist_Arrive_ChangeState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Tourist_Arrive_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Tourist_Arrive_ChangeState_Frame *)pFrame;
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
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->idleState;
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

void M10_M10_Tourist_Arrive_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Tourist_Arrive_UnpackStaticResources(ScriptState *pSS) {
}

void M10_M10_Tourist_Arrive_RideInCarState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Tourist_Arrive_RideInCarState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M10_M10_Tourist_Arrive_RideInCarState_on_m10_getoutofcar(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Tourist_Arrive_ChangeState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Tourist_Arrive_ChangeState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->idleState = &M10_M10_Tourist_Arrive_ExitCarState;
    __ob_rt_call(pSS, &callFrame->header, 4, &M10_M10_Tourist_Arrive_ChangeState_fc);
    SF.Free(callFrame);
}

void M10_M10_Tourist_Arrive_RideInCarState_on_m10_teleportintocar(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m10_teleportintocar_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M10_M10_Tourist_Arrive_RideInCarState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->car = payload->car;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Tourist_Arrive_TeleportIntoCarState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Tourist_Arrive_RideInCarState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M10_M10_Tourist_Arrive_RideInCarState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        M10_M10_Tourist_Arrive_RideInCarState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_m10_teleportintocar:
        M10_M10_Tourist_Arrive_RideInCarState_on_m10_teleportintocar(pSS, msg, pData);
        return;
    case MSG_m10_getoutofcar:
        M10_M10_Tourist_Arrive_RideInCarState_on_m10_getoutofcar(pSS, msg, pData);
        return;
    case MSG_scriptlnkubanimend:
        M10_M10_Tourist_Arrive_RideInCarState_on_scriptlnkubanimend(pSS, msg, pData);
        return;
    }
    M10_M10_Tourist_Arrive_RideInCarState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M10_M10_Tourist_Arrive_RideInCarState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return SC_SUSPEND;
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

f32 M10_M10_Tourist_Arrive_TeleportIntoCarState_enter(ScriptState *pSS) {
    volatile Alllevels_Human_EnterCarSeat_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Tourist_Arrive_TeleportIntoCarState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_EnterCarSeat_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_EnterCarSeat_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Human_EnterCarSeat_Frame *)pFrame->m_pNextVariables;
        next->vehicle = pStateVariables->vehicle;
        next->seatIndex = 3;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_EnterCarSeat_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Tourist_Arrive_TeleportIntoCarState_on_m10_teleportintocar(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M10_M10_Tourist_Arrive_TeleportIntoCarState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_teleportintocar:
        M10_M10_Tourist_Arrive_TeleportIntoCarState_on_m10_teleportintocar(pSS, msg, pData);
        return;
    }
    M10_M10_Tourist_Arrive_RideInCarState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 M10_M10_Tourist_Arrive_TeleportIntoCarState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Tourist_Arrive_RideInCarState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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
