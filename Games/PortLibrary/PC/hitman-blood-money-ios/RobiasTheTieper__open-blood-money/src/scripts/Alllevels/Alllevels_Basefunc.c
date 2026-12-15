#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Basefunc.h"
#include "Alllevels/Useable_Useable_Object.h"
#include "module-support.h"
#include "shared-scripts.h"
#include "Alllevels/Human.h"

enum {
    AlienUseableTryReserveOffset = 0,
    AlienUseableUseObjectOffset = 0x18
};

typedef struct {
    LocalVarEntry header;
    REF waypoint;
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u32 waypointScript;
} Alllevels_Basefunc_UseWaypointObject_CallFrame;
typedef char check_alllevels_basefunc_usewaypointobject_callframe[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_UseWaypointObject_CallFrame) == 0x20) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForMovementToFinish_fc;
extern const FUNCTIONCONTROLLER SendDamagePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ReactToThreateningPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Perceptionconverter;
extern const STATECONTROLLER Alllevels_Perceptionconverter_root;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const STATECONTROLLER TerminateState;
f32 Alllevels_Guard_YieldOneFrame(ScriptState *pSS);
f32 Alllevels_Human_StopMovingAtDistance(ScriptState *pSS);
void Alllevels_Perceptionconverter_Imports(ScriptState *pSS);
extern u8 Alllevels_Basefunc_savedCoverListLookupPending;
extern u32 Alllevels_Basefunc_savedDamageAnesthetic;
extern u32 Alllevels_Basefunc_savedDamageAphrodisiac;
extern u32 Alllevels_Basefunc_savedDamageCloseCombat;
extern u32 Alllevels_Basefunc_savedDamageCutThroat;
extern u32 Alllevels_Basefunc_savedDamageExplosive;
extern u32 Alllevels_Basefunc_savedDamagePoison;
extern u32 Alllevels_Basefunc_savedDamageStrangleInElevator;
extern u32 Alllevels_Basefunc_savedDamageStrangulate;
extern u32 Alllevels_Basefunc_savedDamageUnarmed;
extern anim Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain;
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern eEventCameraPosition Alllevels_Basefunc_savedEventCameraPosition;
extern eEventCameraType Alllevels_Basefunc_savedEventCameraType;
extern f32 Alllevels_Basefunc_savedEventCameraDuration;
extern s32 Alllevels_Basefunc_savedEventCameraBoneAnimation;
extern s32 Alllevels_Basefunc_savedEventCameraPriority;
extern REF Alllevels_Basefunc_savedEventCameraOwner;
extern REF Alllevels_Basefunc_savedEventCameraLookAt;
extern REF Alllevels_Basefunc_savedEventCameraSubject;
extern f32 Alllevels_Basefunc_savedLastNearDeathTime;
extern REF Alllevels_Basefunc_savedCoverList;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForPushEndState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_FallingState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_FallingState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_FallingState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForPushEndState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentPf_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRange_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DeadState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DeadState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_DeadState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayWaitingIdle_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DamageReactionState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DamageReactionState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DamageReactionState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_DamageReactionState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Guard_YieldOneFrame_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitOneSecond_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DragAmbientState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_DragAmbientState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_FindBestCoverFromPosition_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_ResolveAnimationId_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitUntilDizzyState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitUntilDizzyState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitUntilDizzyState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_WaitUntilDizzyState;
#ifndef ALLLEVELS_STATUS_BITS_IN_MISSION_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Basefunc_GetStatusBit8_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_GetStatusBit10_fc;
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_F22_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToPositionWaitingForElevator_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartHurtReaction_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PerformWaypointAction_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_HandleDeath_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PrepareForDeath_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToDamageStatus_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_InitializeFollowPath_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_EnterNearDeathState_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_ArriveAtWaypoint_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToHit_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_UseAtWaypoint_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_RecoverFromUnconsciousness_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_CheckWaypointUsable_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowPathState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowPathState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowPathState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc;
#ifndef ALLLEVELS_PLAY_INTERP_WAIT_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_fc;
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc;
#ifndef ALLLEVELS_PLAY_INTERP_WAIT_END_IN_MISSION
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc;
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayHitReaction_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayPainFacialExpression_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_root_run_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetScriptUbAnimation_fc;
#ifndef ALLLEVELS_ELEVATOR_MOVE_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToOffsetFromObject_fc;
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectRunning_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPosition_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionAndFace_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
const STATECONTROLLER Alllevels_Basefunc_root;
const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DelayedCommandState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DelayedCommandState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_DelayedCommandState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
#ifndef ALLLEVELS_SET_SCRIPT_UB_ANIM_IN_MISSION
const FUNCTIONCONTROLLER Alllevels_Basefunc_SetScriptUbAnimationAndLock_fc;
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_EventCameraState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_EventCameraState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_state11_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_state11_run_fc;
const STATECONTROLLER Alllevels_Basefunc_state11;
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetPathStatus_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
const FUNCTIONCONTROLLER Alllevels_Human_StopMovingAtDistance_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_BeingStrangledState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_BeingStrangledState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_SetAlertTarget_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_CopyActorToReference_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_UnconsciousState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_UnconsciousState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_UnconsciousState_run_fc;
const STATECONTROLLER Alllevels_Basefunc_UnconsciousState;
const FUNCTIONCONTROLLER Alllevels_Basefunc_UseWaypointObject_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkIfNearElseRunToPosition_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPosition_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
#ifndef ALLLEVELS_WALK_TO_WAYPOINT_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToObjectRelativePosition_fc;
#endif
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
#ifndef ALLLEVELS_WAIT_FOR_IDLE_ANIM_IN_HUMAN
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForIdleAnimation_fc;
#endif
#ifdef ALLLEVELS_FOLLOW_TARGET_AND_WAYPOINT_IN_BASEFUNC
const FUNCTIONCONTROLLER Alllevels_Guard_FollowTargetWithOffset_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowWaypointListOnce_fc;
#endif
#ifdef ALLLEVELS_FIND_BEST_COVER_IN_BASEFUNC
const FUNCTIONCONTROLLER Alllevels_Human_FindBestCover_fc;
#endif
#ifdef ALLLEVELS_OBJECT_IN_FRONT_IN_BASEFUNC
const FUNCTIONCONTROLLER Alllevels_Human_IsObjectInFront_fc;
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
f32 Alllevels_Basefunc_OnKnockedUnconscious(ScriptState *pSS);
f32 Alllevels_Basefunc_WaitForPushEndState_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_FallingState_enter(ScriptState *pSS);
void Alllevels_Basefunc_FallingState_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_FallingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_FallingState_run(ScriptState *pSS);
void Alllevels_Basefunc_WaitForPushEndState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_actorhurt(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_disarm(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_ragdollinwater(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_on_updatescriptpriority(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitForPushEndState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_WaitForPushEndState_run(ScriptState *pSS);
f32 Alllevels_Basefunc_SetPathFollowerWaypointList(ScriptState *pSS);
f32 Alllevels_Basefunc_TryPlayIdleAnimationSegment(ScriptState *pSS);
f32 Alllevels_Basefunc_TryPlayAnimationSegment(ScriptState *pSS);
f32 Alllevels_Basefunc_TryPlayAnimationSegmentPf(ScriptState *pSS);
f32 Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf(ScriptState *pSS);
f32 Alllevels_Basefunc_TryPlayIdleAnimationRange(ScriptState *pSS);
f32 Alllevels_Basefunc_TryPlayIdleAnimationRangePf(ScriptState *pSS);
f32 Alllevels_Basefunc_TryPlayAnimationSegmentAndWait(ScriptState *pSS);
f32 Alllevels_Basefunc_DeadState_enter(ScriptState *pSS);
void Alllevels_Basefunc_DeadState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DeadState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DeadState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_DeadState_run(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayWaitingIdle(ScriptState *pSS);
f32 Alllevels_Basefunc_DamageReactionState_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_DamageReactionState_destroy(ScriptState *pSS);
void Alllevels_Basefunc_DamageReactionState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DamageReactionState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DamageReactionState_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DamageReactionState_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DamageReactionState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DamageReactionState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DamageReactionState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DamageReactionState_on_updatescriptpriority(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DamageReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_DamageReactionState_run(ScriptState *pSS);
f32 Alllevels_Basefunc_root_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_WaitOneSecond(ScriptState *pSS);
f32 Alllevels_Basefunc_DragAmbientState_run(ScriptState *pSS);
f32 Alllevels_Basefunc_FindBestCoverFromPosition(ScriptState *pSS);
f32 Alllevels_Basefunc_ResolveAnimationId(ScriptState *pSS);
f32 Alllevels_Basefunc_HeldAsHumanShieldState_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_HeldAsHumanShieldState_destroy(ScriptState *pSS);
void Alllevels_Basefunc_HeldAsHumanShieldState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_HeldAsHumanShieldState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_HeldAsHumanShieldState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_HeldAsHumanShieldState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_HeldAsHumanShieldState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_HeldAsHumanShieldState_on_resumefromzombie(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_HeldAsHumanShieldState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_HeldAsHumanShieldState_run(ScriptState *pSS);
void Alllevels_Basefunc_Imports(ScriptState *pSS);
f32 Alllevels_Basefunc_WaitUntilDizzyState_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_WaitUntilDizzyState_destroy(ScriptState *pSS);
void Alllevels_Basefunc_WaitUntilDizzyState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_WaitUntilDizzyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_WaitUntilDizzyState_run(ScriptState *pSS);
#ifndef ALLLEVELS_STATUS_BITS_IN_MISSION_AND_SUPPORT
f32 Alllevels_Basefunc_GetStatusBit8(ScriptState *pSS);
f32 Alllevels_Basefunc_GetStatusBit10(ScriptState *pSS);
#endif
f32 Alllevels_Basefunc_F22(ScriptState *pSS);
void Alllevels_Basefunc_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_actordropitemsinhands(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_disarm(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_dizzybyinfection(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_enterhumanshieldstate(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_enterstranglestate(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_hitmanisdead(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_makedeaf(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_pathcanceled(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_pathchanged(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_patherror(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_pathnotify(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_pathonewaypathended(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_pathopendoor(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_pathrequest(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_on_unmakedeaf(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_MoveToLocationWaitingForElevator(ScriptState *pSS);
#ifndef ALLLEVELS_ELEVATOR_MOVE_IN_MODULE_SUPPORT
f32 Alllevels_Basefunc_MoveToPositionWaitingForElevator(ScriptState *pSS);
#endif
f32 Alllevels_Basefunc_StartHurtReaction(ScriptState *pSS);
f32 Alllevels_Basefunc_PerformWaypointAction(ScriptState *pSS);
f32 Alllevels_Basefunc_HandleDeath(ScriptState *pSS);
f32 Alllevels_Basefunc_PrepareForDeath(ScriptState *pSS);
f32 Alllevels_Basefunc_ReactToDamageStatus(ScriptState *pSS);
f32 Alllevels_Basefunc_InitializeFollowPath(ScriptState *pSS);
f32 Alllevels_Basefunc_EnterNearDeathState(ScriptState *pSS);
f32 Alllevels_Basefunc_ArriveAtWaypoint(ScriptState *pSS);
f32 Alllevels_Basefunc_ReactToHit(ScriptState *pSS);
f32 Alllevels_Basefunc_UseAtWaypoint(ScriptState *pSS);
f32 Alllevels_Basefunc_RecoverFromUnconsciousness(ScriptState *pSS);
f32 Alllevels_Basefunc_CheckWaypointUsable(ScriptState *pSS);
void Alllevels_Basefunc_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_FollowPathState_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_FollowPathState_destroy(ScriptState *pSS);
void Alllevels_Basefunc_FollowPathState_on_pathcanceled(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_FollowPathState_on_patherror(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_FollowPathState_on_pathnotify(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_FollowPathState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_FollowPathState_run(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayIdleAnimationSegment(ScriptState *pSS);
#ifndef ALLLEVELS_PLAY_INTERP_WAIT_IN_MODULE_SUPPORT
f32 Alllevels_Basefunc_PlayIdleInterpolatedAnimation(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait(ScriptState *pSS);
#endif
f32 Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject(ScriptState *pSS);
#ifndef ALLLEVELS_PLAY_INTERP_WAIT_END_IN_MISSION
f32 Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd(ScriptState *pSS);
#endif
f32 Alllevels_Basefunc_PlayInterpolatedAnimationAndWait(ScriptState *pSS);
f32 Alllevels_Basefunc_StartAnimationSegment(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayIdleAnimationRange(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayAnimationRangeAndWait(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayAnimationSegmentAndWait(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayHitReaction(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayPainFacialExpression(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayAnimationWithHandTarget(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayScriptUbAnimation(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayScriptUbAnimationLooped(ScriptState *pSS);
f32 Alllevels_Basefunc_PlayScriptUbAnimationAndWait(ScriptState *pSS);
f32 Alllevels_Basefunc_root_run(ScriptState *pSS);
f32 Alllevels_Basefunc_ResetScriptUbAnimation(ScriptState *pSS);
#ifndef ALLLEVELS_ELEVATOR_MOVE_IN_MODULE_SUPPORT
f32 Alllevels_Basefunc_RunToOffsetFromObject(ScriptState *pSS);
#endif
f32 Alllevels_Basefunc_FollowObjectRunning(ScriptState *pSS);
f32 Alllevels_Basefunc_RunToPosition(ScriptState *pSS);
f32 Alllevels_Basefunc_RunToPositionAndFace(ScriptState *pSS);
f32 Alllevels_Basefunc_RunToPositionWithFollowUp(ScriptState *pSS);
f32 Alllevels_Basefunc_RunToLocation(ScriptState *pSS);
f32 Alllevels_Basefunc_RunToObjectRelativePosition(ScriptState *pSS);
f32 Alllevels_Basefunc_RunToWaypoint(ScriptState *pSS);
void Alllevels_Basefunc_StaticImports(ScriptState *pSS);
void Alllevels_Basefunc_Initialize(void);
f32 Alllevels_Basefunc_SendDelayedMessageInFork(ScriptState *pSS);
f32 Alllevels_Basefunc_DelayedCommandState_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_DelayedCommandState_destroy(ScriptState *pSS);
void Alllevels_Basefunc_DelayedCommandState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DelayedCommandState_on_killthread(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_DelayedCommandState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_DelayedCommandState_run(ScriptState *pSS);
#ifndef ALLLEVELS_SET_SCRIPT_UB_ANIM_IN_MISSION
f32 Alllevels_Basefunc_SetScriptUbAnimationAndLock(ScriptState *pSS);
#endif
f32 Alllevels_Basefunc_FetchLevelCoverList(ScriptState *pSS);
void Alllevels_Basefunc_EventCameraState_on_canceleventcamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_EventCameraState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_EventCameraState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_EventCameraState_run(ScriptState *pSS);
f32 Alllevels_Basefunc_state11_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_state11_run(ScriptState *pSS);
f32 Alllevels_Basefunc_StartEventCamera(ScriptState *pSS);
f32 Alllevels_Basefunc_StartEventCameraWithPosition(ScriptState *pSS);
f32 Alllevels_Basefunc_StartInfectionCountdown(ScriptState *pSS);
f32 Alllevels_Basefunc_ResetPathStatus(ScriptState *pSS);
f32 Alllevels_Basefunc_StopMovement(ScriptState *pSS);
f32 Alllevels_Basefunc_StopScriptUbAnimation(ScriptState *pSS);
f32 Alllevels_Basefunc_BeingStrangledState_enter(ScriptState *pSS);
void Alllevels_Basefunc_BeingStrangledState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_BeingStrangledState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_BeingStrangledState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_BeingStrangledState_run(ScriptState *pSS);
f32 Alllevels_Basefunc_ApplyDamage(ScriptState *pSS);
f32 Alllevels_Basefunc_SetAlertTarget(ScriptState *pSS);
f32 Alllevels_Basefunc_CopyActorToReference(ScriptState *pSS);
void Alllevels_Basefunc_UnpackResources(ScriptState *pSS);
void Alllevels_Basefunc_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Basefunc_UnconsciousState_enter(ScriptState *pSS);
f32 Alllevels_Basefunc_UnconsciousState_destroy(ScriptState *pSS);
void Alllevels_Basefunc_UnconsciousState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_ragdollinwater(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_revive(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_on_updatescriptpriority(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Basefunc_UnconsciousState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Basefunc_UnconsciousState_run(ScriptState *pSS);
f32 Alllevels_Basefunc_UseWaypointObject(ScriptState *pSS);
f32 Alllevels_Basefunc_WaitForAnimationToEnd(ScriptState *pSS);
f32 Alllevels_Basefunc_SendDamagePerceptionAfterAnimation(ScriptState *pSS);
f32 Alllevels_Basefunc_WalkOrRunToPositionByDistance(ScriptState *pSS);
f32 Alllevels_Basefunc_WalkIfNearElseRunToPosition(ScriptState *pSS);
f32 Alllevels_Basefunc_WalkToOffsetFromObject(ScriptState *pSS);
f32 Alllevels_Basefunc_FollowObjectWalking(ScriptState *pSS);
f32 Alllevels_Basefunc_WalkToPosition(ScriptState *pSS);
f32 Alllevels_Basefunc_WalkToPositionAndFace(ScriptState *pSS);
f32 Alllevels_Basefunc_WalkToPositionWithFollowUp(ScriptState *pSS);
f32 Alllevels_Basefunc_WalkToLocation(ScriptState *pSS);
#ifndef ALLLEVELS_WALK_TO_WAYPOINT_IN_MODULE_SUPPORT
f32 Alllevels_Basefunc_WalkToObjectRelativePosition(ScriptState *pSS);
f32 Alllevels_Basefunc_WalkToWaypoint(ScriptState *pSS);
#endif
#ifndef ALLLEVELS_WAIT_FOR_IDLE_ANIM_IN_HUMAN
f32 Alllevels_Basefunc_WaitForIdleAnimation(ScriptState *pSS);
#endif
#ifdef ALLLEVELS_FOLLOW_TARGET_AND_WAYPOINT_IN_BASEFUNC
f32 Alllevels_Basefunc_WaitForMovementToFinish(ScriptState *pSS);
f32 Alllevels_Guard_FollowTargetWithOffset(ScriptState *pSS);
f32 Alllevels_Basefunc_FollowWaypointListOnce(ScriptState *pSS);
#endif
#ifdef ALLLEVELS_FIND_BEST_COVER_IN_BASEFUNC
f32 Alllevels_Human_FindBestCover(ScriptState *pSS);
#endif
#ifdef ALLLEVELS_OBJECT_IN_FRONT_IN_BASEFUNC
f32 Alllevels_Human_IsObjectInFront(ScriptState *pSS);
#endif
f32 Alllevels_Basefunc_WalkToWaypointAndUseObject(ScriptState *pSS);

struct Alllevels_Basefunc_DelayedCommandState_enter_CommandSettings {
    unsigned char before_commandCount[260];
    s32 commandCount;
    float delay;
    unsigned char before_target[16];
    REF target;
    unsigned char before_event[24];
    ZSC_EVENT event;
};
static const FUNCTIONCONTROLLER *const Alllevels_Basefunc_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Perceptionconverter_EnterIdle_fc,
    &Alllevels_Perceptionconverter_ReactToInterestingPerception_fc,
    &Alllevels_Perceptionconverter_ReactToStrangePerception_fc,
    &Alllevels_Perceptionconverter_ReactToSuspiciousPerception_fc,
    &Alllevels_Perceptionconverter_ReactToThreateningPerception_fc,
    &Alllevels_Perceptionconverter_ReactToDangerousPerception_fc,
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
    &Alllevels_Basefunc_PlayWaitingIdle_fc,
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
    &Alllevels_Basefunc_CopyActorToReference_fc,
    &Alllevels_Basefunc_WaitOneSecond_fc,
    &Alllevels_Basefunc_CheckWaypointUsable_fc,
    &Alllevels_Basefunc_InitializeFollowPath_fc,
    &Alllevels_Basefunc_ArriveAtWaypoint_fc,
    &Alllevels_Basefunc_PerformWaypointAction_fc,
    &Alllevels_Basefunc_UseAtWaypoint_fc,
    &Alllevels_Basefunc_StartInfectionCountdown_fc,
    &Alllevels_Basefunc_ReactToDamageStatus_fc,
    &Alllevels_Basefunc_ReactToHit_fc,
    &Alllevels_Basefunc_EnterNearDeathState_fc,
    &Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc,
    &Alllevels_Basefunc_PlayHitReaction_fc,
    &Alllevels_Basefunc_ApplyDamage_fc,
    &Alllevels_Basefunc_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Basefunc_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_ReactToThreateningPerception = 7,
    VSlot_DispatchPerceptionToHandler = 15,
    VSlot_WalkToPosition = 23,
    VSlot_RunToPosition = 28,
    VSlot_ApplyDamage = 63,
    VSlot_HandleDeath = 67,
    VSlot_StartHurtReaction = 68
};
static const STATECONTROLLER *const Alllevels_Basefunc_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Basefunc_UnconsciousState,
    &Alllevels_Basefunc_DeadState,
    &Alllevels_Basefunc_WaitForPushEndState,
    &Alllevels_Basefunc_BeingStrangledState,
    &Alllevels_Basefunc_DelayedCommandState,
};
enum {
    VState_UnconsciousState = 2,
    VState_DeadState = 3,
    VState_WaitForPushEndState = 4
};
const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc = { Alllevels_Basefunc_OnKnockedUnconscious, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForPushEndState_enter_fc = { Alllevels_Basefunc_WaitForPushEndState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FallingState_enter_fc = { Alllevels_Basefunc_FallingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FallingState_run_fc = { Alllevels_Basefunc_FallingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForPushEndState_run_fc = { Alllevels_Basefunc_WaitForPushEndState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc = { Alllevels_Basefunc_SetPathFollowerWaypointList, sizeof(Alllevels_Basefunc_SetPathFollowerWaypointList_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_SetPathFollowerWaypointList_Frame, controller), 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc = { Alllevels_Basefunc_TryPlayIdleAnimationSegment, sizeof(Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc = { Alllevels_Basefunc_TryPlayAnimationSegment, sizeof(Alllevels_Basefunc_TryPlayAnimationSegment_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentPf_fc = { Alllevels_Basefunc_TryPlayAnimationSegmentPf, sizeof(Alllevels_Basefunc_TryPlayAnimationSegmentPf_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_fc = { Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf, sizeof(Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRange_fc = { Alllevels_Basefunc_TryPlayIdleAnimationRange, sizeof(Alllevels_Basefunc_TryPlayIdleAnimationRange_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc = { Alllevels_Basefunc_TryPlayIdleAnimationRangePf, sizeof(Alllevels_Basefunc_TryPlayIdleAnimationRangePf_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc = { Alllevels_Basefunc_TryPlayAnimationSegmentAndWait, sizeof(Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DeadState_enter_fc = { Alllevels_Basefunc_DeadState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DeadState_run_fc = { Alllevels_Basefunc_DeadState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayWaitingIdle_fc = { Alllevels_Basefunc_PlayWaitingIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DamageReactionState_enter_fc = { Alllevels_Basefunc_DamageReactionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DamageReactionState_destroy_fc = { Alllevels_Basefunc_DamageReactionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DamageReactionState_run_fc = { Alllevels_Basefunc_DamageReactionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_root_enter_fc = { Alllevels_Basefunc_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Guard_YieldOneFrame_fc = { Alllevels_Guard_YieldOneFrame, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitOneSecond_fc = { Alllevels_Basefunc_WaitOneSecond, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DragAmbientState_run_fc = { Alllevels_Basefunc_DragAmbientState_run, sizeof(Alllevels_Basefunc_DragAmbientState_run_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_DragAmbientState_run_Frame, ambientClip), 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FindBestCoverFromPosition_fc = { Alllevels_Basefunc_FindBestCoverFromPosition, sizeof(Alllevels_Basefunc_FindBestCoverFromPosition_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_FindBestCoverFromPosition_Frame, fallback), 0 };
static unsigned short Alllevels_Basefunc_ResolveAnimationId_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(Alllevels_Basefunc_ResolveAnimationId_Frame, name), SC_MEMBER_END(Alllevels_Basefunc_ResolveAnimationId_Frame, name), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_ResolveAnimationId_fc = { Alllevels_Basefunc_ResolveAnimationId, sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame), 0, Alllevels_Basefunc_ResolveAnimationId_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState_enter_fc = { Alllevels_Basefunc_HeldAsHumanShieldState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState_destroy_fc = { Alllevels_Basefunc_HeldAsHumanShieldState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState_run_fc = { Alllevels_Basefunc_HeldAsHumanShieldState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitUntilDizzyState_enter_fc = { Alllevels_Basefunc_WaitUntilDizzyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitUntilDizzyState_destroy_fc = { Alllevels_Basefunc_WaitUntilDizzyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitUntilDizzyState_run_fc = { Alllevels_Basefunc_WaitUntilDizzyState_run, sizeof(LocalVarEntry), 0, 0 };
#ifndef ALLLEVELS_STATUS_BITS_IN_MISSION_AND_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Basefunc_GetStatusBit8_fc = { Alllevels_Basefunc_GetStatusBit8, sizeof(Alllevels_Basefunc_GetStatusBit8_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_GetStatusBit10_fc = { Alllevels_Basefunc_GetStatusBit10, sizeof(Alllevels_Basefunc_GetStatusBit10_Frame), 0, 0 };
#endif
static unsigned short Alllevels_Basefunc_F22_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_F22_Frame, callback), SC_MEMBER_END(Alllevels_Basefunc_F22_Frame, callback), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_F22_fc = { Alllevels_Basefunc_F22, sizeof(Alllevels_Basefunc_F22_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_F22_Frame, optionFlags), Alllevels_Basefunc_F22_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc = { Alllevels_Basefunc_MoveToLocationWaitingForElevator, sizeof(Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame, moveResult), 0 };
#ifndef ALLLEVELS_ELEVATOR_MOVE_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToPositionWaitingForElevator_fc = { Alllevels_Basefunc_MoveToPositionWaitingForElevator, sizeof(Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame, moveResult), 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartHurtReaction_fc = { Alllevels_Basefunc_StartHurtReaction, sizeof(Alllevels_Basefunc_StartHurtReaction_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PerformWaypointAction_fc = { Alllevels_Basefunc_PerformWaypointAction, sizeof(Alllevels_Basefunc_PerformWaypointAction_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_HandleDeath_fc = { Alllevels_Basefunc_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PrepareForDeath_fc = { Alllevels_Basefunc_PrepareForDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToDamageStatus_fc = { Alllevels_Basefunc_ReactToDamageStatus, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_InitializeFollowPath_fc = { Alllevels_Basefunc_InitializeFollowPath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_EnterNearDeathState_fc = { Alllevels_Basefunc_EnterNearDeathState, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_ArriveAtWaypoint_fc = { Alllevels_Basefunc_ArriveAtWaypoint, sizeof(Alllevels_Basefunc_ArriveAtWaypoint_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToHit_fc = { Alllevels_Basefunc_ReactToHit, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_UseAtWaypoint_fc = { Alllevels_Basefunc_UseAtWaypoint, sizeof(Alllevels_Basefunc_UseAtWaypoint_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_RecoverFromUnconsciousness_fc = { Alllevels_Basefunc_RecoverFromUnconsciousness, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_CheckWaypointUsable_fc = { Alllevels_Basefunc_CheckWaypointUsable, sizeof(Alllevels_Basefunc_CheckWaypointUsable_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowPathState_enter_fc = { Alllevels_Basefunc_FollowPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowPathState_destroy_fc = { Alllevels_Basefunc_FollowPathState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowPathState_run_fc = { Alllevels_Basefunc_FollowPathState_run, sizeof(Alllevels_Basefunc_FollowPathState_run_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_FollowPathState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc = { Alllevels_Basefunc_PlayIdleAnimationSegment, sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame), 0, 0 };
#ifndef ALLLEVELS_PLAY_INTERP_WAIT_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc = { Alllevels_Basefunc_PlayIdleInterpolatedAnimation, sizeof(Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_fc = { Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait, sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame, directionX), 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc = { Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject, sizeof(Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame, directionX), 0 };
#ifndef ALLLEVELS_PLAY_INTERP_WAIT_END_IN_MISSION
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc = { Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd, sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame, directionX), 0 };
#endif
static unsigned short Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc = { Alllevels_Basefunc_PlayInterpolatedAnimationAndWait, sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame), 0, Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc = { Alllevels_Basefunc_StartAnimationSegment, sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc = { Alllevels_Basefunc_PlayIdleAnimationRange, sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc = { Alllevels_Basefunc_PlayAnimationRangeAndWait, sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc = { Alllevels_Basefunc_PlayAnimationSegmentAndWait, sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll_fc = { Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll, sizeof(Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayHitReaction_fc = { Alllevels_Basefunc_PlayHitReaction, sizeof(Alllevels_Basefunc_PlayHitReaction_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayPainFacialExpression_fc = { Alllevels_Basefunc_PlayPainFacialExpression, sizeof(Alllevels_Basefunc_PlayPainFacialExpression_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_PlayPainFacialExpression_Frame, played), 0 };
static unsigned short Alllevels_Basefunc_PlayAnimationWithHandTarget_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame, whileHeld), SC_MEMBER_END(Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame, whileHeld), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc = { Alllevels_Basefunc_PlayAnimationWithHandTarget, sizeof(Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame, extraFlags), Alllevels_Basefunc_PlayAnimationWithHandTarget_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc = { Alllevels_Basefunc_PlayScriptUbAnimation, sizeof(Alllevels_Basefunc_PlayScriptUbAnimation_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc = { Alllevels_Basefunc_PlayScriptUbAnimationLooped, sizeof(Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc = { Alllevels_Basefunc_PlayScriptUbAnimationAndWait, sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_root_run_fc = { Alllevels_Basefunc_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetScriptUbAnimation_fc = { Alllevels_Basefunc_ResetScriptUbAnimation, sizeof(LocalVarEntry), 0, 0 };
#ifndef ALLLEVELS_ELEVATOR_MOVE_IN_MODULE_SUPPORT
static unsigned short Alllevels_Basefunc_RunToOffsetFromObject_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_RunToOffsetFromObject_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_RunToOffsetFromObject_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToOffsetFromObject_fc = { Alllevels_Basefunc_RunToOffsetFromObject, sizeof(Alllevels_Basefunc_RunToOffsetFromObject_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_RunToOffsetFromObject_Frame, arrivals), Alllevels_Basefunc_RunToOffsetFromObject_fc_strings };
#endif
static unsigned short Alllevels_Basefunc_FollowObjectRunning_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_FollowObjectRunning_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_FollowObjectRunning_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectRunning_fc = { Alllevels_Basefunc_FollowObjectRunning, sizeof(Alllevels_Basefunc_FollowObjectRunning_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_FollowObjectRunning_Frame, arrivals), Alllevels_Basefunc_FollowObjectRunning_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPosition_fc = { Alllevels_Basefunc_RunToPosition, sizeof(Alllevels_Basefunc_RunToPosition_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_RunToPosition_Frame, unknown27), 0 };
static unsigned short Alllevels_Basefunc_RunToPositionAndFace_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_RunToPositionAndFace_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_RunToPositionAndFace_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionAndFace_fc = { Alllevels_Basefunc_RunToPositionAndFace, sizeof(Alllevels_Basefunc_RunToPositionAndFace_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_RunToPositionAndFace_Frame, moveResult), Alllevels_Basefunc_RunToPositionAndFace_fc_strings };
static unsigned short Alllevels_Basefunc_RunToPositionWithFollowUp_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc = { Alllevels_Basefunc_RunToPositionWithFollowUp, sizeof(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame, outcomes), Alllevels_Basefunc_RunToPositionWithFollowUp_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc = { Alllevels_Basefunc_RunToLocation, sizeof(Alllevels_Basefunc_RunToLocation_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_RunToLocation_Frame, unknown1F), 0 };
static unsigned short Alllevels_Basefunc_RunToObjectRelativePosition_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_RunToObjectRelativePosition_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_RunToObjectRelativePosition_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc = { Alllevels_Basefunc_RunToObjectRelativePosition, sizeof(Alllevels_Basefunc_RunToObjectRelativePosition_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_RunToObjectRelativePosition_Frame, moveResult), Alllevels_Basefunc_RunToObjectRelativePosition_fc_strings };
static unsigned short Alllevels_Basefunc_RunToWaypoint_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_RunToWaypoint_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_RunToWaypoint_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc = { Alllevels_Basefunc_RunToWaypoint, sizeof(Alllevels_Basefunc_RunToWaypoint_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_RunToWaypoint_Frame, unknown24), Alllevels_Basefunc_RunToWaypoint_fc_strings };
static unsigned short Alllevels_Basefunc_SendDelayedMessageInFork_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(Alllevels_Basefunc_SendDelayedMessageInFork_Frame, event), SC_MEMBER_END(Alllevels_Basefunc_SendDelayedMessageInFork_Frame, event.pData), FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(Alllevels_Basefunc_SendDelayedMessageInFork_Frame, unknown28), SC_MEMBER_END(Alllevels_Basefunc_SendDelayedMessageInFork_Frame, unknown28), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc = { Alllevels_Basefunc_SendDelayedMessageInFork, sizeof(Alllevels_Basefunc_SendDelayedMessageInFork_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_SendDelayedMessageInFork_Frame, unknown28), Alllevels_Basefunc_SendDelayedMessageInFork_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DelayedCommandState_enter_fc = { Alllevels_Basefunc_DelayedCommandState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DelayedCommandState_destroy_fc = { Alllevels_Basefunc_DelayedCommandState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_DelayedCommandState_run_fc = { Alllevels_Basefunc_DelayedCommandState_run, sizeof(LocalVarEntry), 0, 0 };
#ifndef ALLLEVELS_SET_SCRIPT_UB_ANIM_IN_MISSION
const FUNCTIONCONTROLLER Alllevels_Basefunc_SetScriptUbAnimationAndLock_fc = { Alllevels_Basefunc_SetScriptUbAnimationAndLock, sizeof(Alllevels_Basefunc_SetScriptUbAnimationAndLock_Frame), 0, 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc = { Alllevels_Basefunc_FetchLevelCoverList, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_EventCameraState_run_fc = { Alllevels_Basefunc_EventCameraState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_state11_enter_fc = { Alllevels_Basefunc_state11_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_state11_run_fc = { Alllevels_Basefunc_state11_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc = { Alllevels_Basefunc_StartEventCamera, sizeof(Alllevels_Basefunc_StartEventCamera_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc = { Alllevels_Basefunc_StartEventCameraWithPosition, sizeof(Alllevels_Basefunc_StartEventCameraWithPosition_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc = { Alllevels_Basefunc_StartInfectionCountdown, sizeof(Alllevels_Basefunc_StartInfectionCountdown_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetPathStatus_fc = { Alllevels_Basefunc_ResetPathStatus, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc = { Alllevels_Basefunc_StopMovement, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Human_StopMovingAtDistance_fc = { Alllevels_Human_StopMovingAtDistance, sizeof(Alllevels_Human_StopMovingAtDistance_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc = { Alllevels_Basefunc_StopScriptUbAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_BeingStrangledState_enter_fc = { Alllevels_Basefunc_BeingStrangledState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_BeingStrangledState_run_fc = { Alllevels_Basefunc_BeingStrangledState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc = { Alllevels_Basefunc_ApplyDamage, sizeof(Alllevels_Basefunc_ApplyDamage_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_ApplyDamage_Frame, reactionPlayed), 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_SetAlertTarget_fc = { Alllevels_Basefunc_SetAlertTarget, sizeof(Alllevels_Basefunc_SetAlertTarget_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_CopyActorToReference_fc = { Alllevels_Basefunc_CopyActorToReference, sizeof(Alllevels_Basefunc_CopyActorToReference_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_UnconsciousState_enter_fc = { Alllevels_Basefunc_UnconsciousState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_UnconsciousState_destroy_fc = { Alllevels_Basefunc_UnconsciousState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_UnconsciousState_run_fc = { Alllevels_Basefunc_UnconsciousState_run, sizeof(Alllevels_Basefunc_UnconsciousState_run_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_UnconsciousState_run_Frame, moanDelay), 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_UseWaypointObject_fc = { Alllevels_Basefunc_UseWaypointObject, sizeof(Alllevels_Basefunc_UseWaypointObject_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_UseWaypointObject_Frame, callResult), 0 };
static unsigned short Alllevels_Basefunc_WaitForAnimationToEnd_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WaitForAnimationToEnd_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WaitForAnimationToEnd_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc = { Alllevels_Basefunc_WaitForAnimationToEnd, sizeof(Alllevels_Basefunc_WaitForAnimationToEnd_Frame), 0, Alllevels_Basefunc_WaitForAnimationToEnd_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc = { Alllevels_Basefunc_SendDamagePerceptionAfterAnimation, sizeof(Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc = { Alllevels_Basefunc_WalkOrRunToPositionByDistance, sizeof(Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame, unknown2B), 0 };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkIfNearElseRunToPosition_fc = { Alllevels_Basefunc_WalkIfNearElseRunToPosition, sizeof(Alllevels_Basefunc_WalkIfNearElseRunToPosition_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkIfNearElseRunToPosition_Frame, result2), 0 };
static unsigned short Alllevels_Basefunc_WalkToOffsetFromObject_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WalkToOffsetFromObject_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WalkToOffsetFromObject_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc = { Alllevels_Basefunc_WalkToOffsetFromObject, sizeof(Alllevels_Basefunc_WalkToOffsetFromObject_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkToOffsetFromObject_Frame, arrivals), Alllevels_Basefunc_WalkToOffsetFromObject_fc_strings };
static unsigned short Alllevels_Basefunc_FollowObjectWalking_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_FollowObjectWalking_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_FollowObjectWalking_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc = { Alllevels_Basefunc_FollowObjectWalking, sizeof(Alllevels_Basefunc_FollowObjectWalking_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_FollowObjectWalking_Frame, arrivals), Alllevels_Basefunc_FollowObjectWalking_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPosition_fc = { Alllevels_Basefunc_WalkToPosition, sizeof(Alllevels_Basefunc_WalkToPosition_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkToPosition_Frame, unknown27), 0 };
static unsigned short Alllevels_Basefunc_WalkToPositionAndFace_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WalkToPositionAndFace_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WalkToPositionAndFace_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc = { Alllevels_Basefunc_WalkToPositionAndFace, sizeof(Alllevels_Basefunc_WalkToPositionAndFace_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkToPositionAndFace_Frame, moveResult), Alllevels_Basefunc_WalkToPositionAndFace_fc_strings };
static unsigned short Alllevels_Basefunc_WalkToPositionWithFollowUp_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc = { Alllevels_Basefunc_WalkToPositionWithFollowUp, sizeof(Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame, outcomes), Alllevels_Basefunc_WalkToPositionWithFollowUp_fc_strings };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc = { Alllevels_Basefunc_WalkToLocation, sizeof(Alllevels_Basefunc_WalkToLocation_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkToLocation_Frame, unknown1F), 0 };
#ifndef ALLLEVELS_WALK_TO_WAYPOINT_IN_MODULE_SUPPORT
static unsigned short Alllevels_Basefunc_WalkToObjectRelativePosition_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WalkToObjectRelativePosition_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WalkToObjectRelativePosition_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToObjectRelativePosition_fc = { Alllevels_Basefunc_WalkToObjectRelativePosition, sizeof(Alllevels_Basefunc_WalkToObjectRelativePosition_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkToObjectRelativePosition_Frame, outcomes), Alllevels_Basefunc_WalkToObjectRelativePosition_fc_strings };
static unsigned short Alllevels_Basefunc_WalkToWaypoint_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WalkToWaypoint_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WalkToWaypoint_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc = { Alllevels_Basefunc_WalkToWaypoint, sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkToWaypoint_Frame, unknown24), Alllevels_Basefunc_WalkToWaypoint_fc_strings };
#endif
static unsigned short Alllevels_Basefunc_WalkToWaypointAndUseObject_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc = { Alllevels_Basefunc_WalkToWaypointAndUseObject, sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame, moveResult), Alllevels_Basefunc_WalkToWaypointAndUseObject_fc_strings };
static unsigned short Alllevels_Basefunc_root_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, infectionThread), SC_MEMBER_END(Alllevels_Basefunc_Variables, infectionThread), FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, pathEndState), SC_MEMBER_END(Alllevels_Basefunc_Variables, pathEndState), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, event), SC_MEMBER_END(Alllevels_Basefunc_Variables, event.pData), FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, continueDrag), SC_MEMBER_END(Alllevels_Basefunc_Variables, continueDrag), FIXUP_END };
const STATECONTROLLER Alllevels_Basefunc_root = { &Alllevels_Basefunc_root_run_fc, &Alllevels_Basefunc_root_enter_fc, 0, 0, Alllevels_Basefunc_functions, 1, 2, &Alllevels_Perceptionconverter_root, Alllevels_Basefunc_root_strings };
const STATECONTROLLER Alllevels_Basefunc_FallingState = { &Alllevels_Basefunc_FallingState_run_fc, &Alllevels_Basefunc_FallingState_enter_fc, 0, Alllevels_Basefunc_FallingState_messages, Alllevels_Basefunc_functions, 3, 2, &Alllevels_Basefunc_WaitForPushEndState, 0 };
const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState = { &Alllevels_Basefunc_WaitForPushEndState_run_fc, &Alllevels_Basefunc_WaitForPushEndState_enter_fc, 0, Alllevels_Basefunc_WaitForPushEndState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Basefunc_DeadState = { &Alllevels_Basefunc_DeadState_run_fc, &Alllevels_Basefunc_DeadState_enter_fc, 0, Alllevels_Basefunc_DeadState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Basefunc_DamageReactionState = { &Alllevels_Basefunc_DamageReactionState_run_fc, &Alllevels_Basefunc_DamageReactionState_enter_fc, &Alllevels_Basefunc_DamageReactionState_destroy_fc, Alllevels_Basefunc_DamageReactionState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Basefunc_DragAmbientState = { &Alllevels_Basefunc_DragAmbientState_run_fc, 0, 0, 0, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Basefunc_HeldAsHumanShieldState = { &Alllevels_Basefunc_HeldAsHumanShieldState_run_fc, &Alllevels_Basefunc_HeldAsHumanShieldState_enter_fc, &Alllevels_Basefunc_HeldAsHumanShieldState_destroy_fc, Alllevels_Basefunc_HeldAsHumanShieldState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
f32 Alllevels_Basefunc_BeginInfectionCountdown(ScriptState *pSS);
#ifndef ALLLEVELS_WAIT_FOR_IDLE_ANIM_IN_HUMAN
static unsigned short Alllevels_Basefunc_WaitForIdleAnimation_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WaitForIdleAnimation_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WaitForIdleAnimation_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForIdleAnimation_fc = { Alllevels_Basefunc_WaitForIdleAnimation, sizeof(Alllevels_Basefunc_WaitForIdleAnimation_Frame), 0, Alllevels_Basefunc_WaitForIdleAnimation_fc_strings };
#endif
#ifdef ALLLEVELS_FOLLOW_TARGET_AND_WAYPOINT_IN_BASEFUNC
static unsigned short Alllevels_Basefunc_WaitForMovementToFinish_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_WaitForMovementToFinish_Frame, followUp), SC_MEMBER_END(Alllevels_Basefunc_WaitForMovementToFinish_Frame, followUp), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForMovementToFinish_fc = { Alllevels_Basefunc_WaitForMovementToFinish, sizeof(Alllevels_Basefunc_WaitForMovementToFinish_Frame), 0, Alllevels_Basefunc_WaitForMovementToFinish_fc_strings };
static unsigned short Alllevels_Guard_FollowTargetWithOffset_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame, tickCallback), SC_MEMBER_END(Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame, tickCallback), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Guard_FollowTargetWithOffset_fc = { Alllevels_Guard_FollowTargetWithOffset, sizeof(Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame, extraFlags), Alllevels_Guard_FollowTargetWithOffset_fc_strings };
static unsigned short Alllevels_Basefunc_FollowWaypointListOnce_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Alllevels_Basefunc_FollowWaypointListOnce_Frame, nextState), SC_MEMBER_END(Alllevels_Basefunc_FollowWaypointListOnce_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowWaypointListOnce_fc = { Alllevels_Basefunc_FollowWaypointListOnce, sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_FollowWaypointListOnce_Frame, controller), Alllevels_Basefunc_FollowWaypointListOnce_fc_strings };
#endif
#ifdef ALLLEVELS_FIND_BEST_COVER_IN_BASEFUNC
const FUNCTIONCONTROLLER Alllevels_Human_FindBestCover_fc = { Alllevels_Human_FindBestCover, sizeof(Alllevels_Basefunc_FindBestCover_Frame), SC_LOCALS_SIZE(Alllevels_Basefunc_FindBestCover_Frame, fallback), 0 };
#endif
#ifdef ALLLEVELS_OBJECT_IN_FRONT_IN_BASEFUNC
const FUNCTIONCONTROLLER Alllevels_Human_IsObjectInFront_fc = { Alllevels_Human_IsObjectInFront, sizeof(Alllevels_Basefunc_IsObjectInFront_Frame), 0, 0 };
#endif
const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc = { Alllevels_Basefunc_BeginInfectionCountdown, sizeof(Alllevels_Basefunc_BeginInfectionCountdown_Frame), 0, 0 };
const STATECONTROLLER Alllevels_Basefunc_WaitUntilDizzyState = { &Alllevels_Basefunc_WaitUntilDizzyState_run_fc, &Alllevels_Basefunc_WaitUntilDizzyState_enter_fc, &Alllevels_Basefunc_WaitUntilDizzyState_destroy_fc, Alllevels_Basefunc_WaitUntilDizzyState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Basefunc_FollowPathState = { &Alllevels_Basefunc_FollowPathState_run_fc, &Alllevels_Basefunc_FollowPathState_enter_fc, &Alllevels_Basefunc_FollowPathState_destroy_fc, Alllevels_Basefunc_FollowPathState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
static unsigned short Alllevels_Basefunc_DelayedCommandState_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(Alllevels_Basefunc_DelayedCommandState_Variables, event), SC_MEMBER_END(Alllevels_Basefunc_DelayedCommandState_Variables, event.pData), FIXUP_END };
const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState = { &Alllevels_Basefunc_DelayedCommandState_run_fc, &Alllevels_Basefunc_DelayedCommandState_enter_fc, &Alllevels_Basefunc_DelayedCommandState_destroy_fc, Alllevels_Basefunc_DelayedCommandState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, Alllevels_Basefunc_DelayedCommandState_strings };
f32 Alllevels_Basefunc_StartEventCameraWithAnimation(ScriptState *pSS);
const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithAnimation_fc = { Alllevels_Basefunc_StartEventCameraWithAnimation, sizeof(Alllevels_Basefunc_StartEventCameraWithAnimation_Frame), 0, 0 };
const STATECONTROLLER Alllevels_Basefunc_EventCameraState = { &Alllevels_Basefunc_EventCameraState_run_fc, 0, 0, Alllevels_Basefunc_EventCameraState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Basefunc_state11 = { &Alllevels_Basefunc_state11_run_fc, &Alllevels_Basefunc_state11_enter_fc, 0, 0, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState = { &Alllevels_Basefunc_BeingStrangledState_run_fc, &Alllevels_Basefunc_BeingStrangledState_enter_fc, 0, Alllevels_Basefunc_BeingStrangledState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
const STATECONTROLLER Alllevels_Basefunc_UnconsciousState = { &Alllevels_Basefunc_UnconsciousState_run_fc, &Alllevels_Basefunc_UnconsciousState_enter_fc, &Alllevels_Basefunc_UnconsciousState_destroy_fc, Alllevels_Basefunc_UnconsciousState_messages, Alllevels_Basefunc_functions, 2, 2, &Alllevels_Basefunc_root, 0 };
static const SCRIPTIMPORT Alllevels_Basefunc_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain;
extern REF Alllevels_Basefunc_savedCoverList;
extern u8 Alllevels_Basefunc_savedCoverListLookupPending;
extern u32 Alllevels_Basefunc_savedDamageUnarmed;
extern u32 Alllevels_Basefunc_savedDamageStrangulate;
extern u32 Alllevels_Basefunc_savedDamageCutThroat;
extern u32 Alllevels_Basefunc_savedDamageExplosive;
extern u32 Alllevels_Basefunc_savedDamageCloseCombat;
extern u32 Alllevels_Basefunc_savedDamageStrangleInElevator;
extern u32 Alllevels_Basefunc_savedDamagePoison;
extern u32 Alllevels_Basefunc_savedDamageAnesthetic;
extern u32 Alllevels_Basefunc_savedDamageAphrodisiac;
extern f32 Alllevels_Basefunc_savedLastNearDeathTime;
extern eEventCameraType Alllevels_Basefunc_savedEventCameraType;
extern s32 Alllevels_Basefunc_savedEventCameraPriority;
extern s32 Alllevels_Basefunc_savedEventCameraBoneAnimation;
extern eEventCameraPosition Alllevels_Basefunc_savedEventCameraPosition;
extern REF Alllevels_Basefunc_savedEventCameraSubject;
extern REF Alllevels_Basefunc_savedEventCameraLookAt;
extern REF Alllevels_Basefunc_savedEventCameraOwner;
extern f32 Alllevels_Basefunc_savedEventCameraDuration;
static const SAVEGAMESTATICS Alllevels_Basefunc_statics[] = { { SGST_RAW, sizeof(Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed), &Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain), &Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedCoverList), &Alllevels_Basefunc_savedCoverList }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedCoverListLookupPending), &Alllevels_Basefunc_savedCoverListLookupPending }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamageUnarmed), &Alllevels_Basefunc_savedDamageUnarmed }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamageStrangulate), &Alllevels_Basefunc_savedDamageStrangulate }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamageCutThroat), &Alllevels_Basefunc_savedDamageCutThroat }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamageExplosive), &Alllevels_Basefunc_savedDamageExplosive }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamageCloseCombat), &Alllevels_Basefunc_savedDamageCloseCombat }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamageStrangleInElevator), &Alllevels_Basefunc_savedDamageStrangleInElevator }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamagePoison), &Alllevels_Basefunc_savedDamagePoison }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamageAnesthetic), &Alllevels_Basefunc_savedDamageAnesthetic }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedDamageAphrodisiac), &Alllevels_Basefunc_savedDamageAphrodisiac }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedLastNearDeathTime), &Alllevels_Basefunc_savedLastNearDeathTime }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedEventCameraType), &Alllevels_Basefunc_savedEventCameraType }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedEventCameraPriority), &Alllevels_Basefunc_savedEventCameraPriority }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedEventCameraBoneAnimation), &Alllevels_Basefunc_savedEventCameraBoneAnimation }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedEventCameraPosition), &Alllevels_Basefunc_savedEventCameraPosition }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedEventCameraSubject), &Alllevels_Basefunc_savedEventCameraSubject }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedEventCameraLookAt), &Alllevels_Basefunc_savedEventCameraLookAt }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedEventCameraOwner), &Alllevels_Basefunc_savedEventCameraOwner }, { SGST_RAW, sizeof(Alllevels_Basefunc_savedEventCameraDuration), &Alllevels_Basefunc_savedEventCameraDuration }, { SGST_END, 0, 0 } };



const SCRIPTCREATOR __ob_script_Alllevels_Basefunc = {
    "Alllevels_Basefunc",
    sizeof(Alllevels_Basefunc_Variables),
    sizeof(Alllevels_Basefunc_StateVariables),
    &Alllevels_Basefunc_root,
    &__ob_script_Alllevels_Perceptionconverter,
    Alllevels_Basefunc_virtual_states,
    Alllevels_Basefunc_ProcessMessage,
    Alllevels_Basefunc_Initialize,
    Alllevels_Basefunc_statics,
    Alllevels_Basefunc_Imports,
    Alllevels_Basefunc_StaticImports,
    Alllevels_Basefunc_UnpackResources,
    Alllevels_Basefunc_UnpackStaticResources,
    Alllevels_Basefunc_properties
};



f32 Alllevels_Basefunc_OnKnockedUnconscious(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WaitForPushEndState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_WaitForPushEndState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->damageTaken = 0;
        pStateVariables->fallLanded = 0;
        pStateVariables->fellInWater = 0;
        pStateVariables->flag0_0 = 0;
        __ob_rt_unwind(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_FallingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_FallingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->fallHeight = 0.0f;
        ScriptImports.Zgeom__Getposition(&pStateVariables->startPosition, pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_FallingState_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData) {
    f32 fallHeight;
    s32 characterType;
    Alllevels_Basefunc_FallingState_Variables *pStateVariables;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Zgeom__Getposition(&pStateVariables->landPosition, pSS->m_rThis);
    fallHeight = pStateVariables->startPosition.y - pStateVariables->landPosition.y;
    pStateVariables->fallHeight = fallHeight;
    pStateVariables->fallDamage = (s32)((f32)pStateVariables->fallDamage + (fallHeight * 0.05f));
    if (pScriptVariables->fallDeathHeight < fallHeight) {
        characterType = pScriptVariables->characterType;
        if ((characterType == eCharacterType_Enemy) || (characterType == eCharacterType_Target) || (characterType == eCharacterType_Policeman)) {
            ScriptImports.Silevelcontrol__Incpusheddeath();
        }
        ScriptImports.Silevelcontrol__Incaccidentkill(pSS->m_rThis);
        pStateVariables->fallDamage += 0x3E8;
    }
    pStateVariables->fallLanded = 1;
    Alllevels_Basefunc_WaitForPushEndState_messages(pSS, msg, pData);
}

void Alllevels_Basefunc_FallingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_resumescript:
        Alllevels_Basefunc_FallingState_on_resumescript(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_WaitForPushEndState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_FallingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 result;
    u32 self;
    Alllevels_Basefunc_FallingState_Variables *pStateVariables;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (!ScriptImports.Zactor__Isragdollactive(pSS->m_rThis, pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.05f;
        }
check_ragdoll_fall:
        if (ScriptImports.Zactor__Isragdollactive(pSS->m_rThis, pSS->m_rThis) != 0 && !(pStateVariables->stateFlags & 2)) {
            if (!(pScriptVariables->fallDeathHeight <= pStateVariables->fallHeight)) {
                if (__ob_rt_check_timeout(pSS, 9)) {
                    return 0.0f;
                }
            case 9:
                ScriptImports.Zgeom__Getposition(&pStateVariables->landPosition, pSS->m_rThis);
                pFrame->m_lFunctionIndex = 10;
                pStateVariables->fallHeight = pStateVariables->startPosition.y - pStateVariables->landPosition.y;
                return 0.05f;
            }
        case 11:
resume_script:
            self = pSS->m_rThis;
            SF.SendScriptCommand(self, MSG_resumescript, NULL, self);
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        case 12:
        case 13:
        case 14:
        case 16:
            if (__ob_rt_check_timeout(pSS, 15)) {
                return 0.0f;
            }
        case 15:
            result = 1e+07f;
            pFrame->m_lFunctionIndex = 16;
            return result;
            return 0.0f;
        }
        goto resume_script;
        return 0.0f;
    case 6:
    case 7:
    case 8:
        goto check_ragdoll_fall;
    case 10:
        if (ScriptImports.Silevelcontrol__Isactorinwaterbox(pSS->m_rThis)) {
            pStateVariables->fellInWater = 1;
        }
        goto check_ragdoll_fall;
    case 17:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void Alllevels_Basefunc_WaitForPushEndState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_WaitForPushEndState_Variables *state = pSS->m_pStateVariables;
    const ScriptActorDamage *damage = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    f32 totalDamage = (f32)(state->damageTaken += damage->idamage);
    if (ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis) < totalDamage) {
        ((ScriptStateChangeArguments *)frame)->target =
            SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, frame, 0x14, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void Alllevels_Basefunc_WaitForPushEndState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_WaitForPushEndState_on_actorhurt(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_actorhurt_Payload *payload = pData;

    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_StartHurtReaction)->m_lInputSize;
    Alllevels_Basefunc_StartHurtReaction_Frame *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    frame->anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, payload->animName);
    __ob_rt_call(pSS, &frame->header, 0x15, SC_VIRTUAL_FUNCTION(pSS, VSlot_StartHurtReaction));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

typedef union {
    Alllevels_Basefunc_SetAlertTarget_Frame Alllevels_Basefunc_SetAlertTarget;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Basefunc_WaitForPushEndState_on_actorunconscious_Children;

void Alllevels_Basefunc_WaitForPushEndState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 characterType;
    Alllevels_Basefunc_WaitForPushEndState_Variables *pStateVariables;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(Alllevels_Basefunc_WaitForPushEndState_on_actorunconscious_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (((s32)ScriptImports.Zhm3Actor__Takedamage(pSS->m_rThis, (f32)pStateVariables->damageTaken) < 0) || (pStateVariables->flags & 2)) {
        characterType = pScriptVariables->characterType;
        pScriptVariables->killer = Alllevels_Perceptionconverter_savedHitman;
        if ((characterType == eCharacterType_Enemy) || (characterType == eCharacterType_Target) || (characterType == eCharacterType_Policeman)) {
            ScriptImports.Silevelcontrol__Incpusheddeath();
        }
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, stateFrame, 0x12, &__ob_rt_change_state);
    }
    ((volatile Alllevels_Basefunc_SetAlertTarget_Frame *)stateFrame)->actor = Alllevels_Perceptionconverter_savedHitman;
    __ob_rt_call(pSS, stateFrame, 0x13, &Alllevels_Basefunc_SetAlertTarget_fc);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_WaitForPushEndState_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_WaitForPushEndState_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_WaitForPushEndState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_WaitForPushEndState_on_disarm(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->isArmed = 0;
}

void Alllevels_Basefunc_WaitForPushEndState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_WaitForPushEndState_on_ragdollinwater(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_WaitForPushEndState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->fellInWater = 1;
}

void Alllevels_Basefunc_WaitForPushEndState_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { FallInWater = 1 << 1,
        FallLanded = 1 << 2 };
    enum { DeathStateSlot = 3,
        ReactToPerceptionSlot = 15,
        PlayOnce = 1 };
    Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;
    const Alllevels_Basefunc_WaitForPushEndState_Variables *state = pSS->m_pStateVariables;
    u32 frameSize = sizeof(ScriptStateTransitionFrame);
    u32 requiredSize = SC_VIRTUAL_FUNCTION(pSS, ReactToPerceptionSlot)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize < requiredSize) {
        frameSize = requiredSize;
    }
    frame = SF.Alloc(frameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if ((s32)ScriptImports.Zhm3Actor__Takedamage(pSS->m_rThis, (f32)state->damageTaken) < 0) {
        variables->killer = Alllevels_Perceptionconverter_savedHitman;
        ((ScriptStateChangeArguments *)frame)->target =
            SC_VIRTUAL_STATE(pSS, DeathStateSlot);
        __ob_rt_call_state(pSS, frame, 0x16, &__ob_rt_change_state);
    } else if (state->flags & FallLanded) {
        if (state->flags & FallInWater) {
            variables->killer = Alllevels_Perceptionconverter_savedHitman;
            ScriptImports.Silevelcontrol__Incaccidentkill(pSS->m_rThis);
            ((ScriptStateChangeArguments *)frame)->target =
                SC_VIRTUAL_STATE(pSS, DeathStateSlot);
            __ob_rt_call_state(pSS, frame, 0x17, &__ob_rt_change_state);
        } else {
            ((Alllevels_Basefunc_SetAlertTarget_Frame *)frame)->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, frame, 0x18, &Alllevels_Basefunc_SetAlertTarget_fc);
        }
    } else {
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)frame;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, frame, 0x19, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        {
            volatile Alllevels_Perceptionconverter_StorePerception_Frame *vargs = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)frame;
            vargs->type = ePerceptionType_HitmanVisible;
            vargs->level = eInterestlevel_Threatening;
            vargs->target = Alllevels_Perceptionconverter_savedHitman;
            vargs->info = ePerceptionInfo_NONE;
        }
        __ob_rt_call(pSS, frame, 0x1A, &Alllevels_Perceptionconverter_StorePerception_fc);
        ((Alllevels_Perceptionconverter_DispatchPerceptionToHandler_Frame *)frame)->perception = variables->perception;
        __ob_rt_call(pSS, frame, 0x1B, SC_VIRTUAL_FUNCTION(pSS, ReactToPerceptionSlot));
    }
    SF.Free(frame);
}

void Alllevels_Basefunc_WaitForPushEndState_on_updatescriptpriority(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_WaitForPushEndState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_cam_leavecamera:
        Alllevels_Basefunc_WaitForPushEndState_on_cam_leavecamera(pSS, msg, pData);
        return;
    case MSG_lnkanimend:
        Alllevels_Basefunc_WaitForPushEndState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_actordamage:
        Alllevels_Basefunc_WaitForPushEndState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_updatescriptpriority:
        Alllevels_Basefunc_WaitForPushEndState_on_updatescriptpriority(pSS, msg, pData);
        return;
    case MSG_cam_entercamera:
        Alllevels_Basefunc_WaitForPushEndState_on_cam_entercamera(pSS, msg, pData);
        return;
    case MSG_actordead:
        Alllevels_Basefunc_WaitForPushEndState_on_actordead(pSS, msg, pData);
        return;
    case MSG_actorunconscious:
        Alllevels_Basefunc_WaitForPushEndState_on_actorunconscious(pSS, msg, pData);
        return;
    case MSG_resumescript:
        Alllevels_Basefunc_WaitForPushEndState_on_resumescript(pSS, msg, pData);
        return;
    case MSG_disarm:
        Alllevels_Basefunc_WaitForPushEndState_on_disarm(pSS, msg, pData);
        return;
    case MSG_actorhurt:
        Alllevels_Basefunc_WaitForPushEndState_on_actorhurt(pSS, msg, pData);
        return;
    case MSG_ragdollinwater:
        Alllevels_Basefunc_WaitForPushEndState_on_ragdollinwater(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_WaitForPushEndState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_WaitForPushEndState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (ScriptImports.Zhm3Actor__Actorbeingpushed(pSS->m_rThis) != 0) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 1.0f;
        } else {
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 1.0f;
        }
    case 7:
        SF.SendScriptCommand(pSS->m_rThis, MSG_resumescript, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Basefunc_SetPathFollowerWaypointList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *frame;
    const volatile Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        ScriptImports.Pathfollower__Setexternalwaypointlist(vframe->controller, vframe->waypoints);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_TryPlayIdleAnimationSegment(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *frame;
    const volatile Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, vframe->clip, vframe->playbackMode)) {
            next = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
            next->clip = vframe->clip;
            next->playbackMode = vframe->playbackMode;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        } else {
            frame->played = 0;
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
    case 2:
        frame->played = 1;
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_TryPlayAnimationSegment(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_TryPlayAnimationSegment_Frame *frame;
    const volatile Alllevels_Basefunc_TryPlayAnimationSegment_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_TryPlayAnimationSegment_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_TryPlayAnimationSegment_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, (s16)vframe->clip, vframe->playbackMode)) {
            ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vframe->clip, vframe->playbackMode, 0.0f, -1.0f, 1.0f);
            frame->played = 1;
        } else {
            frame->played = 0;
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_TryPlayAnimationSegmentPf(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_TryPlayAnimationSegmentPf_Frame *frame;
    const volatile Alllevels_Basefunc_TryPlayAnimationSegmentPf_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_TryPlayAnimationSegmentPf_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_TryPlayAnimationSegmentPf_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Canplayanimpf(pSS->m_rThis, (s16)vframe->clip, vframe->playbackMode)) {
            ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vframe->clip, vframe->playbackMode, 0.0f, -1.0f, 1.0f);
            frame->played = 1;
        } else {
            frame->played = 0;
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_Frame *frame;
    const volatile Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Canplayanimpf(pSS->m_rThis, (s16)vframe->clip, vframe->playbackMode)) {
            next = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
            next->clip = vframe->clip;
            next->playbackMode = vframe->playbackMode;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        } else {
            frame->played = 0;
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
    case 2:
        frame->played = 1;
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_TryPlayIdleAnimationRange(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_TryPlayIdleAnimationRange_Frame *frame;
    const volatile Alllevels_Basefunc_TryPlayIdleAnimationRange_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_TryPlayIdleAnimationRange_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_TryPlayIdleAnimationRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, (s16)vframe->clip, vframe->playbackMode)) {
            next = pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *playback = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)next;
                playback->clip = vframe->clip;
                playback->playbackMode = vframe->playbackMode;
                playback->from = vframe->from;
                playback->to = vframe->to;
                playback->speed = vframe->speed;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
            return SC_CONTINUE;
        } else {
            frame->played = 0;
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
    case 2:
        frame->played = 1;
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_TryPlayIdleAnimationRangePf(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_TryPlayIdleAnimationRangePf_Frame *frame;
    const volatile Alllevels_Basefunc_TryPlayIdleAnimationRangePf_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_TryPlayIdleAnimationRangePf_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_TryPlayIdleAnimationRangePf_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Canplayanimpf(pSS->m_rThis, (s16)vframe->clip, vframe->playbackMode)) {
            next = pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *playback = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)next;
                playback->clip = vframe->clip;
                playback->playbackMode = vframe->playbackMode;
                playback->from = vframe->from;
                playback->to = vframe->to;
                playback->speed = vframe->speed;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
            return SC_CONTINUE;
        } else {
            frame->played = 0;
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
    case 2:
        frame->played = 1;
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_TryPlayAnimationSegmentAndWait(ScriptState *pSS) {
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame *frame;
    const volatile Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame *)pFrame;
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
        if (ScriptImports.Zlink__Canplayanim(pSS->m_rThis, (s16)vframe->clip, vframe->playbackMode)) {
            next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            next->clip = vframe->clip;
            next->playbackMode = vframe->playbackMode;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        } else {
            frame->played = 0;
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
            return __ob_rt_return(pSS);
        }
    case 2:
        frame->played = 1;
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_DeadState_enter(ScriptState *pSS) {
    enum { SecondaryAnimationFinished = 1 << 9,
        Sedated = 1 << 12 };
    enum { SetTensionSlot = 0,
        BeforeDeathSlot = 66 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;
    const FUNCTIONCONTROLLER *const *virtualFunctions;
    LocalVarEntry *child;
    u16 frameSize = sizeof(LocalVarEntry);
    u16 requiredSize;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        virtualFunctions = pSS->m_pFunctionsVirtualTable;
        requiredSize = virtualFunctions[SetTensionSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = virtualFunctions[BeforeDeathSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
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
        __ob_rt_unwind(pSS);
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, BeforeDeathSlot));
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Die(pSS->m_rThis);
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, SetTensionSlot));
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StopMovement_fc);
        return SC_CONTINUE;
    case 4:
        variables->status &= ~Sedated;
        variables->status |= SecondaryAnimationFinished;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
void Alllevels_Basefunc_DeadState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_DeadState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_DeadState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Basefunc_DeadState_on_lnkanimend(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_DeadState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_DeadState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_HandleDeath)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_HandleDeath));
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags |= SC_NO_MESSAGES;
        pFrame->m_lFunctionIndex = 3;
        return SC_SUSPEND;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Basefunc_PlayWaitingIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_DamageReactionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Threatening;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_DamageReactionState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->infectionType = 0;
        pScriptVariables->perception.level = eInterestlevel_Neutral;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_DamageReactionState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->idamagetype != Alllevels_Basefunc_savedDamageAnesthetic) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_DamageReactionState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_DamageReactionState_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_DamageReactionState_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_DamageReactionState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_DamageReactionState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_DamageReactionState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_DamageReactionState_on_updatescriptpriority(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_DamageReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Basefunc_DamageReactionState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_cam_entercamera:
        Alllevels_Basefunc_DamageReactionState_on_cam_entercamera(pSS, msg, pData);
        return;
    case MSG_cam_leavecamera:
        Alllevels_Basefunc_DamageReactionState_on_cam_leavecamera(pSS, msg, pData);
        return;
    case MSG_updatescriptpriority:
        Alllevels_Basefunc_DamageReactionState_on_updatescriptpriority(pSS, msg, pData);
        return;
    case MSG_actordead:
        Alllevels_Basefunc_DamageReactionState_on_actordead(pSS, msg, pData);
        return;
    case MSG_actordamage:
        Alllevels_Basefunc_DamageReactionState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_scriptlnkubanimend:
        Alllevels_Basefunc_DamageReactionState_on_scriptlnkubanimend(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_DamageReactionState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_DamageReactionState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeDamageFlags[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, status)];
        union {
            u32 damageFlags;
            struct {
                u8 beforeDamageType[3];
                s8 damageType;
            };
        };
        u8 beforeDamageAnimation[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, damageAnimation) - SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, secondsUntilDizzy)];
        anim damageAnimation;
    } DamageVariables;
    typedef struct {
        LocalVarEntry header;
        REF sedatingActor;
    } SedationArguments;
    enum { CheckDamageSlot = 58,
        ApplyDamageSlot = 63,
        Sedated = 1 << 12,
        PoisonDamage = 1000000,
        PlayOnce = 1 };
    u16 frameSize = sizeof(SedationArguments);
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DamageVariables *variables = pSS->m_pScriptVariables;
    const FUNCTIONCONTROLLER *const *table;
    const FUNCTIONCONTROLLER *controller;
    volatile Alllevels_Basefunc_ApplyDamage_Frame *damage;
    s8 damageType;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        table = (const FUNCTIONCONTROLLER *const *)pSS->m_pFunctionsVirtualTable;
        requiredSize = table[CheckDamageSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = table[ApplyDamageSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, CheckDamageSlot));
        return SC_CONTINUE;
    case 2:
        damageType = variables->damageType;
        if (damageType == (s32)Alllevels_Basefunc_savedDamagePoison) {
            damage = (volatile Alllevels_Basefunc_ApplyDamage_Frame *)pFrame->m_pNextVariables;
            damage->attacker = Alllevels_Perceptionconverter_savedHitman;
            damage->damage = PoisonDamage;
            damage->damageType = variables->damageType;
            damage->hitClip = variables->damageAnimation;
            damage->weapon = 0;
            damage->playbackMode = PlayOnce;
            damage->reaction = 0;
            controller = SC_VIRTUAL_FUNCTION(pSS, ApplyDamageSlot);
            __ob_rt_call(pSS, pFrame, 3, controller);
            return SC_CONTINUE;
        }
        if (damageType == (s32)Alllevels_Basefunc_savedDamageAnesthetic) {
            variables->damageFlags |= Sedated;
            ScriptImports.Silevelcontrol__Incsedates();
            ((Alllevels_Basefunc_SetAlertTarget_Frame *)pFrame->m_pNextVariables)->actor = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_SetAlertTarget_fc);
            return SC_CONTINUE;
        }
    case 3:
        goto restart;
    case 4:
    default:
restart:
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
    Alllevels_Perceptionconverter_root_enter_Frame Alllevels_Perceptionconverter_root_enter;
} Alllevels_Basefunc_root_enter_Children;

f32 Alllevels_Basefunc_root_enter(ScriptState *pSS) {
    typedef struct {
        u32 actorFlags;
        u8 before00C[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, moveSpeedMultiplier) - SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, lastVisualFlags)];
        s32 playbackSegment;
        u8 beforeReactionStates[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, objectInteraction) - SC_MEMBER_END(Alllevels_Basefunc_Variables, moveSpeedMultiplier)];
        const STATECONTROLLER *reactionStates[6];
        u8 beforeSpeechContext[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, speechContext) - SC_MEMBER_END(Alllevels_Basefunc_Variables, respondToThreat)];
        s32 speechContext;
        eMoveSet moveSet;
        s32 pathStatus;
        u8 beforeTarget[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, target) - SC_MEMBER_END(Alllevels_Basefunc_Variables, pathStatus)];
        REF target;
        ScriptPerception perception;
        u8 beforeStatus[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, status) - SC_MEMBER_END(Alllevels_Basefunc_Variables, perception)];
        union {
            u32 mask;
            struct {
                u32 pathReached : 1;
                u32 hasUseable : 1;
                u32 pathCanceled : 1;
                u32 bit3 : 1;
                u32 bit4 : 1;
                u32 bit5 : 1;
                u32 bit6 : 1;
                u32 isArmed : 1;
                u32 linkAnimEnded : 1;
                u32 animationFinished : 1;
                u32 firstScriptAnimEnded : 1;
                u32 secondScriptAnimEnded : 1;
                u32 sedated : 1;
                u32 strangledInElevator : 1;
                u32 : 18;
            } flag;
            struct {
                u8 low[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, status) + 0x2 - SC_MEMBER_END(Alllevels_Basefunc_Variables, strangulatedLevel)];
                s8 bodyPosition;
                s8 damageType;
            } bytes;
        } status;
        s8 secondsUntilDizzy;
        u8 beforePlayback[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, playback) - SC_MEMBER_END(Alllevels_Basefunc_Variables, secondsUntilDizzy)];
        s32 playback;
        u8 beforeCounter[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, commandCount) - SC_MEMBER_END(Alllevels_Basefunc_Variables, playback)];
        s32 commandCount;
        u8 beforeFallDeathHeight[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, fallDeathHeight) - SC_MEMBER_END(Alllevels_Basefunc_Variables, commandCount)];
        f32 fallDeathHeight;
        f32 ignoreDamageChance;
        f32 lastPainTime;
        f32 pathNotifyDist;
        u8 beforeKiller[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, killer) - SC_MEMBER_END(Alllevels_Basefunc_Variables, pathNotifyDist)];
        REF killer;
        REF sedationTarget;
        REF sedationDisguise;
        u8 beforeInfectionThread[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, infectionThread) - SC_MEMBER_END(Alllevels_Basefunc_Variables, disguise)];
        ScriptState *infectionThread;
        const STATECONTROLLER *pendingState;
        u8 beforeAlienScript[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, useableScript) - SC_MEMBER_END(Alllevels_Basefunc_Variables, pathEndState)];
        REF alienScript;
        const FUNCTIONCONTROLLER *continueDrag;
        eCharacterType characterType;
        u8 beforeDamageAnimation[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, damageAnimation) - SC_MEMBER_END(Alllevels_Basefunc_Variables, characterType)];
        anim damageAnimation;
        u8 beforeCover[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, position) - SC_MEMBER_END(Alllevels_Basefunc_Variables, damageAnimation)];
        sCover cover;
        REF randomListEntry;
    } BasefuncVariables;
    typedef char check_basefunc_variables[(sizeof(void *) != 4 || sizeof(BasefuncVariables) == 0x17C) ? 1 : -1];
    LocalVarEntry *pFrame;
    BasefuncVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(Alllevels_Basefunc_root_enter_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->ignoreDamageChance = 0.9f;
        variables->fallDeathHeight = 200.0f;
        variables->continueDrag = NULL;
        variables->pathNotifyDist = -200.0f;
        variables->alienScript = 0;
        variables->status.flag.bit5 = 0;
        variables->status.flag.bit3 = 0;
        variables->status.flag.bit4 = 0;
        variables->status.flag.isArmed = 0;
        variables->status.flag.sedated = 0;
        variables->status.flag.pathReached = 1;
        variables->status.flag.linkAnimEnded = 1;
        variables->status.flag.animationFinished = 1;
        variables->status.flag.firstScriptAnimEnded = 1;
        variables->status.flag.secondScriptAnimEnded = 1;
        variables->status.flag.pathCanceled = 0;
        variables->status.flag.hasUseable = 0;
        variables->status.flag.bit6 = 0;
        variables->infectionThread = NULL;
        variables->lastPainTime = 0.0f;
        variables->commandCount = 0;
        variables->pendingState = NULL;
        variables->status.bytes.damageType = 0;
        variables->status.bytes.bodyPosition = 0;
        variables->status.flag.strangledInElevator = 0;
        ScriptImports.Zhm3Actor__Setcharactertype(pSS->m_rThis, variables->characterType);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_FetchLevelCoverList_fc);
        return SC_CONTINUE;
    case 3:
        if (ScriptImports.Zhm3Actor__Gethitpoints(pSS->m_rThis) == 0.0f) {
            switch (variables->characterType) {
            case eCharacterType_Enemy:
                ScriptImports.Zhm3Actor__Initializehitpoints(pSS->m_rThis,
                    Alllevels_Perceptionconverter_savedDifficultySettings.iguardhitpoints);
                break;
            case eCharacterType_Policeman:
                ScriptImports.Zhm3Actor__Initializehitpoints(pSS->m_rThis,
                    Alllevels_Perceptionconverter_savedDifficultySettings.iguardhitpoints);
                break;
            case eCharacterType_Target:
                ScriptImports.Zhm3Actor__Initializehitpoints(pSS->m_rThis,
                    Alllevels_Perceptionconverter_savedDifficultySettings.itargethitpoints);
                break;
            default:
                ScriptImports.Zhm3Actor__Initializehitpoints(pSS->m_rThis,
                    Alllevels_Perceptionconverter_savedDifficultySettings.icivilianhitpoints);
                break;
            }
        }
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WaitOneSecond(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_DragAmbientState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    } FullBodyArguments;
    typedef struct {
        LocalVarEntry header;
        u8 loop : 1;
        u8 : 7;
        anim clip;
    } UpperBodyArguments;
    enum { DragPlaybackMode = 5,
        SuppressScriptMessages = 0x100 };
    LocalVarEntry *pFrame;
    const Alllevels_Basefunc_Variables *variables;
    volatile Alllevels_Basefunc_DragAmbientState_run_Frame *drag;
    u16 frameSize = sizeof(FullBodyArguments);

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    drag = (volatile Alllevels_Basefunc_DragAmbientState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (variables->continueDrag != NULL) {
            u16 size = variables->continueDrag->m_lInputSize;
            if (frameSize < size) {
                frameSize = size;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SuppressScriptMessages;
        drag->ambientClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Drag/Ambient");
        drag->panicClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Panic");
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = drag->ambientClip;
            args->playbackMode = DragPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->clip = drag->panicClip;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables)->mirror = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, variables->continueDrag);
        return SC_CONTINUE;
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return SC_SUSPEND;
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

f32 Alllevels_Basefunc_FindBestCoverFromPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        typedef struct {
            LocalVarEntry header;
            sCover result;
            volatile f32 maxDistance;
            volatile eDirection direction;
            v3 threatPosition;
            sCover fallback;
        } CoverSearchFrame;
        CoverSearchFrame *frame = (CoverSearchFrame *)pFrame;
        if (Alllevels_Basefunc_savedCoverList == 0) {
            frame->fallback.indx = -1;
            frame->result = frame->fallback;
        } else {
            ScriptImports.Coverlist__Getbestcoverfrompos(&frame->result, Alllevels_Basefunc_savedCoverList,
                pSS->m_rThis, &frame->threatPosition, frame->maxDistance, frame->direction);
        }
        break;
    }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_ResolveAnimationId(ScriptState *pSS) {
    s16 signedValue;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_ResolveAnimationId_Frame *frame;
    const volatile Alllevels_Basefunc_ResolveAnimationId_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        signedValue = vframe->currentClip;
        if (signedValue == 0) {
            frame->result = ScriptImports.Zlink__Getanim(pSS->m_rThis, frame->name);
            break;
        }
        frame->result = vframe->currentClip;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_HeldAsHumanShieldState_enter(ScriptState *pSS) {
    Alllevels_Perceptionconverter_StorePerception_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_StorePerception_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_StorePerception_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
        next = (Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->type = ePerceptionType_HitmanHumanShield;
        *(s32 *)&next->level = eInterestlevel_Threatening;
        *(volatile s32 *)&next->target = Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&next->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_HeldAsHumanShieldState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_HeldAsHumanShieldState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    LocalVarEntry *stateFrame;
    f32 healthAfterDamage;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    healthAfterDamage = ScriptImports.Zhm3Actor__Takedamage(pSS->m_rThis, (f32)payload->idamage);
    ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAIN, eAudioEvent_PAIN);
    if (healthAfterDamage < 0.0f) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_HeldAsHumanShieldState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushed_Children;

void Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Perceptionconverter_StorePerception_Frame *stateFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushed_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) {
        *(s32 *)&stateFrame->type = ePerceptionType_HitmanVisible;
        *(s32 *)&stateFrame->level = eInterestlevel_Threatening;
        *(volatile s32 *)&stateFrame->target = Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&stateFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &stateFrame->header, 7, &Alllevels_Perceptionconverter_StorePerception_fc);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_WaitForPushEndState);
    __ob_rt_call_state(pSS, &stateFrame->header, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushedfalling_Children;

void Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Perceptionconverter_StorePerception_Frame *stateFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushedfalling_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) {
        *(s32 *)&stateFrame->type = ePerceptionType_HitmanVisible;
        ((Alllevels_Perceptionconverter_StorePerception_TargetWord *)stateFrame)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))4;
        *(volatile s32 *)&stateFrame->target = Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&stateFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &stateFrame->header, 5, &Alllevels_Perceptionconverter_StorePerception_fc);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_FallingState;
    __ob_rt_call_state(pSS, &stateFrame->header, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_HeldAsHumanShieldState_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_SetAlertTarget_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_SetAlertTarget_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->actor = 0;
    __ob_rt_call(pSS, &callFrame->header, 4, &Alllevels_Basefunc_SetAlertTarget_fc);
    SF.Free(callFrame);
}

void Alllevels_Basefunc_HeldAsHumanShieldState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_HeldAsHumanShieldState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

typedef union {
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
} Alllevels_Basefunc_HeldAsHumanShieldState_on_resumefromzombie_Children;

void Alllevels_Basefunc_HeldAsHumanShieldState_on_resumefromzombie(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 lSize;
    LocalVarEntry *callFrame;
    u32 inputSize;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToThreateningPerception)->m_lInputSize;
    lSize = sizeof(Alllevels_Basefunc_HeldAsHumanShieldState_on_resumefromzombie_Children);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    callFrame = SF.Alloc(lSize);
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) {
        *(s32 *)&((Alllevels_Perceptionconverter_StorePerception_Frame *)callFrame)->type = ePerceptionType_HitmanVisible;
        *(s32 *)&((Alllevels_Perceptionconverter_StorePerception_Frame *)callFrame)->level = eInterestlevel_Threatening;
        {
            volatile Alllevels_Perceptionconverter_StorePerception_Frame *vargs = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)callFrame;
            vargs->target = Alllevels_Perceptionconverter_savedHitman;
            vargs->info = ePerceptionInfo_NONE;
        }
        __ob_rt_call(pSS, callFrame, 9, &Alllevels_Perceptionconverter_StorePerception_fc);
    }
    *(u16 *)&((Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)callFrame)->clip = (u16)Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
    ((Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)callFrame)->playbackMode = ANIMCON_StopMatching;
    __ob_rt_call(pSS, callFrame, 0xA, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
    __ob_rt_call(pSS, callFrame, 0xB, SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToThreateningPerception));
    SF.Free(callFrame);
}

void Alllevels_Basefunc_HeldAsHumanShieldState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Basefunc_HeldAsHumanShieldState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_actorpushed:
        Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushed(pSS, msg, pData);
        return;
    case MSG_actordamage:
        Alllevels_Basefunc_HeldAsHumanShieldState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_resumefromzombie:
        Alllevels_Basefunc_HeldAsHumanShieldState_on_resumefromzombie(pSS, msg, pData);
        return;
    case MSG_actorunconscious:
        Alllevels_Basefunc_HeldAsHumanShieldState_on_actorunconscious(pSS, msg, pData);
        return;
    case MSG_actordead:
        Alllevels_Basefunc_HeldAsHumanShieldState_on_actordead(pSS, msg, pData);
        return;
    case MSG_actorpushedfalling:
        Alllevels_Basefunc_HeldAsHumanShieldState_on_actorpushedfalling(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_HeldAsHumanShieldState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_HeldAsHumanShieldState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 timeoutSeconds;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ScriptImports.Scene__Getobjectposition(&pScriptVariables->perception.pos, Alllevels_Perceptionconverter_savedHitman);
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_HUMANSHIELDHELDASSHIELD, eAudioEvent_HITMAN_THREATENING);
        pFrame->m_lFunctionIndex = 5;
        timeoutSeconds = (ScriptImports.Engine__Random() * 8.0f) + 8.0f;
        return timeoutSeconds;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        timeoutSeconds = 0.0f;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void Alllevels_Basefunc_Imports(ScriptState *pSS) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Perceptionconverter_Imports(pSS);
    SF.Input(&pScriptVariables->characterType, sizeof(pScriptVariables->characterType));
    SF.Input(&pScriptVariables->waypointList, sizeof(pScriptVariables->waypointList));
}

f32 Alllevels_Basefunc_WaitUntilDizzyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WaitUntilDizzyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->infectionThread = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_WaitUntilDizzyState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_WaitUntilDizzyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    Alllevels_Basefunc_WaitUntilDizzyState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_WaitUntilDizzyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    REF actor;
    Alllevels_Basefunc_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        return 1.0f;
    case 2:
        if (--variables->secondsUntilDizzy > 0) {
            goto restart_countdown;
        }
        actor = pSS->m_rThis;
        SF.SendScriptCommand(actor, MSG_dizzybyinfection, NULL, actor);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    default:
restart_countdown:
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
#ifndef ALLLEVELS_STATUS_BITS_IN_MISSION_AND_SUPPORT
f32 Alllevels_Basefunc_GetStatusBit8(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_GetStatusBit8_Frame *frame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_GetStatusBit8_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((u32)pScriptVariables->status >> 8) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_GetStatusBit10(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_GetStatusBit10_Frame *frame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_GetStatusBit10_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((u32)pScriptVariables->status >> 0xA) & 1;
    }
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Basefunc_F22(ScriptState *pSS) {
    typedef struct {
        u32 actorFlags;
        u8 before00C[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, moveSpeedMultiplier) - SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, lastVisualFlags)];
        s32 playbackSegment;
        u8 beforeReactionStates[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, objectInteraction) - SC_MEMBER_END(Alllevels_Basefunc_Variables, moveSpeedMultiplier)];
        const STATECONTROLLER *reactionStates[6];
        u8 beforeSpeechContext[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, speechContext) - SC_MEMBER_END(Alllevels_Basefunc_Variables, respondToThreat)];
        s32 speechContext;
        eMoveSet moveSet;
        s32 pathStatus;
        u8 beforeTarget[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, target) - SC_MEMBER_END(Alllevels_Basefunc_Variables, pathStatus)];
        REF target;
        ScriptPerception perception;
        u8 beforeStatus[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, status) - SC_MEMBER_END(Alllevels_Basefunc_Variables, perception)];
        union {
            u32 mask;
            struct {
                u32 pathReached : 1;
                u32 hasUseable : 1;
                u32 pathCanceled : 1;
                u32 bit3 : 1;
                u32 bit4 : 1;
                u32 bit5 : 1;
                u32 bit6 : 1;
                u32 isArmed : 1;
                u32 linkAnimEnded : 1;
                u32 animationFinished : 1;
                u32 firstScriptAnimEnded : 1;
                u32 secondScriptAnimEnded : 1;
                u32 sedated : 1;
                u32 strangledInElevator : 1;
                u32 : 18;
            } flag;
            struct {
                u8 low[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, status) + 0x2 - SC_MEMBER_END(Alllevels_Basefunc_Variables, strangulatedLevel)];
                s8 bodyPosition;
                s8 damageType;
            } bytes;
        } status;
        s8 secondsUntilDizzy;
        u8 beforePlayback[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, playback) - SC_MEMBER_END(Alllevels_Basefunc_Variables, secondsUntilDizzy)];
        s32 playback;
        u8 beforeCounter[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, commandCount) - SC_MEMBER_END(Alllevels_Basefunc_Variables, playback)];
        s32 commandCount;
        u8 beforeFallDeathHeight[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, fallDeathHeight) - SC_MEMBER_END(Alllevels_Basefunc_Variables, commandCount)];
        f32 fallDeathHeight;
        f32 ignoreDamageChance;
        f32 lastPainTime;
        f32 pathNotifyDist;
        u8 beforeKiller[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, killer) - SC_MEMBER_END(Alllevels_Basefunc_Variables, pathNotifyDist)];
        REF killer;
        REF sedationTarget;
        REF sedationDisguise;
        u8 beforeInfectionThread[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, infectionThread) - SC_MEMBER_END(Alllevels_Basefunc_Variables, disguise)];
        ScriptState *infectionThread;
        const STATECONTROLLER *pendingState;
        u8 beforeAlienScript[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, useableScript) - SC_MEMBER_END(Alllevels_Basefunc_Variables, pathEndState)];
        REF alienScript;
        const FUNCTIONCONTROLLER *continueDrag;
        eCharacterType characterType;
        u8 beforeDamageAnimation[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, damageAnimation) - SC_MEMBER_END(Alllevels_Basefunc_Variables, characterType)];
        anim damageAnimation;
        u8 beforeCover[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, position) - SC_MEMBER_END(Alllevels_Basefunc_Variables, damageAnimation)];
        sCover cover;
        REF randomListEntry;
    } BasefuncVariables;
    typedef char check_basefunc_variables[(sizeof(void *) != 4 || sizeof(BasefuncVariables) == 0x17C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 option : 1;
        u8 : 7;
        REF object;
        const FUNCTIONCONTROLLER *callback;
        u8 reserved : 1;
        u8 released : 1;
        u8 : 6;
        REF objectScript;
        s32 useResult;
        s32 outcome;
    } UseObjectFrame;
    typedef struct {
        LocalVarEntry header;
        u8 done : 1;
        u8 : 7;
        REF user;
    } ReserveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 option : 1;
        u8 : 7;
        uptr object;
        const FUNCTIONCONTROLLER *callback;
    } UseArguments;
    typedef struct {
        LocalVarEntry header;
        REF root;
    } RootArguments;
    typedef char check_use_object_frame[(sizeof(void *) != 4 ||
                                            (sizeof(UseObjectFrame) == 0x34 && sizeof(UseArguments) == 0x24))
            ? 1
            : -1];
    enum { ReserveOffset = 0,
        ReleaseOffset = 4,
        HandOverOffset = 0x18 };
    enum { UseFailed = 3 };
    LocalVarEntry *pFrame;
    BasefuncVariables *variables;
    volatile UseObjectFrame *use;
    const FUNCTIONCONTROLLER *entry;
    u16 frameSize = sizeof(UseObjectFrame);

    pFrame = __ob_rt_frame(pSS);
    UseObjectFrame *frame = (UseObjectFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    use = (volatile UseObjectFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        if (use->callback != NULL) {
            u16 size = use->callback->m_lInputSize;
            if (frameSize < size) {
                frameSize = size;
            }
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
    case 1:
        use->objectScript = SF.FindScriptStateByRef(use->object, "alllevels.useable.useable_object");
        entry = SF.GetAlienVirtualTableEntry(use->objectScript, ReserveOffset);
        if (use->objectScript != 0) {
            u16 required = entry->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < required) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, required);
            }
        }
        ((volatile ReserveArguments *)pFrame->m_pNextVariables)->user =
            SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
        return __ob_rt_alien_call(pSS, use->objectScript, pFrame, 2, entry);
    case 2:
        use->reserved = *(const u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (!use->reserved) {
            frame->result = UseFailed;
            break;
        }
        {
            volatile UseArguments *args = (volatile UseArguments *)pFrame->m_pNextVariables;
            args->object = use->object;
            args->callback = use->callback;
            args->option = use->option;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        use->useResult = ((const UseArguments *)pFrame->m_pNextVariables)->result;
        use->outcome = use->useResult;
        if (variables->pathStatus == 2) {
            if (ScriptImports.Scene__Objecthascontroller(use->object, "ScriptC") == 0) {
                frame->result = use->outcome;
                break;
            }
            entry = SF.GetAlienVirtualTableEntry(use->objectScript, HandOverOffset);
            if (use->objectScript != 0) {
                u16 required = entry->m_lInputSize;
                if (pFrame->m_lNextVariablesSize < required) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, required);
                }
            }
            ((volatile RootArguments *)pFrame->m_pNextVariables)->root = SF.GetRootScriptStateRef();
            return __ob_rt_alien_call(pSS, use->objectScript, pFrame, 4, entry);
        }
        entry = SF.GetAlienVirtualTableEntry(use->objectScript, ReleaseOffset);
        if (use->objectScript != 0) {
            u16 required = entry->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < required) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, required);
            }
        }
        return __ob_rt_alien_call(pSS, use->objectScript, pFrame, 5, entry);
    case 5:
        use->released = ((const ReserveArguments *)pFrame->m_pNextVariables)->done;
    case 4:
        frame->result = use->outcome;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptActorDamage *payload = pData;
    u32 lSize;
    LocalVarEntry *callFrame;
    s32 rowner;
    u32 inputSize;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ApplyDamage)->m_lInputSize;
    lSize = sizeof(Alllevels_Basefunc_StartInfectionCountdown_Frame);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    callFrame = SF.Alloc(lSize);
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->ihitlink == 1) && (payload->idamage > 0) && (payload->idamagetype != Alllevels_Basefunc_savedDamageAnesthetic)) {
        payload->idamage = 0x3E8;
    }
    if (payload->idamagetype == Alllevels_Basefunc_savedDamageAnesthetic) {
        pScriptVariables->infectionType = (s8)Alllevels_Basefunc_savedDamageAnesthetic;
        payload->idamage = 1;
        ((Alllevels_Basefunc_StartInfectionCountdown_Frame *)callFrame)->secondsUntilDizzy = 2;
        __ob_rt_call_any(pSS, callFrame, 6, &Alllevels_Basefunc_StartInfectionCountdown_fc);
    }
    if (SF.GetPriority(pSS) > 0) {
        SF.SetPriority(pSS, 0);
    }
    rowner = payload->rowner;
    if ((rowner != 0) && (rowner != Alllevels_Perceptionconverter_savedHitman)) {
        if ((ScriptImports.Engine__Random() < pScriptVariables->ignoreDamageChance) && (payload->idamagetype != Alllevels_Basefunc_savedDamageExplosive)) {
            payload->idamage = 0;
        }
    }
    {
        volatile Alllevels_Basefunc_ApplyDamage_Frame *vargs = (volatile Alllevels_Basefunc_ApplyDamage_Frame *)callFrame;
        vargs->attacker = payload->rowner;
        vargs->damage = payload->idamage;
        vargs->damageType = payload->idamagetype;
        vargs->hitClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, *(const char **)&payload->shitanim);
    }
    {
        volatile Alllevels_Basefunc_ApplyDamage_Frame *vargs = (volatile Alllevels_Basefunc_ApplyDamage_Frame *)callFrame;
        vargs->weapon = payload->rweapon;
        vargs->playbackMode = payload->ianimmode;
        vargs->reaction = payload->ihitlink;
    }
    __ob_rt_call(pSS, callFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_ApplyDamage));
    SF.Free(callFrame);
}

void Alllevels_Basefunc_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_on_actordropitemsinhands(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
    ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
}

typedef union {
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Basefunc_on_actorpushed_Children;

void Alllevels_Basefunc_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Perceptionconverter_StorePerception_Frame *stateFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(Alllevels_Basefunc_on_actorpushed_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) {
        *(s32 *)&stateFrame->type = ePerceptionType_HitmanVisible;
        *(s32 *)&stateFrame->level = eInterestlevel_Threatening;
        *(volatile s32 *)&stateFrame->target = Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&stateFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &stateFrame->header, 9, &Alllevels_Perceptionconverter_StorePerception_fc);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_WaitForPushEndState);
    __ob_rt_call_state(pSS, &stateFrame->header, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Basefunc_on_actorpushedfalling_Children;

void Alllevels_Basefunc_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Perceptionconverter_StorePerception_Frame *stateFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(Alllevels_Basefunc_on_actorpushedfalling_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) {
        *(s32 *)&stateFrame->type = ePerceptionType_HitmanVisible;
        ((Alllevels_Perceptionconverter_StorePerception_TargetWord *)stateFrame)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))4;
        *(volatile s32 *)&stateFrame->target = Alllevels_Perceptionconverter_savedHitman;
        *(volatile s32 *)&stateFrame->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, &stateFrame->header, 0xB, &Alllevels_Perceptionconverter_StorePerception_fc);
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_FallingState;
    __ob_rt_call_state(pSS, &stateFrame->header, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_on_actorunconscious(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_SetAlertTarget_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_SetAlertTarget_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile Alllevels_Basefunc_SetAlertTarget_Frame *)callFrame)->actor = Alllevels_Perceptionconverter_savedHitman;
    __ob_rt_call(pSS, &callFrame->header, 4, &Alllevels_Basefunc_SetAlertTarget_fc);
    SF.Free(callFrame);
}

void Alllevels_Basefunc_on_disarm(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->isArmed = 0;
}

void Alllevels_Basefunc_on_dizzybyinfection(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->bodyPosition = ScriptImports.Zhm3Actor__Getbodyposition(pSS->m_rThis);
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_DamageReactionState;
    __ob_rt_call_state(pSS, stateFrame, 0xF, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_on_enterhumanshieldstate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_HeldAsHumanShieldState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_on_enterstranglestate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_BeingStrangledState;
    __ob_rt_call_state(pSS, stateFrame, 0x10, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_on_hitmanisdead(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Zactor__Stoppath(pSS->m_rThis);
}

void Alllevels_Basefunc_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_lnkanimend_Payload *payload = pData;
    s32 animId2;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    animId2 = payload->animId;
    if (pScriptVariables->idleAnimation == animId2) {
        pScriptVariables->linkAnimEnded = 1;
        return;
    }
    if (pScriptVariables->playback == animId2) {
        pScriptVariables->animationFinished = 1;
    }
}

void Alllevels_Basefunc_on_makedeaf(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hearingSuppressed = 1;
}

void Alllevels_Basefunc_on_pathcanceled(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathStatus = 3;
    pScriptVariables->runToPositionActive = 0;
}

void Alllevels_Basefunc_on_pathchanged(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_on_patherror(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathStatus = 1;
    pScriptVariables->runToPositionActive = 0;
}

void Alllevels_Basefunc_on_pathfinished(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathStatus = 2;
    pScriptVariables->runToPositionActive = 0;
}

void Alllevels_Basefunc_on_pathnotify(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_on_pathonewaypathended(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    sptr pathEndState;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->pathEndState != 0) {
        ScriptImports.Pathfollower__Setpathtype(ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower"), pScriptVariables->pathtype);
        pathEndState = pScriptVariables->pathEndState;
        pScriptVariables->pathEndState = 0;
        *(sptr *)&pScriptVariables->idleState = pathEndState;
        if (pathEndState != 0) {
            *(sptr *)&((ScriptStateChangeArguments *)callFrame)->target = pathEndState;
            __ob_rt_call_state(pSS, callFrame, 3, &__ob_rt_change_state);
        }
    }
    SF.Free(callFrame);
}

void Alllevels_Basefunc_on_pathopendoor(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_on_pathrequest(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_on_resumescript(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 lSize;
    Alllevels_Perceptionconverter_StorePerception_Frame *callFrame;
    u32 inputSize;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_DispatchPerceptionToHandler)->m_lInputSize;
    lSize = sizeof(Alllevels_Perceptionconverter_StorePerception_Frame);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    callFrame = SF.Alloc(lSize);
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    *(s32 *)&callFrame->type = ePerceptionType_HitmanVisible;
    *(s32 *)&callFrame->level = eInterestlevel_Threatening;
    *(volatile s32 *)&callFrame->target = Alllevels_Perceptionconverter_savedHitman;
    *(volatile s32 *)&callFrame->info = ePerceptionInfo_NONE;
    __ob_rt_call(pSS, &callFrame->header, 0xD, &Alllevels_Perceptionconverter_StorePerception_fc);
    {
        typedef struct {
            LocalVarEntry header;
            ScriptPerception perception;
        } PerceptionCall;
        const Alllevels_Basefunc_Variables *record = pScriptVariables;
        PerceptionCall *arguments = (PerceptionCall *)callFrame;
        arguments->perception = record->perception;
    }
    __ob_rt_call(pSS, &callFrame->header, 0xE, SC_VIRTUAL_FUNCTION(pSS, VSlot_DispatchPerceptionToHandler));
    SF.Free(callFrame);
}

void Alllevels_Basefunc_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_scriptlnkubanimend_Payload *payload = pData;
    s32 animId;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    animId = payload->animId;
    if (pScriptVariables->firstScriptAnim == animId) {
        pScriptVariables->firstScriptAnim = 0;
        pScriptVariables->firstScriptAnimEnded = 1;
        return;
    }
    if (pScriptVariables->secondScriptAnim == animId) {
        pScriptVariables->secondScriptAnim = 0;
        pScriptVariables->secondScriptAnimEnded = 1;
    }
}

void Alllevels_Basefunc_on_unmakedeaf(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hearingSuppressed = 0;
}

f32 Alllevels_Basefunc_MoveToLocationWaitingForElevator(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *frame;
    const volatile Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *vframe;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (ScriptImports.Zhm3Actor__Isenteringorleavingelevator(pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.0f;
        } else {
        case 6:
        case 7:
        case 8:
        case 10:
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            pScriptVariables->pathStatus = 0;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            frame->moveResult = ScriptImports.Zactor__Movetolocationq(pSS->m_rThis, vframe->location, vframe->speed, vframe->moveSetID, vframe->moveState);
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            if (vframe->moveResult == 0) {
                pFrame->m_lFunctionIndex = 10;
                return 0.001f;
            }
        case 11:
            *(s8 *)&frame->moveSucceeded = pScriptVariables->pathStatus == 0;
            break;
        }
        return 0.0f;
    }
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_ELEVATOR_MOVE_IN_MODULE_SUPPORT
f32 Alllevels_Basefunc_MoveToPositionWaitingForElevator(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *frame;
    const volatile Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *vframe;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (ScriptImports.Zhm3Actor__Isenteringorleavingelevator(pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.0f;
        } else {
        case 6:
        case 7:
        case 8:
        case 10:
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            pScriptVariables->pathStatus = 0;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            frame->moveResult = ScriptImports.Zactor__Movetoposq(pSS->m_rThis, &frame->vector, vframe->speed, vframe->moveSet, vframe->moveState);
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            if (vframe->moveResult == 0) {
                pFrame->m_lFunctionIndex = 10;
                return 0.001f;
            }
        case 11:
            frame->moveSucceeded = pScriptVariables->pathStatus == 0;
            break;
        }
        return 0.0f;
    }
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Basefunc_StartHurtReaction(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PerformWaypointAction(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PrepareForDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_ReactToDamageStatus(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_InitializeFollowPath(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_EnterNearDeathState(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_ArriveAtWaypoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_ReactToHit(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_UseAtWaypoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_RecoverFromUnconsciousness(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_CheckWaypointUsable(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_CheckWaypointUsable_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_CheckWaypointUsable_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hitmanisdead:
        Alllevels_Basefunc_on_hitmanisdead(pSS, msg, pData);
        return;
    case MSG_lnkanimend:
        Alllevels_Basefunc_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_pathcanceled:
        Alllevels_Basefunc_on_pathcanceled(pSS, msg, pData);
        return;
    case MSG_pathfinished:
        Alllevels_Basefunc_on_pathfinished(pSS, msg, pData);
        return;
    case MSG_patherror:
        Alllevels_Basefunc_on_patherror(pSS, msg, pData);
        return;
    case MSG_pathnotify:
        Alllevels_Basefunc_on_pathnotify(pSS, msg, pData);
        return;
    case MSG_pathchanged:
        Alllevels_Basefunc_on_pathchanged(pSS, msg, pData);
        return;
    case MSG_scriptlnkubanimend:
        Alllevels_Basefunc_on_scriptlnkubanimend(pSS, msg, pData);
        return;
    case MSG_pathonewaypathended:
        Alllevels_Basefunc_on_pathonewaypathended(pSS, msg, pData);
        return;
    case MSG_pathopendoor:
        Alllevels_Basefunc_on_pathopendoor(pSS, msg, pData);
        return;
    case MSG_pathrequest:
        Alllevels_Basefunc_on_pathrequest(pSS, msg, pData);
        return;
    case MSG_enterhumanshieldstate:
        Alllevels_Basefunc_on_enterhumanshieldstate(pSS, msg, pData);
        return;
    case MSG_actordamage:
        Alllevels_Basefunc_on_actordamage(pSS, msg, pData);
        return;
    case MSG_actordropitemsinhands:
        Alllevels_Basefunc_on_actordropitemsinhands(pSS, msg, pData);
        return;
    case MSG_unmakedeaf:
        Alllevels_Basefunc_on_unmakedeaf(pSS, msg, pData);
        return;
    case MSG_makedeaf:
        Alllevels_Basefunc_on_makedeaf(pSS, msg, pData);
        return;
    case MSG_actorunconscious:
        Alllevels_Basefunc_on_actorunconscious(pSS, msg, pData);
        return;
    case MSG_actorpushedfalling:
        Alllevels_Basefunc_on_actorpushedfalling(pSS, msg, pData);
        return;
    case MSG_disarm:
        Alllevels_Basefunc_on_disarm(pSS, msg, pData);
        return;
    case MSG_resumescript:
        Alllevels_Basefunc_on_resumescript(pSS, msg, pData);
        return;
    case MSG_enterstranglestate:
        Alllevels_Basefunc_on_enterstranglestate(pSS, msg, pData);
        return;
    case MSG_actordead:
        Alllevels_Basefunc_on_actordead(pSS, msg, pData);
        return;
    case MSG_actorpushed:
        Alllevels_Basefunc_on_actorpushed(pSS, msg, pData);
        return;
    case MSG_dizzybyinfection:
        Alllevels_Basefunc_on_dizzybyinfection(pSS, msg, pData);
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

f32 Alllevels_Basefunc_FollowPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 controller;
    Alllevels_Basefunc_FollowPathState_Variables *pStateVariables;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->usewalk = 1;
        pStateVariables->playanimswhilewalking = 1;
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        pStateVariables->pathFollower = controller;
        pStateVariables->usewalk = ScriptImports.Pathfollower__Getusewalk(controller);
        pStateVariables->playanimswhilewalking = ScriptImports.Pathfollower__Getplayanimswhilewalking(pStateVariables->pathFollower);
        pScriptVariables->pathCanceled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_FollowPathState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopMovement_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_FollowPathState_on_pathcanceled(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathReached = 1;
    pScriptVariables->pathCanceled = 1;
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

void Alllevels_Basefunc_FollowPathState_on_patherror(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathReached = 1;
    pScriptVariables->pathCanceled = 1;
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

void Alllevels_Basefunc_FollowPathState_on_pathnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pathReached = 1;
    pScriptVariables->pathCanceled = 0;
}

void Alllevels_Basefunc_FollowPathState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_patherror:
        Alllevels_Basefunc_FollowPathState_on_patherror(pSS, msg, pData);
        return;
    case MSG_pathnotify:
        Alllevels_Basefunc_FollowPathState_on_pathnotify(pSS, msg, pData);
        return;
    case MSG_pathcanceled:
        Alllevels_Basefunc_FollowPathState_on_pathcanceled(pSS, msg, pData);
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

f32 Alllevels_Basefunc_FollowPathState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 moveRunRes : 1;
        u8 moveWalkRes : 1;
        u8 checkWpRes : 1;
        u8 alienRes : 1;
        u8 foundValidWp : 1;
    } FrameBitFlags;
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
    } BitResultArgs;
    typedef struct {
        LocalVarEntry header;
        u8 flagsByte;
        u8 pad15[3];
        f32 notifyDist;
        REF alienTarget;
        REF moveTarget;
    } PathStateFrame;
    typedef char check_bf_s8_frame[(sizeof(void *) != 4 ||
                                       SC_MEMBER_OFFSET(PathStateFrame, moveTarget) == 0x20)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        REF primaryRef;
        REF secondaryRef;
    } RefArgs;
    enum {
        SlotWait = 19,
        SlotMoveRun = 20,
        SlotMoveWalk = 26,
        SlotCheckWp = 52,
        SlotInit = 53,
        SlotArrive = 54,
        SlotAction = 55,
        SlotUse = 56,
        AlienSlotStart = 0,
        AlienSlotGetTarget = 3,
        AlienSlotFinish = 6,
    };

    u16 frameSize = 0;
    u16 requiredSize;
    const FUNCTIONCONTROLLER *fc;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    FrameBitFlags *frameBits = (FrameBitFlags *)pFrame;
    Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;
    Alllevels_Basefunc_FollowPathState_Variables *state = pSS->m_pStateVariables;
    PathStateFrame *frame = (PathStateFrame *)pFrame;
    volatile PathStateFrame *vframe = (volatile PathStateFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (variables->useableScript != 0) {
            requiredSize = SF.GetAlienVirtualTableEntry(variables->useableScript, AlienSlotStart * 4)->m_lInputSize;
            if (frameSize < requiredSize) {
                frameSize = requiredSize;
            }
        }
        if (variables->useableScript != 0) {
            requiredSize = SF.GetAlienVirtualTableEntry(variables->useableScript, AlienSlotGetTarget * 4)->m_lInputSize;
            if (frameSize < requiredSize) {
                frameSize = requiredSize;
            }
        }
        if (variables->useableScript != 0) {
            requiredSize = SF.GetAlienVirtualTableEntry(variables->useableScript, AlienSlotFinish * 4)->m_lInputSize;
            if (frameSize < requiredSize) {
                frameSize = requiredSize;
            }
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotWait)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotMoveRun)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotMoveWalk)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotUse)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotAction)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotArrive)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotInit)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, SlotCheckWp)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        if (frameSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(frameSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vframeBits->foundValidWp = 0;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, SlotInit));
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
wp_loop:
        if (!vframeBits->foundValidWp && (variables->status & BASEFUNC_STATUS_PATH_REACHED)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            variables->hasUseable = 0;
            variables->currentWaypoint = ScriptImports.Pathfollower__Getnextwaypoint(state->pathFollower);
            ((volatile RefArgs *)pFrame->m_pNextVariables)->secondaryRef = variables->currentWaypoint;
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, SlotCheckWp));
            return SC_CONTINUE;
        }
    case 8:
        if (variables->status & BASEFUNC_STATUS_HAS_USEABLE) {
            fc = SF.GetAlienVirtualTableEntry(variables->useableScript, AlienSlotGetTarget * 4);
            if (variables->useableScript != 0) {
                u16 sz = fc->m_lInputSize;
                if (pFrame->m_lNextVariablesSize < sz) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, sz);
                }
            }
            ((volatile RefArgs *)pFrame->m_pNextVariables)->secondaryRef = pSS->m_rThis;
            return __ob_rt_alien_call(pSS, variables->useableScript, pFrame, 9, fc);
        }
        vframe->moveTarget = variables->currentWaypoint;
        vframe->notifyDist = variables->pathNotifyDist;
do_move:
        ScriptImports.Zactor__Setpathnotify(pSS->m_rThis, vframe->notifyDist);
        if (state->flags & 1) {
            variables->pathReached = 0;
            ((volatile RefArgs *)pFrame->m_pNextVariables)->secondaryRef = vframe->moveTarget;
            __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, SlotMoveRun));
            return SC_CONTINUE;
        }
        variables->pathReached = 0;
        ((volatile RefArgs *)pFrame->m_pNextVariables)->secondaryRef = vframe->moveTarget;
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, SlotMoveWalk));
        return SC_CONTINUE;
    case 6:
        vframeBits->checkWpRes = ((const BitResultArgs *)pFrame->m_pNextVariables)->status.result;
        if (!vframeBits->checkWpRes) {
            if (ScriptImports.Scene__Objecthascontroller(variables->currentWaypoint, "ScriptC") != 0) {
                variables->useableScript = SF.FindScriptStateByRef(variables->currentWaypoint, "alllevels.useable.useable_object");
                if (variables->useableScript != 0) {
                    variables->hasUseable = 1;
                    fc = SF.GetAlienVirtualTableEntry(variables->useableScript, AlienSlotStart * 4);
                    if (variables->useableScript != 0) {
                        u16 sz = fc->m_lInputSize;
                        if (pFrame->m_lNextVariablesSize < sz) {
                            __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, sz);
                        }
                    }
                    ((volatile RefArgs *)pFrame->m_pNextVariables)->secondaryRef = SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
                    return __ob_rt_alien_call(pSS, variables->useableScript, pFrame, 7, fc);
                }
            }
mark_valid:
            vframeBits->foundValidWp = 1;
        }
        goto wp_loop;
    case 7:
        vframeBits->alienRes = ((const BitResultArgs *)pFrame->m_pNextVariables)->status.result;
        if (vframeBits->alienRes) {
            goto mark_valid;
        }
        goto wp_loop;
    case 9:
        vframe->alienTarget = ((const volatile RefArgs *)pFrame->m_pNextVariables)->primaryRef;
        vframe->moveTarget = vframe->alienTarget;
        vframe->notifyDist = -0.1f;
        goto do_move;
    case 10:
        frameBits->moveRunRes = ((const BitResultArgs *)pFrame->m_pNextVariables)->status.result;
        goto arrive;
    case 11:
        frameBits->moveWalkRes = ((const BitResultArgs *)pFrame->m_pNextVariables)->status.result;
arrive:
        ((RefArgs *)pFrame->m_pNextVariables)->primaryRef = variables->currentWaypoint;
        __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, SlotArrive));
        return SC_CONTINUE;
    case 12:
        if ((state->flags & 3) == 3) {
        case 13:
        case 14:
        case 17:
            if (!(variables->status & BASEFUNC_STATUS_PATH_REACHED)) {
                if (__ob_rt_check_timeout(pSS, 15)) {
                    return 0.0f;
                }
            case 15:
                __ob_rt_call(pSS, pFrame, 16, SC_VIRTUAL_FUNCTION(pSS, SlotWait));
                return SC_CONTINUE;
            }
        } else {
        case 19:
            if (!(variables->status & BASEFUNC_STATUS_PATH_REACHED)) {
                u16 flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 19;
                        return SC_YIELD;
                    }
                }
            }
        }
    case 18:
        if (!(variables->status & BASEFUNC_STATUS_PATH_CANCELED)) {
            ((volatile RefArgs *)pFrame->m_pNextVariables)->primaryRef = variables->currentWaypoint;
            __ob_rt_call(pSS, pFrame, 20, SC_VIRTUAL_FUNCTION(pSS, SlotAction));
            return SC_CONTINUE;
        }
    case 20:
        if ((variables->status & (BASEFUNC_STATUS_HAS_USEABLE | BASEFUNC_STATUS_PATH_CANCELED)) == 2) {
            ((volatile RefArgs *)pFrame->m_pNextVariables)->primaryRef = variables->currentWaypoint;
            __ob_rt_call(pSS, pFrame, 21, SC_VIRTUAL_FUNCTION(pSS, SlotUse));
            return SC_CONTINUE;
        }
    case 22:
        variables->pathCanceled = 0;
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 16:
        pFrame->m_lFunctionIndex = 17;
        return 0.001f;
    case 21: {
        fc = SF.GetAlienVirtualTableEntry(variables->useableScript, AlienSlotFinish * 4);
        if (variables->useableScript != 0) {
            u16 sz = fc->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < sz) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, sz);
            }
        }
        ((volatile RefArgs *)pFrame->m_pNextVariables)->primaryRef = SF.GetRootScriptStateRef();
        return __ob_rt_alien_call(pSS, variables->useableScript, pFrame, 22, fc);
    }
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Basefunc_PlayIdleAnimationSegment(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *vframe;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->linkAnimEnded = 0;
        pScriptVariables->idleAnimation = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vframe->clip, vframe->playbackMode, 0.0f, -1.0f, 1.0f);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_PLAY_INTERP_WAIT_IN_MODULE_SUPPORT
f32 Alllevels_Basefunc_PlayIdleInterpolatedAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *frame;
    const volatile Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *vframe;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->linkAnimEnded = 0;
        pScriptVariables->idleAnimation = ScriptImports.Zlink__Playaniminterpolated(pSS->m_rThis, (s16)vframe->clip, (v3 *)&frame->positionX, (v3 *)&frame->directionX, vframe->blendTime, vframe->start, vframe->end, vframe->speed, vframe->playbackMode);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame *frame;
    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame *vframe;
    s32 playbackId;
    u16 flags;
    v3 *position;
    v3 *direction;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame *)pFrame;
    vframe = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        position = &frame->position;
        direction = (v3 *)&frame->directionX;
        vframe->anchorObject = vframe->anchor;
        ScriptImports.Zgeom__Getposdir(vframe->anchorObject, position, direction);
        pScriptVariables->playback = 0;
        vframe->directionX = -vframe->directionX;
        vframe->directionY = -vframe->directionY;
        vframe->directionZ = -vframe->directionZ;
        pScriptVariables->animationFinished = 0;
        playbackId = ScriptImports.Zlink__Playaniminterpolated(pSS->m_rThis, vframe->clip, position, direction, vframe->blendFrames, vframe->start, vframe->endFrame, vframe->speed, vframe->playbackMode);
        pScriptVariables->playback = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->status & BASEFUNC_STATUS_ANIMATION_FINISHED)) {
                flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    }
                }
            }
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject(ScriptState *pSS) {
    Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame *frame;
    const volatile Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame *vframe;
    LocalVarEntry *child;
    v3 *direction;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame *)pFrame;
    direction = (v3 *)&frame->directionX;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposdir(vframe->alignTo, (v3 *)&frame->positionX, direction);
        ScriptImports.Math__Vneg(direction);
        next = (Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *)next;
            vargs->clip = (u16)vframe->clip;
            vargs->positionX = vframe->positionX;
            vargs->positionY = vframe->positionY;
            vargs->positionZ = vframe->positionZ;
            vargs->directionX = vframe->directionX;
            vargs->directionY = vframe->directionY;
            vargs->directionZ = vframe->directionZ;
            vargs->blendTime = vframe->blendTime;
        }
        *(volatile s32 *)&next->start = 0;
        {
            volatile Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame *)next;
            vargs->end = -1.0f;
            vargs->speed = (f32)vframe->speed;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_PLAY_INTERP_WAIT_END_IN_MISSION
f32 Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd(ScriptState *pSS) {
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *frame;
    const volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *vframe;
    LocalVarEntry *child;
    v3 *direction;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame;
    direction = (v3 *)&frame->directionX;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zgeom__Getposdir(vframe->spot, (v3 *)&frame->positionX, direction);
        ScriptImports.Math__Vneg(direction);
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = vframe->clip;
        *(volatile s32 *)&next->pos.x = vframe->positionX;
        *(volatile s32 *)&next->pos.y = vframe->positionY;
        *(volatile s32 *)&next->pos.z = vframe->positionZ;
        *(volatile s32 *)&next->dir.x = vframe->directionX;
        *(volatile s32 *)&next->dir.y = vframe->directionY;
        *(volatile s32 *)&next->dir.z = vframe->directionZ;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->blendOut = vframe->landing;
        *(volatile s32 *)&next->start = 0;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = vframe->playbackMode;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Basefunc_PlayInterpolatedAnimationAndWait(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end;
        f32 landing;
        f32 speed;
        f32 start;
        const FUNCTIONCONTROLLER *volatile followUp;
        volatile u16 clip;
        v3 direction;
        v3 position;
    } InterpolatedArguments;
    typedef struct {
        LocalVarEntry header;
        const FUNCTIONCONTROLLER *followUp;
    } WaitArguments;
    enum { DeferAsyncCalls = 1 };
    LocalVarEntry *pFrame;
    const InterpolatedArguments *arguments;
    Alllevels_Basefunc_Variables *variables;
    s32 animationHandle;
    f32 landing;
    u16 frameSize = sizeof(Alllevels_Basefunc_WaitForAnimationToEnd_Frame);
    u16 controllerSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    arguments = (const InterpolatedArguments *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= DeferAsyncCalls;
        if (arguments->followUp != NULL) {
            controllerSize = arguments->followUp->m_lInputSize;
            if (controllerSize > frameSize) {
                frameSize = controllerSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->animationFinished = 0;
        variables->playback = 0;
        landing = arguments->landing;
        animationHandle = ScriptImports.Zlink__Playaniminterpolated(
            pSS->m_rThis, (anim)arguments->clip, &arguments->position, &arguments->direction,
            landing, arguments->start, arguments->end, arguments->speed, arguments->mode);
        variables->playback = animationHandle;
        pSS->m_Flags &= ~DeferAsyncCalls;
        if (animationHandle != 0) {
            ((WaitArguments *)pFrame->m_pNextVariables)->followUp = arguments->followUp;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WaitForAnimationToEnd_fc);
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
f32 Alllevels_Basefunc_StartAnimationSegment(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vframe->clip, vframe->playbackMode, 0.0f, -1.0f, 1.0f);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayIdleAnimationRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *playback;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleAnimation = 0;
        pScriptVariables->linkAnimEnded = 0;
        pScriptVariables->idleAnimation = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, playback->clip, playback->playbackMode, playback->from, playback->to, playback->speed);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayAnimationRangeAndWait(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *playback;
    s32 playbackId;
    u16 flags;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->playback = 0;
        pScriptVariables->animationFinished = 0;
        playbackId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, playback->clip, playback->playbackMode, playback->from, playback->to, playback->speed);
        pScriptVariables->playback = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->status & BASEFUNC_STATUS_ANIMATION_FINISHED)) {
                flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    }
                }
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayAnimationSegmentAndWait(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        volatile u16 clip;
    } PlayArguments;
    enum { MessagesBlocked = 0x100,
        AnimationFinished = 0x200 };
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *variables;
    const PlayArguments *arguments;
    u16 flags;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    arguments = (const PlayArguments *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        variables->animationFinished = 0;
        variables->playback = 0;
        variables->playback = ScriptImports.Zlink__Playanimsegment(
            pSS->m_rThis, (anim)arguments->clip, arguments->mode, 0.0f, -1.0f, 1.0f);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (ScriptImports.Zhm3Actor__Isenteringorleavingelevator(pSS->m_rThis)) {
            if (variables->playback != 0) {
waitInElevator:
                if (ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, variables->playback)) {
                    if (!(pSS->m_Flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    case 2:
                        goto waitInElevator;
                    }
                }
            }
        } else if (variables->playback != 0) {
waitForFinish:
            if (!(variables->status & AnimationFinished)) {
                flags = pSS->m_Flags;
                if (!(flags & MessagesBlocked)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 3;
                        return SC_YIELD;
                    case 3:
                        goto waitForFinish;
                    }
                }
            }
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        variables->animationFinished = 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll_Frame *vframe;
    u16 flags;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->playback = 0;
        pScriptVariables->animationFinished = 0;
        pScriptVariables->playback = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, (s16)vframe->clip, vframe->playbackMode, 0.0f, -1.0f, 1.0f);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        pFrame->m_lFunctionIndex = 2;
        return vframe->ragdollDelay;
    case 2:
        ScriptImports.Zhm3Actor__Activateragdollnextframe(pSS->m_rThis);
        if (pScriptVariables->playback == 0) {
            break;
        }
    case 3:
        if (pScriptVariables->status & BASEFUNC_STATUS_ANIMATION_FINISHED) {
            break;
        }
        flags = pSS->m_Flags;
        if (flags & SC_NO_MESSAGES) {
            break;
        }
        if (!(flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 3;
            return SC_YIELD;
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayHitReaction(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_TryPlayAnimationSegmentAndWait;
    SendDamagePerception_Frame SendDamagePerception;
} Alllevels_Basefunc_PlayPainFacialExpression_Children;

f32 Alllevels_Basefunc_PlayPainFacialExpression(ScriptState *pSS) {
    volatile Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame *next;
    SendDamagePerception_Frame *next2;
    volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next3;
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_PlayPainFacialExpression_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile Alllevels_Basefunc_PlayPainFacialExpression_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayPainFacialExpression_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayPainFacialExpression_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zactor__Isdead(pSS->m_rThis)) {
            next3 = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
            next3->clip = Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain;
            next3->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 2:
        if (!ScriptImports.Zactor__Isdead(pSS->m_rThis)) {
            next = (volatile Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            next->clip = vframe->clip;
            next->playbackMode = vframe->playbackMode;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        next2 = (SendDamagePerception_Frame *)pFrame->m_pNextVariables;
        vframe->played = ((Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame *)next2)->played;
        next2->damageSource = vframe->damageSource;
        __ob_rt_call(pSS, pFrame, 4, &SendDamagePerception_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayAnimationWithHandTarget(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 hand;
        s32 mode;
        s32 blendFrames;
        REF target;
        const FUNCTIONCONTROLLER *whileHeld;
        anim clip;
        u8 before2C[0x2C - 0x2A];
        u8 blendOut : 1;
        u8 : 7;
        s32 clipFrames;
        f32 blendOutStart;
        f32 startTime;
        f32 weight;
    } HandTargetFrame;
    typedef struct {
        LocalVarEntry header;
        s32 hand;
        REF target;
    } HeldArguments;
    typedef char check_hand_target_frame[(sizeof(void *) != 4 ||
                                             (sizeof(HandTargetFrame) == 0x40 && sizeof(HeldArguments) == 0x1C &&
                                                 sizeof(ScriptAnimationSegmentFrame) == 0x28))
            ? 1
            : -1];
    enum { HandTargetExit = 15 };
    const f32 framesPerSecond = 30.0f;
    const f32 nextFrame = 0.01f;
    LocalVarEntry *pFrame;
    volatile HandTargetFrame *hold;
    u16 frameSize = sizeof(ScriptAnimationSegmentFrame);

    pFrame = __ob_rt_frame(pSS);
    hold = (volatile HandTargetFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        if (hold->whileHeld != NULL) {
            u16 size = hold->whileHeld->m_lInputSize;
            if (frameSize < size) {
                frameSize = size;
            }
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = HandTargetExit;
    }
    case 1:
        hold->blendOut = 0;
        hold->clipFrames = ScriptImports.Zlink__Getnumberofframes(pSS->m_rThis, hold->clip);
        if (hold->blendFrames == -1) {
            hold->blendFrames = hold->clipFrames;
        } else {
            hold->blendOut = 1;
        }
        if (hold->blendFrames != -1) {
            hold->startTime = ScriptImports.Engine__Gettime();
            hold->weight = 0.0f;
            {
                volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)pFrame->m_pNextVariables;
                args->clip = hold->clip;
                args->playbackMode = hold->mode;
                args->from = 0.0f;
                args->to = (f32)hold->blendFrames;
                args->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
    case 3:
    case 4:
blendIn:
        if (!(1.0f <= hold->weight)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ScriptImports.Zactor__Sethandtarget(pSS->m_rThis, hold->hand, hold->target, hold->weight);
            pFrame->m_lFunctionIndex = 6;
            return nextFrame;
        }
    case 7:
        if (hold->whileHeld != NULL) {
            {
                HeldArguments *args = (HeldArguments *)pFrame->m_pNextVariables;
                args->target = hold->target;
                args->hand = hold->hand;
            }
            __ob_rt_call(pSS, pFrame, 8, hold->whileHeld);
            return SC_CONTINUE;
        }
    case 8:
        if (hold->blendOut) {
            hold->blendOutStart = (f32)hold->blendFrames;
            hold->blendFrames = hold->clipFrames - hold->blendFrames;
            hold->startTime = ScriptImports.Engine__Gettime();
            hold->weight = 1.0f;
            {
                volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)pFrame->m_pNextVariables;
                args->clip = hold->clip;
                args->playbackMode = hold->mode;
                args->from = hold->blendOutStart + 1.0f;
                args->to = (f32)hold->clipFrames;
                args->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
            return SC_CONTINUE;
        }
    case 14:
release:
        if (__ob_rt_check_timeout(pSS, HandTargetExit)) {
            return 0.0f;
        }
    case HandTargetExit:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Sethandtarget(pSS->m_rThis, hold->hand, hold->target, 0.0f);
        break;
    case 6:
        hold->weight = (ScriptImports.Engine__Gettime() - hold->startTime) * framesPerSecond / (f32)hold->blendFrames;
        goto blendIn;
    case 9:
    case 10:
    case 11:
blendOutLoop:
        if (!(hold->weight <= 0.0f)) {
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
        case 12:
            ScriptImports.Zactor__Sethandtarget(pSS->m_rThis, hold->hand, hold->target, hold->weight);
            pFrame->m_lFunctionIndex = 13;
            return nextFrame;
        }
        goto release;
    case 13:
        hold->weight = 1.0f - (ScriptImports.Engine__Gettime() - hold->startTime) * framesPerSecond / (f32)hold->blendFrames;
        goto blendOutLoop;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayScriptUbAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame *frame;
    volatile Alllevels_Basefunc_PlayScriptUbAnimation_Frame *vframe;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_PlayScriptUbAnimation_Frame *)pFrame;
    vframe = (volatile Alllevels_Basefunc_PlayScriptUbAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->firstScriptAnim = 0;
        pScriptVariables->firstScriptAnimEnded = 0;
        pScriptVariables->secondScriptAnimEnded = 1;
        pScriptVariables->firstScriptAnim = ScriptImports.Zhm3Actor__Playscriptubanim(pSS->m_rThis, vframe->clip, *(volatile u8 *)&frame->frameFlags & 1);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayScriptUbAnimationLooped(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *frame;
    volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *vframe;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame;
    vframe = (volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->firstScriptAnim = 0;
        pScriptVariables->firstScriptAnimEnded = 0;
        pScriptVariables->secondScriptAnimEnded = 1;
        pScriptVariables->firstScriptAnim = ScriptImports.Zhm3Actor__Playscriptubanimloop(pSS->m_rThis, vframe->clip, *(volatile u8 *)&frame->frameFlags & 1);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_PlayScriptUbAnimationAndWait(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *frame;
    volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *vframe;
    LocalVarEntry *child;
    s32 playbackId;
    u16 flags;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame;
    vframe = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = 3;
    case 1:
        pScriptVariables->secondScriptAnim = 0;
        pScriptVariables->secondScriptAnimEnded = 0;
        pScriptVariables->firstScriptAnimEnded = 1;
        playbackId = ScriptImports.Zhm3Actor__Playscriptubanim(pSS->m_rThis, vframe->clip, vframe->animationFlags & 1);
        pScriptVariables->secondScriptAnim = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->status & BASEFUNC_STATUS_SECOND_SCRIPT_ANIM_ENDED)) {
                flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    }
                }
            }
        }
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        if (pScriptVariables->secondScriptAnim != 0) {
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
            return SC_CONTINUE;
        }
        break;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_state11;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 Alllevels_Basefunc_ResetScriptUbAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Resetscriptubanim(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_ELEVATOR_MOVE_IN_MODULE_SUPPORT
f32 Alllevels_Basefunc_RunToOffsetFromObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        v3 offset;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 arrivals;
        f32 arrivalDistance;
        f32 offsetLength;
        v3 nextDestination;
        s32 failureResult;
        REF savedTarget;
        v3 destination;
        v3 targetPosition;
        v3 savedOffset;
    } RelativeMoveFrame;
    typedef struct {
        LocalVarEntry header;
        u8 arrived : 1;
        u8 : 7;
        v3 destination;
    } MoveArguments;
    typedef char check_relative_move_frame[(sizeof(void *) != 4 || sizeof(RelativeMoveFrame) == 0x70) ? 1 : -1];
    enum { MoveToPositionSlot = 28,
        PathInactive = 0,
        PathFailed = 1,
        FirstMoveArrived = 1,
        LastMoveArrived = 2 };
    u16 frameSize = 0;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    RelativeMoveFrame *frame = (RelativeMoveFrame *)pFrame;
    volatile RelativeMoveFrame *state = frame;
    const Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;
    v3 *destination;
    v3 *targetPosition;
    v3 *currentDestination;
    v3 *newDestination;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot)->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        if (state->followUp != NULL) {
            requiredSize = state->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        if (frameSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(frameSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        destination = &frame->destination;
        targetPosition = &frame->targetPosition;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        state->savedOffset.x = state->offset.x;
        state->savedOffset.y = state->offset.y;
        state->savedOffset.z = state->offset.z;
        state->offsetLength = ScriptImports.Math__Vlen(&frame->savedOffset);
        state->savedTarget = state->target;
        ScriptImports.Zgeom__Getobjectrelpos(destination, state->savedTarget, state->offset.x, state->offset.y, state->offset.z);
        ScriptImports.Zgeom__Getposition(targetPosition, state->savedTarget);
        if (ScriptImports.Pathfinder__Iswallbetweenpoints(targetPosition, destination) || ScriptImports.Zhm3Actor__Ispointinsideelevatorarea(pSS->m_rThis, destination) || !ScriptImports.Pathfinder__Isvectinside(destination)) {
            state->arrivalDistance = state->offsetLength;
            ScriptImports.Zgeom__Getposition(destination, state->savedTarget);
        } else {
            state->arrivalDistance = 15.0f;
        }
        ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = state->destination;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot));
        return SC_CONTINUE;
    case 2:
        state->arrivals = (frame->arrivals & ~FirstMoveArrived) | ((const volatile MoveArguments *)pFrame->m_pNextVariables)->arrived;
        if (!(state->arrivals & FirstMoveArrived)) {
            goto failed;
        }
    case 3:
    case 4:
    case 8:
check_distance:
        if (!(ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &frame->destination) < state->arrivalDistance)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ScriptImports.Zgeom__Getobjectrelpos(&frame->nextDestination, state->savedTarget, state->offset.x, state->offset.y, state->offset.z);
            ScriptImports.Zgeom__Getposition(&frame->targetPosition, state->savedTarget);
            if (ScriptImports.Pathfinder__Iswallbetweenpoints(&frame->targetPosition, &frame->nextDestination) || ScriptImports.Zhm3Actor__Ispointinsideelevatorarea(pSS->m_rThis, &frame->nextDestination) || !ScriptImports.Pathfinder__Isvectinside(&frame->nextDestination)) {
                state->arrivalDistance = state->offsetLength;
                ScriptImports.Zgeom__Getposition(&frame->nextDestination, state->savedTarget);
            } else {
                state->arrivalDistance = 15.0f;
            }
            currentDestination = &frame->destination;
            newDestination = &frame->nextDestination;
            if (15.0f < ScriptImports.Math__Vdist(currentDestination, newDestination) || variables->pathStatus != PathInactive) {
                ScriptImports.Math__Vcpy(currentDestination, newDestination);
                ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = state->destination;
                __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot));
                return SC_CONTINUE;
            } else {
wait_for_move:
                pFrame->m_lFunctionIndex = 7;
                return 0.3f;
            }
        } else {
        case 9:
            ScriptImports.Zactor__Usereservations(pSS->m_rThis);
            state->result = variables->pathStatus;
            break;
        }
    case 6:
        state->arrivals = (frame->arrivals & ~LastMoveArrived) | (((const volatile MoveArguments *)pFrame->m_pNextVariables)->arrived * LastMoveArrived);
        if (state->arrivals & LastMoveArrived) {
            goto wait_for_move;
        }
failed:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        state->failureResult = PathFailed;
        frame->result = state->failureResult;
        break;
    case 7:
        if (state->followUp != NULL) {
            __ob_rt_call(pSS, pFrame, 8, state->followUp);
            return SC_CONTINUE;
        }
        goto check_distance;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Basefunc_FollowObjectRunning(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 arrivalMargin;
        f32 stopDistance;
        REF target;
        const FUNCTIONCONTROLLER *volatile followUp;
        u8 arrivals;
        f32 absoluteStopDistance;
        f32 targetDistance;
        f32 repathDistance;
        v3 targetPosition;
        s32 failureResult;
        v3 previousPosition;
    } FollowObjectFrame;
    typedef struct {
        LocalVarEntry header;
        u8 arrived : 1;
        u8 : 7;
        v3 destination;
    } MoveArguments;
    typedef char check_follow_object_frame[(sizeof(void *) != 4 || sizeof(FollowObjectFrame) == 0x54) ? 1 : -1];
    enum { MoveToPositionSlot = 28,
        PathInactive = 0,
        PathFailed = 1,
        PathFinished = 2,
        PathStopped = 3,
        FirstMoveArrived = 1,
        LastMoveArrived = 2,
        AlwaysRepathFar = 0x8000 };
    u16 frameSize = sizeof(LocalVarEntry);
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FollowObjectFrame *frame = (FollowObjectFrame *)pFrame;
    volatile FollowObjectFrame *vframe = (volatile FollowObjectFrame *)pFrame;
    const volatile FollowObjectFrame *saved = frame;
    const Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;
    v3 *targetPosition;
    v3 *previousPosition;
    f32 distance;
    s32 pathStatus;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot)->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        if (frame->followUp != NULL) {
            requiredSize = frame->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(&frame->previousPosition, saved->target);
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, saved->stopDistance);
        ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = saved->previousPosition;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot));
        return SC_CONTINUE;
    case 2:
        vframe->arrivals =
            (frame->arrivals & ~FirstMoveArrived) | ((const volatile MoveArguments *)pFrame->m_pNextVariables)->arrived;
        if (saved->stopDistance > 0.0f) {
            distance = saved->stopDistance;
        } else {
            distance = -saved->stopDistance;
        }
        vframe->absoluteStopDistance = distance;
        vframe->targetDistance =
            ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, saved->target);
        vframe->repathDistance = 50.0f;
    case 3:
    case 4:
check_distance:
        if (!(saved->targetDistance <= saved->absoluteStopDistance + saved->arrivalMargin)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            targetPosition = &frame->targetPosition;
            ScriptImports.Scene__Getobjectposition(targetPosition, saved->target);
            if ((variables->flags & AlwaysRepathFar) || saved->targetDistance < 2.0f * saved->absoluteStopDistance) {
                distance = 50.0f;
            } else {
                distance = saved->absoluteStopDistance;
            }
            vframe->repathDistance = distance;
            previousPosition = &frame->previousPosition;
            if (saved->repathDistance < ScriptImports.Math__Vdist(previousPosition, targetPosition) || variables->pathStatus != PathInactive) {
                ScriptImports.Math__Vcpy(previousPosition, targetPosition);
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, saved->stopDistance);
                ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = saved->targetPosition;
                __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot));
                return SC_CONTINUE;
            } else {
                pFrame->m_lFunctionIndex = 7;
                return 0.1f;
            }
        } else {
        case 9:
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StopMovement_fc);
            return SC_CONTINUE;
        }
    case 6:
        vframe->arrivals =
            (frame->arrivals & ~LastMoveArrived) | (((const volatile MoveArguments *)pFrame->m_pNextVariables)->arrived * LastMoveArrived);
        if (saved->arrivals & LastMoveArrived) {
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        }
        vframe->failureResult = PathFailed;
        frame->result = saved->failureResult;
        break;
    case 7:
        if (frame->followUp != NULL) {
            __ob_rt_call(pSS, pFrame, 8, frame->followUp);
            return SC_CONTINUE;
        }
    case 8:
        vframe->targetDistance =
            ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, saved->target);
        pathStatus = variables->pathStatus;
        if (pathStatus == PathStopped) {
            frame->result = pathStatus;
            break;
        }
        if (pathStatus != PathFinished || ScriptImports.Pathfinder__Isvectinside(&frame->targetPosition) != 0) {
            goto check_distance;
        }
    case 10:
        frame->result = variables->pathStatus;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame Alllevels_Basefunc_MoveToPositionWaitingForElevator;
    LocalVarEntry header;
} Alllevels_Basefunc_RunToPosition_Children;

f32 Alllevels_Basefunc_RunToPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_RunToPosition_Frame *frame;
    volatile Alllevels_Basefunc_RunToPosition_Frame *vframe;
    LocalVarEntry *child;
    s32 resume;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_RunToPosition_Frame *)pFrame;
    vframe = (volatile Alllevels_Basefunc_RunToPosition_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_RunToPosition_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_RunToPosition_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->runToPositionActive = 1;
        {
            typedef volatile struct {
                u8 header[sizeof(LocalVarEntry) + 4];
                s32 moveState;
                f32 speed;
                s32 moveSet;
                v3 vector;
            } Arguments;
            ((Arguments *)pFrame->m_pNextVariables)->vector = vframe->destination;
            {
                volatile Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *args = (volatile Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *)pFrame->m_pNextVariables;
                args->speed = pScriptVariables->moveSpeedMultiplier;
                args->moveSet = pScriptVariables->moveSet;
                args->moveState = resume;
            }
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_MoveToPositionWaitingForElevator_fc);
        return SC_CONTINUE;
    case 3:
        frame->moveSucceeded = (frame->moveSucceeded & ~1) | (((volatile Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *)pFrame->m_pNextVariables)->moveSucceeded & 1);
        *(s8 *)&frame->frameFlags = *(volatile u8 *)&frame->moveSucceeded & 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_RunToPositionAndFace(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *volatile followUp;
        v3 facing;
        v3 destination;
        volatile s32 moveResult;
        volatile s32 savedResult;
    } MoveFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *volatile followUp;
        v3 destination;
    } MoveArguments;
    typedef struct {
        u8 beforePathStatus[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, pathStatus)];
        s32 pathStatus;
    } MovementVariables;
    enum { PATH_FINISHED = 2 };
    LocalVarEntry *pFrame;
    MoveFrame *arguments;
    MoveArguments *child;
    const MovementVariables *variables;
    u16 frameSize;
    u16 requiredSize;

    frameSize = sizeof(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame);
    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    arguments = (MoveFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (arguments->followUp != NULL) {
            requiredSize = arguments->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        child = (MoveArguments *)pFrame->m_pNextVariables;
        __builtin_memcpy(&child->destination, &arguments->destination, sizeof(v3));
        child->followUp = arguments->followUp;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        arguments->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
        arguments->savedResult = arguments->moveResult;
        if (variables->pathStatus == PATH_FINISHED) {
            ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &arguments->destination, &arguments->facing);
        }
        arguments->result = arguments->savedResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_RunToPositionWithFollowUp(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *volatile followUp;
        v3 destination;
        volatile u8 outcomes;
        volatile s32 continuationResult;
        volatile s32 failureResult;
    } MoveFrame;
    typedef struct {
        LocalVarEntry header;
        u8 moved;
        v3 destination;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
    } FollowUpArguments;
    enum { MOVED = 1,
        PATH_FAILED = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    MoveFrame *arguments;
    u16 frameSize;
    u16 requiredSize;

    frameSize = sizeof(FollowUpArguments);
    pFrame = __ob_rt_frame(pSS);
    arguments = (MoveFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToPosition)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        if (arguments->followUp != NULL) {
            requiredSize = arguments->followUp->m_lInputSize;
            if (frameSize < requiredSize) {
                frameSize = requiredSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Basefunc_RunToPosition_Frame *)pFrame->m_pNextVariables)->destination =
            ((const volatile MoveFrame *)pFrame)->destination;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToPosition));
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        arguments->outcomes = (arguments->outcomes & ~MOVED) | (((const MoveArguments *)child)->moved & MOVED);
        if (!(arguments->outcomes & MOVED)) {
            arguments->failureResult = PATH_FAILED;
            arguments->result = arguments->failureResult;
            break;
        }
        ((FollowUpArguments *)child)->followUp = arguments->followUp;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 3:
        arguments->continuationResult = ((const FollowUpArguments *)pFrame->m_pNextVariables)->result;
        arguments->result = arguments->continuationResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame Alllevels_Basefunc_MoveToLocationWaitingForElevator;
    LocalVarEntry header;
} Alllevels_Basefunc_RunToLocation_Children;

f32 Alllevels_Basefunc_RunToLocation(ScriptState *pSS) {
    Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_RunToLocation_Frame *frame;
    LocalVarEntry *child;
    s32 resume;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_RunToLocation_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_RunToLocation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_RunToLocation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->runToPositionActive = 1;
        next = (Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next->location = *(volatile s32 *)&frame->target;
        *(volatile f32 *)&next->speed = pScriptVariables->moveSpeedMultiplier;
        *(volatile ScriptArgumentWord *)&next->moveSetID = *(ScriptArgumentWord *)&pScriptVariables->moveSet;
        *(volatile s32 *)&next->moveState = resume;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc);
        return SC_CONTINUE;
    case 3:
        frame->moveSucceeded = (frame->moveSucceeded & ~1) | ((volatile Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *)pFrame->m_pNextVariables)->succeeded;
        *(s8 *)&frame->resultWord = *(volatile u8 *)&frame->moveSucceeded & 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_RunToObjectRelativePosition(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        volatile v3 offset;
        REF relativeTo;
        const FUNCTIONCONTROLLER *volatile followUp;
        volatile s32 moveResult;
        volatile REF referenceObject;
        v3 worldPosition;
    } RelativeMoveFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *volatile followUp;
        v3 destination;
    } MoveArguments;
    LocalVarEntry *pFrame;
    RelativeMoveFrame *arguments;
    MoveArguments *child;
    u16 frameSize;
    u16 requiredSize;

    frameSize = sizeof(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame);
    pFrame = __ob_rt_frame(pSS);
    arguments = (RelativeMoveFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (arguments->followUp != NULL) {
            requiredSize = arguments->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arguments->referenceObject = arguments->relativeTo;
        ScriptImports.Zgeom__Getobjectrelpos(&arguments->worldPosition, arguments->referenceObject,
            arguments->offset.x, arguments->offset.y, arguments->offset.z);
        child = (MoveArguments *)pFrame->m_pNextVariables;
        __builtin_memcpy(&child->destination, &arguments->worldPosition, sizeof(v3));
        ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)child)->followUp = arguments->followUp;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        arguments->moveResult = ((Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        arguments->result = arguments->moveResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
f32 Alllevels_Basefunc_RunToWaypoint(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        REF waypoint;
        const FUNCTIONCONTROLLER *volatile followUp;
        union {
            u8 outcomes;
            struct {
                u8 reachedWaypoint : 1;
                u8 : 7;
            };
        };
        s32 continuationResult;
        s32 failureResult;
        s32 savedResult;
    } WaypointFrame;
    typedef struct {
        LocalVarEntry header;
        u8 reachedWaypoint : 1;
        u8 : 7;
        REF waypoint;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
    } ContinuationArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 turnOptions;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    typedef struct {
        u8 beforePathStatus[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, pathStatus)];
        s32 pathStatus;
    } MovementVariables;
    enum { PATH_FINISHED = 2,
        PATH_FAILED = 1,
        MoveWaypointSlot = 26,
        TurnToWaypointSlot = 50,
        ReachedWaypoint = 1,
        TurnedToWaypoint = 2,
        QuickTurn = 1 };
    u16 frameSize = sizeof(ContinuationArguments);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WaypointFrame *frame = (WaypointFrame *)pFrame;
    const volatile WaypointFrame *saved = frame;
    const MovementVariables *variables = pSS->m_pScriptVariables;
    const FUNCTIONCONTROLLER *const *table;
    const FUNCTIONCONTROLLER *controller;
    LocalVarEntry *child;
    u16 requiredSize;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (frame->followUp != NULL) {
            requiredSize = frame->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        table = (const FUNCTIONCONTROLLER *const *)pSS->m_pFunctionsVirtualTable;
        requiredSize = table[MoveWaypointSlot]->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        requiredSize = table[TurnToWaypointSlot]->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        child = pFrame->m_pNextVariables;
        ((volatile WaypointArguments *)child)->waypoint = frame->waypoint;
        controller = ((const FUNCTIONCONTROLLER *const volatile *)pSS->m_pFunctionsVirtualTable)[MoveWaypointSlot];
        __ob_rt_call(pSS, pFrame, 2, controller);
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        frame->outcomes = (saved->outcomes & ~ReachedWaypoint) | ((const WaypointArguments *)child)->reachedWaypoint;
        if (!saved->reachedWaypoint) {
            frame->failureResult = PATH_FAILED;
            frame->result = saved->failureResult;
            break;
        }
        ((volatile ContinuationArguments *)child)->followUp = frame->followUp;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 3:
        child = pFrame->m_pNextVariables;
        frame->continuationResult = ((const ContinuationArguments *)child)->result;
        frame->savedResult = saved->continuationResult;
        if (variables->pathStatus == PATH_FINISHED && saved->faceWaypoint) {
            {
                volatile TurnArguments *vargs = (volatile TurnArguments *)child;
                vargs->waypoint = saved->waypoint;
                vargs->turnOptions |= QuickTurn;
            }
            {
                volatile TurnArguments *nextTurn = (volatile TurnArguments *)pFrame->m_pNextVariables;
                nextTurn->tolerance = 10.0f;
            }
            controller = ((const FUNCTIONCONTROLLER *const volatile *)pSS->m_pFunctionsVirtualTable)[TurnToWaypointSlot];
            __ob_rt_call(pSS, pFrame, 4, controller);
            return SC_CONTINUE;
        }
        goto return_result;
    case 4:
        frame->outcomes = (saved->outcomes & ~TurnedToWaypoint) |
            (((const TurnArguments *)pFrame->m_pNextVariables)->turned * TurnedToWaypoint);
return_result:
        frame->result = saved->savedResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_StaticImports(ScriptState *pSS) {
}

void Alllevels_Basefunc_Initialize(void) {
    Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed = 0;
    (Alllevels_Basefunc_savedCoverListLookupPending) = 1;
    Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain = 0;
    Alllevels_Basefunc_savedLastNearDeathTime = 0.0f;
    (Alllevels_Basefunc_savedDamageUnarmed) = 2;
    (Alllevels_Basefunc_savedEventCameraType) = 0;
    Alllevels_Basefunc_savedEventCameraPriority = 0;
    (Alllevels_Basefunc_savedDamageStrangulate) = 4;
    Alllevels_Basefunc_savedEventCameraBoneAnimation = 0;
    (Alllevels_Basefunc_savedEventCameraPosition) = 0;
    (Alllevels_Basefunc_savedDamageCutThroat) = 6;
    (Alllevels_Basefunc_savedEventCameraSubject) = 0;
    (Alllevels_Basefunc_savedEventCameraLookAt) = 0;
    (Alllevels_Basefunc_savedDamageExplosive) = 7;
    (Alllevels_Basefunc_savedEventCameraOwner) = 0;
    Alllevels_Basefunc_savedEventCameraDuration = 0.0f;
    (Alllevels_Basefunc_savedDamageCloseCombat) = 8;
    (Alllevels_Basefunc_savedDamageStrangleInElevator) = 0x10;
    (Alllevels_Basefunc_savedDamagePoison) = 0xD;
    (Alllevels_Basefunc_savedDamageAnesthetic) = 0xE;
    (Alllevels_Basefunc_savedDamageAphrodisiac) = 0x11;
}

f32 Alllevels_Basefunc_SendDelayedMessageInFork(ScriptState *pSS) {
    ScriptDelayedCommandFrame *frame;
    Alllevels_Basefunc_Variables *settings;

    frame = (ScriptDelayedCommandFrame *)__ob_rt_frame(pSS);
    settings = pSS->m_pScriptVariables;
    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        settings->target2 = frame->arguments.target;
        settings->event = frame->arguments.event;
        settings->delay = frame->arguments.delay;
    case 2:
        SF.SetForkStateController(&Alllevels_Basefunc_DelayedCommandState);
        frame->header.m_lFunctionIndex = 3;
        return SC_FORK;
    case 3:
        if (SF.GetForkThread() == NULL) {
            frame->header.m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        frame->thread = SF.GetForkThread();
        frame->result = frame->thread;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_DelayedCommandState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *settings;
    Alllevels_Basefunc_DelayedCommandState_Variables *command;

    pFrame = __ob_rt_frame(pSS);
    settings = pSS->m_pScriptVariables;
    command = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SetPriority(pSS, 0);
        command->target = settings->target2;
        command->event = settings->event;
        command->delay = settings->delay;
        ++settings->commandCount;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_DelayedCommandState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->commandCount--;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_DelayedCommandState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_DelayedCommandState_on_killthread(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_killthread_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->thread == pSS) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &TerminateState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_DelayedCommandState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_killthread:
        Alllevels_Basefunc_DelayedCommandState_on_killthread(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_DelayedCommandState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_DelayedCommandState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 delay2;
    Alllevels_Basefunc_DelayedCommandState_Variables *command;

    pFrame = __ob_rt_frame(pSS);
    command = pSS->m_pStateVariables;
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
        delay2 = command->delay;
        pFrame->m_lFunctionIndex = 2;
        return delay2;
    case 2:
        SF.SendCommand(command->target, command->event.zmsg, command->event.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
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

#ifndef ALLLEVELS_SET_SCRIPT_UB_ANIM_IN_MISSION
f32 Alllevels_Basefunc_SetScriptUbAnimationAndLock(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_SetScriptUbAnimationAndLock_Frame *frame;
    const volatile Alllevels_Basefunc_SetScriptUbAnimationAndLock_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_SetScriptUbAnimationAndLock_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_SetScriptUbAnimationAndLock_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        if (ScriptImports.Zhm3Actor__Setscriptubanim(pSS->m_rThis, (s16)vframe->ubAnimvhIndex) != 0) {
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            frame->animationLocked = 1;
            break;
        }
        frame->animationLocked = 0;
    }
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Basefunc_FetchLevelCoverList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 coverlist;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        coverlist = ScriptImports.Silevelcontrol__Getcoverlist();
        Alllevels_Basefunc_savedCoverList = coverlist;
        pScriptVariables->indx = -1;
        if (coverlist == 0 && (Alllevels_Basefunc_savedCoverListLookupPending & 0xFF)) {
            Alllevels_Basefunc_savedCoverListLookupPending = 0;
        }
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_EventCameraState_on_canceleventcamera(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    Alllevels_Basefunc_EventCameraState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Silevelcontrol__Endeventcamera(pStateVariables->cameraId);
    (Alllevels_Basefunc_savedEventCameraType) = 0;
    ((ScriptStateChangeArguments *)stateFrame)->target = &TerminateState;
    Alllevels_Basefunc_savedEventCameraPriority = 0;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_EventCameraState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_EventCameraState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_canceleventcamera:
        Alllevels_Basefunc_EventCameraState_on_canceleventcamera(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_EventCameraState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_EventCameraState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Basefunc_EventCameraState_Variables *state = pSS->m_pStateVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        Alllevels_Basefunc_savedEventCameraOwner = pSS->m_rThis;
        if (Alllevels_Basefunc_savedEventCameraType == eEventCameraType_AttachToGeomLookAtGeom) {
            state->cameraId = ScriptImports.Silevelcontrol__Starteventcameralookatgeom(Alllevels_Basefunc_savedEventCameraSubject,
                Alllevels_Basefunc_savedEventCameraLookAt,
                Alllevels_Basefunc_savedEventCameraPosition);
        } else if (Alllevels_Basefunc_savedEventCameraType == eEventCameraType_CamBoneAnim) {
            state->cameraId = ScriptImports.Silevelcontrol__Starteventcamerawithcameraboneanim(Alllevels_Basefunc_savedEventCameraSubject,
                Alllevels_Basefunc_savedEventCameraBoneAnimation,
                Alllevels_Basefunc_savedEventCameraPosition);
        } else {
            state->cameraId = ScriptImports.Silevelcontrol__Starteventcamera(Alllevels_Basefunc_savedEventCameraSubject, Alllevels_Basefunc_savedEventCameraType,
                Alllevels_Basefunc_savedEventCameraLookAt,
                Alllevels_Basefunc_savedEventCameraPosition);
        }
        if (state->cameraId != 0) {
            pFrame->m_lFunctionIndex = 2;
            return Alllevels_Basefunc_savedEventCameraDuration;
        }
        goto finish_camera;
    case 2:
        ScriptImports.Silevelcontrol__Endeventcamera(state->cameraId);
finish_camera:
        Alllevels_Basefunc_savedEventCameraType = eEventCameraType_None;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
        Alllevels_Basefunc_savedEventCameraPriority = 0;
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
f32 Alllevels_Basefunc_state11_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_state11_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 100.0f;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Basefunc_StartEventCamera(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_StartEventCamera_Frame *request;

    pFrame = __ob_rt_frame(pSS);
    request = (const volatile Alllevels_Basefunc_StartEventCamera_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (Alllevels_Basefunc_savedEventCameraType != eEventCameraType_None &&
            Alllevels_Basefunc_savedEventCameraPriority < request->priority) {
            SF.SendCommand(Alllevels_Basefunc_savedEventCameraOwner, MSG_canceleventcamera, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        if (Alllevels_Basefunc_savedEventCameraType != eEventCameraType_None) {
            break;
        }
        if (request->type != eEventCameraType_CamBoneAnim) {
            (void)request->type;
        }
        Alllevels_Basefunc_savedEventCameraPosition = eEventCameraPosition_DefaultPosition;
        Alllevels_Basefunc_savedEventCameraSubject = request->subject;
        Alllevels_Basefunc_savedEventCameraLookAt = request->lookAt;
        Alllevels_Basefunc_savedEventCameraType = request->type;
        Alllevels_Basefunc_savedEventCameraPriority = request->priority;
        Alllevels_Basefunc_savedEventCameraDuration = request->duration;
        Alllevels_Basefunc_savedEventCameraBoneAnimation = 0;
    case 3:
        SF.SetForkStateController(&Alllevels_Basefunc_EventCameraState);
        pFrame->m_lFunctionIndex = 4;
        return SC_FORK;
    case 4:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 3;
            return SC_YIELD;
        }
    }
    return __ob_rt_return(pSS);
}
f32 Alllevels_Basefunc_StartEventCameraWithPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((*(s32 *)&Alllevels_Basefunc_savedEventCameraType) != 0 && Alllevels_Basefunc_savedEventCameraPriority < frame->priority) {
            SF.SendCommand(Alllevels_Basefunc_savedEventCameraOwner, MSG_canceleventcamera, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        if ((*(s32 *)&Alllevels_Basefunc_savedEventCameraType) == 0) {
            {
                typedef struct {
                    LocalVarEntry header;
                    volatile s32 priority;
                    volatile f32 duration;
                    REF lookAt, subject;
                    volatile eEventCameraPosition position;
                } CameraArguments;
                const CameraArguments *request = (const CameraArguments *)pFrame;
                REF subject = request->subject;
                REF lookAt;
                s32 priority;
                f32 duration;
                eEventCameraPosition position;
                (*(volatile eEventCameraType *)&Alllevels_Basefunc_savedEventCameraType) = eEventCameraType_AttachToGeomLookAtGeom;
                lookAt = request->lookAt;
                (*(volatile REF *)&Alllevels_Basefunc_savedEventCameraSubject) = subject;
                priority = request->priority;
                duration = request->duration;
                Alllevels_Basefunc_savedEventCameraLookAt = lookAt;
                Alllevels_Basefunc_savedEventCameraPriority = priority;
                position = request->position;
                Alllevels_Basefunc_savedEventCameraDuration = duration;
                Alllevels_Basefunc_savedEventCameraPosition = position;
                Alllevels_Basefunc_savedEventCameraBoneAnimation = 0;
            }
        case 3:
            SF.SetForkStateController(&Alllevels_Basefunc_EventCameraState);
            pFrame->m_lFunctionIndex = 4;
            return SC_FORK;
        }
        break;
    case 4:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 3;
            return SC_YIELD;
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_StartInfectionCountdown(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 secondsUntilDizzy;
    } InfectionForkFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    InfectionForkFrame *frame = (InfectionForkFrame *)pFrame;
    Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->infectionThread != NULL) {
            break;
        }
        variables->secondsUntilDizzy = frame->secondsUntilDizzy;
    case 2:
        SF.SetForkStateController(&Alllevels_Basefunc_WaitUntilDizzyState);
        pFrame->m_lFunctionIndex = 3;
        return SC_FORK;
    case 3:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        variables->infectionThread = SF.GetForkThread();
    }
    return __ob_rt_return(pSS);
}
f32 Alllevels_Basefunc_ResetPathStatus(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pathStatus = 0;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_StopMovement(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->runToPositionActive = 0;
        ScriptImports.Zactor__Stoppath(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_StopScriptUbAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Stopscriptubanimplay(pSS->m_rThis);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_BeingStrangledState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_unwind(pSS);
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_BeingStrangledState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_BeingStrangledState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_BeingStrangledState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        Alllevels_Basefunc_BeingStrangledState_on_actordamage(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_BeingStrangledState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_BeingStrangledState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return SC_SUSPEND;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 Alllevels_Basefunc_ApplyDamage(ScriptState *pSS) {
    enum { HitReactionSlot = 59,
        NearDeathSlot = 60,
        VirtualReactionSlot = 62,
        DeathStateSlot = 3 };
    enum { PlayOnce = 1,
        SilentReaction = 2,
        ScriptedDamage = 1000 };
    enum { SuppressScriptMessages = 0x100 };
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *variables;
    volatile Alllevels_Basefunc_ApplyDamage_Frame *state;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u16 required;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = (volatile Alllevels_Basefunc_ApplyDamage_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        required = SC_VIRTUAL_FUNCTION(pSS, HitReactionSlot)->m_lInputSize;
        if (frameSize < required) {
            frameSize = required;
        }
        required = SC_VIRTUAL_FUNCTION(pSS, NearDeathSlot)->m_lInputSize;
        if (frameSize < required) {
            frameSize = required;
        }
        required = SC_VIRTUAL_FUNCTION(pSS, VirtualReactionSlot)->m_lInputSize;
        if (frameSize < required) {
            frameSize = required;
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
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (state->damage != 0) {
            SF.SetPriority(pSS, 0);
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, HitReactionSlot));
            return SC_CONTINUE;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    case 2:
        state->health = ScriptImports.Zhm3Actor__Takedamage(pSS->m_rThis, state->damage);
        if (state->health <= 0.0f) {
            variables->killer = state->attacker;
            pSS->m_Flags |= SuppressScriptMessages;
            ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
            if (state->damageType == Alllevels_Basefunc_savedDamageStrangleInElevator) {
                variables->strangledInElevator = 1;
                ScriptImports.Silevelcontrol__Incclosecombatkill();
            } else if (state->damageType == Alllevels_Basefunc_savedDamagePoison) {
                ScriptImports.Zhm3Actor__Setleavebloodtrail(pSS->m_rThis, 0);
                if (variables->characterType == eCharacterType_Enemy || variables->characterType == eCharacterType_Policeman) {
                    ScriptImports.Silevelcontrol__Inctargetspoisoned();
                }
            } else if (state->damageType == Alllevels_Basefunc_savedDamageCloseCombat || state->damageType == Alllevels_Basefunc_savedDamageCutThroat || state->damageType == Alllevels_Basefunc_savedDamageStrangulate || state->damageType == Alllevels_Basefunc_savedDamageStrangleInElevator || state->damageType == Alllevels_Basefunc_savedDamageUnarmed) {
                ScriptImports.Silevelcontrol__Incclosecombatkill();
            } else if (state->damage != ScriptedDamage) {
                ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_DIE, eAudioEvent_DIE);
            }
            if (variables->characterType == eCharacterType_Target && ScriptImports.Hm3Weapon__Issniper(state->weapon)) {
                ScriptImports.Silevelcontrol__Inctargetssniped();
            }
            ScriptImports.Silevelcontrol__Weaponused(state->weapon, pSS->m_rThis);
            {
                volatile Alllevels_Perceptionconverter_StorePerception_Frame *args = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
                args->type = ePerceptionType_CorpseVisible;
                args->level = eInterestlevel_Strange;
                args->target = pSS->m_rThis;
                args->info = ePerceptionInfo_NONE;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_StorePerception_fc);
            return SC_CONTINUE;
        }
        state->painTime = ScriptImports.Engine__Gettime();
        if (variables->lastPainTime + 1.0f < state->painTime) {
            variables->lastPainTime = state->painTime;
            {
                volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain;
                args->playbackMode = PlayOnce;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 8:
    case 11:
pain:
        if (state->reaction != SilentReaction) {
            ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAINSEVERE, eAudioEvent_PAIN);
        }
        ScriptImports.Silevelcontrol__Characterharmed(pSS->m_rThis);
        state->hitTime = ScriptImports.Engine__Gettime();
        if (state->health < 8.0f && 1.0f < ScriptImports.Engine__Random() + (state->hitTime - Alllevels_Basefunc_savedLastNearDeathTime) * SC_FOLDED((f32)0.1, 0.099999994f) && state->reaction == SilentReaction && !ScriptImports.Zhm3Actor__Isenteringorleavingelevator(pSS->m_rThis)) {
            ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAINSEVERE, eAudioEvent_PAIN);
            __ob_rt_unwind(pSS);
            __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, NearDeathSlot));
            return SC_CONTINUE;
        }
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAIN, eAudioEvent_PAIN);
    case 4:
    case 12:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    case 3:
        __ob_rt_unwind(pSS);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target =
            SC_VIRTUAL_STATE(pSS, DeathStateSlot);
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        if (state->attacker == Alllevels_Perceptionconverter_savedHitman) {
            if (ScriptImports.Zhm3Actor__Triggerweaponpush(pSS->m_rThis, state->weapon)) {
                goto pain;
            }
            {
                volatile Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
                args->clip = state->hitClip;
                args->playbackMode = state->playbackMode;
            }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
        {
            volatile Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = state->hitClip;
            args->playbackMode = state->playbackMode;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 6: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        state->reactionPlayed = ((Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *)child)->played;
        if (state->reactionPlayed == 0) {
            ((Alllevels_Basefunc_F62_Frame *)child)->attacker = state->attacker;
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VirtualReactionSlot));
            return SC_CONTINUE;
        }
    }
    case 7: {
        Alllevels_Basefunc_F61_Frame *args = (Alllevels_Basefunc_F61_Frame *)pFrame->m_pNextVariables;
        args->animation = variables->idleAnimation;
        args->attacker = state->attacker;
    }
        __ob_rt_call_any(pSS, pFrame, 8, &Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc);
        return SC_CONTINUE;
    case 9: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        state->clipPlayed = ((Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame *)child)->played;
        if (state->clipPlayed == 0) {
            ((Alllevels_Basefunc_F62_Frame *)child)->attacker = state->attacker;
            __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, VirtualReactionSlot));
            return SC_CONTINUE;
        }
    }
    case 10: {
        Alllevels_Basefunc_F61_Frame *args = (Alllevels_Basefunc_F61_Frame *)pFrame->m_pNextVariables;
        args->animation = variables->idleAnimation;
        args->attacker = state->attacker;
    }
        __ob_rt_call_any(pSS, pFrame, 11, &Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc);
        return SC_CONTINUE;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_SetAlertTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_SetAlertTarget_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Basefunc_SetAlertTarget_Frame *)pFrame;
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
        pScriptVariables->alertTarget = vframe->actor;
        if (vframe->actor != 0) {
            pScriptVariables->disguise = 0;
            if (vframe->actor == Alllevels_Perceptionconverter_savedHitman) {
                pScriptVariables->disguise = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            }
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_UnconsciousState);
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_CopyActorToReference(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_CopyActorToReference_Frame *frame;
    const volatile Alllevels_Basefunc_CopyActorToReference_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Copytoref(pSS->m_rThis, vframe->target);
        *(s8 *)&frame->frameFlags = 0;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Basefunc_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Basefunc_UnconsciousState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;
    Alllevels_Basefunc_UnconsciousState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        pStateVariables->isRevived = 0;
        __ob_rt_unwind(pSS);
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setunconscious(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_UnconsciousState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Basefunc_UnconsciousState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->idamagetype != Alllevels_Basefunc_savedDamageAnesthetic) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_UnconsciousState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_UnconsciousState_on_cam_entercamera(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_UnconsciousState_on_cam_leavecamera(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_UnconsciousState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Basefunc_UnconsciousState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_UnconsciousState_on_ragdollinwater(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Basefunc_UnconsciousState_on_revive(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_revive_Payload *payload = pData;
    Alllevels_Basefunc_UnconsciousState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->isRevived = 1;
    pStateVariables->revivingActor = payload->revivingActor;
}

void Alllevels_Basefunc_UnconsciousState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_UnconsciousState_on_updatescriptpriority(ScriptState *pSS, ZMSG msg, void *pData) {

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

void Alllevels_Basefunc_UnconsciousState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Basefunc_UnconsciousState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_scriptlnkubanimend:
        Alllevels_Basefunc_UnconsciousState_on_scriptlnkubanimend(pSS, msg, pData);
        return;
    case MSG_cam_entercamera:
        Alllevels_Basefunc_UnconsciousState_on_cam_entercamera(pSS, msg, pData);
        return;
    case MSG_cam_leavecamera:
        Alllevels_Basefunc_UnconsciousState_on_cam_leavecamera(pSS, msg, pData);
        return;
    case MSG_actordamage:
        Alllevels_Basefunc_UnconsciousState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_revive:
        Alllevels_Basefunc_UnconsciousState_on_revive(pSS, msg, pData);
        return;
    case MSG_actordead:
        Alllevels_Basefunc_UnconsciousState_on_actordead(pSS, msg, pData);
        return;
    case MSG_ragdollinwater:
        Alllevels_Basefunc_UnconsciousState_on_ragdollinwater(pSS, msg, pData);
        return;
    case MSG_updatescriptpriority:
        Alllevels_Basefunc_UnconsciousState_on_updatescriptpriority(pSS, msg, pData);
        return;
    }
    Alllevels_Basefunc_UnconsciousState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Basefunc_UnconsciousState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 moanDelay;
        u8 beforeGuard[4];
        volatile REF guard;
    } StunnedFrame;
    typedef struct {
        LocalVarEntry header;
        REF disguise;
        REF target;
    } TargetArguments;
    enum { ReadyToWake = 1 };
    enum { ClearActor = 3,
        RecoverFromStun = 64,
        EnterStun = 65 };
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_Variables *variables;
    Alllevels_Basefunc_UnconsciousState_Variables *state;
    StunnedFrame *stunned;
    const FUNCTIONCONTROLLER *const *controllers;
    const FUNCTIONCONTROLLER *continuation;
    TargetArguments *target;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u16 size;
    f32 random;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    stunned = (StunnedFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        controllers = pSS->m_pFunctionsVirtualTable;
        size = controllers[ClearActor]->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        size = controllers[RecoverFromStun]->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        size = controllers[EnterStun]->m_lInputSize;
        if (frameSize < size) {
            frameSize = size;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        continuation = SC_VIRTUAL_FUNCTION(pSS, EnterStun);
        __ob_rt_call(pSS, pFrame, 2, continuation);
        return SC_CONTINUE;
    case 2:
        stunned->moanDelay = 0.0f;
    case 3:
    case 4:
    case 7:
checkWakeup:
        if (!(state->flags & ReadyToWake)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.5f;
        } else {
        case 8:
            if (variables->alertTarget != 0) {
                stunned->guard = SF.FindScriptStateByRef(state->revivingActor, "alllevels.guard");
                if (stunned->guard != 0) {
                    target = (TargetArguments *)pFrame->m_pNextVariables;
                    target->target = variables->alertTarget;
                    target->disguise = variables->disguise;
                    return __ob_rt_alien_call(pSS, stunned->guard, pFrame, 9, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                }
            }
        case 10:
            variables->isRagdollWaiting = 0;
            ScriptImports.Zactor__Setawake(pSS->m_rThis);
            ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
            __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, RecoverFromStun));
            return SC_CONTINUE;
        }
    case 6:
        random = ScriptImports.Engine__Random();
        stunned->moanDelay += random;
        if (20.0f < stunned->moanDelay) {
            stunned->moanDelay = 0.0f;
            ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_MOANING, eAudioEvent_MOANING);
        }
        if (ScriptImports.Silevelcontrol__Isactorinwaterbox(pSS->m_rThis)) {
            const STATECONTROLLER *const *states = pSS->m_pCreator->m_pStatesVirtualTable;
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = states[VState_DeadState];
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto checkWakeup;
    case 9:
        target = (TargetArguments *)pFrame->m_pNextVariables;
        target->target = variables->alertTarget;
        target->disguise = variables->disguise;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Perceptionconverter_SetFightTarget_fc);
        return SC_CONTINUE;
    case 11:
        __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, ClearActor));
        return SC_CONTINUE;
    case 12:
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

f32 Alllevels_Basefunc_UseWaypointObject(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *alienFunction;
    const FUNCTIONCONTROLLER *alienFunction2;
    Alllevels_Useable_Useable_Object_TryReserveUsePoint_Frame *next;
    Alllevels_Useable_Useable_Object_UseObject_Frame *next2;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_UseWaypointObject_Frame *frame;
    const volatile Alllevels_Basefunc_UseWaypointObject_Frame *vframe;
    u16 inputSize;
    u16 inputSize2;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_UseWaypointObject_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_UseWaypointObject_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lNextVariablesSize = 0;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Scene__Objecthascontroller(vframe->waypoint, "ScriptC") == 0) {
            break;
        }
        frame->alienScript = SF.FindScriptStateByRef(vframe->waypoint, "alllevels.useable.useable_object");
        if (vframe->alienScript == 0) {
            break;
        }
        alienFunction = SF.GetAlienVirtualTableEntry(vframe->alienScript, AlienUseableTryReserveOffset);
        if (vframe->alienScript != 0) {
            inputSize = alienFunction->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
            }
        }
        next = (Alllevels_Useable_Useable_Object_TryReserveUsePoint_Frame *)pFrame->m_pNextVariables;
        next->speaker = SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
        return __ob_rt_alien_call(pSS, vframe->alienScript, pFrame, 2, alienFunction);
    case 2:
        frame->callResult = (frame->callResult & ~1) | (((volatile Alllevels_Useable_Useable_Object_TryReserveUsePoint_Frame *)pFrame->m_pNextVariables)->result & 1);
        if (!(vframe->callResult & 1)) {
            break;
        }
        alienFunction2 = SF.GetAlienVirtualTableEntry(vframe->alienScript, AlienUseableUseObjectOffset);
        if (vframe->alienScript != 0) {
            inputSize2 = alienFunction2->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < inputSize2) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize2);
            }
        }
        next2 = (Alllevels_Useable_Useable_Object_UseObject_Frame *)pFrame->m_pNextVariables;
        next2->actor = SF.GetRootScriptStateRef();
        return __ob_rt_alien_call(pSS, vframe->alienScript, pFrame, 3, alienFunction2);
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WaitForAnimationToEnd(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_WaitForAnimationToEnd_Frame *vframe;
    LocalVarEntry *child;
    u16 inputSize;
    Alllevels_Basefunc_Variables *pScriptVariables;

    inputSize = 0;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Basefunc_WaitForAnimationToEnd_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (vframe->followUp != NULL) {
            inputSize = vframe->followUp->m_lInputSize;
        }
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
        if (vframe->followUp == NULL) {
        case 2:
            if (ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, pScriptVariables->playback) != 0 && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
            break;
        } else {
            for (;;) {
            case 3:
            case 4:
            case 6:
                if (ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, pScriptVariables->playback)) {
                    if (__ob_rt_check_timeout(pSS, 5)) {
                        return 0.0f;
                    }
                case 5:
                    if (vframe->followUp == NULL) {
                        continue;
                    }
                    __ob_rt_call(pSS, pFrame, 6, vframe->followUp);
                    return SC_CONTINUE;
                } else {
                    goto finish_waiting_for_animation;
                }
            }
        }
    case 7:
        break;
    }
finish_waiting_for_animation:
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_SendDamagePerceptionAfterAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(SendDamagePerception_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SendDamagePerception_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5: {
        typedef struct {
            LocalVarEntry header;
            REF source;
        } CompletionArguments;
        if (ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, vframe->animation)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.01f;
        } else {
        case 6:
            ((CompletionArguments *)pFrame->m_pNextVariables)->source = vframe->attacker;
            __ob_rt_call(pSS, pFrame, 7, &SendDamagePerception_fc);
            return SC_CONTINUE;
        }
    }
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WalkOrRunToPositionByDistance(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        f32 nearDistance;
        v3 destination;
        volatile u8 outcomes;
    } MoveFrame;
    typedef struct {
        LocalVarEntry header;
        u8 moved;
        v3 destination;
    } MoveArguments;
    enum { NEAR_RESULT = 1,
        FAR_RESULT = 2 };
    v3 position;
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame *vframe;
    LocalVarEntry *child;
    MoveFrame *arguments;
    const FUNCTIONCONTROLLER *const *controllers;
    u16 frameSize;
    u16 nearSize;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame *)pFrame;
    arguments = (MoveFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        controllers = pSS->m_pFunctionsVirtualTable;
        frameSize = controllers[VSlot_RunToPosition]->m_lInputSize;
        nearSize = controllers[VSlot_WalkToPosition]->m_lInputSize;
        if (frameSize < nearSize) {
            frameSize = nearSize;
        }
        if (frameSize != 0) {
            child = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(&position, pSS->m_rThis);
        if (ScriptImports.Math__Vdist(&arguments->destination, &position) < arguments->nearDistance) {
            ((Alllevels_Basefunc_WalkToPosition_Frame *)pFrame->m_pNextVariables)->destination = vframe->destination;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
            return SC_CONTINUE;
        }
        ((Alllevels_Basefunc_RunToPosition_Frame *)pFrame->m_pNextVariables)->destination = vframe->destination;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_RunToPosition));
        return SC_CONTINUE;
    case 2:
        arguments->outcomes = (arguments->outcomes & ~NEAR_RESULT) |
            (((const MoveArguments *)pFrame->m_pNextVariables)->moved & NEAR_RESULT);
        arguments->result = arguments->outcomes & NEAR_RESULT;
        break;
    case 3:
        arguments->outcomes = (arguments->outcomes & ~FAR_RESULT) |
            ((((const MoveArguments *)pFrame->m_pNextVariables)->moved & NEAR_RESULT) << 1);
        arguments->result = (arguments->outcomes >> 1) & NEAR_RESULT;
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
} Alllevels_Basefunc_WalkIfNearElseRunToPosition_Children;

f32 Alllevels_Basefunc_WalkIfNearElseRunToPosition(ScriptState *pSS) {
    v3 vectorResult;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_WalkIfNearElseRunToPosition_Frame *frame;
    volatile Alllevels_Basefunc_WalkIfNearElseRunToPosition_Frame *vframe;
    LocalVarEntry *child;
    f32 result;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_WalkIfNearElseRunToPosition_Frame *)pFrame;
    vframe = (volatile Alllevels_Basefunc_WalkIfNearElseRunToPosition_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkIfNearElseRunToPosition_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkIfNearElseRunToPosition_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(&vectorResult, pSS->m_rThis);
        if (ScriptImports.Math__Vdist(&frame->targetPos, &vectorResult) < vframe->walkThreshold) {
            *(volatile s32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.x = *(volatile s32 *)&frame->targetPos.x;
            *(volatile s32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.y = *(volatile s32 *)&frame->targetPos.y;
            *(volatile s32 *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination.z = *(volatile s32 *)&frame->targetPos.z;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
        *(volatile s32 *)&((Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->targetPos.x = *(volatile s32 *)&frame->targetPos.x;
        *(volatile s32 *)&((Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->targetPos.y = *(volatile s32 *)&frame->targetPos.y;
        *(volatile s32 *)&((Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->targetPos.z = *(volatile s32 *)&frame->targetPos.z;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        frame->result2 = ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        frame->result = vframe->result2;
        break;
    case 3:
        frame->result3 = ((volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        frame->result = vframe->result3;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    result = __ob_rt_return(pSS);
    return result;
}

f32 Alllevels_Basefunc_WalkToOffsetFromObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        v3 offset;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 arrivals;
        f32 arrivalDistance;
        f32 offsetLength;
        v3 nextDestination;
        s32 outcome;
        REF savedTarget;
        v3 destination;
        v3 targetPosition;
        v3 savedOffset;
    } ApproachFrame;
    typedef struct {
        LocalVarEntry header;
        u8 arrived : 1;
        u8 : 7;
        v3 destination;
    } MoveArguments;
    typedef char check_approach_frame[(sizeof(void *) != 4 || sizeof(ApproachFrame) == 0x70) ? 1 : -1];
    enum { MoveToPositionSlot = 23,
        PathFailed = 1,
        PathArrived = 2,
        FirstMoveArrived = 1,
        LastMoveArrived = 2 };
    const f32 arrivalMargin = 20.0f;
    const f32 pointDistance = 15.0f;
    u16 frameSize = 0;
    u16 requiredSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ApproachFrame *frame = (ApproachFrame *)pFrame;
    volatile ApproachFrame *state = frame;
    const Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;
    v3 *destination;
    v3 *targetPosition;
    v3 *currentDestination;
    v3 *newDestination;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot)->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        if (state->followUp != NULL) {
            requiredSize = state->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        if (frameSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(frameSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        destination = &frame->destination;
        targetPosition = &frame->targetPosition;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        state->savedOffset.x = state->offset.x;
        state->savedOffset.y = state->offset.y;
        state->savedOffset.z = state->offset.z;
        state->offsetLength = ScriptImports.Math__Vlen(&frame->savedOffset);
        state->savedTarget = state->target;
        ScriptImports.Zgeom__Getobjectrelpos(destination, state->savedTarget, state->offset.x, state->offset.y, state->offset.z);
        ScriptImports.Zgeom__Getposition(targetPosition, state->savedTarget);
        if (ScriptImports.Pathfinder__Iswallbetweenpoints(targetPosition, destination) || ScriptImports.Zhm3Actor__Ispointinsideelevatorarea(pSS->m_rThis, destination) || !ScriptImports.Pathfinder__Isvectinside(destination)) {
            state->arrivalDistance = state->offsetLength + arrivalMargin;
            ScriptImports.Zgeom__Getposition(destination, state->savedTarget);
            if (ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, destination) < state->arrivalDistance) {
                ScriptImports.Zactor__Usereservations(pSS->m_rThis);
                state->outcome = PathArrived;
                frame->result = state->outcome;
                break;
            }
        } else {
            state->arrivalDistance = pointDistance;
        }
        ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = state->destination;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot));
        return SC_CONTINUE;
    case 2:
        state->arrivals = (frame->arrivals & ~FirstMoveArrived) | ((const volatile MoveArguments *)pFrame->m_pNextVariables)->arrived;
        if (!(state->arrivals & FirstMoveArrived)) {
            goto failed;
        }
    case 3:
    case 4:
    case 8:
check_distance:
        if (!(ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &frame->destination) < state->arrivalDistance)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ScriptImports.Zgeom__Getobjectrelpos(&frame->nextDestination, state->savedTarget, state->offset.x, state->offset.y, state->offset.z);
            ScriptImports.Zgeom__Getposition(&frame->targetPosition, state->savedTarget);
            if (ScriptImports.Pathfinder__Iswallbetweenpoints(&frame->targetPosition, &frame->nextDestination) || ScriptImports.Zhm3Actor__Ispointinsideelevatorarea(pSS->m_rThis, &frame->nextDestination) || !ScriptImports.Pathfinder__Isvectinside(&frame->nextDestination)) {
                state->arrivalDistance = state->offsetLength + arrivalMargin;
                ScriptImports.Zgeom__Getposition(&frame->nextDestination, state->savedTarget);
                if (ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &frame->nextDestination) < state->arrivalDistance) {
                    ScriptImports.Zactor__Usereservations(pSS->m_rThis);
                    state->outcome = PathArrived;
                    frame->result = state->outcome;
                    break;
                }
            } else {
                state->arrivalDistance = pointDistance;
            }
            currentDestination = &frame->destination;
            newDestination = &frame->nextDestination;
            if (pointDistance < ScriptImports.Math__Vdist(currentDestination, newDestination)) {
                ScriptImports.Math__Vcpy(currentDestination, newDestination);
                ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = state->destination;
                __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot));
                return SC_CONTINUE;
            } else {
wait_for_move:
                pFrame->m_lFunctionIndex = 7;
                return 0.3f;
            }
        } else {
        case 9:
            ScriptImports.Zactor__Usereservations(pSS->m_rThis);
            state->result = variables->pathStatus;
            break;
        }
failed:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        state->outcome = PathFailed;
        frame->result = state->outcome;
        break;
    case 6:
        state->arrivals = (frame->arrivals & ~LastMoveArrived) | (((const volatile MoveArguments *)pFrame->m_pNextVariables)->arrived * LastMoveArrived);
        if (!(state->arrivals & LastMoveArrived)) {
            goto failed;
        }
        goto wait_for_move;
    case 7:
        if (state->followUp != NULL) {
            __ob_rt_call(pSS, pFrame, 8, state->followUp);
            return SC_CONTINUE;
        }
        goto check_distance;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_FollowObjectWalking(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 stopDistance;
        REF target;
        const FUNCTIONCONTROLLER *volatile followUp;
        u8 arrivals;
        f32 absoluteStopDistance;
        v3 targetPosition;
        s32 failureResult;
        v3 previousPosition;
    } FollowObjectFrame;
    typedef struct {
        LocalVarEntry header;
        u8 arrived : 1;
        u8 : 7;
        v3 destination;
    } MoveArguments;
    enum { MoveToPositionSlot = 23,
        PathInactive = 0,
        PathFailed = 1,
        PathFinished = 2,
        PathStopped = 3,
        FirstMoveArrived = 1,
        LastMoveArrived = 2 };
    u16 frameSize = 0;
    u16 moveSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FollowObjectFrame *frame = (FollowObjectFrame *)pFrame;
    volatile FollowObjectFrame *vframe = (volatile FollowObjectFrame *)pFrame;
    const volatile FollowObjectFrame *saved = frame;
    const Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;
    v3 *targetPosition;
    v3 *previousPosition;
    f32 distance;
    s32 pathStatus;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (frame->followUp != NULL) {
            frameSize = frame->followUp->m_lInputSize;
        }
        moveSize = SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot)->m_lInputSize;
        if (moveSize > frameSize) {
            frameSize = moveSize;
        }
        if (frameSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(frameSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(&frame->previousPosition, saved->target);
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, saved->stopDistance);
        ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = saved->previousPosition;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot));
        return SC_CONTINUE;
    case 2:
        vframe->arrivals =
            (frame->arrivals & ~FirstMoveArrived) | ((const volatile MoveArguments *)pFrame->m_pNextVariables)->arrived;
        if (saved->stopDistance > 0.0f) {
            distance = saved->stopDistance;
        } else {
            distance = -saved->stopDistance;
        }
        vframe->absoluteStopDistance = distance;
    case 3:
    case 4:
check_distance:
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, saved->target) <= saved->absoluteStopDistance + 20.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            targetPosition = &frame->targetPosition;
            previousPosition = &frame->previousPosition;
            ScriptImports.Scene__Getobjectposition(targetPosition, saved->target);
            if (50.0f < ScriptImports.Math__Vdist(previousPosition, targetPosition) || variables->pathStatus != PathInactive) {
                ScriptImports.Math__Vcpy(previousPosition, targetPosition);
                ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, saved->stopDistance);
                ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = saved->targetPosition;
                __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, MoveToPositionSlot));
                return SC_CONTINUE;
            } else {
                pFrame->m_lFunctionIndex = 7;
                return 0.3f;
            }
        } else {
        case 9:
report_status:
            frame->result = variables->pathStatus;
            break;
        }
    case 6:
        vframe->arrivals =
            (frame->arrivals & ~LastMoveArrived) | (((const volatile MoveArguments *)pFrame->m_pNextVariables)->arrived * LastMoveArrived);
        if (saved->arrivals & LastMoveArrived) {
            pFrame->m_lFunctionIndex = 7;
            return 0.3f;
        }
        vframe->failureResult = PathFailed;
        frame->result = saved->failureResult;
        break;
    case 7:
        if (frame->followUp != NULL) {
            __ob_rt_call(pSS, pFrame, 8, frame->followUp);
            return SC_CONTINUE;
        }
    case 8:
        pathStatus = variables->pathStatus;
        if (pathStatus == PathStopped) {
            frame->result = pathStatus;
            break;
        }
        if (pathStatus != PathFinished || ScriptImports.Pathfinder__Isvectinside(&frame->targetPosition) != 0) {
            goto check_distance;
        }
        goto report_status;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame Alllevels_Basefunc_MoveToPositionWaitingForElevator;
    LocalVarEntry header;
} Alllevels_Basefunc_WalkToPosition_Children;

f32 Alllevels_Basefunc_WalkToPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_WalkToPosition_Frame *frame;
    volatile Alllevels_Basefunc_WalkToPosition_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_WalkToPosition_Frame *)pFrame;
    vframe = (volatile Alllevels_Basefunc_WalkToPosition_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToPosition_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToPosition_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->runToPositionActive = 0;
        {
            {
                volatile Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *args = (volatile Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *)pFrame->m_pNextVariables;
                args->vector = vframe->destination;
                args->speed = pScriptVariables->moveSpeedMultiplier;
                args->moveSet = pScriptVariables->moveSet;
                args->moveState = 1;
            }
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_MoveToPositionWaitingForElevator_fc);
        return SC_CONTINUE;
    case 3:
        vframe->moveSucceeded = (frame->moveSucceeded & 0xFE) | (((volatile Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame *)pFrame->m_pNextVariables)->moveSucceeded & 1);
        *(volatile s8 *)&frame->frameFlags = vframe->moveSucceeded & 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WalkToPositionAndFace(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *volatile followUp;
        v3 facing;
        v3 destination;
        volatile s32 moveResult;
        volatile s32 savedResult;
    } MoveFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *volatile followUp;
        v3 destination;
    } MoveArguments;
    typedef struct {
        u8 beforePathStatus[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, pathStatus)];
        s32 pathStatus;
    } MovementVariables;
    enum { PATH_FINISHED = 2 };
    LocalVarEntry *pFrame;
    MoveFrame *arguments;
    MoveArguments *child;
    const MovementVariables *variables;
    u16 frameSize;
    u16 requiredSize;

    frameSize = sizeof(Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame);
    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    arguments = (MoveFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (arguments->followUp != NULL) {
            requiredSize = arguments->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        child = (MoveArguments *)pFrame->m_pNextVariables;
        __builtin_memcpy(&child->destination, &arguments->destination, sizeof(v3));
        child->followUp = arguments->followUp;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        arguments->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
        arguments->savedResult = arguments->moveResult;
        if (variables->pathStatus == PATH_FINISHED) {
            ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &arguments->destination, &arguments->facing);
        }
        arguments->result = arguments->savedResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WalkToPositionWithFollowUp(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *volatile followUp;
        v3 destination;
        volatile u8 outcomes;
        volatile s32 continuationResult;
        volatile s32 failureResult;
    } MoveFrame;
    typedef struct {
        LocalVarEntry header;
        u8 moved;
        v3 destination;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
    } FollowUpArguments;
    enum { MOVED = 1,
        PATH_FAILED = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    MoveFrame *arguments;
    u16 frameSize;
    u16 requiredSize;

    frameSize = sizeof(FollowUpArguments);
    pFrame = __ob_rt_frame(pSS);
    arguments = (MoveFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        if (arguments->followUp != NULL) {
            requiredSize = arguments->followUp->m_lInputSize;
            if (frameSize < requiredSize) {
                frameSize = requiredSize;
            }
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Basefunc_WalkToPosition_Frame *)pFrame->m_pNextVariables)->destination =
            ((const volatile MoveFrame *)pFrame)->destination;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        arguments->outcomes = (arguments->outcomes & ~MOVED) | (((const MoveArguments *)child)->moved & MOVED);
        if (!(arguments->outcomes & MOVED)) {
            arguments->failureResult = PATH_FAILED;
            arguments->result = arguments->failureResult;
            break;
        }
        ((FollowUpArguments *)child)->followUp = arguments->followUp;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 3:
        arguments->continuationResult = ((const FollowUpArguments *)pFrame->m_pNextVariables)->result;
        arguments->result = arguments->continuationResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame Alllevels_Basefunc_MoveToLocationWaitingForElevator;
    LocalVarEntry header;
} Alllevels_Basefunc_WalkToLocation_Children;

f32 Alllevels_Basefunc_WalkToLocation(ScriptState *pSS) {
    Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *next;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_WalkToLocation_Frame *frame;
    const volatile Alllevels_Basefunc_WalkToLocation_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_WalkToLocation_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_WalkToLocation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToLocation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToLocation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->runToPositionActive = 0;
        next = (Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *vargs = (volatile Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *)next;
            vargs->location = vframe->target;
            vargs->speed = pScriptVariables->moveSpeedMultiplier;
        }
        *(volatile ScriptArgumentWord *)&next->moveSetID = *(ScriptArgumentWord *)&pScriptVariables->moveSet;
        ((volatile Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *)next)->moveState = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc);
        return SC_CONTINUE;
    case 3:
        frame->moveSucceeded = (frame->moveSucceeded & ~1) | (*(volatile u8 *)&((Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame *)pFrame->m_pNextVariables)->moveSucceeded & 1);
        *(s8 *)&frame->frameFlags = vframe->moveSucceeded & 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_WALK_TO_WAYPOINT_IN_MODULE_SUPPORT
f32 Alllevels_Basefunc_WalkToObjectRelativePosition(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        volatile v3 offset;
        REF relativeTo;
        const FUNCTIONCONTROLLER *volatile followUp;
        volatile u8 outcomes;
        volatile s32 followUpResult;
        volatile s32 failureResult;
        volatile REF referenceObject;
        v3 destination;
    } RelativeMoveFrame;
    typedef struct {
        LocalVarEntry header;
        u8 moved;
        v3 destination;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
    } FollowUpArguments;
    enum { MOVED = 1,
        PATH_FAILED = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    RelativeMoveFrame *arguments;
    u16 frameSize;
    u16 requiredSize;

    frameSize = sizeof(FollowUpArguments);
    pFrame = __ob_rt_frame(pSS);
    arguments = (RelativeMoveFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (arguments->followUp != NULL) {
            requiredSize = arguments->followUp->m_lInputSize;
            if (frameSize < requiredSize) {
                frameSize = requiredSize;
            }
        }
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition)->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        arguments->referenceObject = arguments->relativeTo;
        ScriptImports.Zgeom__Getobjectrelpos(&arguments->destination, arguments->referenceObject,
            arguments->offset.x, arguments->offset.y, arguments->offset.z);
        ((Alllevels_Basefunc_WalkToPosition_Frame *)pFrame->m_pNextVariables)->destination =
            ((const volatile RelativeMoveFrame *)pFrame)->destination;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToPosition));
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        arguments->outcomes = (arguments->outcomes & ~MOVED) | (((const MoveArguments *)child)->moved & MOVED);
        if (!(arguments->outcomes & MOVED)) {
            arguments->failureResult = PATH_FAILED;
            arguments->result = arguments->failureResult;
            break;
        }
        ((FollowUpArguments *)child)->followUp = arguments->followUp;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 3:
        arguments->followUpResult = ((const FollowUpArguments *)pFrame->m_pNextVariables)->result;
        arguments->result = arguments->followUpResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WalkToWaypoint(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        REF waypoint;
        const FUNCTIONCONTROLLER *volatile followUp;
        union {
            u8 outcomes;
            struct {
                u8 reachedWaypoint : 1;
                u8 : 7;
            };
        };
        s32 continuationResult;
        s32 failureResult;
        s32 savedResult;
    } WaypointFrame;
    typedef struct {
        LocalVarEntry header;
        u8 reachedWaypoint : 1;
        u8 : 7;
        REF waypoint;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
    } ContinuationArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 turnOptions;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    typedef struct {
        u8 beforePathStatus[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, pathStatus)];
        s32 pathStatus;
    } MovementVariables;
    typedef char check_waypoint_frame[(sizeof(void *) != 4 || sizeof(WaypointFrame) == 0x34) ? 1 : -1];
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    enum { PATH_FINISHED = 2,
        PATH_FAILED = 1,
        MoveWaypointSlot = 20,
        TurnToWaypointSlot = 50,
        ReachedWaypoint = 1,
        TurnedToWaypoint = 2,
        QuickTurn = 1 };
    u16 frameSize = sizeof(ContinuationArguments);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WaypointFrame *frame = (WaypointFrame *)pFrame;
    const volatile WaypointFrame *saved = frame;
    const MovementVariables *variables = pSS->m_pScriptVariables;
    const FUNCTIONCONTROLLER *const *table;
    const FUNCTIONCONTROLLER *controller;
    LocalVarEntry *child;
    u16 requiredSize;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        table = (const FUNCTIONCONTROLLER *const *)pSS->m_pFunctionsVirtualTable;
        requiredSize = table[MoveWaypointSlot]->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        if (frame->followUp != NULL) {
            requiredSize = frame->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        requiredSize = table[TurnToWaypointSlot]->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        child = pFrame->m_pNextVariables;
        ((volatile WaypointArguments *)child)->waypoint = frame->waypoint;
        controller = ((const FUNCTIONCONTROLLER *const volatile *)pSS->m_pFunctionsVirtualTable)[MoveWaypointSlot];
        __ob_rt_call(pSS, pFrame, 2, controller);
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        frame->outcomes = (saved->outcomes & ~ReachedWaypoint) | ((const WaypointArguments *)child)->reachedWaypoint;
        if (!saved->reachedWaypoint) {
            frame->failureResult = PATH_FAILED;
            frame->result = saved->failureResult;
            break;
        }
        ((volatile ContinuationArguments *)child)->followUp = frame->followUp;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 3:
        child = pFrame->m_pNextVariables;
        frame->continuationResult = ((const ContinuationArguments *)child)->result;
        frame->savedResult = saved->continuationResult;
        if (variables->pathStatus == PATH_FINISHED && saved->faceWaypoint) {
            {
                volatile TurnArguments *vargs = (volatile TurnArguments *)child;
                vargs->waypoint = saved->waypoint;
                vargs->turnOptions &= ~QuickTurn;
            }
            {
                volatile TurnArguments *nextTurn = (volatile TurnArguments *)pFrame->m_pNextVariables;
                nextTurn->tolerance = 10.0f;
            }
            controller = ((const FUNCTIONCONTROLLER *const volatile *)pSS->m_pFunctionsVirtualTable)[TurnToWaypointSlot];
            __ob_rt_call(pSS, pFrame, 4, controller);
            return SC_CONTINUE;
        }
        goto return_result;
    case 4:
        frame->outcomes = (saved->outcomes & ~TurnedToWaypoint) |
            (((const TurnArguments *)pFrame->m_pNextVariables)->turned * TurnedToWaypoint);
return_result:
        frame->result = saved->savedResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
#endif

f32 Alllevels_Basefunc_WalkToWaypointAndUseObject(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        volatile REF waypoint;
        const FUNCTIONCONTROLLER *volatile followUp;
        volatile s32 moveResult;
        volatile s32 savedResult;
    } WaypointFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        volatile uptr waypoint;
        const FUNCTIONCONTROLLER *volatile followUp;
    } WaypointArguments;
    typedef struct {
        u8 beforePathStatus[SC_MEMBER_OFFSET(Alllevels_Basefunc_Variables, pathStatus)];
        s32 pathStatus;
    } MovementVariables;
    enum { PATH_FINISHED = 2 };
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    WaypointFrame *arguments;
    WaypointArguments *child;
    const MovementVariables *variables;
    u16 frameSize;
    u16 requiredSize;

    frameSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    arguments = (WaypointFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (arguments->followUp != NULL) {
            requiredSize = arguments->followUp->m_lInputSize;
            if (requiredSize > frameSize) {
                frameSize = requiredSize;
            }
        }
        childFrame = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        child = (WaypointArguments *)pFrame->m_pNextVariables;
        child->waypoint = arguments->waypoint;
        child->followUp = arguments->followUp;
        ((volatile WaypointArguments *)child)->faceWaypoint = arguments->faceWaypoint;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        child = (WaypointArguments *)pFrame->m_pNextVariables;
        arguments->moveResult = child->result;
        arguments->savedResult = arguments->moveResult;
        if (variables->pathStatus == PATH_FINISHED) {
            ((Alllevels_Basefunc_UseWaypointObject_CallFrame *)child)->waypoint = arguments->waypoint;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_UseWaypointObject_fc);
            return SC_CONTINUE;
        }
    case 3:
        arguments->result = arguments->savedResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_BeginInfectionCountdown(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 secondsUntilDizzy;
    } InfectionForkFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    InfectionForkFrame *frame = (InfectionForkFrame *)pFrame;
    Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->infectionThread != NULL) {
            break;
        }
        variables->secondsUntilDizzy = frame->secondsUntilDizzy;
    case 2:
        SF.SetForkStateController(&Alllevels_Basefunc_WaitUntilDizzyState);
        pFrame->m_lFunctionIndex = 3;
        return SC_FORK;
    case 3:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        variables->infectionThread = SF.GetForkThread();
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_StartEventCameraWithAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 animation;
        s32 priority;
        volatile f32 duration;
        REF subject;
    } CameraArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (Alllevels_Basefunc_savedEventCameraType != eEventCameraType_None &&
            Alllevels_Basefunc_savedEventCameraPriority < ((const volatile CameraArguments *)pFrame)->priority) {
            SF.SendCommand(Alllevels_Basefunc_savedEventCameraOwner, MSG_canceleventcamera, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        if (Alllevels_Basefunc_savedEventCameraType == eEventCameraType_None) {
            {
                const CameraArguments *request = (const CameraArguments *)pFrame;
                REF subject = request->subject;
                s32 priority;
                s32 animation;
                f32 duration;

                *(volatile eEventCameraType *)&Alllevels_Basefunc_savedEventCameraType = eEventCameraType_CamBoneAnim;
                Alllevels_Basefunc_savedEventCameraPosition = eEventCameraPosition_DefaultPosition;
                priority = request->priority;
                duration = request->duration;
                Alllevels_Basefunc_savedEventCameraPriority = priority;
                *(volatile REF *)&Alllevels_Basefunc_savedEventCameraSubject = subject;
                animation = request->animation;
                *(volatile f32 *)&Alllevels_Basefunc_savedEventCameraDuration = duration;
                Alllevels_Basefunc_savedEventCameraBoneAnimation = animation;
                Alllevels_Basefunc_savedEventCameraLookAt = 0;
            }
        case 3:
            SF.SetForkStateController(&Alllevels_Basefunc_EventCameraState);
            pFrame->m_lFunctionIndex = 4;
            return SC_FORK;
        }
        break;
    case 4:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 3;
            return SC_YIELD;
        }
    }
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_WAIT_FOR_IDLE_ANIM_IN_HUMAN
f32 Alllevels_Basefunc_WaitForIdleAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Basefunc_WaitForIdleAnimation_Frame *vframe;
    LocalVarEntry *child;
    u16 inputSize;
    Alllevels_Basefunc_Variables *pScriptVariables;

    inputSize = 0;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Basefunc_WaitForIdleAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (vframe->followUp != NULL) {
            inputSize = vframe->followUp->m_lInputSize;
        }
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
        if (vframe->followUp == NULL) {
        case 2:
            if (ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, pScriptVariables->idleAnimation) != 0 && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
            break;
        } else {
            for (;;) {
            case 3:
            case 4:
            case 6:
                if (ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, pScriptVariables->idleAnimation)) {
                    if (__ob_rt_check_timeout(pSS, 5)) {
                        return 0.0f;
                    }
                case 5:
                    if (vframe->followUp == NULL) {
                        continue;
                    }
                    __ob_rt_call(pSS, pFrame, 6, vframe->followUp);
                    return SC_CONTINUE;
                } else {
                    goto finish_waiting_for_idle_animation;
                }
            }
        }
    case 7:
        break;
    }
