#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M10_M10_BELLYDANCER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    REF target3; \
    REF target4; \
    REF target5; \
    REF target6; \
    s32 yawnSpot; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followUpState; \
    REF secondSpot; \
    REF wp1; \
    REF wp2; \
    REF wp3; \
    REF wp4; \
    REF wp5; \
    REF dancingReceiver1; \
    REF dancingReceiver2; \
    REF dancingReceiver3; \
    REF dancingReceiver4; \
    REF dancingReceiver5; \
    anim danceAnim; \
    anim coughAnim; \
    u16 yawnAnim; \
    u8 unknown2DA[2];

typedef struct {
    M10_M10_BELLYDANCER_VARIABLES
} M10_M10_Bellydancer_Variables;
typedef char check_m10_m10_bellydancer_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Bellydancer_Variables) == 0x2dc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M10_M10_Bellydancer_WalkToDanceSpotState_run_Frame;
typedef char check_m10_m10_bellydancer_walktodancespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bellydancer_WalkToDanceSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 danceEnd;
    u8 unknown18[4];
} M10_M10_Bellydancer_DanceAtFirstSpotState_run_Frame;
typedef char check_m10_m10_bellydancer_danceatfirstspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bellydancer_DanceAtFirstSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 danceEnd;
    u8 unknown18[4];
} M10_M10_Bellydancer_DanceAtSecondSpotState_run_Frame;
typedef char check_m10_m10_bellydancer_danceatsecondspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bellydancer_DanceAtSecondSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
    s32 secondWalkResult;
} M10_M10_Bellydancer_YawnAndCoughState_run_Frame;
typedef char check_m10_m10_bellydancer_yawnandcoughstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bellydancer_YawnAndCoughState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M10_M10_Bellydancer_WalkBackToStageState_run_Frame;
typedef char check_m10_m10_bellydancer_walkbacktostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bellydancer_WalkBackToStageState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
    u8 unknown18[56];
} M10_M10_Bellydancer_DanceRoutineState_run_Frame;
typedef char check_m10_m10_bellydancer_danceroutinestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Bellydancer_DanceRoutineState_run_Frame) == 0x50) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Bellydancer_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceAtFirstSpotState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceAtFirstSpotState_run_fc;
const STATECONTROLLER M10_M10_Bellydancer_DanceAtFirstSpotState;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceAtSecondSpotState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceAtSecondSpotState_run_fc;
const STATECONTROLLER M10_M10_Bellydancer_DanceAtSecondSpotState;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_WalkToDanceSpotState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_WalkToDanceSpotState_run_fc;
const STATECONTROLLER M10_M10_Bellydancer_WalkToDanceSpotState;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_YawnAndCoughState_run_fc;
const STATECONTROLLER M10_M10_Bellydancer_YawnAndCoughState;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_WalkBackToStageState_run_fc;
const STATECONTROLLER M10_M10_Bellydancer_WalkBackToStageState;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_root_run_fc;
const STATECONTROLLER M10_M10_Bellydancer_root;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceRoutineState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceRoutineState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceRoutineState_run_fc;
const STATECONTROLLER M10_M10_Bellydancer_DanceRoutineState;
f32 M10_M10_Bellydancer_root_enter(ScriptState *pSS);
f32 M10_M10_Bellydancer_DanceAtFirstSpotState_enter(ScriptState *pSS);
f32 M10_M10_Bellydancer_DanceAtFirstSpotState_run(ScriptState *pSS);
f32 M10_M10_Bellydancer_DanceAtSecondSpotState_enter(ScriptState *pSS);
f32 M10_M10_Bellydancer_DanceAtSecondSpotState_run(ScriptState *pSS);
f32 M10_M10_Bellydancer_WalkToDanceSpotState_destroy(ScriptState *pSS);
void M10_M10_Bellydancer_DanceAtFirstSpotState_on_m10_bellydancerstopdancing(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Bellydancer_DanceAtFirstSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Bellydancer_WalkToDanceSpotState_run(ScriptState *pSS);
void M10_M10_Bellydancer_Imports(ScriptState *pSS);
void M10_M10_Bellydancer_on_m10_bellydancergetoverhere(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Bellydancer_YawnAndCoughState_run(ScriptState *pSS);
void M10_M10_Bellydancer_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Bellydancer_WalkBackToStageState_run(ScriptState *pSS);
f32 M10_M10_Bellydancer_root_run(ScriptState *pSS);
void M10_M10_Bellydancer_StaticImports(ScriptState *pSS);
void M10_M10_Bellydancer_Initialize(void);
f32 M10_M10_Bellydancer_DanceRoutineState_enter(ScriptState *pSS);
f32 M10_M10_Bellydancer_DanceRoutineState_destroy(ScriptState *pSS);
f32 M10_M10_Bellydancer_DanceRoutineState_run(ScriptState *pSS);
void M10_M10_Bellydancer_UnpackResources(ScriptState *pSS);
void M10_M10_Bellydancer_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Bellydancer_functions[] = {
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
static const STATECONTROLLER *const M10_M10_Bellydancer_virtual_states[] = {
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
    &M10_M10_Bellydancer_DanceRoutineState,
    &M10_M10_Bellydancer_WalkToDanceSpotState,
};
const FUNCTIONCONTROLLER M10_M10_Bellydancer_root_enter_fc = { M10_M10_Bellydancer_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceAtFirstSpotState_enter_fc = { M10_M10_Bellydancer_DanceAtFirstSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceAtFirstSpotState_run_fc = { M10_M10_Bellydancer_DanceAtFirstSpotState_run, sizeof(M10_M10_Bellydancer_DanceAtFirstSpotState_run_Frame), SC_LOCALS_SIZE(M10_M10_Bellydancer_DanceAtFirstSpotState_run_Frame, danceEnd), 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceAtSecondSpotState_enter_fc = { M10_M10_Bellydancer_DanceAtSecondSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceAtSecondSpotState_run_fc = { M10_M10_Bellydancer_DanceAtSecondSpotState_run, sizeof(M10_M10_Bellydancer_DanceAtSecondSpotState_run_Frame), SC_LOCALS_SIZE(M10_M10_Bellydancer_DanceAtSecondSpotState_run_Frame, danceEnd), 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_WalkToDanceSpotState_destroy_fc = { M10_M10_Bellydancer_WalkToDanceSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_WalkToDanceSpotState_run_fc = { M10_M10_Bellydancer_WalkToDanceSpotState_run, sizeof(M10_M10_Bellydancer_WalkToDanceSpotState_run_Frame), SC_LOCALS_SIZE(M10_M10_Bellydancer_WalkToDanceSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_YawnAndCoughState_run_fc = { M10_M10_Bellydancer_YawnAndCoughState_run, sizeof(M10_M10_Bellydancer_YawnAndCoughState_run_Frame), SC_LOCALS_SIZE(M10_M10_Bellydancer_YawnAndCoughState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_WalkBackToStageState_run_fc = { M10_M10_Bellydancer_WalkBackToStageState_run, sizeof(M10_M10_Bellydancer_WalkBackToStageState_run_Frame), SC_LOCALS_SIZE(M10_M10_Bellydancer_WalkBackToStageState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_root_run_fc = { M10_M10_Bellydancer_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceRoutineState_enter_fc = { M10_M10_Bellydancer_DanceRoutineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceRoutineState_destroy_fc = { M10_M10_Bellydancer_DanceRoutineState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Bellydancer_DanceRoutineState_run_fc = { M10_M10_Bellydancer_DanceRoutineState_run, sizeof(M10_M10_Bellydancer_DanceRoutineState_run_Frame), SC_LOCALS_SIZE(M10_M10_Bellydancer_DanceRoutineState_run_Frame, roll), 0 };
const STATECONTROLLER M10_M10_Bellydancer_root = { &M10_M10_Bellydancer_root_run_fc, &M10_M10_Bellydancer_root_enter_fc, 0, 0, M10_M10_Bellydancer_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Bellydancer_DanceAtFirstSpotState = { &M10_M10_Bellydancer_DanceAtFirstSpotState_run_fc, &M10_M10_Bellydancer_DanceAtFirstSpotState_enter_fc, 0, M10_M10_Bellydancer_DanceAtFirstSpotState_messages, M10_M10_Bellydancer_functions, 3, 5, &M10_M10_Bellydancer_WalkToDanceSpotState, 0 };
const STATECONTROLLER M10_M10_Bellydancer_DanceAtSecondSpotState = { &M10_M10_Bellydancer_DanceAtSecondSpotState_run_fc, &M10_M10_Bellydancer_DanceAtSecondSpotState_enter_fc, 0, M10_M10_Bellydancer_DanceAtFirstSpotState_messages, M10_M10_Bellydancer_functions, 3, 5, &M10_M10_Bellydancer_WalkToDanceSpotState, 0 };
const STATECONTROLLER M10_M10_Bellydancer_WalkToDanceSpotState = { &M10_M10_Bellydancer_WalkToDanceSpotState_run_fc, 0, &M10_M10_Bellydancer_WalkToDanceSpotState_destroy_fc, M10_M10_Bellydancer_DanceAtFirstSpotState_messages, M10_M10_Bellydancer_functions, 2, 5, &M10_M10_Bellydancer_root, 0 };
const STATECONTROLLER M10_M10_Bellydancer_YawnAndCoughState = { &M10_M10_Bellydancer_YawnAndCoughState_run_fc, 0, 0, 0, M10_M10_Bellydancer_functions, 2, 5, &M10_M10_Bellydancer_root, 0 };
const STATECONTROLLER M10_M10_Bellydancer_WalkBackToStageState = { &M10_M10_Bellydancer_WalkBackToStageState_run_fc, 0, 0, 0, M10_M10_Bellydancer_functions, 2, 5, &M10_M10_Bellydancer_root, 0 };
const STATECONTROLLER M10_M10_Bellydancer_DanceRoutineState = { &M10_M10_Bellydancer_DanceRoutineState_run_fc, &M10_M10_Bellydancer_DanceRoutineState_enter_fc, &M10_M10_Bellydancer_DanceRoutineState_destroy_fc, 0, M10_M10_Bellydancer_functions, 2, 5, &M10_M10_Bellydancer_root, 0 };
static const SCRIPTIMPORT M10_M10_Bellydancer_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Bellydancer_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Bellydancer = {
    "M10_M10_Bellydancer",
    sizeof(M10_M10_Bellydancer_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Bellydancer_root,
    &__ob_script_Alllevels_Civilian,
    M10_M10_Bellydancer_virtual_states,
    M10_M10_Bellydancer_ProcessMessage,
    M10_M10_Bellydancer_Initialize,
    M10_M10_Bellydancer_statics,
    M10_M10_Bellydancer_Imports,
    M10_M10_Bellydancer_StaticImports,
    M10_M10_Bellydancer_UnpackResources,
    M10_M10_Bellydancer_UnpackStaticResources,
    M10_M10_Bellydancer_properties
};

f32 M10_M10_Bellydancer_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Bellydancer_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M10_M10_Bellydancer_WalkBackToStageState;
        pScriptVariables->danceAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Dance");
        pScriptVariables->yawnAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Yawn");
        pScriptVariables->coughAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Cough");
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Bellydancer_DanceAtFirstSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = 0xB;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Bellydancer_DanceAtFirstSpotState_run_Children;

f32 M10_M10_Bellydancer_DanceAtFirstSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 danceEnd;
        ScriptArgumentWord approachResult;
    } DanceFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord movementResult;
        u8 useFollowupApproach : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *approachOverride;
    } ApproachArguments;
    enum { CallFrameSize = sizeof(M10_M10_Bellydancer_DanceAtFirstSpotState_run_Children),
        LoopPlayback = 5 };
    LocalVarEntry *pFrame;
    const M10_M10_Bellydancer_Variables *variables;
    DanceFrame *frame;
    volatile DanceFrame *vframe;
    LocalVarEntry *allocated;

    pFrame = __ob_rt_frame(pSS);
    frame = (DanceFrame *)pFrame;
    vframe = (volatile DanceFrame *)pFrame;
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
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = ((uptr)variables->followUpState);
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->approachResult = ((ApproachArguments *)pFrame->m_pNextVariables)->movementResult;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->danceAnim;
            args->playbackMode = LoopPlayback;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        frame->danceEnd = ScriptImports.Engine__Gettime() + 15.0f;
    case 4:
    case 5:
    case 7:
        if (!(vframe->danceEnd <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 1.0f;
        }
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Bellydancer_DanceAtSecondSpotState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 9:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M10_M10_Bellydancer_DanceAtSecondSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = 0xB;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Bellydancer_DanceAtSecondSpotState_run_Children;

f32 M10_M10_Bellydancer_DanceAtSecondSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 danceEnd;
        ScriptArgumentWord approachResult;
    } DanceFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord movementResult;
        u8 useFollowupApproach : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *approachOverride;
    } ApproachArguments;
    enum { CallFrameSize = sizeof(M10_M10_Bellydancer_DanceAtSecondSpotState_run_Children),
        LoopPlayback = 5 };
    LocalVarEntry *pFrame;
    const M10_M10_Bellydancer_Variables *variables;
    DanceFrame *frame;
    volatile DanceFrame *vframe;
    LocalVarEntry *allocated;

    pFrame = __ob_rt_frame(pSS);
    frame = (DanceFrame *)pFrame;
    vframe = (volatile DanceFrame *)pFrame;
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
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->secondSpot;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->approachResult = ((ApproachArguments *)pFrame->m_pNextVariables)->movementResult;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->danceAnim;
            args->playbackMode = LoopPlayback;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        frame->danceEnd = ScriptImports.Engine__Gettime() + 5.0f;
    case 4:
    case 5:
    case 7:
        if (!(vframe->danceEnd <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 1.0f;
        }
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Bellydancer_DanceAtFirstSpotState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 9:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M10_M10_Bellydancer_WalkToDanceSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bellydancer_Variables *pScriptVariables;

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

void M10_M10_Bellydancer_DanceAtFirstSpotState_on_m10_bellydancerstopdancing(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    const STATECONTROLLER *nextState;
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    nextState = pScriptVariables->idleState;
    if (nextState != NULL) {
        ((ScriptStateChangeArguments *)stateFrame)->target = nextState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M10_M10_Bellydancer_DanceAtFirstSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_bellydancerstopdancing:
        M10_M10_Bellydancer_DanceAtFirstSpotState_on_m10_bellydancerstopdancing(pSS, msg, pData);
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
    ScriptStateTransitionFrame stateChange;
} M10_M10_Bellydancer_WalkToDanceSpotState_run_Children;

f32 M10_M10_Bellydancer_WalkToDanceSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bellydancer_WalkToDanceSpotState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Bellydancer_WalkToDanceSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Bellydancer_WalkToDanceSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Bellydancer_WalkToDanceSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->followUpState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->idleState = &M10_M10_Bellydancer_DanceRoutineState;
        ((ScriptStateChangeArguments *)next)->target = &M10_M10_Bellydancer_DanceAtFirstSpotState;
        frame->walkResult = (s32) * (s32 *)&next->result;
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

void M10_M10_Bellydancer_Imports(ScriptState *pSS) {
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->target4, sizeof(pScriptVariables->target4));
    SF.Input(&pScriptVariables->target5, sizeof(pScriptVariables->target5));
    SF.Input(&pScriptVariables->target6, sizeof(pScriptVariables->target6));
    SF.Input(&pScriptVariables->wp1, sizeof(pScriptVariables->wp1));
    SF.Input(&pScriptVariables->wp2, sizeof(pScriptVariables->wp2));
    SF.Input(&pScriptVariables->wp3, sizeof(pScriptVariables->wp3));
    SF.Input(&pScriptVariables->wp4, sizeof(pScriptVariables->wp4));
    SF.Input(&pScriptVariables->wp5, sizeof(pScriptVariables->wp5));
    SF.Input(&pScriptVariables->yawnSpot, sizeof(pScriptVariables->yawnSpot));
    SF.Input(&pScriptVariables->followUpState, sizeof(pScriptVariables->followUpState));
    SF.Input(&pScriptVariables->secondSpot, sizeof(pScriptVariables->secondSpot));
    SF.Input(&pScriptVariables->dancingReceiver1, sizeof(pScriptVariables->dancingReceiver1));
    SF.Input(&pScriptVariables->dancingReceiver2, sizeof(pScriptVariables->dancingReceiver2));
    SF.Input(&pScriptVariables->dancingReceiver3, sizeof(pScriptVariables->dancingReceiver3));
    SF.Input(&pScriptVariables->dancingReceiver4, sizeof(pScriptVariables->dancingReceiver4));
    SF.Input(&pScriptVariables->dancingReceiver5, sizeof(pScriptVariables->dancingReceiver5));
}

void M10_M10_Bellydancer_on_m10_bellydancergetoverhere(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->idleState = &M10_M10_Bellydancer_WalkToDanceSpotState;
    if (&M10_M10_Bellydancer_WalkToDanceSpotState != NULL) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Bellydancer_WalkToDanceSpotState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Bellydancer_YawnAndCoughState_run_Children;

f32 M10_M10_Bellydancer_YawnAndCoughState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M10_M10_Bellydancer_YawnAndCoughState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    s32 waypointTarget;
    u16 clip;
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Bellydancer_YawnAndCoughState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Bellydancer_YawnAndCoughState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Bellydancer_YawnAndCoughState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = pScriptVariables->yawnSpot;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        vframe->walkResult = next->result;
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)next)->clip = pScriptVariables->yawnAnim;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror = *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        clip = pScriptVariables->coughAnim;
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->clip = clip;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror = *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 4:
        clip = pScriptVariables->yawnAnim;
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->clip = clip;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror = *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 5:
        waypointTarget = pScriptVariables->wp5;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 6:
        next2 = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next2)->target = &M10_M10_Bellydancer_WalkBackToStageState;
        vframe->secondWalkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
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

void M10_M10_Bellydancer_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_bellydancergetoverhere:
        M10_M10_Bellydancer_on_m10_bellydancergetoverhere(pSS, msg, pData);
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
    ScriptStateTransitionFrame stateChange;
} M10_M10_Bellydancer_WalkBackToStageState_run_Children;

f32 M10_M10_Bellydancer_WalkBackToStageState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M10_M10_Bellydancer_WalkBackToStageState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Bellydancer_WalkBackToStageState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Bellydancer_WalkBackToStageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Bellydancer_WalkBackToStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (1000.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, (pScriptVariables->wp1))) {
            next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->wp1);
            *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
            *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            vframe->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        }
        *(uptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = (uptr)&M10_M10_Bellydancer_DanceRoutineState;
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

f32 M10_M10_Bellydancer_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Bellydancer_root_enter_fc);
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

void M10_M10_Bellydancer_StaticImports(ScriptState *pSS) {
}

void M10_M10_Bellydancer_Initialize(void) {
}

f32 M10_M10_Bellydancer_DanceRoutineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bellydancer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = 0xB;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Bellydancer_DanceRoutineState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Bellydancer_Variables *pScriptVariables;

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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Bellydancer_DanceRoutineState_run_Children;

f32 M10_M10_Bellydancer_DanceRoutineState_run(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        f32 roll;
        MoveResult res18;
        MoveResult res1C;
        MoveResult res20;
        MoveResult res24;
        MoveResult res28;
        MoveResult res2C;
        MoveResult res30;
        MoveResult res34;
        MoveResult res38;
        MoveResult res3C;
        MoveResult res40;
        MoveResult res44;
        MoveResult res48;
        MoveResult res4C;
    } DancerFrame;
    typedef char check_dn_frame[(sizeof(void *) != 4 ||
                                    (SC_MEMBER_OFFSET(DancerFrame, roll) == 0x14 &&
                                        SC_MEMBER_OFFSET(DancerFrame, res3C) == 0x3C &&
                                        SC_MEMBER_OFFSET(DancerFrame, res4C) == 0x4C))
            ? 1
            : -1];
    enum { WalkMode_Default = 0,
        WalkMode_Dance = 11 };
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 4];
        u8 run : 1;
        u8 : 7;
    } MoveBitView;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        u8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveTargetArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Bellydancer_DanceRoutineState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Bellydancer_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Bellydancer_DanceRoutineState_run_Frame *frame = (M10_M10_Bellydancer_DanceRoutineState_run_Frame *)pFrame;
    volatile DancerFrame *vframe = (volatile DancerFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->wp1;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->res3C = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        vframe->roll = ScriptImports.Engine__Random();
        variables->moveSet = WalkMode_Default;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->target3;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
        vframe->res40 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(variables->dancingReceiver1, MSG_m10_dancingstart, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = variables->danceAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        SF.SendCommand(variables->dancingReceiver1, MSG_m10_dancingstop, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->wp1;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 7:
        vframe->res44 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        variables->moveSet = WalkMode_Dance;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->wp2;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 8:
        vframe->res48 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        vframe->roll = ScriptImports.Engine__Random();
        variables->moveSet = WalkMode_Default;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->target4;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 9:
        vframe->res4C = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(variables->dancingReceiver2, MSG_m10_dancingstart, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = variables->danceAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 11:
        SF.SendCommand(variables->dancingReceiver2, MSG_m10_dancingstop, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->wp2;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 1;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 13:
        vframe->res18 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        variables->moveSet = WalkMode_Dance;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->wp3;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 14:
        vframe->res1C = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        vframe->roll = ScriptImports.Engine__Random();
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->wp5;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 15:
        vframe->res20 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->wp4;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 16:
        vframe->res24 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        variables->moveSet = WalkMode_Default;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->target5;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 17:
        vframe->res28 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(variables->dancingReceiver3, MSG_m10_dancingstart, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 18)) {
            return 0.0f;
        }
    case 18: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = variables->danceAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 19:
        SF.SendCommand(variables->dancingReceiver3, MSG_m10_dancingstop, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 20)) {
            return 0.0f;
        }
    case 20: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->wp3;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 1;
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 21:
        vframe->res2C = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        variables->moveSet = WalkMode_Dance;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->wp5;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 22:
        vframe->res30 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        vframe->roll = ScriptImports.Engine__Random();
        variables->moveSet = WalkMode_Default;
        {
            volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
            args->target = variables->target6;
            args->followUp = NULL;
            ((volatile MoveBitView *)args)->run = 1;
            __ob_rt_call(pSS, pFrame, 23, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 23:
        vframe->res34 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(variables->dancingReceiver4, MSG_m10_dancingstart, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 24)) {
            return 0.0f;
        }
    case 24:
        SF.SendCommand(variables->dancingReceiver5, MSG_m10_dancingstart, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 25)) {
            return 0.0f;
        }
    case 25: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = variables->danceAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 26, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 26:
        SF.SendCommand(variables->dancingReceiver4, MSG_m10_dancingstop, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 27)) {
            return 0.0f;
        }
    case 27:
        SF.SendCommand(variables->dancingReceiver5, MSG_m10_dancingstop, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 28)) {
            return 0.0f;
        }
    case 28: {
        volatile MoveTargetArgs *args = (volatile MoveTargetArgs *)pFrame->m_pNextVariables;
        args->target = variables->wp5;
        args->followUp = NULL;
        ((volatile MoveBitView *)args)->run = 1;
        __ob_rt_call(pSS, pFrame, 29, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 29:
        vframe->res38 = ((const volatile MoveTargetArgs *)pFrame->m_pNextVariables)->result;
        variables->moveSet = WalkMode_Dance;
        frame->roll = ScriptImports.Engine__Random();
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Bellydancer_YawnAndCoughState;
        __ob_rt_call_state(pSS, pFrame, 30, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 30:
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

void M10_M10_Bellydancer_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Bellydancer_UnpackStaticResources(ScriptState *pSS) {
}
