#include "openblood/decompiled.h"
#include "M10_M10_Civilian.h"
#include "Alllevels/Civilian.h"

#define M10_M10_CROUPIER_BLACKJACK_VARIABLES \
    M10_M10_CIVILIAN_VARIABLES \
    REF table; \
    anim collectCards; \
    anim dealCard; \
    anim rouletteAmbient; \
    anim talkToPlayers; \
    REF firstCard; \
    REF secondCard; \
    REF thirdCard; \
    REF fourthCard; \
    REF firstPlayer; \
    REF secondPlayer; \
    REF commandTarget;

typedef struct {
    M10_M10_CROUPIER_BLACKJACK_VARIABLES
} M10_M10_Croupier_Blackjack_Variables;
typedef char check_m10_m10_croupier_blackjack_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Croupier_Blackjack_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *idleState;
} M10_M10_Croupier_Blackjack_SetIdleState_Frame;
typedef char check_m10_m10_croupier_blackjack_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Croupier_Blackjack_SetIdleState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 inside;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Croupier_Blackjack_IsObjectInsideBox_Frame;
typedef char check_m10_m10_croupier_blackjack_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Croupier_Blackjack_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minVal;
    s32 maxVal;
    s32 randomValue;
} M10_M10_Croupier_Blackjack_RandomIntInRange_Frame;
typedef char check_m10_m10_croupier_blackjack_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Croupier_Blackjack_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF card;
    s32 directionX;
    s32 directionY;
    f32 directionZ;
    v3 position;
} M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame;
typedef char check_m10_m10_croupier_blackjack_snapactortofixedposition_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 cardResults;
    u8 unknown15[7];
} M10_M10_Croupier_Blackjack_DealBlackjackState_run_Frame;
typedef char check_m10_m10_croupier_blackjack_dealblackjackstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Croupier_Blackjack_DealBlackjackState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
extern const STATECONTROLLER Alllevels_Human_AttackTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MakeActorVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SaveInterruptedState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartEatingBites_fc;
extern const STATECONTROLLER Alllevels_Human_ConsumeItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayWaitingIdle_fc;
extern const STATECONTROLLER Alllevels_Human_DropRightHandItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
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
extern const FUNCTIONCONTROLLER M10_M10_Civilian_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Civilian;
extern const STATECONTROLLER M10_M10_Civilian_root;
void M10_M10_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_DealBlackjackState_run_fc;
const STATECONTROLLER M10_M10_Croupier_Blackjack_DealBlackjackState;
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_fc;
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_root_run_fc;
const STATECONTROLLER M10_M10_Croupier_Blackjack_root;
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_SetIdleState_fc;
f32 M10_M10_Croupier_Blackjack_DealBlackjackState_run(ScriptState *pSS);
f32 M10_M10_Croupier_Blackjack_root_enter(ScriptState *pSS);
f32 M10_M10_Croupier_Blackjack_SnapActorToFixedPosition(ScriptState *pSS);
void M10_M10_Croupier_Blackjack_Imports(ScriptState *pSS);
f32 M10_M10_Croupier_Blackjack_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Croupier_Blackjack_IsObjectInsideBox(ScriptState *pSS);
f32 M10_M10_Croupier_Blackjack_root_run(ScriptState *pSS);
void M10_M10_Croupier_Blackjack_StaticImports(ScriptState *pSS);
void M10_M10_Croupier_Blackjack_Initialize(void);
f32 M10_M10_Croupier_Blackjack_SetIdleState(ScriptState *pSS);
void M10_M10_Croupier_Blackjack_UnpackResources(ScriptState *pSS);
void M10_M10_Croupier_Blackjack_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Croupier_Blackjack_functions[] = {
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
    &M10_M10_Croupier_Blackjack_IsObjectInsideBox_fc,
    &M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Croupier_Blackjack_virtual_states[] = {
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
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_DealBlackjackState_run_fc = { M10_M10_Croupier_Blackjack_DealBlackjackState_run, sizeof(M10_M10_Croupier_Blackjack_DealBlackjackState_run_Frame), SC_LOCALS_SIZE(M10_M10_Croupier_Blackjack_DealBlackjackState_run_Frame, cardResults), 0 };
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_root_enter_fc = { M10_M10_Croupier_Blackjack_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_fc = { M10_M10_Croupier_Blackjack_SnapActorToFixedPosition, sizeof(M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame), SC_LOCALS_SIZE(M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_RandomIntInRange_fc = { M10_M10_Croupier_Blackjack_RandomIntInRange, sizeof(M10_M10_Croupier_Blackjack_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Croupier_Blackjack_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_IsObjectInsideBox_fc = { M10_M10_Croupier_Blackjack_IsObjectInsideBox, sizeof(M10_M10_Croupier_Blackjack_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Croupier_Blackjack_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_root_run_fc = { M10_M10_Croupier_Blackjack_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Croupier_Blackjack_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Croupier_Blackjack_SetIdleState_Frame, idleState), SC_MEMBER_END(M10_M10_Croupier_Blackjack_SetIdleState_Frame, idleState), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Croupier_Blackjack_SetIdleState_fc = { M10_M10_Croupier_Blackjack_SetIdleState, sizeof(M10_M10_Croupier_Blackjack_SetIdleState_Frame), 0, M10_M10_Croupier_Blackjack_SetIdleState_fc_strings };
const STATECONTROLLER M10_M10_Croupier_Blackjack_root = { &M10_M10_Croupier_Blackjack_root_run_fc, &M10_M10_Croupier_Blackjack_root_enter_fc, 0, 0, M10_M10_Croupier_Blackjack_functions, 1, 6, &M10_M10_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Croupier_Blackjack_DealBlackjackState = { &M10_M10_Croupier_Blackjack_DealBlackjackState_run_fc, 0, 0, 0, M10_M10_Croupier_Blackjack_functions, 2, 6, &M10_M10_Croupier_Blackjack_root, 0 };
static const SCRIPTIMPORT M10_M10_Croupier_Blackjack_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Croupier_Blackjack_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Croupier_Blackjack = {
    "M10_M10_Croupier_Blackjack",
    sizeof(M10_M10_Croupier_Blackjack_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Croupier_Blackjack_root,
    &__ob_script_M10_M10_Civilian,
    M10_M10_Croupier_Blackjack_virtual_states,
    0,
    M10_M10_Croupier_Blackjack_Initialize,
    M10_M10_Croupier_Blackjack_statics,
    M10_M10_Croupier_Blackjack_Imports,
    M10_M10_Croupier_Blackjack_StaticImports,
    M10_M10_Croupier_Blackjack_UnpackResources,
    M10_M10_Croupier_Blackjack_UnpackStaticResources,
    M10_M10_Croupier_Blackjack_properties
};

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame M10_M10_Croupier_Blackjack_SnapActorToFixedPosition;
} M10_M10_Croupier_Blackjack_DealBlackjackState_run_Children;

f32 M10_M10_Croupier_Blackjack_DealBlackjackState_run(ScriptState *pSS) {
    typedef enum { MoveInProgress = 0,
        MoveFailed = 1,
        MoveFinished = 2 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        u8 cardResults;
        u8 padding[3];
        MoveResult approachResult;
    } DealFrame;
    typedef struct {
        LocalVarEntry header;
        MoveResult movementResult;
        u8 useFollowupApproach : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *approachOverride;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PoseArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 padding[3];
        REF actor;
        REF item;
    } HandItemArguments;
    typedef struct {
        LocalVarEntry header;
        REF card;
    } PlaceCardArguments;
    enum {
        SecondCardTaken = 1 << 0,
        SecondCardPlaced = 1 << 1,
        ThirdCardTaken = 1 << 2,
        ThirdCardPlaced = 1 << 3,
        FourthCardTaken = 1 << 4,
        FourthCardPlaced = 1 << 5,
        FirstCardTaken = 1 << 6,
        FirstCardPlaced = 1 << 7
    };
    enum { CallFrameSize = sizeof(M10_M10_Croupier_Blackjack_DealBlackjackState_run_Children),
        FullBody = 1,
        TalkMode = 1,
        AmbientMode = 5 };
    const f32 playerRange = 500.0f;
    LocalVarEntry *pFrame;
    DealFrame *frame;
    const M10_M10_Croupier_Blackjack_Variables *variables;
    LocalVarEntry *allocated;

    pFrame = __ob_rt_frame(pSS);
    frame = (DealFrame *)pFrame;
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
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2: {
        volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->table;
        approach->approachOverride = NULL;
        approach->useFollowupApproach = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->approachResult = ((ApproachArguments *)pFrame->m_pNextVariables)->movementResult;
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->firstPlayer) < playerRange &&
                ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->secondPlayer) < playerRange &&
                ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->commandTarget) < playerRange)) {
        case 34:
        default:
            pFrame->m_lFunctionIndex = 1;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
            return 0.0f;
        }
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_IDLE, eAudioEvent_NONE);
        {
            volatile PoseArguments *pose = (volatile PoseArguments *)pFrame->m_pNextVariables;
            pose->clip = variables->talkToPlayers;
            pose->mode = TalkMode;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4: {
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->dealCard;
        segment->mode = FullBody;
        segment->from = 0.0f;
        segment->to = 16.0f;
        segment->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5: {
        volatile HandItemArguments *hand = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = variables->firstCard;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->cardResults = (frame->cardResults & ~FirstCardTaken) | ((((HandItemArguments *)pFrame->m_pNextVariables)->result & 1) << 6);
        ScriptImports.Zgeom__Makeactive(variables->firstCard);
        {
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->dealCard;
            segment->mode = FullBody;
            segment->from = 16.0f;
            segment->to = 22.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 7: {
        volatile HandItemArguments *hand = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = variables->firstCard;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 8: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->cardResults = (frame->cardResults & ~FirstCardPlaced) | (((HandItemArguments *)child)->result << 7);
        ((volatile PlaceCardArguments *)child)->card = variables->firstCard;
        __ob_rt_call(pSS, pFrame, 9, &M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->dealCard;
        segment->mode = FullBody;
        segment->from = 22.0f;
        segment->to = 30.0f;
        segment->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 10: {
        volatile HandItemArguments *hand = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = variables->secondCard;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 11:
        frame->cardResults = (frame->cardResults & ~SecondCardTaken) | (((HandItemArguments *)pFrame->m_pNextVariables)->result & 1);
        ScriptImports.Zgeom__Makeactive(variables->firstCard);
        {
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->dealCard;
            segment->mode = FullBody;
            segment->from = 30.0f;
            segment->to = 40.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 12: {
        volatile HandItemArguments *hand = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = variables->secondCard;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 13: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->cardResults = (frame->cardResults & ~SecondCardPlaced) | ((((HandItemArguments *)child)->result & 1) << 1);
        ((volatile PlaceCardArguments *)child)->card = variables->secondCard;
        __ob_rt_call(pSS, pFrame, 14, &M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->dealCard;
        segment->mode = FullBody;
        segment->from = 40.0f;
        segment->to = 48.0f;
        segment->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 15: {
        volatile HandItemArguments *hand = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = variables->thirdCard;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 16:
        frame->cardResults = (frame->cardResults & ~ThirdCardTaken) | ((((HandItemArguments *)pFrame->m_pNextVariables)->result & 1) << 2);
        ScriptImports.Zgeom__Makeactive(variables->firstCard);
        {
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->dealCard;
            segment->mode = FullBody;
            segment->from = 48.0f;
            segment->to = 56.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 17: {
        volatile HandItemArguments *hand = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = variables->thirdCard;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 18: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->cardResults = (frame->cardResults & ~ThirdCardPlaced) | ((((HandItemArguments *)child)->result & 1) << 3);
        ((volatile PlaceCardArguments *)child)->card = variables->thirdCard;
        __ob_rt_call(pSS, pFrame, 19, &M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_fc);
        return SC_CONTINUE;
    }
    case 19: {
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->dealCard;
        segment->mode = FullBody;
        segment->from = 56.0f;
        segment->to = 67.0f;
        segment->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 20: {
        volatile HandItemArguments *hand = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = variables->fourthCard;
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 21:
        frame->cardResults = (frame->cardResults & ~FourthCardTaken) | ((((HandItemArguments *)pFrame->m_pNextVariables)->result & 1) << 4);
        ScriptImports.Zgeom__Makeactive(variables->firstCard);
        {
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->dealCard;
            segment->mode = FullBody;
            segment->from = 67.0f;
            segment->to = 94.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 22: {
        volatile HandItemArguments *hand = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = variables->fourthCard;
        __ob_rt_call(pSS, pFrame, 23, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 23: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)child;
        frame->cardResults = (frame->cardResults & ~FourthCardPlaced) | ((((HandItemArguments *)child)->result & 1) << 5);
        segment->clip = variables->dealCard;
        segment->mode = FullBody;
        segment->from = 94.0f;
        segment->to = -1.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 24, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 24:
        SF.SendScriptCommand(variables->firstPlayer, MSG_evm10_startplaying, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 25)) {
            return 0.0f;
        }
    case 25:
        SF.SendScriptCommand(variables->secondPlayer, MSG_evm10_startplaying, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 26)) {
            return 0.0f;
        }
    case 26:
        SF.SendScriptCommand(variables->commandTarget, MSG_evm10_startplaying, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 27)) {
            return 0.0f;
        }
    case 27: {
        volatile PoseArguments *pose = (volatile PoseArguments *)pFrame->m_pNextVariables;
        pose->clip = variables->rouletteAmbient;
        pose->mode = AmbientMode;
        __ob_rt_call(pSS, pFrame, 28, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 28:
        pFrame->m_lFunctionIndex = 29;
        return 10.0f;
    case 29: {
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->collectCards;
        segment->mode = FullBody;
        segment->from = 0.0f;
        segment->to = 19.0f;
        segment->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 30, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 30:
        ScriptImports.Zgeom__Makeinactive(variables->firstCard);
        {
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->collectCards;
            segment->mode = FullBody;
            segment->from = 19.0f;
            segment->to = 25.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 31, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 31:
        ScriptImports.Zgeom__Makeinactive(variables->secondCard);
        {
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->collectCards;
            segment->mode = FullBody;
            segment->from = 25.0f;
            segment->to = 31.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 32, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 32:
        ScriptImports.Zgeom__Makeinactive(variables->thirdCard);
        {
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->collectCards;
            segment->mode = FullBody;
            segment->from = 31.0f;
            segment->to = 38.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 33, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 33:
        ScriptImports.Zgeom__Makeinactive(variables->fourthCard);
        {
            volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            segment->clip = variables->collectCards;
            segment->mode = FullBody;
            segment->from = 38.0f;
            segment->to = -1.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 34, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    LocalVarEntry header;
    M10_M10_Croupier_Blackjack_SetIdleState_Frame M10_M10_Croupier_Blackjack_SetIdleState;
} M10_M10_Croupier_Blackjack_root_enter_Children;

f32 M10_M10_Croupier_Blackjack_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Croupier_Blackjack_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Croupier_Blackjack_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Croupier_Blackjack_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->talkToPlayers = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Roulette_Talk_To_Players");
        pScriptVariables->rouletteAmbient = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Roulette_Ambient");
        pScriptVariables->collectCards = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Card_CollectCard");
        pScriptVariables->dealCard = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Card_DealCard");
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->firstCard);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->secondCard);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->thirdCard);
        ScriptImports.Zgeom__Makeinactive(pScriptVariables->fourthCard);
        ((M10_M10_Croupier_Blackjack_SetIdleState_Frame *)pFrame->m_pNextVariables)->idleState = &M10_M10_Croupier_Blackjack_DealBlackjackState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Croupier_Blackjack_SetIdleState_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Croupier_Blackjack_SnapActorToFixedPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame *frame;
    volatile M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame *vframe;
    v3 *position;
    v3 *direction;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame *)pFrame;
    vframe = (volatile M10_M10_Croupier_Blackjack_SnapActorToFixedPosition_Frame *)pFrame;
    position = &frame->position;
    direction = (v3 *)&frame->directionX;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposdir(vframe->card, position, direction);
        vframe->position.y = -558.0f;
        vframe->directionX = 0;
        vframe->directionY = 0;
        vframe->directionZ = -1.0f;
        ScriptImports.Zgeom__Setposdir(vframe->card, position, direction);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Croupier_Blackjack_Imports(ScriptState *pSS) {
    M10_M10_Croupier_Blackjack_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->table, sizeof(pScriptVariables->table));
    SF.Input(&pScriptVariables->firstCard, sizeof(pScriptVariables->firstCard));
    SF.Input(&pScriptVariables->secondCard, sizeof(pScriptVariables->secondCard));
    SF.Input(&pScriptVariables->thirdCard, sizeof(pScriptVariables->thirdCard));
    SF.Input(&pScriptVariables->fourthCard, sizeof(pScriptVariables->fourthCard));
    SF.Input(&pScriptVariables->firstPlayer, sizeof(pScriptVariables->firstPlayer));
    SF.Input(&pScriptVariables->secondPlayer, sizeof(pScriptVariables->secondPlayer));
    SF.Input(&pScriptVariables->commandTarget, sizeof(pScriptVariables->commandTarget));
}

f32 M10_M10_Croupier_Blackjack_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Croupier_Blackjack_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Croupier_Blackjack_RandomIntInRange_Frame *vframe;
    s32 minVal2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Croupier_Blackjack_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Croupier_Blackjack_RandomIntInRange_Frame *)pFrame;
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

f32 M10_M10_Croupier_Blackjack_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Croupier_Blackjack_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Croupier_Blackjack_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Croupier_Blackjack_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Croupier_Blackjack_IsObjectInsideBox_Frame *)pFrame;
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

f32 M10_M10_Croupier_Blackjack_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Croupier_Blackjack_root_enter_fc);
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

void M10_M10_Croupier_Blackjack_StaticImports(ScriptState *pSS) {
}

void M10_M10_Croupier_Blackjack_Initialize(void) {
}

f32 M10_M10_Croupier_Blackjack_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Croupier_Blackjack_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Croupier_Blackjack_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Croupier_Blackjack_SetIdleState_Frame *)pFrame;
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

void M10_M10_Croupier_Blackjack_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Croupier_Blackjack_UnpackStaticResources(ScriptState *pSS) {
}