finish_waiting_for_idle_animation:
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}
#endif

#ifdef ALLLEVELS_FOLLOW_TARGET_AND_WAYPOINT_IN_BASEFUNC
f32 Alllevels_Basefunc_WaitForMovementToFinish(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_WaitForMovementToFinish_Frame *frame;
    const volatile Alllevels_Basefunc_WaitForMovementToFinish_Frame *vframe;
    LocalVarEntry *child;
    u16 flags;
    u16 inputSize;
    Alllevels_Basefunc_Variables *pScriptVariables;

    inputSize = 0;
    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_WaitForMovementToFinish_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_WaitForMovementToFinish_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (vframe->followUp != NULL) {
            inputSize = vframe->followUp->m_lInputSize;
        }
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
        if (vframe->followUp == NULL) {
        case 2:
            if (pScriptVariables->pathStatus == 0) {
                flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    }
                }
            }
        } else {
            for (;;) {
            case 3:
            case 4:
            case 6:
                if (pScriptVariables->pathStatus == 0) {
                    if (__ob_rt_check_timeout(pSS, 5)) {
                        return 0.0f;
                    }
                case 5:
                    if (vframe->followUp == NULL) {
                        continue;
                    }
                    __ob_rt_call(pSS, pFrame, 6, vframe->followUp);
                    return SC_CONTINUE;
                } else {
                case 7:
resume_case_7:
                    frame->result = pScriptVariables->pathStatus;
                    goto cleanup_next_frame;
                }
            }
        }
        goto resume_case_7;
    }
