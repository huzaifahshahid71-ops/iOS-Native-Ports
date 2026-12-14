#include "openblood/decompiled.h"
#include "M10_M10_Civilian.h"
#include "Alllevels/Civilian.h"

#define M10_M10_FLOOR7_WAITER_VARIABLES \
    M10_M10_CIVILIAN_VARIABLES \
    union { \
        u32 flags294; \
        struct { \
            u8 flag294_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 nextRoute; \
    u8 unknown29C[4]; \
    s32 selectedRoute; \
    s32 routeOrder[3]; \
    REF initialWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followUpState; \
    REF unknown2B8; \
    REF unknown2BC; \
    REF unknown2C0; \
    REF waypoints[3]; \
    v3 vector2; \
    v3 vector; \
    v3 routeDirections[3]; \
    v3 routePositions[3];

typedef struct {
    M10_M10_FLOOR7_WAITER_VARIABLES
} M10_M10_Floor7_Waiter_Variables;
typedef char check_m10_m10_floor7_waiter_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_Variables) == 0x330) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 targetPosition;
    union {
        u32 checkFlags;
        struct {
            u8 moveOk : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 waitSec;
    s32 waitCopy;
    f32 dist;
    f32 walkTime;
    f32 unknown34;
    f32 roll;
    u8 unknown3C[4];
} M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame;
typedef char check_m10_m10_floor7_waiter_walktopositionplayingidlegestures_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Floor7_Waiter_IsObjectInsideBox_Frame;
typedef char check_m10_m10_floor7_waiter_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Floor7_Waiter_RandomIntInRange_Frame;
typedef char check_m10_m10_floor7_waiter_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 loopIndex;
    s32 swappedValue;
} M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_Frame;
typedef char check_m10_m10_floor7_waiter_shuffleidleanimationorder_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoint;
    u32 positionSource;
    v3 targetDirection;
    s32 targetPositionX;
    s32 targetPositionY;
    s32 targetPositionZ;
} M10_M10_Floor7_Waiter_WalkToObject_Frame;
typedef char check_m10_m10_floor7_waiter_walktoobject_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_WalkToObject_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    s32 routeIndex;
    REF waypoint;
} M10_M10_Floor7_Waiter_root_enter_Frame;
typedef char check_m10_m10_floor7_waiter_root_enter_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_root_enter_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_Frame;
typedef char check_m10_m10_floor7_waiter_walktoobjectandpickupstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_Frame;
typedef char check_m10_m10_floor7_waiter_walktoobjectandpickupalternatestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 turnResultFlagsPad[3];
    ScriptArgumentWord moveResult;
} M10_M10_Floor7_Waiter_WalkToPostState_run_Frame;
typedef char check_m10_m10_floor7_waiter_walktopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_WalkToPostState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Frame;
typedef char check_m10_m10_floor7_waiter_placeitematstartstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItem_fc;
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

