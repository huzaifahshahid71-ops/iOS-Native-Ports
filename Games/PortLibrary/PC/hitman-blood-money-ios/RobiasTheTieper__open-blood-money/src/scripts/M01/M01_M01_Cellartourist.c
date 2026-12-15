#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M01_M01_CELLARTOURIST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 transitionFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 flag290_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF cameraFlashTrigger; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state5NextState; \
    REF tourGuide; \
    REF photoTarget; \
    REF photoSpotWaypoint; \
    const STATECONTROLLER *state7NextState; \
    anim photoClip; \
    u8 unknown2AE[2];

typedef struct {
    M01_M01_CELLARTOURIST_VARIABLES
} M01_M01_Cellartourist_Variables;
typedef char check_m01_m01_cellartourist_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourist_Variables) == 0x2b0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad;
    u8 unknown16;
    u8 unknown17;
} M01_M01_Cellartourist_root_enter_Frame;
typedef char check_m01_m01_cellartourist_root_enter_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourist_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF pathFollower;
} M01_M01_Cellartourist_FollowPathState_run_Frame;
typedef char check_m01_m01_cellartourist_followpathstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourist_FollowPathState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 flashKeyFrame;
    f32 roll;
} M01_M01_Cellartourist_RemarkOnTourState_run_Frame;
typedef char check_m01_m01_cellartourist_remarkontourstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourist_RemarkOnTourState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M01_M01_Cellartourist_WalkToNextTourPointState_run_Frame;
typedef char check_m01_m01_cellartourist_walktonexttourpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourist_WalkToNextTourPointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    ScriptArgumentWord moveResult;
} M01_M01_Cellartourist_WalkToPhotoSpotState_run_Frame;
typedef char check_m01_m01_cellartourist_walktophotospotstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourist_WalkToPhotoSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnToFaceObjectResult;
    u8 unknown15[3];
    ScriptArgumentWord moveResult;
} M01_M01_Cellartourist_LookAtTargetWalkState_run_Frame;
typedef char check_m01_m01_cellartourist_lookattargetwalkstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourist_LookAtTargetWalkState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M01_M01_Cellartourist_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_InitializeFollowPath_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_root_run_fc;
const STATECONTROLLER M01_M01_Cellartourist_root;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_FollowPathState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_FollowPathState_run_fc;
const STATECONTROLLER M01_M01_Cellartourist_FollowPathState;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WaitForTourState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_RemarkOnTourState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_RemarkOnTourState_run_fc;
const STATECONTROLLER M01_M01_Cellartourist_RemarkOnTourState;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_TourState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_TourState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WalkToNextTourPointState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WalkToNextTourPointState_run_fc;
const STATECONTROLLER M01_M01_Cellartourist_WalkToNextTourPointState;
const STATECONTROLLER M01_M01_Cellartourist_TourState;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WalkToPhotoSpotState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WalkToPhotoSpotState_run_fc;
const STATECONTROLLER M01_M01_Cellartourist_WalkToPhotoSpotState;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_LookAtTargetWalkState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_LookAtTargetWalkState_run_fc;
const STATECONTROLLER M01_M01_Cellartourist_LookAtTargetWalkState;
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WaitForTourState_run_fc;
const STATECONTROLLER M01_M01_Cellartourist_WaitForTourState;
f32 M01_M01_Cellartourist_root_enter(ScriptState *pSS);
void M01_M01_Cellartourist_Imports(ScriptState *pSS);
void M01_M01_Cellartourist_on_m01_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellartourist_on_m01_waitfortour(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellartourist_InitializeFollowPath(ScriptState *pSS);
void M01_M01_Cellartourist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellartourist_root_run(ScriptState *pSS);
void M01_M01_Cellartourist_StaticImports(ScriptState *pSS);
void M01_M01_Cellartourist_Initialize(void);
f32 M01_M01_Cellartourist_FollowPathState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourist_FollowPathState_run(ScriptState *pSS);
f32 M01_M01_Cellartourist_WaitForTourState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourist_RemarkOnTourState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourist_RemarkOnTourState_run(ScriptState *pSS);
f32 M01_M01_Cellartourist_TourState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourist_TourState_destroy(ScriptState *pSS);
f32 M01_M01_Cellartourist_WalkToNextTourPointState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourist_WalkToNextTourPointState_run(ScriptState *pSS);
void M01_M01_Cellartourist_RemarkOnTourState_on_m01_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellartourist_RemarkOnTourState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellartourist_WalkToPhotoSpotState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourist_WalkToPhotoSpotState_run(ScriptState *pSS);
f32 M01_M01_Cellartourist_LookAtTargetWalkState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourist_LookAtTargetWalkState_run(ScriptState *pSS);
f32 M01_M01_Cellartourist_WaitForTourState_run(ScriptState *pSS);
void M01_M01_Cellartourist_UnpackResources(ScriptState *pSS);
void M01_M01_Cellartourist_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Cellartourist_functions[] = {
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
    &M01_M01_Cellartourist_InitializeFollowPath_fc,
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
static const STATECONTROLLER *const M01_M01_Cellartourist_virtual_states[] = {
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
const FUNCTIONCONTROLLER M01_M01_Cellartourist_root_enter_fc = { M01_M01_Cellartourist_root_enter, sizeof(M01_M01_Cellartourist_root_enter_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourist_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_InitializeFollowPath_fc = { M01_M01_Cellartourist_InitializeFollowPath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_root_run_fc = { M01_M01_Cellartourist_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_FollowPathState_enter_fc = { M01_M01_Cellartourist_FollowPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_FollowPathState_run_fc = { M01_M01_Cellartourist_FollowPathState_run, sizeof(M01_M01_Cellartourist_FollowPathState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourist_FollowPathState_run_Frame, pathFollower), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WaitForTourState_enter_fc = { M01_M01_Cellartourist_WaitForTourState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_RemarkOnTourState_enter_fc = { M01_M01_Cellartourist_RemarkOnTourState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_RemarkOnTourState_run_fc = { M01_M01_Cellartourist_RemarkOnTourState_run, sizeof(M01_M01_Cellartourist_RemarkOnTourState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourist_RemarkOnTourState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_TourState_enter_fc = { M01_M01_Cellartourist_TourState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_TourState_destroy_fc = { M01_M01_Cellartourist_TourState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WalkToNextTourPointState_enter_fc = { M01_M01_Cellartourist_WalkToNextTourPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WalkToNextTourPointState_run_fc = { M01_M01_Cellartourist_WalkToNextTourPointState_run, sizeof(M01_M01_Cellartourist_WalkToNextTourPointState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourist_WalkToNextTourPointState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WalkToPhotoSpotState_enter_fc = { M01_M01_Cellartourist_WalkToPhotoSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WalkToPhotoSpotState_run_fc = { M01_M01_Cellartourist_WalkToPhotoSpotState_run, sizeof(M01_M01_Cellartourist_WalkToPhotoSpotState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourist_WalkToPhotoSpotState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_LookAtTargetWalkState_enter_fc = { M01_M01_Cellartourist_LookAtTargetWalkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_LookAtTargetWalkState_run_fc = { M01_M01_Cellartourist_LookAtTargetWalkState_run, sizeof(M01_M01_Cellartourist_LookAtTargetWalkState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourist_LookAtTargetWalkState_run_Frame, turnToFaceObjectResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourist_WaitForTourState_run_fc = { M01_M01_Cellartourist_WaitForTourState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M01_M01_Cellartourist_root = { &M01_M01_Cellartourist_root_run_fc, &M01_M01_Cellartourist_root_enter_fc, 0, 0, M01_M01_Cellartourist_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M01_M01_Cellartourist_FollowPathState = { &M01_M01_Cellartourist_FollowPathState_run_fc, &M01_M01_Cellartourist_FollowPathState_enter_fc, 0, 0, M01_M01_Cellartourist_functions, 3, 5, &M01_M01_Cellartourist_WaitForTourState, 0 };
const STATECONTROLLER M01_M01_Cellartourist_RemarkOnTourState = { &M01_M01_Cellartourist_RemarkOnTourState_run_fc, &M01_M01_Cellartourist_RemarkOnTourState_enter_fc, 0, M01_M01_Cellartourist_RemarkOnTourState_messages, M01_M01_Cellartourist_functions, 4, 5, &M01_M01_Cellartourist_TourState, 0 };
const STATECONTROLLER M01_M01_Cellartourist_WalkToNextTourPointState = { &M01_M01_Cellartourist_WalkToNextTourPointState_run_fc, &M01_M01_Cellartourist_WalkToNextTourPointState_enter_fc, 0, M01_M01_Cellartourist_RemarkOnTourState_messages, M01_M01_Cellartourist_functions, 4, 5, &M01_M01_Cellartourist_TourState, 0 };
const STATECONTROLLER M01_M01_Cellartourist_TourState = { &SuspendState_run_fc, &M01_M01_Cellartourist_TourState_enter_fc, &M01_M01_Cellartourist_TourState_destroy_fc, M01_M01_Cellartourist_RemarkOnTourState_messages, M01_M01_Cellartourist_functions, 3, 5, &M01_M01_Cellartourist_WaitForTourState, 0 };
const STATECONTROLLER M01_M01_Cellartourist_WalkToPhotoSpotState = { &M01_M01_Cellartourist_WalkToPhotoSpotState_run_fc, &M01_M01_Cellartourist_WalkToPhotoSpotState_enter_fc, 0, M01_M01_Cellartourist_RemarkOnTourState_messages, M01_M01_Cellartourist_functions, 4, 5, &M01_M01_Cellartourist_TourState, 0 };
const STATECONTROLLER M01_M01_Cellartourist_LookAtTargetWalkState = { &M01_M01_Cellartourist_LookAtTargetWalkState_run_fc, &M01_M01_Cellartourist_LookAtTargetWalkState_enter_fc, 0, M01_M01_Cellartourist_RemarkOnTourState_messages, M01_M01_Cellartourist_functions, 4, 5, &M01_M01_Cellartourist_TourState, 0 };
const STATECONTROLLER M01_M01_Cellartourist_WaitForTourState = { &M01_M01_Cellartourist_WaitForTourState_run_fc, &M01_M01_Cellartourist_WaitForTourState_enter_fc, 0, 0, M01_M01_Cellartourist_functions, 2, 5, &M01_M01_Cellartourist_root, 0 };
static const SCRIPTIMPORT M01_M01_Cellartourist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Cellartourist_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Cellartourist = {
    "M01_M01_Cellartourist",
    sizeof(M01_M01_Cellartourist_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M01_M01_Cellartourist_root,
    &__ob_script_Alllevels_Civilian,
    M01_M01_Cellartourist_virtual_states,
    M01_M01_Cellartourist_ProcessMessage,
    M01_M01_Cellartourist_Initialize,
    M01_M01_Cellartourist_statics,
    M01_M01_Cellartourist_Imports,
    M01_M01_Cellartourist_StaticImports,
    M01_M01_Cellartourist_UnpackResources,
    M01_M01_Cellartourist_UnpackStaticResources,
    M01_M01_Cellartourist_properties
};

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M01_M01_Cellartourist_root_enter_Children;

f32 M01_M01_Cellartourist_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToRightHand_Frame *next;
    LocalVarEntry *pFrame;
    M01_M01_Cellartourist_root_enter_Frame *frame;
    LocalVarEntry *child;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellartourist_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cellartourist_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cellartourist_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag290_0 = 0;
        pScriptVariables->idleState = &M01_M01_Cellartourist_WaitForTourState;
        if (pScriptVariables->cameraFlashTrigger != 0) {
            next = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
            next->actor = pSS->m_rThis;
            next->item = pScriptVariables->cameraFlashTrigger;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->photoClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TakePicture");
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Cellartourist_Imports(ScriptState *pSS) {
    u8 importedValue;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag290_1 = importedValue;
    SF.Input(&pScriptVariables->photoTarget, sizeof(pScriptVariables->photoTarget));
    SF.Input(&pScriptVariables->state5NextState, sizeof(pScriptVariables->state5NextState));
    SF.Input(&pScriptVariables->photoSpotWaypoint, sizeof(pScriptVariables->photoSpotWaypoint));
    SF.Input(&pScriptVariables->tourGuide, sizeof(pScriptVariables->tourGuide));
    SF.Input(&pScriptVariables->cameraFlashTrigger, sizeof(pScriptVariables->cameraFlashTrigger));
}

void M01_M01_Cellartourist_on_m01_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforePerception[SC_MEMBER_OFFSET(M01_M01_Cellartourist_Variables, perception)];
        ScriptPerception perception;
        u8 beforeTourFlags[SC_MEMBER_OFFSET(M01_M01_Cellartourist_Variables, transitionFlags) - SC_MEMBER_OFFSET(M01_M01_Cellartourist_Variables, lastPerception)];
        u32 tourFlags;
        u8 beforeDestination[SC_MEMBER_OFFSET(M01_M01_Cellartourist_Variables, state7NextState) - SC_MEMBER_OFFSET(M01_M01_Cellartourist_Variables, cameraFlashTrigger)];
        uptr destination;
    } CellarTouristVariables;
    typedef char check_cellar_tourist_destination[(sizeof(void *) != 4 || sizeof(CellarTouristVariables) == 0x2AC) ? 1 : -1];
    enum { FollowTour = 1 << 1 };
    CellarTouristVariables *variables = pSS->m_pScriptVariables;
    const REF *tourPoint = pData;
    ScriptStateTransitionFrame *frame = SF.Alloc(sizeof(*frame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if ((variables->tourFlags & FollowTour) && (u32)variables->perception.level < eInterestlevel_Strange) {
        REF destination = *tourPoint;
        variables->destination = destination;
        LocalVarEntry *header = &frame->header;
        if (destination != 0) {
            const STATECONTROLLER *next = &M01_M01_Cellartourist_LookAtTargetWalkState;
            frame->target = next;
            __ob_rt_call_state(pSS, header, 4, &__ob_rt_change_state);
        } else {
            const STATECONTROLLER *next = &M01_M01_Cellartourist_WalkToNextTourPointState;
            frame->target = next;
            __ob_rt_call_state(pSS, header, 5, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M01_M01_Cellartourist_on_m01_waitfortour(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 transitionFlags;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    transitionFlags = pScriptVariables->transitionFlags;
    if (transitionFlags & 2) {
        pScriptVariables->transitionFlags = transitionFlags | 1;
    }
}

f32 M01_M01_Cellartourist_InitializeFollowPath(ScriptState *pSS) {
    typedef struct {
        u8 beforeTransitionFlags[SC_MEMBER_OFFSET(M01_M01_Cellartourist_Variables, transitionFlags)];
        volatile u32 transitionFlags;
    } TransitionVariables;
    enum { StateChangePending = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TransitionVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        u32 flags = variables->transitionFlags;
        if (flags & StateChangePending) {
            variables->transitionFlags = flags & ~StateChangePending;
            LocalVarEntry *child = ((volatile LocalVarEntry *)pFrame)->m_pNextVariables;
            ((ScriptStateTransitionFrame *)child)->target = &M01_M01_Cellartourist_WalkToPhotoSpotState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    }
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Cellartourist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_waitfortour:
        M01_M01_Cellartourist_on_m01_waitfortour(pSS, msg, pData);
        return;
    case MSG_m01_nexttourpoint:
        M01_M01_Cellartourist_on_m01_nexttourpoint(pSS, msg, pData);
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

f32 M01_M01_Cellartourist_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M01_M01_Cellartourist_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cellartourist_root_enter_fc);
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

void M01_M01_Cellartourist_StaticImports(ScriptState *pSS) {
}

void M01_M01_Cellartourist_Initialize(void) {
}

f32 M01_M01_Cellartourist_FollowPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cellartourist_FollowPathState;
        ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 2;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourist_FollowPathState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF pathFollower;
    } TouristState2Frame;
    typedef struct {
        LocalVarEntry header;
        sptr arg;
    } IdleWaitArgs;
    enum {
        BaseCallFrameSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame),
        SlotFollowPath = 3
    };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Cellartourist_Variables *vars = pSS->m_pScriptVariables;
    TouristState2Frame *frame = (TouristState2Frame *)pFrame;
    volatile TouristState2Frame *vframe = (volatile TouristState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, SlotFollowPath)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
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
        if (ScriptImports.Scene__Objecthascontroller(pSS->m_rThis, "PathFollower") != 0) {
            frame->pathFollower = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
            if (ScriptImports.Pathfollower__Ispathfollowervalid(vframe->pathFollower)) {
                vars->idleState = &Alllevels_Basefunc_FollowPathState;
            }
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, SlotFollowPath));
            return SC_CONTINUE;
        }
    case 2:
        ((IdleWaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M01_M01_Cellartourist_WaitForTourState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M01_M01_Cellartourist_WaitForTourState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourist_RemarkOnTourState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cellartourist_RemarkOnTourState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M01_M01_Cellartourist_RemarkOnTourState_run_Children;

f32 M01_M01_Cellartourist_RemarkOnTourState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad15[3];
        s32 flashKeyFrame;
        f32 roll;
    } TouristState4Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile u8 options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        sptr arg;
    } IdleWaitArgs;
    enum { CallFrameSize = sizeof(M01_M01_Cellartourist_RemarkOnTourState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cellartourist_Variables *vars = pSS->m_pScriptVariables;
    TouristState4Frame *frame = (TouristState4Frame *)pFrame;
    volatile TouristState4Frame *vframe = frame;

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
        if (vars->cameraFlashTrigger != 0) {
            volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
            turnArgs->target = vars->photoTarget;
            turnArgs->options &= (u8)~1;
            ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.9f) {
            if (vframe->roll < 0.4f && vars->cameraFlashTrigger != 0) {
                volatile ScriptAnimationSegmentFrame *playback;
                ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
                playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
                playback->clip = vars->photoClip;
                playback->mode = ANIMCON_StopMatching;
                playback->from = 0.0f;
                playback->to = (f32)vframe->flashKeyFrame;
                playback->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            }
            ((IdleWaitArgs *)pFrame->m_pNextVariables)->arg = 0;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        } else {
            if (vars->gender == 0) {
                frame->roll = ScriptImports.Engine__Random();
                if (vframe->roll < 0.5f) {
                    if (vframe->roll < 0.25f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M01/Oneliners/MaleCivilianRemarksOnTour/M01_MCROT_01CTM");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M01/Oneliners/MaleCivilianRemarksOnTour/M01_MCROT_02CTM");
                    }
                } else {
                    if (vframe->roll < 0.75f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M01/Oneliners/MaleCivilianRemarksOnTour/M01_MCROT_03CTM");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M01/Oneliners/FemaleCivilianRemarksOnTour/M01_FCROT_01CTM");
                    }
                }
            } else {
                frame->roll = ScriptImports.Engine__Random();
                if (vframe->roll < 0.5f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M01/Oneliners/FemaleCivilianRemarksOnTour/M01_FCROT_02CTF");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M01/Oneliners/FemaleCivilianRemarksOnTour/M01_FCROT_03CTF");
                }
            }
            ((IdleWaitArgs *)pFrame->m_pNextVariables)->arg = 0;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile ScriptAnimationSegmentFrame *playback;
        frame->turnFlags.b0 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        frame->flashKeyFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->photoClip, eMeta_PICKUP);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->photoClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = (f32)vframe->flashKeyFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        REF trigger = vars->cameraFlashTrigger;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(),
            MSG_m01_sendacticaterecursive, &trigger, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.3f;
    case 5: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->photoClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)vframe->flashKeyFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
    case 10:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        ((IdleWaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 7: {
        REF trigger = vars->cameraFlashTrigger;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(),
            MSG_m01_sendacticaterecursive, &trigger, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    }
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 0.3f;
    case 9: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->photoClip;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)vframe->flashKeyFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 11:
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

f32 M01_M01_Cellartourist_TourState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cellartourist_TourState;
        ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 2;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourist_TourState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourist_WalkToNextTourPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cellartourist_WalkToNextTourPointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cellartourist_WalkToNextTourPointState_run_Children;

f32 M01_M01_Cellartourist_WalkToNextTourPointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourist_WalkToNextTourPointState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellartourist_WalkToNextTourPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cellartourist_WalkToNextTourPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cellartourist_WalkToNextTourPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        timeoutSeconds = (2.0f * ScriptImports.Engine__Random()) + 1.0f;
        return timeoutSeconds;
    case 4: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state5NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M01_M01_Cellartourist_FollowPathState;
        frame->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        timeoutSeconds = 0.0f;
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

void M01_M01_Cellartourist_RemarkOnTourState_on_m01_nexttourpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeStopMode[SC_MEMBER_OFFSET(M01_M01_Cellartourist_Variables, state7NextState)];
        sptr stopMode;
    } TouristStopVariables;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *target;
        u8 pad20[4];
    } StateChangeArgs;
    typedef char check_tourist_stop_layout[(sizeof(void *) != 4 || (sizeof(TouristStopVariables) == 0x2AC && sizeof(StateChangeArgs) == 0x24)) ? 1 : -1];

    TouristStopVariables *vars = (TouristStopVariables *)pSS->m_pScriptVariables;
    StateChangeArgs *args = (StateChangeArgs *)SF.Alloc(sizeof(StateChangeArgs));
    s32 stopMode;

    if (args == NULL) {
        ZDebugBreak();
    }
    stopMode = *(const s32 *)pData;
    vars->stopMode = stopMode;
    if (stopMode != 0) {
        args->target = &M01_M01_Cellartourist_LookAtTargetWalkState;
        __ob_rt_call_state(pSS, &args->header, 3, &__ob_rt_change_state);
    } else {
        args->target = &M01_M01_Cellartourist_WalkToNextTourPointState;
        __ob_rt_call_state(pSS, &args->header, 4, &__ob_rt_change_state);
    }
    SF.Free(&args->header);
}

void M01_M01_Cellartourist_RemarkOnTourState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_nexttourpoint:
        M01_M01_Cellartourist_RemarkOnTourState_on_m01_nexttourpoint(pSS, msg, pData);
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

f32 M01_M01_Cellartourist_WalkToPhotoSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cellartourist_WalkToPhotoSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M01_M01_Cellartourist_WalkToPhotoSpotState_run_Children;

f32 M01_M01_Cellartourist_WalkToPhotoSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourist_WalkToPhotoSpotState_run_Frame *frame;
    volatile M01_M01_Cellartourist_WalkToPhotoSpotState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    volatile Alllevels_Human_TurnToFaceObject_Frame *next2;
    Alllevels_Human_TurnToFaceObject_Frame *next3;
    LocalVarEntry *child;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellartourist_WalkToPhotoSpotState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Cellartourist_WalkToPhotoSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cellartourist_WalkToPhotoSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cellartourist_WalkToPhotoSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->photoSpotWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, pScriptVariables->photoTarget);
        SF.SendCommand(pScriptVariables->tourGuide, MSG_m01_touristready, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
    case 4:
    case 5:
    case 8:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        next2 = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        next2->target = pScriptVariables->photoTarget;
        next2->quickTurnByte &= 0xFE;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 7:
        next3 = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)next3->frameFlags & 1);
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next3)->duration = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 9:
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

f32 M01_M01_Cellartourist_LookAtTargetWalkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Cellartourist_Variables *pScriptVariables;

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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M01_M01_Cellartourist_LookAtTargetWalkState;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cellartourist_LookAtTargetWalkState_run_Children;

f32 M01_M01_Cellartourist_LookAtTargetWalkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourist_LookAtTargetWalkState_run_Frame *frame;
    volatile M01_M01_Cellartourist_LookAtTargetWalkState_run_Frame *vframe;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    M01_M01_Cellartourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellartourist_LookAtTargetWalkState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Cellartourist_LookAtTargetWalkState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cellartourist_LookAtTargetWalkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cellartourist_LookAtTargetWalkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(volatile u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = (u16)Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = 5;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        timeoutSeconds = (2.0f * ScriptImports.Engine__Random()) + 1.0f;
        return timeoutSeconds;
    case 3:
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = (uptr)pScriptVariables->state7NextState;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->photoTarget;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        vframe->turnToFaceObjectResult = (vframe->turnToFaceObjectResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->photoTarget;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 6:
        SF.SendScriptCommand(pScriptVariables->photoTarget, MSG_m01_attourpoint, NULL, pSS->m_rThis);
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cellartourist_RemarkOnTourState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        timeoutSeconds = 0.0f;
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

f32 M01_M01_Cellartourist_WaitForTourState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *target;
        u8 pad20[4];
    } StateChangeArgs;
    enum { FlagTourStarted = 2 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cellartourist_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(StateChangeArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(StateChangeArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        if (vars->transitionFlags & FlagTourStarted) {
            ((StateChangeArgs *)pFrame->m_pNextVariables)->target = &M01_M01_Cellartourist_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
        } else {
            ((StateChangeArgs *)pFrame->m_pNextVariables)->target = &M01_M01_Cellartourist_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:;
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

void M01_M01_Cellartourist_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Cellartourist_UnpackStaticResources(ScriptState *pSS) {
}