cleanup_next_frame:
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Guard_FollowTargetWithOffset(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 returnStatus;
        f32 runDistance;
        v3 relOffset;
        REF targetArg;
        FUNCTIONCONTROLLER *tickCallback;
        struct {
            u8 initialRunOk : 1;
            u8 initialWalkOk : 1;
            u8 stepRunOk : 1;
            u8 stepWalkOk : 1;
            u8 : 4;
        } moveBits;
        u8 pad31[3];
        f32 stopRadius;
        f32 offsetLength;
        v3 nextPos;
        s32 finishCode;
        REF targetObj;
        v3 goalPos;
        v3 targetPos;
        v3 offsetCopy;
    } FollowOffsetFrame;
    typedef char check_follow_frame[(sizeof(void *) != 4 || sizeof(FollowOffsetFrame) == 0x74) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 ok : 1;
            u8 : 7;
        } result;
        u8 pad15[3];
        v3 targetPos;
    } MoveArgs;
    enum {
        VirtualWalkSlot = 23,
        VirtualRunSlot = 28,
    };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Basefunc_Variables *variables = pSS->m_pScriptVariables;
    FollowOffsetFrame *frame = (FollowOffsetFrame *)pFrame;
    volatile FollowOffsetFrame *vframe = (volatile FollowOffsetFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 childSize = SC_VIRTUAL_FUNCTION(pSS, VirtualRunSlot)->m_lInputSize;
        if (vframe->tickCallback != NULL) {
            u16 cbSize = vframe->tickCallback->m_lInputSize;
            if (childSize < cbSize) {
                childSize = cbSize;
            }
        }
        {
            u16 walkSize = SC_VIRTUAL_FUNCTION(pSS, VirtualWalkSlot)->m_lInputSize;
            if (childSize < walkSize) {
                childSize = walkSize;
            }
        }
        if (childSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(childSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = childSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        vframe->offsetCopy.x = vframe->relOffset.x;
        vframe->offsetCopy.y = vframe->relOffset.y;
        vframe->offsetCopy.z = vframe->relOffset.z;
        vframe->offsetLength = ScriptImports.Math__Vlen(&frame->offsetCopy);
        vframe->targetObj = vframe->targetArg;
        ScriptImports.Zgeom__Getobjectrelpos(
            &frame->goalPos, vframe->targetObj, vframe->relOffset.x, vframe->relOffset.y, vframe->relOffset.z);
        ScriptImports.Zgeom__Getposition(&frame->targetPos, vframe->targetObj);
        if (ScriptImports.Pathfinder__Iswallbetweenpoints(&frame->targetPos, &frame->goalPos) != 0 ||
            ScriptImports.Zhm3Actor__Ispointinsideelevatorarea(pSS->m_rThis, &frame->goalPos) != 0 ||
            ScriptImports.Pathfinder__Isvectinside(&frame->goalPos) == 0) {
            vframe->stopRadius = vframe->offsetLength + 20.0f;
            ScriptImports.Zgeom__Getposition(&frame->goalPos, vframe->targetObj);
            if (ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &frame->goalPos) < vframe->stopRadius) {
                ScriptImports.Zactor__Usereservations(pSS->m_rThis);
                vframe->finishCode = 2;
finish_with_code:
                vframe->returnStatus = vframe->finishCode;
                break;
            }
        } else {
            vframe->stopRadius = 15.0f;
        }
        if (vframe->runDistance < ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &frame->goalPos)) {
            ((MoveArgs *)pFrame->m_pNextVariables)->targetPos = vframe->goalPos;
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VirtualRunSlot));
            return SC_CONTINUE;
        }
        ((MoveArgs *)pFrame->m_pNextVariables)->targetPos = vframe->goalPos;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VirtualWalkSlot));
        return SC_CONTINUE;
    case 2:
        vframe->moveBits.initialRunOk = ((MoveArgs *)pFrame->m_pNextVariables)->result.ok;
        if (vframe->moveBits.initialRunOk) {
follow_loop:
        case 4:
        case 5:
        case 10:
            if (!(ScriptImports.Scene__Getdistbetweenobjectandpos2D(pSS->m_rThis, &frame->goalPos) < vframe->stopRadius)) {
                if (__ob_rt_check_timeout(pSS, 6)) {
                    return 0.0f;
                }
            case 6:
                ScriptImports.Zgeom__Getobjectrelpos(
                    &frame->nextPos, vframe->targetObj, vframe->relOffset.x, vframe->relOffset.y, vframe->relOffset.z);
                ScriptImports.Zgeom__Getposition(&frame->targetPos, vframe->targetObj);
                if (ScriptImports.Pathfinder__Iswallbetweenpoints(&frame->targetPos, &frame->nextPos) != 0 ||
                    ScriptImports.Zhm3Actor__Ispointinsideelevatorarea(pSS->m_rThis, &frame->nextPos) != 0 ||
                    ScriptImports.Pathfinder__Isvectinside(&frame->nextPos) == 0) {
                    vframe->stopRadius = vframe->offsetLength + 20.0f;
                    ScriptImports.Zgeom__Getposition(&frame->nextPos, vframe->targetObj);
                    if (ScriptImports.Scene__Getdistbetweenobjectandpos2D(pSS->m_rThis, &frame->nextPos) < vframe->stopRadius) {
                        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
                        vframe->finishCode = 2;
                        goto finish_with_code;
                    }
                } else {
                    vframe->stopRadius = 15.0f;
                }
                if (15.0f < ScriptImports.Math__Vdist(&frame->goalPos, &frame->nextPos)) {
                    ScriptImports.Math__Vcpy(&frame->goalPos, &frame->nextPos);
                    if (vframe->runDistance < ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &frame->goalPos)) {
                        ((MoveArgs *)pFrame->m_pNextVariables)->targetPos = vframe->goalPos;
                        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VirtualRunSlot));
                        return SC_CONTINUE;
                    }
                    ((MoveArgs *)pFrame->m_pNextVariables)->targetPos = vframe->goalPos;
                    __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, VirtualWalkSlot));
                    return SC_CONTINUE;
                }
