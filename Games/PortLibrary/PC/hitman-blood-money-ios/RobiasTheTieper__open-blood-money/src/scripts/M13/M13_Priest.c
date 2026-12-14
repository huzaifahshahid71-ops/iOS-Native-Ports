#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M13_PRIEST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 priestFlags; \
        struct { \
            u8 creditsEnded : 1; \
            u8 podiumLowered : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 heldItem; \
    REF interestSource; \
    s32 podiumWaypointB; \
    REF podium; \
    s32 podiumWaypointA; \
    anim panicClip; \
    anim lowerPodiumClip;

typedef struct {
    M13_PRIEST_VARIABLES
} M13_Priest_Variables;
typedef char check_m13_priest_variables[(sizeof(void *) != 4 || sizeof(M13_Priest_Variables) == 0x2ac) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultPad;
    u8 unknown16;
    u8 unknown17;
} M13_Priest_root_enter_Frame;
typedef char check_m13_priest_root_enter_frame[(sizeof(void *) != 4 || sizeof(M13_Priest_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M13_Priest_PanicState_run_Frame;
typedef char check_m13_priest_panicstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Priest_PanicState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkResult;
    s32 secondWalkResult;
    s32 thirdWalkResult;
} M13_Priest_WalkToPodiumState_run_Frame;
typedef char check_m13_priest_walktopodiumstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Priest_WalkToPodiumState_run_Frame) == 0x20) ? 1 : -1];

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
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M13_Priest_PanicState_enter_fc;
const FUNCTIONCONTROLLER M13_Priest_PanicState_run_fc;
const STATECONTROLLER M13_Priest_PanicState;
const FUNCTIONCONTROLLER M13_Priest_root_enter_fc;
const FUNCTIONCONTROLLER M13_Priest_PodiumState_destroy_fc;
const FUNCTIONCONTROLLER M13_Priest_WalkToPodiumState_run_fc;
const STATECONTROLLER M13_Priest_WalkToPodiumState;
const FUNCTIONCONTROLLER M13_Priest_StandAtPodiumState_enter_fc;
const FUNCTIONCONTROLLER M13_Priest_LowerPodiumState_run_fc;
const STATECONTROLLER M13_Priest_LowerPodiumState;
const FUNCTIONCONTROLLER M13_Priest_StandAtPodiumState_run_fc;
const STATECONTROLLER M13_Priest_StandAtPodiumState;
const STATECONTROLLER M13_Priest_PodiumState;
const FUNCTIONCONTROLLER M13_Priest_root_run_fc;
const STATECONTROLLER M13_Priest_root;
f32 M13_Priest_PanicState_enter(ScriptState *pSS);
void M13_Priest_PanicState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Priest_PanicState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Priest_PanicState_run(ScriptState *pSS);
f32 M13_Priest_root_enter(ScriptState *pSS);
void M13_Priest_Imports(ScriptState *pSS);
void M13_Priest_on_creditsend(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Priest_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Priest_PodiumState_destroy(ScriptState *pSS);
f32 M13_Priest_WalkToPodiumState_run(ScriptState *pSS);
f32 M13_Priest_StandAtPodiumState_enter(ScriptState *pSS);
f32 M13_Priest_LowerPodiumState_run(ScriptState *pSS);
f32 M13_Priest_StandAtPodiumState_run(ScriptState *pSS);
void M13_Priest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Priest_root_run(ScriptState *pSS);
void M13_Priest_StaticImports(ScriptState *pSS);
void M13_Priest_Initialize(void);
void M13_Priest_UnpackResources(ScriptState *pSS);
void M13_Priest_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M13_Priest_functions[] = {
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
static const STATECONTROLLER *const M13_Priest_virtual_states[] = {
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
    &M13_Priest_PanicState,
};
const FUNCTIONCONTROLLER M13_Priest_PanicState_enter_fc = { M13_Priest_PanicState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Priest_PanicState_run_fc = { M13_Priest_PanicState_run, sizeof(M13_Priest_PanicState_run_Frame), SC_LOCALS_SIZE(M13_Priest_PanicState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M13_Priest_root_enter_fc = { M13_Priest_root_enter, sizeof(M13_Priest_root_enter_Frame), SC_LOCALS_SIZE(M13_Priest_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M13_Priest_PodiumState_destroy_fc = { M13_Priest_PodiumState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Priest_WalkToPodiumState_run_fc = { M13_Priest_WalkToPodiumState_run, sizeof(M13_Priest_WalkToPodiumState_run_Frame), SC_LOCALS_SIZE(M13_Priest_WalkToPodiumState_run_Frame, firstWalkResult), 0 };
const FUNCTIONCONTROLLER M13_Priest_StandAtPodiumState_enter_fc = { M13_Priest_StandAtPodiumState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Priest_LowerPodiumState_run_fc = { M13_Priest_LowerPodiumState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Priest_StandAtPodiumState_run_fc = { M13_Priest_StandAtPodiumState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Priest_root_run_fc = { M13_Priest_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M13_Priest_root = { &M13_Priest_root_run_fc, &M13_Priest_root_enter_fc, 0, 0, M13_Priest_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M13_Priest_PanicState = { &M13_Priest_PanicState_run_fc, &M13_Priest_PanicState_enter_fc, 0, M13_Priest_PanicState_messages, M13_Priest_functions, 2, 5, &M13_Priest_root, 0 };
const STATECONTROLLER M13_Priest_WalkToPodiumState = { &M13_Priest_WalkToPodiumState_run_fc, 0, 0, 0, M13_Priest_functions, 3, 5, &M13_Priest_PodiumState, 0 };
const STATECONTROLLER M13_Priest_LowerPodiumState = { &M13_Priest_LowerPodiumState_run_fc, 0, 0, 0, M13_Priest_functions, 4, 5, &M13_Priest_StandAtPodiumState, 0 };
const STATECONTROLLER M13_Priest_StandAtPodiumState = { &M13_Priest_StandAtPodiumState_run_fc, &M13_Priest_StandAtPodiumState_enter_fc, 0, 0, M13_Priest_functions, 3, 5, &M13_Priest_PodiumState, 0 };
const STATECONTROLLER M13_Priest_PodiumState = { &SuspendState_run_fc, 0, &M13_Priest_PodiumState_destroy_fc, 0, M13_Priest_functions, 2, 5, &M13_Priest_root, 0 };
static const SCRIPTIMPORT M13_Priest_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M13_Priest_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M13_Priest = {
    "M13_Priest",
    sizeof(M13_Priest_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M13_Priest_root,
    &__ob_script_Alllevels_Civilian,
    M13_Priest_virtual_states,
    M13_Priest_ProcessMessage,
    M13_Priest_Initialize,
    M13_Priest_statics,
    M13_Priest_Imports,
    M13_Priest_StaticImports,
    M13_Priest_UnpackResources,
    M13_Priest_UnpackStaticResources,
    M13_Priest_properties
};

f32 M13_Priest_PanicState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Priest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Dangerous;
    }
    return __ob_rt_return(pSS);
}

void M13_Priest_PanicState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if (payload->type != ePerceptionType_InterestPoint_Food) {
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
}

void M13_Priest_PanicState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M13_Priest_PanicState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_SetRandomDistressedMood_Frame Alllevels_Human_SetRandomDistressedMood;
} M13_Priest_PanicState_run_Children;

f32 M13_Priest_PanicState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord waypointResult;
    } PanicFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WaypointArguments;
    enum { PlayOnce = 1 };
    const f32 interestDistance = 10.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M13_Priest_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Priest_PanicState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Priest_PanicState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (interestDistance < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, variables->interestSource)) {
            {
                volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = variables->interestSource;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            ((volatile PanicFrame *)pFrame)->waypointResult = ((const WaypointArguments *)pFrame->m_pNextVariables)->result;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SetRandomDistressedMood_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PANIC, eAudioEvent_NONE);
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->panicClip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M13_Priest_root_enter_Children;

f32 M13_Priest_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M13_Priest_root_enter_Frame *frame;
    LocalVarEntry *child;
    s16 anim;
    M13_Priest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Priest_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Priest_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Priest_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Bless");
        pScriptVariables->interestSource = 0;
        pScriptVariables->lowerPodiumClip = anim;
        pScriptVariables->podiumLowered = 0;
        pScriptVariables->panicClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Bang_Door");
        pScriptVariables->creditsEnded = 0;
        pScriptVariables->podium = ScriptImports.Silevelcontrol__Getlevelcontrol();
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->heldItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResult = (frame->attachResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &M13_Priest_WalkToPodiumState;
        ScriptImports.Zhm3Actor__Setneed(pSS->m_rThis, eNeed_FOOD, 100.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Priest_Imports(ScriptState *pSS) {
    M13_Priest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->heldItem, sizeof(pScriptVariables->heldItem));
    SF.Input(&pScriptVariables->podiumWaypointA, sizeof(pScriptVariables->podiumWaypointA));
    SF.Input(&pScriptVariables->podiumWaypointB, sizeof(pScriptVariables->podiumWaypointB));
}

void M13_Priest_on_creditsend(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M13_Priest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->creditsEnded = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Priest_LowerPodiumState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Priest_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    M13_Priest_Variables *variables = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_InterestPoint_Food) {
        ((ScriptStateTransitionFrame *)frame)->target = &M13_Priest_PanicState;
        variables->interestSource = perception->source;
        __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

f32 M13_Priest_PodiumState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Item__Sliplefthanditemnoevent(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M13_Priest_WalkToPodiumState_run_Children;

f32 M13_Priest_WalkToPodiumState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M13_Priest_WalkToPodiumState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    s32 waypointTarget;
    M13_Priest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M13_Priest_WalkToPodiumState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Priest_WalkToPodiumState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Priest_WalkToPodiumState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = pScriptVariables->podiumWaypointA;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        vframe->firstWalkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next2;
            vargs->clip = pScriptVariables->lowerPodiumClip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        waypointTarget = pScriptVariables->podiumWaypointB;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        next = pFrame->m_pNextVariables;
        vframe->secondWalkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = pScriptVariables->lowerPodiumClip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        waypointTarget = pScriptVariables->podiumWaypointA;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 6:
        next3 = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next3)->target = &M13_Priest_StandAtPodiumState;
        vframe->thirdWalkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next3)->result;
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

f32 M13_Priest_StandAtPodiumState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Priest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Priest_StandAtPodiumState;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Priest_LowerPodiumState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M13_Priest_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeFlags[SC_MEMBER_OFFSET(M13_Priest_Variables, priestFlags) - SC_MEMBER_END(M13_Priest_Variables, idleState)];
        int : 1;
        int podiumLowered : 1;
        int : 30;
        u8 beforeInterestSource[SC_MEMBER_OFFSET(M13_Priest_Variables, interestSource) - SC_MEMBER_OFFSET(M13_Priest_Variables, heldItem)];
        REF interestSource;
        u8 beforePodium[SC_MEMBER_OFFSET(M13_Priest_Variables, podium) - SC_MEMBER_END(M13_Priest_Variables, interestSource)];
        REF podium;
        u8 beforePanicClip[SC_MEMBER_OFFSET(M13_Priest_Variables, panicClip) - SC_MEMBER_END(M13_Priest_Variables, podium)];
        anim panicClip;
        anim lowerPodiumClip;
    } PriestVariables;
    typedef char check_priest_layout[(sizeof(void *) != 4 ||
                                         sizeof(PriestVariables) == 0x2AC)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef char check_playback_layout[(sizeof(void *) != 4 ||
                                           sizeof(PlaybackArguments) == 0x1C)
            ? 1
            : -1];
    enum { PlayOnce = 1,
        ContinueSlot = 3 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    PriestVariables *variables;
    u16 frameSize = sizeof(PlaybackArguments);
    u16 continueSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        continueSize = SC_VIRTUAL_FUNCTION(pSS, ContinueSlot)->m_lInputSize;
        if (frameSize < continueSize) {
            frameSize = continueSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->lowerPodiumClip;
        args->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (!variables->podiumLowered) {
            variables->podiumLowered = 1;
            SF.SendCommand(variables->podium, MSG_lowerpodium, NULL, pSS->m_rThis);
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        pFrame->m_lFunctionIndex = 3;
        return 1.0f;
    case 3:
        variables->returnState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, ContinueSlot));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M13_Priest_StandAtPodiumState_run_Children;

f32 M13_Priest_StandAtPodiumState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M13_Priest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Priest_StandAtPodiumState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Priest_StandAtPodiumState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 3.0f;
    case 3:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
        if (!(pScriptVariables->priestFlags & 1) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 6;
            return SC_YIELD;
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

void M13_Priest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M13_Priest_on_perception(pSS, msg, pData);
        return;
    case MSG_creditsend:
        M13_Priest_on_creditsend(pSS, msg, pData);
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

f32 M13_Priest_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M13_Priest_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M13_Priest_root_enter_fc);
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

void M13_Priest_StaticImports(ScriptState *pSS) {
}

void M13_Priest_Initialize(void) {
}

void M13_Priest_UnpackResources(ScriptState *pSS) {
}

void M13_Priest_UnpackStaticResources(ScriptState *pSS) {
}
