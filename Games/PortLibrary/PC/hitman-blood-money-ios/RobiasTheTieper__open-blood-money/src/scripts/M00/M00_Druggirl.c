#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M00_DRUGGIRL_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    REF commandTarget; \
    REF distanceTarget; \
    REF point1; \
    REF point2; \
    s32 tripSound; \
    anim tripFrontAnim; \
    anim panicAnim; \
    REF hideObject;

typedef struct {
    M00_DRUGGIRL_VARIABLES
} M00_Druggirl_Variables;
typedef char check_m00_druggirl_variables[(sizeof(void *) != 4 || sizeof(M00_Druggirl_Variables) == 0x2ac) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
} M00_Druggirl_PlayBlackoutReactionSpeech_Frame;
typedef char check_m00_druggirl_playblackoutreactionspeech_frame[(sizeof(void *) != 4 || sizeof(M00_Druggirl_PlayBlackoutReactionSpeech_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runToWaypointResult;
} M00_Druggirl_RunToHideState_run_Frame;
typedef char check_m00_druggirl_runtohidestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Druggirl_RunToHideState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 res1;
    s32 res2;
} M00_Druggirl_PatrolAfterRepairState_run_Frame;
typedef char check_m00_druggirl_patrolafterrepairstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Druggirl_PatrolAfterRepairState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 endTime;
    s32 moveResult;
} M00_Druggirl_AmbientIdleState_run_Frame;
typedef char check_m00_druggirl_ambientidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Druggirl_AmbientIdleState_run_Frame) == 0x1c) ? 1 : -1];

extern f32 M00_Druggirl_savedStatic0;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetAlertTarget_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern u8 Alllevels_Human_savedBodyReported;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
extern anim Alllevels_Human_savedAnim_UpperBody_Sedated;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;

