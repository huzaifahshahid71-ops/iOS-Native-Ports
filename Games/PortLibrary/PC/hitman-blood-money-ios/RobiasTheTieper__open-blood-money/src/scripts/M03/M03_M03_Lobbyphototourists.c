#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M03_M03_LOBBYPHOTOTOURISTS_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 photoFlags; \
        struct { \
            u8 firstAtPoint : 1; \
            u8 firstReady : 1; \
            u8 secondAtPoint : 1; \
            u8 secondReady : 1; \
            u8 moveCloser : 1; \
            u8 : 3; \
            s8 photoPointIndex; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF camera; \
    REF photographer; \
    REF touristA; \
    REF touristB; \
    REF importedRef2A4; \
    anim pointDirection; \
    anim holdPose; \
    anim enterPose; \
    anim leavePose; \
    anim sidestepLeft; \
    anim cameraAnim; \
    anim lookWatch; \
    anim smoking; \
    u8 unknown2B8[4]; \
    REF photoMarker; \
    REF spectatorPoints; \
    REF photoPoints;

typedef struct {
    M03_M03_LOBBYPHOTOTOURISTS_VARIABLES
} M03_M03_Lobbyphototourists_Variables;
typedef char check_m03_m03_lobbyphototourists_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_Variables) == 0x2c8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
} M03_M03_Lobbyphototourists_SidestepState_run_Frame;
typedef char check_m03_m03_lobbyphototourists_sidestepstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_SidestepState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lateralDistance;
    f32 x;
    f32 y;
    f32 z2;
    u8 unknown24[24];
    REF photoPoint;
    f32 x2;
    f32 y2;
    f32 z;
    u8 unknown4C[12];
} M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame;
typedef char check_m03_m03_lobbyphototourists_movetophotopoint_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Lobbyphototourists_root_enter_Frame;
typedef char check_m03_m03_lobbyphototourists_root_enter_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 unknown14;
    v3 unknown20;
    u8 unknown2C[4];
} M03_M03_Lobbyphototourists_PoseForPhotoState_run_Frame;
typedef char check_m03_m03_lobbyphototourists_poseforphotostate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_PoseForPhotoState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
    s32 messageData;
} M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Frame;
typedef char check_m03_m03_lobbyphototourists_walktophotomarkerstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
    REF photoPoint;
    u8 unknown30[4];
} M03_M03_Lobbyphototourists_PoseWithPartnerState_run_Frame;
typedef char check_m03_m03_lobbyphototourists_posewithpartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_PoseWithPartnerState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 ref;
    s32 moveResult;
    s32 messageData;
} M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Frame;
typedef char check_m03_m03_lobbyphototourists_coordinatetouristsstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Frame) == 0x20) ? 1 : -1];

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
    f32 timeoutTime;
    REF photoTarget;
} M03_M03_Lobbyphototourists_TakePhotoState_run_Frame;
typedef char check_m03_m03_lobbyphototourists_takephotostate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_TakePhotoState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 timeoutTime;
    REF photoSpot;
    u8 unknown1C[4];
} M03_M03_Lobbyphototourists_CallTouristsOverState_run_Frame;
typedef char check_m03_m03_lobbyphototourists_calltouristsoverstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_CallTouristsOverState_run_Frame) == 0x20) ? 1 : -1];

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
    s32 moveResult;
    REF selfRef;
    v3 facingDir;
    u8 unknown2C[12];
} M03_M03_Lobbyphototourists_IdleInLobbyState_run_Frame;
typedef char check_m03_m03_lobbyphototourists_idleinlobbystate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_IdleInLobbyState_run_Frame) == 0x38) ? 1 : -1];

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

