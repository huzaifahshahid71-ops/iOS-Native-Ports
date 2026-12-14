#include "openblood/decompiled.h"
#include "M06_M06_Levelcontrol.h"
#include "payloads.h"
#include "M06_M06_Armedwalkie.h"
#include "module-support.h"
#include "Alllevels/Armed.h"

#define M06_M06_ANGELINA_VARIABLES \
    M06_M06_ARMEDWALKIE_VARIABLES \
    union { \
        s32 meetingFlags; \
        struct { \
            u8 cutSequenceEnded : 1; \
            u8 flag2B8_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 step; \
    s32 teaseCount; \
    s32 raymondLocation; \
    f32 moneyDeliveredTime; \
    REF cutSequence; \
    REF victim; \
    REF expectedSuit; \
    REF coordinator;

typedef struct {
    M06_M06_ANGELINA_VARIABLES
} M06_M06_Angelina_Variables;
typedef char check_m06_m06_angelina_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Angelina_Variables) == 0x2dc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 waitUntil;
} M06_M06_Angelina_WaitBeforePlayingAnimation_Frame;
typedef char check_m06_m06_angelina_waitbeforeplayinganimation_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Angelina_WaitBeforePlayingAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultFlagsPad[3];
    u32 self;
} M06_M06_Angelina_root_enter_Frame;
typedef char check_m06_m06_angelina_root_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Angelina_root_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnRes : 1;
            u8 checkRes : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 walkieResB;
    s32 walkieResC;
    s32 walkieResE;
    s32 walkieResF;
    s32 walkieRes11;
    s32 walkieRes8;
    s32 walkieRes9;
    REF pathFollower;
} M06_M06_Angelina_FollowWaypointRouteState_run_Frame;
typedef char check_m06_m06_angelina_followwaypointroutestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Angelina_FollowWaypointRouteState_run_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[2];
    u8 unknown17;
} M06_M06_Angelina_MeetingApproachState_enter_Frame;
typedef char check_m06_m06_angelina_meetingapproachstate_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Angelina_MeetingApproachState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    s32 approachResult;
    s32 pathResult;
} M06_M06_Angelina_MeetingApproachState_run_Frame;
typedef char check_m06_m06_angelina_meetingapproachstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Angelina_MeetingApproachState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 callResult;
    u8 unknown15[3];
    ScriptArgumentWord speechResult;
    u32 controller;
} M06_M06_Angelina_MoveOnState_run_Frame;
typedef char check_m06_m06_angelina_moveonstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Angelina_MoveOnState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstTeaseResult;
    s32 secondTeaseResult;
    s32 thirdTeaseResult;
} M06_M06_Angelina_TeaseMaleAssassinState_run_Frame;
typedef char check_m06_m06_angelina_teasemaleassassinstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Angelina_TeaseMaleAssassinState_run_Frame) == 0x20) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_root_enter_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_IsPointInRoom_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_EnterIdle_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_PlayWalkieSpeech_fc;
extern const SCRIPTCREATOR __ob_script_M06_M06_Armedwalkie;
extern const STATECONTROLLER M06_M06_Armedwalkie_root;
extern const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsMoneyDelivered_fc;
void M06_M06_Armedwalkie_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
extern u32 Alllevels_Perceptionconverter_savedDifficultyLevel;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M06_M06_Angelina_FollowWaypointRouteState_run_fc;
const STATECONTROLLER M06_M06_Angelina_FollowWaypointRouteState;
const FUNCTIONCONTROLLER M06_M06_Angelina_StartMeetingCutsceneState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Angelina_StartMeetingCutsceneState_run_fc;
const STATECONTROLLER M06_M06_Angelina_StartMeetingCutsceneState;
const FUNCTIONCONTROLLER M06_M06_Angelina_SendPerceptionState_run_fc;
const STATECONTROLLER M06_M06_Angelina_SendPerceptionState;
const FUNCTIONCONTROLLER M06_M06_Angelina_StandIdleState_run_fc;
const STATECONTROLLER M06_M06_Angelina_StandIdleState;
const FUNCTIONCONTROLLER M06_M06_Angelina_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Angelina_GreetMaleAssassinState_run_fc;
const STATECONTROLLER M06_M06_Angelina_GreetMaleAssassinState;
const FUNCTIONCONTROLLER M06_M06_Angelina_MeetingApproachState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Angelina_MeetingApproachState_run_fc;
const STATECONTROLLER M06_M06_Angelina_MeetingApproachState;
const FUNCTIONCONTROLLER M06_M06_Angelina_WaitBeforePlayingAnimation_fc;
const FUNCTIONCONTROLLER M06_M06_Angelina_root_run_fc;
const STATECONTROLLER M06_M06_Angelina_root;
const FUNCTIONCONTROLLER M06_M06_Angelina_MoveOnState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Angelina_MoveOnState_run_fc;
const STATECONTROLLER M06_M06_Angelina_MoveOnState;
const FUNCTIONCONTROLLER M06_M06_Angelina_TeaseMaleAssassinState_run_fc;
const STATECONTROLLER M06_M06_Angelina_TeaseMaleAssassinState;
f32 M06_M06_Angelina_FollowWaypointRouteState_run(ScriptState *pSS);
f32 M06_M06_Angelina_StartMeetingCutsceneState_enter(ScriptState *pSS);
f32 M06_M06_Angelina_StartMeetingCutsceneState_run(ScriptState *pSS);
f32 M06_M06_Angelina_SendPerceptionState_run(ScriptState *pSS);
f32 M06_M06_Angelina_StandIdleState_run(ScriptState *pSS);
f32 M06_M06_Angelina_root_enter(ScriptState *pSS);
void M06_M06_Angelina_Imports(ScriptState *pSS);
f32 M06_M06_Angelina_GreetMaleAssassinState_run(ScriptState *pSS);
f32 M06_M06_Angelina_MeetingApproachState_enter(ScriptState *pSS);
f32 M06_M06_Angelina_MeetingApproachState_run(ScriptState *pSS);
f32 M06_M06_Angelina_WaitBeforePlayingAnimation(ScriptState *pSS);
void M06_M06_Angelina_on_cutend(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Angelina_on_m06_moneydelivered(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Angelina_on_m06_politicianat(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Angelina_on_m06_raymondat(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Angelina_on_m06_tease(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Angelina_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Angelina_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Angelina_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Angelina_root_run(ScriptState *pSS);
void M06_M06_Angelina_StaticImports(ScriptState *pSS);
void M06_M06_Angelina_Initialize(void);
f32 M06_M06_Angelina_MoveOnState_enter(ScriptState *pSS);
f32 M06_M06_Angelina_MoveOnState_run(ScriptState *pSS);
f32 M06_M06_Angelina_TeaseMaleAssassinState_run(ScriptState *pSS);
void M06_M06_Angelina_UnpackResources(ScriptState *pSS);
void M06_M06_Angelina_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Angelina_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M06_M06_Armedwalkie_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_fc,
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
    &M06_M06_Armedwalkie_IsPointInRoom_fc,
};
static const STATECONTROLLER *const M06_M06_Angelina_virtual_states[] = {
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
    &M06_M06_Angelina_MeetingApproachState,
    &M06_M06_Angelina_FollowWaypointRouteState,
    &M06_M06_Angelina_GreetMaleAssassinState,
    &M06_M06_Angelina_SendPerceptionState,
};
const FUNCTIONCONTROLLER M06_M06_Angelina_FollowWaypointRouteState_run_fc = { M06_M06_Angelina_FollowWaypointRouteState_run, sizeof(M06_M06_Angelina_FollowWaypointRouteState_run_Frame), SC_LOCALS_SIZE(M06_M06_Angelina_FollowWaypointRouteState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_StartMeetingCutsceneState_enter_fc = { M06_M06_Angelina_StartMeetingCutsceneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_StartMeetingCutsceneState_run_fc = { M06_M06_Angelina_StartMeetingCutsceneState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_SendPerceptionState_run_fc = { M06_M06_Angelina_SendPerceptionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_StandIdleState_run_fc = { M06_M06_Angelina_StandIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_root_enter_fc = { M06_M06_Angelina_root_enter, sizeof(M06_M06_Angelina_root_enter_Frame), SC_LOCALS_SIZE(M06_M06_Angelina_root_enter_Frame, attachResultFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_GreetMaleAssassinState_run_fc = { M06_M06_Angelina_GreetMaleAssassinState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_MeetingApproachState_enter_fc = { M06_M06_Angelina_MeetingApproachState_enter, sizeof(M06_M06_Angelina_MeetingApproachState_enter_Frame), SC_LOCALS_SIZE(M06_M06_Angelina_MeetingApproachState_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_MeetingApproachState_run_fc = { M06_M06_Angelina_MeetingApproachState_run, sizeof(M06_M06_Angelina_MeetingApproachState_run_Frame), SC_LOCALS_SIZE(M06_M06_Angelina_MeetingApproachState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_WaitBeforePlayingAnimation_fc = { M06_M06_Angelina_WaitBeforePlayingAnimation, sizeof(M06_M06_Angelina_WaitBeforePlayingAnimation_Frame), SC_LOCALS_SIZE(M06_M06_Angelina_WaitBeforePlayingAnimation_Frame, waitUntil), 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_root_run_fc = { M06_M06_Angelina_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_MoveOnState_enter_fc = { M06_M06_Angelina_MoveOnState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_MoveOnState_run_fc = { M06_M06_Angelina_MoveOnState_run, sizeof(M06_M06_Angelina_MoveOnState_run_Frame), SC_LOCALS_SIZE(M06_M06_Angelina_MoveOnState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Angelina_TeaseMaleAssassinState_run_fc = { M06_M06_Angelina_TeaseMaleAssassinState_run, sizeof(M06_M06_Angelina_TeaseMaleAssassinState_run_Frame), SC_LOCALS_SIZE(M06_M06_Angelina_TeaseMaleAssassinState_run_Frame, firstTeaseResult), 0 };
const STATECONTROLLER M06_M06_Angelina_root = { &M06_M06_Angelina_root_run_fc, &M06_M06_Angelina_root_enter_fc, 0, 0, M06_M06_Angelina_functions, 1, 7, &M06_M06_Armedwalkie_root, 0 };
const STATECONTROLLER M06_M06_Angelina_FollowWaypointRouteState = { &M06_M06_Angelina_FollowWaypointRouteState_run_fc, 0, 0, 0, M06_M06_Angelina_functions, 2, 7, &M06_M06_Angelina_root, 0 };
const STATECONTROLLER M06_M06_Angelina_StartMeetingCutsceneState = { &M06_M06_Angelina_StartMeetingCutsceneState_run_fc, &M06_M06_Angelina_StartMeetingCutsceneState_enter_fc, 0, 0, M06_M06_Angelina_functions, 2, 7, &M06_M06_Angelina_root, 0 };
const STATECONTROLLER M06_M06_Angelina_SendPerceptionState = { &M06_M06_Angelina_SendPerceptionState_run_fc, 0, 0, 0, M06_M06_Angelina_functions, 2, 7, &M06_M06_Angelina_root, 0 };
const STATECONTROLLER M06_M06_Angelina_StandIdleState = { &M06_M06_Angelina_StandIdleState_run_fc, 0, 0, 0, M06_M06_Angelina_functions, 2, 7, &M06_M06_Angelina_root, 0 };
const STATECONTROLLER M06_M06_Angelina_GreetMaleAssassinState = { &M06_M06_Angelina_GreetMaleAssassinState_run_fc, 0, 0, 0, M06_M06_Angelina_functions, 2, 7, &M06_M06_Angelina_root, 0 };
const STATECONTROLLER M06_M06_Angelina_MeetingApproachState = { &M06_M06_Angelina_MeetingApproachState_run_fc, &M06_M06_Angelina_MeetingApproachState_enter_fc, 0, 0, M06_M06_Angelina_functions, 2, 7, &M06_M06_Angelina_root, 0 };
const STATECONTROLLER M06_M06_Angelina_MoveOnState = { &M06_M06_Angelina_MoveOnState_run_fc, &M06_M06_Angelina_MoveOnState_enter_fc, 0, 0, M06_M06_Angelina_functions, 2, 7, &M06_M06_Angelina_root, 0 };
const STATECONTROLLER M06_M06_Angelina_TeaseMaleAssassinState = { &M06_M06_Angelina_TeaseMaleAssassinState_run_fc, 0, 0, 0, M06_M06_Angelina_functions, 2, 7, &M06_M06_Angelina_root, 0 };
static const SCRIPTIMPORT M06_M06_Angelina_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Angelina_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Angelina = {
    "M06_M06_Angelina",
    sizeof(M06_M06_Angelina_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &M06_M06_Angelina_root,
    &__ob_script_M06_M06_Armedwalkie,
    M06_M06_Angelina_virtual_states,
    M06_M06_Angelina_ProcessMessage,
    M06_M06_Angelina_Initialize,
    M06_M06_Angelina_statics,
    M06_M06_Angelina_Imports,
    M06_M06_Angelina_StaticImports,
    M06_M06_Angelina_UnpackResources,
    M06_M06_Angelina_UnpackStaticResources,
    M06_M06_Angelina_properties
};

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M06_M06_Angelina_WaitBeforePlayingAnimation_Frame M06_M06_Angelina_WaitBeforePlayingAnimation;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    M06_M06_Levelcontrol_IsMoneyDelivered_Frame M06_M06_Levelcontrol_IsMoneyDelivered;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Angelina_FollowWaypointRouteState_run_Children;

f32 M06_M06_Angelina_FollowWaypointRouteState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 turnRes : 1;
        u8 checkRes : 1;
        u8 : 6;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        s32 walkieResB;
        s32 walkieResC;
        s32 walkieResE;
        s32 walkieResF;
        s32 walkieRes11;
        s32 walkieRes8;
        s32 walkieRes9;
        REF pathFollower;
    } AngelinaFrame;
    typedef char check_angelina_frame[(sizeof(void *) != 4 ||
                                          (SC_MEMBER_OFFSET(AngelinaFrame, walkieResB) == 0x18 &&
                                              SC_MEMBER_OFFSET(AngelinaFrame, walkieRes8) == 0x2C &&
                                              SC_MEMBER_OFFSET(AngelinaFrame, walkieRes9) == 0x30 &&
                                              SC_MEMBER_OFFSET(AngelinaFrame, pathFollower) == 0x34))
            ? 1
            : -1];
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 1];
        u8 quickTurn : 1;
        u8 : 7;
    } TurnFlagView;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 flags;
        u8 pad16[2];
        f32 tolerance;
        REF target;
    } TurnArgs;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    } PlayAnimArgs;
    typedef struct {
        u8 header[sizeof(LocalVarEntry) + 4];
        u8 wait : 1;
        u8 : 7;
    } WalkieBitView;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad19[3];
        const char *speech;
    } WalkieArgs;
    enum { BaseFrameSize = sizeof(M06_M06_Angelina_FollowWaypointRouteState_run_Children),
        SlotTurn = 50 };

    u16 frameSize = BaseFrameSize;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    M06_M06_Angelina_Variables *variables = pSS->m_pScriptVariables;
    volatile AngelinaFrame *vframe = (volatile AngelinaFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotTurn)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->pathFollower = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        {
            volatile TurnArgs *args = (volatile TurnArgs *)pFrame->m_pNextVariables;
            args->target = variables->currentWaypoint;
            ((volatile TurnFlagView *)args)->quickTurn = 0;
            ((TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, SlotTurn));
            return SC_CONTINUE;
        }
    case 2: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        vframeBits->turnRes = ((const TurnArgs *)args)->status.result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        return __ob_rt_alien_call(pSS, variables->coordinator, pFrame, 4U, &M06_M06_Levelcontrol_IsMoneyDelivered_fc);
    case 4:
        vframeBits->checkRes = *(const u8 *)&((Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode;
        if (!vframeBits->checkRes) {
            if (variables->step == 1) {
                variables->idleState = &Alllevels_Basefunc_FollowPathState;
                ScriptImports.Pathfollower__Setwaypointlist(vframe->pathFollower, 1);
            }
            {
                volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                args->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        case 5: {
            volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        case 6:
            if (variables->idleState != NULL) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
                __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 7:
        switch (variables->step) {
        case 1:
            ((WalkieArgs *)pFrame->m_pNextVariables)->speech = "/M06/Oneliners/FemaleAssassinOnTheMove/M06_FAOTM_08AssassinFem";
            ((WalkieBitView *)pFrame->m_pNextVariables)->wait = 1;
            __ob_rt_call(pSS, pFrame, 8, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        case 2:
            ((WalkieArgs *)pFrame->m_pNextVariables)->speech = "/M06/Oneliners/FemaleAssassinOnTheMove/M06_FAOTM_04AssassinFem";
            ((WalkieBitView *)pFrame->m_pNextVariables)->wait = 1;
            __ob_rt_call(pSS, pFrame, 9, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        case 3:
            ((WalkieArgs *)pFrame->m_pNextVariables)->speech = "/M06/Oneliners/FemaleAssassinOnTheMove/M06_FAOTM_05AssassinFem";
            ((WalkieBitView *)pFrame->m_pNextVariables)->wait = 1;
            __ob_rt_call(pSS, pFrame, 12, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        case 4:
            ((WalkieArgs *)pFrame->m_pNextVariables)->speech = "/M06/Oneliners/FemaleAssassinOnTheMove/M06_FAOTM_06AssassinFem";
            ((WalkieBitView *)pFrame->m_pNextVariables)->wait = 1;
            __ob_rt_call(pSS, pFrame, 15, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        }
after_step:
        if (variables->idleState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
            __ob_rt_call_state(pSS, pFrame, 18, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 8:
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        vframe->walkieRes8 = ((const volatile WalkieArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Pathfollower__Setwaypointlist(vframe->pathFollower, 1);
        goto after_step;
    case 9:
        vframe->walkieRes9 = ((const volatile WalkieArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 10, &M06_M06_Angelina_WaitBeforePlayingAnimation_fc);
        return SC_CONTINUE;
    case 10:
        ((WalkieArgs *)pFrame->m_pNextVariables)->speech = "/M06/Oneliners/FemaleAssassinOnTheMove/M06_FAOTM_02AssassinFem";
        ((WalkieBitView *)pFrame->m_pNextVariables)->wait = 1;
        __ob_rt_call(pSS, pFrame, 11, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 11:
        vframe->walkieResB = ((const volatile WalkieArgs *)pFrame->m_pNextVariables)->result;
        goto after_step;
    case 12:
        vframe->walkieResC = ((const volatile WalkieArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 13, &M06_M06_Angelina_WaitBeforePlayingAnimation_fc);
        return SC_CONTINUE;
    case 13:
        ((WalkieArgs *)pFrame->m_pNextVariables)->speech = "/M06/Oneliners/FemaleAssassinOnTheMove/M06_FAOTM_03AssassinFem";
        ((WalkieBitView *)pFrame->m_pNextVariables)->wait = 1;
        __ob_rt_call(pSS, pFrame, 14, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 14:
        vframe->walkieResE = ((const volatile WalkieArgs *)pFrame->m_pNextVariables)->result;
        goto after_step;
    case 15:
        vframe->walkieResF = ((const volatile WalkieArgs *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 16, &M06_M06_Angelina_WaitBeforePlayingAnimation_fc);
        return SC_CONTINUE;
    case 16:
        ((WalkieArgs *)pFrame->m_pNextVariables)->speech = "/M06/Oneliners/FemaleAssassinOnTheMove/M06_FAOTM_07AssassinFem";
        ((WalkieBitView *)pFrame->m_pNextVariables)->wait = 1;
        __ob_rt_call(pSS, pFrame, 17, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 17:
        vframe->walkieRes11 = ((const volatile WalkieArgs *)pFrame->m_pNextVariables)->result;
        goto after_step;
    case 18:
    default:
        break;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
    pFrame->m_lFunctionIndex = 1;
    if (!SF.CheckTimeout()) {
        goto resume;
    }
    return 0.0f;
}

f32 M06_M06_Angelina_StartMeetingCutsceneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Angelina_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Angelina_StartMeetingCutsceneState_run_Children;

f32 M06_M06_Angelina_StartMeetingCutsceneState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    s32 meetingFlags2;
    const STATECONTROLLER *nextState;
    u32 self;
    M06_M06_Angelina_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Angelina_StartMeetingCutsceneState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Angelina_StartMeetingCutsceneState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0x14;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        self = pSS->m_rThis;
        messageData = self;
        SF.SendCommand(pScriptVariables->cutSequence, MSG_cutsequence_startscene, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
    case 4:
        meetingFlags2 = pScriptVariables->meetingFlags;
        if (!(meetingFlags2 & 1) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 4;
            return SC_YIELD;
        }
        pScriptVariables->meetingFlags = meetingFlags2 & ~1;
    case 6:
    default:
loop_continue:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 5:
        nextState = pScriptVariables->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            goto loop_continue;
        }
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Angelina_SendPerceptionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    ScriptSendPerceptionFrame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptSendPerceptionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptSendPerceptionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
    case 2:
        next = (ScriptSendPerceptionFrame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next->type = ePerceptionType_Sound_Explosion;
        *(volatile s32 *)&next->level = eInterestlevel_Suspicious;
        *(volatile s32 *)&next->obj = 0;
        *(volatile s32 *)&next->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 3, &SendPerception_fc);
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

f32 M06_M06_Angelina_StandIdleState_run(ScriptState *pSS) {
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
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

typedef union {
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    M06_M06_Armedwalkie_root_enter_Frame M06_M06_Armedwalkie_root_enter;
} M06_M06_Angelina_root_enter_Children;

f32 M06_M06_Angelina_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M06_M06_Angelina_root_enter_Frame *frame;
    LocalVarEntry *child;
    M06_M06_Angelina_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Angelina_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Angelina_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Angelina_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->teaseCount = 1;
        pScriptVariables->step = 0;
        pScriptVariables->flag2B8_1 = 1;
        pScriptVariables->coordinator = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m06.m06_levelcontrol");
        pScriptVariables->moneyDeliveredTime = 0.0f;
        pScriptVariables->cutSequenceEnded = 0;
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->walkieItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResultFlags = (frame->attachResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &M06_M06_Angelina_StartMeetingCutsceneState;
        pScriptVariables->ignoreNotoriety = 1;
        if ((Alllevels_Perceptionconverter_savedDifficultyLevel) != 0) {
            frame->self = pSS->m_rThis;
            ScriptImports.Zhm3Actor__Removefrommap(*(volatile u32 *)&frame->self);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Angelina_Imports(ScriptState *pSS) {
    M06_M06_Angelina_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M06_M06_Armedwalkie_Imports(pSS);
    SF.Input(&pScriptVariables->victim, sizeof(pScriptVariables->victim));
    SF.Input(&pScriptVariables->expectedSuit, sizeof(pScriptVariables->expectedSuit));
    SF.Input(&pScriptVariables->cutSequence, sizeof(pScriptVariables->cutSequence));
}

f32 M06_M06_Angelina_GreetMaleAssassinState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_MakeActorVisible_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_MakeActorVisible_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/HMAsMaleAssassinMeetsFemaleAssassin/M06_HMAMAMFA_01AssassinFem");
        ((Alllevels_Human_MakeActorVisible_Frame *)pFrame->m_pNextVariables)->actor = (s32)(Alllevels_Perceptionconverter_savedHitman);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_MakeActorVisible_fc);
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

typedef union {
    M06_M06_Levelcontrol_IsMoneyDelivered_Frame M06_M06_Levelcontrol_IsMoneyDelivered;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Angelina_MeetingApproachState_enter_Children;

f32 M06_M06_Angelina_MeetingApproachState_enter(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    M06_M06_Angelina_MeetingApproachState_enter_Frame *frame;
    const volatile M06_M06_Angelina_MeetingApproachState_enter_Frame *vframe;
    LocalVarEntry *child;
    M06_M06_Angelina_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Angelina_MeetingApproachState_enter_Frame *)pFrame;
    vframe = (const volatile M06_M06_Angelina_MeetingApproachState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Angelina_MeetingApproachState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Angelina_MeetingApproachState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2B8_1 = 0;
        pScriptVariables->idleState = &M06_M06_Angelina_MeetingApproachState;
        return __ob_rt_alien_call(pSS, pScriptVariables->coordinator, pFrame, 2U, &M06_M06_Levelcontrol_IsMoneyDelivered_fc);
    case 2:
        next = pFrame->m_pNextVariables;
        frame->callResult = (vframe->callResult & 0xFE) | (((M06_M06_Levelcontrol_IsMoneyDelivered_Frame *)next)->result & 1);
        if (vframe->callResult & 1) {
            break;
        }
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        if (&Alllevels_Basefunc_FollowPathState != NULL) {
            ((ScriptStateChangeArguments *)next)->target = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Angelina_MeetingApproachState_run_Children;

f32 M06_M06_Angelina_MeetingApproachState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 options;
        u8 padding[3];
        const char *speech;
    } OnelinerArguments;
    typedef char check_oneliner_arguments[sizeof(void *) != 4 || sizeof(OnelinerArguments) == 0x20 ? 1 : -1];
    enum {
        ChildFrameSize = sizeof(M06_M06_Angelina_MeetingApproachState_run_Children),
        TensionSeconds = 25,
        WaitForSpeech = 1 << 0,
        CutSequenceEnded = 1 << 0
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M06_M06_Angelina_MeetingApproachState_run_Frame *meeting = (volatile M06_M06_Angelina_MeetingApproachState_run_Frame *)pFrame;
    M06_M06_Angelina_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    REF sender;
    REF victim;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        OnelinerArguments *oneliner = (OnelinerArguments *)pFrame->m_pNextVariables;
        ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)oneliner)->speech = "/M06/Oneliners/FemaleAssassinIsReady/M06_FAIR_01AssassinFem";
        oneliner->options |= WaitForSpeech;
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *path;
        meeting->speechResult = ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -1500.0f);
        path = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        path->target = variables->victim;
        path->followUp = NULL;
        path->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        meeting->pathResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next)->duration = TensionSeconds;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile Alllevels_Basefunc_FollowObjectRunning_Frame *approach = (volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->victim;
        approach->stopDistance = -400.0f;
        approach->followUp = NULL;
        approach->angleTol = 20.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    }
    case 5:
        variables->idleState = &M06_M06_Angelina_StandIdleState;
        meeting->approachResult = ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_stopfloats, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        sender = pSS->m_rThis;
        SF.SendCommand(variables->cutSequence, MSG_cutsequence_startscene, &sender, sender);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
    case 8:
        if (!(variables->meetingFlags & CutSequenceEnded) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 8;
            return SC_YIELD;
        }
        variables->meetingFlags &= ~CutSequenceEnded;
        victim = variables->victim;
        SF.SendScriptCommand(victim, MSG_m06_die, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Angelina_StandIdleState;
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

f32 M06_M06_Angelina_WaitBeforePlayingAnimation(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    M06_M06_Angelina_WaitBeforePlayingAnimation_Frame *frame;
    const volatile M06_M06_Angelina_WaitBeforePlayingAnimation_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Angelina_WaitBeforePlayingAnimation_Frame *)pFrame;
    vframe = (const volatile M06_M06_Angelina_WaitBeforePlayingAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->waitUntil = (f32)(ScriptImports.Engine__Gettime() + 10.0f);
    case 2:
    case 3:
    case 5:
        if (vframe->waitUntil <= ScriptImports.Engine__Gettime()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Angelina_on_cutend(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Angelina_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->cutSequenceEnded = 1;
}

void M06_M06_Angelina_on_m06_moneydelivered(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Angelina_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->moneyDeliveredTime = ScriptImports.Engine__Gettime();
}

void M06_M06_Angelina_on_m06_politicianat(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { s32 location; } LocationMessage;
    const M06_M06_Angelina_Variables *variables = pSS->m_pScriptVariables;
    const LocationMessage *politician = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    if (politician->location == variables->raymondLocation &&
        ScriptImports.Engine__Gettime() > variables->moneyDeliveredTime + 300.0f) {
        ((ScriptStateChangeArguments *)pFrame)->target = &M06_M06_Angelina_MeetingApproachState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M06_M06_Angelina_on_m06_raymondat(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m06_raymondat_Payload *payload = pData;
    ((M06_M06_Angelina_Variables *)pSS->m_pScriptVariables)->raymondLocation = payload->raymondLocation;
}

void M06_M06_Angelina_on_m06_tease(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M06_M06_Angelina_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->meetingFlags & 2) && ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Angelina_TeaseMaleAssassinState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M06_M06_Angelina_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const M06_M06_Angelina_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    const ScriptPerception *perception = pData;
    ePerceptionType type;

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    type = perception->type;
    if (type == ePerceptionType_Sound_Explosion) {
        ((ScriptStateChangeArguments *)pFrame)->target = &M06_M06_Angelina_SendPerceptionState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
    } else if (type == ePerceptionType_HitmanVisible &&
        variables->expectedSuit == ScriptImports.Silevelcontrol__Getcurrenthitmansuit()) {
        ((ScriptStateChangeArguments *)pFrame)->target = &M06_M06_Angelina_GreetMaleAssassinState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *pHandler = pSS->m_pMessageHandler;
            pSS->m_pMessageHandler = pHandler->m_pParentCreator;
            if (pHandler->ProcessMessage != NULL) {
                pHandler->ProcessMessage(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(pFrame);
}

void M06_M06_Angelina_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF waypoint;
        s32 notifyId;
    } WaypointNotifyMessage;
    enum { FinalWaypoint = 99 };
    M06_M06_Angelina_Variables *variables = pSS->m_pScriptVariables;
    const WaypointNotifyMessage *notice = pData;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    if (notice->notifyId == FinalWaypoint) {
        ((ScriptStateChangeArguments *)pFrame)->target = &M06_M06_Angelina_MoveOnState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
    } else {
        variables->step = notice->notifyId;
        ((ScriptStateChangeArguments *)pFrame)->target = &M06_M06_Angelina_FollowWaypointRouteState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M06_M06_Angelina_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cutend:
        M06_M06_Angelina_on_cutend(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M06_M06_Angelina_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_perception:
        M06_M06_Angelina_on_perception(pSS, msg, pData);
        return;
    case MSG_m06_moneydelivered:
        M06_M06_Angelina_on_m06_moneydelivered(pSS, msg, pData);
        return;
    case MSG_m06_raymondat:
        M06_M06_Angelina_on_m06_raymondat(pSS, msg, pData);
        return;
    case MSG_m06_politicianat:
        M06_M06_Angelina_on_m06_politicianat(pSS, msg, pData);
        return;
    case MSG_m06_tease:
        M06_M06_Angelina_on_m06_tease(pSS, msg, pData);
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

f32 M06_M06_Angelina_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M06_M06_Angelina_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Angelina_root_enter_fc);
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

void M06_M06_Angelina_StaticImports(ScriptState *pSS) {
}

void M06_M06_Angelina_Initialize(void) {
}

f32 M06_M06_Angelina_MoveOnState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Angelina_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    M06_M06_Levelcontrol_IsMoneyDelivered_Frame M06_M06_Levelcontrol_IsMoneyDelivered;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Angelina_MoveOnState_run_Children;

f32 M06_M06_Angelina_MoveOnState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Angelina_MoveOnState_run_Frame *frame;
    volatile M06_M06_Angelina_MoveOnState_run_Frame *vframe;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *next;
    LocalVarEntry *child;
    s32 *idleState;
    M06_M06_Angelina_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Angelina_MoveOnState_run_Frame *)pFrame;
    vframe = (volatile M06_M06_Angelina_MoveOnState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Angelina_MoveOnState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Angelina_MoveOnState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframe->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        ScriptImports.Pathfollower__Setwaypointlist(vframe->controller, 0);
        return __ob_rt_alien_call(pSS, pScriptVariables->coordinator, pFrame, 2U, &M06_M06_Levelcontrol_IsMoneyDelivered_fc);
    case 2:
        next = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        frame->callResult = (vframe->callResult & 0xFE) | (next->result & 1);
        if (vframe->callResult & 1) {
            next->speech = "/M06/Oneliners/FemaleAssassinOnTheMove/M06_FAOTM_01AssassinFem";
            next->speechFlags |= 1;
            __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        case 3:
            *(volatile ScriptArgumentWord *)&frame->speechResult = *(volatile ScriptArgumentWord *)&((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->result;
        }
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 5;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        idleState = ((s32 *)pScriptVariables->idleState);
        if (idleState != NULL) {
            *(s32 **)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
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
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Angelina_TeaseMaleAssassinState_run_Children;

f32 M06_M06_Angelina_TeaseMaleAssassinState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 options;
        u8 padding[3];
        const char *speech;
    } OnelinerArguments;
    typedef char check_oneliner_arguments[sizeof(void *) != 4 || sizeof(OnelinerArguments) == 0x20 ? 1 : -1];
    enum { ChildFrameSize = sizeof(M06_M06_Angelina_TeaseMaleAssassinState_run_Children),
        WaitForSpeech = 1 << 0,
        TeaseCount = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M06_M06_Angelina_TeaseMaleAssassinState_run_Frame *tease = (volatile M06_M06_Angelina_TeaseMaleAssassinState_run_Frame *)pFrame;
    M06_M06_Angelina_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->teaseCount > TeaseCount) {
            variables->teaseCount = 1;
        }
        switch (variables->teaseCount++) {
        case 1: {
            OnelinerArguments *oneliner = (OnelinerArguments *)pFrame->m_pNextVariables;
            ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)oneliner)->speech = "/M06/Oneliners/FemaleAssassinTeasesMaleAssassin/M06_MATFA_01AssassinFem";
            oneliner->options |= WaitForSpeech;
            __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        }
        case 3: {
            OnelinerArguments *oneliner = (OnelinerArguments *)pFrame->m_pNextVariables;
            ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)oneliner)->speech = "/M06/Oneliners/FemaleAssassinTeasesMaleAssassin/M06_MATFA_03AssassinFem";
            oneliner->options |= WaitForSpeech;
            __ob_rt_call(pSS, pFrame, 4, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        }
        case 2: {
            OnelinerArguments *oneliner = (OnelinerArguments *)pFrame->m_pNextVariables;
            ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)oneliner)->speech = "/M06/Oneliners/FemaleAssassinTeasesMaleAssassin/M06_MATFA_02AssassinFem";
            oneliner->options |= WaitForSpeech;
            __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
            return SC_CONTINUE;
        }
        }
return_to_previous_state:
        if (variables->idleState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 2:
        tease->firstTeaseResult = ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->result;
        goto return_to_previous_state;
    case 3:
        tease->secondTeaseResult = ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->result;
        goto return_to_previous_state;
    case 4:
        tease->thirdTeaseResult = ((volatile M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables)->result;
        goto return_to_previous_state;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M06_M06_Angelina_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Angelina_UnpackStaticResources(ScriptState *pSS) {
}
