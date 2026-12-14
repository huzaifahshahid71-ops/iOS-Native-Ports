#include "openblood/decompiled.h"
#include "M08_Socializingtourist.h"
#include "module-support.h"

enum {
    AlienAcceptTalkPartnerOffset = 0x2D4
};

extern REF M08_Socializingtourist_savedTouristScripts[50];
extern s32 M08_Socializingtourist_savedSpotOwners[50];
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern anim Alllevels_Human_savedAnim_Patrol_UB_Stand_Guard;
extern u8 M08_Socializingtourist_savedDebugOutput;
extern u32 M08_Socializingtourist_savedRegisteredTourists;
extern u32 M08_Socializingtourist_savedSocialAnimationTourist;
extern u32 M08_Socializingtourist_savedRegisteredSpots;
extern u8 M08_Socializingtourist_savedSocialAnimationActive;

const FUNCTIONCONTROLLER M08_Socializingtourist_root_enter_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_ClaimChatSpot_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_ClearPartnerIfMatches_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_EnterIdle_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_OnStandUp_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_DebugLogSpotOwners_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_root_run_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_ResetGroupPartnerStates_fc;
const STATECONTROLLER M08_Socializingtourist_root;
const FUNCTIONCONTROLLER M08_Socializingtourist_ComputePerceptionPriority_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_FindChatPartnerState_enter_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_FindChatPartnerState_destroy_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_FindChatPartnerState_run_fc;
const STATECONTROLLER M08_Socializingtourist_FindChatPartnerState;
const FUNCTIONCONTROLLER M08_Socializingtourist_SocialAnimationState_enter_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_SocialAnimationState_run_fc;
const STATECONTROLLER M08_Socializingtourist_SocialAnimationState;
const FUNCTIONCONTROLLER M08_Socializingtourist_TurnToFacePartner_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_ChatDialogueState_enter_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_ChatDialogueState_run_fc;
const STATECONTROLLER M08_Socializingtourist_ChatDialogueState;
const FUNCTIONCONTROLLER M08_Socializingtourist_UpdateDebugLineToPartner_fc;
const FUNCTIONCONTROLLER M08_Socializingtourist_AcceptTalkPartnerRequest_fc;
f32 M08_Socializingtourist_root_enter(ScriptState *pSS);
f32 M08_Socializingtourist_ClaimChatSpot(ScriptState *pSS);
void M08_Socializingtourist_Imports(ScriptState *pSS);
f32 M08_Socializingtourist_ClearPartnerIfMatches(ScriptState *pSS);
f32 M08_Socializingtourist_EnterIdle(ScriptState *pSS);
f32 M08_Socializingtourist_OnStandUp(ScriptState *pSS);
f32 M08_Socializingtourist_DebugLogSpotOwners(ScriptState *pSS);
f32 M08_Socializingtourist_root_run(ScriptState *pSS);
f32 M08_Socializingtourist_ResetGroupPartnerStates(ScriptState *pSS);
void M08_Socializingtourist_StaticImports(ScriptState *pSS);
void M08_Socializingtourist_Initialize(void);
f32 M08_Socializingtourist_ComputePerceptionPriority(ScriptState *pSS);
f32 M08_Socializingtourist_PlaySeatedAnimation(ScriptState *pSS);
f32 M08_Socializingtourist_FindChatPartnerState_enter(ScriptState *pSS);
f32 M08_Socializingtourist_FindChatPartnerState_destroy(ScriptState *pSS);
f32 M08_Socializingtourist_FindChatPartnerState_run(ScriptState *pSS);
f32 M08_Socializingtourist_SocialAnimationState_enter(ScriptState *pSS);
f32 M08_Socializingtourist_SocialAnimationState_run(ScriptState *pSS);
f32 M08_Socializingtourist_TurnToFacePartner(ScriptState *pSS);
f32 M08_Socializingtourist_ChatDialogueState_enter(ScriptState *pSS);
f32 M08_Socializingtourist_ChatDialogueState_run(ScriptState *pSS);
void M08_Socializingtourist_UnpackResources(ScriptState *pSS);
void M08_Socializingtourist_UnpackStaticResources(ScriptState *pSS);
f32 M08_Socializingtourist_UpdateDebugLineToPartner(ScriptState *pSS);
f32 M08_Socializingtourist_AcceptTalkPartnerRequest(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_Socializingtourist_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &M08_Socializingtourist_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M08_Socializingtourist_EnterIdle_fc,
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
    &M08_Socializingtourist_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M08_Socializingtourist_OnStandUp_fc,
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
    &M08_Socializingtourist_AcceptTalkPartnerRequest_fc,
    &M08_Socializingtourist_TurnToFacePartner_fc,
    &M08_Socializingtourist_UpdateDebugLineToPartner_fc,
    &M08_Socializingtourist_ClaimChatSpot_fc,
};
enum {
    VSlot_PlayIdleSpeech = 122
};
static const STATECONTROLLER *const M08_Socializingtourist_virtual_states[] = {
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
    &M08_Socializingtourist_ChatDialogueState,
};
const FUNCTIONCONTROLLER M08_Socializingtourist_root_enter_fc = { M08_Socializingtourist_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_ClaimChatSpot_fc = { M08_Socializingtourist_ClaimChatSpot, sizeof(M08_Socializingtourist_ClaimChatSpot_Frame), SC_LOCALS_SIZE(M08_Socializingtourist_ClaimChatSpot_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_ClearPartnerIfMatches_fc = { M08_Socializingtourist_ClearPartnerIfMatches, sizeof(M08_Socializingtourist_ClearPartnerIfMatches_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_EnterIdle_fc = { M08_Socializingtourist_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_OnStandUp_fc = { M08_Socializingtourist_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_DebugLogSpotOwners_fc = { M08_Socializingtourist_DebugLogSpotOwners, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_root_run_fc = { M08_Socializingtourist_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_ResetGroupPartnerStates_fc = { M08_Socializingtourist_ResetGroupPartnerStates, sizeof(M08_Socializingtourist_ResetGroupPartnerStates_Frame), SC_LOCALS_SIZE(M08_Socializingtourist_ResetGroupPartnerStates_Frame, memberOffset), 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_ComputePerceptionPriority_fc = { M08_Socializingtourist_ComputePerceptionPriority, sizeof(M08_Socializingtourist_ComputePerceptionPriority_Frame), SC_LOCALS_SIZE(M08_Socializingtourist_ComputePerceptionPriority_Frame, priority), 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_PlaySeatedAnimation_fc = { M08_Socializingtourist_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_FindChatPartnerState_enter_fc = { M08_Socializingtourist_FindChatPartnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_FindChatPartnerState_destroy_fc = { M08_Socializingtourist_FindChatPartnerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_FindChatPartnerState_run_fc = { M08_Socializingtourist_FindChatPartnerState_run, sizeof(M08_Socializingtourist_FindChatPartnerState_run_Frame), SC_LOCALS_SIZE(M08_Socializingtourist_FindChatPartnerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_SocialAnimationState_enter_fc = { M08_Socializingtourist_SocialAnimationState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_SocialAnimationState_run_fc = { M08_Socializingtourist_SocialAnimationState_run, sizeof(M08_Socializingtourist_SocialAnimationState_run_Frame), SC_LOCALS_SIZE(M08_Socializingtourist_SocialAnimationState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_TurnToFacePartner_fc = { M08_Socializingtourist_TurnToFacePartner, sizeof(M08_Socializingtourist_TurnToFacePartner_Frame), SC_LOCALS_SIZE(M08_Socializingtourist_TurnToFacePartner_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_ChatDialogueState_enter_fc = { M08_Socializingtourist_ChatDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_ChatDialogueState_run_fc = { M08_Socializingtourist_ChatDialogueState_run, sizeof(M08_Socializingtourist_ChatDialogueState_run_Frame), SC_LOCALS_SIZE(M08_Socializingtourist_ChatDialogueState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_UpdateDebugLineToPartner_fc = { M08_Socializingtourist_UpdateDebugLineToPartner, sizeof(M08_Socializingtourist_UpdateDebugLineToPartner_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Socializingtourist_AcceptTalkPartnerRequest_fc = { M08_Socializingtourist_AcceptTalkPartnerRequest, sizeof(M08_Socializingtourist_AcceptTalkPartnerRequest_Frame), SC_LOCALS_SIZE(M08_Socializingtourist_AcceptTalkPartnerRequest_Frame, unknown1F), 0 };
const STATECONTROLLER M08_Socializingtourist_root = { &M08_Socializingtourist_root_run_fc, &M08_Socializingtourist_root_enter_fc, 0, 0, M08_Socializingtourist_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M08_Socializingtourist_FindChatPartnerState = { &M08_Socializingtourist_FindChatPartnerState_run_fc, &M08_Socializingtourist_FindChatPartnerState_enter_fc, &M08_Socializingtourist_FindChatPartnerState_destroy_fc, 0, M08_Socializingtourist_functions, 2, 5, &M08_Socializingtourist_root, 0 };
const STATECONTROLLER M08_Socializingtourist_SocialAnimationState = { &M08_Socializingtourist_SocialAnimationState_run_fc, &M08_Socializingtourist_SocialAnimationState_enter_fc, 0, 0, M08_Socializingtourist_functions, 2, 5, &M08_Socializingtourist_root, 0 };
const STATECONTROLLER M08_Socializingtourist_ChatDialogueState = { &M08_Socializingtourist_ChatDialogueState_run_fc, &M08_Socializingtourist_ChatDialogueState_enter_fc, 0, 0, M08_Socializingtourist_functions, 2, 5, &M08_Socializingtourist_root, 0 };
static const SCRIPTIMPORT M08_Socializingtourist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u32 M08_Socializingtourist_savedRegisteredTourists;
extern u32 M08_Socializingtourist_savedRegisteredSpots;
extern u8 M08_Socializingtourist_savedSocialAnimationActive;
extern u32 M08_Socializingtourist_savedSocialAnimationTourist;
extern u8 M08_Socializingtourist_savedDebugOutput;
static const SAVEGAMESTATICS M08_Socializingtourist_statics[] = { { SGST_RAW, sizeof(M08_Socializingtourist_savedTouristScripts), M08_Socializingtourist_savedTouristScripts }, { SGST_RAW, sizeof(M08_Socializingtourist_savedSpotOwners), M08_Socializingtourist_savedSpotOwners }, { SGST_RAW, sizeof(M08_Socializingtourist_savedRegisteredTourists), &M08_Socializingtourist_savedRegisteredTourists }, { SGST_RAW, sizeof(M08_Socializingtourist_savedRegisteredSpots), &M08_Socializingtourist_savedRegisteredSpots }, { SGST_RAW, sizeof(M08_Socializingtourist_savedSocialAnimationActive), &M08_Socializingtourist_savedSocialAnimationActive }, { SGST_RAW, sizeof(M08_Socializingtourist_savedSocialAnimationTourist), &M08_Socializingtourist_savedSocialAnimationTourist }, { SGST_RAW, sizeof(M08_Socializingtourist_savedDebugOutput), &M08_Socializingtourist_savedDebugOutput }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_Socializingtourist = {
    "M08_Socializingtourist",
    sizeof(M08_Socializingtourist_Variables),
    sizeof(M08_Socializingtourist_StateVariables),
    &M08_Socializingtourist_root,
    &__ob_script_Alllevels_Civilian,
    M08_Socializingtourist_virtual_states,
    0,
    M08_Socializingtourist_Initialize,
    M08_Socializingtourist_statics,
    M08_Socializingtourist_Imports,
    M08_Socializingtourist_StaticImports,
    M08_Socializingtourist_UnpackResources,
    M08_Socializingtourist_UnpackStaticResources,
    M08_Socializingtourist_properties
};

f32 M08_Socializingtourist_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Socializingtourist_Variables *pScriptVariables;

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
    case 2: {
        M08_Socializingtourist_Variables *tourist = pScriptVariables;
        tourist->debugLineHandle = -1;
        tourist->spotIndex = -1;
        tourist->partnerActor = (REF)-1;
    }
        pScriptVariables->animLoopFlags = 1;
        pScriptVariables->facingPartner = 0;
        pScriptVariables->isIdle = 0;
        pScriptVariables->seatedAnimationPending = 1;
        pScriptVariables->idleAnim1 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Do_Nothing");
        pScriptVariables->idleAnim2 = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Do_Nothing_Left");
        pScriptVariables->introAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitRelaxed_Start");
        pScriptVariables->idleAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitRelaxed_Lean");
        pScriptVariables->sitRelaxedStopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitRelaxed_Stop");
        pScriptVariables->idleState = &M08_Socializingtourist_FindChatPartnerState;
        pScriptVariables->partnerIndex = 0x31;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    M08_Socializingtourist_UpdateDebugLineToPartner_Frame M08_Socializingtourist_UpdateDebugLineToPartner;
    LocalVarEntry header;
} M08_Socializingtourist_ClaimChatSpot_Children;

f32 M08_Socializingtourist_ClaimChatSpot(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Socializingtourist_ClaimChatSpot_Frame *frame;
    volatile M08_Socializingtourist_ClaimChatSpot_Frame *vframe;
    LocalVarEntry *child;
    s32 debugLineHandle2;
    s32 firstSpotIndex2;
    s32 spotIndex2;
    M08_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Socializingtourist_ClaimChatSpot_Frame *)pFrame;
    vframe = (volatile M08_Socializingtourist_ClaimChatSpot_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Socializingtourist_ClaimChatSpot_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Socializingtourist_ClaimChatSpot_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->spotIndex != -1) {
            break;
        }
        pScriptVariables->spotIndex = pScriptVariables->firstSpotIndex;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        frame->lastSpotIndex = ScriptImports.Zlist__Getcount(pScriptVariables->spotList) - 1;
        for (;;) {
            firstSpotIndex2 = pScriptVariables->firstSpotIndex;
            spotIndex2 = pScriptVariables->spotIndex;
            if (spotIndex2 >= (vframe->lastSpotIndex + firstSpotIndex2) || M08_Socializingtourist_savedSpotOwners[spotIndex2] == -1) {
                break;
            }
            pScriptVariables->spotIndex = spotIndex2 + 1;
        }
        if (spotIndex2 == (vframe->lastSpotIndex + firstSpotIndex2)) {
            pScriptVariables->spotIndex = -1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            break;
        }
        M08_Socializingtourist_savedSpotOwners[spotIndex2] = pScriptVariables->selfIndex;
        if ((M08_Socializingtourist_savedDebugOutput) & 0xFF) {
            __ob_rt_call(pSS, pFrame, 2, &M08_Socializingtourist_DebugLogSpotOwners_fc);
            return SC_CONTINUE;
        }
    case 2:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->spotList, pScriptVariables->spotIndex - pScriptVariables->firstSpotIndex);
        debugLineHandle2 = pScriptVariables->debugLineHandle;
        if (debugLineHandle2 == -1) {
            pScriptVariables->debugLineHandle = ScriptImports.Debugfunctions__Displaypermanentscriptline(pSS->m_rThis, vframe->ref, DEBUG_COLOR_YELLOW);
        } else {
            ScriptImports.Debugfunctions__Modifypermanentscriptline(debugLineHandle2, pSS->m_rThis, vframe->ref, DEBUG_COLOR_YELLOW);
        }
        if (vframe->ref != 0) {
            pScriptVariables->partnerActor = vframe->ref;
            pScriptVariables->debugLineColor = 0xFFFF00;
            {
                volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
                args->waypoint = vframe->ref;
                args->followUp = &M08_Socializingtourist_UpdateDebugLineToPartner_fc;
                args->faceWaypoint = 1;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_Socializingtourist_Imports(ScriptState *pSS) {
    M08_Socializingtourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef390, sizeof(pScriptVariables->importedRef390));
    SF.Input(&pScriptVariables->spotList, sizeof(pScriptVariables->spotList));
}

f32 M08_Socializingtourist_ClearPartnerIfMatches(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M08_Socializingtourist_ClearPartnerIfMatches_Frame *vframe;
    s32 candidateIndex;
    M08_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M08_Socializingtourist_ClearPartnerIfMatches_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        candidateIndex = vframe->candidateIndex;
        if (candidateIndex == pScriptVariables->partnerIndex) {
            pScriptVariables->partnerIndex = 0x31;
            pScriptVariables->talkedTo[candidateIndex] = 2.0f;
            pScriptVariables->facingPartner = 0;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Socializingtourist_Variables *pScriptVariables;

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
        pScriptVariables->isIdle = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->seatedAnimationPending = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_DebugLogSpotOwners(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_Socializingtourist_root_enter_fc);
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

f32 M08_Socializingtourist_ResetGroupPartnerStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Socializingtourist_ResetGroupPartnerStates_Frame *frame;
    volatile M08_Socializingtourist_ResetGroupPartnerStates_Frame *vframe;
    M08_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Socializingtourist_ResetGroupPartnerStates_Frame *)pFrame;
    vframe = (volatile M08_Socializingtourist_ResetGroupPartnerStates_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->memberOffset = pScriptVariables->groupStart;
        for (;;) {
        case 2:
        case 4:
            if ((vframe->memberOffset + pScriptVariables->groupStart) >= pScriptVariables->groupCount) {
                return __ob_rt_return(pSS);
            }
            pScriptVariables->talkedTo[vframe->memberOffset] = 0;
        case 3:
            frame->memberOffset = vframe->memberOffset + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

void M08_Socializingtourist_StaticImports(ScriptState *pSS) {
}

void M08_Socializingtourist_Initialize(void) {
    M08_Socializingtourist_savedRegisteredTourists = 0;
    M08_Socializingtourist_savedSocialAnimationTourist = 0x31;
    M08_Socializingtourist_savedRegisteredSpots = 0;
    (M08_Socializingtourist_savedSocialAnimationActive) = 0;
    (M08_Socializingtourist_savedDebugOutput) = 0;
}

f32 M08_Socializingtourist_ComputePerceptionPriority(ScriptState *pSS) {
    struct SocializingBaseVars {
        ScriptFlagWord baseFlags;
    };
    struct PriorityFrame {
        LocalVarEntry header;
        u8 pad_14[0x18];
        u32 priorityBand;
        u8 pad_30[0xC];
        s32 priority;
    };
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct PriorityFrame) == 0x40 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct SocializingBaseVars *vars = (const struct SocializingBaseVars *)pSS->m_pScriptVariables;
    struct PriorityFrame *frame = (struct PriorityFrame *)pFrame;
    volatile M08_Socializingtourist_ComputePerceptionPriority_Frame *vframe = (volatile M08_Socializingtourist_ComputePerceptionPriority_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->baseFlags.bits.b15) {
            switch (vframe->perception.level) {
            case eInterestlevel_Neutral:
                vframe->priority = 6;
                break;
            case eInterestlevel_Interesting:
                vframe->priority = 5;
                break;
            case eInterestlevel_Strange:
                vframe->priority = 4;
                break;
            case eInterestlevel_Suspicious:
                vframe->priority = 2;
                break;
            case eInterestlevel_Threatening:
                vframe->priority = 0;
                break;
            }
        } else {
            switch (vframe->perception.level) {
            case eInterestlevel_Neutral:
                vframe->priority = 20;
                break;
            case eInterestlevel_Interesting:
                vframe->priority = 10;
                break;
            case eInterestlevel_Strange:
                vframe->priority = 10;
                break;
            case eInterestlevel_Suspicious:
                vframe->priority = 6;
                break;
            case eInterestlevel_Threatening:
                vframe->priority = 2;
                break;
            }
        }
        if (vframe->priority != SF.GetPriority(pSS)) {
            SF.SetPriority(pSS, vframe->priority);
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_PlaySeatedAnimation(ScriptState *pSS) {
    struct SocializingAnimVars {
        u8 pad_00[0x290];
        ScriptFlagWord socialFlags;
        u8 pad_294[0x10];
        s32 animLoopFlags;
        u8 pad_2A8[0x388 - 0x2A8];
        anim idleAnim;
        anim introAnim;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 loopCount;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct SocializingAnimVars) == 0x38C ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Socializingtourist_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 need = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayIdleSpeech)->m_lInputSize;
        if (frameSize < need) {
            frameSize = need;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->seatedAnimationPending) {
            volatile struct PlayAnimArgs *args;
            if (ScriptImports.Engine__Random() < 0.5f) {
                vars->animLoopFlags = 0x8001;
            }
            args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = vars->introAnim;
            args->loopCount = vars->animLoopFlags;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 2:
            vars->seatedAnimationPending = 0;
        }
        if (0.98f < ScriptImports.Engine__Random()) {
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayIdleSpeech));
            return SC_CONTINUE;
        }
    case 3: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->idleAnim;
        args->loopCount = vars->animLoopFlags;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_FindChatPartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 spotIndex2;
    M08_Socializingtourist_Variables *pScriptVariables;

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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M08_Socializingtourist_FindChatPartnerState;
        spotIndex2 = pScriptVariables->spotIndex;
        if (spotIndex2 == -1) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
        M08_Socializingtourist_savedSpotOwners[spotIndex2] = -1;
        if ((M08_Socializingtourist_savedDebugOutput) & 0xFF) {
            __ob_rt_call(pSS, pFrame, 2, &M08_Socializingtourist_DebugLogSpotOwners_fc);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->spotIndex = -1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_FindChatPartnerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (M08_Socializingtourist_savedSocialAnimationTourist == pScriptVariables->selfIndex) {
            (M08_Socializingtourist_savedSocialAnimationActive) = 0;
            M08_Socializingtourist_savedSocialAnimationTourist = 0x31;
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M08_Socializingtourist_ClaimChatSpot_Frame M08_Socializingtourist_ClaimChatSpot;
    M08_Socializingtourist_ClearPartnerIfMatches_Frame M08_Socializingtourist_ClearPartnerIfMatches;
    M08_Socializingtourist_ResetGroupPartnerStates_Frame M08_Socializingtourist_ResetGroupPartnerStates;
    M08_Socializingtourist_TurnToFacePartner_Frame M08_Socializingtourist_TurnToFacePartner;
    M08_Socializingtourist_UpdateDebugLineToPartner_Frame M08_Socializingtourist_UpdateDebugLineToPartner;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M08_Socializingtourist_FindChatPartnerState_run_Children;

f32 M08_Socializingtourist_FindChatPartnerState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct SocializingTouristVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, touristFlags)];
        ScriptFlagWord socialFlags;
        s32 groupCount;
        s32 debugLineColor;
        s32 groupStart;
        u8 pad_2A0[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, debugLineHandle) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, firstSpotIndex)];
        s32 debugLineHandle;
        s32 spotIndex;
        s32 partnerIndex;
        s32 selfIndex;
        f32 talkedTo[50];
        REF partnerActor;
    };
    struct SocialState1Frame {
        LocalVarEntry header;
        u8 inviteBits;
        u8 pad_15[3];
        s32 approachResult;
        s32 candidateIndex;
        REF partnerSS;
    };
    struct SetMoodAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PartnerNotifyArgs {
        LocalVarEntry header;
        s32 senderIndex;
    };
    struct InviteArgs {
        LocalVarEntry header;
        u8 accepted;
        u8 pad_15[3];
        s32 senderIndex;
    };
    struct ApproachArgs {
        LocalVarEntry header;
        s32 result;
        f32 stopDist;
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct SocializingTouristVars) == 0x384 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct SocialState1Frame) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct SocializingTouristVars *vars = (struct SocializingTouristVars *)pSS->m_pScriptVariables;
    struct SocialState1Frame *frame = (struct SocialState1Frame *)pFrame;
    volatile struct SocialState1Frame *vframe = (volatile struct SocialState1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Socializingtourist_FindChatPartnerState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Socializingtourist_FindChatPartnerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct SetMoodAnimArgs *args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        if (vars->partnerIndex != 49 && vars->socialFlags.bits.b2) {
            vframe->partnerSS = M08_Socializingtourist_savedTouristScripts[vars->partnerIndex];
            ((volatile struct PartnerNotifyArgs *)pFrame->m_pNextVariables)->senderIndex = vars->selfIndex;
            return __ob_rt_alien_call(pSS, vframe->partnerSS, pFrame, 3, &M08_Socializingtourist_ClearPartnerIfMatches_fc);
        case 3:
            vars->socialFlags.bits.b2 = 0;
            vars->partnerIndex = 49;
        }
        if (vars->socialFlags.bits.b1) {
            if (vars->spotIndex != -1) {
                M08_Socializingtourist_savedSpotOwners[vars->spotIndex] = -1;
                if (*(_Bool *)&M08_Socializingtourist_savedDebugOutput) {
                    __ob_rt_call(pSS, pFrame, 4, &M08_Socializingtourist_DebugLogSpotOwners_fc);
                    return SC_CONTINUE;
                }
            case 4:
                vars->spotIndex = -1;
            }
            vars->socialFlags.bits.b1 = 0;
            __ob_rt_call(pSS, pFrame, 5, &M08_Socializingtourist_ResetGroupPartnerStates_fc);
            return SC_CONTINUE;
        case 5:
            __ob_rt_call(pSS, pFrame, 6, &M08_Socializingtourist_ClaimChatSpot_fc);
            return SC_CONTINUE;
        }
    case 6:
        if (vars->partnerIndex == 49) {
            if (ScriptImports.Engine__Random() < 0.8f) {
                __ob_rt_call(pSS, pFrame, 7, &M08_Socializingtourist_ClaimChatSpot_fc);
                return SC_CONTINUE;
            }
            vframe->candidateIndex = vars->groupStart;
        case 8:
        case 16:
candidate_loop:
            if (vframe->candidateIndex < vars->groupCount + vars->groupStart) {
                if (vframe->candidateIndex != vars->selfIndex && vars->talkedTo[vframe->candidateIndex] < 1.0f) {
                    if (*(_Bool *)&M08_Socializingtourist_savedSocialAnimationActive && (s32)(M08_Socializingtourist_savedSocialAnimationTourist) != vars->selfIndex) {
                        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Socializingtourist_SocialAnimationState;
                        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
                        return SC_CONTINUE;
                    }
                case 9:
                    if (vars->partnerIndex == 49) {
                        const FUNCTIONCONTROLLER *inviteFn;
                        vframe->partnerSS = M08_Socializingtourist_savedTouristScripts[vframe->candidateIndex];
                        inviteFn = SF.GetAlienVirtualTableEntry(vframe->partnerSS, AlienAcceptTalkPartnerOffset);
                        if (vframe->partnerSS != 0) {
                            u16 need = inviteFn->m_lInputSize;
                            if ((u16)pFrame->m_lNextVariablesSize < need) {
                                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, need);
                            }
                        }
                        ((volatile struct InviteArgs *)pFrame->m_pNextVariables)->senderIndex = vars->selfIndex;
                        return __ob_rt_alien_call(pSS, vframe->partnerSS, pFrame, 10, inviteFn);
                    }
                }
            case 15:
next_candidate:
                vframe->candidateIndex++;
                if (__ob_rt_check_timeout(pSS, 16)) {
                    return 0.0f;
                }
                goto candidate_loop;
            }
        case 17:
            if (vars->partnerIndex == 49) {
                vars->socialFlags.bits.b1 = 1;
            }
        }
    case 7:
        if (vars->socialFlags.bits.b2) {
            ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Socializingtourist_ChatDialogueState;
            __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 18:
        vars->socialFlags.bits.b1 = 1;
        pFrame->m_lFunctionIndex = 19;
        return 20.0f;
    case 10:
        ((FlagBits8 *)&frame->inviteBits)->b0 = ((FlagBits8 *)&((struct InviteArgs *)pFrame->m_pNextVariables)->accepted)->b0;
        ((volatile FlagBits8 *)&frame->inviteBits)->b1 = ((volatile FlagBits8 *)&frame->inviteBits)->b0;
        pFrame->m_lFunctionIndex = 11;
        return 0.0f;
    case 11:
        if (((volatile FlagBits8 *)&frame->inviteBits)->b1) {
            ScriptState *partnerState;
            volatile struct ApproachArgs *approach;
            vars->partnerIndex = vframe->candidateIndex;
            *(_Bool *)&M08_Socializingtourist_savedSocialAnimationActive = 0;
            M08_Socializingtourist_savedSocialAnimationTourist = 49;
            if (vars->debugLineHandle == -1) {
                partnerState = SF.GetAlienScriptState(vframe->partnerSS);
                if (partnerState == NULL) {
                    return SC_TERMINATE;
                }
                vars->debugLineHandle = ScriptImports.Debugfunctions__Displaypermanentscriptline(pSS->m_rThis, partnerState->m_rThis, DEBUG_COLOR_GREEN);
            } else {
                partnerState = SF.GetAlienScriptState(vframe->partnerSS);
                if (partnerState == NULL) {
                    return SC_TERMINATE;
                }
                ScriptImports.Debugfunctions__Modifypermanentscriptline(vars->debugLineHandle, pSS->m_rThis, partnerState->m_rThis, DEBUG_COLOR_GREEN);
            }
            partnerState = SF.GetAlienScriptState(vframe->partnerSS);
            if (partnerState == NULL) {
                return SC_TERMINATE;
            }
            vars->partnerActor = partnerState->m_rThis;
            vars->debugLineColor = 0xFF00;
            partnerState = SF.GetAlienScriptState(vframe->partnerSS);
            if (partnerState == NULL) {
                return SC_TERMINATE;
            }
            approach = (volatile struct ApproachArgs *)pFrame->m_pNextVariables;
            approach->target = partnerState->m_rThis;
            approach->stopDist = -100.0f;
            approach->callback = &M08_Socializingtourist_UpdateDebugLineToPartner_fc;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        }
        *(_Bool *)&M08_Socializingtourist_savedSocialAnimationActive = 0;
        M08_Socializingtourist_savedSocialAnimationTourist = 49;
    case 14:
        *(_Bool *)&M08_Socializingtourist_savedSocialAnimationActive = 0;
        M08_Socializingtourist_savedSocialAnimationTourist = 49;
        goto next_candidate;
    case 12:
        vframe->approachResult = ((volatile struct ApproachArgs *)pFrame->m_pNextVariables)->result;
        ((volatile struct PartnerNotifyArgs *)pFrame->m_pNextVariables)->senderIndex = vars->selfIndex;
        return __ob_rt_alien_call(pSS, vframe->partnerSS, pFrame, 13, &M08_Socializingtourist_TurnToFacePartner_fc);
    case 13:
        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Socializingtourist_ChatDialogueState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 19:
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

f32 M08_Socializingtourist_SocialAnimationState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->animationFinished = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M08_Socializingtourist_SocialAnimationState_run_Children;

f32 M08_Socializingtourist_SocialAnimationState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct SocializingWaitVars {
        ScriptFlagWord baseFlags;
        u8 pad_04[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, idleState) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, lastVisualFlags)];
        const STATECONTROLLER *returnState;
        u8 pad_2C[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, status) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, approachSource)];
        ScriptFlagWord moodFlags;
        u8 pad_F0[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, playback) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, secondsUntilDizzy)];
        s32 animHandle;
        u8 pad_FC[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, selfIndex) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, firstScriptAnim)];
        s32 selfIndex;
        u8 pad_2B8[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, idleAnim1) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, talkedTo)];
        anim idleAnim1;
        anim idleAnim2;
    };
    struct SocialState2Frame {
        LocalVarEntry header;
        u8 savedFlagBit12;
        u8 pad_15[3];
        f32 tensionOrRoll;
    };
    struct FocusArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct SocializingWaitVars) == 0x388 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct SocialState2Frame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct SocializingWaitVars *vars = (struct SocializingWaitVars *)pSS->m_pScriptVariables;
    struct SocialState2Frame *frame = (struct SocialState2Frame *)pFrame;
    volatile struct SocialState2Frame *vframe = (volatile struct SocialState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Socializingtourist_SocialAnimationState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Socializingtourist_SocialAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->moodFlags.bits.b8) {
            frame->tensionOrRoll = ScriptImports.Zhm3Actor__Gettension(pSS->m_rThis);
            if (vframe->tensionOrRoll < 50.0f) {
                if (vframe->tensionOrRoll < 20.0f) {
                    if (0.85f < ScriptImports.Engine__Random()) {
                        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_IDLE, eAudioEvent_NONE);
                    }
                    frame->tensionOrRoll = ScriptImports.Engine__Random();
                    if (vframe->tensionOrRoll < 0.6f) {
                        if (vframe->tensionOrRoll < 0.5f) {
                            if (vframe->tensionOrRoll < 0.2f) {
                                vars->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                            } else {
                                vars->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vars->idleAnim1, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                            }
                        } else {
                            vars->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vars->idleAnim2, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                        }
                    } else if (vframe->tensionOrRoll < 0.8f) {
                        vars->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Human_savedAnim_Patrol_UB_Stand_Guard, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                    } else {
                        vars->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vars->idleAnim2, ANIMCON_StopMatching | ANIMCON_Mirror, 0.0f, -1.0f, 1.0f);
                    }
                } else {
                    vars->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                }
            } else if (vframe->tensionOrRoll < 60.0f) {
                vars->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
            } else {
                ((FlagBits8 *)&frame->savedFlagBit12)->b0 = vars->baseFlags.bits.b12;
                vars->baseFlags.bits.b12 = 0;
                ((struct FocusArgs *)pFrame->m_pNextVariables)->target = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            case 2:
                vars->animHandle = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
                vars->baseFlags.bits.b12 = ((FlagBits8 *)&frame->savedFlagBit12)->b0;
            }
        } else if (!(*(_Bool *)&M08_Socializingtourist_savedSocialAnimationActive)) {
            *(_Bool *)&M08_Socializingtourist_savedSocialAnimationActive = 1;
            M08_Socializingtourist_savedSocialAnimationTourist = (u32)vars->selfIndex;
            if (vars->returnState != NULL) {
                ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = vars->returnState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 3:;
            }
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

f32 M08_Socializingtourist_TurnToFacePartner(ScriptState *pSS) {
    volatile Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *pFrame;
    M08_Socializingtourist_TurnToFacePartner_Frame *frame;
    volatile M08_Socializingtourist_TurnToFacePartner_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    s32 partnerIndex2;
    M08_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Socializingtourist_TurnToFacePartner_Frame *)pFrame;
    vframe = (volatile M08_Socializingtourist_TurnToFacePartner_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_TurnToFaceObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        partnerIndex2 = pScriptVariables->partnerIndex;
        if (partnerIndex2 == vframe->partnerIndex) {
            vframe->partnerScript = M08_Socializingtourist_savedTouristScripts[partnerIndex2];
            alien = SF.GetAlienScriptState(vframe->partnerScript);
            if (alien == NULL) {
                return SC_TERMINATE;
            }
            next = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
            next->target = alien->m_rThis;
            next->quickTurnByte &= 0xFE;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        vframe->turnFlags = (frame->turnFlags & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->facingPartner = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_ChatDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M08_Socializingtourist_ChatDialogueState_run_Children;

f32 M08_Socializingtourist_ChatDialogueState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct SocializingChatVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, gender)];
        s32 gender;
        ScriptFlagWord socialFlags;
        u8 pad_294[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, partnerIndex) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, groupCount)];
        s32 partnerIndex;
        u8 pad_2B4[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, talkedTo) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, selfIndex)];
        f32 talkedTo[50];
    };
    struct SocialState3Frame {
        LocalVarEntry header;
        u8 dialogBitsLo;
        u8 dialogBitsHi;
        u8 pad_16[2];
        s32 femaleSum;
        f32 roll;
        REF partnerSS;
        s32 partnerGender;
        s32 selfGender;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct StartDialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *resource;
        const char *speaker1;
        const char *speaker2;
        volatile REF partnerSS;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct SocializingChatVars) == 0x380 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct SocialState3Frame) == 0x2C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct SocializingChatVars *vars = (struct SocializingChatVars *)pSS->m_pScriptVariables;
    struct SocialState3Frame *frame = (struct SocialState3Frame *)pFrame;
    volatile struct SocialState3Frame *vframe = (volatile struct SocialState3Frame *)pFrame;
    REF *roster = M08_Socializingtourist_savedTouristScripts;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Socializingtourist_ChatDialogueState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Socializingtourist_ChatDialogueState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        ScriptState *partnerState;
        volatile struct TurnArgs *turn;
        vframe->partnerSS = roster[vars->partnerIndex];
        if (vars->partnerIndex == 49) {
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Socializingtourist_FindChatPartnerState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        vars->socialFlags.bits.b2 = 1;
        vars->talkedTo[vars->partnerIndex] = 1.0f;
        partnerState = SF.GetAlienScriptState(frame->partnerSS);
        if (partnerState == NULL) {
            return SC_TERMINATE;
        }
        turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = partnerState->m_rThis;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        ScriptState *partnerState;
        ((FlagBits8 *)&frame->dialogBitsLo)->b4 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
        vframe->selfGender = vars->gender;
        partnerState = SF.GetAlienScriptState(vframe->partnerSS);
        if (partnerState == NULL) {
            return SC_TERMINATE;
        }
        vframe->partnerGender = ((const struct SocializingChatVars *)partnerState->m_pScriptVariables)->gender;
        vframe->femaleSum = vframe->selfGender + vframe->partnerGender;
        switch (vframe->femaleSum) {
        case 0:
            vframe->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.6f) {
                if (vframe->roll < 0.4f) {
                    if (vframe->roll < 0.2f) {
                        struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                        dlg->resource = "/M08/Dialogue/VIPTouristChatMM1/M08_VTCMM1_";
                        dlg->partnerSS = vframe->partnerSS;
                        dlg->speaker1 = "CPGMA";
                        dlg->speaker2 = "CPGMB";
                        ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
                        return SC_CONTINUE;
                    }
                    {
                        struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                        dlg->resource = "/M08/Dialogue/VIPTouristChatMM2/M08_VTCMM2_";
                        dlg->partnerSS = vframe->partnerSS;
                        dlg->speaker1 = "CPGMA";
                        dlg->speaker2 = "CPGMB";
                        ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_StartDialogue_fc);
                        return SC_CONTINUE;
                    }
                }
                {
                    struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                    dlg->resource = "/M08/Dialogue/VIPBarChat1/M08_VIPBC1_";
                    dlg->partnerSS = vframe->partnerSS;
                    dlg->speaker1 = "VIPGA";
                    dlg->speaker2 = "VIPGB";
                    ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                    __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_StartDialogue_fc);
                    return SC_CONTINUE;
                }
            }
            if (vframe->roll < 0.8f) {
                struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                dlg->resource = "/M08/Dialogue/VIPBarChat2/M08_VIPBC2_";
                dlg->partnerSS = vframe->partnerSS;
                dlg->speaker1 = "VIPGA";
                dlg->speaker2 = "VIPGB";
                ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_StartDialogue_fc);
                return SC_CONTINUE;
            }
            {
                struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                dlg->resource = "/M08/Dialogue/VIPBarChat3/M08_VIPBC3_";
                dlg->partnerSS = vframe->partnerSS;
                dlg->speaker1 = "VIPGA";
                dlg->speaker2 = "VIPGB";
                ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_StartDialogue_fc);
                return SC_CONTINUE;
            }
        case 1:
            if (ScriptImports.Engine__Random() < 0.33f) {
                struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                dlg->resource = "/M08/Dialogue/VIPTouristChatMF1/M08_VTCMF1_";
                dlg->partnerSS = vframe->partnerSS;
                dlg->speaker1 = "CPGM";
                dlg->speaker2 = "CTF";
                ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_StartDialogue_fc);
                return SC_CONTINUE;
            }
            if (ScriptImports.Engine__Random() < 0.5f) {
                struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                dlg->resource = "/M08/Dialogue/VIPTouristChatMF2/M08_VTCMF2_";
                dlg->partnerSS = vframe->partnerSS;
                dlg->speaker1 = "CTF";
                dlg->speaker2 = "CPGM";
                ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_StartDialogue_fc);
                return SC_CONTINUE;
            }
            {
                struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                dlg->resource = "/M08/Dialogue/VIPTouristChatMF3/M08_VTCMF3_";
                dlg->partnerSS = vframe->partnerSS;
                dlg->speaker1 = "CPGM";
                dlg->speaker2 = "CTF";
                ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_StartDialogue_fc);
                return SC_CONTINUE;
            }
        case 2:
            if (ScriptImports.Engine__Random() < 0.5f) {
                struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                dlg->resource = "/M08/Dialogue/VIPTouristChatFF1/M08_VTCFF1_";
                dlg->partnerSS = vframe->partnerSS;
                dlg->speaker1 = "CTFA";
                dlg->speaker2 = "CTFB";
                ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_StartDialogue_fc);
                return SC_CONTINUE;
            }
            {
                struct StartDialogArgs *dlg = (struct StartDialogArgs *)pFrame->m_pNextVariables;
                dlg->resource = "/M08/Dialogue/VIPTouristChatFF2/M08_VTCFF2_";
                dlg->partnerSS = vframe->partnerSS;
                dlg->speaker1 = "CTFA";
                dlg->speaker2 = "CTFB";
                ((volatile FlagBits8 *)&dlg->options)->b0 = 0;
                __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_StartDialogue_fc);
                return SC_CONTINUE;
            }
        }
        goto loop_continue;
    }
    case 4:
        ((volatile FlagBits8 *)&frame->dialogBitsLo)->b5 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 5:
        ((volatile FlagBits8 *)&frame->dialogBitsLo)->b6 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 6:
        ((volatile FlagBits8 *)&frame->dialogBitsLo)->b7 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 7:
        ((volatile FlagBits8 *)&frame->dialogBitsHi)->b0 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 8:
        ((volatile FlagBits8 *)&frame->dialogBitsHi)->b1 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 9:
        ((volatile FlagBits8 *)&frame->dialogBitsHi)->b2 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 10:
        ((volatile FlagBits8 *)&frame->dialogBitsLo)->b0 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 11:
        ((volatile FlagBits8 *)&frame->dialogBitsLo)->b1 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 12:
        ((volatile FlagBits8 *)&frame->dialogBitsLo)->b2 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case 13:
        ((volatile FlagBits8 *)&frame->dialogBitsLo)->b3 = ((struct StartDialogArgs *)pFrame->m_pNextVariables)->result;
    default:
