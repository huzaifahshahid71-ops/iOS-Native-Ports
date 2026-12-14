#include "openblood/decompiled.h"
#include "M09_M09_Civilian.h"

#define M09_M09_GARBAGEWAITER_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        u32 garbageFlags; \
        struct { \
            u8 weddingPending : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF afterWeddingUsePoint; \
    REF container; \
    REF garbage; \
    REF dropPositionMarker;

typedef struct {
    M09_M09_GARBAGEWAITER_VARIABLES
} M09_M09_Garbagewaiter_Variables;
typedef char check_m09_m09_garbagewaiter_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Garbagewaiter_Variables) == 0x2e0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Garbagewaiter_WalkAfterWeddingState_run_Frame;
typedef char check_m09_m09_garbagewaiter_walkafterweddingstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Garbagewaiter_WalkAfterWeddingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnFlags;
        struct {
            u8 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 turnFlagsPad[3];
    ScriptArgumentWord moveResult;
} M09_M09_Garbagewaiter_PickUpGarbageState_run_Frame;
typedef char check_m09_m09_garbagewaiter_pickupgarbagestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Garbagewaiter_PickUpGarbageState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 facingFlags;
    u8 unknown15[19];
} M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_Frame;
typedef char check_m09_m09_garbagewaiter_throwgarbageincontainerstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_Frame) == 0x28) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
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
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Civilian_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F175_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingPerception_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_CoupleChatState;
extern const STATECONTROLLER M09_M09_Civilian_DeclineDrinkState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtTargetUnlessFighting_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayStandAnimation_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_root_enter_fc;
extern const STATECONTROLLER M09_M09_Civilian_WalkToToiletState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayGestureAnimations_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_WarnHitmanState;
extern const SCRIPTCREATOR __ob_script_M09_M09_Civilian;
extern const STATECONTROLLER M09_M09_Civilian_root;
extern const STATECONTROLLER M09_M09_Civilian_DrinkState;
extern const STATECONTROLLER M09_M09_Civilian_WeddingGuestState;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M09_M09_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_WalkAfterWeddingState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_WalkAfterWeddingState_run_fc;
const STATECONTROLLER M09_M09_Garbagewaiter_WalkAfterWeddingState;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_CollectGarbageState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_CollectGarbageState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_PickUpGarbageState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_PickUpGarbageState_run_fc;
const STATECONTROLLER M09_M09_Garbagewaiter_PickUpGarbageState;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_ThrowGarbageInContainerState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_fc;
const STATECONTROLLER M09_M09_Garbagewaiter_ThrowGarbageInContainerState;
const STATECONTROLLER M09_M09_Garbagewaiter_CollectGarbageState;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_EnterIdle_fc;
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_root_run_fc;
const STATECONTROLLER M09_M09_Garbagewaiter_root;
f32 M09_M09_Garbagewaiter_root_enter(ScriptState *pSS);
void M09_M09_Garbagewaiter_Imports(ScriptState *pSS);
void M09_M09_Garbagewaiter_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Garbagewaiter_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Garbagewaiter_WalkAfterWeddingState_enter(ScriptState *pSS);
void M09_M09_Garbagewaiter_WalkAfterWeddingState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Garbagewaiter_WalkAfterWeddingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Garbagewaiter_WalkAfterWeddingState_run(ScriptState *pSS);
f32 M09_M09_Garbagewaiter_CollectGarbageState_enter(ScriptState *pSS);
f32 M09_M09_Garbagewaiter_CollectGarbageState_destroy(ScriptState *pSS);
f32 M09_M09_Garbagewaiter_PickUpGarbageState_enter(ScriptState *pSS);
f32 M09_M09_Garbagewaiter_PickUpGarbageState_run(ScriptState *pSS);
f32 M09_M09_Garbagewaiter_ThrowGarbageInContainerState_enter(ScriptState *pSS);
f32 M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run(ScriptState *pSS);
f32 M09_M09_Garbagewaiter_EnterIdle(ScriptState *pSS);
void M09_M09_Garbagewaiter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Garbagewaiter_root_run(ScriptState *pSS);
void M09_M09_Garbagewaiter_StaticImports(ScriptState *pSS);
void M09_M09_Garbagewaiter_Initialize(void);
void M09_M09_Garbagewaiter_UnpackResources(ScriptState *pSS);
void M09_M09_Garbagewaiter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Garbagewaiter_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M09_M09_Garbagewaiter_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M09_M09_Civilian_AdjustFinalPerceptionLevel_fc,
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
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
    &Alllevels_Armed_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc,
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
    &Alllevels_Armed_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Armed_SetThreatAndObjectResponseStates_fc,
    &Alllevels_Armed_AfterInterestResponse_fc,
    &M09_M09_Civilian_PlayGestureAnimations_fc,
    &M09_M09_Civilian_PlayStandAnimation_fc,
    &M09_M09_Civilian_LookAtTargetUnlessFighting_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Garbagewaiter_virtual_states[] = {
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
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
    &M09_M09_Civilian_WeddingGuestState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
};
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_root_enter_fc = { M09_M09_Garbagewaiter_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_WalkAfterWeddingState_enter_fc = { M09_M09_Garbagewaiter_WalkAfterWeddingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_WalkAfterWeddingState_run_fc = { M09_M09_Garbagewaiter_WalkAfterWeddingState_run, sizeof(M09_M09_Garbagewaiter_WalkAfterWeddingState_run_Frame), SC_LOCALS_SIZE(M09_M09_Garbagewaiter_WalkAfterWeddingState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_CollectGarbageState_enter_fc = { M09_M09_Garbagewaiter_CollectGarbageState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_CollectGarbageState_destroy_fc = { M09_M09_Garbagewaiter_CollectGarbageState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_PickUpGarbageState_enter_fc = { M09_M09_Garbagewaiter_PickUpGarbageState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_PickUpGarbageState_run_fc = { M09_M09_Garbagewaiter_PickUpGarbageState_run, sizeof(M09_M09_Garbagewaiter_PickUpGarbageState_run_Frame), SC_LOCALS_SIZE(M09_M09_Garbagewaiter_PickUpGarbageState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_ThrowGarbageInContainerState_enter_fc = { M09_M09_Garbagewaiter_ThrowGarbageInContainerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_fc = { M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run, sizeof(M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_Frame), SC_LOCALS_SIZE(M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_Frame, facingFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_EnterIdle_fc = { M09_M09_Garbagewaiter_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Garbagewaiter_root_run_fc = { M09_M09_Garbagewaiter_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Garbagewaiter_root = { &M09_M09_Garbagewaiter_root_run_fc, &M09_M09_Garbagewaiter_root_enter_fc, 0, 0, M09_M09_Garbagewaiter_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Garbagewaiter_WalkAfterWeddingState = { &M09_M09_Garbagewaiter_WalkAfterWeddingState_run_fc, &M09_M09_Garbagewaiter_WalkAfterWeddingState_enter_fc, 0, M09_M09_Garbagewaiter_WalkAfterWeddingState_messages, M09_M09_Garbagewaiter_functions, 3, 7, &M09_M09_Garbagewaiter_CollectGarbageState, 0 };
const STATECONTROLLER M09_M09_Garbagewaiter_PickUpGarbageState = { &M09_M09_Garbagewaiter_PickUpGarbageState_run_fc, &M09_M09_Garbagewaiter_PickUpGarbageState_enter_fc, 0, 0, M09_M09_Garbagewaiter_functions, 3, 7, &M09_M09_Garbagewaiter_CollectGarbageState, 0 };
const STATECONTROLLER M09_M09_Garbagewaiter_ThrowGarbageInContainerState = { &M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_fc, &M09_M09_Garbagewaiter_ThrowGarbageInContainerState_enter_fc, 0, 0, M09_M09_Garbagewaiter_functions, 3, 7, &M09_M09_Garbagewaiter_CollectGarbageState, 0 };
const STATECONTROLLER M09_M09_Garbagewaiter_CollectGarbageState = { &SuspendState_run_fc, &M09_M09_Garbagewaiter_CollectGarbageState_enter_fc, &M09_M09_Garbagewaiter_CollectGarbageState_destroy_fc, 0, M09_M09_Garbagewaiter_functions, 2, 7, &M09_M09_Garbagewaiter_root, 0 };
static const SCRIPTIMPORT M09_M09_Garbagewaiter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Garbagewaiter_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Garbagewaiter = {
    "M09_M09_Garbagewaiter",
    sizeof(M09_M09_Garbagewaiter_Variables),
    sizeof(M09_M09_Civilian_StateVariables),
    &M09_M09_Garbagewaiter_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Garbagewaiter_virtual_states,
    M09_M09_Garbagewaiter_ProcessMessage,
    M09_M09_Garbagewaiter_Initialize,
    M09_M09_Garbagewaiter_statics,
    M09_M09_Garbagewaiter_Imports,
    M09_M09_Garbagewaiter_StaticImports,
    M09_M09_Garbagewaiter_UnpackResources,
    M09_M09_Garbagewaiter_UnpackStaticResources,
    M09_M09_Garbagewaiter_properties
};

f32 M09_M09_Garbagewaiter_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->weddingPending = 0;
        pScriptVariables->idleState = &M09_M09_Garbagewaiter_PickUpGarbageState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Garbagewaiter_Imports(ScriptState *pSS) {
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->container, sizeof(pScriptVariables->container));
    SF.Input(&pScriptVariables->garbage, sizeof(pScriptVariables->garbage));
    SF.Input(&pScriptVariables->dropPositionMarker, sizeof(pScriptVariables->dropPositionMarker));
    SF.Input(&pScriptVariables->afterWeddingUsePoint, sizeof(pScriptVariables->afterWeddingUsePoint));
}

void M09_M09_Garbagewaiter_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeNextState[SC_MEMBER_OFFSET(M09_M09_Garbagewaiter_Variables, idleState)];
        const STATECONTROLLER *nextState;
        u8 beforeWeddingFlags[SC_MEMBER_OFFSET(M09_M09_Garbagewaiter_Variables, civilianWeddingFlags) - SC_MEMBER_OFFSET(M09_M09_Garbagewaiter_Variables, approachSource)];
        u8 : 1;
        u8 weddingBellReceived : 1;
        u8 : 6;
        u8 beforeWeddingPending[SC_MEMBER_OFFSET(M09_M09_Garbagewaiter_Variables, garbageFlags) - (SC_MEMBER_OFFSET(M09_M09_Garbagewaiter_Variables, civilianWeddingFlags) + 1)];
        u8 weddingPending : 1;
        u8 : 7;
        u8 beforeContainer[SC_MEMBER_OFFSET(M09_M09_Garbagewaiter_Variables, container) - (SC_MEMBER_OFFSET(M09_M09_Garbagewaiter_Variables, garbageFlags) + 1)];
        REF container;
        REF garbage;
        REF dropPositionMarker;
    } GarbageWaiterVariables;
    typedef char check_garbage_waiter_variables[(sizeof(void *) != 4 || sizeof(GarbageWaiterVariables) == 0x2e0) ? 1 : -1];
    GarbageWaiterVariables *variables = pSS->m_pScriptVariables;
    if (!variables->weddingBellReceived) {
        variables->weddingPending = 1;
        variables->weddingBellReceived = 1;
        variables->nextState = &M09_M09_Garbagewaiter_WalkAfterWeddingState;
    }
}

void M09_M09_Garbagewaiter_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->idleState = &M09_M09_Garbagewaiter_PickUpGarbageState;
    pScriptVariables->weddingPending = 0;
}

f32 M09_M09_Garbagewaiter_WalkAfterWeddingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Garbagewaiter_WalkAfterWeddingState;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Garbagewaiter_WalkAfterWeddingState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { CheckHeldGarbage = 3 };
    u32 frameSize = SC_VIRTUAL_FUNCTION(pSS, CheckHeldGarbage)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *parent = creator->m_pParentCreator;
        pSS->m_pMessageHandler = parent;
        if (creator->ProcessMessage != NULL) {
            creator->ProcessMessage(pSS, msg, pData);
            break;
        }
    }
    __ob_rt_call(pSS, frame, 3, SC_VIRTUAL_FUNCTION(pSS, CheckHeldGarbage));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Garbagewaiter_WalkAfterWeddingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingover:
        M09_M09_Garbagewaiter_WalkAfterWeddingState_on_m09_weddingover(pSS, msg, pData);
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

f32 M09_M09_Garbagewaiter_WalkAfterWeddingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M09_M09_Garbagewaiter_WalkAfterWeddingState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next;
    LocalVarEntry *child;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M09_M09_Garbagewaiter_WalkAfterWeddingState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->waypoint = SC_ARGUMENT_WORD(pScriptVariables->afterWeddingUsePoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->callFlags = *(volatile u8 *)&next->callFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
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

f32 M09_M09_Garbagewaiter_CollectGarbageState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != pScriptVariables->garbage) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Garbagewaiter_PickUpGarbageState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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

f32 M09_M09_Garbagewaiter_CollectGarbageState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)pScriptVariables->perception.level >= eInterestlevel_Suspicious) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Garbagewaiter_PickUpGarbageState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Garbagewaiter_PickUpGarbageState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Garbagewaiter_PickUpGarbageState_run_Children;

f32 M09_M09_Garbagewaiter_PickUpGarbageState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Garbagewaiter_PickUpGarbageState_run_Frame *frame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Garbagewaiter_PickUpGarbageState_run_Children);
    u16 inputSize;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Garbagewaiter_PickUpGarbageState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
        {
            typedef volatile struct {
                LocalVarEntry header;
                u8 unknown[4];
                u8 runFollowUp : 1;
                u8 unknown2[3];
                uptr target;
                const FUNCTIONCONTROLLER *callback;
            } FollowArguments;
            const M09_M09_Garbagewaiter_Variables *variables = pScriptVariables;
            FollowArguments *arguments = (FollowArguments *)pFrame->m_pNextVariables;
            arguments->target = variables->garbage;
            arguments->callback = NULL;
            arguments->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->garbage;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnFlags = (*(volatile u8 *)&frame->turnFlags & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = (s32)pScriptVariables->garbage;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        frame->turnFlags = (frame->turnFlags & ~2) | ((*(volatile u8 *)&((Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) << 1);
        pScriptVariables->idleState = &M09_M09_Garbagewaiter_ThrowGarbageInContainerState;
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 5, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Garbagewaiter_ThrowGarbageInContainerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Garbagewaiter_ThrowGarbageInContainerState;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run(ScriptState *pSS) {
    enum {
        CheckHeldGarbage = 3,
        FacingSucceeded = 1 << 0,
    };
    typedef struct {
        LocalVarEntry header;
        u8 facingFlags;
        u8 beforeApproachResult[3];
        volatile ScriptArgumentWord approachResult;
        v3 dropPosition;
    } GarbageWaiterFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 beforeTarget[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 turnOption : 1;
        u8 : 7;
        u8 beforeTolerance[2];
        f32 angleTolerance;
        uptr target;
    } FaceArguments;
    LocalVarEntry *pFrame;
    M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_Frame *frame;
    volatile M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_Frame *vframe;
    LocalVarEntry *childFrame;
    u32 frameSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
    u32 heldGarbageInputSize;
    v3 *dropPosition;
    M09_M09_Garbagewaiter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    GarbageWaiterFrame *frameView = (GarbageWaiterFrame *)pFrame;
    frame = (M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Garbagewaiter_ThrowGarbageInContainerState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        heldGarbageInputSize = SC_VIRTUAL_FUNCTION(pSS, CheckHeldGarbage)->m_lInputSize;
        if (frameSize < heldGarbageInputSize) {
            frameSize = heldGarbageInputSize;
        }
        childFrame = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = variables->container;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frameView->approachResult =
            ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = variables->container;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3: {
        const volatile FaceArguments *face = (volatile FaceArguments *)pFrame->m_pNextVariables;
        vframe->facingFlags =
            (frame->facingFlags & ~FacingSucceeded) | (face->resultFlags & FacingSucceeded);
    }
        SF.SendCommand(variables->container, MSG_containeropen, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile Alllevels_Human_PlaceLeftHandItemAtObject120Animation_Frame *)pFrame->m_pNextVariables)->item = variables->garbage;
        ((volatile Alllevels_Human_PlaceLeftHandItemAtObject120Animation_Frame *)pFrame->m_pNextVariables)->dropPoint = variables->container;
        ((volatile Alllevels_Human_PlaceLeftHandItemAtObject120Animation_Frame *)pFrame->m_pNextVariables)->copyDirection = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceLeftHandItemAtObject120Animation_fc);
        return SC_CONTINUE;
    case 5:
        dropPosition = &frameView->dropPosition;
        ScriptImports.Scene__Getobjectposition(dropPosition, variables->dropPositionMarker);
        ScriptImports.Scene__Setobjectpositionv3(variables->garbage, dropPosition);
        SF.SendCommand(variables->container, MSG_containerclose, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        if (variables->weddingPending) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
                &M09_M09_Garbagewaiter_WalkAfterWeddingState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 7:
        variables->idleState = &M09_M09_Garbagewaiter_PickUpGarbageState;
        __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, CheckHeldGarbage));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 8:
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
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Garbagewaiter_EnterIdle_Children;

f32 M09_M09_Garbagewaiter_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Garbagewaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Garbagewaiter_EnterIdle_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Garbagewaiter_EnterIdle_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != pScriptVariables->garbage) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Garbagewaiter_PickUpGarbageState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armed_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Garbagewaiter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingbell:
        M09_M09_Garbagewaiter_on_m09_weddingbell(pSS, MSG_m09_weddingbell, pData);
        return;
    case MSG_m09_weddingover:
        M09_M09_Garbagewaiter_on_m09_weddingover(pSS, MSG_m09_weddingover, pData);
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

f32 M09_M09_Garbagewaiter_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Garbagewaiter_root_enter_fc);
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

void M09_M09_Garbagewaiter_StaticImports(ScriptState *pSS) {
}

void M09_M09_Garbagewaiter_Initialize(void) {
}

void M09_M09_Garbagewaiter_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Garbagewaiter_UnpackStaticResources(ScriptState *pSS) {
}
