#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M13_JOURNALIST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 journalistFlags; \
        struct { \
            u8 pleadedWithHitman : 1; \
            u8 itemDropped : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF interestSource; \
    REF initialWaypoint; \
    REF walkWaypoint; \
    REF followTarget; \
    REF heldItem; \
    REF leader; \
    REF wheelchairGuard; \
    REF targetObject; \
    s32 wheelchairGuardState; \
    anim panicClip; \
    u8 unknown2BA[2];

typedef struct {
    M13_JOURNALIST_VARIABLES
} M13_Journalist_Variables;
typedef char check_m13_journalist_variables[(sizeof(void *) != 4 || sizeof(M13_Journalist_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    const FUNCTIONCONTROLLER *callback;
    union {
        u32 extraFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 flag1C_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 leaderSpeed;
    f32 selfSpeed;
    f32 distanceToTarget;
    f32 speedAdjust;
    f32 speedMultiplier;
    u8 unknown34[12];
    v3 unknown40;
    s32 walkFailed;
    v3 unknown50;
} M13_Journalist_FollowLeader_Frame;
typedef char check_m13_journalist_followleader_frame[(sizeof(void *) != 4 || sizeof(M13_Journalist_FollowLeader_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M13_Journalist_AskForHelp_Frame;
typedef char check_m13_journalist_askforhelp_frame[(sizeof(void *) != 4 || sizeof(M13_Journalist_AskForHelp_Frame) == 0x18) ? 1 : -1];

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
} M13_Journalist_root_enter_Frame;
typedef char check_m13_journalist_root_enter_frame[(sizeof(void *) != 4 || sizeof(M13_Journalist_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M13_Journalist_PanicState_run_Frame;
typedef char check_m13_journalist_panicstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Journalist_PanicState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[2];
    u8 unknown17;
} M13_Journalist_PleadWithHitmanState_run_Frame;
typedef char check_m13_journalist_pleadwithhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Journalist_PleadWithHitmanState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 followResult;
    s32 moveResult;
} M13_Journalist_FollowLeaderState_run_Frame;
typedef char check_m13_journalist_followleaderstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Journalist_FollowLeaderState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M13_Journalist_WalkToWaypointState_run_Frame;
typedef char check_m13_journalist_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Journalist_WalkToWaypointState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StopMovingAtDistance_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
extern anim Alllevels_Human_savedAnim_AI_Surrender;
extern anim Alllevels_Human_savedAnim_AI_Surrender_Crouch;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M13_Journalist_PanicState_enter_fc;
const FUNCTIONCONTROLLER M13_Journalist_PanicState_run_fc;
const STATECONTROLLER M13_Journalist_PanicState;
const FUNCTIONCONTROLLER M13_Journalist_PleadWithHitmanState_run_fc;
const STATECONTROLLER M13_Journalist_PleadWithHitmanState;
const FUNCTIONCONTROLLER M13_Journalist_root_enter_fc;
const FUNCTIONCONTROLLER M13_Journalist_FollowLeader_fc;
const FUNCTIONCONTROLLER M13_Journalist_WaitForLeaderState_enter_fc;
const FUNCTIONCONTROLLER M13_Journalist_FollowLeaderState_enter_fc;
const FUNCTIONCONTROLLER M13_Journalist_FollowLeaderState_destroy_fc;
const FUNCTIONCONTROLLER M13_Journalist_FollowLeaderState_run_fc;
const STATECONTROLLER M13_Journalist_FollowLeaderState;
const FUNCTIONCONTROLLER M13_Journalist_WaitForLeaderState_run_fc;
const STATECONTROLLER M13_Journalist_WaitForLeaderState;
const FUNCTIONCONTROLLER M13_Journalist_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M13_Journalist_WalkToWaypointState_run_fc;
const STATECONTROLLER M13_Journalist_WalkToWaypointState;
const FUNCTIONCONTROLLER M13_Journalist_AskForHelp_fc;
const FUNCTIONCONTROLLER M13_Journalist_root_run_fc;
const STATECONTROLLER M13_Journalist_root;
const FUNCTIONCONTROLLER M13_Journalist_SignalPanicState_enter_fc;
const STATECONTROLLER M13_Journalist_SignalPanicState;
f32 M13_Journalist_PanicState_enter(ScriptState *pSS);
void M13_Journalist_PanicState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_PanicState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Journalist_PanicState_run(ScriptState *pSS);
f32 M13_Journalist_PleadWithHitmanState_run(ScriptState *pSS);
f32 M13_Journalist_root_enter(ScriptState *pSS);
f32 M13_Journalist_FollowLeader(ScriptState *pSS);
void M13_Journalist_Imports(ScriptState *pSS);
void M13_Journalist_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Journalist_WaitForLeaderState_enter(ScriptState *pSS);
f32 M13_Journalist_FollowLeaderState_enter(ScriptState *pSS);
f32 M13_Journalist_FollowLeaderState_destroy(ScriptState *pSS);
void M13_Journalist_FollowLeaderState_on_talkpointreached(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_FollowLeaderState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Journalist_FollowLeaderState_run(ScriptState *pSS);
void M13_Journalist_WaitForLeaderState_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_WaitForLeaderState_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_WaitForLeaderState_on_walktorefcommand(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_WaitForLeaderState_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_WaitForLeaderState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Journalist_WaitForLeaderState_run(ScriptState *pSS);
f32 M13_Journalist_WalkToWaypointState_enter(ScriptState *pSS);
void M13_Journalist_WalkToWaypointState_on_walktorefcommand(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_WalkToWaypointState_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Journalist_WalkToWaypointState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Journalist_WalkToWaypointState_run(ScriptState *pSS);
void M13_Journalist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Journalist_AskForHelp(ScriptState *pSS);
f32 M13_Journalist_root_run(ScriptState *pSS);
void M13_Journalist_StaticImports(ScriptState *pSS);
void M13_Journalist_Initialize(void);
f32 M13_Journalist_SignalPanicState_enter(ScriptState *pSS);
void M13_Journalist_UnpackResources(ScriptState *pSS);
void M13_Journalist_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M13_Journalist_functions[] = {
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
    &M13_Journalist_AskForHelp_fc,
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
enum {
    VSlot_EnterIdle = 3,
    VSlot_WalkToLocation = 20,
    VSlot_WalkToPosition = 23
};
static const STATECONTROLLER *const M13_Journalist_virtual_states[] = {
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
    &M13_Journalist_PleadWithHitmanState,
    &M13_Journalist_WaitForLeaderState,
};
const FUNCTIONCONTROLLER M13_Journalist_PanicState_enter_fc = { M13_Journalist_PanicState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Journalist_PanicState_run_fc = { M13_Journalist_PanicState_run, sizeof(M13_Journalist_PanicState_run_Frame), SC_LOCALS_SIZE(M13_Journalist_PanicState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M13_Journalist_PleadWithHitmanState_run_fc = { M13_Journalist_PleadWithHitmanState_run, sizeof(M13_Journalist_PleadWithHitmanState_run_Frame), SC_LOCALS_SIZE(M13_Journalist_PleadWithHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M13_Journalist_root_enter_fc = { M13_Journalist_root_enter, sizeof(M13_Journalist_root_enter_Frame), SC_LOCALS_SIZE(M13_Journalist_root_enter_Frame, unknown17), 0 };
static unsigned short M13_Journalist_FollowLeader_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M13_Journalist_FollowLeader_Frame, callback), SC_MEMBER_END(M13_Journalist_FollowLeader_Frame, callback), FIXUP_END };
const FUNCTIONCONTROLLER M13_Journalist_FollowLeader_fc = { M13_Journalist_FollowLeader, sizeof(M13_Journalist_FollowLeader_Frame), SC_LOCALS_SIZE(M13_Journalist_FollowLeader_Frame, extraFlags), M13_Journalist_FollowLeader_fc_strings };
const FUNCTIONCONTROLLER M13_Journalist_WaitForLeaderState_enter_fc = { M13_Journalist_WaitForLeaderState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Journalist_FollowLeaderState_enter_fc = { M13_Journalist_FollowLeaderState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Journalist_FollowLeaderState_destroy_fc = { M13_Journalist_FollowLeaderState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Journalist_FollowLeaderState_run_fc = { M13_Journalist_FollowLeaderState_run, sizeof(M13_Journalist_FollowLeaderState_run_Frame), SC_LOCALS_SIZE(M13_Journalist_FollowLeaderState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M13_Journalist_WaitForLeaderState_run_fc = { M13_Journalist_WaitForLeaderState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Journalist_WalkToWaypointState_enter_fc = { M13_Journalist_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Journalist_WalkToWaypointState_run_fc = { M13_Journalist_WalkToWaypointState_run, sizeof(M13_Journalist_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M13_Journalist_WalkToWaypointState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M13_Journalist_AskForHelp_fc = { M13_Journalist_AskForHelp, sizeof(M13_Journalist_AskForHelp_Frame), SC_LOCALS_SIZE(M13_Journalist_AskForHelp_Frame, roll), 0 };
const FUNCTIONCONTROLLER M13_Journalist_root_run_fc = { M13_Journalist_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Journalist_SignalPanicState_enter_fc = { M13_Journalist_SignalPanicState_enter, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M13_Journalist_root = { &M13_Journalist_root_run_fc, &M13_Journalist_root_enter_fc, 0, 0, M13_Journalist_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M13_Journalist_PanicState = { &M13_Journalist_PanicState_run_fc, &M13_Journalist_PanicState_enter_fc, 0, M13_Journalist_PanicState_messages, M13_Journalist_functions, 2, 5, &M13_Journalist_root, 0 };
const STATECONTROLLER M13_Journalist_PleadWithHitmanState = { &M13_Journalist_PleadWithHitmanState_run_fc, 0, 0, 0, M13_Journalist_functions, 2, 5, &M13_Journalist_root, 0 };
const STATECONTROLLER M13_Journalist_FollowLeaderState = { &M13_Journalist_FollowLeaderState_run_fc, &M13_Journalist_FollowLeaderState_enter_fc, &M13_Journalist_FollowLeaderState_destroy_fc, M13_Journalist_FollowLeaderState_messages, M13_Journalist_functions, 3, 5, &M13_Journalist_WaitForLeaderState, 0 };
const STATECONTROLLER M13_Journalist_WaitForLeaderState = { &M13_Journalist_WaitForLeaderState_run_fc, &M13_Journalist_WaitForLeaderState_enter_fc, 0, M13_Journalist_WaitForLeaderState_messages, M13_Journalist_functions, 2, 5, &M13_Journalist_root, 0 };
const STATECONTROLLER M13_Journalist_WalkToWaypointState = { &M13_Journalist_WalkToWaypointState_run_fc, &M13_Journalist_WalkToWaypointState_enter_fc, 0, M13_Journalist_WalkToWaypointState_messages, M13_Journalist_functions, 3, 5, &M13_Journalist_WaitForLeaderState, 0 };
const STATECONTROLLER M13_Journalist_SignalPanicState = { &SuspendState_run_fc, &M13_Journalist_SignalPanicState_enter_fc, 0, 0, M13_Journalist_functions, 2, 5, &M13_Journalist_root, 0 };
static const SCRIPTIMPORT M13_Journalist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M13_Journalist_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 needsInitialMove : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M13_Journalist_FollowLeaderState_Variables;
typedef char check_m13_journalist_followleaderstate_variables[(sizeof(void *) != 4 || sizeof(M13_Journalist_FollowLeaderState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 flags0Pad[3];
    u8 unknown4[56];
} M13_Journalist_WaitForLeaderState_Variables;
typedef char check_m13_journalist_waitforleaderstate_variables[(sizeof(void *) != 4 || sizeof(M13_Journalist_WaitForLeaderState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M13_Journalist_FollowLeaderState_Variables followLeaderState;
    M13_Journalist_WaitForLeaderState_Variables waitForLeaderState;
    Alllevels_Civilian_StateVariables inherited;
} M13_Journalist_StateVariables;

const SCRIPTCREATOR __ob_script_M13_Journalist = {
    "M13_Journalist",
    sizeof(M13_Journalist_Variables),
    sizeof(M13_Journalist_StateVariables),
    &M13_Journalist_root,
    &__ob_script_Alllevels_Civilian,
    M13_Journalist_virtual_states,
    M13_Journalist_ProcessMessage,
    M13_Journalist_Initialize,
    M13_Journalist_statics,
    M13_Journalist_Imports,
    M13_Journalist_StaticImports,
    M13_Journalist_UnpackResources,
    M13_Journalist_UnpackStaticResources,
    M13_Journalist_properties
};



f32 M13_Journalist_PanicState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Journalist_Variables *pScriptVariables;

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

void M13_Journalist_PanicState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if (payload->type != ePerceptionType_InterestPoint) {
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

void M13_Journalist_PanicState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M13_Journalist_PanicState_on_perception(pSS, msg, pData);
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
} M13_Journalist_PanicState_run_Children;

f32 M13_Journalist_PanicState_run(ScriptState *pSS) {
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
    const M13_Journalist_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Journalist_PanicState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Journalist_PanicState_run_Children);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_StopMovingAtDistance_Frame Alllevels_Human_StopMovingAtDistance;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M13_Journalist_PleadWithHitmanState_run_Children;

f32 M13_Journalist_PleadWithHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Journalist_PleadWithHitmanState_run_Frame *frame;
    volatile M13_Journalist_PleadWithHitmanState_run_Frame *vframe;
    LocalVarEntry *child;
    M13_Journalist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Journalist_PleadWithHitmanState_run_Frame *)pFrame;
    vframe = (volatile M13_Journalist_PleadWithHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Journalist_PleadWithHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Journalist_PleadWithHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_StopMovingAtDistance_Frame *)pFrame->m_pNextVariables)->radius = 70.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_StopMovingAtDistance_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_AI_Surrender_Crouch;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        pScriptVariables->pleadedWithHitman = 1;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M13/Dialogue/JournalistPleadsWithHM/M13_JPWHM_01Journalist");
    case 5:
    case 6:
    case 8:
        if (!ScriptImports.Zgeom__Isinview(pSS->m_rThis)) {
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_AI_Surrender;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 10:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_FleeFromThreatState;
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

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M13_Journalist_root_enter_Children;

f32 M13_Journalist_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M13_Journalist_root_enter_Frame *frame;
    LocalVarEntry *child;
    M13_Journalist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Journalist_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Journalist_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Journalist_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->wheelchairGuardState = 0;
        pScriptVariables->interestSource = 0;
        pScriptVariables->itemDropped = 0;
        pScriptVariables->panicClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Bang_Door");
        pScriptVariables->pleadedWithHitman = 0;
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->heldItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResult = (frame->attachResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &M13_Journalist_WaitForLeaderState;
        ScriptImports.Zhm3Actor__Setneed(pSS->m_rThis, eNeed_INTEREST, 100.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Journalist_FollowLeader(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FollowFlagBits;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *callback;
        FollowFlagBits flags;
        u8 pad1D[3];
        f32 leaderSpeed;
        f32 selfSpeed;
        f32 distanceToTarget;
        f32 speedAdjust;
        f32 speedMultiplier;
        v3 actorPos;
        v3 targetPos;
        s32 walkFailed;
        v3 savedTargetPos;
    } JournalistFollowFrame;
    typedef struct {
        LocalVarEntry header;
        FollowFlagBits result;
        u8 pad15[3];
        v3 destination;
    } MoveToPosArguments;
    typedef char check_jf_frames[(sizeof(void *) != 4 ||
                                     (sizeof(JournalistFollowFrame) == 0x5C && sizeof(MoveToPosArguments) == 0x24))
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Journalist_Variables *variables = pSS->m_pScriptVariables;
    JournalistFollowFrame *frame = (JournalistFollowFrame *)pFrame;
    volatile JournalistFollowFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 nextSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition)->m_lInputSize;
        if (vframe->callback != NULL) {
            u32 cbSize = vframe->callback->m_lInputSize;
            if (nextSize < cbSize) {
                nextSize = cbSize;
            }
        }
        if (nextSize != 0) {
            LocalVarEntry *next = SF.Alloc(nextSize);
            pFrame->m_pNextVariables = next;
            if (next == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = nextSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Scene__Getobjectposition(&frame->savedTargetPos, variables->targetObject);
        {
            const FUNCTIONCONTROLLER *moveFn = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition);
            vframe->speedMultiplier = 1.0f;
            vframe->speedAdjust = 1.0f;
            ((MoveToPosArguments *)vframe->header.m_pNextVariables)->destination = *(const volatile v3 *)&frame->savedTargetPos;
            __ob_rt_call(pSS, pFrame, 2, moveFn);
            return SC_CONTINUE;
        }
    case 2:
        vframe->flags.b0 = ((const MoveToPosArguments *)pFrame->m_pNextVariables)->result.b0;
    case 3:
    case 4:
    case 8:
poll_loop:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ScriptImports.Zgeom__Getposition(&frame->actorPos, pSS->m_rThis);
        ScriptImports.Scene__Getobjectposition(&frame->targetPos, variables->targetObject);
        frame->distanceToTarget = ScriptImports.Math__Vdist(&frame->actorPos, &frame->targetPos);
        vframe->speedAdjust = 1.0f;
        if (220.0f < vframe->distanceToTarget || vframe->distanceToTarget < 180.0f) {
            if (220.0f < vframe->distanceToTarget) {
                vframe->speedAdjust = 1.05f;
            } else if (vframe->distanceToTarget < 180.0f) {
                vframe->speedAdjust = 0.95f;
            }
        }
        frame->leaderSpeed = ScriptImports.Zactor__Getactorspeed(pSS->m_rThis, variables->leader);
        frame->selfSpeed = ScriptImports.Zactor__Getactorspeed(pSS->m_rThis, pSS->m_rThis);
        if (vframe->selfSpeed * vframe->selfSpeed < 0.0001f) {
            frame->selfSpeed = 1.0f;
        }
        frame->speedMultiplier = vframe->speedMultiplier * ((vframe->leaderSpeed / vframe->selfSpeed) * vframe->speedAdjust);
        if (vframe->speedMultiplier < 0.4f) {
            frame->speedMultiplier = 0.4f;
        }
        if (2.0f < vframe->speedMultiplier) {
            frame->speedMultiplier = 2.0f;
        }
        ScriptImports.Zactor__Setmovespeedmultiplier(pSS->m_rThis, vframe->speedMultiplier);
        if (50.0f < ScriptImports.Math__Vdist(&frame->savedTargetPos, &frame->targetPos) || variables->pathStatus != 0) {
            ScriptImports.Math__Vcpy(&frame->savedTargetPos, &frame->targetPos);
            ((volatile MoveToPosArguments *)pFrame->m_pNextVariables)->destination = *(const volatile v3 *)&frame->targetPos;
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
            return SC_CONTINUE;
        } else {
            pFrame->m_lFunctionIndex = 7;
            return 0.3f;
        }
    case 6:
        vframe->flags.b1 = ((const MoveToPosArguments *)pFrame->m_pNextVariables)->result.b0;
        if (vframe->flags.b1) {
            pFrame->m_lFunctionIndex = 7;
            return 0.3f;
        }
        frame->walkFailed = 1;
        frame->result = vframe->walkFailed;
        break;
    case 7:
        if (vframe->callback != NULL) {
            __ob_rt_call(pSS, pFrame, 8, vframe->callback);
            return SC_CONTINUE;
        }
        goto poll_loop;
    case 9:
        frame->result = variables->pathStatus;
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

void M13_Journalist_Imports(ScriptState *pSS) {
    M13_Journalist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->heldItem, sizeof(pScriptVariables->heldItem));
    SF.Input(&pScriptVariables->wheelchairGuard, sizeof(pScriptVariables->wheelchairGuard));
    SF.Input(&pScriptVariables->leader, sizeof(pScriptVariables->leader));
    SF.Input(&pScriptVariables->targetObject, sizeof(pScriptVariables->targetObject));
    SF.Input(&pScriptVariables->walkWaypoint, sizeof(pScriptVariables->walkWaypoint));
    SF.Input(&pScriptVariables->initialWaypoint, sizeof(pScriptVariables->initialWaypoint));
}

void M13_Journalist_on_checkdistanceenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M13_Journalist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (((u32)pScriptVariables->perception.level >= eInterestlevel_Threatening) && !(pScriptVariables->journalistFlags & 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Journalist_PleadWithHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M13_Journalist_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    M13_Journalist_Variables *variables = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_InterestPoint) {
        ((ScriptStateTransitionFrame *)frame)->target = &M13_Journalist_PanicState;
        variables->interestSource = perception->source;
        __ob_rt_call_state(pSS, frame, 10, &__ob_rt_change_state);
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

f32 M13_Journalist_WaitForLeaderState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Journalist_WaitForLeaderState_Variables *pStateVariables;
    M13_Journalist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->stateFlags |= 1;
        pScriptVariables->idleState = &M13_Journalist_WaitForLeaderState;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Journalist_FollowLeaderState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Journalist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Journalist_FollowLeaderState;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Journalist_FollowLeaderState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Journalist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSet = eMoveSet_NORMAL;
    }
    return __ob_rt_return(pSS);
}

void M13_Journalist_FollowLeaderState_on_talkpointreached(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Journalist_WaitForLeaderState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Journalist_FollowLeaderState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_talkpointreached:
        M13_Journalist_FollowLeaderState_on_talkpointreached(pSS, msg, pData);
        return;
    }
    M13_Journalist_WaitForLeaderState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M13_Journalist_FollowLeader_Frame M13_Journalist_FollowLeader;
} M13_Journalist_FollowLeaderState_run_Children;

f32 M13_Journalist_FollowLeaderState_run(ScriptState *pSS) {
    typedef struct {
        u8 needsInitialMove : 1;
        u8 : 7;
    } JournalistState4State;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 virtualResult;
        u8 pad15[3];
        s32 followResult;
        s32 moveResult;
    } JournalistState4Frame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        struct { u8 runFollowUp : 1; } flags;
        u8 pad19[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveWaypointArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF target;
    } VirtualFollowArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *callback;
    } FollowLoopArguments;

    u16 frameSize = sizeof(M13_Journalist_FollowLeaderState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M13_Journalist_Variables *variables = pSS->m_pScriptVariables;
    JournalistState4State *state = pSS->m_pStateVariables;
    JournalistState4Frame *frame = (JournalistState4Frame *)pFrame;
    volatile JournalistState4Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 vSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation)->m_lInputSize;
        if (frameSize < vSize) {
            frameSize = vSize;
        }
        LocalVarEntry *next = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (state->needsInitialMove) {
            state->needsInitialMove = 0;
            pFrame->m_lFunctionIndex = 2;
            return 1.0f;
        case 2: {
            volatile MoveWaypointArguments *moveArgs = (volatile MoveWaypointArguments *)pFrame->m_pNextVariables;
            moveArgs->waypoint = variables->initialWaypoint;
            moveArgs->followUp = NULL;
            moveArgs->flags.runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        case 3:
            vframe->moveResult = ((const MoveWaypointArguments *)pFrame->m_pNextVariables)->result;
        }
        ((VirtualFollowArguments *)pFrame->m_pNextVariables)->target = variables->followTarget;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
        return SC_CONTINUE;
    case 4:
        vframe->virtualResult.b0 = ((const VirtualFollowArguments *)pFrame->m_pNextVariables)->result.b0;
        ((FollowLoopArguments *)pFrame->m_pNextVariables)->callback = NULL;
        __ob_rt_call(pSS, pFrame, 5, &M13_Journalist_FollowLeader_fc);
        return SC_CONTINUE;
    case 5:
        vframe->followResult = ((const FollowLoopArguments *)pFrame->m_pNextVariables)->result;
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

void M13_Journalist_WaitForLeaderState_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M13_Journalist_Variables, journalistFlags)];
        int : 1;
        int itemDropped : 1;
        int : 30;
        REF interestSource;
        u8 beforeHeldItem[SC_MEMBER_OFFSET(M13_Journalist_Variables, heldItem) - SC_MEMBER_OFFSET(M13_Journalist_Variables, initialWaypoint)];
        REF heldItem;
        u8 beforePanicClip[SC_MEMBER_OFFSET(M13_Journalist_Variables, panicClip) - SC_MEMBER_OFFSET(M13_Journalist_Variables, leader)];
        anim panicClip;
    } JournalistVariables;
    typedef char check_journalist_layout[(sizeof(void *) != 4 ||
                                             sizeof(JournalistVariables) == 0x2BC)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF actor;
        REF item;
        u8 flags;
    } ItemDetachArguments;
    typedef char check_item_detach_layout[(sizeof(void *) != 4 ||
                                              sizeof(ItemDetachArguments) == 0x24)
            ? 1
            : -1];
    JournalistVariables *variables = pSS->m_pScriptVariables;
    ItemDetachArguments *detach = SF.Alloc(sizeof(ItemDetachArguments));
    volatile u8 detached;

    if (detach == NULL) {
        ZDebugBreak();
    }
    if (!variables->itemDropped) {
        variables->itemDropped = 1;
        {
            Alllevels_Human_DetachItemFromLeftHand_Frame *args = (Alllevels_Human_DetachItemFromLeftHand_Frame *)detach;
            args->actor = pSS->m_rThis;
            args->item = variables->heldItem;
        }
        __ob_rt_call(pSS, &detach->header, 6, &Alllevels_Human_DetachItemFromLeftHand_fc);
        detached = detach->result;
    }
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
    SF.Free(detach);
}

void M13_Journalist_WaitForLeaderState_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M13_Journalist_Variables, journalistFlags)];
        int : 1;
        int itemDropped : 1;
        int : 30;
        REF interestSource;
        u8 beforeHeldItem[SC_MEMBER_OFFSET(M13_Journalist_Variables, heldItem) - SC_MEMBER_OFFSET(M13_Journalist_Variables, initialWaypoint)];
        REF heldItem;
        u8 beforePanicClip[SC_MEMBER_OFFSET(M13_Journalist_Variables, panicClip) - SC_MEMBER_OFFSET(M13_Journalist_Variables, leader)];
        anim panicClip;
    } JournalistVariables;
    typedef char check_journalist_layout[(sizeof(void *) != 4 ||
                                             sizeof(JournalistVariables) == 0x2BC)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 result;
        REF actor;
        REF item;
        u8 flags;
    } ItemDetachArguments;
    typedef char check_item_detach_layout[(sizeof(void *) != 4 ||
                                              sizeof(ItemDetachArguments) == 0x24)
            ? 1
            : -1];
    JournalistVariables *variables = pSS->m_pScriptVariables;
    ItemDetachArguments *detach = SF.Alloc(sizeof(ItemDetachArguments));
    volatile u8 detached;

    if (detach == NULL) {
        ZDebugBreak();
    }
    if (!variables->itemDropped) {
        variables->itemDropped = 1;
        {
            Alllevels_Human_DetachItemFromLeftHand_Frame *args = (Alllevels_Human_DetachItemFromLeftHand_Frame *)detach;
            args->actor = pSS->m_rThis;
            args->item = variables->heldItem;
        }
        __ob_rt_call(pSS, &detach->header, 7, &Alllevels_Human_DetachItemFromLeftHand_fc);
        detached = detach->result;
    }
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
    SF.Free(detach);
}

void M13_Journalist_WaitForLeaderState_on_walktorefcommand(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_walktorefcommand_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M13_Journalist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->followTarget = payload->followTarget;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Journalist_FollowLeaderState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Journalist_WaitForLeaderState_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Journalist_WalkToWaypointState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M13_Journalist_WaitForLeaderState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actorpushed:
        M13_Journalist_WaitForLeaderState_on_actorpushed(pSS, msg, pData);
        return;
    case MSG_walktorefcommand:
        M13_Journalist_WaitForLeaderState_on_walktorefcommand(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M13_Journalist_WaitForLeaderState_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_actorpushedfalling:
        M13_Journalist_WaitForLeaderState_on_actorpushedfalling(pSS, msg, pData);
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

f32 M13_Journalist_WaitForLeaderState_run(ScriptState *pSS) {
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

f32 M13_Journalist_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Journalist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Journalist_WalkToWaypointState;
    }
    return __ob_rt_return(pSS);
}

void M13_Journalist_WalkToWaypointState_on_walktorefcommand(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M13_Journalist_WalkToWaypointState_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Journalist_FollowLeaderState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Journalist_WalkToWaypointState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M13_Journalist_WalkToWaypointState_on_waypointnotify(pSS, MSG_waypointnotify, pData);
        return;
    case MSG_walktorefcommand:
        M13_Journalist_WalkToWaypointState_on_walktorefcommand(pSS, MSG_walktorefcommand, pData);
        return;
    }
    M13_Journalist_WaitForLeaderState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M13_Journalist_WalkToWaypointState_run_Children;

f32 M13_Journalist_WalkToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Journalist_WalkToWaypointState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M13_Journalist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Journalist_WalkToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Journalist_WalkToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Journalist_WalkToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->walkWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next2)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M13_Journalist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkdistanceenter:
        M13_Journalist_on_checkdistanceenter(pSS, MSG_checkdistanceenter, pData);
        return;
    case MSG_perception:
        M13_Journalist_on_perception(pSS, MSG_perception, pData);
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

f32 M13_Journalist_AskForHelp(ScriptState *pSS) {

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Journalist_Variables *variables = pSS->m_pScriptVariables;
    M13_Journalist_AskForHelp_Frame *frame = (M13_Journalist_AskForHelp_Frame *)pFrame;
    volatile M13_Journalist_AskForHelp_Frame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((variables->perception.level) >= 4U) {
            if (0.5f < ScriptImports.Engine__Random()) {
                frame->roll = ScriptImports.Engine__Random();
                if (vframe->roll < 0.5f) {
                    if (vframe->roll < 0.25f) {
                        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PANIC, eAudioEvent_HELPREQUEST);
                    } else {
                        ScriptImports.Zhm3Actor__Generateaudioevent(pSS->m_rThis, eAudioEvent_HELPREQUEST);
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis,
                            "/M13/Oneliners/JournalistHorrifiedByViolence/M13_JHBV_01Journalist");
                    }
                } else {
                    if (vframe->roll < 0.75f) {
                        ScriptImports.Zhm3Actor__Generateaudioevent(pSS->m_rThis, eAudioEvent_HELPREQUEST);
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis,
                            "/M13/Oneliners/JournalistHorrifiedByViolence/M13_JHBV_02Journalist");
                    } else {
                        ScriptImports.Zhm3Actor__Generateaudioevent(pSS->m_rThis, eAudioEvent_HELPREQUEST);
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis,
                            "/M13/Oneliners/JournalistHorrifiedByViolence/M13_JHBV_03Journalist");
                    }
                }
            } else {
                ScriptImports.Zhm3Actor__Generateaudioevent(pSS->m_rThis, eAudioEvent_HELPREQUEST);
            }
        } else {
            ScriptImports.Zhm3Actor__Generateaudioevent(pSS->m_rThis, eAudioEvent_HELPREQUEST);
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Journalist_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M13_Journalist_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M13_Journalist_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Journalist_SignalPanicState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M13_Journalist_StaticImports(ScriptState *pSS) {
}

void M13_Journalist_Initialize(void) {
}

f32 M13_Journalist_SignalPanicState_enter(ScriptState *pSS) {
    s64 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 result;
    s32 resume;
    u32 inputSize;
    u32 self;
    M13_Journalist_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->wheelchairGuardState = SF.FindScriptStateByRef(pScriptVariables->wheelchairGuard, "m13.wheelchairguy");
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 2:
        self = pSS->m_rThis;
        messageData = 0;
        SF.SendCommand(self, MSG_wcgpanic, &messageData, self);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
        break;
    case 3:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        result = __ob_rt_return(pSS);
        return result;
    }
    result = __ob_rt_return(pSS);
    return result;
}

void M13_Journalist_UnpackResources(ScriptState *pSS) {
}

void M13_Journalist_UnpackStaticResources(ScriptState *pSS) {
}
