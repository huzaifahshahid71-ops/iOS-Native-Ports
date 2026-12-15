#include "openblood/decompiled.h"
#include "payloads.h"
#include "M02_M02_Jacuzzigirl.h"
#include "module-support.h"
#include "Alllevels/Civilian.h"
#include "M02_M02_Grothobunny_Variables.h"

typedef struct {
    LocalVarEntry header;
    ScriptState *delayedMessageThread;
    s16 messageId;
    u8 unknown1A[2];
    s32 messageData;
} M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame;
typedef char check_m02_m02_grothobunny_senddelayedmessagetoself_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 stageIndex;
} M02_M02_Grothobunny_PlayOrgyRoomComment_Frame;
typedef char check_m02_m02_grothobunny_playorgyroomcomment_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Grothobunny_PlayOrgyRoomComment_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResultA;
    s32 speechResultB;
    s32 stageResult1;
    s32 stageResult2;
    s32 stageResult3;
    f32 dialogRoll;
} M02_M02_Grothobunny_PlaySeatedAnimation_Frame;
typedef char check_m02_m02_grothobunny_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Grothobunny_PlaySeatedAnimation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M02_M02_Grothobunny_WalkToTargetState_run_Frame;
typedef char check_m02_m02_grothobunny_walktotargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Grothobunny_WalkToTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
    REF partnerRef;
} M02_M02_Grothobunny_SitDownState_run_Frame;
typedef char check_m02_m02_grothobunny_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Grothobunny_SitDownState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
    s32 grottoMoveResult;
} M02_M02_Grothobunny_WalkToApproachSpotState_run_Frame;
typedef char check_m02_m02_grothobunny_walktoapproachspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Grothobunny_WalkToApproachSpotState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SetSitAnimations_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M02_M02_Jacuzzigirl_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M02_M02_Jacuzzigirl;
extern const STATECONTROLLER M02_M02_Jacuzzigirl_root;
void M02_M02_Jacuzzigirl_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M02_M02_Grothobunny_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToTargetState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToTargetState_run_fc;
const STATECONTROLLER M02_M02_Grothobunny_WalkToTargetState;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_SitDownState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_SitDownState_run_fc;
const STATECONTROLLER M02_M02_Grothobunny_SitDownState;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_OnStandUp_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_PlayOrgyRoomComment_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToApproachSpotState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToApproachSpotState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToApproachSpotState_run_fc;
const STATECONTROLLER M02_M02_Grothobunny_WalkToApproachSpotState;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_root_run_fc;
const STATECONTROLLER M02_M02_Grothobunny_root;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M02_M02_Grothobunny_SendDelayedMessageToSelf_fc;
f32 M02_M02_Grothobunny_root_enter(ScriptState *pSS);
f32 M02_M02_Grothobunny_WalkToTargetState_enter(ScriptState *pSS);
f32 M02_M02_Grothobunny_WalkToTargetState_run(ScriptState *pSS);
f32 M02_M02_Grothobunny_SitDownState_enter(ScriptState *pSS);
f32 M02_M02_Grothobunny_SitDownState_run(ScriptState *pSS);
void M02_M02_Grothobunny_Imports(ScriptState *pSS);
void M02_M02_Grothobunny_on_evm02_grothocallresponse(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Grothobunny_on_evm02_trygovson(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Grothobunny_on_evm11_abortlapdance(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Grothobunny_on_evm11_comeandlapdancewoman(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Grothobunny_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M02_M02_Grothobunny_OnStandUp(ScriptState *pSS);
void M02_M02_Grothobunny_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Grothobunny_PlayOrgyRoomComment(ScriptState *pSS);
f32 M02_M02_Grothobunny_WalkToApproachSpotState_enter(ScriptState *pSS);
f32 M02_M02_Grothobunny_WalkToApproachSpotState_destroy(ScriptState *pSS);
f32 M02_M02_Grothobunny_WalkToApproachSpotState_run(ScriptState *pSS);
f32 M02_M02_Grothobunny_root_run(ScriptState *pSS);
void M02_M02_Grothobunny_StaticImports(ScriptState *pSS);
void M02_M02_Grothobunny_Initialize(void);
f32 M02_M02_Grothobunny_PlaySeatedAnimation(ScriptState *pSS);
f32 M02_M02_Grothobunny_SendDelayedMessageToSelf(ScriptState *pSS);
void M02_M02_Grothobunny_UnpackResources(ScriptState *pSS);
void M02_M02_Grothobunny_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Grothobunny_functions[] = {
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
    &M02_M02_Grothobunny_PlaySeatedAnimation_fc,
    &M02_M02_Grothobunny_DisableUpperBodyHoldAnimations_fc,
    &M02_M02_Grothobunny_OnStandUp_fc,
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
    &M02_M02_Grothobunny_SendDelayedMessageToSelf_fc,
};
static const STATECONTROLLER *const M02_M02_Grothobunny_virtual_states[] = {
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
    &M02_M02_Grothobunny_WalkToTargetState,
};
const FUNCTIONCONTROLLER M02_M02_Grothobunny_root_enter_fc = { M02_M02_Grothobunny_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToTargetState_enter_fc = { M02_M02_Grothobunny_WalkToTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToTargetState_run_fc = { M02_M02_Grothobunny_WalkToTargetState_run, sizeof(M02_M02_Grothobunny_WalkToTargetState_run_Frame), SC_LOCALS_SIZE(M02_M02_Grothobunny_WalkToTargetState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_SitDownState_enter_fc = { M02_M02_Grothobunny_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_SitDownState_run_fc = { M02_M02_Grothobunny_SitDownState_run, sizeof(M02_M02_Grothobunny_SitDownState_run_Frame), SC_LOCALS_SIZE(M02_M02_Grothobunny_SitDownState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_DisableUpperBodyHoldAnimations_fc = { M02_M02_Grothobunny_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_OnStandUp_fc = { M02_M02_Grothobunny_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_PlayOrgyRoomComment_fc = { M02_M02_Grothobunny_PlayOrgyRoomComment, sizeof(M02_M02_Grothobunny_PlayOrgyRoomComment_Frame), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToApproachSpotState_enter_fc = { M02_M02_Grothobunny_WalkToApproachSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToApproachSpotState_destroy_fc = { M02_M02_Grothobunny_WalkToApproachSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_WalkToApproachSpotState_run_fc = { M02_M02_Grothobunny_WalkToApproachSpotState_run, sizeof(M02_M02_Grothobunny_WalkToApproachSpotState_run_Frame), SC_LOCALS_SIZE(M02_M02_Grothobunny_WalkToApproachSpotState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_root_run_fc = { M02_M02_Grothobunny_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_PlaySeatedAnimation_fc = { M02_M02_Grothobunny_PlaySeatedAnimation, sizeof(M02_M02_Grothobunny_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M02_M02_Grothobunny_PlaySeatedAnimation_Frame, speechResultA), 0 };
static unsigned short M02_M02_Grothobunny_SendDelayedMessageToSelf_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame, delayedMessageThread), SC_MEMBER_END(M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame, delayedMessageThread), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame, messageId), SC_MEMBER_END(M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M02_M02_Grothobunny_SendDelayedMessageToSelf_fc = { M02_M02_Grothobunny_SendDelayedMessageToSelf, sizeof(M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame), SC_LOCALS_SIZE(M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame, delayedMessageThread), M02_M02_Grothobunny_SendDelayedMessageToSelf_fc_strings };
static unsigned short M02_M02_Grothobunny_root_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M02_M02_Grothobunny_Variables, delayedMessageThread), SC_MEMBER_END(M02_M02_Grothobunny_Variables, delayedMessageThread), FIXUP_END };
const STATECONTROLLER M02_M02_Grothobunny_root = { &M02_M02_Grothobunny_root_run_fc, &M02_M02_Grothobunny_root_enter_fc, 0, 0, M02_M02_Grothobunny_functions, 1, 6, &M02_M02_Jacuzzigirl_root, M02_M02_Grothobunny_root_strings };
const STATECONTROLLER M02_M02_Grothobunny_WalkToTargetState = { &M02_M02_Grothobunny_WalkToTargetState_run_fc, &M02_M02_Grothobunny_WalkToTargetState_enter_fc, 0, 0, M02_M02_Grothobunny_functions, 2, 6, &M02_M02_Grothobunny_root, 0 };
const STATECONTROLLER M02_M02_Grothobunny_SitDownState = { &M02_M02_Grothobunny_SitDownState_run_fc, &M02_M02_Grothobunny_SitDownState_enter_fc, 0, 0, M02_M02_Grothobunny_functions, 2, 6, &M02_M02_Grothobunny_root, 0 };
const STATECONTROLLER M02_M02_Grothobunny_WalkToApproachSpotState = { &M02_M02_Grothobunny_WalkToApproachSpotState_run_fc, &M02_M02_Grothobunny_WalkToApproachSpotState_enter_fc, &M02_M02_Grothobunny_WalkToApproachSpotState_destroy_fc, 0, M02_M02_Grothobunny_functions, 2, 6, &M02_M02_Grothobunny_root, 0 };
static const SCRIPTIMPORT M02_M02_Grothobunny_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Grothobunny_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M02_M02_Grothobunny = {
    "M02_M02_Grothobunny",
    sizeof(M02_M02_Grothobunny_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M02_M02_Grothobunny_root,
    &__ob_script_M02_M02_Jacuzzigirl,
    M02_M02_Grothobunny_virtual_states,
    M02_M02_Grothobunny_ProcessMessage,
    M02_M02_Grothobunny_Initialize,
    M02_M02_Grothobunny_statics,
    M02_M02_Grothobunny_Imports,
    M02_M02_Grothobunny_StaticImports,
    M02_M02_Grothobunny_UnpackResources,
    M02_M02_Grothobunny_UnpackStaticResources,
    M02_M02_Grothobunny_properties
};

typedef union {
    M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame M02_M02_Grothobunny_SendDelayedMessageToSelf;
    LocalVarEntry header;
} M02_M02_Grothobunny_root_enter_Children;

f32 M02_M02_Grothobunny_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Grothobunny_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Grothobunny_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Jacuzzigirl_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->waveClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/GettingSlapped");
        pScriptVariables->mournClipB = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        pScriptVariables->mournClipA = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookLeftRight");
        pScriptVariables->danceClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/LapDance");
        pScriptVariables->grottoIdleClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Blend_Pose");
        pScriptVariables->delayedMessageThread = NULL;
        pScriptVariables->grottoCallAnswered = 0;
        pScriptVariables->approachSpotReached = 0;
        pScriptVariables->isSeated = 0;
        pScriptVariables->lapDanceRequested = 0;
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Grothobunny_SendDelayedMessageToSelf_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Grothobunny_WalkToTargetState_enter(ScriptState *pSS) {
    ScriptState *messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    ScriptState *delayedMessageThread;
    u32 selfRef;
    M02_M02_Grothobunny_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        delayedMessageThread = pScriptVariables->delayedMessageThread;
        pScriptVariables->idleState = &M02_M02_Grothobunny_WalkToTargetState;
        if (delayedMessageThread != NULL) {
            selfRef = (*(ScriptReference *)&pSS->m_rThis);
            messageData = delayedMessageThread;
            SF.SendCommand(selfRef, MSG_killthread, &messageData, selfRef);
            result = 0.0f;
            if (!__ob_rt_check_timeout(pSS, 2)) {
                pScriptVariables->delayedMessageThread = NULL;
return_frame:
                result = __ob_rt_return(pSS);
                return result;
            }
            return 0.0f;
        }
        goto return_frame;
    case 2:
        pScriptVariables->delayedMessageThread = NULL;
        goto return_frame;
    }
    goto return_frame;
}

typedef union {
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Grothobunny_WalkToTargetState_run_Children;

f32 M02_M02_Grothobunny_WalkToTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Grothobunny_WalkToTargetState_run_Frame *frame;
    M02_MoveToTarget_Frame *next;
    LocalVarEntry *child;
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Grothobunny_WalkToTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Grothobunny_WalkToTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Grothobunny_WalkToTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->walkToTargetWaypoint;
        args->followCallback = NULL;
        args->flag18_0 = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Grothobunny_WalkToApproachSpotState;
        frame->walkResult = next->result;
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

f32 M02_M02_Grothobunny_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Grothobunny_SitDownState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_SetSitAnimations_Frame Alllevels_Human_SetSitAnimations;
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
} M02_M02_Grothobunny_SitDownState_run_Children;

f32 M02_M02_Grothobunny_SitDownState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 moveResult;
        volatile REF partnerRef;
    } GrothoBunnyState2Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimArguments;
    typedef struct {
        LocalVarEntry header;
        anim enterClip;
        anim exitClip;
        anim optionalClipA;
        s16 optionalClipB;
        anim loopClip;
    } SitClipSetupArguments;
    typedef struct {
        LocalVarEntry header;
        u8 options;
        u8 pad15[3];
        u32 postureMode;
        s32 reserved;
        REF seat;
    } SitExecuteArguments;
    enum { BaseCallFrameSize = sizeof(M02_M02_Grothobunny_SitDownState_run_Children),
        SlotFinishPriority = 3,
        FlagSkipSitting = 1 };
    u16 callFrameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Grothobunny_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinishPriority)->m_lInputSize;
        if (callFrameSize < slotSize) {
            callFrameSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(callFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = callFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->sitSpot;
        move->callback = NULL;
        move->moveFlags |= 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF partner = vars->partner2;
        GrothoBunnyState2Frame *frame = (GrothoBunnyState2Frame *)pFrame;
        frame->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        frame->partnerRef = partner;
        if (ScriptImports.Zactor__Isdead(frame->partnerRef)) {
            volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = vars->mournClipA;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    }
    case 5:
        if (!(vars->jacuzziFlags & FlagSkipSitting)) {
            volatile SitClipSetupArguments *setup =
                (volatile SitClipSetupArguments *)pFrame->m_pNextVariables;
            setup->loopClip = vars->sitIdleClip;
            setup->enterClip = vars->sitLoopClip;
            setup->exitClip = vars->sitLoopClip;
            setup->optionalClipB = 0;
            setup->optionalClipA = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_SetSitAnimations_fc);
            return SC_CONTINUE;
        }
        pFrame->m_lFunctionIndex = 8;
        return SC_SUSPEND;
    case 3: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vars->mournClipB;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        vars->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, SlotFinishPriority));
        return SC_CONTINUE;
    case 6: {
        volatile SitExecuteArguments *sit = (volatile SitExecuteArguments *)pFrame->m_pNextVariables;
        sit->reserved = 0;
        sit->seat = vars->sitSpot;
        sit->postureMode = 3;
        sit->options &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_SitDownWithAnimations_fc);
        return SC_CONTINUE;
    }
    case 7:
        goto restart_loop;
    case 8:
    default:
restart_loop:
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

void M02_M02_Grothobunny_Imports(ScriptState *pSS) {
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M02_M02_Jacuzzigirl_Imports(pSS);
    SF.Input(&pScriptVariables->walkToTargetWaypoint, sizeof(pScriptVariables->walkToTargetWaypoint));
    SF.Input(&pScriptVariables->grottoSpot, sizeof(pScriptVariables->grottoSpot));
    SF.Input(&pScriptVariables->approachSpot, sizeof(pScriptVariables->approachSpot));
    SF.Input(&pScriptVariables->grottoDoor, sizeof(pScriptVariables->grottoDoor));
}

void M02_M02_Grothobunny_on_evm02_grothocallresponse(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_grothocallresponse_Payload *payload = pData;
    M02_M02_Grothobunny_Variables *vars = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (pFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->accepted && vars->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateTransitionFrame *)pFrame)->target = &M02_M02_Grothobunny_WalkToTargetState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
    } else {
        vars->grottoCallAnswered = 1;
    }
    SF.Free(pFrame);
}

void M02_M02_Grothobunny_on_evm02_trygovson(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->actorFlags & 0x100000) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Grothobunny_SitDownState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M02_M02_Grothobunny_on_evm11_abortlapdance(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Grothobunny_SitDownState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M02_M02_Grothobunny_on_evm11_comeandlapdancewoman(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->lapDanceRequested = 1;
}

f32 M02_M02_Grothobunny_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    s32 resume;
    M02_M02_Grothobunny_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DisableUpperBodyHoldAnimations_fc);
        return SC_CONTINUE;
    case 2:
        if (!(pScriptVariables->grottoFlags & 8)) {
            break;
        }
        messageData = 0;
        SF.SendCommand(pScriptVariables->grottoDoor, MSG_doorclose, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 3)) {
            break;
        }
        return 0.0f;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 M02_M02_Grothobunny_OnStandUp(ScriptState *pSS) {
    enum { CallFrameSize = sizeof(LocalVarEntry),
        FlagInGrotto = 8,
        MsgEndGrottoScene = MSG_evm11_abortlapdance };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Grothobunny_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->grottoFlags & FlagInGrotto) {
            vars->approachSpotReached = 0;
            vars->lapDanceRequested = 0;
            if (!vars->isSeated) {
                SF.SendScriptCommand(vars->partner2, MsgEndGrottoScene, NULL, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 2)) {
                    return 0.0f;
                }
            } else {
                vars->isSeated = 0;
            }
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Grothobunny_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_comeandlapdancewoman:
        M02_M02_Grothobunny_on_evm11_comeandlapdancewoman(pSS, msg, pData);
        return;
    case MSG_evm02_trygovson:
        M02_M02_Grothobunny_on_evm02_trygovson(pSS, msg, pData);
        return;
    case MSG_evm02_grothocallresponse:
        M02_M02_Grothobunny_on_evm02_grothocallresponse(pSS, msg, pData);
        return;
    case MSG_evm11_abortlapdance:
        M02_M02_Grothobunny_on_evm11_abortlapdance(pSS, msg, pData);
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

f32 M02_M02_Grothobunny_PlayOrgyRoomComment(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 beforeComment[0x4];
        s32 comment;
    } NumberedCommentFrame;
    typedef char check_numbered_comment_frame[(sizeof(void *) != 4 || sizeof(NumberedCommentFrame) == 0x1c) ? 1 : -1];
    NumberedCommentFrame *frame = (NumberedCommentFrame *)__ob_rt_frame(pSS);

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            switch (frame->comment) {
            case 1:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/OrgyRoomComments/M11_ORC_01GF");
                break;
            case 2:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/OrgyRoomComments/M11_ORC_02GF");
                break;
            case 3:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/OrgyRoomComments/M11_ORC_03GF");
                break;
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Grothobunny_WalkToApproachSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Grothobunny_WalkToApproachSpotState;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Grothobunny_WalkToApproachSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_SitDownWithAnimations_Frame Alllevels_Human_SitDownWithAnimations;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
} M02_M02_Grothobunny_WalkToApproachSpotState_run_Children;

f32 M02_M02_Grothobunny_WalkToApproachSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 options;
        u8 pad15[3];
        u32 postureMode;
        s32 reserved;
        REF seat;
    } SitExecuteArguments;
    enum { CallFrameSize = sizeof(M02_M02_Grothobunny_WalkToApproachSpotState_run_Children),
        FlagPartnerReady = 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Grothobunny_WalkToApproachSpotState_run_Frame *frame = (M02_M02_Grothobunny_WalkToApproachSpotState_run_Frame *)pFrame;
    M02_M02_Grothobunny_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        REF spot = vars->approachSpot;
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = spot;
        move->callback = NULL;
        move->moveFlags |= 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachResult =
            ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3: {
        REF spot = vars->grottoSpot;
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = spot;
        move->callback = NULL;
        move->moveFlags |= 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->grottoMoveResult =
            ((const volatile MoveArguments *)pFrame->m_pNextVariables)->moveResult;
    case 5: {
        u16 grottoClip;
        volatile SitExecuteArguments *sit;
        if (!(vars->grottoFlags & FlagPartnerReady) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 5;
            return SC_YIELD;
        }
        grottoClip = vars->grottoIdleClip;
        vars->approachSpotReached = 1;
        sit = (volatile SitExecuteArguments *)pFrame->m_pNextVariables;
        vars->sitDownAnim = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile Alllevels_Human_SitDownWithAnimations_Frame *)sit)->duration = 0;
        vars->getUpAnim = grottoClip;
        vars->idleState = &Alllevels_Basefunc_FollowPathState;
        vars->getUpFastAnim = grottoClip;
        {
            volatile Alllevels_Human_SitDownWithAnimations_Frame *vargs = (volatile Alllevels_Human_SitDownWithAnimations_Frame *)sit;
            vargs->usePoint = vars->grottoSpot;
            vargs->bodyPosition = 3;
        }
        sit->options &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_SitDownWithAnimations_fc);
        return SC_CONTINUE;
    }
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

f32 M02_M02_Grothobunny_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Grothobunny_root_enter_fc);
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

void M02_M02_Grothobunny_StaticImports(ScriptState *pSS) {
}

void M02_M02_Grothobunny_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    M02_M02_Grothobunny_PlayOrgyRoomComment_Frame M02_M02_Grothobunny_PlayOrgyRoomComment;
    M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame M02_M02_Grothobunny_SendDelayedMessageToSelf;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Grothobunny_PlaySeatedAnimation_Children;

f32 M02_M02_Grothobunny_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 speechResultA;
        volatile s32 speechResultB;
        volatile s32 stageResult1;
        volatile s32 stageResult2;
        volatile s32 stageResult3;
        volatile f32 dialogRoll;
    } GrothoBunnyF144Frame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } AnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        s32 stageIndex;
    } StageNotifyArguments;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localePath;
    } SpeechArguments;
    enum {
        BaseCallFrameSize = sizeof(M02_M02_Grothobunny_PlaySeatedAnimation_Children),
        SlotFinishPriority = 3,
        FlagReadyForGrotto = 8,
        FlagWavePending = 4,
        MsgStartGrottoScene = MSG_evm11_lapdancenow,
        MsgCallGovernorSon = MSG_evm02_cometogrotho
    };
    u16 callFrameSize = BaseCallFrameSize;
    REF messageSender;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Grothobunny_Variables *vars = pSS->m_pScriptVariables;
    GrothoBunnyF144Frame *frame = (GrothoBunnyF144Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, SlotFinishPriority)->m_lInputSize;
        if (callFrameSize < slotSize) {
            callFrameSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(callFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = callFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->grottoFlags & FlagReadyForGrotto) {
            SF.SendScriptCommand(vars->partner2, MsgStartGrottoScene, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        } else {
            volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = vars->standClip;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->danceClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 0.0f;
        seg->to = 400.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((StageNotifyArguments *)pFrame->m_pNextVariables)->stageIndex = 1;
        __ob_rt_call(pSS, pFrame, 4, &M02_M02_Grothobunny_PlayOrgyRoomComment_fc);
        return SC_CONTINUE;
    case 4: {
        StageNotifyArguments *prev = (StageNotifyArguments *)pFrame->m_pNextVariables;
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)prev;
        frame->stageResult1 = prev->result;
        seg->clip = vars->danceClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 401.0f;
        seg->to = 600.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((StageNotifyArguments *)pFrame->m_pNextVariables)->stageIndex = 2;
        __ob_rt_call(pSS, pFrame, 6, &M02_M02_Grothobunny_PlayOrgyRoomComment_fc);
        return SC_CONTINUE;
    case 6: {
        StageNotifyArguments *prev = (StageNotifyArguments *)pFrame->m_pNextVariables;
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)prev;
        frame->stageResult2 = prev->result;
        seg->clip = vars->danceClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 601.0f;
        seg->to = 800.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        ((StageNotifyArguments *)pFrame->m_pNextVariables)->stageIndex = 3;
        __ob_rt_call(pSS, pFrame, 8, &M02_M02_Grothobunny_PlayOrgyRoomComment_fc);
        return SC_CONTINUE;
    case 8: {
        StageNotifyArguments *prev = (StageNotifyArguments *)pFrame->m_pNextVariables;
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)prev;
        frame->stageResult3 = prev->result;
        seg->clip = vars->danceClip;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 801.0f;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 9:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        vars->getUpAnim = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        vars->isSeated = 1;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M02_M02_Grothobunny_SitDownState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        break;
    case 11:
        frame->dialogRoll = ScriptImports.Engine__Random();
        if (frame->dialogRoll < 0.5f) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                "/M02/Dialogue/SweetHeartSwimAndGovSon1/M02_SSAGS1_01SweetSwim";
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
            "/M02/Dialogue/SweetheartSwimAndGovSon2/M02_SSAGS2_01SweetSwim";
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 12:
        frame->speechResultA = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
notify_partner:
        messageSender = pSS->m_rThis;
        SF.SendScriptCommand(vars->partner2, MsgCallGovernorSon, &messageSender, messageSender);
        if (__ob_rt_check_timeout(pSS, 14)) {
            return 0.0f;
        }
    case 14:
    case 15:
    case 16:
    case 22:
        if (__ob_rt_check_timeout(pSS, 17)) {
            return 0.0f;
        }
    case 17:
        if (vars->grottoFlags & FlagWavePending) {
            u16 clip = vars->waveClip;
            volatile AnimArguments *animArgs;
            vars->grottoFlags &= ~FlagWavePending;
            animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = clip;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 20:
        pFrame->m_lFunctionIndex = 21;
        return 0.1f;
    case 13:
        frame->speechResultB = ((const volatile SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        goto notify_partner;
    case 18:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
            pSS->m_rThis, "/M02/Dialogue/SweetheartSwimAndGovSon2/M02_SSAGS2_03SweetSwim");
        __ob_rt_call(pSS, pFrame, 19, &M02_M02_Grothobunny_SendDelayedMessageToSelf_fc);
        return SC_CONTINUE;
    case 19:
        vars->idleState = &Alllevels_Basefunc_FollowPathState;
        SF.SetPriority(pSS, 0);
        __ob_rt_call(pSS, pFrame, 20, SC_VIRTUAL_FUNCTION(pSS, SlotFinishPriority));
        return SC_CONTINUE;
    case 21:
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 23:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Grothobunny_SendDelayedMessageToSelf(ScriptState *pSS) {
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame *next;
    LocalVarEntry *pFrame;
    M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame *frame;
    volatile M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame *vframe;
    LocalVarEntry *child;
    M02_M02_Grothobunny_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame *)pFrame;
    vframe = (volatile M02_M02_Grothobunny_SendDelayedMessageToSelf_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_SendDelayedMessageInFork_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_SendDelayedMessageInFork_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->messageData = 0;
        next = (Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables;
        vframe->messageId = MSG_evm02_trygovson;
        ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next)->target = pSS->m_rThis;
        *(volatile s32 *)&next->event.zmsg = *(volatile s32 *)&frame->messageId;
        *(volatile sptr *)&next->event.pData = (sptr)vframe->messageData;
        ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next)->delay = 40.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    case 2:
        vframe->delayedMessageThread = ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables)->result;
        pScriptVariables->delayedMessageThread = vframe->delayedMessageThread;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Grothobunny_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Grothobunny_UnpackStaticResources(ScriptState *pSS) {
}