sleep_step:
                pFrame->m_lFunctionIndex = 9;
                return 0.3f;
            } else {
            case 11:
                ScriptImports.Zactor__Usereservations(pSS->m_rThis);
                vframe->returnStatus = variables->pathStatus;
                break;
            }
        } else {
move_failed:
            ScriptImports.Zactor__Usereservations(pSS->m_rThis);
            vframe->finishCode = 1;
            goto finish_with_code;
        }
    case 3:
        vframe->moveBits.initialWalkOk = ((MoveArgs *)pFrame->m_pNextVariables)->result.ok;
        if (vframe->moveBits.initialWalkOk) {
            goto follow_loop;
        }
        goto move_failed;
    case 7:
        vframe->moveBits.stepRunOk = ((MoveArgs *)pFrame->m_pNextVariables)->result.ok;
        if (!vframe->moveBits.stepRunOk) {
            goto move_failed;
        }
        goto sleep_step;
    case 8:
        vframe->moveBits.stepWalkOk = ((MoveArgs *)pFrame->m_pNextVariables)->result.ok;
        if (!vframe->moveBits.stepWalkOk) {
            goto move_failed;
        }
        goto sleep_step;
    case 9:
        if (vframe->tickCallback != NULL) {
            __ob_rt_call(pSS, pFrame, 10, vframe->tickCallback);
            return SC_CONTINUE;
        }
        goto follow_loop;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_FollowWaypointListOnce(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_FollowWaypointListOnce_Frame *frame;
    const volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame;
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
        pScriptVariables->pathEndState = (sptr)vframe->nextState;
        frame->controller = ScriptImports.Zgeom__Getcontroller((*(ScriptReference *)&pSS->m_rThis), "PathFollower");
        pScriptVariables->pathtype = ScriptImports.Pathfollower__Getpathtype(vframe->controller);
        ScriptImports.Pathfollower__Setpathtype(vframe->controller, eScriptPathType_ONEWAY);
        ScriptImports.Pathfollower__Setexternalwaypointlist(vframe->controller, vframe->waypoints);
        ScriptImports.Pathfollower__Useclosestonstart(vframe->controller, 0);
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        pScriptVariables->pathReached = 1;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
#endif

#ifdef ALLLEVELS_FIND_BEST_COVER_IN_BASEFUNC
f32 Alllevels_Human_FindBestCover(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        sCover result;
        volatile f32 maxDistance;
        volatile REF threat;
        volatile eDirection direction;
        sCover fallback;
    } BestCoverFrame;
    typedef char check_best_cover_frame[(sizeof(void *) != 4 ||
                                            sizeof(BestCoverFrame) == 0x68)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BestCoverFrame *frame = (BestCoverFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (Alllevels_Basefunc_savedCoverList == 0) {
            frame->fallback.indx = -1;
            frame->result = frame->fallback;
        } else {
            ScriptImports.Coverlist__Getbestcover(
                &frame->result,
                Alllevels_Basefunc_savedCoverList,
                pSS->m_rThis,
                frame->threat,
                frame->maxDistance,
                frame->direction);
        }
        break;
    }
    return __ob_rt_return(pSS);
}
#endif

#ifdef ALLLEVELS_OBJECT_IN_FRONT_IN_BASEFUNC
f32 Alllevels_Human_IsObjectInFront(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_IsObjectInFront_Frame *frame;
    const volatile Alllevels_Basefunc_IsObjectInFront_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_IsObjectInFront_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_IsObjectInFront_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(u8 *)&frame->isInFront = ScriptImports.Zhm3Actor__Objectisinfront(pSS->m_rThis, vframe->target);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Human_StopMovingAtDistance(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Human_StopMovingAtDistance_Frame *vframe;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Human_StopMovingAtDistance_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->runToPositionActive = 0;
        ScriptImports.Zactor__Stopmovementatdistance(pSS->m_rThis, vframe->radius);
    }
    return __ob_rt_return(pSS);
}
#endif