const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_WaitForPhotoPositionState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_WaitForPhotoPositionState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_WaitForPhotoPositionState;
const STATECONTROLLER M03_M03_Lobbyphototourists_state2;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_TakePhotoState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_TakePhotoState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_TakePhotoState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_TakePhotoState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_CallTouristsOverState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_CallTouristsOverState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_CallTouristsOverState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_FirstPhotoSessionState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_FirstPhotoSessionState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_FirstPhotoSessionState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_IdleInLobbyState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_IdleInLobbyState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_SidestepState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_SidestepState;
const STATECONTROLLER M03_M03_Lobbyphototourists_state6;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_AfterPictureIdleState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_AfterPictureIdleState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_AfterPictureIdleState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseForPhotoState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseForPhotoState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseForPhotoState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_PoseForPhotoState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_WalkToPhotoMarkerState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_MoveToPhotoPoint_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_SecondPhotoSessionState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_SecondPhotoSessionState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_SecondPhotoSessionState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_IdleInLobbyGestureState;
const STATECONTROLLER M03_M03_Lobbyphototourists_state13;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_AfterPictureStandState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_AfterPictureStandState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_AfterPictureStandState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseWithPartnerState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseWithPartnerState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseWithPartnerState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_PoseWithPartnerState;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_CoordinateTouristsState_run_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_CoordinateTouristsState;
const STATECONTROLLER M03_M03_Lobbyphototourists_state1;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_ResetPhotoFlags_fc;
const STATECONTROLLER M03_M03_Lobbyphototourists_root;
f32 M03_M03_Lobbyphototourists_root_enter(ScriptState *pSS);
void M03_M03_Lobbyphototourists_Imports(ScriptState *pSS);
void M03_M03_Lobbyphototourists_on_evm10_meetinlobby(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Lobbyphototourists_WaitForPhotoPositionState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_WaitForPhotoPositionState_run(ScriptState *pSS);
void M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_atpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_readyforpicture(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_WaitForPhotoPositionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Lobbyphototourists_TakePhotoState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_TakePhotoState_destroy(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_TakePhotoState_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_CallTouristsOverState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_CallTouristsOverState_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_FirstPhotoSessionState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_FirstPhotoSessionState_run(ScriptState *pSS);
void M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Lobbyphototourists_IdleInLobbyState_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_SidestepState_run(ScriptState *pSS);
void M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Lobbyphototourists_AfterPictureIdleState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_AfterPictureIdleState_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_PoseForPhotoState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_PoseForPhotoState_destroy(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_PoseForPhotoState_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_MoveToPhotoPoint(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_SecondPhotoSessionState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_SecondPhotoSessionState_run(ScriptState *pSS);
void M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run(ScriptState *pSS);
void M03_M03_Lobbyphototourists_SecondPhotoSessionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Lobbyphototourists_AfterPictureStandState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_AfterPictureStandState_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_PoseWithPartnerState_enter(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_PoseWithPartnerState_destroy(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_PoseWithPartnerState_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_CoordinateTouristsState_run(ScriptState *pSS);
void M03_M03_Lobbyphototourists_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Lobbyphototourists_root_run(ScriptState *pSS);
f32 M03_M03_Lobbyphototourists_ResetPhotoFlags(ScriptState *pSS);
void M03_M03_Lobbyphototourists_StaticImports(ScriptState *pSS);
void M03_M03_Lobbyphototourists_Initialize(void);
void M03_M03_Lobbyphototourists_UnpackResources(ScriptState *pSS);
void M03_M03_Lobbyphototourists_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Lobbyphototourists_functions[] = {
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
static const STATECONTROLLER *const M03_M03_Lobbyphototourists_virtual_states[] = {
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
typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_Frame;
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_root_enter_fc = { M03_M03_Lobbyphototourists_root_enter, sizeof(M03_M03_Lobbyphototourists_root_enter_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_WaitForPhotoPositionState_enter_fc = { M03_M03_Lobbyphototourists_WaitForPhotoPositionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_WaitForPhotoPositionState_run_fc = { M03_M03_Lobbyphototourists_WaitForPhotoPositionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_TakePhotoState_enter_fc = { M03_M03_Lobbyphototourists_TakePhotoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_TakePhotoState_destroy_fc = { M03_M03_Lobbyphototourists_TakePhotoState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_TakePhotoState_run_fc = { M03_M03_Lobbyphototourists_TakePhotoState_run, sizeof(M03_M03_Lobbyphototourists_TakePhotoState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_TakePhotoState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_CallTouristsOverState_enter_fc = { M03_M03_Lobbyphototourists_CallTouristsOverState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_CallTouristsOverState_run_fc = { M03_M03_Lobbyphototourists_CallTouristsOverState_run, sizeof(M03_M03_Lobbyphototourists_CallTouristsOverState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_CallTouristsOverState_run_Frame, timeoutTime), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_FirstPhotoSessionState_enter_fc = { M03_M03_Lobbyphototourists_FirstPhotoSessionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_FirstPhotoSessionState_run_fc = { M03_M03_Lobbyphototourists_FirstPhotoSessionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_IdleInLobbyState_run_fc = { M03_M03_Lobbyphototourists_IdleInLobbyState_run, sizeof(M03_M03_Lobbyphototourists_IdleInLobbyState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_IdleInLobbyState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_SidestepState_run_fc = { M03_M03_Lobbyphototourists_SidestepState_run, sizeof(M03_M03_Lobbyphototourists_SidestepState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_SidestepState_run_Frame, direction), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_AfterPictureIdleState_enter_fc = { M03_M03_Lobbyphototourists_AfterPictureIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_AfterPictureIdleState_run_fc = { M03_M03_Lobbyphototourists_AfterPictureIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseForPhotoState_enter_fc = { M03_M03_Lobbyphototourists_PoseForPhotoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseForPhotoState_destroy_fc = { M03_M03_Lobbyphototourists_PoseForPhotoState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseForPhotoState_run_fc = { M03_M03_Lobbyphototourists_PoseForPhotoState_run, sizeof(M03_M03_Lobbyphototourists_PoseForPhotoState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_PoseForPhotoState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_fc = { M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run, sizeof(M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_MoveToPhotoPoint_fc = { M03_M03_Lobbyphototourists_MoveToPhotoPoint, sizeof(M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame, x), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_SecondPhotoSessionState_enter_fc = { M03_M03_Lobbyphototourists_SecondPhotoSessionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_SecondPhotoSessionState_run_fc = { M03_M03_Lobbyphototourists_SecondPhotoSessionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_fc = { M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run, sizeof(M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_AfterPictureStandState_enter_fc = { M03_M03_Lobbyphototourists_AfterPictureStandState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_AfterPictureStandState_run_fc = { M03_M03_Lobbyphototourists_AfterPictureStandState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseWithPartnerState_enter_fc = { M03_M03_Lobbyphototourists_PoseWithPartnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseWithPartnerState_destroy_fc = { M03_M03_Lobbyphototourists_PoseWithPartnerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_PoseWithPartnerState_run_fc = { M03_M03_Lobbyphototourists_PoseWithPartnerState_run, sizeof(M03_M03_Lobbyphototourists_PoseWithPartnerState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_PoseWithPartnerState_run_Frame, direction), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_CoordinateTouristsState_run_fc = { M03_M03_Lobbyphototourists_CoordinateTouristsState_run, sizeof(M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Frame), SC_LOCALS_SIZE(M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Frame, ref), 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_root_run_fc = { M03_M03_Lobbyphototourists_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Lobbyphototourists_ResetPhotoFlags_fc = { M03_M03_Lobbyphototourists_ResetPhotoFlags, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_root = { &M03_M03_Lobbyphototourists_root_run_fc, &M03_M03_Lobbyphototourists_root_enter_fc, 0, 0, M03_M03_Lobbyphototourists_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_WaitForPhotoPositionState = { &M03_M03_Lobbyphototourists_WaitForPhotoPositionState_run_fc, &M03_M03_Lobbyphototourists_WaitForPhotoPositionState_enter_fc, 0, M03_M03_Lobbyphototourists_WaitForPhotoPositionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state2, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_state2 = { &SuspendState_run_fc, 0, 0, M03_M03_Lobbyphototourists_WaitForPhotoPositionState_messages, M03_M03_Lobbyphototourists_functions, 3, 5, &M03_M03_Lobbyphototourists_state1, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_TakePhotoState = { &M03_M03_Lobbyphototourists_TakePhotoState_run_fc, &M03_M03_Lobbyphototourists_TakePhotoState_enter_fc, &M03_M03_Lobbyphototourists_TakePhotoState_destroy_fc, M03_M03_Lobbyphototourists_WaitForPhotoPositionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state2, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_CallTouristsOverState = { &M03_M03_Lobbyphototourists_CallTouristsOverState_run_fc, &M03_M03_Lobbyphototourists_CallTouristsOverState_enter_fc, 0, M03_M03_Lobbyphototourists_WaitForPhotoPositionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state2, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_FirstPhotoSessionState = { &M03_M03_Lobbyphototourists_FirstPhotoSessionState_run_fc, &M03_M03_Lobbyphototourists_FirstPhotoSessionState_enter_fc, 0, M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state6, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_IdleInLobbyState = { &M03_M03_Lobbyphototourists_IdleInLobbyState_run_fc, 0, 0, M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state6, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_SidestepState = { &M03_M03_Lobbyphototourists_SidestepState_run_fc, 0, 0, M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state6, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_state6 = { &SuspendState_run_fc, 0, 0, M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 3, 5, &M03_M03_Lobbyphototourists_state1, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_AfterPictureIdleState = { &M03_M03_Lobbyphototourists_AfterPictureIdleState_run_fc, &M03_M03_Lobbyphototourists_AfterPictureIdleState_enter_fc, 0, M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state6, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_PoseForPhotoState = { &M03_M03_Lobbyphototourists_PoseForPhotoState_run_fc, &M03_M03_Lobbyphototourists_PoseForPhotoState_enter_fc, &M03_M03_Lobbyphototourists_PoseForPhotoState_destroy_fc, M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state6, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_WalkToPhotoMarkerState = { &M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_fc, 0, 0, M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state6, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_SecondPhotoSessionState = { &M03_M03_Lobbyphototourists_SecondPhotoSessionState_run_fc, &M03_M03_Lobbyphototourists_SecondPhotoSessionState_enter_fc, 0, M03_M03_Lobbyphototourists_SecondPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state13, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_IdleInLobbyGestureState = { &M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_fc, 0, 0, M03_M03_Lobbyphototourists_SecondPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state13, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_state13 = { &SuspendState_run_fc, 0, 0, M03_M03_Lobbyphototourists_SecondPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 3, 5, &M03_M03_Lobbyphototourists_state1, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_AfterPictureStandState = { &M03_M03_Lobbyphototourists_AfterPictureStandState_run_fc, &M03_M03_Lobbyphototourists_AfterPictureStandState_enter_fc, 0, M03_M03_Lobbyphototourists_SecondPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state13, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_PoseWithPartnerState = { &M03_M03_Lobbyphototourists_PoseWithPartnerState_run_fc, &M03_M03_Lobbyphototourists_PoseWithPartnerState_enter_fc, &M03_M03_Lobbyphototourists_PoseWithPartnerState_destroy_fc, M03_M03_Lobbyphototourists_SecondPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state13, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_CoordinateTouristsState = { &M03_M03_Lobbyphototourists_CoordinateTouristsState_run_fc, 0, 0, M03_M03_Lobbyphototourists_SecondPhotoSessionState_messages, M03_M03_Lobbyphototourists_functions, 4, 5, &M03_M03_Lobbyphototourists_state13, 0 };
const STATECONTROLLER M03_M03_Lobbyphototourists_state1 = { &SuspendState_run_fc, 0, 0, 0, M03_M03_Lobbyphototourists_functions, 2, 5, &M03_M03_Lobbyphototourists_root, 0 };
static const SCRIPTIMPORT M03_M03_Lobbyphototourists_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Lobbyphototourists_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Lobbyphototourists = {
    "M03_M03_Lobbyphototourists",
    sizeof(M03_M03_Lobbyphototourists_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Lobbyphototourists_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Lobbyphototourists_virtual_states,
    M03_M03_Lobbyphototourists_ProcessMessage,
    M03_M03_Lobbyphototourists_Initialize,
    M03_M03_Lobbyphototourists_statics,
    M03_M03_Lobbyphototourists_Imports,
    M03_M03_Lobbyphototourists_StaticImports,
    M03_M03_Lobbyphototourists_UnpackResources,
    M03_M03_Lobbyphototourists_UnpackStaticResources,
    M03_M03_Lobbyphototourists_properties
};

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Lobbyphototourists_root_enter_Children;

f32 M03_M03_Lobbyphototourists_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 firstAtPoint : 1, firstReady : 1, secondAtPoint : 1, secondReady : 1, moveCloser : 1;
        u8 : 3;
    } __attribute__((aligned(4))) PhotoFlags;
    typedef enum { CameraHolder,
        PhotoParticipantRole,
        GroupPhotoParticipant } TouristPhotoRole;
    typedef struct {
        u32 actorFlags;
        u8 beforeState[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, idleState) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastVisualFlags)];
        const STATECONTROLLER *requestedState;
        u8 beforePerception[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, perception) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, approachSource)];
        ScriptPerception perception;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, civFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastPerception)];
        u32 civilianFlags;
        u8 beforePhotoFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, warnedDress)];
        union {
            PhotoFlags flags;
            struct {
                u8 reserved;
                s8 photoPointIndex;
            } index;
        } coordination;
        REF camera;
        REF photographer;
        REF groupPhotographer;
        u8 beforeClips[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, pointDirection) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, touristB)];
        anim pointDirection, holdPose, enterPose, leavePose, sidestepLeft, takePicture, lookWatch, smoking;
        TouristPhotoRole role;
        REF photoMarker, spectatorPoints, photoPoints;
    } PhotoTouristVariables;
    typedef char check_photo_variables[(sizeof(void *) != 4 || sizeof(PhotoTouristVariables) == 0x2c8) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 attached;
        REF actor, item;
    } AttachCameraArguments;
    enum { CameraAttached = 1,
        ActorFlag9 = 0x200,
        CivilianFlag2 = 0x4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PhotoTouristVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M03_M03_Lobbyphototourists_root_enter_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Lobbyphototourists_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->coordination.index.photoPointIndex = 0;
        variables->coordination.flags.secondAtPoint = 0;
        variables->coordination.flags.firstAtPoint = 0;
        variables->coordination.flags.secondReady = 0;
        variables->coordination.flags.firstReady = 0;
        variables->coordination.flags.moveCloser = 0;
        variables->enterPose = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02_Start");
        variables->holdPose = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02");
        variables->leavePose = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pose_02_Stop");
        variables->takePicture = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TakePicture");
        variables->pointDirection = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        variables->sidestepLeft = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk/Sidestep_Left");
        variables->lookWatch = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
        variables->smoking = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/UB_Smoking");
        variables->actorFlags |= ActorFlag9;
        variables->civilianFlags &= ~CivilianFlag2;
        variables->perception.level = eInterestlevel_Neutral;
        if (variables->camera != 0) {
            variables->role = CameraHolder;
            {
                Alllevels_Human_AttachItemToRightHand_Frame *args = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
                args->actor = pSS->m_rThis;
                args->item = variables->camera;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        }
        if (variables->groupPhotographer != 0) {
            variables->requestedState = &M03_M03_Lobbyphototourists_SecondPhotoSessionState;
            variables->role = GroupPhotoParticipant;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Lobbyphototourists_SecondPhotoSessionState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        variables->requestedState = &M03_M03_Lobbyphototourists_FirstPhotoSessionState;
        variables->role = PhotoParticipantRole;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Lobbyphototourists_FirstPhotoSessionState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3: {
        LocalVarEntry *pAttachmentFrame = pFrame->m_pNextVariables;
        M03_M03_Lobbyphototourists_root_enter_Frame *photo = (M03_M03_Lobbyphototourists_root_enter_Frame *)pFrame;
        photo->resultFlags = (photo->resultFlags & ~CameraAttached) |
            (((AttachCameraArguments *)pAttachmentFrame)->attached & CameraAttached);
        variables->requestedState = &M03_M03_Lobbyphototourists_WaitForPhotoPositionState;
        ((ScriptStateChangeArguments *)pAttachmentFrame)->target = &M03_M03_Lobbyphototourists_WaitForPhotoPositionState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 4:
    case 5:
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Lobbyphototourists_Imports(ScriptState *pSS) {
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->camera, sizeof(pScriptVariables->camera));
    SF.Input(&pScriptVariables->touristA, sizeof(pScriptVariables->touristA));
    SF.Input(&pScriptVariables->touristB, sizeof(pScriptVariables->touristB));
    SF.Input(&pScriptVariables->photographer, sizeof(pScriptVariables->photographer));
    SF.Input(&pScriptVariables->importedRef2A4, sizeof(pScriptVariables->importedRef2A4));
    SF.Input(&pScriptVariables->photoPoints, sizeof(pScriptVariables->photoPoints));
    SF.Input(&pScriptVariables->spectatorPoints, sizeof(pScriptVariables->spectatorPoints));
    SF.Input(&pScriptVariables->photoMarker, sizeof(pScriptVariables->photoMarker));
}

void M03_M03_Lobbyphototourists_on_evm10_meetinlobby(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 firstAtPoint : 1, firstReady : 1, secondAtPoint : 1, secondReady : 1, moveCloser : 1;
        u8 : 3;
    } __attribute__((aligned(4))) PhotoFlags;
    typedef enum { CameraHolder,
        PhotoParticipantRole,
        GroupPhotoParticipant } TouristPhotoRole;
    typedef struct {
        u32 actorFlags;
        u8 beforeState[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, idleState) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastVisualFlags)];
        const STATECONTROLLER *requestedState;
        u8 beforePerception[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, perception) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, approachSource)];
        ScriptPerception perception;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, civFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastPerception)];
        u32 civilianFlags;
        u8 beforePhotoFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, warnedDress)];
        union {
            PhotoFlags flags;
            struct {
                u8 reserved;
                s8 photoPointIndex;
            } index;
        } coordination;
        REF camera;
        REF photographer;
        REF groupPhotographer;
        u8 beforeClips[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, pointDirection) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, touristB)];
        anim pointDirection, holdPose, enterPose, leavePose, sidestepLeft, takePicture, lookWatch, smoking;
        TouristPhotoRole role;
        REF photoMarker, spectatorPoints, photoPoints;
    } PhotoTouristVariables;
    typedef char check_photo_variables[(sizeof(void *) != 4 || sizeof(PhotoTouristVariables) == 0x2c8) ? 1 : -1];
    const PhotoTouristVariables *variables = pSS->m_pScriptVariables;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (variables->perception.level == eInterestlevel_Neutral) {
        if (variables->role == GroupPhotoParticipant) {
            transition->target = &M03_M03_Lobbyphototourists_IdleInLobbyGestureState;
            __ob_rt_call_state(pSS, &transition->header, 8, &__ob_rt_change_state);
        } else if (variables->role == PhotoParticipantRole) {
            transition->target = &M03_M03_Lobbyphototourists_IdleInLobbyState;
            __ob_rt_call_state(pSS, &transition->header, 9, &__ob_rt_change_state);
        }
    }
    SF.Free(transition);
}

void M03_M03_Lobbyphototourists_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->event == 1) && (pScriptVariables->perception.level == eInterestlevel_Neutral)) {
        SF.SendScriptCommand(pScriptVariables->touristA, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        SF.SendScriptCommand(pScriptVariables->touristB, MSG_evm10_meetinlobby, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Lobbyphototourists_CallTouristsOverState;
        __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M03_M03_Lobbyphototourists_WaitForPhotoPositionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Lobbyphototourists_ResetPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_WaitForPhotoPositionState_run(ScriptState *pSS) {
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

void M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_atpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_atpoint_Payload *payload = pData;
    s32 touristIndex;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

    touristIndex = payload->touristIndex;
    pScriptVariables = pSS->m_pScriptVariables;
    if (touristIndex == 2) {
        pScriptVariables->secondAtPoint = 1;
        return;
    }
    if (touristIndex == 1) {
        pScriptVariables->firstAtPoint = 1;
    }
}

void M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->moveCloser = 1;
}

void M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_readyforpicture(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_readyforpicture_Payload *payload = pData;
    s32 touristIndex;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

    touristIndex = payload->touristIndex;
    pScriptVariables = pSS->m_pScriptVariables;
    if (touristIndex == 2) {
        pScriptVariables->secondReady = 1;
        return;
    }
    if (touristIndex == 1) {
        pScriptVariables->firstReady = 1;
    }
}

void M03_M03_Lobbyphototourists_WaitForPhotoPositionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_readyforpicture:
        M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_readyforpicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_movecloser(pSS, msg, pData);
        return;
    case MSG_evm10_atpoint:
        M03_M03_Lobbyphototourists_WaitForPhotoPositionState_on_evm10_atpoint(pSS, msg, pData);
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

f32 M03_M03_Lobbyphototourists_TakePhotoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->touristB;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_TakePhotoState_destroy(ScriptState *pSS) {
    typedef struct {
        u8 firstAtPoint : 1, firstReady : 1, secondAtPoint : 1, secondReady : 1, moveCloser : 1;
        u8 : 3;
    } __attribute__((aligned(4))) PhotoFlags;
    typedef enum { CameraHolder,
        PhotoParticipantRole,
        GroupPhotoParticipant } TouristPhotoRole;
    typedef struct {
        u32 actorFlags;
        u8 beforeState[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, idleState) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastVisualFlags)];
        const STATECONTROLLER *requestedState;
        u8 beforePerception[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, perception) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, approachSource)];
        ScriptPerception perception;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, civFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastPerception)];
        u32 civilianFlags;
        u8 beforePhotoFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, warnedDress)];
        union {
            PhotoFlags flags;
            struct {
                u8 reserved;
                s8 photoPointIndex;
            } index;
        } coordination;
        REF camera;
        REF photographer;
        REF groupPhotographer;
        u8 beforeClips[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, pointDirection) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, touristB)];
        anim pointDirection, holdPose, enterPose, leavePose, sidestepLeft, takePicture, lookWatch, smoking;
        TouristPhotoRole role;
        REF photoMarker, spectatorPoints, photoPoints;
    } PhotoTouristVariables;
    typedef char check_photo_variables[(sizeof(void *) != 4 || sizeof(PhotoTouristVariables) == 0x2c8) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF target;
    } LookAtArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PhotoTouristVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LookAtArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LookAtArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        ++variables->coordination.index.photoPointIndex;
        if (variables->coordination.index.photoPointIndex >= ScriptImports.Zlist__Getcount(variables->spectatorPoints)) {
            variables->coordination.index.photoPointIndex = 0;
        }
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Lobbyphototourists_TakePhotoState_run_Children;

f32 M03_M03_Lobbyphototourists_TakePhotoState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct LobbyTouristVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoFlags)];
        union {
            u32 rawFlags;
            struct {
                u8 flagsByte;
                s8 photoIndex;
            } fields;
        } photo;
        REF flashEffect;
        u8 pad_298[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, touristA) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photographer)];
        REF touristA;
        REF touristB;
        u8 pad_2A4[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, cameraAnim) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, importedRef2A4)];
        anim cameraAnim;
        u8 pad_2B4[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoPoints) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lookWatch)];
        REF photoTargetList;
    };
    struct TakePhotoFrame {
        LocalVarEntry header;
        volatile FlagBits8 photoFlags;
        u8 pad_15;
        volatile u16 flashFrame;
        volatile f32 timeoutTime;
        volatile REF photoTarget;
    };
    struct TurnToArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        uptr target;
    };
    struct SetStanceArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef struct {
        REF flashRef;
    } FlashMessage;
    typedef struct {
        u8 finished;
    } PictureDoneMessage;
    typedef char CheckLobbyTouristVars[sizeof(void *) != 4 || sizeof(struct LobbyTouristVars) == 0x2C8 ? 1 : -1];
    typedef char CheckTakePhotoFrame[sizeof(void *) != 4 || sizeof(struct TakePhotoFrame) == 0x20 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Lobbyphototourists_TakePhotoState_run_Children),
        FlagReadyA = 0x2,
        FlagReadyB = 0x8,
        FlagBothReady = FlagReadyA | FlagReadyB };

    FlashMessage flashMsg;
    PictureDoneMessage doneFirst, doneSecond;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct LobbyTouristVars *vars = (struct LobbyTouristVars *)pSS->m_pScriptVariables;
    struct TakePhotoFrame *frame = (struct TakePhotoFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct TurnToArgs *args;
        frame->photoTarget = ScriptImports.Zlist__Getref(vars->photoTargetList, vars->photo.fields.photoIndex);
        args = (volatile struct TurnToArgs *)pFrame->m_pNextVariables;
        args->target = frame->photoTarget;
        args->turnFlags.b0 = 0;
        ((struct TurnToArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->photoFlags.b0 = ((const struct TurnToArgs *)pFrame->m_pNextVariables)->finished.b0;
        SF.SendScriptCommand(vars->touristA, MSG_evm10_takepicture, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        SF.SendScriptCommand(vars->touristB, MSG_evm10_takepicture, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4: {
        volatile struct SetStanceArgs *args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->timeoutTime = ScriptImports.Engine__Gettime() + 10.0f;
    case 6:
    case 7:
    case 10:
wait_ready:
        if ((vars->photo.rawFlags & FlagBothReady) != FlagBothReady) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            pFrame->m_lFunctionIndex = 9;
            return 0.2f;
        }
    case 11:
        pFrame->m_lFunctionIndex = 12;
        return 2.2f;
    case 9:
        if (frame->timeoutTime < ScriptImports.Engine__Gettime()) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Lobbyphototourists_WaitForPhotoPositionState;
            __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto wait_ready;
    case 12: {
        volatile ScriptAnimationSegmentFrame *playback;
        frame->flashFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->cameraAnim, eMeta_PICKUP);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->cameraAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = (f32)(s16)frame->flashFrame;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 13:
        flashMsg.flashRef = vars->flashEffect;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m03_sendacticaterecursive, &flashMsg, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 14)) {
            return 0.0f;
        }
    case 14: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->cameraAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = (f32)(s16)frame->flashFrame;
        playback->to = -1.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 15: {
        volatile struct SetStanceArgs *args;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 16:
        pFrame->m_lFunctionIndex = 17;
        return 3.0f;
    case 17:
        frame->photoFlags.b1 = (vars->photo.fields.photoIndex == 0);
        doneFirst.finished = frame->photoFlags.b1;
        SF.SendScriptCommand(vars->touristA, MSG_evm10_picturedone, &doneFirst, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 18)) {
            return 0.0f;
        }
    case 18:
        doneSecond.finished = frame->photoFlags.b1;
        SF.SendScriptCommand(vars->touristB, MSG_evm10_picturedone, &doneSecond, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 19)) {
            return 0.0f;
        }
    case 19:
        if (frame->photoFlags.b1) {
            pFrame->m_lFunctionIndex = 20;
            return 5.0f;
        case 20:
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Lobbyphototourists_CallTouristsOverState;
            __ob_rt_call_state(pSS, pFrame, 21, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 21:;
        }
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Lobbyphototourists_WaitForPhotoPositionState;
        __ob_rt_call_state(pSS, pFrame, 22, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 22:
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

f32 M03_M03_Lobbyphototourists_CallTouristsOverState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Lobbyphototourists_ResetPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Lobbyphototourists_CallTouristsOverState_run_Children;

f32 M03_M03_Lobbyphototourists_CallTouristsOverState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { MoveResult_None = 0 } MoveResult;
    struct LobbyTouristVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoFlags)];
        union {
            u32 rawFlags;
            struct {
                u8 flagsByte;
                s8 photoIndex;
            } fields;
        } photo;
        u8 pad_294[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, touristA) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, camera)];
        REF touristA;
        REF touristB;
        u8 pad_2A4[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, pointDirection) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, importedRef2A4)];
        anim waveAnim;
        u8 pad_2AA[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, spectatorPoints) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, holdPose)];
        REF spotList;
    };
    struct CallOverFrame {
        LocalVarEntry header;
        volatile f32 timeoutTime;
        volatile REF photoSpot;
        MoveResult moveResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        MoveResult result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckLobbyTouristVars[sizeof(void *) != 4 || sizeof(struct LobbyTouristVars) == 0x2C4 ? 1 : -1];
    typedef char CheckCallOverFrame[sizeof(void *) != 4 || sizeof(struct CallOverFrame) == 0x20 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Lobbyphototourists_CallTouristsOverState_run_Children),
        FlagSpotReady = 0x5,
        FlagCloserReady = 0x10 };

    s32 spotIndex;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct LobbyTouristVars *vars = (struct LobbyTouristVars *)pSS->m_pScriptVariables;
    struct CallOverFrame *frame = (struct CallOverFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToArgs *args;
        frame->photoSpot = ScriptImports.Zlist__Getref(vars->spotList, vars->photo.fields.photoIndex);
        args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = frame->photoSpot;
        args->callback = NULL;
        args->moveFlags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((MoveResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        spotIndex = vars->photo.fields.photoIndex;
        SF.SendScriptCommand(vars->touristB, MSG_evm10_comesowecantakepicture, &spotIndex, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->waveAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->timeoutTime = ScriptImports.Engine__Gettime() + 60.0f;
    case 6:
    case 7:
    case 10:
wait_spot:
        if ((vars->photo.rawFlags & FlagSpotReady) != FlagSpotReady) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            pFrame->m_lFunctionIndex = 9;
            return 0.5f;
        }
    case 11:
        SF.SendScriptCommand(vars->touristB, MSG_evm10_movecloser, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
        SF.SendScriptCommand(vars->touristA, MSG_evm10_movecloser, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
    case 13:
        frame->timeoutTime = ScriptImports.Engine__Gettime() + 10.0f;
    case 14:
    case 15:
    case 18:
wait_closer:
        if (!(vars->photo.rawFlags & FlagCloserReady)) {
            if (__ob_rt_check_timeout(pSS, 16)) {
                return 0.0f;
            }
        case 16:
            pFrame->m_lFunctionIndex = 17;
            return 0.2f;
        }
    case 19:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Lobbyphototourists_TakePhotoState;
        __ob_rt_call_state(pSS, pFrame, 20, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 9:
        if (frame->timeoutTime < ScriptImports.Engine__Gettime()) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Lobbyphototourists_WaitForPhotoPositionState;
            __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto wait_spot;
    case 17:
        if (frame->timeoutTime < ScriptImports.Engine__Gettime()) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Lobbyphototourists_WaitForPhotoPositionState;
            __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto wait_closer;
    case 20:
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

f32 M03_M03_Lobbyphototourists_FirstPhotoSessionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Lobbyphototourists_ResetPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_FirstPhotoSessionState_run(ScriptState *pSS) {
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

void M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Lobbyphototourists_WalkToPhotoMarkerState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Lobbyphototourists_SidestepState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 firstPhotoPoint;
    } PictureDoneMessage;
    const PictureDoneMessage *done = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (done->firstPhotoPoint) {
        transition->target = &M03_M03_Lobbyphototourists_AfterPictureIdleState;
        __ob_rt_call_state(pSS, &transition->header, 6, &__ob_rt_change_state);
    } else {
        transition->target = &M03_M03_Lobbyphototourists_FirstPhotoSessionState;
        __ob_rt_call_state(pSS, &transition->header, 7, &__ob_rt_change_state);
    }
    SF.Free(transition);
}

void M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Lobbyphototourists_PoseForPhotoState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M03_M03_Lobbyphototourists_IdleInLobbyState_run_Children;

f32 M03_M03_Lobbyphototourists_IdleInLobbyState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct LobbyTouristVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, importedRef2A4)];
        REF idleSpot;
    };
    struct TouristIdleFrame {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad_15[3];
        volatile s32 moveResult;
        volatile REF selfRef;
        v3 facingDir;
        v3 selfPos;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct TurnDirArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        v3 direction;
    };
    struct IdleActionArgs {
        LocalVarEntry header;
        sptr mode;
    };
    typedef char CheckLobbyTouristVars[sizeof(void *) != 4 || sizeof(struct LobbyTouristVars) == 0x2A8 ? 1 : -1];
    typedef char CheckTouristIdleFrame[sizeof(void *) != 4 || sizeof(struct TouristIdleFrame) == 0x38 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Lobbyphototourists_IdleInLobbyState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct LobbyTouristVars *vars = (const struct LobbyTouristVars *)pSS->m_pScriptVariables;
    struct TouristIdleFrame *frame = (struct TouristIdleFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = vars->idleSpot;
        args->callback = NULL;
        args->moveFlags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((const struct MoveToArgs *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 7:
idle_loop:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (0.8f < ScriptImports.Engine__Random()) {
            frame->selfRef = pSS->m_rThis;
            ScriptImports.Zgeom__Getposdir(frame->selfRef, &frame->selfPos, &frame->facingDir);
            ScriptImports.Math__Vneg(&frame->facingDir);
            {
                volatile struct TurnDirArgs *args = (volatile struct TurnDirArgs *)pFrame->m_pNextVariables;
                args->direction = frame->facingDir;
                args->turnFlags.b0 = 0;
                ((struct TurnDirArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceDirection_fc);
            return SC_CONTINUE;
        }
        ((struct IdleActionArgs *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        frame->turnFlags.b0 = ((const struct TurnDirArgs *)pFrame->m_pNextVariables)->finished.b0;
        goto idle_loop;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M03_M03_Lobbyphototourists_SidestepState_run_Children;

f32 M03_M03_Lobbyphototourists_SidestepState_run(ScriptState *pSS) {
    v3 *direction;
    LocalVarEntry *pFrame;
    M03_M03_Lobbyphototourists_SidestepState_run_Frame *frame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Lobbyphototourists_SidestepState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Lobbyphototourists_SidestepState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Lobbyphototourists_SidestepState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = &frame->direction;
        ScriptImports.Zgeom__Getposdir(pScriptVariables->photoMarker, &frame->position, direction);
        ScriptImports.Math__Vneg(direction);
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        next->clip = pScriptVariables->sidestepLeft;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendScriptCommand(pScriptVariables->photographer, MSG_evm10_movecloser, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
        case 4:
        case 5:
        case 7:
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
        return 0.0f;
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

void M03_M03_Lobbyphototourists_FirstPhotoSessionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_comesowecantakepicture:
        M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_comesowecantakepicture(pSS, msg, pData);
        return;
    case MSG_evm10_picturedone:
        M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_picturedone(pSS, msg, pData);
        return;
    case MSG_evm10_takepicture:
        M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_takepicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M03_M03_Lobbyphototourists_FirstPhotoSessionState_on_evm10_movecloser(pSS, msg, pData);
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

f32 M03_M03_Lobbyphototourists_AfterPictureIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Lobbyphototourists_ResetPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_AfterPictureIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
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

f32 M03_M03_Lobbyphototourists_PoseForPhotoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->photographer;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_PoseForPhotoState_destroy(ScriptState *pSS) {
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

f32 M03_M03_Lobbyphototourists_PoseForPhotoState_run(ScriptState *pSS) {
    struct LobbyTouristVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photographer)];
        REF photographer;
        u8 pad_29C[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, holdPose) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, touristA)];
        anim poseLoopAnim;
        anim poseEnterAnim;
        anim poseExitAnim;
        u8 pad_2B0[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoMarker) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, sidestepLeft)];
        REF poseSpot;
    };
    typedef enum { PoseNotReady = 0,
        PoseReady = 1 } PoseReadyState;
    struct PoseFrame {
        LocalVarEntry header;
        v3 facingDir;
        v3 spotPos;
        PoseReadyState readyFlag;
    };
    struct PlayInterpAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 interpTime;
        f32 speed;
        s32 stateFlags;
        sptr flags1;
        anim clip;
        u8 pad_2E[2];
        v3 direction;
        v3 position;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct IdleActionArgs {
        LocalVarEntry header;
        s32 mode;
    };
    typedef char CheckLobbyTouristVars[sizeof(void *) != 4 || sizeof(struct LobbyTouristVars) == 0x2C0 ? 1 : -1];
    typedef char CheckPoseFrame[sizeof(void *) != 4 || sizeof(struct PoseFrame) == 0x30 ? 1 : -1];
    typedef char CheckPlayInterpAnimArgs[sizeof(void *) != 4 || sizeof(struct PlayInterpAnimArgs) == 0x48 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct LobbyTouristVars *vars = (const struct LobbyTouristVars *)pSS->m_pScriptVariables;
    struct PoseFrame *frame = (struct PoseFrame *)pFrame;
    volatile struct PoseFrame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile PoseReadyState readyMsg;
        ScriptImports.Zgeom__Getposdir(vars->poseSpot, &frame->spotPos, &frame->facingDir);
        ScriptImports.Math__Vneg(&frame->facingDir);
        frame->readyFlag = PoseReady;
        readyMsg = vframe->readyFlag;
        SF.SendScriptCommand(vars->photographer, MSG_evm10_readyforpicture, (void *)&readyMsg, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    }
    case 2: {
        volatile struct PlayInterpAnimArgs *args;
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, vars->poseEnterAnim, vars->poseSpot, &frame->spotPos);
        args = (volatile struct PlayInterpAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)args;
            vargs->clip = vars->poseEnterAnim;
            vargs->pos = *(const volatile v3 *)&frame->spotPos;
            vargs->dir = *(const volatile v3 *)&frame->facingDir;
            vargs->blendOut = 3.0f;
        }
        args->stateFlags = 0;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)args;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = 1;
        }
        args->flags1 = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = vars->poseLoopAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = vars->poseLoopAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = vars->poseLoopAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)args;
            vargs->clip = vars->poseExitAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M03_M03_Lobbyphototourists_ResetPhotoFlags_fc);
        return SC_CONTINUE;
    case 8:
    case 9:
    case 10:
    case 12:
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 13:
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Children;

f32 M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Frame *frame;
    volatile M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Lobbyphototourists_WalkToPhotoMarkerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M03_M03_Lobbyphototourists_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->photoMarker;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement((*(ScriptReference *)&pSS->m_rThis));
        vframe->messageData = 1;
        messageData = vframe->messageData;
        SF.SendScriptCommand(pScriptVariables->photographer, MSG_evm10_atpoint, &messageData, (*(ScriptReference *)&pSS->m_rThis));
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
        case 4:
        case 5:
        case 7:
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6: {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
        return 0.0f;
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

f32 M03_M03_Lobbyphototourists_MoveToPhotoPoint(ScriptState *pSS) {
    typedef struct {
        u8 firstAtPoint : 1, firstReady : 1, secondAtPoint : 1, secondReady : 1, moveCloser : 1;
        u8 : 3;
    } __attribute__((aligned(4))) PhotoFlags;
    typedef enum { CameraHolder,
        PhotoParticipantRole,
        GroupPhotoParticipant } TouristPhotoRole;
    typedef struct {
        u32 actorFlags;
        u8 beforeState[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, idleState) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastVisualFlags)];
        const STATECONTROLLER *requestedState;
        u8 beforePerception[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, perception) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, approachSource)];
        ScriptPerception perception;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, civFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastPerception)];
        u32 civilianFlags;
        u8 beforePhotoFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, warnedDress)];
        union {
            PhotoFlags flags;
            struct {
                u8 reserved;
                s8 photoPointIndex;
            } index;
        } coordination;
        REF camera;
        REF photographer;
        REF groupPhotographer;
        u8 beforeClips[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, pointDirection) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, touristB)];
        anim pointDirection, holdPose, enterPose, leavePose, sidestepLeft, takePicture, lookWatch, smoking;
        TouristPhotoRole role;
        REF photoMarker, spectatorPoints, photoPoints;
    } PhotoTouristVariables;
    typedef char check_photo_variables[(sizeof(void *) != 4 || sizeof(PhotoTouristVariables) == 0x2c8) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        f32 distance;
        v3 direction, position, displacedPosition;
        REF photoPoint;
        v3 lateralDirection, displacement;
    } PhotoPlacementFrame;
    typedef char check_photo_placement[(sizeof(void *) != 4 ||
                                           sizeof(PhotoPlacementFrame) == 0x58)
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const PhotoTouristVariables *variables = pSS->m_pScriptVariables;
    PhotoPlacementFrame *placement = (PhotoPlacementFrame *)pFrame;
    volatile M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame *livePlacement = (volatile M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        livePlacement->photoPoint = ScriptImports.Zlist__Getref(variables->photoPoints, variables->coordination.index.photoPointIndex);
        ScriptImports.Zgeom__Getposdir(livePlacement->photoPoint, &placement->position, &placement->direction);
        livePlacement->z = livePlacement->x;
        livePlacement->x2 = livePlacement->z2;
        livePlacement->y2 = livePlacement->y;
        livePlacement->z = -livePlacement->z;
        ScriptImports.Math__Vscalar(&placement->displacement, &placement->lateralDirection,
            livePlacement->lateralDistance);
        ScriptImports.Math__Vadd(&placement->displacedPosition, &placement->position, &placement->displacement);
        ScriptImports.Zgeom__Setposdir(variables->photoMarker, &placement->displacedPosition, &placement->direction);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_SecondPhotoSessionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Lobbyphototourists_ResetPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_SecondPhotoSessionState_run(ScriptState *pSS) {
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

void M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_comesowecantakepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm10_comesowecantakepicture_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->photoPointIndex = payload->pointIndex;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Lobbyphototourists_CoordinateTouristsState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_movecloser(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->lateralDistance = 60.5f;
    __ob_rt_call(pSS, &callFrame->header, 3, &M03_M03_Lobbyphototourists_MoveToPhotoPoint_fc);
    ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
    SF.Free(callFrame);
}

void M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_picturedone(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 firstPhotoPoint;
    } PictureDoneMessage;
    const PictureDoneMessage *done = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (done->firstPhotoPoint) {
        transition->target = &M03_M03_Lobbyphototourists_AfterPictureStandState;
        __ob_rt_call_state(pSS, &transition->header, 6, &__ob_rt_change_state);
    } else {
        transition->target = &M03_M03_Lobbyphototourists_SecondPhotoSessionState;
        __ob_rt_call_state(pSS, &transition->header, 7, &__ob_rt_change_state);
    }
    SF.Free(transition);
}

void M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_takepicture(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Lobbyphototourists_PoseWithPartnerState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_Children;

f32 M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct LobbyTouristVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, importedRef2A4)];
        REF idleSpot;
        u8 pad_2A8[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lookWatch) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, pointDirection)];
        anim idleGestureAnim;
    };

    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        REF target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayGestureArgs {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad_15;
        anim clip;
    };
    struct IdleActionArgs {
        LocalVarEntry header;
        s32 mode;
    };
    typedef char CheckLobbyTouristVars[sizeof(void *) != 4 || sizeof(struct LobbyTouristVars) == 0x2B8 ? 1 : -1];
    typedef char CheckTouristIdleFrame[sizeof(void *) != 4 || sizeof(M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_Frame) == 0x18 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct LobbyTouristVars *vars = (const struct LobbyTouristVars *)pSS->m_pScriptVariables;
    M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_Frame *frame = (M03_M03_Lobbyphototourists_IdleInLobbyGestureState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)args;
            vargs->target = vars->idleSpot;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
idle_loop:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (0.8f < ScriptImports.Engine__Random()) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 6:;
        } else {
            volatile struct PlayGestureArgs *args = (volatile struct PlayGestureArgs *)pFrame->m_pNextVariables;
            args->clip = vars->idleGestureAnim;
            ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 7:;
        }
        goto idle_loop;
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

void M03_M03_Lobbyphototourists_SecondPhotoSessionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_comesowecantakepicture:
        M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_comesowecantakepicture(pSS, msg, pData);
        return;
    case MSG_evm10_picturedone:
        M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_picturedone(pSS, msg, pData);
        return;
    case MSG_evm10_takepicture:
        M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_takepicture(pSS, msg, pData);
        return;
    case MSG_evm10_movecloser:
        M03_M03_Lobbyphototourists_SecondPhotoSessionState_on_evm10_movecloser(pSS, msg, pData);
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

f32 M03_M03_Lobbyphototourists_AfterPictureStandState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Lobbyphototourists_ResetPhotoFlags_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_AfterPictureStandState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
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

f32 M03_M03_Lobbyphototourists_PoseWithPartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->photographer;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Lobbyphototourists_PoseWithPartnerState_destroy(ScriptState *pSS) {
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

f32 M03_M03_Lobbyphototourists_PoseWithPartnerState_run(ScriptState *pSS) {
    typedef struct {
        u8 firstAtPoint : 1, firstReady : 1, secondAtPoint : 1, secondReady : 1, moveCloser : 1;
        u8 : 3;
    } __attribute__((aligned(4))) PhotoFlags;
    typedef enum { CameraHolder,
        PhotoParticipantRole,
        GroupPhotoParticipant } TouristPhotoRole;
    typedef struct {
        u32 actorFlags;
        u8 beforeState[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, idleState) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastVisualFlags)];
        const STATECONTROLLER *requestedState;
        u8 beforePerception[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, perception) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, approachSource)];
        ScriptPerception perception;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, civFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, lastPerception)];
        u32 civilianFlags;
        u8 beforePhotoFlags[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, photoFlags) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, warnedDress)];
        union {
            PhotoFlags flags;
            struct {
                u8 reserved;
                s8 photoPointIndex;
            } index;
        } coordination;
        REF camera;
        REF photographer;
        REF groupPhotographer;
        u8 beforeClips[SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, pointDirection) - SC_MEMBER_OFFSET(M03_M03_Lobbyphototourists_Variables, touristB)];
        anim pointDirection, holdPose, enterPose, leavePose, sidestepLeft, takePicture, lookWatch, smoking;
        TouristPhotoRole role;
        REF photoMarker, spectatorPoints, photoPoints;
    } PhotoTouristVariables;
    typedef char check_photo_variables[(sizeof(void *) != 4 || sizeof(PhotoTouristVariables) == 0x2c8) ? 1 : -1];
    typedef enum { SecondParticipant = 2 } PhotoParticipant;
    typedef struct {
        LocalVarEntry header;
        v3 direction, position;
        REF photoPoint;
        PhotoParticipant participant;
    } PhotoPoseFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end, landing, speed, start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction, position;
    } InterpolatedPoseArguments;
    enum { PosePlaybackMode = 1 };
    s32 message;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const PhotoTouristVariables *variables = pSS->m_pScriptVariables;
    PhotoPoseFrame *pose = (PhotoPoseFrame *)pFrame;
    volatile PhotoPoseFrame *livePose = (volatile PhotoPoseFrame *)pFrame;
    LocalVarEntry *allocated;
    v3 *direction;
    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *animation;
    u16 clip;
    REF sender;
    s32 resumeIndex;

resume:
    resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resumeIndex) {
    case 0:
        allocated = SF.Alloc(sizeof(InterpolatedPoseArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InterpolatedPoseArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        direction = &pose->direction;
        pose->photoPoint = ScriptImports.Zlist__Getref(variables->photoPoints, variables->coordination.index.photoPointIndex);
        ScriptImports.Zgeom__Getposdir(livePose->photoPoint, &pose->position, direction);
        ScriptImports.Math__Vneg(direction);
        pose->participant = SecondParticipant;
        message = livePose->participant;
        sender = pSS->m_rThis;
        SF.SendScriptCommand(variables->photographer, MSG_evm10_readyforpicture, &message, sender);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, variables->enterPose, livePose->photoPoint,
            &pose->position);
        animation = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        animation->clip = variables->enterPose;
        animation->pos = livePose->position;
        animation->dir = livePose->direction;
        animation->blendOut = 3.0f;
        animation->start = 0.0f;
        animation->blendIn = -1.0f;
        animation->blendInFrames = 1.0f;
        animation->flags = PosePlaybackMode;
        animation->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        clip = (u16)variables->holdPose;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PosePlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        clip = variables->holdPose;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PosePlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        clip = variables->holdPose;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PosePlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        clip = variables->leavePose;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PosePlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &M03_M03_Lobbyphototourists_ResetPhotoFlags_fc);
        return SC_CONTINUE;
    case 8:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
    case 9:
    case 10:
    case 12:
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 13:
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame M03_M03_Lobbyphototourists_MoveToPhotoPoint;
} M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Children;

f32 M03_M03_Lobbyphototourists_CoordinateTouristsState_run(ScriptState *pSS) {
    s32 messageData;
    s32 messageData2;
    LocalVarEntry *pFrame;
    M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Frame *frame;
    volatile M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Lobbyphototourists_CoordinateTouristsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->photoPoints, pScriptVariables->photoPointIndex);
        ((volatile M03_M03_Lobbyphototourists_MoveToPhotoPoint_Frame *)pFrame->m_pNextVariables)->lateralDistance = 90.5f;
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Lobbyphototourists_MoveToPhotoPoint_fc);
        return SC_CONTINUE;
    case 2:
        messageData = 0;
        SF.SendScriptCommand(pScriptVariables->touristA, MSG_evm10_comesowecantakepicture, &messageData, (*(ScriptReference *)&pSS->m_rThis));
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = vframe->ref;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 4:
        frame->moveResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement((*(ScriptReference *)&pSS->m_rThis));
        vframe->messageData = 2;
        messageData2 = vframe->messageData;
        SF.SendScriptCommand(pScriptVariables->photographer, MSG_evm10_atpoint, &messageData2, (*(ScriptReference *)&pSS->m_rThis));
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
    case 6:
    case 7:
    case 9:
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
        return 0.0f;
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

void M03_M03_Lobbyphototourists_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_meetinlobby:
        M03_M03_Lobbyphototourists_on_evm10_meetinlobby(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M03_M03_Lobbyphototourists_on_waypointnotify(pSS, msg, pData);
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

f32 M03_M03_Lobbyphototourists_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M03_M03_Lobbyphototourists_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Lobbyphototourists_root_enter_fc);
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

f32 M03_M03_Lobbyphototourists_ResetPhotoFlags(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Lobbyphototourists_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondAtPoint = 0;
        pScriptVariables->firstAtPoint = 0;
        pScriptVariables->secondReady = 0;
        pScriptVariables->firstReady = 0;
        pScriptVariables->moveCloser = 0;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Lobbyphototourists_StaticImports(ScriptState *pSS) {
}

void M03_M03_Lobbyphototourists_Initialize(void) {
}

void M03_M03_Lobbyphototourists_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Lobbyphototourists_UnpackStaticResources(ScriptState *pSS) {
}