loop_continue:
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

void M08_Socializingtourist_UnpackResources(ScriptState *pSS) {
}

void M08_Socializingtourist_UnpackStaticResources(ScriptState *pSS) {
}

f32 M08_Socializingtourist_UpdateDebugLineToPartner(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Socializingtourist_UpdateDebugLineToPartner_Frame *frame;
    s32 debugLineHandle2;
    M08_Socializingtourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Socializingtourist_UpdateDebugLineToPartner_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        debugLineHandle2 = pScriptVariables->debugLineHandle;
        if (debugLineHandle2 == -1) {
            frame->updateResult = 0;
            break;
        }
        frame->updateResult = ScriptImports.Debugfunctions__Modifypermanentscriptline(debugLineHandle2, pSS->m_rThis, pScriptVariables->partnerActor, pScriptVariables->debugLineColor);
    }
    return __ob_rt_return(pSS);
}

f32 M08_Socializingtourist_AcceptTalkPartnerRequest(ScriptState *pSS) {
    typedef struct {
        u8 beforeTalkSlot[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, spotIndex)];
        s32 talkSlot;
        s32 partner;
        u8 beforePartnerStates[SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, talkedTo) - SC_MEMBER_OFFSET(M08_Socializingtourist_Variables, selfIndex)];
        f32 partnerStates[50];
    } TouristVariables;
    typedef char check_tourist_variables[(sizeof(void *) != 4 || sizeof(TouristVariables) == 0x380) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 accepted;
        u8 beforeCandidate[3];
        volatile s32 candidate;
        volatile u8 available : 1;
        volatile u8 : 7;
    } PartnerRequestFrame;
    typedef char check_partner_request_frame[(sizeof(void *) != 4 || sizeof(PartnerRequestFrame) == 0x20) ? 1 : -1];
    enum { NoTalkSlot = -1,
        NoPartner = 49 };
    PartnerRequestFrame *pFrame = (PartnerRequestFrame *)__ob_rt_frame(pSS);
    TouristVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->talkSlot == NoTalkSlot && variables->partner == NoPartner) {
            pFrame->available = variables->partnerStates[pFrame->candidate] < 1.0f;
            if (pFrame->available) {
                variables->partner = pFrame->candidate;
                pFrame->accepted = 1;
            } else {
                pFrame->accepted = 0;
            }
        } else {
            pFrame->accepted = 0;
        }
    }
    return __ob_rt_return(pSS);
}
