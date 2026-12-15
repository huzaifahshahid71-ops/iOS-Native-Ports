#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M11_M11_WAITER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 waiterFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 : 7; \
            s8 patrolWaypoint; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 checkDeadline; \
    REF tray; \
    REF trayMarker; \
    REF firstTray; \
    REF secondTray; \
    anim trayDown; \
    s16 pickupMetaKeyframe; \
    REF patrolList; \
    REF firstMarker; \
    REF secondMarker;

typedef struct {
    M11_M11_WAITER_VARIABLES
} M11_M11_Waiter_Variables;
typedef char check_m11_m11_waiter_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Waiter_Variables) == 0x2b8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pickupFlags;
    u8 unknown15[3];
    REF heldItem;
} M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame;
typedef char check_m11_m11_waiter_pickuptraywhenemptyhanded_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF tray;
    REF marker;
    u8 placementFlags;
    u8 unknown21;
    s16 placementKeyframe;
    REF movedTray;
} M11_M11_Waiter_PlaceTrayOnMarker_Frame;
typedef char check_m11_m11_waiter_placetrayonmarker_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Waiter_PlaceTrayOnMarker_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    REF tray;
    REF marker;
    union {
        u8 checkFlags;
        struct {
            u8 flag20_0 : 1;
            u8 : 7;
        };
    };
    u8 flags20Pad[3];
} M11_M11_Waiter_PlayTrayPickupAnimation_Frame;
typedef char check_m11_m11_waiter_playtraypickupanimation_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Waiter_PlayTrayPickupAnimation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M11_M11_Waiter_PatrolWithTrayState_run_Frame;
typedef char check_m11_m11_waiter_patrolwithtraystate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Waiter_PatrolWithTrayState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M11_M11_Waiter_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_PickUpTrayWhenEmptyHanded_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_IdleState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_PatrolWithTrayState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_PatrolWithTrayState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_PatrolWithTrayState_run_fc;
const STATECONTROLLER M11_M11_Waiter_PatrolWithTrayState;
const STATECONTROLLER M11_M11_Waiter_IdleState;
const FUNCTIONCONTROLLER M11_M11_Waiter_PlayPoliteWaiterLine_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_PlayTrayPickupAnimation_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_PlaceTrayOnMarker_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_root_run_fc;
const FUNCTIONCONTROLLER M11_M11_Waiter_ClearLookTargetAfterDeadline_fc;
const STATECONTROLLER M11_M11_Waiter_root;
const FUNCTIONCONTROLLER M11_M11_Waiter_SwitchStation_fc;
f32 M11_M11_Waiter_root_enter(ScriptState *pSS);
f32 M11_M11_Waiter_PickUpTrayWhenEmptyHanded(ScriptState *pSS);
void M11_M11_Waiter_Imports(ScriptState *pSS);
f32 M11_M11_Waiter_IdleState_enter(ScriptState *pSS);
f32 M11_M11_Waiter_PatrolWithTrayState_enter(ScriptState *pSS);
f32 M11_M11_Waiter_PatrolWithTrayState_destroy(ScriptState *pSS);
void M11_M11_Waiter_PatrolWithTrayState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Waiter_PatrolWithTrayState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Waiter_PatrolWithTrayState_run(ScriptState *pSS);
f32 M11_M11_Waiter_PlayPoliteWaiterLine(ScriptState *pSS);
f32 M11_M11_Waiter_PlayTrayPickupAnimation(ScriptState *pSS);
f32 M11_M11_Waiter_PlaceTrayOnMarker(ScriptState *pSS);
f32 M11_M11_Waiter_root_run(ScriptState *pSS);
f32 M11_M11_Waiter_ClearLookTargetAfterDeadline(ScriptState *pSS);
void M11_M11_Waiter_StaticImports(ScriptState *pSS);
void M11_M11_Waiter_Initialize(void);
f32 M11_M11_Waiter_SwitchStation(ScriptState *pSS);
void M11_M11_Waiter_UnpackResources(ScriptState *pSS);
void M11_M11_Waiter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Waiter_functions[] = {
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
    &M11_M11_Waiter_PlayTrayPickupAnimation_fc,
    &M11_M11_Waiter_SwitchStation_fc,
    &M11_M11_Waiter_ClearLookTargetAfterDeadline_fc,
};
static const STATECONTROLLER *const M11_M11_Waiter_virtual_states[] = {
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
const FUNCTIONCONTROLLER M11_M11_Waiter_root_enter_fc = { M11_M11_Waiter_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_PickUpTrayWhenEmptyHanded_fc = { M11_M11_Waiter_PickUpTrayWhenEmptyHanded, sizeof(M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame), SC_LOCALS_SIZE(M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame, pickupFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_IdleState_enter_fc = { M11_M11_Waiter_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_PatrolWithTrayState_enter_fc = { M11_M11_Waiter_PatrolWithTrayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_PatrolWithTrayState_destroy_fc = { M11_M11_Waiter_PatrolWithTrayState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_PatrolWithTrayState_run_fc = { M11_M11_Waiter_PatrolWithTrayState_run, sizeof(M11_M11_Waiter_PatrolWithTrayState_run_Frame), SC_LOCALS_SIZE(M11_M11_Waiter_PatrolWithTrayState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_PlayPoliteWaiterLine_fc = { M11_M11_Waiter_PlayPoliteWaiterLine, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_PlayTrayPickupAnimation_fc = { M11_M11_Waiter_PlayTrayPickupAnimation, sizeof(M11_M11_Waiter_PlayTrayPickupAnimation_Frame), SC_LOCALS_SIZE(M11_M11_Waiter_PlayTrayPickupAnimation_Frame, checkFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_PlaceTrayOnMarker_fc = { M11_M11_Waiter_PlaceTrayOnMarker, sizeof(M11_M11_Waiter_PlaceTrayOnMarker_Frame), SC_LOCALS_SIZE(M11_M11_Waiter_PlaceTrayOnMarker_Frame, placementFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_root_run_fc = { M11_M11_Waiter_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_ClearLookTargetAfterDeadline_fc = { M11_M11_Waiter_ClearLookTargetAfterDeadline, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Waiter_SwitchStation_fc = { M11_M11_Waiter_SwitchStation, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Waiter_root = { &M11_M11_Waiter_root_run_fc, &M11_M11_Waiter_root_enter_fc, 0, 0, M11_M11_Waiter_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M11_M11_Waiter_PatrolWithTrayState = { &M11_M11_Waiter_PatrolWithTrayState_run_fc, &M11_M11_Waiter_PatrolWithTrayState_enter_fc, &M11_M11_Waiter_PatrolWithTrayState_destroy_fc, M11_M11_Waiter_PatrolWithTrayState_messages, M11_M11_Waiter_functions, 3, 5, &M11_M11_Waiter_IdleState, 0 };
const STATECONTROLLER M11_M11_Waiter_IdleState = { &SuspendState_run_fc, &M11_M11_Waiter_IdleState_enter_fc, 0, 0, M11_M11_Waiter_functions, 2, 5, &M11_M11_Waiter_root, 0 };
static const SCRIPTIMPORT M11_M11_Waiter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Waiter_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s8 waypointCount;
    u8 unknown1[59];
} M11_M11_Waiter_PatrolWithTrayState_Variables;
typedef char check_m11_m11_waiter_patrolwithtraystate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Waiter_PatrolWithTrayState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Waiter_PatrolWithTrayState_Variables patrolWithTrayState;
    Alllevels_Civilian_StateVariables inherited;
} M11_M11_Waiter_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Waiter = {
    "M11_M11_Waiter",
    sizeof(M11_M11_Waiter_Variables),
    sizeof(M11_M11_Waiter_StateVariables),
    &M11_M11_Waiter_root,
    &__ob_script_Alllevels_Civilian,
    M11_M11_Waiter_virtual_states,
    0,
    M11_M11_Waiter_Initialize,
    M11_M11_Waiter_statics,
    M11_M11_Waiter_Imports,
    M11_M11_Waiter_StaticImports,
    M11_M11_Waiter_UnpackResources,
    M11_M11_Waiter_UnpackStaticResources,
    M11_M11_Waiter_properties
};


f32 M11_M11_Waiter_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M11_M11_Waiter_Variables *pScriptVariables;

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
        pScriptVariables->trayDown = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Tray_Down");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Tray_Up");
        pScriptVariables->checkDeadline = 0.0f;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->flag290_0 = 1;
        pScriptVariables->pickupMetaKeyframe = anim;
        pScriptVariables->idleState = &M11_M11_Waiter_PatrolWithTrayState;
        pScriptVariables->patrolWaypoint = 0;
        ScriptImports.Zgeom__Copyobjectpos(pScriptVariables->firstMarker, pScriptVariables->firstTray);
        ScriptImports.Zgeom__Copyobjectpos(pScriptVariables->secondMarker, pScriptVariables->secondTray);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Waiter_PlaceTrayOnMarker_Frame M11_M11_Waiter_PlaceTrayOnMarker;
    M11_M11_Waiter_PlayTrayPickupAnimation_Frame M11_M11_Waiter_PlayTrayPickupAnimation;
    LocalVarEntry header;
} M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Children;

f32 M11_M11_Waiter_PickUpTrayWhenEmptyHanded(ScriptState *pSS) {
    enum { PickedUp = 1,
        RetryPickedUp = 2,
        PickupSucceeded = 4,
        ChildPickedUp = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Waiter_Variables *waiter = pSS->m_pScriptVariables;
    M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame *pickup = (M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame *)pFrame;
    volatile M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame *livePickup = (volatile M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame *)pFrame;
    LocalVarEntry *allocated;
    REF heldItem, marker;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pickup->heldItem = ScriptImports.Item__Getlhanditem(pSS->m_rThis);
        heldItem = livePickup->heldItem;
        if (heldItem == waiter->firstTray) {
            ((M11_M11_Waiter_PlaceTrayOnMarker_Frame *)pFrame->m_pNextVariables)->tray = heldItem;
            marker = waiter->firstMarker;
            {
                volatile M11_M11_Waiter_PlaceTrayOnMarker_Frame *args = (volatile M11_M11_Waiter_PlaceTrayOnMarker_Frame *)pFrame->m_pNextVariables;
                args->marker = marker;
                args->copyDirection = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &M11_M11_Waiter_PlaceTrayOnMarker_fc);
            return SC_CONTINUE;
        }
        heldItem = livePickup->heldItem;
        if (heldItem == waiter->secondTray) {
            ((M11_M11_Waiter_PlaceTrayOnMarker_Frame *)pFrame->m_pNextVariables)->tray = heldItem;
            marker = waiter->secondMarker;
            {
                volatile M11_M11_Waiter_PlaceTrayOnMarker_Frame *args = (volatile M11_M11_Waiter_PlaceTrayOnMarker_Frame *)pFrame->m_pNextVariables;
                args->marker = marker;
                args->copyDirection = 1;
            }
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Waiter_PlaceTrayOnMarker_fc);
            return SC_CONTINUE;
        }
    case 2:
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Waiter_SwitchStation_fc);
        return SC_CONTINUE;
    case 4: {
        volatile M11_M11_Waiter_PlayTrayPickupAnimation_Frame *args = (volatile M11_M11_Waiter_PlayTrayPickupAnimation_Frame *)pFrame->m_pNextVariables;
        args->tray = waiter->tray;
        args->marker = waiter->trayMarker;
    }
        __ob_rt_call(pSS, pFrame, 5, &M11_M11_Waiter_PlayTrayPickupAnimation_fc);
        return SC_CONTINUE;
    case 5:
        pickup->pickupFlags = (pickup->pickupFlags & ~PickedUp) | (((volatile M11_M11_Waiter_PlayTrayPickupAnimation_Frame *)pFrame->m_pNextVariables)->result & ChildPickedUp);
        {
            u8 firstOutcome = ((livePickup->pickupFlags & PickedUp) * PickupSucceeded);
            pickup->pickupFlags = (livePickup->pickupFlags & ~PickupSucceeded) | firstOutcome;
        }
        if (!(livePickup->pickupFlags & PickupSucceeded)) {
            __ob_rt_call(pSS, pFrame, 6, &M11_M11_Waiter_SwitchStation_fc);
            return SC_CONTINUE;
        }
        break;
    case 6: {
        volatile M11_M11_Waiter_PlayTrayPickupAnimation_Frame *args = (volatile M11_M11_Waiter_PlayTrayPickupAnimation_Frame *)pFrame->m_pNextVariables;
        args->tray = waiter->tray;
        args->marker = waiter->trayMarker;
    }
        __ob_rt_call(pSS, pFrame, 7, &M11_M11_Waiter_PlayTrayPickupAnimation_fc);
        return SC_CONTINUE;
    case 7:
        pickup->pickupFlags = (pickup->pickupFlags & ~RetryPickedUp) | ((((volatile M11_M11_Waiter_PlayTrayPickupAnimation_Frame *)pFrame->m_pNextVariables)->result & ChildPickedUp) * RetryPickedUp);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Waiter_Imports(ScriptState *pSS) {
    M11_M11_Waiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->patrolList, sizeof(pScriptVariables->patrolList));
    SF.Input(&pScriptVariables->firstTray, sizeof(pScriptVariables->firstTray));
    SF.Input(&pScriptVariables->firstMarker, sizeof(pScriptVariables->firstMarker));
    SF.Input(&pScriptVariables->secondTray, sizeof(pScriptVariables->secondTray));
    SF.Input(&pScriptVariables->secondMarker, sizeof(pScriptVariables->secondMarker));
}

f32 M11_M11_Waiter_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Waiter_PatrolWithTrayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Waiter_PatrolWithTrayState_Variables *pStateVariables;
    M11_M11_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M11_M11_Waiter_PatrolWithTrayState;
        pStateVariables->waypointCount = ScriptImports.Zlist__Getcount(pScriptVariables->patrolList);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Waiter_PatrolWithTrayState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
} M11_M11_Waiter_PatrolWithTrayState_on_checkinsideenter_Children;

void M11_M11_Waiter_PatrolWithTrayState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *callFrame;
    M11_M11_Waiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M11_M11_Waiter_PatrolWithTrayState_on_checkinsideenter_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)callFrame)->target = payload->object;
    __ob_rt_call(pSS, &callFrame->header, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
    pScriptVariables->checkDeadline = (f32)(ScriptImports.Engine__Gettime() + 4.0f);
    __ob_rt_call(pSS, &callFrame->header, 4, &M11_M11_Waiter_PlayPoliteWaiterLine_fc);
    SF.Free(callFrame);
}

void M11_M11_Waiter_PatrolWithTrayState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M11_M11_Waiter_PatrolWithTrayState_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    M11_M11_Waiter_PickUpTrayWhenEmptyHanded_Frame M11_M11_Waiter_PickUpTrayWhenEmptyHanded;
} M11_M11_Waiter_PatrolWithTrayState_run_Children;

f32 M11_M11_Waiter_PatrolWithTrayState_run(ScriptState *pSS) {
    typedef struct {
        u8 inheritedVariables[SC_MEMBER_OFFSET(M11_M11_Waiter_Variables, waiterFlags) + 1];
        s8 waypoint;
        u8 alignment[SC_MEMBER_OFFSET(M11_M11_Waiter_Variables, checkDeadline) - (SC_MEMBER_OFFSET(M11_M11_Waiter_Variables, waiterFlags) + 2)];
        f32 speechCooldown;
        REF tray, trayMarker;
        REF firstTray, secondTray;
        anim trayDown, trayUp;
        REF patrolList;
        REF firstMarker, secondMarker;
    } WaiterVariables;
    typedef char check_waiter_layout[(sizeof(void *) != 4 || (sizeof(WaiterVariables) == 0x2b8)) ? 1 : -1];
    enum { AmbientPlaybackMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Waiter_PatrolWithTrayState_run_Frame *frame = (M11_M11_Waiter_PatrolWithTrayState_run_Frame *)pFrame;
    WaiterVariables *waiter = pSS->m_pScriptVariables;
    const M11_M11_Waiter_PatrolWithTrayState_Variables *route = pSS->m_pStateVariables;
    LocalVarEntry *allocated;
    LocalVarEntry *childFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Waiter_PatrolWithTrayState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Waiter_PatrolWithTrayState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target =
            ScriptImports.Zlist__Getref(waiter->patrolList, waiter->waypoint);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->followUp = &M11_M11_Waiter_ClearLookTargetAfterDeadline_fc;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        childFrame = pFrame->m_pNextVariables;
        frame->approachResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)childFrame)->result;
        if (waiter->waypoint == 0) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Waiter_PickUpTrayWhenEmptyHanded_fc);
            return SC_CONTINUE;
        }
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)childFrame;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = AmbientPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
    case 5:
        ++waiter->waypoint;
        if (waiter->waypoint >= route->waypointCount) {
            waiter->waypoint = 0;
        }
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 3.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Waiter_PlayPoliteWaiterLine(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && ScriptImports.Dialog__Isplaying() == 0) {
            if (!(ScriptImports.Engine__Random() > 0.7f)) {
                break;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Oneliners/HeavenWaiterBeingPolite/M11_HWBP_02Wait");
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M11_M11_Waiter_PlayTrayPickupAnimation_Children;

f32 M11_M11_Waiter_PlayTrayPickupAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Waiter_PlayTrayPickupAnimation_Frame *frame;
    volatile M11_M11_Waiter_PlayTrayPickupAnimation_Frame *vframe;
    LocalVarEntry *child;
    M11_M11_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Waiter_PlayTrayPickupAnimation_Frame *)pFrame;
    vframe = (volatile M11_M11_Waiter_PlayTrayPickupAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Waiter_PlayTrayPickupAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Waiter_PlayTrayPickupAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = vframe->tray;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->checkFlags = (frame->checkFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, (vframe->tray)) < 150.0f && ScriptImports.Item__Getowner((vframe->tray)) == 0) {
            ((u16 *)&frame->checkFlags)[1] = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickupMetaKeyframe, eMeta_PICKUP);
            ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->pickupMetaKeyframe;
            ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
            ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->from = 0.0f;
            ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->to = (f32)(s16)((volatile u16 *)&frame->checkFlags)[1];
            ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        frame->result = 0;
        break;
    case 3:
        ((volatile Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->actor = pSS->m_rThis;
        ((volatile Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->item = vframe->tray;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        frame->checkFlags = (*(volatile u8 *)&frame->checkFlags & 0xFD) | ((*(u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) * 2);
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->pickupMetaKeyframe;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->from = (f32)(s16)((volatile u16 *)&frame->checkFlags)[1];
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->to = -1.0f;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        frame->result = ANIMCON_StopMatching;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M11_M11_Waiter_PlaceTrayOnMarker_Children;

f32 M11_M11_Waiter_PlaceTrayOnMarker(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 options;
        REF tray, marker;
        u8 placementFlags;
        s16 placementKeyframe;
        REF movedTray;
    } TrayPlacementFrame;
    typedef struct {
        LocalVarEntry header;
        u8 result;
    } ChildResult;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 approachFlags;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    enum {
        UpperBodySegment = 1,
        CopyDirection = 1,
        WaitForArrival = 1,
        ChildSucceeded = 1,
        ReachedMarker = 1,
        PlacedTray = 2
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Waiter_PlaceTrayOnMarker_Frame *placement = (M11_M11_Waiter_PlaceTrayOnMarker_Frame *)pFrame;
    volatile TrayPlacementFrame *livePlacement = (volatile TrayPlacementFrame *)pFrame;
    u32 resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    const M11_M11_Waiter_Variables *waiter = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    volatile ApproachPointArguments *approach;
    volatile Alllevels_Human_DetachItemFromLeftHand_Frame *transfer;
    volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *segment;
    REF owner;

    switch (resumeIndex) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Waiter_PlaceTrayOnMarker_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Waiter_PlaceTrayOnMarker_Children);
        pFrame->m_lExitFunctionIndex = 6;
    case 1:
        approach = (volatile ApproachPointArguments *)pFrame->m_pNextVariables;
        approach->target = livePlacement->marker;
        approach->approachFlags &= ~WaitForArrival;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        livePlacement->placementFlags = (placement->placementFlags & ~ReachedMarker) | (((const volatile ChildResult *)pFrame->m_pNextVariables)->result & ChildSucceeded);
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        owner = ScriptImports.Item__Getowner(livePlacement->tray);
        if (owner == pSS->m_rThis) {
            livePlacement->placementKeyframe =
                ScriptImports.Zlink__Getmetakeyframenr(owner, waiter->trayDown, eMeta_PUT_DOWN);
            segment = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            segment->clip = waiter->trayDown;
            segment->playbackMode = UpperBodySegment;
            segment->from = 0.0f;
            {
                volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
                args->to = livePlacement->placementKeyframe;
                args->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 5:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        break;
    case 3:
        transfer = (volatile Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = livePlacement->tray;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        livePlacement->placementFlags = (placement->placementFlags & ~PlacedTray) | ((((const volatile ChildResult *)pFrame->m_pNextVariables)->result & ChildSucceeded) * PlacedTray);
        livePlacement->movedTray = livePlacement->tray;
        if (livePlacement->options & CopyDirection & 0xff) {
            ScriptImports.Zgeom__Copyobjectposdir(livePlacement->movedTray, livePlacement->marker);
        } else {
            ScriptImports.Zgeom__Copyobjectpos(livePlacement->movedTray, livePlacement->marker);
        }
        segment = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
        segment->clip = waiter->trayDown;
        segment->playbackMode = UpperBodySegment;
        segment->from = livePlacement->placementKeyframe;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->to = -1.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Waiter_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Waiter_root_enter_fc);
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

f32 M11_M11_Waiter_ClearLookTargetAfterDeadline(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (!(pScriptVariables->checkDeadline == 0.0f) && pScriptVariables->checkDeadline < ScriptImports.Engine__Gettime()) {
            pScriptVariables->checkDeadline = 0.0f;
            ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Waiter_StaticImports(ScriptState *pSS) {
}

void M11_M11_Waiter_Initialize(void) {
}

f32 M11_M11_Waiter_SwitchStation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        enum { UseFirstStation = 1 };
        M11_M11_Waiter_Variables *waiter = pScriptVariables;
        REF station, marker;
        u32 flags = (waiter->waiterFlags & ~UseFirstStation) |
            ((*(const u8 *)&waiter->waiterFlags ^ UseFirstStation) & UseFirstStation);
        waiter->waiterFlags = flags;
        if (flags & UseFirstStation) {
            station = waiter->firstTray;
            marker = waiter->firstMarker;
        } else {
            station = waiter->secondTray;
            marker = waiter->secondMarker;
        }
        waiter->tray = station;
        waiter->trayMarker = marker;
    }
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Waiter_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Waiter_UnpackStaticResources(ScriptState *pSS) {
}
