#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M01_M01_BOXMOVER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 boxMoverFlags; \
        struct { \
            u8 hasTargetBox : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 boxIndex; \
    s32 boxCount; \
    REF targetBox; \
    REF restingPlace; \
    REF pickupPoint; \
    REF secondDestination; \
    REF firstDestination; \
    REF boxList2; \
    REF firstBoxList; \
    REF secondBoxList; \
    anim barrellWalkForwardAnim; \
    anim carryClip; \
    anim idleGestureClip; \
    anim barrellStartAnim; \
    anim barrellStopAnim; \
    anim carryPose; \
    anim pickupClip; \
    u16 savedPickUpLeft; \
    REF boxList;

typedef struct {
    M01_M01_BOXMOVER_VARIABLES
} M01_M01_Boxmover_Variables;
typedef char check_m01_m01_boxmover_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Boxmover_Variables) == 0x2d0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SHOULDREACTTOVISIBLEWEAPON_ARGUMENTS
} M01_M01_Boxmover_ShouldReactToVisibleWeapon_Frame;
typedef char check_m01_m01_boxmover_shouldreacttovisibleweapon_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Boxmover_ShouldReactToVisibleWeapon_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF result;
} M01_M01_Boxmover_AdvanceToNextBox_Frame;
typedef char check_m01_m01_boxmover_advancetonextbox_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Boxmover_AdvanceToNextBox_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF result;
} M01_M01_Boxmover_GetCurrentBox_Frame;
typedef char check_m01_m01_boxmover_getcurrentbox_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Boxmover_GetCurrentBox_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} M01_M01_Boxmover_SetScriptAnimation_Frame;
typedef char check_m01_m01_boxmover_setscriptanimation_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Boxmover_SetScriptAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 carryPoseReady : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 pickupKeyFrame;
    u8 unknown1C[4];
    REF box;
} M01_M01_Boxmover_CarryBoxState_run_Frame;
typedef char check_m01_m01_boxmover_carryboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Boxmover_CarryBoxState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 pickupKeyFrame;
    REF selectedBox;
    REF selectedLookTarget;
    u8 unknown24[12];
} M01_M01_Boxmover_PickUpBoxState_run_Frame;
typedef char check_m01_m01_boxmover_pickupboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Boxmover_PickUpBoxState_run_Frame) == 0x30) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M01_M01_Boxmover_SetScriptAnimation_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_CarryBoxState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_CarryBoxState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_CarryBoxState_run_fc;
const STATECONTROLLER M01_M01_Boxmover_CarryBoxState;
const FUNCTIONCONTROLLER M01_M01_Boxmover_CheckCarryingBoxState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_CheckCarryingBoxState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_PickUpBoxState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_PickUpBoxState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_PickUpBoxState_run_fc;
const STATECONTROLLER M01_M01_Boxmover_PickUpBoxState;
const FUNCTIONCONTROLLER M01_M01_Boxmover_CheckCarryingBoxState_run_fc;
const STATECONTROLLER M01_M01_Boxmover_CheckCarryingBoxState;
const FUNCTIONCONTROLLER M01_M01_Boxmover_ShouldReactToVisibleWeapon_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_AdvanceToNextBox_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_GetCurrentBox_fc;
const FUNCTIONCONTROLLER M01_M01_Boxmover_root_run_fc;
const STATECONTROLLER M01_M01_Boxmover_root;
const FUNCTIONCONTROLLER M01_M01_Boxmover_SwapBoxList_fc;
f32 M01_M01_Boxmover_SetScriptAnimation(ScriptState *pSS);
f32 M01_M01_Boxmover_CarryBoxState_enter(ScriptState *pSS);
f32 M01_M01_Boxmover_CarryBoxState_destroy(ScriptState *pSS);
f32 M01_M01_Boxmover_CarryBoxState_run(ScriptState *pSS);
f32 M01_M01_Boxmover_CheckCarryingBoxState_enter(ScriptState *pSS);
f32 M01_M01_Boxmover_CheckCarryingBoxState_destroy(ScriptState *pSS);
f32 M01_M01_Boxmover_PickUpBoxState_enter(ScriptState *pSS);
f32 M01_M01_Boxmover_PickUpBoxState_destroy(ScriptState *pSS);
f32 M01_M01_Boxmover_PickUpBoxState_run(ScriptState *pSS);
f32 M01_M01_Boxmover_CheckCarryingBoxState_run(ScriptState *pSS);
f32 M01_M01_Boxmover_ShouldReactToVisibleWeapon(ScriptState *pSS);
f32 M01_M01_Boxmover_root_enter(ScriptState *pSS);
f32 M01_M01_Boxmover_AdvanceToNextBox(ScriptState *pSS);
f32 M01_M01_Boxmover_GetCurrentBox(ScriptState *pSS);
void M01_M01_Boxmover_Imports(ScriptState *pSS);
f32 M01_M01_Boxmover_root_run(ScriptState *pSS);
void M01_M01_Boxmover_StaticImports(ScriptState *pSS);
void M01_M01_Boxmover_Initialize(void);
f32 M01_M01_Boxmover_SwapBoxList(ScriptState *pSS);
void M01_M01_Boxmover_UnpackResources(ScriptState *pSS);
void M01_M01_Boxmover_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Boxmover_functions[] = {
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
    &M01_M01_Boxmover_ShouldReactToVisibleWeapon_fc,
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
    &M01_M01_Boxmover_GetCurrentBox_fc,
};
static const STATECONTROLLER *const M01_M01_Boxmover_virtual_states[] = {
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
const FUNCTIONCONTROLLER M01_M01_Boxmover_SetScriptAnimation_fc = { M01_M01_Boxmover_SetScriptAnimation, sizeof(M01_M01_Boxmover_SetScriptAnimation_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_CarryBoxState_enter_fc = { M01_M01_Boxmover_CarryBoxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_CarryBoxState_destroy_fc = { M01_M01_Boxmover_CarryBoxState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_CarryBoxState_run_fc = { M01_M01_Boxmover_CarryBoxState_run, sizeof(M01_M01_Boxmover_CarryBoxState_run_Frame), SC_LOCALS_SIZE(M01_M01_Boxmover_CarryBoxState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_CheckCarryingBoxState_enter_fc = { M01_M01_Boxmover_CheckCarryingBoxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_CheckCarryingBoxState_destroy_fc = { M01_M01_Boxmover_CheckCarryingBoxState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_PickUpBoxState_enter_fc = { M01_M01_Boxmover_PickUpBoxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_PickUpBoxState_destroy_fc = { M01_M01_Boxmover_PickUpBoxState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_PickUpBoxState_run_fc = { M01_M01_Boxmover_PickUpBoxState_run, sizeof(M01_M01_Boxmover_PickUpBoxState_run_Frame), SC_LOCALS_SIZE(M01_M01_Boxmover_PickUpBoxState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_CheckCarryingBoxState_run_fc = { M01_M01_Boxmover_CheckCarryingBoxState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_ShouldReactToVisibleWeapon_fc = { M01_M01_Boxmover_ShouldReactToVisibleWeapon, sizeof(M01_M01_Boxmover_ShouldReactToVisibleWeapon_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_root_enter_fc = { M01_M01_Boxmover_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_AdvanceToNextBox_fc = { M01_M01_Boxmover_AdvanceToNextBox, sizeof(M01_M01_Boxmover_AdvanceToNextBox_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_GetCurrentBox_fc = { M01_M01_Boxmover_GetCurrentBox, sizeof(M01_M01_Boxmover_GetCurrentBox_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_root_run_fc = { M01_M01_Boxmover_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Boxmover_SwapBoxList_fc = { M01_M01_Boxmover_SwapBoxList, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M01_M01_Boxmover_root = { &M01_M01_Boxmover_root_run_fc, &M01_M01_Boxmover_root_enter_fc, 0, 0, M01_M01_Boxmover_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M01_M01_Boxmover_CarryBoxState = { &M01_M01_Boxmover_CarryBoxState_run_fc, &M01_M01_Boxmover_CarryBoxState_enter_fc, &M01_M01_Boxmover_CarryBoxState_destroy_fc, 0, M01_M01_Boxmover_functions, 3, 5, &M01_M01_Boxmover_CheckCarryingBoxState, 0 };
const STATECONTROLLER M01_M01_Boxmover_PickUpBoxState = { &M01_M01_Boxmover_PickUpBoxState_run_fc, &M01_M01_Boxmover_PickUpBoxState_enter_fc, &M01_M01_Boxmover_PickUpBoxState_destroy_fc, 0, M01_M01_Boxmover_functions, 3, 5, &M01_M01_Boxmover_CheckCarryingBoxState, 0 };
const STATECONTROLLER M01_M01_Boxmover_CheckCarryingBoxState = { &M01_M01_Boxmover_CheckCarryingBoxState_run_fc, &M01_M01_Boxmover_CheckCarryingBoxState_enter_fc, &M01_M01_Boxmover_CheckCarryingBoxState_destroy_fc, 0, M01_M01_Boxmover_functions, 2, 5, &M01_M01_Boxmover_root, 0 };
static const SCRIPTIMPORT M01_M01_Boxmover_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Boxmover_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Boxmover = {
    "M01_M01_Boxmover",
    sizeof(M01_M01_Boxmover_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M01_M01_Boxmover_root,
    &__ob_script_Alllevels_Civilian,
    M01_M01_Boxmover_virtual_states,
    0,
    M01_M01_Boxmover_Initialize,
    M01_M01_Boxmover_statics,
    M01_M01_Boxmover_Imports,
    M01_M01_Boxmover_StaticImports,
    M01_M01_Boxmover_UnpackResources,
    M01_M01_Boxmover_UnpackStaticResources,
    M01_M01_Boxmover_properties
};

f32 M01_M01_Boxmover_SetScriptAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Boxmover_SetScriptAnimation_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Boxmover_SetScriptAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        if (ScriptImports.Zhm3Actor__Setscriptubanim(pSS->m_rThis, (s16)((volatile u16 *)&frame->frameFlags)[1]) != 0) {
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            *(s8 *)&frame->frameFlags = 1;
            break;
        }
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_SetMinInterestLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Boxmover_CarryBoxState_enter_Children;

f32 M01_M01_Boxmover_CarryBoxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Boxmover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Boxmover_CarryBoxState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Boxmover_CarryBoxState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 2;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
            return SC_CONTINUE;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Boxmover_PickUpBoxState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M01_M01_Boxmover_CarryBoxState;
        pScriptVariables->moveSet = 0xA;
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Perceptionconverter_SetMinInterestLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M01_M01_Boxmover_CarryBoxState_destroy_Children;

f32 M01_M01_Boxmover_CarryBoxState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Boxmover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Boxmover_CarryBoxState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Boxmover_CarryBoxState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
            pScriptVariables->moveSet = eMoveSet_NORMAL;
            ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        pScriptVariables->idleState = &M01_M01_Boxmover_PickUpBoxState;
        pScriptVariables->hasTargetBox = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Boxmover_CarryBoxState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 carryPoseReady : 1;
            u8 turned : 1;
            u8 attached : 1;
            u8 : 5;
        } carry;
        s32 pickupKeyFrame;
        ScriptArgumentWord walkResult;
        REF box;
    } BoxMoverFrame;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        anim clip;
    } CarryPoseFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
        u8 walkLocals[0x10];
    } WalkFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        volatile u8 quick : 1;
        u8 : 7;
        f32 tolerance;
        uptr waypoint;
    } FaceFrame;
    typedef struct {
        LocalVarEntry header;
        u8 attached : 1;
        u8 : 7;
        REF actor;
        REF item;
    } AttachFrame;
    typedef struct {
        LocalVarEntry header;
        s32 speechContext;
    } SpeechFrame;
    typedef char check_box_mover_frame[(sizeof(void *) != 4 || sizeof(BoxMoverFrame) == 0x24) ? 1 : -1];
    typedef char check_walk_frame[(sizeof(void *) != 4 || sizeof(WalkFrame) == 0x34) ? 1 : -1];
    typedef char check_face_frame[(sizeof(void *) != 4 || sizeof(FaceFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Boxmover_Variables *variables = pSS->m_pScriptVariables;
    BoxMoverFrame *frame = (BoxMoverFrame *)pFrame;
    volatile BoxMoverFrame *saved = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(WalkFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(WalkFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((CarryPoseFrame *)pFrame->m_pNextVariables)->clip = variables->carryPose;
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Boxmover_SetScriptAnimation_fc);
        return SC_CONTINUE;
    case 2:
        saved->carry.carryPoseReady = ((const CarryPoseFrame *)pFrame->m_pNextVariables)->succeeded;
        if (saved->carry.carryPoseReady) {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -75.0f);
            volatile WalkFrame *walk = (volatile WalkFrame *)pFrame->m_pNextVariables;
            walk->waypoint = variables->restingPlace;
            walk->followUp = NULL;
            walk->faceWaypoint = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
preparePickup:
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_ResetScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 3: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        FaceFrame *face = (FaceFrame *)child;
        frame->walkResult = ((const WalkFrame *)child)->result;
        face->waypoint = variables->restingPlace;
        face->quick = 0;
        ((FaceFrame *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 4:
        saved->carry.turned = ((const FaceFrame *)pFrame->m_pNextVariables)->turned;
        goto preparePickup;
    case 5: {
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        frame->pickupKeyFrame = ScriptImports.Zlink__Getmetakeyframenr(
            pSS->m_rThis, variables->pickUpLeft, eMeta_PICKUP);
        if (saved->pickupKeyFrame == -1) {
            frame->pickupKeyFrame = 25;
        }
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->carryClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = (f32)saved->pickupKeyFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile AttachFrame *attach = (volatile AttachFrame *)pFrame->m_pNextVariables;
        attach->actor = pSS->m_rThis;
        attach->item = variables->targetBox;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 7:
        saved->carry.attached = ((const AttachFrame *)pFrame->m_pNextVariables)->attached;
        frame->box = variables->targetBox;
        ScriptImports.Zgeom__Copyobjectposdir(saved->box, variables->restingPlace);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        variables->moveSet = eMoveSet_NORMAL;
        ((SpeechFrame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 8: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = variables->carryClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)saved->pickupKeyFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 9:
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Boxmover_PickUpBoxState;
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

f32 M01_M01_Boxmover_CheckCarryingBoxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Boxmover_CheckCarryingBoxState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Boxmover_PickUpBoxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Boxmover_Variables *pScriptVariables;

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
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Boxmover_CarryBoxState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        pScriptVariables->idleState = &M01_M01_Boxmover_PickUpBoxState;
        pScriptVariables->savedPickUpLeft = (u16)pScriptVariables->pickUpLeft;
        pScriptVariables->pickUpLeft = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Barrell_PickUp");
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Boxmover_PickUpBoxState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Boxmover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pickUpLeft = pScriptVariables->savedPickUpLeft;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M01_M01_Boxmover_AdvanceToNextBox_Frame M01_M01_Boxmover_AdvanceToNextBox;
    M01_M01_Boxmover_GetCurrentBox_Frame M01_M01_Boxmover_GetCurrentBox;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Boxmover_PickUpBoxState_run_Children;

f32 M01_M01_Boxmover_PickUpBoxState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum {
        BoxMoveNone = 0
    } BoxMoveStatus;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 statusFlags;
        u8 pad15[3];
        volatile s32 pickupKeyFrame;
        volatile REF selectedBox;
        volatile REF selectedLookTarget;
        volatile BoxMoveStatus directMoveResult;
        volatile BoxMoveStatus pointMoveResult;
        volatile BoxMoveStatus approachMoveResult;
    } BoxmoverState3Frame;
    typedef struct {
        LocalVarEntry header;
        BoxMoveStatus result;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        REF result;
    } SelectRefArgs;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    } PlayAnimArgs;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } AttachItemArgs;
    typedef struct {
        LocalVarEntry header;
        u8 options;
        u8 pad15;
        anim clip;
    } UpperBodyAnimArgs;
    enum {
        CallFrameSize = sizeof(M01_M01_Boxmover_PickUpBoxState_run_Children),
        FlagHasTargetBox = 1,
        DefaultPickupKeyFrame = 25
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Boxmover_Variables *vars = pSS->m_pScriptVariables;
    BoxmoverState3Frame *frame = (BoxmoverState3Frame *)pFrame;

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
    case 1:
        if (vars->boxMoverFlags & FlagHasTargetBox) {
            volatile MoveToObjectArgs *moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
            moveArgs->target = vars->targetBox;
            moveArgs->followUp = NULL;
            moveArgs->moveFlags &= (u8)~1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Boxmover_AdvanceToNextBox_fc);
        return SC_CONTINUE;
    case 2:
        frame->directMoveResult = ((const volatile MoveToObjectArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -300.0f);
check_box_available:
        if (ScriptImports.Item__Getowner(vars->targetBox) == 0 &&
            ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->targetBox) < 500.0f) {
            ScriptImports.Item__Setforceunpickablebyhm(vars->targetBox, 1);
            ((LookAtArgs *)pFrame->m_pNextVariables)->target = vars->targetBox;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        } else {
            volatile PlayAnimArgs *animArgs = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 3:
        frame->selectedBox = ((const volatile SelectRefArgs *)pFrame->m_pNextVariables)->result;
        vars->targetBox = frame->selectedBox;
        __ob_rt_call(pSS, pFrame, 4, &M01_M01_Boxmover_GetCurrentBox_fc);
        return SC_CONTINUE;
    case 4: {
        volatile MoveToObjectArgs *moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
        frame->selectedLookTarget = ((const SelectRefArgs *)pFrame->m_pNextVariables)->result;
        vars->restingPlace = frame->selectedLookTarget;
        moveArgs->target = vars->pickupPoint;
        moveArgs->followUp = NULL;
        moveArgs->moveFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->pointMoveResult = ((const volatile MoveToObjectArgs *)pFrame->m_pNextVariables)->result;
        goto check_box_available;
    case 6: {
        volatile MoveToObjectArgs *moveArgs;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -75.0f);
        moveArgs = (volatile MoveToObjectArgs *)pFrame->m_pNextVariables;
        moveArgs->target = vars->targetBox;
        moveArgs->followUp = NULL;
        moveArgs->moveFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        frame->approachMoveResult = ((const MoveToObjectArgs *)pFrame->m_pNextVariables)->result;
        turnArgs->target = vars->targetBox;
        turnArgs->options.quickTurn = 0;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 8: {
        LookAtArgs *lookArgs = (LookAtArgs *)pFrame->m_pNextVariables;
        frame->statusFlags.b1 = ((const TurnToObjectArgs *)lookArgs)->result.b0;
        lookArgs->target = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile ScriptAnimationSegmentFrame *playback;
        frame->pickupKeyFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->pickupClip, eMeta_PICKUP);
        if (frame->pickupKeyFrame == -1) {
            frame->pickupKeyFrame = DefaultPickupKeyFrame;
        }
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->pickupClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = (f32)frame->pickupKeyFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile AttachItemArgs *attachArgs = (volatile AttachItemArgs *)pFrame->m_pNextVariables;
        attachArgs->actor = pSS->m_rThis;
        attachArgs->item = vars->targetBox;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile ScriptAnimationSegmentFrame *playback;
        frame->statusFlags.b0 = ((const AttachItemArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->hasTargetBox = 0;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->pickupClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)frame->pickupKeyFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Boxmover_CarryBoxState;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 13:
    case 20:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 14:
        ((LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 15: {
        volatile UpperBodyAnimArgs *ubArgs = (volatile UpperBodyAnimArgs *)pFrame->m_pNextVariables;
        ubArgs->clip = vars->idleGestureClip;
        ubArgs->options &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 16:
        ((LookAtArgs *)pFrame->m_pNextVariables)->target = vars->restingPlace;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 17: {
        volatile UpperBodyAnimArgs *ubArgs = (volatile UpperBodyAnimArgs *)pFrame->m_pNextVariables;
        ubArgs->clip = vars->idleGestureClip;
        ubArgs->options &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 18:
        ((LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 19:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Boxmover_PickUpBoxState;
        __ob_rt_call_state(pSS, pFrame, 20, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M01_M01_Boxmover_CheckCarryingBoxState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *target;
        u8 pad20[4];
    } BoxmoverStateChangeArgs;
    typedef char check_boxmover_s1_layout[(sizeof(void *) != 4 ||
                                              sizeof(BoxmoverStateChangeArgs) == 0x24)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(BoxmoverStateChangeArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(BoxmoverStateChangeArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            ((BoxmoverStateChangeArgs *)pFrame->m_pNextVariables)->target = &M01_M01_Boxmover_CarryBoxState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 2:;
        } else {
            ((BoxmoverStateChangeArgs *)pFrame->m_pNextVariables)->target = &M01_M01_Boxmover_PickUpBoxState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
        }
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M01_M01_Boxmover_ShouldReactToVisibleWeapon(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Boxmover_ShouldReactToVisibleWeapon_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Boxmover_ShouldReactToVisibleWeapon_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Boxmover_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Boxmover_Variables *pScriptVariables;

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
        pScriptVariables->idleGestureClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Grumble");
        pScriptVariables->barrellWalkForwardAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Barrell_WalkForward");
        pScriptVariables->barrellStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Barrell_Start");
        pScriptVariables->barrellStopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Barrell_Stop");
        pScriptVariables->carryClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Barrell_PutDown");
        pScriptVariables->pickupClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Barrell_PickUp");
        pScriptVariables->carryPose = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UB/UB_Hold_Crate");
        pScriptVariables->hasTargetBox = 0;
        pScriptVariables->boxCount = 0;
        pScriptVariables->boxIndex = -1;
        pScriptVariables->idleState = &M01_M01_Boxmover_CheckCarryingBoxState;
        pScriptVariables->boxCount = ScriptImports.Zlist__Getcount(pScriptVariables->boxList2);
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Boxmover_SwapBoxList_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Boxmover_AdvanceToNextBox(ScriptState *pSS) {

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Boxmover_AdvanceToNextBox_Frame *frame = (M01_M01_Boxmover_AdvanceToNextBox_Frame *)pFrame;
    M01_M01_Boxmover_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(LocalVarEntry));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->boxIndex < vars->boxCount - 1) {
            vars->boxIndex++;
        } else {
            vars->boxIndex = 0;
            __ob_rt_call(pSS, pFrame, 2, &M01_M01_Boxmover_SwapBoxList_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->result = ScriptImports.Zlist__Getref(vars->boxList2, vars->boxIndex);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Boxmover_GetCurrentBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Boxmover_GetCurrentBox_Frame *frame;
    M01_M01_Boxmover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Boxmover_GetCurrentBox_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = ScriptImports.Zlist__Getref(pScriptVariables->boxList, pScriptVariables->boxIndex);
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Boxmover_Imports(ScriptState *pSS) {
    M01_M01_Boxmover_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->boxList2, sizeof(pScriptVariables->boxList2));
    SF.Input(&pScriptVariables->firstBoxList, sizeof(pScriptVariables->firstBoxList));
    SF.Input(&pScriptVariables->secondBoxList, sizeof(pScriptVariables->secondBoxList));
    SF.Input(&pScriptVariables->secondDestination, sizeof(pScriptVariables->secondDestination));
    SF.Input(&pScriptVariables->firstDestination, sizeof(pScriptVariables->firstDestination));
}

f32 M01_M01_Boxmover_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Boxmover_root_enter_fc);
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

void M01_M01_Boxmover_StaticImports(ScriptState *pSS) {
}

void M01_M01_Boxmover_Initialize(void) {
}

f32 M01_M01_Boxmover_SwapBoxList(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Boxmover_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        if (variables->boxList != variables->secondBoxList) {
            variables->boxList = variables->secondBoxList;
            variables->pickupPoint = variables->secondDestination;
        } else {
            variables->boxList = variables->firstBoxList;
            variables->pickupPoint = variables->firstDestination;
        }
    }
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Boxmover_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Boxmover_UnpackStaticResources(ScriptState *pSS) {
}