const FUNCTIONCONTROLLER M00_Druggirl_RunToHideState_enter_fc;
const FUNCTIONCONTROLLER M00_Druggirl_RunToHideState_destroy_fc;
const FUNCTIONCONTROLLER M00_Druggirl_RunToHideState_run_fc;
const STATECONTROLLER M00_Druggirl_RunToHideState;
const FUNCTIONCONTROLLER M00_Druggirl_root_enter_fc;
const FUNCTIONCONTROLLER M00_Druggirl_TripAndFallState_enter_fc;
const FUNCTIONCONTROLLER M00_Druggirl_TripAndFallState_destroy_fc;
const FUNCTIONCONTROLLER M00_Druggirl_TripAndFallState_run_fc;
const STATECONTROLLER M00_Druggirl_TripAndFallState;
const FUNCTIONCONTROLLER M00_Druggirl_PatrolAfterRepairState_enter_fc;
const FUNCTIONCONTROLLER M00_Druggirl_PatrolAfterRepairState_run_fc;
const STATECONTROLLER M00_Druggirl_PatrolAfterRepairState;
const FUNCTIONCONTROLLER M00_Druggirl_RecoverFromUnconsciousness_fc;
const FUNCTIONCONTROLLER M00_Druggirl_PlayBlackoutReactionSpeech_fc;
const FUNCTIONCONTROLLER M00_Druggirl_AmbientIdleState_enter_fc;
const FUNCTIONCONTROLLER M00_Druggirl_AmbientIdleState_run_fc;
const STATECONTROLLER M00_Druggirl_AmbientIdleState;
const FUNCTIONCONTROLLER M00_Druggirl_root_run_fc;
const STATECONTROLLER M00_Druggirl_root;
const FUNCTIONCONTROLLER M00_Druggirl_BlackoutReactionState_enter_fc;
const FUNCTIONCONTROLLER M00_Druggirl_BlackoutReactionState_destroy_fc;
const FUNCTIONCONTROLLER M00_Druggirl_BlackoutReactionState_run_fc;
const STATECONTROLLER M00_Druggirl_BlackoutReactionState;
f32 M00_Druggirl_RunToHideState_enter(ScriptState *pSS);
f32 M00_Druggirl_RunToHideState_destroy(ScriptState *pSS);
void M00_Druggirl_RunToHideState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Druggirl_RunToHideState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Druggirl_RunToHideState_run(ScriptState *pSS);
f32 M00_Druggirl_root_enter(ScriptState *pSS);
void M00_Druggirl_Imports(ScriptState *pSS);
f32 M00_Druggirl_TripAndFallState_enter(ScriptState *pSS);
f32 M00_Druggirl_TripAndFallState_destroy(ScriptState *pSS);
f32 M00_Druggirl_TripAndFallState_run(ScriptState *pSS);
void M00_Druggirl_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Druggirl_on_m00_girlcoli(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Druggirl_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Druggirl_PatrolAfterRepairState_enter(ScriptState *pSS);
f32 M00_Druggirl_PatrolAfterRepairState_run(ScriptState *pSS);
f32 M00_Druggirl_RecoverFromUnconsciousness(ScriptState *pSS);
void M00_Druggirl_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Druggirl_PlayBlackoutReactionSpeech(ScriptState *pSS);
f32 M00_Druggirl_AmbientIdleState_enter(ScriptState *pSS);
f32 M00_Druggirl_AmbientIdleState_run(ScriptState *pSS);
f32 M00_Druggirl_root_run(ScriptState *pSS);
void M00_Druggirl_StaticImports(ScriptState *pSS);
void M00_Druggirl_Initialize(void);
f32 M00_Druggirl_BlackoutReactionState_enter(ScriptState *pSS);
f32 M00_Druggirl_BlackoutReactionState_destroy(ScriptState *pSS);
void M00_Druggirl_BlackoutReactionState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Druggirl_BlackoutReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Druggirl_BlackoutReactionState_run(ScriptState *pSS);
void M00_Druggirl_UnpackResources(ScriptState *pSS);
void M00_Druggirl_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_Druggirl_functions[] = {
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
    &M00_Druggirl_RecoverFromUnconsciousness_fc,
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
static const STATECONTROLLER *const M00_Druggirl_virtual_states[] = {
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
    &M00_Druggirl_BlackoutReactionState,
    &M00_Druggirl_TripAndFallState,
};
const FUNCTIONCONTROLLER M00_Druggirl_RunToHideState_enter_fc = { M00_Druggirl_RunToHideState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_RunToHideState_destroy_fc = { M00_Druggirl_RunToHideState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_RunToHideState_run_fc = { M00_Druggirl_RunToHideState_run, sizeof(M00_Druggirl_RunToHideState_run_Frame), SC_LOCALS_SIZE(M00_Druggirl_RunToHideState_run_Frame, runToWaypointResult), 0 };
const FUNCTIONCONTROLLER M00_Druggirl_root_enter_fc = { M00_Druggirl_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_TripAndFallState_enter_fc = { M00_Druggirl_TripAndFallState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_TripAndFallState_destroy_fc = { M00_Druggirl_TripAndFallState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_TripAndFallState_run_fc = { M00_Druggirl_TripAndFallState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_PatrolAfterRepairState_enter_fc = { M00_Druggirl_PatrolAfterRepairState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_PatrolAfterRepairState_run_fc = { M00_Druggirl_PatrolAfterRepairState_run, sizeof(M00_Druggirl_PatrolAfterRepairState_run_Frame), SC_LOCALS_SIZE(M00_Druggirl_PatrolAfterRepairState_run_Frame, res1), 0 };
const FUNCTIONCONTROLLER M00_Druggirl_RecoverFromUnconsciousness_fc = { M00_Druggirl_RecoverFromUnconsciousness, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_PlayBlackoutReactionSpeech_fc = { M00_Druggirl_PlayBlackoutReactionSpeech, sizeof(M00_Druggirl_PlayBlackoutReactionSpeech_Frame), SC_LOCALS_SIZE(M00_Druggirl_PlayBlackoutReactionSpeech_Frame, speechRoll), 0 };
const FUNCTIONCONTROLLER M00_Druggirl_AmbientIdleState_enter_fc = { M00_Druggirl_AmbientIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_AmbientIdleState_run_fc = { M00_Druggirl_AmbientIdleState_run, sizeof(M00_Druggirl_AmbientIdleState_run_Frame), SC_LOCALS_SIZE(M00_Druggirl_AmbientIdleState_run_Frame, endTime), 0 };
const FUNCTIONCONTROLLER M00_Druggirl_root_run_fc = { M00_Druggirl_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_BlackoutReactionState_enter_fc = { M00_Druggirl_BlackoutReactionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_BlackoutReactionState_destroy_fc = { M00_Druggirl_BlackoutReactionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Druggirl_BlackoutReactionState_run_fc = { M00_Druggirl_BlackoutReactionState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M00_Druggirl_root = { &M00_Druggirl_root_run_fc, &M00_Druggirl_root_enter_fc, 0, 0, M00_Druggirl_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M00_Druggirl_RunToHideState = { &M00_Druggirl_RunToHideState_run_fc, &M00_Druggirl_RunToHideState_enter_fc, &M00_Druggirl_RunToHideState_destroy_fc, M00_Druggirl_RunToHideState_messages, M00_Druggirl_functions, 2, 5, &M00_Druggirl_root, 0 };
const STATECONTROLLER M00_Druggirl_TripAndFallState = { &M00_Druggirl_TripAndFallState_run_fc, &M00_Druggirl_TripAndFallState_enter_fc, &M00_Druggirl_TripAndFallState_destroy_fc, 0, M00_Druggirl_functions, 2, 5, &M00_Druggirl_root, 0 };
const STATECONTROLLER M00_Druggirl_PatrolAfterRepairState = { &M00_Druggirl_PatrolAfterRepairState_run_fc, &M00_Druggirl_PatrolAfterRepairState_enter_fc, 0, 0, M00_Druggirl_functions, 2, 5, &M00_Druggirl_root, 0 };
const STATECONTROLLER M00_Druggirl_AmbientIdleState = { &M00_Druggirl_AmbientIdleState_run_fc, &M00_Druggirl_AmbientIdleState_enter_fc, 0, 0, M00_Druggirl_functions, 2, 5, &M00_Druggirl_root, 0 };
const STATECONTROLLER M00_Druggirl_BlackoutReactionState = { &M00_Druggirl_BlackoutReactionState_run_fc, &M00_Druggirl_BlackoutReactionState_enter_fc, &M00_Druggirl_BlackoutReactionState_destroy_fc, M00_Druggirl_BlackoutReactionState_messages, M00_Druggirl_functions, 2, 5, &M00_Druggirl_root, 0 };
static const SCRIPTIMPORT M00_Druggirl_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_Druggirl_statics[] = { { SGST_RAW, sizeof(M00_Druggirl_savedStatic0), &M00_Druggirl_savedStatic0 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_Druggirl = {
    "M00_Druggirl",
    sizeof(M00_Druggirl_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M00_Druggirl_root,
    &__ob_script_Alllevels_Civilian,
    M00_Druggirl_virtual_states,
    M00_Druggirl_ProcessMessage,
    M00_Druggirl_Initialize,
    M00_Druggirl_statics,
    M00_Druggirl_Imports,
    M00_Druggirl_StaticImports,
    M00_Druggirl_UnpackResources,
    M00_Druggirl_UnpackStaticResources,
    M00_Druggirl_properties
};

f32 M00_Druggirl_RunToHideState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 hideObject;
    M00_Druggirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 0.0f);
        hideObject = pScriptVariables->hideObject;
        if (hideObject != 0) {
            ScriptImports.Zgeom__Makeactive(hideObject);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M00_Druggirl_RunToHideState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 hideObject;
    M00_Druggirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        hideObject = pScriptVariables->hideObject;
        if (hideObject == 0) {
            break;
        }
        SF.SendCommand(hideObject, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M00_Druggirl_RunToHideState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    u32 hideObject;
    M00_Druggirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    hideObject = pScriptVariables->hideObject;
    if (hideObject != 0) {
        ScriptImports.Zgeom__Makeinactive(hideObject);
        SF.SendScriptCommand(pScriptVariables->commandTarget, MSG_m00_girlcoli, NULL, pSS->m_rThis);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Druggirl_TripAndFallState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_Druggirl_RunToHideState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M00_Druggirl_RunToHideState_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
} M00_Druggirl_RunToHideState_run_Children;

f32 M00_Druggirl_RunToHideState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M00_Druggirl_RunToHideState_run_Frame *vframe;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next2;
    LocalVarEntry *child;
    M00_Druggirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_Druggirl_RunToHideState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Druggirl_RunToHideState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Druggirl_RunToHideState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next2)->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
        *(volatile s32 *)&next2->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 1.0f;
    case 3:
        if (100.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->distanceTarget)) {
            next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->distanceTarget);
            *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
            *(volatile u8 *)&next->seatIndex = (u8) * (volatile u8 *)&next->seatIndex | 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
    default:
loop_continue:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        vframe->runToWaypointResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M00_Druggirl_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Druggirl_Variables *pScriptVariables;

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
        pScriptVariables->tripFrontAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Push/Trip_Front");
        pScriptVariables->panicAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Panic");
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->idleState = &M00_Druggirl_PatrolAfterRepairState;
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->hideObject);
        (Alllevels_Human_savedBodyReported) = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_Druggirl_Imports(ScriptState *pSS) {
    M00_Druggirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->point1, sizeof(pScriptVariables->point1));
    SF.Input(&pScriptVariables->point2, sizeof(pScriptVariables->point2));
    SF.Input(&pScriptVariables->distanceTarget, sizeof(pScriptVariables->distanceTarget));
    SF.Input(&pScriptVariables->commandTarget, sizeof(pScriptVariables->commandTarget));
    SF.Input(&pScriptVariables->hideObject, sizeof(pScriptVariables->hideObject));
    SF.Input(&pScriptVariables->tripSound, sizeof(pScriptVariables->tripSound));
}

f32 M00_Druggirl_TripAndFallState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Druggirl_Variables *pScriptVariables;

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
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 5;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M00_Druggirl_AmbientIdleState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Druggirl_TripAndFallState_destroy(ScriptState *pSS) {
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
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_SetAlertTarget_Frame Alllevels_Basefunc_SetAlertTarget;
} M00_Druggirl_TripAndFallState_run_Children;

f32 M00_Druggirl_TripAndFallState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    s32 sound;
    M00_Druggirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Druggirl_TripAndFallState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Druggirl_TripAndFallState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        sound = pScriptVariables->tripSound;
        if (sound != 0) {
            ScriptImports.Audio__Playsound3D(sound, pSS->m_rThis);
            ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAIN, eAudioEvent_NONE);
        }
        next = pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *playback = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)next;
            playback->clip = pScriptVariables->tripFrontAnim;
            playback->playbackMode = ANIMCON_StopMatching;
            playback->from = 1.0f;
            playback->to = 40.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Basefunc_SetAlertTarget_Frame *)pFrame->m_pNextVariables)->actor = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_SetAlertTarget_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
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

void M00_Druggirl_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M00_Druggirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 100.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, 150.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    pScriptVariables->idleState = &M00_Druggirl_BlackoutReactionState;
    pScriptVariables->civilianPerception = 1;
    pScriptVariables->armedResponse = 0;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Druggirl_BlackoutReactionState;
        __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M00_Druggirl_on_m00_girlcoli(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Druggirl_TripAndFallState;
    __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_Druggirl_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M00_Druggirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    pScriptVariables->idleState = &M00_Druggirl_PatrolAfterRepairState;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Druggirl_PatrolAfterRepairState;
        __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M00_Druggirl_PatrolAfterRepairState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Druggirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Druggirl_PatrolAfterRepairState;
        pScriptVariables->flags &= ~0x200;
        pScriptVariables->civFlags |= 4;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Druggirl_PatrolAfterRepairState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct DruggirlVars {
        u8 pad_000[0x298];
        REF point1;
        REF point2;
    };
    struct PatrolFrame {
        LocalVarEntry header;
        s32 res1;
        s32 res2;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    typedef char CheckDruggirlVars[sizeof(void *) != 4 || sizeof(struct DruggirlVars) == 0x2A0 ? 1 : -1];
    typedef char CheckMoveToArgs[sizeof(void *) != 4 || sizeof(struct MoveToArgs) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_Druggirl_Variables *vars = pSS->m_pScriptVariables;
    volatile M00_Druggirl_PatrolAfterRepairState_run_Frame *vframe = (volatile M00_Druggirl_PatrolAfterRepairState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        REF target = vars->point1;
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = target;
        args->callback = NULL;
        ((volatile FlagBits8 *)&args->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        vframe->res1 = args->result;
        args->target = vars->point2;
        args->callback = NULL;
        ((volatile FlagBits8 *)&args->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->res2 = ((const struct MoveToArgs *)pFrame->m_pNextVariables)->result;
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

f32 M00_Druggirl_RecoverFromUnconsciousness(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Druggirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
        pScriptVariables->idleState = &M00_Druggirl_AmbientIdleState;
    }
    return __ob_rt_return(pSS);
}

void M00_Druggirl_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_breakutilbox:
        M00_Druggirl_on_breakutilbox(pSS, msg, pData);
        return;
    case MSG_m00_girlcoli:
        M00_Druggirl_on_m00_girlcoli(pSS, msg, pData);
        return;
    case MSG_utilboxrepaired:
        M00_Druggirl_on_utilboxrepaired(pSS, msg, pData);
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

f32 M00_Druggirl_PlayBlackoutReactionSpeech(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M00_Druggirl_PlayBlackoutReactionSpeech_Frame *frame = (M00_Druggirl_PlayBlackoutReactionSpeech_Frame *)pFrame;
    const volatile M00_Druggirl_PlayBlackoutReactionSpeech_Frame *saved = frame;
    f32 *const nextReactionTime = &M00_Druggirl_savedStatic0;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (*nextReactionTime < ScriptImports.Engine__Gettime()) {
            *nextReactionTime = ScriptImports.Engine__Gettime() + 7.0f;
            frame->speechRoll = ScriptImports.Engine__Random() * 3.0f;
            if (saved->speechRoll < 2.0f) {
                if (saved->speechRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M00/Oneliners/BlackoutReactionInitial/M00_BRI_04FactoryGirl");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M00/Oneliners/BlackoutReactionInitial/M00_BRI_05FactoryGirl");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M00/Oneliners/BlackoutReactionInitial/M00_BRI_06FactoryGirl");
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M00_Druggirl_AmbientIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Druggirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Druggirl_AmbientIdleState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame Alllevels_Basefunc_PlayScriptUbAnimation;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M00_Druggirl_AmbientIdleState_run_Children;

f32 M00_Druggirl_AmbientIdleState_run(ScriptState *pSS) {
    struct DruggirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M00_Druggirl_Variables, status)];
        ScriptFlagWord humanFlags;
        u8 pad_0F0[SC_MEMBER_OFFSET(M00_Druggirl_Variables, point1) - SC_MEMBER_OFFSET(M00_Druggirl_Variables, secondsUntilDizzy)];
        REF waitPoint;
    };
    struct State4Frame {
        LocalVarEntry header;
        f32 endTime;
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
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlayUbArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckDruggirlVars[sizeof(void *) != 4 || sizeof(struct DruggirlVars) == 0x29C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct DruggirlVars *vars = (const struct DruggirlVars *)pSS->m_pScriptVariables;
    struct State4Frame *frame = (struct State4Frame *)pFrame;
    volatile M00_Druggirl_AmbientIdleState_run_Frame *vframe = (volatile M00_Druggirl_AmbientIdleState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_Druggirl_AmbientIdleState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Druggirl_AmbientIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToArgs *args;
        vframe->endTime = ScriptImports.Engine__Gettime() + 60.0f;
        args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = vars->waitPoint;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        vframe->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 4:
    case 5:
    case 8:
        if (!(vframe->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            if (90.0f < ScriptImports.Engine__Random() * 100.0f) {
                if (vars->humanFlags.bits.b10) {
                    volatile struct PlayUbArgs *ub = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
                    ub->clip = Alllevels_Human_savedAnim_UpperBody_Sedated;
                    ((volatile Alllevels_Basefunc_PlayScriptUbAnimation_Frame *)ub)->mirror = 0;
                    __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                    return SC_CONTINUE;
                }
            }
        case 7:
            pFrame->m_lFunctionIndex = 8;
            return 1.0f;
        }
    case 9:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M00_Druggirl_PatrolAfterRepairState;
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

f32 M00_Druggirl_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_Druggirl_root_enter_fc);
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

void M00_Druggirl_StaticImports(ScriptState *pSS) {
}

void M00_Druggirl_Initialize(void) {
    M00_Druggirl_savedStatic0 = 0.0f;
}

f32 M00_Druggirl_BlackoutReactionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Druggirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Druggirl_BlackoutReactionState;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Druggirl_BlackoutReactionState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_Druggirl_BlackoutReactionState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Druggirl_RunToHideState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_Druggirl_BlackoutReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M00_Druggirl_BlackoutReactionState_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M00_Druggirl_PlayBlackoutReactionSpeech_Frame M00_Druggirl_PlayBlackoutReactionSpeech;
} M00_Druggirl_BlackoutReactionState_run_Children;

f32 M00_Druggirl_BlackoutReactionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Druggirl_BlackoutReactionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Druggirl_BlackoutReactionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
        *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 7:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && 95.0f < (ScriptImports.Engine__Random() * 100.0f)) {
            __ob_rt_call(pSS, pFrame, 6, &M00_Druggirl_PlayBlackoutReactionSpeech_fc);
            return SC_CONTINUE;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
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

void M00_Druggirl_UnpackResources(ScriptState *pSS) {
}

void M00_Druggirl_UnpackStaticResources(ScriptState *pSS) {
}