const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_fc;
const STATECONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_fc;
const STATECONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObject_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToPostState_run_fc;
const STATECONTROLLER M10_M10_Floor7_Waiter_WalkToPostState;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_root_run_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_PlaceItemAtStartState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_fc;
const STATECONTROLLER M10_M10_Floor7_Waiter_PlaceItemAtStartState;
const STATECONTROLLER M10_M10_Floor7_Waiter_root;
f32 M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_enter(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_enter(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_root_enter(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_WalkToObject(ScriptState *pSS);
void M10_M10_Floor7_Waiter_Imports(ScriptState *pSS);
void M10_M10_Floor7_Waiter_WalkToPostState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Floor7_Waiter_WalkToPostState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Floor7_Waiter_WalkToPostState_run(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_IsObjectInsideBox(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_root_run(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_PlaceItemAtStartState_enter(ScriptState *pSS);
f32 M10_M10_Floor7_Waiter_PlaceItemAtStartState_run(ScriptState *pSS);
void M10_M10_Floor7_Waiter_StaticImports(ScriptState *pSS);
void M10_M10_Floor7_Waiter_Initialize(void);
void M10_M10_Floor7_Waiter_UnpackResources(ScriptState *pSS);
void M10_M10_Floor7_Waiter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Floor7_Waiter_functions[] = {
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
    &M10_M10_Floor7_Waiter_IsObjectInsideBox_fc,
    &M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_fc,
    &M10_M10_Floor7_Waiter_WalkToObject_fc,
};
static const STATECONTROLLER *const M10_M10_Floor7_Waiter_virtual_states[] = {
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
    &M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState,
    &M10_M10_Floor7_Waiter_PlaceItemAtStartState,
};
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_enter_fc = { M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_fc = { M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run, sizeof(M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_enter_fc = { M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_fc = { M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run, sizeof(M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_root_enter_fc = { M10_M10_Floor7_Waiter_root_enter, sizeof(M10_M10_Floor7_Waiter_root_enter_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_root_enter_Frame, resultFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_fc = { M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures, sizeof(M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame, checkFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToObject_fc = { M10_M10_Floor7_Waiter_WalkToObject, sizeof(M10_M10_Floor7_Waiter_WalkToObject_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_WalkToObject_Frame, positionSource), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_WalkToPostState_run_fc = { M10_M10_Floor7_Waiter_WalkToPostState_run, sizeof(M10_M10_Floor7_Waiter_WalkToPostState_run_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_WalkToPostState_run_Frame, turnResultFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_RandomIntInRange_fc = { M10_M10_Floor7_Waiter_RandomIntInRange, sizeof(M10_M10_Floor7_Waiter_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_IsObjectInsideBox_fc = { M10_M10_Floor7_Waiter_IsObjectInsideBox, sizeof(M10_M10_Floor7_Waiter_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_fc = { M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder, sizeof(M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_Frame, loopIndex), 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_root_run_fc = { M10_M10_Floor7_Waiter_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_PlaceItemAtStartState_enter_fc = { M10_M10_Floor7_Waiter_PlaceItemAtStartState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_fc = { M10_M10_Floor7_Waiter_PlaceItemAtStartState_run, sizeof(M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Frame), SC_LOCALS_SIZE(M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Frame, moveResult), 0 };
const STATECONTROLLER M10_M10_Floor7_Waiter_root = { &M10_M10_Floor7_Waiter_root_run_fc, &M10_M10_Floor7_Waiter_root_enter_fc, 0, 0, M10_M10_Floor7_Waiter_functions, 1, 6, &M10_M10_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState = { &M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_fc, &M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_enter_fc, 0, 0, M10_M10_Floor7_Waiter_functions, 2, 6, &M10_M10_Floor7_Waiter_root, 0 };
const STATECONTROLLER M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState = { &M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_fc, &M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_enter_fc, 0, 0, M10_M10_Floor7_Waiter_functions, 2, 6, &M10_M10_Floor7_Waiter_root, 0 };
const STATECONTROLLER M10_M10_Floor7_Waiter_WalkToPostState = { &M10_M10_Floor7_Waiter_WalkToPostState_run_fc, 0, 0, M10_M10_Floor7_Waiter_WalkToPostState_messages, M10_M10_Floor7_Waiter_functions, 2, 6, &M10_M10_Floor7_Waiter_root, 0 };
const STATECONTROLLER M10_M10_Floor7_Waiter_PlaceItemAtStartState = { &M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_fc, &M10_M10_Floor7_Waiter_PlaceItemAtStartState_enter_fc, 0, 0, M10_M10_Floor7_Waiter_functions, 2, 6, &M10_M10_Floor7_Waiter_root, 0 };
static const SCRIPTIMPORT M10_M10_Floor7_Waiter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Floor7_Waiter_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Floor7_Waiter = {
    "M10_M10_Floor7_Waiter",
    sizeof(M10_M10_Floor7_Waiter_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Floor7_Waiter_root,
    &__ob_script_M10_M10_Civilian,
    M10_M10_Floor7_Waiter_virtual_states,
    0,
    M10_M10_Floor7_Waiter_Initialize,
    M10_M10_Floor7_Waiter_statics,
    M10_M10_Floor7_Waiter_Imports,
    M10_M10_Floor7_Waiter_StaticImports,
    M10_M10_Floor7_Waiter_UnpackResources,
    M10_M10_Floor7_Waiter_UnpackStaticResources,
    M10_M10_Floor7_Waiter_properties
};

f32 M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaceRightHandItem_Frame Alllevels_Human_PlaceRightHandItem;
    Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame Alllevels_Human_WalkToAndPickUpItemWithRightHand;
    M10_M10_Floor7_Waiter_WalkToObject_Frame M10_M10_Floor7_Waiter_WalkToObject;
    M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_Children;

f32 M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run(ScriptState *pSS) {
#if __GNUC__ == 3
#define WAITER_MEMBER_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define WAITER_MEMBER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef struct {
        u8 inheritedBeforeState[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, idleState)];
        const STATECONTROLLER *rememberedState;
        uptr inheritedAfterState;
        u8 inheritedAfterStateTail[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, flags294) - SC_MEMBER_END(M10_M10_Floor7_Waiter_Variables, approachSource)];
        union {
            struct {
                u32 initialized : 1;
            } bits;
            struct {
                u8 initializationFlags;
                u8 available[3];
            } bytes;
        } routeFlags;
        s32 nextRoute;
        u8 beforeRouteSelection[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, selectedRoute) - SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, unknown29C)];
        s32 selectedRoute;
        s32 routeOrder[3];
        REF initialWaypoint;
        REF alternateWaypoint;
        REF waypointInputs[3];
        REF waypoints[3];
        v3 initialDirection;
        v3 initialPosition;
        v3 routeDirections[3];
        v3 routePositions[3];
    } WaiterVariables;
    typedef char check_waiter_variables[(sizeof(void *) != 4 ||
                                            (WAITER_MEMBER_OFFSET(WaiterVariables, rememberedState) == 0x28 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeFlags) == 0x294 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, nextRoute) == 0x298 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeOrder) == 0x2a4 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, waypointInputs) == 0x2b8 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, waypoints) == 0x2c4 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeDirections) == 0x2e8 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routePositions) == 0x30c &&
                                                sizeof(WaiterVariables) == 0x330))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        REF waypoint;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        u32 resultWord;
        REF waypoint;
    } WaypointActionArguments;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
    } ChildWaypointResult;
#undef WAITER_MEMBER_OFFSET
    enum { RouteCount = 3,
        WaypointResultBit = 1,
        ChildFrameSize = sizeof(M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WaiterVariables *pVariables = (WaiterVariables *)pSS->m_pScriptVariables;
    LocalVarEntry *allocatedFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocatedFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocatedFrame;
        if (allocatedFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) == 0) {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            ((M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame *)pFrame->m_pNextVariables)->targetPosition =
                pVariables->routePositions[pVariables->nextRoute];
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_fc);
            return SC_CONTINUE;
        }
visit_alternate_waypoint:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
        ((volatile M10_M10_Floor7_Waiter_WalkToObject_Frame *)pFrame->m_pNextVariables)->waypoint =
            pVariables->alternateWaypoint;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Floor7_Waiter_WalkToObject_fc);
        return SC_CONTINUE;
    case 2: {
        volatile WaypointActionArguments *arguments =
            (volatile WaypointActionArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame *)arguments)->item = pVariables->waypoints[pVariables->nextRoute];
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    }
    case 3: {
        M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_Frame *result = (M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState_run_Frame *)pFrame;
        const ChildWaypointResult *child = (const ChildWaypointResult *)pFrame->m_pNextVariables;
        result->flags = (result->flags & ~WaypointResultBit) | (child->flags & WaypointResultBit);
        goto visit_alternate_waypoint;
    }
    case 4: {
        volatile WaypointArguments *arguments =
            (volatile WaypointArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_PlaceRightHandItem_Frame *)arguments)->waypoint = pVariables->waypoints[pVariables->nextRoute];
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceRightHandItem_fc);
        return SC_CONTINUE;
    }
    case 5:
        ++pVariables->nextRoute;
        if (pVariables->nextRoute >= RouteCount) {
            pVariables->nextRoute = 0;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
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

f32 M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaceRightHandItem_Frame Alllevels_Human_PlaceRightHandItem;
    Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame Alllevels_Human_WalkToAndPickUpItemWithRightHand;
    M10_M10_Floor7_Waiter_WalkToObject_Frame M10_M10_Floor7_Waiter_WalkToObject;
    M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_Children;

f32 M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run(ScriptState *pSS) {
#if __GNUC__ == 3
#define WAITER_MEMBER_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define WAITER_MEMBER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef struct {
        u8 inheritedBeforeState[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, idleState)];
        const STATECONTROLLER *rememberedState;
        uptr inheritedAfterState;
        u8 inheritedAfterStateTail[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, flags294) - SC_MEMBER_END(M10_M10_Floor7_Waiter_Variables, approachSource)];
        union {
            struct {
                u32 initialized : 1;
            } bits;
            struct {
                u8 initializationFlags;
                u8 available[3];
            } bytes;
        } routeFlags;
        s32 nextRoute;
        u8 beforeRouteSelection[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, selectedRoute) - SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, unknown29C)];
        s32 selectedRoute;
        s32 routeOrder[3];
        REF initialWaypoint;
        REF alternateWaypoint;
        REF waypointInputs[3];
        REF waypoints[3];
        v3 initialDirection;
        v3 initialPosition;
        v3 routeDirections[3];
        v3 routePositions[3];
    } WaiterVariables;
    typedef char check_waiter_variables[(sizeof(void *) != 4 ||
                                            (WAITER_MEMBER_OFFSET(WaiterVariables, rememberedState) == 0x28 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeFlags) == 0x294 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, nextRoute) == 0x298 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeOrder) == 0x2a4 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, waypointInputs) == 0x2b8 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, waypoints) == 0x2c4 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeDirections) == 0x2e8 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routePositions) == 0x30c &&
                                                sizeof(WaiterVariables) == 0x330))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        REF waypoint;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        u32 resultWord;
        REF waypoint;
    } WaypointActionArguments;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
    } ChildWaypointResult;
#undef WAITER_MEMBER_OFFSET
    enum { RouteCount = 3,
        WaypointResultBit = 1,
        ChildFrameSize = sizeof(M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WaiterVariables *pVariables = (WaiterVariables *)pSS->m_pScriptVariables;
    LocalVarEntry *allocatedFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocatedFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocatedFrame;
        if (allocatedFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) == 0) {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            ((volatile M10_M10_Floor7_Waiter_WalkToObject_Frame *)pFrame->m_pNextVariables)->waypoint =
                pVariables->alternateWaypoint;
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Floor7_Waiter_WalkToObject_fc);
            return SC_CONTINUE;
        }
walk_route_position:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
        ((M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame *)pFrame->m_pNextVariables)->targetPosition =
            pVariables->routePositions[pVariables->nextRoute];
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_fc);
        return SC_CONTINUE;
    case 2: {
        volatile WaypointActionArguments *arguments =
            (volatile WaypointActionArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame *)arguments)->item = pVariables->waypoints[pVariables->nextRoute];
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    }
    case 3: {
        M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_Frame *result = (M10_M10_Floor7_Waiter_WalkToObjectAndPickUpAlternateState_run_Frame *)pFrame;
        const ChildWaypointResult *child = (const ChildWaypointResult *)pFrame->m_pNextVariables;
        result->flags = (result->flags & ~WaypointResultBit) | (child->flags & WaypointResultBit);
        goto walk_route_position;
    }
    case 4: {
        volatile WaypointArguments *arguments =
            (volatile WaypointArguments *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Human_PlaceRightHandItem_Frame *)arguments)->waypoint = pVariables->waypoints[pVariables->nextRoute];
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceRightHandItem_fc);
        return SC_CONTINUE;
    }
    case 5:
        ++pVariables->nextRoute;
        if (pVariables->nextRoute >= RouteCount) {
            pVariables->nextRoute = 0;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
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

f32 M10_M10_Floor7_Waiter_root_enter(ScriptState *pSS) {
#if __GNUC__ == 3
#define WAITER_MEMBER_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define WAITER_MEMBER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef struct {
        u8 inheritedBeforeState[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, idleState)];
        const STATECONTROLLER *rememberedState;
        uptr inheritedAfterState;
        u8 inheritedAfterStateTail[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, flags294) - SC_MEMBER_END(M10_M10_Floor7_Waiter_Variables, approachSource)];
        union {
            struct {
                u32 initialized : 1;
            } bits;
            struct {
                u8 initializationFlags;
                u8 available[3];
            } bytes;
        } routeFlags;
        s32 nextRoute;
        u8 beforeRouteSelection[SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, selectedRoute) - SC_MEMBER_OFFSET(M10_M10_Floor7_Waiter_Variables, unknown29C)];
        s32 selectedRoute;
        s32 routeOrder[3];
        REF initialWaypoint;
        REF alternateWaypoint;
        REF waypointInputs[3];
        REF waypoints[3];
        v3 initialDirection;
        v3 initialPosition;
        v3 routeDirections[3];
        v3 routePositions[3];
    } WaiterVariables;
    typedef char check_waiter_variables[(sizeof(void *) != 4 ||
                                            (WAITER_MEMBER_OFFSET(WaiterVariables, rememberedState) == 0x28 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeFlags) == 0x294 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, nextRoute) == 0x298 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeOrder) == 0x2a4 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, waypointInputs) == 0x2b8 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, waypoints) == 0x2c4 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routeDirections) == 0x2e8 &&
                                                WAITER_MEMBER_OFFSET(WaiterVariables, routePositions) == 0x30c &&
                                                sizeof(WaiterVariables) == 0x330))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        volatile u8 resultFlags;
        u8 resultPadding[3];
        volatile s32 routeIndex;
        volatile REF waypoint;
    } WaiterEntryFrame;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 resultPadding[3];
        REF actor;
        REF waypoint;
    } ActorWaypointArguments;
    typedef char check_waiter_entry_frames[(sizeof(void *) != 4 ||
                                               (WAITER_MEMBER_OFFSET(WaiterEntryFrame, resultFlags) == 0x14 &&
                                                   WAITER_MEMBER_OFFSET(WaiterEntryFrame, routeIndex) == 0x18 &&
                                                   WAITER_MEMBER_OFFSET(WaiterEntryFrame, waypoint) == 0x1c &&
                                                   WAITER_MEMBER_OFFSET(ActorWaypointArguments, actor) == 0x18 &&
                                                   WAITER_MEMBER_OFFSET(ActorWaypointArguments, waypoint) == 0x1c))
            ? 1
            : -1];
