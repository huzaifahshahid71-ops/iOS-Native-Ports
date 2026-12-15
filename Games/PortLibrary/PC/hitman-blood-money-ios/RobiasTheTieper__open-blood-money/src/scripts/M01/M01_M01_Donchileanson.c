#include "openblood/decompiled.h"
#include "Alllevels/Armed.h"

#define M01_M01_DONCHILEANSON_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        u32 donSonFlags; \
        struct { \
            u8 flag2A0_0 : 1; \
            u8 flag2A0_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 lookSpotB; \
    s32 lookSpotA; \
    REF chatSpot; \
    REF cokeSpotWaypoint; \
    REF currentTarget; \
    s32 escortWaypointB; \
    REF levelController; \
    REF waypoint; \
    REF waypoint2; \
    s32 escortWaypointA; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state2NextState; \
    anim beckonClip; \
    anim doDrugsAnim; \
    u16 clip; \
    anim lookLeftRightAnim; \
    anim snortClip; \
    anim openEntranceAnim; \
    u16 sedatedAnim; \
    u8 unknown2DE[2]; \
    REF agent;

typedef struct {
    M01_M01_DONCHILEANSON_VARIABLES
} M01_M01_Donchileanson_Variables;
typedef char check_m01_m01_donchileanson_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_Variables) == 0x2e4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 hasTurned : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 waitFollowResult;
    s32 resumeMoveResult;
} M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame;
typedef char check_m01_m01_donchileanson_waitforagenttocatchup_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame) == 0x20) ? 1 : -1];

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
} M01_M01_Donchileanson_ShowOperationDialogueState_run_Frame;
typedef char check_m01_m01_donchileanson_showoperationdialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_ShowOperationDialogueState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkToWaypointResult;
    s32 secondWalkToWaypointResult;
} M01_M01_Donchileanson_LookLeftRightState_run_Frame;
typedef char check_m01_m01_donchileanson_lookleftrightstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_LookLeftRightState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkToWaypointResult;
    s32 secondWalkToWaypointResult;
} M01_M01_Donchileanson_WalkAheadOfAgentState_run_Frame;
typedef char check_m01_m01_donchileanson_walkaheadofagentstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_WalkAheadOfAgentState_run_Frame) == 0x1c) ? 1 : -1];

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
} M01_M01_Donchileanson_AgentChatDialogueState_run_Frame;
typedef char check_m01_m01_donchileanson_agentchatdialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_AgentChatDialogueState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointAndUseObjectResult;
} M01_M01_Donchileanson_WalkToWaypointState_run_Frame;
typedef char check_m01_m01_donchileanson_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_WalkToWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M01_M01_Donchileanson_SniffCokeState_run_Frame;
typedef char check_m01_m01_donchileanson_sniffcokestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_SniffCokeState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M01_M01_Donchileanson_WalkToAgentState_run_Frame;
typedef char check_m01_m01_donchileanson_walktoagentstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_WalkToAgentState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[7];
} M01_M01_Donchileanson_ApproachMeetingSpotState_run_Frame;
typedef char check_m01_m01_donchileanson_approachmeetingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_ApproachMeetingSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 unknown14;
    v3 unknown20;
    REF anchor;
} M01_M01_Donchileanson_MeetAgentAnimationState_run_Frame;
typedef char check_m01_m01_donchileanson_meetagentanimationstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_MeetAgentAnimationState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnToFaceObjectResult;
    u8 unknown15[2];
    u8 unknown17;
} M01_M01_Donchileanson_WatchHitmanState_run_Frame;
typedef char check_m01_m01_donchileanson_watchhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_WatchHitmanState_run_Frame) == 0x18) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Civilian_InvestigateFootstepsState;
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
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M01_M01_Donchileanson_WaitForAgentToCatchUp_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_root_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_root;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkToWaypointState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_WalkToWaypointState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_SniffCokeState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_SniffCokeState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_SniffCokeState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkToAgentState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkToAgentState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_WalkToAgentState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ApproachMeetingSpotState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ApproachMeetingSpotState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ApproachMeetingSpotState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_ApproachMeetingSpotState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_MeetAgentAnimationState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_MeetAgentAnimationState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_MeetAgentAnimationState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_MeetAgentAnimationState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_StandBeforeChatState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_StandBeforeChatState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_StandBeforeChatState;
const STATECONTROLLER M01_M01_Donchileanson_state5;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WatchHitmanState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WatchHitmanState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_WatchHitmanState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WaitForAgentState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WaitForAgentState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WaitForAgentState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_WaitForAgentState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_StartSniffCokeState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_StartSniffCokeState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ShowOperationDialogueState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ShowOperationDialogueState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_ShowOperationDialogueState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_LookLeftRightState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_LookLeftRightState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_LookLeftRightState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkAheadOfAgentState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkAheadOfAgentState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_WalkAheadOfAgentState;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_AgentChatDialogueState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchileanson_AgentChatDialogueState_run_fc;
const STATECONTROLLER M01_M01_Donchileanson_AgentChatDialogueState;
f32 M01_M01_Donchileanson_WaitForAgentToCatchUp(ScriptState *pSS);
f32 M01_M01_Donchileanson_root_enter(ScriptState *pSS);
void M01_M01_Donchileanson_Imports(ScriptState *pSS);
void M01_M01_Donchileanson_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchileanson_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Donchileanson_root_run(ScriptState *pSS);
void M01_M01_Donchileanson_StaticImports(ScriptState *pSS);
void M01_M01_Donchileanson_Initialize(void);
void M01_M01_Donchileanson_UnpackResources(ScriptState *pSS);
void M01_M01_Donchileanson_UnpackStaticResources(ScriptState *pSS);
f32 M01_M01_Donchileanson_WalkToWaypointState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_WalkToWaypointState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_SniffCokeState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_SniffCokeState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_WalkToAgentState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_WalkToAgentState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_ApproachMeetingSpotState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_ApproachMeetingSpotState_destroy(ScriptState *pSS);
f32 M01_M01_Donchileanson_ApproachMeetingSpotState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_MeetAgentAnimationState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_MeetAgentAnimationState_destroy(ScriptState *pSS);
void M01_M01_Donchileanson_MeetAgentAnimationState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchileanson_MeetAgentAnimationState_on_m01_agentnotreadytomeetdonson(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchileanson_MeetAgentAnimationState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Donchileanson_MeetAgentAnimationState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_StandBeforeChatState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_StandBeforeChatState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_WatchHitmanState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_WatchHitmanState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_WaitForAgentState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_WaitForAgentState_destroy(ScriptState *pSS);
void M01_M01_Donchileanson_WaitForAgentState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchileanson_WaitForAgentState_on_m01_agentreadytomeetdonson(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchileanson_WaitForAgentState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Donchileanson_WaitForAgentState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_StartSniffCokeState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_ShowOperationDialogueState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_ShowOperationDialogueState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_LookLeftRightState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_LookLeftRightState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_WalkAheadOfAgentState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_WalkAheadOfAgentState_run(ScriptState *pSS);
f32 M01_M01_Donchileanson_AgentChatDialogueState_enter(ScriptState *pSS);
f32 M01_M01_Donchileanson_AgentChatDialogueState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Donchileanson_functions[] = {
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
static const STATECONTROLLER *const M01_M01_Donchileanson_virtual_states[] = {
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
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WaitForAgentToCatchUp_fc = { M01_M01_Donchileanson_WaitForAgentToCatchUp, sizeof(M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_root_enter_fc = { M01_M01_Donchileanson_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_root_run_fc = { M01_M01_Donchileanson_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkToWaypointState_enter_fc = { M01_M01_Donchileanson_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkToWaypointState_run_fc = { M01_M01_Donchileanson_WalkToWaypointState_run, sizeof(M01_M01_Donchileanson_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_WalkToWaypointState_run_Frame, walkToWaypointAndUseObjectResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_SniffCokeState_enter_fc = { M01_M01_Donchileanson_SniffCokeState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_SniffCokeState_run_fc = { M01_M01_Donchileanson_SniffCokeState_run, sizeof(M01_M01_Donchileanson_SniffCokeState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_SniffCokeState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkToAgentState_enter_fc = { M01_M01_Donchileanson_WalkToAgentState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkToAgentState_run_fc = { M01_M01_Donchileanson_WalkToAgentState_run, sizeof(M01_M01_Donchileanson_WalkToAgentState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_WalkToAgentState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ApproachMeetingSpotState_enter_fc = { M01_M01_Donchileanson_ApproachMeetingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ApproachMeetingSpotState_destroy_fc = { M01_M01_Donchileanson_ApproachMeetingSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ApproachMeetingSpotState_run_fc = { M01_M01_Donchileanson_ApproachMeetingSpotState_run, sizeof(M01_M01_Donchileanson_ApproachMeetingSpotState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_ApproachMeetingSpotState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_MeetAgentAnimationState_enter_fc = { M01_M01_Donchileanson_MeetAgentAnimationState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_MeetAgentAnimationState_destroy_fc = { M01_M01_Donchileanson_MeetAgentAnimationState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_MeetAgentAnimationState_run_fc = { M01_M01_Donchileanson_MeetAgentAnimationState_run, sizeof(M01_M01_Donchileanson_MeetAgentAnimationState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_MeetAgentAnimationState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_StandBeforeChatState_enter_fc = { M01_M01_Donchileanson_StandBeforeChatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_StandBeforeChatState_run_fc = { M01_M01_Donchileanson_StandBeforeChatState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WatchHitmanState_enter_fc = { M01_M01_Donchileanson_WatchHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WatchHitmanState_run_fc = { M01_M01_Donchileanson_WatchHitmanState_run, sizeof(M01_M01_Donchileanson_WatchHitmanState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_WatchHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WaitForAgentState_enter_fc = { M01_M01_Donchileanson_WaitForAgentState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WaitForAgentState_destroy_fc = { M01_M01_Donchileanson_WaitForAgentState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WaitForAgentState_run_fc = { M01_M01_Donchileanson_WaitForAgentState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_StartSniffCokeState_run_fc = { M01_M01_Donchileanson_StartSniffCokeState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ShowOperationDialogueState_enter_fc = { M01_M01_Donchileanson_ShowOperationDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_ShowOperationDialogueState_run_fc = { M01_M01_Donchileanson_ShowOperationDialogueState_run, sizeof(M01_M01_Donchileanson_ShowOperationDialogueState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_ShowOperationDialogueState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_LookLeftRightState_enter_fc = { M01_M01_Donchileanson_LookLeftRightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_LookLeftRightState_run_fc = { M01_M01_Donchileanson_LookLeftRightState_run, sizeof(M01_M01_Donchileanson_LookLeftRightState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_LookLeftRightState_run_Frame, firstWalkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkAheadOfAgentState_enter_fc = { M01_M01_Donchileanson_WalkAheadOfAgentState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_WalkAheadOfAgentState_run_fc = { M01_M01_Donchileanson_WalkAheadOfAgentState_run, sizeof(M01_M01_Donchileanson_WalkAheadOfAgentState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_WalkAheadOfAgentState_run_Frame, firstWalkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_AgentChatDialogueState_enter_fc = { M01_M01_Donchileanson_AgentChatDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchileanson_AgentChatDialogueState_run_fc = { M01_M01_Donchileanson_AgentChatDialogueState_run, sizeof(M01_M01_Donchileanson_AgentChatDialogueState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchileanson_AgentChatDialogueState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M01_M01_Donchileanson_root = { &M01_M01_Donchileanson_root_run_fc, &M01_M01_Donchileanson_root_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M01_M01_Donchileanson_WalkToWaypointState = { &M01_M01_Donchileanson_WalkToWaypointState_run_fc, &M01_M01_Donchileanson_WalkToWaypointState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 3, 6, &M01_M01_Donchileanson_StartSniffCokeState, 0 };
const STATECONTROLLER M01_M01_Donchileanson_SniffCokeState = { &M01_M01_Donchileanson_SniffCokeState_run_fc, &M01_M01_Donchileanson_SniffCokeState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 3, 6, &M01_M01_Donchileanson_StartSniffCokeState, 0 };
const STATECONTROLLER M01_M01_Donchileanson_WalkToAgentState = { &M01_M01_Donchileanson_WalkToAgentState_run_fc, &M01_M01_Donchileanson_WalkToAgentState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 3, 6, &M01_M01_Donchileanson_StartSniffCokeState, 0 };
const STATECONTROLLER M01_M01_Donchileanson_ApproachMeetingSpotState = { &M01_M01_Donchileanson_ApproachMeetingSpotState_run_fc, &M01_M01_Donchileanson_ApproachMeetingSpotState_enter_fc, &M01_M01_Donchileanson_ApproachMeetingSpotState_destroy_fc, 0, M01_M01_Donchileanson_functions, 4, 6, &M01_M01_Donchileanson_state5, 0 };
const STATECONTROLLER M01_M01_Donchileanson_MeetAgentAnimationState = { &M01_M01_Donchileanson_MeetAgentAnimationState_run_fc, &M01_M01_Donchileanson_MeetAgentAnimationState_enter_fc, &M01_M01_Donchileanson_MeetAgentAnimationState_destroy_fc, M01_M01_Donchileanson_MeetAgentAnimationState_messages, M01_M01_Donchileanson_functions, 4, 6, &M01_M01_Donchileanson_state5, 0 };
const STATECONTROLLER M01_M01_Donchileanson_StandBeforeChatState = { &M01_M01_Donchileanson_StandBeforeChatState_run_fc, &M01_M01_Donchileanson_StandBeforeChatState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 4, 6, &M01_M01_Donchileanson_state5, 0 };
const STATECONTROLLER M01_M01_Donchileanson_state5 = { &SuspendState_run_fc, 0, 0, 0, M01_M01_Donchileanson_functions, 3, 6, &M01_M01_Donchileanson_StartSniffCokeState, 0 };
const STATECONTROLLER M01_M01_Donchileanson_WatchHitmanState = { &M01_M01_Donchileanson_WatchHitmanState_run_fc, &M01_M01_Donchileanson_WatchHitmanState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 4, 6, &M01_M01_Donchileanson_state5, 0 };
const STATECONTROLLER M01_M01_Donchileanson_WaitForAgentState = { &M01_M01_Donchileanson_WaitForAgentState_run_fc, &M01_M01_Donchileanson_WaitForAgentState_enter_fc, &M01_M01_Donchileanson_WaitForAgentState_destroy_fc, M01_M01_Donchileanson_WaitForAgentState_messages, M01_M01_Donchileanson_functions, 4, 6, &M01_M01_Donchileanson_state5, 0 };
const STATECONTROLLER M01_M01_Donchileanson_StartSniffCokeState = { &M01_M01_Donchileanson_StartSniffCokeState_run_fc, 0, 0, 0, M01_M01_Donchileanson_functions, 2, 6, &M01_M01_Donchileanson_root, 0 };
const STATECONTROLLER M01_M01_Donchileanson_ShowOperationDialogueState = { &M01_M01_Donchileanson_ShowOperationDialogueState_run_fc, &M01_M01_Donchileanson_ShowOperationDialogueState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 3, 6, &M01_M01_Donchileanson_StartSniffCokeState, 0 };
const STATECONTROLLER M01_M01_Donchileanson_LookLeftRightState = { &M01_M01_Donchileanson_LookLeftRightState_run_fc, &M01_M01_Donchileanson_LookLeftRightState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 3, 6, &M01_M01_Donchileanson_StartSniffCokeState, 0 };
const STATECONTROLLER M01_M01_Donchileanson_WalkAheadOfAgentState = { &M01_M01_Donchileanson_WalkAheadOfAgentState_run_fc, &M01_M01_Donchileanson_WalkAheadOfAgentState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 3, 6, &M01_M01_Donchileanson_StartSniffCokeState, 0 };
const STATECONTROLLER M01_M01_Donchileanson_AgentChatDialogueState = { &M01_M01_Donchileanson_AgentChatDialogueState_run_fc, &M01_M01_Donchileanson_AgentChatDialogueState_enter_fc, 0, 0, M01_M01_Donchileanson_functions, 3, 6, &M01_M01_Donchileanson_StartSniffCokeState, 0 };
static const SCRIPTIMPORT M01_M01_Donchileanson_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Donchileanson_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 waitUntil;
    u8 unknown4[56];
} M01_M01_Donchileanson_WaitForAgentState_Variables;
typedef char check_m01_m01_donchileanson_waitforagentstate_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Donchileanson_WaitForAgentState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M01_M01_Donchileanson_WaitForAgentState_Variables waitForAgentState;
    Alllevels_Armed_StateVariables inherited;
} M01_M01_Donchileanson_StateVariables;

const SCRIPTCREATOR __ob_script_M01_M01_Donchileanson = {
    "M01_M01_Donchileanson",
    sizeof(M01_M01_Donchileanson_Variables),
    sizeof(M01_M01_Donchileanson_StateVariables),
    &M01_M01_Donchileanson_root,
    &__ob_script_Alllevels_Armed,
    M01_M01_Donchileanson_virtual_states,
    M01_M01_Donchileanson_ProcessMessage,
    M01_M01_Donchileanson_Initialize,
    M01_M01_Donchileanson_statics,
    M01_M01_Donchileanson_Imports,
    M01_M01_Donchileanson_StaticImports,
    M01_M01_Donchileanson_UnpackResources,
    M01_M01_Donchileanson_UnpackStaticResources,
    M01_M01_Donchileanson_properties
};


typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame M01_M01_Donchileanson_WaitForAgentToCatchUp;
} M01_M01_Donchileanson_WaitForAgentToCatchUp_Children;

f32 M01_M01_Donchileanson_WaitForAgentToCatchUp(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 turned;
        struct { u8 quickTurn : 1; } quickTurn;
        u8 pad16[2];
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 timeout;
        f32 stopDistance;
        REF target;
        const FUNCTIONCONTROLLER *callback;
    } WaitFollowArguments;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        struct { u8 runFollowUp : 1; } flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    enum { CallFrameSize = sizeof(M01_M01_Donchileanson_WaitForAgentToCatchUp_Children),
        UpperBodyOnce = 0x8001,
        LoopAnimation = 5 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Donchileanson_Variables *vars = pSS->m_pScriptVariables;
    M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame *frame = (M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame *)pFrame;
    volatile M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame *vframe = frame;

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
        if (ScriptImports.Zactor__Isdead(vars->agent)) {
            vars->flag2A0_1 = 0;
            vars->idleState = &M01_M01_Donchileanson_WalkToAgentState;
            break;
        }
        if (600.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->agent)) {
            volatile TurnArguments *turn;
            ScriptImports.Zactor__Stoppath(pSS->m_rThis);
            turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
            turn->target = vars->agent;
            turn->quickTurn.quickTurn = 0;
            ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        break;
    case 2: {
        LookAtArguments *look = (LookAtArguments *)pFrame->m_pNextVariables;
        vframe->hasTurned = ((const TurnArguments *)look)->turned.b0;
        look->target = vars->agent;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vars->beckonClip;
        animArgs->mode = UpperBodyOnce;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 3.0f;
    case 6:
        if (450.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->agent)) {
            volatile WaitFollowArguments *wf = (volatile WaitFollowArguments *)pFrame->m_pNextVariables;
            wf->target = vars->agent;
            wf->stopDistance = -150.0f;
            wf->callback = NULL;
            ((volatile WaitFollowArguments *)pFrame->m_pNextVariables)->timeout = 20.0f;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 7: {
        volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        vframe->waitFollowResult = ((const WaitFollowArguments *)animArgs)->result;
        animArgs->clip = vars->beckonClip;
        animArgs->mode = UpperBodyOnce;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->currentTarget;
        move->callback = &M01_M01_Donchileanson_WaitForAgentToCatchUp_fc;
        move->flags.runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 10:
        frame->resumeMoveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchileanson_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M01_M01_Donchileanson_Variables *pScriptVariables;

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
        pScriptVariables->flag2A0_1 = 1;
        pScriptVariables->flag2A0_0 = 0;
        pScriptVariables->snortClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Meet_Agent");
        pScriptVariables->openEntranceAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/OpenEntrance");
        pScriptVariables->doDrugsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Do_Drugs");
        pScriptVariables->sedatedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Sedated");
        pScriptVariables->beckonClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/UB_Greeting_01");
        pScriptVariables->lookLeftRightAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookLeftRight");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/Tie_Shoelaces");
        pScriptVariables->clip = anim;
        pScriptVariables->idleState = &M01_M01_Donchileanson_StartSniffCokeState;
        pScriptVariables->explosionLevel = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Donchileanson_Imports(ScriptState *pSS) {
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->agent, sizeof(pScriptVariables->agent));
    SF.Input(&pScriptVariables->waypoint2, sizeof(pScriptVariables->waypoint2));
    SF.Input(&pScriptVariables->waypoint, sizeof(pScriptVariables->waypoint));
    SF.Input(&pScriptVariables->cokeSpotWaypoint, sizeof(pScriptVariables->cokeSpotWaypoint));
    SF.Input(&pScriptVariables->state2NextState, sizeof(pScriptVariables->state2NextState));
    SF.Input(&pScriptVariables->escortWaypointA, sizeof(pScriptVariables->escortWaypointA));
    SF.Input(&pScriptVariables->escortWaypointB, sizeof(pScriptVariables->escortWaypointB));
    SF.Input(&pScriptVariables->chatSpot, sizeof(pScriptVariables->chatSpot));
    SF.Input(&pScriptVariables->levelController, sizeof(pScriptVariables->levelController));
    SF.Input(&pScriptVariables->lookSpotA, sizeof(pScriptVariables->lookSpotA));
    SF.Input(&pScriptVariables->lookSpotB, sizeof(pScriptVariables->lookSpotB));
}

void M01_M01_Donchileanson_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    Alllevels_Human_MakeActorVisible_Frame *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);

    callFrame = SF.Alloc(sizeof(Alllevels_Human_MakeActorVisible_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->type == ePerceptionType_HitmanTrespasing) && (payload->level == eInterestlevel_Threatening)) {
        callFrame->actor = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, &callFrame->header, 9, &Alllevels_Human_MakeActorVisible_fc);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_6:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_6;
        }
    }
    SF.Free(callFrame);
}

void M01_M01_Donchileanson_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M01_M01_Donchileanson_on_perception(pSS, msg, pData);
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

f32 M01_M01_Donchileanson_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Donchileanson_root_enter_fc);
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

void M01_M01_Donchileanson_StaticImports(ScriptState *pSS) {
}

void M01_M01_Donchileanson_Initialize(void) {
}

void M01_M01_Donchileanson_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Donchileanson_UnpackStaticResources(ScriptState *pSS) {
}

f32 M01_M01_Donchileanson_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_WalkToAgentState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_WalkToWaypointState_run_Children;

f32 M01_M01_Donchileanson_WalkToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_WalkToWaypointState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Donchileanson_WalkToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Donchileanson_WalkToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Donchileanson_WalkToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        args->waypoint = (uptr)pScriptVariables->state2NextState;
        args->followUp = NULL;
        args->faceWaypoint = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M01_M01_Donchileanson_SniffCokeState;
        frame->walkToWaypointAndUseObjectResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next)->result;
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

f32 M01_M01_Donchileanson_SniffCokeState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_SniffCokeState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Perceptionconverter_SetMinInterestLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_SniffCokeState_run_Children;

f32 M01_M01_Donchileanson_SniffCokeState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_SniffCokeState_run_Frame *frame;
    LocalVarEntry *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *child;
    u16 animationClip;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Donchileanson_SniffCokeState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Donchileanson_SniffCokeState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Donchileanson_SniffCokeState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 2;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->cokeSpotWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user | 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        frame->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)next)->animArg = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 4:
        SF.SendCommand(pScriptVariables->levelController, MSG_m01_donsonsniffscoke, NULL, pSS->m_rThis);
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
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 8:
        animationClip = pScriptVariables->sedatedAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9:
        SF.SendCommand(pScriptVariables->levelController, MSG_m01_donsonsniffscoke, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_LookLeftRightState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_LookLeftRightState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M01_M01_Donchileanson_WalkToAgentState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_WalkToAgentState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_WalkToAgentState_run_Children;

f32 M01_M01_Donchileanson_WalkToAgentState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M01_M01_Donchileanson_Variables, donSonFlags)];
        ScriptFlagWord sonFlags;
        u8 pad2A4[SC_MEMBER_OFFSET(M01_M01_Donchileanson_Variables, waypoint2) - SC_MEMBER_OFFSET(M01_M01_Donchileanson_Variables, lookSpotB)];
        REF waypoint;
    } DonChileanSonVariables;
    enum { CallFrameSize = sizeof(M01_M01_Donchileanson_WalkToAgentState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const DonChileanSonVariables *vars = (const DonChileanSonVariables *)pSS->m_pScriptVariables;
    M01_M01_Donchileanson_WalkToAgentState_run_Frame *frame = (M01_M01_Donchileanson_WalkToAgentState_run_Frame *)pFrame;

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
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        move->waypoint = vars->waypoint;
        move->followUp = NULL;
        move->faceWaypoint = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        if (vars->sonFlags.bits.b1) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_ApproachMeetingSpotState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_WalkToWaypointState;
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

f32 M01_M01_Donchileanson_ApproachMeetingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Donchileanson_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M01_M01_Donchileanson_ApproachMeetingSpotState;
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

f32 M01_M01_Donchileanson_ApproachMeetingSpotState_destroy(ScriptState *pSS) {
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_ApproachMeetingSpotState_run_Children;

f32 M01_M01_Donchileanson_ApproachMeetingSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
        u8 padding[3];
        ScriptArgumentWord moveResult;
    } ApproachFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    enum { FaceTarget = 50,
        Turned = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Donchileanson_Variables *variables = pSS->m_pScriptVariables;
    ApproachFrame *frame = (ApproachFrame *)pFrame;
    volatile ApproachFrame *vframe = (volatile ApproachFrame *)pFrame;
    u16 frameSize = sizeof(M01_M01_Donchileanson_ApproachMeetingSpotState_run_Children);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 faceSize = SC_VIRTUAL_FUNCTION(pSS, FaceTarget)->m_lInputSize;
        LocalVarEntry *allocated;
        if (frameSize < faceSize) {
            frameSize = faceSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        move->target = variables->waypoint;
        move->followUp = NULL;
        move->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        {
            volatile Alllevels_Basefunc_CopyActorToReference_Frame *arguments = (volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables;
            arguments->target = variables->waypoint;
            arguments->quickTurn = 0;
            ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, FaceTarget));
        }
        return SC_CONTINUE;
    case 3:
        frame->turnFlags = (vframe->turnFlags & ~Turned) |
            (((const ApproachFrame *)pFrame->m_pNextVariables)->turnFlags & Turned);
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *idle = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            idle->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            idle->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_WaitForAgentState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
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

f32 M01_M01_Donchileanson_MeetAgentAnimationState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_StandBeforeChatState;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchileanson_MeetAgentAnimationState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Donchileanson_Variables *pScriptVariables;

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
        pScriptVariables->visionSuppressed = 0;
        pScriptVariables->hearingSuppressed = 0;
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Donchileanson_MeetAgentAnimationState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    SF.SendScriptCommand(pScriptVariables->agent, MSG_m01_donsonnotready, NULL, pSS->m_rThis);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Donchileanson_WatchHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Donchileanson_MeetAgentAnimationState_on_m01_agentnotreadytomeetdonson(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Donchileanson_ApproachMeetingSpotState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Donchileanson_MeetAgentAnimationState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M01_M01_Donchileanson_MeetAgentAnimationState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_m01_agentnotreadytomeetdonson:
        M01_M01_Donchileanson_MeetAgentAnimationState_on_m01_agentnotreadytomeetdonson(pSS, MSG_m01_agentnotreadytomeetdonson, pData);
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

f32 M01_M01_Donchileanson_MeetAgentAnimationState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 direction;
        v3 position;
        REF anchor;
    } DonChileanSonState7Frame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } ModeArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 endFrame;
        f32 blendFrames;
        f32 speed;
        f32 startFrame;
        sptr alignFlag;
        anim clip;
        u8 pad2E[2];
        v3 direction;
        v3 position;
    } AlignedAnimArguments;
    enum { NotifyHitmanNearMsg = MSG_m01_donsonnotready,
        LockFlags = 6,
        PlayOnce = 1 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Donchileanson_Variables *vars = pSS->m_pScriptVariables;
    DonChileanSonState7Frame *frame = (DonChileanSonState7Frame *)pFrame;
    volatile DonChileanSonState7Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(AlignedAnimArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AlignedAnimArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 150.0f) {
            SF.SendScriptCommand(vars->agent, NotifyHitmanNearMsg, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_WatchHitmanState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
        } else {
            ((ModeArguments *)pFrame->m_pNextVariables)->mode = 2;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
            return SC_CONTINUE;
        case 4:;
        }
        {
            volatile AlignedAnimArguments *animArgs;
            vars->flags |= LockFlags;
            frame->anchor = vars->waypoint;
            ScriptImports.Zgeom__Getposdir(vframe->anchor, &frame->position, &frame->direction);
            ScriptImports.Math__Vneg(&frame->direction);
            ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, vars->snortClip, vars->waypoint, &frame->position);
            ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 0.0f);
            animArgs = (volatile AlignedAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = vars->snortClip;
            animArgs->position = *(const volatile v3 *)&frame->position;
            animArgs->direction = *(const volatile v3 *)&frame->direction;
            animArgs->blendFrames = 3.0f;
            animArgs->startFrame = 0.0f;
            animArgs->endFrame = -1.0f;
            animArgs->speed = 1.0f;
            animArgs->mode = PlayOnce;
            animArgs->alignFlag = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 5:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_StandBeforeChatState;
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

f32 M01_M01_Donchileanson_StandBeforeChatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_AgentChatDialogueState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_StandBeforeChatState_run_Children;

f32 M01_M01_Donchileanson_StandBeforeChatState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Donchileanson_StandBeforeChatState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Donchileanson_StandBeforeChatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 10.0f;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_AgentChatDialogueState;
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

f32 M01_M01_Donchileanson_WatchHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_WatchHitmanState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_WatchHitmanState_run_Children;

f32 M01_M01_Donchileanson_WatchHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_WatchHitmanState_run_Frame *frame;
    volatile M01_M01_Donchileanson_WatchHitmanState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Donchileanson_WatchHitmanState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Donchileanson_WatchHitmanState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Donchileanson_WatchHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Donchileanson_WatchHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnToFaceObjectResult = (vframe->turnToFaceObjectResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 1.0f;
    case 4:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 150.0f) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Civilian_InvestigateFootstepsState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_ApproachMeetingSpotState;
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

f32 M01_M01_Donchileanson_WaitForAgentState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_WaitForAgentState_Variables *pStateVariables;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_WaitForAgentState;
        pStateVariables->waitUntil = (f32)(ScriptImports.Engine__Gettime() + 15.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchileanson_WaitForAgentState_destroy(ScriptState *pSS) {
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

void M01_M01_Donchileanson_WaitForAgentState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Donchileanson_WatchHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Donchileanson_WaitForAgentState_on_m01_agentreadytomeetdonson(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Donchileanson_MeetAgentAnimationState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Donchileanson_WaitForAgentState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M01_M01_Donchileanson_WaitForAgentState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_m01_agentreadytomeetdonson:
        M01_M01_Donchileanson_WaitForAgentState_on_m01_agentreadytomeetdonson(pSS, MSG_m01_agentreadytomeetdonson, pData);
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

f32 M01_M01_Donchileanson_WaitForAgentState_run(ScriptState *pSS) {
    enum { NotifyAgentWaitingMsg = MSG_m01_donsonready };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Donchileanson_Variables *vars = pSS->m_pScriptVariables;
    const M01_M01_Donchileanson_WaitForAgentState_Variables *state = pSS->m_pStateVariables;

resume:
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
        pFrame->m_lFunctionIndex = 2;
        return 2.0f;
    case 2:
        if (150.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 2;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
            return SC_CONTINUE;
        case 3:
            SF.SendScriptCommand(vars->agent, NotifyAgentWaitingMsg, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            goto check_timer;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_WatchHitmanState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
check_timer:
        if (state->waitUntil < ScriptImports.Engine__Gettime()) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_SniffCokeState;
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

f32 M01_M01_Donchileanson_StartSniffCokeState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_SniffCokeState;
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

f32 M01_M01_Donchileanson_ShowOperationDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_ShowOperationDialogueState;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchileanson_ShowOperationDialogueState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 dialogueResult;
    } DonChileanSonState11Frame;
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
    M01_M01_Donchileanson_Variables *vars = pSS->m_pScriptVariables;
    volatile DonChileanSonState11Frame *vframe = (volatile DonChileanSonState11Frame *)pFrame;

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
    case 1:
        SF.SendCommand(vars->agent, MSG_m01_arrivedatdruglab, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        DialogueArguments *dlg;
        DialogueArguments *reloaded;
        vars->flag2A0_1 = 0;
        vars->idleState = &M01_M01_Donchileanson_SniffCokeState;
        dlg = (DialogueArguments *)pFrame->m_pNextVariables;
        dlg->localePrefix = "/M01/Dialogue/DonChileanSonShowsOperation/M01_DCSSO_";
        dlg->partnerScript = SF.FindScriptStateByRef(vars->agent, "alllevels.human");
        reloaded = (DialogueArguments *)pFrame->m_pNextVariables;
        reloaded->speakerA = "DonCSon";
        reloaded->speakerB = "MovStarAgent";
        ((FlagBits8 *)&reloaded->options)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->dialogueResult.b0 = ((FlagBits8 *)&((DialogueArguments *)pFrame->m_pNextVariables)->result)->b0;
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 100.0f;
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

f32 M01_M01_Donchileanson_LookLeftRightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchileanson_LookLeftRightState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_LookLeftRightState_run_Children;

f32 M01_M01_Donchileanson_LookLeftRightState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M01_M01_Donchileanson_LookLeftRightState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 waypointTarget;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M01_M01_Donchileanson_LookLeftRightState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Donchileanson_LookLeftRightState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Donchileanson_LookLeftRightState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = pScriptVariables->lookSpotA;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = waypointTarget;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->firstWalkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->lookLeftRightAnim;
            args->rightHand = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        waypointTarget = pScriptVariables->lookSpotB;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = waypointTarget;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        vframe->secondWalkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->clip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_WalkToAgentState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M01_M01_Donchileanson_WalkAheadOfAgentState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Donchileanson_Variables *pScriptVariables;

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
        if (ScriptImports.Zactor__Isdead(pScriptVariables->agent)) {
            pScriptVariables->flag2A0_1 = 0;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_WalkToAgentState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M01_M01_Donchileanson_WalkAheadOfAgentState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame M01_M01_Donchileanson_WaitForAgentToCatchUp;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_WalkAheadOfAgentState_run_Children;

f32 M01_M01_Donchileanson_WalkAheadOfAgentState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchileanson_WalkAheadOfAgentState_run_Frame *frame;
    LocalVarEntry *next;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    s32 nextTarget;
    M01_M01_Donchileanson_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Donchileanson_WalkAheadOfAgentState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Donchileanson_WalkAheadOfAgentState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Donchileanson_WalkAheadOfAgentState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        nextTarget = pScriptVariables->escortWaypointA;
        pScriptVariables->currentTarget = nextTarget;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = nextTarget;
            args->followUp = &M01_M01_Donchileanson_WaitForAgentToCatchUp_fc;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        frame->firstWalkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next2->playbackMode = ANIMCON_StopMatching;
        next2->clip = pScriptVariables->clip;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        nextTarget = pScriptVariables->escortWaypointB;
        pScriptVariables->currentTarget = nextTarget;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = nextTarget;
            args->followUp = &M01_M01_Donchileanson_WaitForAgentToCatchUp_fc;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        next3 = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next3)->target = &M01_M01_Donchileanson_ShowOperationDialogueState;
        frame->secondWalkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next3)->result;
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

f32 M01_M01_Donchileanson_AgentChatDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Donchileanson_Variables *pScriptVariables;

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
        if (ScriptImports.Zactor__Isdead(pScriptVariables->agent)) {
            pScriptVariables->flag2A0_1 = 0;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_WalkToAgentState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M01_M01_Donchileanson_AgentChatDialogueState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    M01_M01_Donchileanson_WaitForAgentToCatchUp_Frame M01_M01_Donchileanson_WaitForAgentToCatchUp;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Donchileanson_AgentChatDialogueState_run_Children;

f32 M01_M01_Donchileanson_AgentChatDialogueState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 dialogueResult;
        u8 pad15[3];
        s32 moveResult;
    } DonChileanSonState14Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        struct { u8 runFollowUp : 1; } flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        sptr waitMode;
    } WaitArguments;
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
    enum { CallFrameSize = sizeof(M01_M01_Donchileanson_AgentChatDialogueState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Donchileanson_Variables *vars = pSS->m_pScriptVariables;
    DonChileanSonState14Frame *frame = (DonChileanSonState14Frame *)pFrame;
    volatile DonChileanSonState14Frame *vframe = frame;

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
        REF spot = vars->chatSpot;
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        vars->currentTarget = spot;
        move->target = spot;
        move->callback = &M01_M01_Donchileanson_WaitForAgentToCatchUp_fc;
        move->flags.runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        WaitArguments *wait = (WaitArguments *)pFrame->m_pNextVariables;
        vframe->moveResult = ((const MoveArguments *)wait)->moveResult;
        wait->waitMode = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 3: {
        DialogueArguments *dlg = (DialogueArguments *)pFrame->m_pNextVariables;
        DialogueArguments *reloaded;
        vars->idleState = &M01_M01_Donchileanson_WalkAheadOfAgentState;
        dlg->localePrefix = "/M01/Dialogue/DonChileanSonAgentChat/M01_DCSO_";
        dlg->partnerScript = SF.FindScriptStateByRef(vars->agent, "alllevels.human");
        reloaded = (DialogueArguments *)pFrame->m_pNextVariables;
        reloaded->speakerA = "DonCSon";
        reloaded->speakerB = "MovStarAgent";
        ((FlagBits8 *)&reloaded->options)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 4: {
        WaitArguments *wait = (WaitArguments *)pFrame->m_pNextVariables;
        vframe->dialogueResult.b0 = ((FlagBits8 *)&((DialogueArguments *)wait)->result)->b0;
        wait->waitMode = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchileanson_WalkAheadOfAgentState;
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
