#include "openblood/decompiled.h"
#include "Alllevels/Armed.h"

#define M01_M01_MOVIESTARAGENT_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        s32 agentFlags; \
        struct { \
            u8 arrivedAtDrugLab : 1; \
            u8 donSonDead : 1; \
            u8 flag2A0_2 : 1; \
            u8 flag2A0_3 : 1; \
            u8 flag2A0_4 : 1; \
            u8 insideCheckArea : 1; \
            u8 : 2; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF target3; \
    REF son; \
    REF waypoint; \
    REF movieStar; \
    REF waitSpot; \
    anim doDrugsAnim; \
    anim meetSonAnim; \
    anim sedatedAnim; \
    anim lookWatchAnim;

typedef struct {
    M01_M01_MOVIESTARAGENT_VARIABLES
} M01_M01_Moviestaragent_Variables;
typedef char check_m01_m01_moviestaragent_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_Variables) == 0x2c0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run_Frame;
typedef char check_m01_m01_moviestaragent_advisemoviestardialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitUntil;
    s32 moveResult;
} M01_M01_Moviestaragent_WalkToWaitSpotState_run_Frame;
typedef char check_m01_m01_moviestaragent_walktowaitspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_WalkToWaitSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M01_M01_Moviestaragent_DoDrugsState_run_Frame;
typedef char check_m01_m01_moviestaragent_dodrugsstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_DoDrugsState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
} M01_M01_Moviestaragent_FollowMovieStarState_run_Frame;
typedef char check_m01_m01_moviestaragent_followmoviestarstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_FollowMovieStarState_run_Frame) == 0x1c) ? 1 : -1];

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
    u8 unknown18[4];
} M01_M01_Moviestaragent_WalkToMeetingPointState_run_Frame;
typedef char check_m01_m01_moviestaragent_walktomeetingpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_WalkToMeetingPointState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    u32 waypoint;
} M01_M01_Moviestaragent_MeetSonAnimationState_run_Frame;
typedef char check_m01_m01_moviestaragent_meetsonanimationstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_MeetSonAnimationState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playSpeechLineResult;
} M01_M01_Moviestaragent_ExcuseSelfState_run_Frame;
typedef char check_m01_m01_moviestaragent_excuseselfstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_ExcuseSelfState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run_Frame;
typedef char check_m01_m01_moviestaragent_meetdonchileansondialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const STATECONTROLLER Alllevels_Armed_root;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForIdleAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_CopyActorToReference_fc;
extern const STATECONTROLLER Alllevels_Human_UnconsciousState;
extern const STATECONTROLLER Alllevels_Human_ZombieState;
extern const STATECONTROLLER Alllevels_Human_RagdollWaitState;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M01_M01_Moviestaragent_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_root_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_root;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_state2_enter_fc;
const STATECONTROLLER M01_M01_Moviestaragent_state2;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_DoDrugsState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_DoDrugsState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_DoDrugsState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_FollowMovieStarState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_FollowMovieStarState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_FollowMovieStarState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_FollowMovieStarState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_state1_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_state1_run_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_StartWalkToWaitSpotState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WalkToMeetingPointState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WalkToMeetingPointState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_WalkToMeetingPointState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetSonAnimationState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetSonAnimationState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetSonAnimationState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_MeetSonAnimationState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_ExcuseSelfState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_ExcuseSelfState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_ExcuseSelfState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_MeetDonChileanSonDialogueState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_StartWalkToWaitSpotState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_StartWalkToWaitSpotState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_AdviseMovieStarDialogueState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_AdviseMovieStarDialogueState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WaitForDonSonState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WaitForDonSonState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_WaitForDonSonState;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WalkToWaitSpotState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WalkToWaitSpotState_run_fc;
const STATECONTROLLER M01_M01_Moviestaragent_WalkToWaitSpotState;
const STATECONTROLLER M01_M01_Moviestaragent_state1;
f32 M01_M01_Moviestaragent_root_enter(ScriptState *pSS);
void M01_M01_Moviestaragent_Imports(ScriptState *pSS);
void M01_M01_Moviestaragent_on_m01_arrivedatdruglab(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Moviestaragent_on_m01_donsondead(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Moviestaragent_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Moviestaragent_root_run(ScriptState *pSS);
void M01_M01_Moviestaragent_StaticImports(ScriptState *pSS);
void M01_M01_Moviestaragent_Initialize(void);
void M01_M01_Moviestaragent_UnpackResources(ScriptState *pSS);
void M01_M01_Moviestaragent_UnpackStaticResources(ScriptState *pSS);
f32 M01_M01_Moviestaragent_state2_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_DoDrugsState_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_DoDrugsState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_FollowMovieStarState_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_FollowMovieStarState_destroy(ScriptState *pSS);
f32 M01_M01_Moviestaragent_FollowMovieStarState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_state1_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_state1_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_StartWalkToWaitSpotState_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_WalkToMeetingPointState_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_WalkToMeetingPointState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_MeetSonAnimationState_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_MeetSonAnimationState_destroy(ScriptState *pSS);
void M01_M01_Moviestaragent_MeetSonAnimationState_on_m01_donsonnotready(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Moviestaragent_MeetSonAnimationState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Moviestaragent_MeetSonAnimationState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_ExcuseSelfState_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_ExcuseSelfState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_StartWalkToWaitSpotState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_AdviseMovieStarDialogueState_enter(ScriptState *pSS);
f32 M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_WaitForDonSonState_enter(ScriptState *pSS);
void M01_M01_Moviestaragent_WaitForDonSonState_on_m01_donsonready(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Moviestaragent_WaitForDonSonState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Moviestaragent_WaitForDonSonState_run(ScriptState *pSS);
f32 M01_M01_Moviestaragent_WalkToWaitSpotState_enter(ScriptState *pSS);
void M01_M01_Moviestaragent_WalkToWaitSpotState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Moviestaragent_WalkToWaitSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Moviestaragent_WalkToWaitSpotState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Moviestaragent_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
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
};
static const STATECONTROLLER *const M01_M01_Moviestaragent_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_root_enter_fc = { M01_M01_Moviestaragent_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_root_run_fc = { M01_M01_Moviestaragent_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_state2_enter_fc = { M01_M01_Moviestaragent_state2_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_DoDrugsState_enter_fc = { M01_M01_Moviestaragent_DoDrugsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_DoDrugsState_run_fc = { M01_M01_Moviestaragent_DoDrugsState_run, sizeof(M01_M01_Moviestaragent_DoDrugsState_run_Frame), SC_LOCALS_SIZE(M01_M01_Moviestaragent_DoDrugsState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_FollowMovieStarState_enter_fc = { M01_M01_Moviestaragent_FollowMovieStarState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_FollowMovieStarState_destroy_fc = { M01_M01_Moviestaragent_FollowMovieStarState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_FollowMovieStarState_run_fc = { M01_M01_Moviestaragent_FollowMovieStarState_run, sizeof(M01_M01_Moviestaragent_FollowMovieStarState_run_Frame), SC_LOCALS_SIZE(M01_M01_Moviestaragent_FollowMovieStarState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_state1_enter_fc = { M01_M01_Moviestaragent_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_state1_run_fc = { M01_M01_Moviestaragent_state1_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_StartWalkToWaitSpotState_enter_fc = { M01_M01_Moviestaragent_StartWalkToWaitSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WalkToMeetingPointState_enter_fc = { M01_M01_Moviestaragent_WalkToMeetingPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WalkToMeetingPointState_run_fc = { M01_M01_Moviestaragent_WalkToMeetingPointState_run, sizeof(M01_M01_Moviestaragent_WalkToMeetingPointState_run_Frame), SC_LOCALS_SIZE(M01_M01_Moviestaragent_WalkToMeetingPointState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetSonAnimationState_enter_fc = { M01_M01_Moviestaragent_MeetSonAnimationState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetSonAnimationState_destroy_fc = { M01_M01_Moviestaragent_MeetSonAnimationState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetSonAnimationState_run_fc = { M01_M01_Moviestaragent_MeetSonAnimationState_run, sizeof(M01_M01_Moviestaragent_MeetSonAnimationState_run_Frame), SC_LOCALS_SIZE(M01_M01_Moviestaragent_MeetSonAnimationState_run_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_ExcuseSelfState_enter_fc = { M01_M01_Moviestaragent_ExcuseSelfState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_ExcuseSelfState_run_fc = { M01_M01_Moviestaragent_ExcuseSelfState_run, sizeof(M01_M01_Moviestaragent_ExcuseSelfState_run_Frame), SC_LOCALS_SIZE(M01_M01_Moviestaragent_ExcuseSelfState_run_Frame, playSpeechLineResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_enter_fc = { M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run_fc = { M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run, sizeof(M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run_Frame), SC_LOCALS_SIZE(M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_StartWalkToWaitSpotState_run_fc = { M01_M01_Moviestaragent_StartWalkToWaitSpotState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_AdviseMovieStarDialogueState_enter_fc = { M01_M01_Moviestaragent_AdviseMovieStarDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run_fc = { M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run, sizeof(M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run_Frame), SC_LOCALS_SIZE(M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WaitForDonSonState_enter_fc = { M01_M01_Moviestaragent_WaitForDonSonState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WaitForDonSonState_run_fc = { M01_M01_Moviestaragent_WaitForDonSonState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WalkToWaitSpotState_enter_fc = { M01_M01_Moviestaragent_WalkToWaitSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Moviestaragent_WalkToWaitSpotState_run_fc = { M01_M01_Moviestaragent_WalkToWaitSpotState_run, sizeof(M01_M01_Moviestaragent_WalkToWaitSpotState_run_Frame), SC_LOCALS_SIZE(M01_M01_Moviestaragent_WalkToWaitSpotState_run_Frame, waitUntil), 0 };
const STATECONTROLLER M01_M01_Moviestaragent_root = { &M01_M01_Moviestaragent_root_run_fc, &M01_M01_Moviestaragent_root_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_state2 = { &SuspendState_run_fc, &M01_M01_Moviestaragent_state2_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 3, 6, &M01_M01_Moviestaragent_state1, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_DoDrugsState = { &M01_M01_Moviestaragent_DoDrugsState_run_fc, &M01_M01_Moviestaragent_DoDrugsState_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_state2, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_FollowMovieStarState = { &M01_M01_Moviestaragent_FollowMovieStarState_run_fc, &M01_M01_Moviestaragent_FollowMovieStarState_enter_fc, &M01_M01_Moviestaragent_FollowMovieStarState_destroy_fc, 0, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_state2, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_WalkToMeetingPointState = { &M01_M01_Moviestaragent_WalkToMeetingPointState_run_fc, &M01_M01_Moviestaragent_WalkToMeetingPointState_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_StartWalkToWaitSpotState, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_MeetSonAnimationState = { &M01_M01_Moviestaragent_MeetSonAnimationState_run_fc, &M01_M01_Moviestaragent_MeetSonAnimationState_enter_fc, &M01_M01_Moviestaragent_MeetSonAnimationState_destroy_fc, M01_M01_Moviestaragent_MeetSonAnimationState_messages, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_StartWalkToWaitSpotState, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_ExcuseSelfState = { &M01_M01_Moviestaragent_ExcuseSelfState_run_fc, &M01_M01_Moviestaragent_ExcuseSelfState_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_StartWalkToWaitSpotState, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_MeetDonChileanSonDialogueState = { &M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run_fc, &M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_StartWalkToWaitSpotState, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_StartWalkToWaitSpotState = { &M01_M01_Moviestaragent_StartWalkToWaitSpotState_run_fc, &M01_M01_Moviestaragent_StartWalkToWaitSpotState_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 3, 6, &M01_M01_Moviestaragent_state1, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_AdviseMovieStarDialogueState = { &M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run_fc, &M01_M01_Moviestaragent_AdviseMovieStarDialogueState_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_StartWalkToWaitSpotState, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_WaitForDonSonState = { &M01_M01_Moviestaragent_WaitForDonSonState_run_fc, &M01_M01_Moviestaragent_WaitForDonSonState_enter_fc, 0, M01_M01_Moviestaragent_WaitForDonSonState_messages, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_StartWalkToWaitSpotState, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_WalkToWaitSpotState = { &M01_M01_Moviestaragent_WalkToWaitSpotState_run_fc, &M01_M01_Moviestaragent_WalkToWaitSpotState_enter_fc, 0, M01_M01_Moviestaragent_WalkToWaitSpotState_messages, M01_M01_Moviestaragent_functions, 4, 6, &M01_M01_Moviestaragent_StartWalkToWaitSpotState, 0 };
const STATECONTROLLER M01_M01_Moviestaragent_state1 = { &M01_M01_Moviestaragent_state1_run_fc, &M01_M01_Moviestaragent_state1_enter_fc, 0, 0, M01_M01_Moviestaragent_functions, 2, 6, &M01_M01_Moviestaragent_root, 0 };
static const SCRIPTIMPORT M01_M01_Moviestaragent_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Moviestaragent_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 waitUntil;
    u8 unknown4[56];
} M01_M01_Moviestaragent_WaitForDonSonState_Variables;
typedef char check_m01_m01_moviestaragent_waitfordonsonstate_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Moviestaragent_WaitForDonSonState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M01_M01_Moviestaragent_WaitForDonSonState_Variables waitForDonSonState;
    Alllevels_Armed_StateVariables inherited;
} M01_M01_Moviestaragent_StateVariables;

const SCRIPTCREATOR __ob_script_M01_M01_Moviestaragent = {
    "M01_M01_Moviestaragent",
    sizeof(M01_M01_Moviestaragent_Variables),
    sizeof(M01_M01_Moviestaragent_StateVariables),
    &M01_M01_Moviestaragent_root,
    &__ob_script_Alllevels_Armed,
    M01_M01_Moviestaragent_virtual_states,
    M01_M01_Moviestaragent_ProcessMessage,
    M01_M01_Moviestaragent_Initialize,
    M01_M01_Moviestaragent_statics,
    M01_M01_Moviestaragent_Imports,
    M01_M01_Moviestaragent_StaticImports,
    M01_M01_Moviestaragent_UnpackResources,
    M01_M01_Moviestaragent_UnpackStaticResources,
    M01_M01_Moviestaragent_properties
};


f32 M01_M01_Moviestaragent_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->insideCheckArea = 0;
        pScriptVariables->flag2A0_2 = 0;
        pScriptVariables->flag2A0_4 = 0;
        pScriptVariables->arrivedAtDrugLab = 0;
        pScriptVariables->flag2A0_3 = 0;
        pScriptVariables->donSonDead = 0;
        pScriptVariables->meetSonAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Meet_Son");
        pScriptVariables->doDrugsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Do_Drugs");
        pScriptVariables->sedatedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Sedated");
        pScriptVariables->lookWatchAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
        pScriptVariables->idleState = &M01_M01_Moviestaragent_state1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Moviestaragent_Imports(ScriptState *pSS) {
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->movieStar, sizeof(pScriptVariables->movieStar));
    SF.Input(&pScriptVariables->son, sizeof(pScriptVariables->son));
    SF.Input(&pScriptVariables->waypoint, sizeof(pScriptVariables->waypoint));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->waitSpot, sizeof(pScriptVariables->waitSpot));
}

void M01_M01_Moviestaragent_on_m01_arrivedatdruglab(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->arrivedAtDrugLab = 1;
}

void M01_M01_Moviestaragent_on_m01_donsondead(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->donSonDead = 1;
}

void M01_M01_Moviestaragent_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_arrivedatdruglab:
        M01_M01_Moviestaragent_on_m01_arrivedatdruglab(pSS, MSG_m01_arrivedatdruglab, pData);
        return;
    case MSG_m01_donsondead:
        M01_M01_Moviestaragent_on_m01_donsondead(pSS, MSG_m01_donsondead, pData);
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

f32 M01_M01_Moviestaragent_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Moviestaragent_root_enter_fc);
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

void M01_M01_Moviestaragent_StaticImports(ScriptState *pSS) {
}

void M01_M01_Moviestaragent_Initialize(void) {
}

void M01_M01_Moviestaragent_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Moviestaragent_UnpackStaticResources(ScriptState *pSS) {
}

f32 M01_M01_Moviestaragent_state2_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Moviestaragent_state2;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Moviestaragent_DoDrugsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Moviestaragent_DoDrugsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M01_M01_Moviestaragent_DoDrugsState_run_Children;

f32 M01_M01_Moviestaragent_DoDrugsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M01_M01_Moviestaragent_DoDrugsState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M01_M01_Moviestaragent_DoDrugsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Moviestaragent_DoDrugsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Moviestaragent_DoDrugsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
walk_to_drug_use_spot:
        {
            const M01_M01_Moviestaragent_Variables *variables = pScriptVariables;
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            arguments->target = variables->target3;
            arguments->followUp = NULL;
            arguments->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 1:
        goto walk_to_drug_use_spot;
    case 2:
        vframe->walkToWaypointResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 8:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        animationClip = pScriptVariables->doDrugsAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        animationClip = pScriptVariables->sedatedAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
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

f32 M01_M01_Moviestaragent_FollowMovieStarState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M01_M01_Moviestaragent_FollowMovieStarState;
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

f32 M01_M01_Moviestaragent_FollowMovieStarState_destroy(ScriptState *pSS) {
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToOffsetFromObject_Frame Alllevels_Basefunc_WalkToOffsetFromObject;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Moviestaragent_FollowMovieStarState_run_Children;

f32 M01_M01_Moviestaragent_FollowMovieStarState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M01_M01_Moviestaragent_Variables, agentFlags)];
        ScriptFlagWord agentFlags;
        u8 pad2A4[SC_MEMBER_OFFSET(M01_M01_Moviestaragent_Variables, son) - SC_MEMBER_OFFSET(M01_M01_Moviestaragent_Variables, target3)];
        REF son;
        REF drugLabSpot;
    } MovieStarAgentVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum { AgentMoveNone } AgentMoveResult;
    typedef struct {
        LocalVarEntry header;
        AgentMoveResult moveResult;
        AgentMoveResult followResult;
    } AgentState4Frame;
    typedef struct {
        LocalVarEntry header;
        AgentMoveResult moveResult;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        AgentMoveResult result;
        f32 minDist;
        SC_POINTER_TYPED_WORD(const FUNCTIONCONTROLLER *)callback;
        f32 maxDist;
        uptr target;
        sptr extra;
    } FollowTargetArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef char check_msa_s4_layout[(sizeof(void *) != 4 || (sizeof(MovieStarAgentVariables) == 0x2B0 && sizeof(AgentState4Frame) == 0x1C && sizeof(MoveArguments) == 0x24 && sizeof(FollowTargetArguments) == 0x2C && sizeof(PlayAnimArguments) == 0x1C)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M01_M01_Moviestaragent_FollowMovieStarState_run_Children),
        LoopAnimation = 5,
        StopFollowMask = 3 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const MovieStarAgentVariables *vars = (const MovieStarAgentVariables *)pSS->m_pScriptVariables;
    AgentState4Frame *frame = (AgentState4Frame *)pFrame;
    volatile AgentState4Frame *vframe = frame;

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
        if (vars->agentFlags.bits.b1) {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->drugLabSpot;
            move->callback = NULL;
            move->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
    case 4:
    case 5:
    case 9:
        if (!(vars->agentFlags.signedWord & StopFollowMask)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6: {
            volatile FollowTargetArguments *follow;
            ScriptImports.Zactor__Dontstop(pSS->m_rThis, 1);
            follow = (volatile FollowTargetArguments *)pFrame->m_pNextVariables;
            follow->target = vars->son;
            follow->minDist = 50.0f;
            follow->callback = 0;
            follow->maxDist = 50.0f;
            follow->extra = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToOffsetFromObject_fc);
            return SC_CONTINUE;
        }
        }
    case 10:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Moviestaragent_DoDrugsState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2: {
        ScriptStateTransitionFrame *trans = (ScriptStateTransitionFrame *)pFrame->m_pNextVariables;
        AgentMoveResult res = ((AgentMoveResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)trans)->result);
        trans->target = &M01_M01_Moviestaragent_WaitForDonSonState;
        vframe->moveResult = res;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 7:
        frame->followResult = ((AgentMoveResult)((Alllevels_Basefunc_WalkToOffsetFromObject_Frame *)pFrame->m_pNextVariables)->result);
        ScriptImports.Zactor__Dontstop(pSS->m_rThis, 0);
        {
            volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->mode = LoopAnimation;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 1.5f;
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

f32 M01_M01_Moviestaragent_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Moviestaragent_state1_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Moviestaragent_StartWalkToWaitSpotState;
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

f32 M01_M01_Moviestaragent_StartWalkToWaitSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Moviestaragent_StartWalkToWaitSpotState;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Moviestaragent_WalkToMeetingPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Moviestaragent_WalkToMeetingPointState;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Moviestaragent_WalkToMeetingPointState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        volatile ScriptArgumentWord moveResult;
    } WaypointFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
        u8 walkLocals[0x10];
    } WalkArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quick : 1;
        u8 : 7;
        f32 tolerance;
        REF waypoint;
    } FaceArguments;
    typedef char check_waypoint_frame[(sizeof(void *) != 4 || sizeof(WaypointFrame) == 0x1C) ? 1 : -1];
    typedef char check_walk_arguments[(sizeof(void *) != 4 || sizeof(WalkArguments) == 0x34) ? 1 : -1];
    typedef char check_face_arguments[(sizeof(void *) != 4 || sizeof(FaceArguments) == 0x20) ? 1 : -1];
    enum { FaceWaypointSlot = 50 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Moviestaragent_Variables *variables = pSS->m_pScriptVariables;
    WaypointFrame *frame = (WaypointFrame *)pFrame;
    volatile WaypointFrame *vframe = (volatile WaypointFrame *)pFrame;
    u16 frameSize = sizeof(WalkArguments);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 faceSize = SC_VIRTUAL_FUNCTION(pSS, FaceWaypointSlot)->m_lInputSize;
        LocalVarEntry *child;
        if (frameSize < faceSize) {
            frameSize = faceSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
        args->waypoint = variables->waypoint;
        args->followUp = NULL;
        args->faceWaypoint = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        volatile FaceArguments *face = (volatile FaceArguments *)child;
        frame->moveResult = ((const WalkArguments *)child)->result;
        face->waypoint = variables->waypoint;
        face->quick = 0;
        ((FaceArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, FaceWaypointSlot));
        return SC_CONTINUE;
    }
    case 3:
        vframe->turned =
            ((const FaceArguments *)pFrame->m_pNextVariables)->turned;
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
            &M01_M01_Moviestaragent_WaitForDonSonState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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

f32 M01_M01_Moviestaragent_MeetSonAnimationState_enter(ScriptState *pSS) {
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
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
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

f32 M01_M01_Moviestaragent_MeetSonAnimationState_destroy(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord baseFlags;
        u8 beforeAgentFlags[SC_MEMBER_OFFSET(M01_M01_Moviestaragent_Variables, agentFlags) - SC_MEMBER_OFFSET(M01_M01_Moviestaragent_Variables, lastVisualFlags)];
        ScriptFlagWord agentFlags;
        u8 pad2A4[SC_MEMBER_OFFSET(M01_M01_Moviestaragent_Variables, son) - SC_MEMBER_OFFSET(M01_M01_Moviestaragent_Variables, target3)];
        REF son;
    } MovieStarAgentVariables;
    enum { NotifySonAbortMsg = MSG_m01_agentnotreadytomeetdonson };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    MovieStarAgentVariables *vars = (MovieStarAgentVariables *)pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!vars->agentFlags.bits.b3) {
            SF.SendScriptCommand(vars->son, NotifySonAbortMsg, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Moviestaragent_WaitForDonSonState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        vars->baseFlags.bits.b1 = 0;
        vars->baseFlags.bits.b2 = 0;
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Moviestaragent_MeetSonAnimationState_on_m01_donsonnotready(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Moviestaragent_WaitForDonSonState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Moviestaragent_MeetSonAnimationState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_donsonnotready:
        M01_M01_Moviestaragent_MeetSonAnimationState_on_m01_donsonnotready(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Moviestaragent_MeetSonAnimationState_run_Children;

f32 M01_M01_Moviestaragent_MeetSonAnimationState_run(ScriptState *pSS) {
    LocalVarEntry *direction;
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_MeetSonAnimationState_run_Frame *frame;
    const volatile M01_M01_Moviestaragent_MeetSonAnimationState_run_Frame *vframe;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *child;
    v3 *position;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Moviestaragent_MeetSonAnimationState_run_Frame *)pFrame;
    vframe = (const volatile M01_M01_Moviestaragent_MeetSonAnimationState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Moviestaragent_MeetSonAnimationState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Moviestaragent_MeetSonAnimationState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        position = (v3 *)&frame->positionX;
        pScriptVariables->flags |= 6;
        direction = (LocalVarEntry *)&frame->directionX;
        frame->waypoint = pScriptVariables->waypoint;
        ScriptImports.Zgeom__Getposdir(vframe->waypoint, position, (v3 *)direction);
        ScriptImports.Math__Vneg((v3 *)direction);
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, pScriptVariables->meetSonAnim, pScriptVariables->waypoint, position);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 0.0f);
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = pScriptVariables->meetSonAnim;
        *(volatile s32 *)&next->pos.x = vframe->positionX;
        *(volatile s32 *)&next->pos.y = vframe->positionY;
        *(volatile s32 *)&next->pos.z = vframe->positionZ;
        *(volatile s32 *)&next->dir.x = vframe->directionX;
        *(volatile s32 *)&next->dir.y = vframe->directionY;
        *(volatile s32 *)&next->dir.z = vframe->directionZ;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
            vargs->blendOut = 3.0f;
            vargs->start = 0.0f;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = 1;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag2A0_3 = 1;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Moviestaragent_MeetDonChileanSonDialogueState;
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

f32 M01_M01_Moviestaragent_ExcuseSelfState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Moviestaragent_ExcuseSelfState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Moviestaragent_ExcuseSelfState_run_Children;

f32 M01_M01_Moviestaragent_ExcuseSelfState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_ExcuseSelfState_run_Frame *frame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Moviestaragent_ExcuseSelfState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Moviestaragent_ExcuseSelfState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Moviestaragent_ExcuseSelfState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 3.0f;
    case 3:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M01/Oneliners/AgentExcusesSelf/M01_AES_01MovStarAgent";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 4:
        frame->playSpeechLineResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(pScriptVariables->movieStar, MSG_m01_agentisleaving, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Moviestaragent_WalkToMeetingPointState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_enter(ScriptState *pSS) {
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

f32 M01_M01_Moviestaragent_MeetDonChileanSonDialogueState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 dialogueResult;
    } AgentState9Frame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } ModeArguments;
    typedef struct {
        LocalVarEntry header;
        sptr mode;
    } PlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionArgs;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad16[2];
        const char *localePrefix;
        const char *speakerA;
        const char *speakerB;
        REF partnerScript;
        u8 tail[4];
    } DialogueArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Moviestaragent_Variables *vars = pSS->m_pScriptVariables;
    volatile AgentState9Frame *vframe = (volatile AgentState9Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(DialogueArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(DialogueArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        DialogueArguments *dlg = (DialogueArguments *)pFrame->m_pNextVariables;
        DialogueArguments *reloaded;
        vars->idleState = &M01_M01_Moviestaragent_FollowMovieStarState;
        dlg->localePrefix = "/M01/Dialogue/AgentMeetsDonChileanSon/M01_AMDCS_";
        dlg->partnerScript = SF.FindScriptStateByRef(vars->son, "alllevels.human");
        reloaded = (DialogueArguments *)pFrame->m_pNextVariables;
        reloaded->speakerA = "MovStarAgent";
        reloaded->speakerB = "DonCSon";
        ((FlagBits8 *)&reloaded->options)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 2: {
        PlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionArgs *mode = (PlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionPlayStandAnimationByTensionArgs *)pFrame->m_pNextVariables;
        vframe->dialogueResult.b0 = ((FlagBits8 *)&((DialogueArguments *)mode)->result)->b0;
        mode->mode = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((ModeArguments *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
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

f32 M01_M01_Moviestaragent_StartWalkToWaitSpotState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Moviestaragent_WalkToWaitSpotState;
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

f32 M01_M01_Moviestaragent_AdviseMovieStarDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Moviestaragent_AdviseMovieStarDialogueState;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Moviestaragent_AdviseMovieStarDialogueState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 dialogueResult;
    } AgentState10Frame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad16[2];
        const char *localePrefix;
        const char *speakerA;
        const char *speakerB;
        REF partnerScript;
        u8 tail[4];
    } DialogueArguments;
    enum { LoopAnimation = 5 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Moviestaragent_Variables *vars = pSS->m_pScriptVariables;
    volatile AgentState10Frame *vframe = (volatile AgentState10Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(DialogueArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(DialogueArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2: {
        DialogueArguments *dlg = (DialogueArguments *)pFrame->m_pNextVariables;
        DialogueArguments *reloaded;
        vars->idleState = &M01_M01_Moviestaragent_ExcuseSelfState;
        dlg->localePrefix = "/M01/Dialogue/AgentAdvisesMovieStar/M01_AAMS_";
        dlg->partnerScript = SF.FindScriptStateByRef(vars->movieStar, "alllevels.human");
        reloaded = (DialogueArguments *)pFrame->m_pNextVariables;
        reloaded->speakerA = "MovStarAgent";
        reloaded->speakerB = "MovStar";
        ((FlagBits8 *)&reloaded->options)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->dialogueResult.b0 = ((FlagBits8 *)&((DialogueArguments *)pFrame->m_pNextVariables)->result)->b0;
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

f32 M01_M01_Moviestaragent_WaitForDonSonState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 earliestWaitEnd;
    f32 waitRange;
    M01_M01_Moviestaragent_WaitForDonSonState_Variables *pStateVariables;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waitRange = 10.0f;
        pScriptVariables->idleState = &M01_M01_Moviestaragent_WalkToMeetingPointState;
        earliestWaitEnd = ScriptImports.Engine__Gettime() + waitRange;
        pStateVariables->waitUntil = earliestWaitEnd + (ScriptImports.Engine__Random() * waitRange);
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Moviestaragent_WaitForDonSonState_on_m01_donsonready(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    SF.SendScriptCommand(pScriptVariables->son, MSG_m01_agentreadytomeetdonson, NULL, pSS->m_rThis);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Moviestaragent_MeetSonAnimationState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Moviestaragent_WaitForDonSonState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_donsonready:
        M01_M01_Moviestaragent_WaitForDonSonState_on_m01_donsonready(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame Alllevels_Basefunc_PlayScriptUbAnimation;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WaitForIdleAnimation_Frame Alllevels_Basefunc_WaitForIdleAnimation;
} M01_M01_Moviestaragent_WaitForDonSonState_run_Children;

f32 M01_M01_Moviestaragent_WaitForDonSonState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame *next;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next2;
    LocalVarEntry *child;
    f32 randomDelay;
    f32 deadline;
    M01_M01_Moviestaragent_Variables *pScriptVariables;
    M01_M01_Moviestaragent_WaitForDonSonState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Moviestaragent_WaitForDonSonState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Moviestaragent_WaitForDonSonState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next2)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next2->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 2.0f;
    case 3:
        if (pStateVariables->waitUntil < ScriptImports.Engine__Gettime()) {
            deadline = ScriptImports.Engine__Gettime() + 20.0f;
            randomDelay = ScriptImports.Engine__Random() * 10.0f;
            *(SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WaitForIdleAnimation_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            pStateVariables->waitUntil = deadline + randomDelay;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
            return SC_CONTINUE;
        }
    case 5:
        *(SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WaitForIdleAnimation_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 4:
        next = (Alllevels_Basefunc_PlayScriptUbAnimation_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimation_Frame *)next)->clip = pScriptVariables->lookWatchAnim;
        *(volatile u8 *)&next->frameFlags = (u8) * (volatile u8 *)&((Alllevels_Basefunc_WaitForIdleAnimation_Frame *)next)->followUp & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
        return SC_CONTINUE;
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

f32 M01_M01_Moviestaragent_WalkToWaitSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Moviestaragent_WalkToWaitSpotState;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Moviestaragent_WalkToWaitSpotState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Moviestaragent_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 1;
}

void M01_M01_Moviestaragent_WalkToWaitSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M01_M01_Moviestaragent_WalkToWaitSpotState_on_checkinsideenter(pSS, msg, pData);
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
    ScriptStateTransitionFrame stateChange;
} M01_M01_Moviestaragent_WalkToWaitSpotState_run_Children;

f32 M01_M01_Moviestaragent_WalkToWaitSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    enum { CallFrameSize = sizeof(M01_M01_Moviestaragent_WalkToWaitSpotState_run_Children),
        LoopAnimation = 5,
        FlagReady = 0x20 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Moviestaragent_Variables *vars = pSS->m_pScriptVariables;
    M01_M01_Moviestaragent_WalkToWaitSpotState_run_Frame *frame = (M01_M01_Moviestaragent_WalkToWaitSpotState_run_Frame *)pFrame;
    volatile M01_M01_Moviestaragent_WalkToWaitSpotState_run_Frame *vframe = frame;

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
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        move->target = vars->waitSpot;
        move->followUp = NULL;
        move->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        vframe->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)animArgs)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)animArgs;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = LoopAnimation;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->waitUntil = ScriptImports.Engine__Gettime() + 120.0f;
    case 4:
    case 5:
    case 7:
        if (!(vframe->waitUntil <= ScriptImports.Engine__Gettime()) && !(vars->agentFlags & FlagReady)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 1.0f;
        }
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Moviestaragent_AdviseMovieStarDialogueState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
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