#undef WAITER_MEMBER_OFFSET
    enum { RouteCount = 3,
        NoSelectedRoute = -1,
        WaypointResultBit = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WaiterVariables *pVariables = (WaiterVariables *)pSS->m_pScriptVariables;
    WaiterEntryFrame *pEntry = (WaiterEntryFrame *)pFrame;
    ActorWaypointArguments *pArguments;
    ActorWaypointArguments *pReturned;
    LocalVarEntry *allocatedFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocatedFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocatedFrame;
        if (allocatedFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pVariables->nextRoute = 0;
        pVariables->waypoints[0] = pVariables->waypointInputs[0];
        pVariables->waypoints[1] = pVariables->waypointInputs[1];
        pVariables->waypoints[2] = pVariables->waypointInputs[2];
        pEntry->routeIndex = 0;
    case 3:
    case 5:
        while (pEntry->routeIndex < RouteCount) {
            pEntry->waypoint = pVariables->waypoints[pEntry->routeIndex];
            ScriptImports.Zgeom__Getposdir(pEntry->waypoint,
                &pVariables->routePositions[pEntry->routeIndex],
                &pVariables->routeDirections[pEntry->routeIndex]);
            pVariables->routeFlags.bytes.available[pEntry->routeIndex] = 1;
            pVariables->routeOrder[pEntry->routeIndex] = pEntry->routeIndex;
        case 4:
            ++pEntry->routeIndex;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        pVariables->selectedRoute = NoSelectedRoute;
        pVariables->routeFlags.bits.initialized = 1;
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis,
            &pVariables->initialPosition, &pVariables->initialDirection);
        pArguments = (ActorWaypointArguments *)pFrame->m_pNextVariables;
        pArguments->actor = pSS->m_rThis;
        pArguments->waypoint = pVariables->initialWaypoint;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 7:
        pReturned = (ActorWaypointArguments *)pFrame->m_pNextVariables;
        pEntry->resultFlags = (pEntry->resultFlags & ~WaypointResultBit) |
            (pReturned->resultFlags & WaypointResultBit);
        pVariables->rememberedState = &M10_M10_Floor7_Waiter_WalkToPostState;
        ((ScriptStateChangeArguments *)pReturned)->target = &M10_M10_Floor7_Waiter_WalkToPostState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame Alllevels_Basefunc_PlayScriptUbAnimation;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    M10_M10_Floor7_Waiter_RandomIntInRange_Frame M10_M10_Floor7_Waiter_RandomIntInRange;
} M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Children;

f32 M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures(ScriptState *pSS) {
    typedef enum { MoveRes_None = 0 } MoveResult;
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 0xc];
        u8 moveOk : 1;
        u8 : 7;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        v3 destPos;
        u8 checkFlags;
        u8 pad21[3];
        s32 waitSec;
        s32 waitCopy;
        f32 dist;
        f32 walkTime;
        f32 speed;
        f32 roll;
        MoveResult finalRes;
    } WaiterWalkFrame;
    typedef char check_fw_frame[(sizeof(void *) != 4 ||
                                    (SC_MEMBER_OFFSET(WaiterWalkFrame, destPos) == 0x14 &&
                                        SC_MEMBER_OFFSET(WaiterWalkFrame, checkFlags) == 0x20 &&
                                        SC_MEMBER_OFFSET(WaiterWalkFrame, waitSec) == 0x24 &&
                                        SC_MEMBER_OFFSET(WaiterWalkFrame, dist) == 0x2C &&
                                        SC_MEMBER_OFFSET(WaiterWalkFrame, walkTime) == 0x30 &&
                                        SC_MEMBER_OFFSET(WaiterWalkFrame, speed) == 0x34 &&
                                        SC_MEMBER_OFFSET(WaiterWalkFrame, roll) == 0x38 &&
                                        SC_MEMBER_OFFSET(WaiterWalkFrame, finalRes) == 0x3C))
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        v3 pos;
    } MoveStartArgs;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        s32 minSec;
        s32 maxSec;
    } RandRangeArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag0 : 1;
        u8 : 7;
    } FlagBitView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15;
        anim clip;
    } PlayUbArgs;
    typedef struct {
        LocalVarEntry header;
        MoveResult result;
        sptr mode;
        v3 pos;
    } MovePosArgs;
    enum { BaseFrameSize = sizeof(M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Children),
        SlotWalk = 23 };

    u16 frameSize = BaseFrameSize;
    u16 reqSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WaiterWalkFrame *frame = (WaiterWalkFrame *)pFrame;
    volatile WaiterWalkFrame *vframe = (volatile WaiterWalkFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        reqSize = SC_VIRTUAL_FUNCTION(pSS, SlotWalk)->m_lInputSize;
        if (frameSize < reqSize) {
            frameSize = reqSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Engine__Random() < 0.8f) {
            vframe->dist = ScriptImports.Zgeom__Getdistancetopos(pSS->m_rThis, &frame->destPos);
            vframe->speed = 100.0f;
            if (vframe->speed < 0.001f) {
                vframe->speed = 100.0f;
            }
            vframe->walkTime = vframe->dist / vframe->speed;
            {
                volatile MoveStartArgs *args = (volatile MoveStartArgs *)pFrame->m_pNextVariables;
                args->pos = *(const volatile v3 *)&frame->destPos;
                __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, SlotWalk));
                return SC_CONTINUE;
            }
        case 2: {
            volatile RandRangeArgs *args = (volatile RandRangeArgs *)pFrame->m_pNextVariables;
            ((volatile FrameBitFlags *)pFrame)->moveOk = ((const MoveStartArgs *)args)->status.result;
            args->minSec = (s32)(vframe->walkTime * 0.2f);
            args->maxSec = (s32)(vframe->walkTime * 0.8f);
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Floor7_Waiter_RandomIntInRange_fc);
            return SC_CONTINUE;
        }
        case 3:
            vframe->waitSec = ((const volatile RandRangeArgs *)pFrame->m_pNextVariables)->result;
            vframe->waitCopy = vframe->waitSec;
            pFrame->m_lFunctionIndex = 4;
            return (f32)vframe->waitCopy;
        case 4:
            vframe->roll = ScriptImports.Engine__Random();
            if (vframe->roll < 0.5f) {
                if (vframe->roll < 0.3f) {
                    volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                    args->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
                    ((volatile FlagBitView *)pFrame->m_pNextVariables)->flag0 = 0;
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                    return SC_CONTINUE;
                } else {
                    volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                    args->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
                    ((volatile FlagBitView *)pFrame->m_pNextVariables)->flag0 = 0;
                    __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                    return SC_CONTINUE;
                }
            } else {
                volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
                args->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Cough");
                ((volatile FlagBitView *)pFrame->m_pNextVariables)->flag0 = 0;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
                return SC_CONTINUE;
            }
        }
    case 5:
    case 6:
    case 7:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
        {
            volatile MovePosArgs *args = (volatile MovePosArgs *)pFrame->m_pNextVariables;
            args->pos = *(const volatile v3 *)&frame->destPos;
            args->mode = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
    case 8:
        vframe->finalRes = ((const volatile MovePosArgs *)pFrame->m_pNextVariables)->result;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Floor7_Waiter_WalkToObject(ScriptState *pSS) {
    M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame *next;
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_WalkToObject_Frame *frame;
    const volatile M10_M10_Floor7_Waiter_WalkToObject_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Floor7_Waiter_WalkToObject_Frame *)pFrame;
    vframe = (const volatile M10_M10_Floor7_Waiter_WalkToObject_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->positionSource = vframe->waypoint;
        ScriptImports.Zgeom__Getposdir(vframe->positionSource, (v3 *)&frame->targetPositionX, &frame->targetDirection);
        next = (M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->targetPosition.x = vframe->targetPositionX;
        *(s32 *)&next->targetPosition.y = vframe->targetPositionY;
        *(s32 *)&next->targetPosition.z = vframe->targetPositionZ;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Floor7_Waiter_WalkToPositionPlayingIdleGestures_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Floor7_Waiter_Imports(ScriptState *pSS) {
    M10_M10_Floor7_Waiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->initialWaypoint, sizeof(pScriptVariables->initialWaypoint));
    SF.Input(&pScriptVariables->followUpState, sizeof(pScriptVariables->followUpState));
    SF.Input(&pScriptVariables->unknown2B8, sizeof(pScriptVariables->unknown2B8));
    SF.Input(&pScriptVariables->unknown2BC, sizeof(pScriptVariables->unknown2BC));
    SF.Input(&pScriptVariables->unknown2C0, sizeof(pScriptVariables->unknown2C0));
}

void M10_M10_Floor7_Waiter_WalkToPostState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Floor7_Waiter_PlaceItemAtStartState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Floor7_Waiter_WalkToPostState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Floor7_Waiter_WalkToPostState_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M10_M10_Floor7_Waiter_WalkToPostState_run_Children;

f32 M10_M10_Floor7_Waiter_WalkToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_WalkToPostState_run_Frame *frame;
    LocalVarEntry *child;
    M10_M10_Floor7_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Floor7_Waiter_WalkToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Floor7_Waiter_WalkToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Floor7_Waiter_WalkToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination = pScriptVariables->vector;
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->direction = pScriptVariables->vector2;
        ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnResultFlags = (frame->turnResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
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

f32 M10_M10_Floor7_Waiter_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Floor7_Waiter_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Floor7_Waiter_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Floor7_Waiter_RandomIntInRange_Frame *)pFrame;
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

f32 M10_M10_Floor7_Waiter_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Floor7_Waiter_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Floor7_Waiter_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Floor7_Waiter_IsObjectInsideBox_Frame *)pFrame;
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

f32 M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_Frame *frame;
    M10_M10_Floor7_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Floor7_Waiter_ShuffleIdleAnimationOrder_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(volatile s32 *)&frame->loopIndex = 0;
        for (;;) {
        case 2:
        case 4:
            if (*(volatile s32 *)&frame->loopIndex >= 2) {
                return __ob_rt_return(pSS);
            }
            if (ScriptImports.Engine__Random() < 0.5f) {
                *(volatile s32 *)&frame->swappedValue = pScriptVariables->routeOrder[*(volatile s32 *)&frame->loopIndex];
                pScriptVariables->routeOrder[*(volatile s32 *)&frame->loopIndex] = pScriptVariables->routeOrder[*(volatile s32 *)&frame->loopIndex + 1];
                pScriptVariables->routeOrder[*(volatile s32 *)&frame->loopIndex + 1] = *(volatile s32 *)&frame->swappedValue;
            }
        case 3:
            *(volatile s32 *)&frame->loopIndex = *(volatile s32 *)&frame->loopIndex + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Floor7_Waiter_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M10_M10_Floor7_Waiter_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Floor7_Waiter_root_enter_fc);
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

f32 M10_M10_Floor7_Waiter_PlaceItemAtStartState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaceRightHandItem_Frame Alllevels_Human_PlaceRightHandItem;
    ScriptStateTransitionFrame stateChange;
} M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Children;

f32 M10_M10_Floor7_Waiter_PlaceItemAtStartState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Frame *frame;
    LocalVarEntry *child;
    M10_M10_Floor7_Waiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Floor7_Waiter_PlaceItemAtStartState_run_Children);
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
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlaceRightHandItem_Frame *)pFrame->m_pNextVariables)->waypoint = pScriptVariables->initialWaypoint;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceRightHandItem_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M10_M10_Floor7_Waiter_WalkToObjectAndPickUpState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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

void M10_M10_Floor7_Waiter_StaticImports(ScriptState *pSS) {
}

void M10_M10_Floor7_Waiter_Initialize(void) {
}

void M10_M10_Floor7_Waiter_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Floor7_Waiter_UnpackStaticResources(ScriptState *pSS) {
}
