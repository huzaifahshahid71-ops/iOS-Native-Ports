#include "openblood/decompiled.h"
#include "payloads.h"
#include "M11_M11_Baseguest.h"
#include "M11_M11_Drinkingguest.h"
#include "module-support.h"

extern f32 M11_M11_Baseguest_savedStatic0;
extern f32 M11_M11_Baseguest_savedStatic1;
extern f32 M11_M11_Baseguest_savedStatic2;
extern f32 M11_M11_Baseguest_savedStatic3;
extern f32 M11_M11_Baseguest_savedStatic4;
extern f32 M11_M11_Baseguest_savedStatic5;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M11_WalkToViewingSpotWhenLevelControlAllows_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
f32 M11_M11_Drinkingguest_PlayMaleHeavenChatter(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayStrikingOutDialogue_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_StartState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_StartState_run_fc;
const STATECONTROLLER M11_M11_Baseguest_StartState;
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_ReactToStartClap_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_WonderAboutArranger_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHeavenChatter_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHellChatter_fc;
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_PlayMaleHeavenChatter_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayMaleHellChatter_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_root_run_fc;
const STATECONTROLLER M11_M11_Baseguest_root;
const STATECONTROLLER M11_M11_Baseguest_state2;
const FUNCTIONCONTROLLER M11_M11_Baseguest_WatchPerformanceState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_WatchPerformanceState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_WatchPerformanceState_run_fc;
const STATECONTROLLER M11_M11_Baseguest_WatchPerformanceState;
const FUNCTIONCONTROLLER M11_M11_Baseguest_WalkToViewingSpotState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_WalkToViewingSpotState_run_fc;
const STATECONTROLLER M11_M11_Baseguest_WalkToViewingSpotState;
const FUNCTIONCONTROLLER M11_M11_Baseguest_ReactToStrikingOutGuy_fc;
const FUNCTIONCONTROLLER M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_fc;
f32 M11_M11_Baseguest_PlayStrikingOutDialogue(ScriptState *pSS);
f32 M11_M11_Baseguest_root_enter(ScriptState *pSS);
void M11_M11_Baseguest_Imports(ScriptState *pSS);
f32 M11_M11_Baseguest_StartState_enter(ScriptState *pSS);
f32 M11_M11_Baseguest_StartState_run(ScriptState *pSS);
void M11_M11_Baseguest_on_evm11_guystrikingout(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Baseguest_on_evm11_showgotosee(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Baseguest_on_unpausescript(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Baseguest_PlayHitOnHitmanOneLiner(ScriptState *pSS);
f32 M11_M11_Baseguest_ReactToStartClap(ScriptState *pSS);
f32 M11_M11_Baseguest_WonderAboutArranger(ScriptState *pSS);
f32 M11_M11_Baseguest_PlayFemaleHeavenChatter(ScriptState *pSS);
f32 M11_M11_Baseguest_PlayFemaleHellChatter(ScriptState *pSS);
f32 M11_M11_Baseguest_PlayMaleHellChatter(ScriptState *pSS);
void M11_M11_Baseguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Baseguest_root_run(ScriptState *pSS);
void M11_M11_Baseguest_StaticImports(ScriptState *pSS);
void M11_M11_Baseguest_Initialize(void);
f32 M11_M11_Baseguest_WatchPerformanceState_enter(ScriptState *pSS);
f32 M11_M11_Baseguest_WatchPerformanceState_destroy(ScriptState *pSS);
void M11_M11_Baseguest_WatchPerformanceState_on_evm11_startclap(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Baseguest_WatchPerformanceState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Baseguest_WatchPerformanceState_run(ScriptState *pSS);
f32 M11_M11_Baseguest_WalkToViewingSpotState_enter(ScriptState *pSS);
void M11_M11_Baseguest_WalkToViewingSpotState_on_evm11_startclap(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Baseguest_WalkToViewingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Baseguest_WalkToViewingSpotState_run(ScriptState *pSS);
f32 M11_M11_Baseguest_ReactToStrikingOutGuy(ScriptState *pSS);
f32 M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue(ScriptState *pSS);
void M11_M11_Baseguest_UnpackResources(ScriptState *pSS);
void M11_M11_Baseguest_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Baseguest_functions[] = {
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
    &M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc,
    &M11_M11_Baseguest_PlayFemaleHellChatter_fc,
    &M11_M11_Baseguest_PlayFemaleHeavenChatter_fc,
    &M11_M11_Baseguest_PlayMaleHellChatter_fc,
    &M11_M11_Baseguest_ReactToStrikingOutGuy_fc,
    &M11_M11_Baseguest_PlayStrikingOutDialogue_fc,
    &M11_M11_Baseguest_WonderAboutArranger_fc,
};
static const STATECONTROLLER *const M11_M11_Baseguest_virtual_states[] = {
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
    &M11_M11_Baseguest_StartState,
};
enum {
    VState_StartState = 24
};
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayStrikingOutDialogue_fc = { M11_M11_Baseguest_PlayStrikingOutDialogue, sizeof(M11_M11_Baseguest_PlayStrikingOutDialogue_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_PlayStrikingOutDialogue_Frame, result), 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_root_enter_fc = { M11_M11_Baseguest_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_StartState_enter_fc = { M11_M11_Baseguest_StartState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_StartState_run_fc = { M11_M11_Baseguest_StartState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc = { M11_M11_Baseguest_PlayHitOnHitmanOneLiner, sizeof(M11_M11_Baseguest_PlayHitOnHitmanOneLiner_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_PlayHitOnHitmanOneLiner_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_ReactToStartClap_fc = { M11_M11_Baseguest_ReactToStartClap, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_WonderAboutArranger_fc = { M11_M11_Baseguest_WonderAboutArranger, sizeof(M11_M11_Baseguest_WonderAboutArranger_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_WonderAboutArranger_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHeavenChatter_fc = { M11_M11_Baseguest_PlayFemaleHeavenChatter, sizeof(M11_M11_Baseguest_PlayFemaleHeavenChatter_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_PlayFemaleHeavenChatter_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHellChatter_fc = { M11_M11_Baseguest_PlayFemaleHellChatter, sizeof(M11_M11_Baseguest_PlayFemaleHellChatter_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_PlayFemaleHellChatter_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Drinkingguest_PlayMaleHeavenChatter_fc = { M11_M11_Drinkingguest_PlayMaleHeavenChatter, sizeof(M11_M11_Drinkingguest_PlayMaleHeavenChatter_Frame), SC_LOCALS_SIZE(M11_M11_Drinkingguest_PlayMaleHeavenChatter_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayMaleHellChatter_fc = { M11_M11_Baseguest_PlayMaleHellChatter, sizeof(M11_M11_Baseguest_PlayMaleHellChatter_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_PlayMaleHellChatter_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_root_run_fc = { M11_M11_Baseguest_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_WatchPerformanceState_enter_fc = { M11_M11_Baseguest_WatchPerformanceState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_WatchPerformanceState_destroy_fc = { M11_M11_Baseguest_WatchPerformanceState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_WatchPerformanceState_run_fc = { M11_M11_Baseguest_WatchPerformanceState_run, sizeof(M11_M11_Baseguest_WatchPerformanceState_run_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_WatchPerformanceState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_WalkToViewingSpotState_enter_fc = { M11_M11_Baseguest_WalkToViewingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_WalkToViewingSpotState_run_fc = { M11_M11_Baseguest_WalkToViewingSpotState_run, sizeof(M11_M11_Baseguest_WalkToViewingSpotState_run_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_WalkToViewingSpotState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_ReactToStrikingOutGuy_fc = { M11_M11_Baseguest_ReactToStrikingOutGuy, sizeof(M11_M11_Baseguest_ReactToStrikingOutGuy_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_fc = { M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue, sizeof(M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame), SC_LOCALS_SIZE(M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame, unknown1F), 0 };
const STATECONTROLLER M11_M11_Baseguest_root = { &M11_M11_Baseguest_root_run_fc, &M11_M11_Baseguest_root_enter_fc, 0, 0, M11_M11_Baseguest_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M11_M11_Baseguest_StartState = { &M11_M11_Baseguest_StartState_run_fc, &M11_M11_Baseguest_StartState_enter_fc, 0, 0, M11_M11_Baseguest_functions, 2, 5, &M11_M11_Baseguest_root, 0 };
const STATECONTROLLER M11_M11_Baseguest_state2 = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Baseguest_functions, 2, 5, &M11_M11_Baseguest_root, 0 };
const STATECONTROLLER M11_M11_Baseguest_WatchPerformanceState = { &M11_M11_Baseguest_WatchPerformanceState_run_fc, &M11_M11_Baseguest_WatchPerformanceState_enter_fc, &M11_M11_Baseguest_WatchPerformanceState_destroy_fc, M11_M11_Baseguest_WatchPerformanceState_messages, M11_M11_Baseguest_functions, 3, 5, &M11_M11_Baseguest_state2, 0 };
const STATECONTROLLER M11_M11_Baseguest_WalkToViewingSpotState = { &M11_M11_Baseguest_WalkToViewingSpotState_run_fc, &M11_M11_Baseguest_WalkToViewingSpotState_enter_fc, 0, M11_M11_Baseguest_WalkToViewingSpotState_messages, M11_M11_Baseguest_functions, 3, 5, &M11_M11_Baseguest_state2, 0 };
static const SCRIPTIMPORT M11_M11_Baseguest_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Baseguest_statics[] = { { SGST_RAW, sizeof(M11_M11_Baseguest_savedStatic0), &M11_M11_Baseguest_savedStatic0 }, { SGST_RAW, sizeof(M11_M11_Baseguest_savedStatic1), &M11_M11_Baseguest_savedStatic1 }, { SGST_RAW, sizeof(M11_M11_Baseguest_savedStatic2), &M11_M11_Baseguest_savedStatic2 }, { SGST_RAW, sizeof(M11_M11_Baseguest_savedStatic3), &M11_M11_Baseguest_savedStatic3 }, { SGST_RAW, sizeof(M11_M11_Baseguest_savedStatic4), &M11_M11_Baseguest_savedStatic4 }, { SGST_RAW, sizeof(M11_M11_Baseguest_savedStatic5), &M11_M11_Baseguest_savedStatic5 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Baseguest = {
    "M11_M11_Baseguest",
    sizeof(M11_M11_Baseguest_Variables),
    sizeof(M11_M11_Baseguest_StateVariables),
    &M11_M11_Baseguest_root,
    &__ob_script_Alllevels_Civilian,
    M11_M11_Baseguest_virtual_states,
    M11_M11_Baseguest_ProcessMessage,
    M11_M11_Baseguest_Initialize,
    M11_M11_Baseguest_statics,
    M11_M11_Baseguest_Imports,
    M11_M11_Baseguest_StaticImports,
    M11_M11_Baseguest_UnpackResources,
    M11_M11_Baseguest_UnpackStaticResources,
    M11_M11_Baseguest_properties
};


typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
} M11_M11_Baseguest_PlayStrikingOutDialogue_Children;

f32 M11_M11_Baseguest_PlayStrikingOutDialogue(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } OnelinerArguments;
    enum { AmbientPlaybackMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Baseguest_PlayStrikingOutDialogue_Frame *frame = (M11_M11_Baseguest_PlayStrikingOutDialogue_Frame *)pFrame;
    volatile M11_M11_Baseguest_PlayStrikingOutDialogue_Frame *vframe = (volatile M11_M11_Baseguest_PlayStrikingOutDialogue_Frame *)pFrame;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Baseguest_PlayStrikingOutDialogue_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Baseguest_PlayStrikingOutDialogue_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            volatile AmbientArguments *ambient = (volatile AmbientArguments *)pFrame->m_pNextVariables;
            ambient->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            ambient->mode = AmbientPlaybackMode;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        switch (vframe->strikingOutGuy) {
        case 1:
            ((volatile OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M11/Dialogue/GuyStrikingOut1/M11_GSO1_02PG";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ((volatile OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M11/Dialogue/GuyStrikingOut2/M11_GSO2_02PG";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3:
            ((volatile OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M11/Dialogue/GuyStrikingOut3/M11_GSO3_02PGG";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            ((volatile OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M11/Dialogue/GuyStrikingOut4/M11_GSO4_02PGG";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        frame->result = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        frame->result2 = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 5:
        frame->result3 = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 6:
        frame->result4 = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Baseguest_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Baseguest_Variables *pScriptVariables;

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
        pScriptVariables->danceClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Clap");
        pScriptVariables->flag290_1 = 0;
        pScriptVariables->idleState = SC_VIRTUAL_STATE(pSS, VState_StartState);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Baseguest_Imports(ScriptState *pSS) {
    u8 importedValue;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->stateAfterSee, sizeof(pScriptVariables->stateAfterSee));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag290_0 = importedValue;
}

f32 M11_M11_Baseguest_StartState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_WalkToViewingSpotWhenLevelControlAllows_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Baseguest_StartState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M11_M11_Baseguest_on_evm11_guystrikingout(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm11_guystrikingout_Payload *payload = pData;
    M11_M11_Baseguest_ReactToStrikingOutGuy_Frame *callFrame;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Baseguest_ReactToStrikingOutGuy_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->gender == 1) && !(pScriptVariables->guestFlags & 2) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        callFrame->strikingOutGuy = payload->strikingOutGuy;
        callFrame->target = payload->target;
        __ob_rt_call_any(pSS, &callFrame->header, 7, &M11_M11_Baseguest_ReactToStrikingOutGuy_fc);
    }
    SF.Free(callFrame);
}

void M11_M11_Baseguest_on_evm11_showgotosee(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((((sptr)pScriptVariables->stateAfterSee) != 0) && (pScriptVariables->target3 != 0) && !(pScriptVariables->guestFlags & 2) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Baseguest_WalkToViewingSpotState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M11_M11_Baseguest_on_unpausescript(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_StartState);
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M11_M11_Baseguest_PlayHitOnHitmanOneLiner(ScriptState *pSS) {
    f32 *const nextLineTime = &M11_M11_Baseguest_savedStatic1;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Baseguest_PlayHitOnHitmanOneLiner_Frame *frame = (volatile M11_M11_Baseguest_PlayHitOnHitmanOneLiner_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && ScriptImports.Dialog__Isplaying() == 0) {
            if (*nextLineTime < ScriptImports.Engine__Gettime()) {
                *nextLineTime = ScriptImports.Engine__Gettime() + 5.0f;
                frame->lineRoll = ScriptImports.Engine__Random() * 4.0f;
                if (frame->lineRoll < 2.0f) {
                    if (frame->lineRoll < 1.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestFemaleHitOnHM/M11_GFHOHM_01GF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestFemaleHitOnHM/M11_GFHOHM_02GF");
                    }
                } else {
                    if (frame->lineRoll < 3.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestFemaleHitOnHM/M11_GFHOHM_03GF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestFemaleHitOnHM/M11_GFHOHM_04GF");
                    }
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Baseguest_ReactToStartClap(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Baseguest_WonderAboutArranger_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Baseguest_WonderAboutArranger_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguest_WonderAboutArranger_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Baseguest_WonderAboutArranger_Children;

f32 M11_M11_Baseguest_WonderAboutArranger(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reachedHitman : 1;
    } WonderFrame;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } TargetArguments;
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    typedef struct {
        LocalVarEntry header;
        sptr mode;
        anim clip;
    } PlayStandAnimationByTensionArgs;
    enum { AmbientPlaybackMode = 5,
        IdleMode = 0 };
    enum { DefaultStateSlot = 24 };
    typedef char check_wonder_layout[(sizeof(void *) != 4 ||
                                         (sizeof(WonderFrame) == 0x18 && sizeof(TargetArguments) == 0x18 &&
                                             sizeof(ApproachPointArguments) == 0x20 && sizeof(AmbientArguments) == 0x1c))
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Baseguest_WonderAboutArranger_Frame *vframe = (volatile M11_M11_Baseguest_WonderAboutArranger_Frame *)pFrame;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        allocated = SF.Alloc(sizeof(M11_M11_Baseguest_WonderAboutArranger_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Baseguest_WonderAboutArranger_Children);
        pFrame->m_lExitFunctionIndex = 12;
    case 1:
        ((volatile TargetArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/GuestWondersAboutArranger/M11_GWAA_01GMC");
    case 3:
    case 4:
    case 7:
    case 8:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
            ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 9:
        ((volatile PlayStandAnimationByTensionArgs *)pFrame->m_pNextVariables)->mode = IdleMode;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile WonderFrame *)pFrame)->reachedHitman = ((const ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
        if (!vframe->reachedHitman) {
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        }
        ((volatile AmbientArguments *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile AmbientArguments *)pFrame->m_pNextVariables)->mode = AmbientPlaybackMode;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 10:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
            SC_VIRTUAL_STATE(pSS, DefaultStateSlot);
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 11:
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ((volatile TargetArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 13:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Baseguest_PlayFemaleHeavenChatter(ScriptState *pSS) {
    f32 *const nextLineTime = &M11_M11_Baseguest_savedStatic3;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Baseguest_PlayFemaleHeavenChatter_Frame *frame = (volatile M11_M11_Baseguest_PlayFemaleHeavenChatter_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && *nextLineTime < ScriptImports.Engine__Gettime()) {
            *nextLineTime = ScriptImports.Engine__Gettime() + 3.0f;
            frame->lineRoll = ScriptImports.Engine__Random() * 8.0f;
            if (frame->lineRoll < 4.0f) {
                if (frame->lineRoll < 2.0f) {
                    if (frame->lineRoll < 1.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHeaven/M11_PGFCHV_01GF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHeaven/M11_PGFCHV_02GF");
                    }
                } else {
                    if (frame->lineRoll < 3.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHeaven/M11_PGFCHV_03GF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHeaven/M11_PGFCHV_04GF");
                    }
                }
            } else {
                if (frame->lineRoll < 6.0f) {
                    if (frame->lineRoll < 5.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHeaven/M11_PGFCHV_05GF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHeaven/M11_PGFCHV_06GF");
                    }
                } else {
                    if (frame->lineRoll < 7.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHeaven/M11_PGFCHV_07GF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHeaven/M11_PGFCHV_08GF");
                    }
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Baseguest_PlayFemaleHellChatter(ScriptState *pSS) {
    f32 *const nextLineTime = &M11_M11_Baseguest_savedStatic2;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Baseguest_PlayFemaleHellChatter_Frame *frame = (volatile M11_M11_Baseguest_PlayFemaleHellChatter_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && *nextLineTime < ScriptImports.Engine__Gettime()) {
            *nextLineTime = ScriptImports.Engine__Gettime() + 3.0f;
            frame->lineRoll = ScriptImports.Engine__Random() * 6.0f;
            if (frame->lineRoll < 3.0f) {
                if (frame->lineRoll < 2.0f) {
                    if (frame->lineRoll < 1.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHell/M11_PGFCH_01GF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHell/M11_PGFCH_02GF");
                    }
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHell/M11_PGFCH_03GF");
                }
            } else {
                if (frame->lineRoll < 5.0f) {
                    if (frame->lineRoll < 4.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHell/M11_PGFCH_04GF");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHell/M11_PGFCH_05GF");
                    }
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestFemaleChatterHell/M11_PGFCH_06GF");
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Baseguest_PlayMaleHellChatter(ScriptState *pSS) {
    f32 *const nextLineTime = &M11_M11_Baseguest_savedStatic4;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Baseguest_PlayMaleHellChatter_Frame *frame = (volatile M11_M11_Baseguest_PlayMaleHellChatter_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && *nextLineTime < ScriptImports.Engine__Gettime()) {
            *nextLineTime = ScriptImports.Engine__Gettime() + 3.0f;
            frame->lineRoll = ScriptImports.Engine__Random() * 7.0f;
            if (frame->lineRoll < 4.0f) {
                if (frame->lineRoll < 2.0f) {
                    if (frame->lineRoll < 1.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHell/M11_PGMCH_01GMC");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHell/M11_PGMCH_02GMC");
                    }
                } else {
                    if (frame->lineRoll < 3.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHell/M11_PGMCH_03GMC");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHell/M11_PGMCH_04GMC");
                    }
                }
            } else {
                if (frame->lineRoll < 6.0f) {
                    if (frame->lineRoll < 5.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHell/M11_PGMCH_05GMC");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHell/M11_PGMCH_06GMC");
                    }
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/PartyGuestMaleChatterHell/M11_PGMCH_07GMC");
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Baseguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_unpausescript:
        M11_M11_Baseguest_on_unpausescript(pSS, msg, pData);
        return;
    case MSG_evm11_guystrikingout:
        M11_M11_Baseguest_on_evm11_guystrikingout(pSS, msg, pData);
        return;
    case MSG_evm11_showgotosee:
        M11_M11_Baseguest_on_evm11_showgotosee(pSS, msg, pData);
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

f32 M11_M11_Baseguest_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Baseguest_root_enter_fc);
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

void M11_M11_Baseguest_StaticImports(ScriptState *pSS) {
}

void M11_M11_Baseguest_Initialize(void) {
    M11_M11_Baseguest_savedStatic0 = 0.0f;
    M11_M11_Baseguest_savedStatic1 = 0.0f;
    M11_M11_Baseguest_savedStatic2 = 0.0f;
    M11_M11_Baseguest_savedStatic3 = 0.0f;
    M11_M11_Baseguest_savedStatic4 = 0.0f;
    M11_M11_Baseguest_savedStatic5 = 0.0f;
}

f32 M11_M11_Baseguest_WatchPerformanceState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Baseguest_WatchPerformanceState_Variables *pStateVariables;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->target3;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pStateVariables->nextPulseTime = (f32)(ScriptImports.Engine__Gettime() + 180.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M11_M11_Baseguest_WatchPerformanceState_destroy_Children;

f32 M11_M11_Baseguest_WatchPerformanceState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Baseguest_WatchPerformanceState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Baseguest_WatchPerformanceState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    LocalVarEntry header;
} M11_M11_Baseguest_WatchPerformanceState_on_evm11_startclap_Children;

void M11_M11_Baseguest_WatchPerformanceState_on_evm11_startclap(ScriptState *pSS, ZMSG msg, void *pData) {
    struct BaseGuestVars {
        u8 pad_000[0x28C];
        s32 busyState;
        u8 pad_290[0xC];
        anim danceClip;
    };
    struct BaseGuestState {
        f32 nextPulseTime;
    };
    struct MusicPulseMessage {
        u8 active;
        u8 allowChatter;
    };
    struct PlayUpperAnimArgs {
        LocalVarEntry header;
        u8 mirrorFlag;
        u8 pad_15;
        anim clip;
    };
    typedef char check_bg_pulse_layout[(sizeof(void *) != 4 || (sizeof(struct BaseGuestVars) == 0x2A0 && sizeof(struct BaseGuestState) == 0x04 && sizeof(struct MusicPulseMessage) == 0x02 && sizeof(struct PlayUpperAnimArgs) == 0x18)) ? 1 : -1];

    M11_M11_Baseguest_Variables *vars = pSS->m_pScriptVariables;
    M11_M11_Baseguest_WatchPerformanceState_Variables *state = pSS->m_pStateVariables;
    struct MusicPulseMessage *pulse = (struct MusicPulseMessage *)pData;
    LocalVarEntry *child = SF.Alloc(sizeof(M11_M11_Baseguest_WatchPerformanceState_on_evm11_startclap_Children));
    if (child == NULL) {
        ZDebugBreak();
    }
    state->nextPulseTime = ScriptImports.Engine__Gettime() + 8.0f;
    if (pulse->active != 0 && pulse->allowChatter != 0 && M11_M11_Baseguest_savedStatic0 == 0.0f && vars->gender == 0 &&
        ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 400.0f) {
        M11_M11_Baseguest_savedStatic0 = 1.0f;
        __ob_rt_call_any(pSS, child, 4, &M11_M11_Baseguest_ReactToStartClap_fc);
    } else if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == 0 &&
        ScriptImports.Item__Getlhanditem(pSS->m_rThis) == 0) {
        volatile struct PlayUpperAnimArgs *args = (volatile struct PlayUpperAnimArgs *)child;
        args->clip = vars->danceClip;
        args->mirrorFlag &= 0xFE;
        __ob_rt_call(pSS, child, 5, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
    }
    SF.Free(child);
}

void M11_M11_Baseguest_WatchPerformanceState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_startclap:
        M11_M11_Baseguest_WatchPerformanceState_on_evm11_startclap(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Baseguest_WatchPerformanceState_run_Children;

f32 M11_M11_Baseguest_WatchPerformanceState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Baseguest_WatchPerformanceState_run_Frame *vframe;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    s32 target32;
    M11_M11_Baseguest_WatchPerformanceState_Variables *pStateVariables;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Baseguest_WatchPerformanceState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Baseguest_WatchPerformanceState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Baseguest_WatchPerformanceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Engine__Gettime() < pStateVariables->nextPulseTime) {
            target32 = pScriptVariables->target3;
            ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = target32;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile sptr *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        timeoutSeconds = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        vframe->timeoutSeconds = ScriptImports.Engine__Randomrange(2, 5);
        pFrame->m_lFunctionIndex = 6;
        timeoutSeconds = (f32)(s8)vframe->timeoutSeconds;
        return timeoutSeconds;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_StartState);
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Baseguest_WalkToViewingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = SC_VIRTUAL_STATE(pSS, VState_StartState);
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Baseguest_WalkToViewingSpotState_on_evm11_startclap(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_StartState);
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Baseguest_WalkToViewingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_startclap:
        M11_M11_Baseguest_WalkToViewingSpotState_on_evm11_startclap(pSS, msg, pData);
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
} M11_M11_Baseguest_WalkToViewingSpotState_run_Children;

f32 M11_M11_Baseguest_WalkToViewingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Baseguest_WalkToViewingSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Baseguest_WalkToViewingSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Baseguest_WalkToViewingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Baseguest_WalkToViewingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->stateAfterSee;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M11_M11_Baseguest_WatchPerformanceState;
        frame->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M11_M11_Baseguest_ReactToStrikingOutGuy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_M11_Baseguest_ReactToStrikingOutGuy_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Baseguest_ReactToStrikingOutGuy_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame *)pFrame->m_pNextVariables)->strikingOutGuy = vframe->strikingOutGuy;
        ((M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame *)pFrame->m_pNextVariables)->target = vframe->target;
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Baseguest_PlayStrikingOutDialogue_Frame M11_M11_Baseguest_PlayStrikingOutDialogue;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Children;

f32 M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *calleeController;
    LocalVarEntry *pFrame;
    volatile M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Baseguest_FaceTargetAndPlayStrikingOutDialogue_Children);
        pFrame->m_lExitFunctionIndex = 6;
    case 1:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = vframe->target;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = vframe->target;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        vframe->callResult = (vframe->callResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile M11_M11_Baseguest_PlayStrikingOutDialogue_Frame *)pFrame->m_pNextVariables)->strikingOutGuy = vframe->strikingOutGuy;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Baseguest_PlayStrikingOutDialogue_fc);
        return SC_CONTINUE;
    case 4:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
        break;
    case 5:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        calleeController = &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        {
            ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        }
        __ob_rt_call(pSS, pFrame, 7, calleeController);
        return SC_CONTINUE;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_StartState);
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Baseguest_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Baseguest_UnpackStaticResources(ScriptState *pSS) {
}
