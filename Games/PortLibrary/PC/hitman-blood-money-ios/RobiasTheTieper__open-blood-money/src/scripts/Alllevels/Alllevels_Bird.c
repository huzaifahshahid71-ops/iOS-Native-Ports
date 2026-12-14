#include "openblood/decompiled.h"
#include "shared-scripts.h"
#include "Alllevels/Bird.h"

extern const FUNCTIONCONTROLLER Alllevels_Baseboid_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Baseboid;
extern const STATECONTROLLER Alllevels_Baseboid_root;
extern const STATECONTROLLER TerminateState;
void Alllevels_Baseboid_Imports(ScriptState *pSS);
extern REF Alllevels_Baseboid_savedHitman;

extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc;
extern const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_AddDestinationToList_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_ShotDownFallState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_ShotDownFallState_run_fc;
const STATECONTROLLER Alllevels_Bird_ShotDownFallState;
const FUNCTIONCONTROLLER Alllevels_Bird_CruiseFlightState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_CruiseFlightState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_CruiseFlightState_run_fc;
const STATECONTROLLER Alllevels_Bird_CruiseFlightState;
const FUNCTIONCONTROLLER Alllevels_Bird_FlockingFlightState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_FlockingFlightState_run_fc;
const STATECONTROLLER Alllevels_Bird_FlockingFlightState;
const FUNCTIONCONTROLLER Alllevels_Bird_DescendingApproachState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_DescendingApproachState_run_fc;
const STATECONTROLLER Alllevels_Bird_DescendingApproachState;
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToLandingSpotState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToLandingSpotState_run_fc;
const STATECONTROLLER Alllevels_Bird_FlyToLandingSpotState;
const FUNCTIONCONTROLLER Alllevels_Bird_StartFlyingState_run_fc;
const STATECONTROLLER Alllevels_Bird_StartFlyingState;
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToPositionState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToPositionState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToPositionState_run_fc;
const STATECONTROLLER Alllevels_Bird_FlyToPositionState;
const FUNCTIONCONTROLLER Alllevels_Bird_WatchForPlayerState_run_fc;
const STATECONTROLLER Alllevels_Bird_WatchForPlayerState;
const FUNCTIONCONTROLLER Alllevels_Bird_WaitThenChooseNextBehavior_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_root_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_DieAndLandState_run_fc;
const STATECONTROLLER Alllevels_Bird_DieAndLandState;
const FUNCTIONCONTROLLER Alllevels_Bird_LandedState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_LandedWatchState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_LandedWatchState_destroy_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_LandedWatchState_run_fc;
const STATECONTROLLER Alllevels_Bird_LandedWatchState;
const FUNCTIONCONTROLLER Alllevels_Bird_StandingIdleState_enter_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_StandingIdleState_run_fc;
const STATECONTROLLER Alllevels_Bird_StandingIdleState;
const FUNCTIONCONTROLLER Alllevels_Bird_LandedState_run_fc;
const STATECONTROLLER Alllevels_Bird_LandedState;
const FUNCTIONCONTROLLER Alllevels_Bird_PlaySecondSound_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_PlayProximitySound_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_root_run_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_ConfigureBoidFlockingWithClip_fc;
const STATECONTROLLER Alllevels_Bird_root;
const FUNCTIONCONTROLLER Alllevels_Bird_PlayRandomStandingAnimation_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_PeckAtGroundRandomly_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_StopSound_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_FallWhenShotDown_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_Land_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_DieAndLand_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToNewPosition_fc;
const FUNCTIONCONTROLLER Alllevels_Bird_ConfigureBoidFlocking_fc;
#ifndef ALLLEVELS_BASEBOID_ANIM_HELPERS_IN_BASEBOID
f32 Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone(ScriptState *pSS);
f32 Alllevels_Baseboid_PlayPrimaryAnimationSegment(ScriptState *pSS);
f32 Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone(ScriptState *pSS);
#ifndef ALLLEVELS_BASEBOID_SECONDARY_CLIP_IN_MODULE_SUPPORT
f32 Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone(ScriptState *pSS);
#endif
#endif
f32 Alllevels_Bird_ActivateListedObjectsAtOwnPosition(ScriptState *pSS);
f32 Alllevels_Bird_AddDestinationToList(ScriptState *pSS);
f32 Alllevels_Bird_ShotDownFallState_enter(ScriptState *pSS);
void Alllevels_Bird_ShotDownFallState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_ShotDownFallState_on_groundhit(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_ShotDownFallState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_ShotDownFallState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Bird_ShotDownFallState_run(ScriptState *pSS);
f32 Alllevels_Bird_CruiseFlightState_enter(ScriptState *pSS);
f32 Alllevels_Bird_CruiseFlightState_destroy(ScriptState *pSS);
f32 Alllevels_Bird_CruiseFlightState_run(ScriptState *pSS);
f32 Alllevels_Bird_FlockingFlightState_enter(ScriptState *pSS);
f32 Alllevels_Bird_FlockingFlightState_run(ScriptState *pSS);
f32 Alllevels_Bird_DescendingApproachState_enter(ScriptState *pSS);
f32 Alllevels_Bird_DescendingApproachState_run(ScriptState *pSS);
f32 Alllevels_Bird_FlyToLandingSpotState_enter(ScriptState *pSS);
f32 Alllevels_Bird_FlyToLandingSpotState_run(ScriptState *pSS);
void Alllevels_Bird_CruiseFlightState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_CruiseFlightState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_CruiseFlightState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Bird_StartFlyingState_run(ScriptState *pSS);
f32 Alllevels_Bird_FlyToPositionState_enter(ScriptState *pSS);
f32 Alllevels_Bird_FlyToPositionState_destroy(ScriptState *pSS);
f32 Alllevels_Bird_FlyToPositionState_run(ScriptState *pSS);
void Alllevels_Bird_WatchForPlayerState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_WatchForPlayerState_on_killthread(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_WatchForPlayerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Bird_WatchForPlayerState_run(ScriptState *pSS);
f32 Alllevels_Bird_WaitThenChooseNextBehavior(ScriptState *pSS);
f32 Alllevels_Bird_root_enter(ScriptState *pSS);
void Alllevels_Bird_Imports(ScriptState *pSS);
void Alllevels_Bird_DieAndLandState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_DieAndLandState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_DieAndLandState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Bird_DieAndLandState_run(ScriptState *pSS);
f32 Alllevels_Bird_LandedState_enter(ScriptState *pSS);
f32 Alllevels_Bird_LandedWatchState_enter(ScriptState *pSS);
f32 Alllevels_Bird_LandedWatchState_destroy(ScriptState *pSS);
void Alllevels_Bird_LandedWatchState_on_stopcheckforhitmanthread(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_LandedWatchState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Bird_LandedWatchState_run(ScriptState *pSS);
void Alllevels_Bird_LandedState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_LandedState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_LandedState_on_scarysound(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Bird_StandingIdleState_enter(ScriptState *pSS);
void Alllevels_Bird_StandingIdleState_on_stopcheckforhitmanthread(ScriptState *pSS, ZMSG msg, void *pData);
void Alllevels_Bird_StandingIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Bird_StandingIdleState_run(ScriptState *pSS);
void Alllevels_Bird_LandedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 Alllevels_Bird_LandedState_run(ScriptState *pSS);
f32 Alllevels_Bird_PlaySecondSound(ScriptState *pSS);
f32 Alllevels_Bird_PlayProximitySound(ScriptState *pSS);
f32 Alllevels_Bird_root_run(ScriptState *pSS);
f32 Alllevels_Bird_ConfigureBoidFlockingWithClip(ScriptState *pSS);
void Alllevels_Bird_StaticImports(ScriptState *pSS);
void Alllevels_Bird_Initialize(void);
f32 Alllevels_Bird_PlayRandomStandingAnimation(ScriptState *pSS);
f32 Alllevels_Bird_PeckAtGroundRandomly(ScriptState *pSS);
f32 Alllevels_Bird_StopSound(ScriptState *pSS);
f32 Alllevels_Bird_FallWhenShotDown(ScriptState *pSS);
f32 Alllevels_Bird_Land(ScriptState *pSS);
f32 Alllevels_Bird_DieAndLand(ScriptState *pSS);
f32 Alllevels_Bird_FlyToNewPosition(ScriptState *pSS);
void Alllevels_Bird_UnpackResources(ScriptState *pSS);
void Alllevels_Bird_UnpackStaticResources(ScriptState *pSS);
f32 Alllevels_Bird_ConfigureBoidFlocking(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const Alllevels_Bird_functions[] = {
    &Alllevels_Bird_PlayProximitySound_fc,
    &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc,
    &Alllevels_Bird_WaitThenChooseNextBehavior_fc,
    &Alllevels_Bird_DieAndLand_fc,
    &Alllevels_Bird_FallWhenShotDown_fc,
    &Alllevels_Bird_FlyToNewPosition_fc,
    &Alllevels_Bird_PlayRandomStandingAnimation_fc,
    &Alllevels_Bird_ConfigureBoidFlocking_fc,
    &Alllevels_Bird_Land_fc,
};
enum {
    VSlot_WaitThenChooseNextBehavior = 2,
    VSlot_DieAndLand = 3,
    VSlot_FallWhenShotDown = 4,
    VSlot_FlyToNewPosition = 5
};
static const STATECONTROLLER *const Alllevels_Bird_virtual_states[] = { &Alllevels_Bird_LandedState };
#ifndef ALLLEVELS_BASEBOID_ANIM_HELPERS_IN_BASEBOID
const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_fc = { Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone, sizeof(Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc = { Alllevels_Baseboid_PlayPrimaryAnimationSegment, sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc = { Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone, sizeof(Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame), 0, 0 };
#ifndef ALLLEVELS_BASEBOID_SECONDARY_CLIP_IN_MODULE_SUPPORT
const FUNCTIONCONTROLLER Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc = { Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone, sizeof(Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame), 0, 0 };
#endif
#endif
const FUNCTIONCONTROLLER Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc = { Alllevels_Bird_ActivateListedObjectsAtOwnPosition, sizeof(Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame), SC_LOCALS_SIZE(Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame, nr), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_AddDestinationToList_fc = { Alllevels_Bird_AddDestinationToList, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_ShotDownFallState_enter_fc = { Alllevels_Bird_ShotDownFallState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_ShotDownFallState_run_fc = { Alllevels_Bird_ShotDownFallState_run, sizeof(Alllevels_Bird_ShotDownFallState_run_Frame), SC_LOCALS_SIZE(Alllevels_Bird_ShotDownFallState_run_Frame, deadline), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_CruiseFlightState_enter_fc = { Alllevels_Bird_CruiseFlightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_CruiseFlightState_destroy_fc = { Alllevels_Bird_CruiseFlightState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_CruiseFlightState_run_fc = { Alllevels_Bird_CruiseFlightState_run, sizeof(Alllevels_Bird_CruiseFlightState_run_Frame), SC_LOCALS_SIZE(Alllevels_Bird_CruiseFlightState_run_Frame, nextChance), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FlockingFlightState_enter_fc = { Alllevels_Bird_FlockingFlightState_enter, sizeof(Alllevels_Bird_FlockingFlightState_enter_Frame), SC_LOCALS_SIZE(Alllevels_Bird_FlockingFlightState_enter_Frame, randomDirection), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FlockingFlightState_run_fc = { Alllevels_Bird_FlockingFlightState_run, sizeof(Alllevels_Bird_FlockingFlightState_run_Frame), SC_LOCALS_SIZE(Alllevels_Bird_FlockingFlightState_run_Frame, selectionRoll), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_DescendingApproachState_enter_fc = { Alllevels_Bird_DescendingApproachState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_DescendingApproachState_run_fc = { Alllevels_Bird_DescendingApproachState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToLandingSpotState_enter_fc = { Alllevels_Bird_FlyToLandingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToLandingSpotState_run_fc = { Alllevels_Bird_FlyToLandingSpotState_run, sizeof(Alllevels_Bird_FlyToLandingSpotState_run_Frame), SC_LOCALS_SIZE(Alllevels_Bird_FlyToLandingSpotState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_StartFlyingState_run_fc = { Alllevels_Bird_StartFlyingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToPositionState_enter_fc = { Alllevels_Bird_FlyToPositionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToPositionState_destroy_fc = { Alllevels_Bird_FlyToPositionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToPositionState_run_fc = { Alllevels_Bird_FlyToPositionState_run, sizeof(Alllevels_Bird_FlyToPositionState_run_Frame), SC_LOCALS_SIZE(Alllevels_Bird_FlyToPositionState_run_Frame, distbetweenobjectandpos), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_WatchForPlayerState_run_fc = { Alllevels_Bird_WatchForPlayerState_run, sizeof(Alllevels_Bird_WatchForPlayerState_run_Frame), SC_LOCALS_SIZE(Alllevels_Bird_WatchForPlayerState_run_Frame, distancetoobject), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_WaitThenChooseNextBehavior_fc = { Alllevels_Bird_WaitThenChooseNextBehavior, sizeof(Alllevels_Bird_WaitThenChooseNextBehavior_Frame), SC_LOCALS_SIZE(Alllevels_Bird_WaitThenChooseNextBehavior_Frame, destinationRoll), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_root_enter_fc = { Alllevels_Bird_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_DieAndLandState_run_fc = { Alllevels_Bird_DieAndLandState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_LandedState_enter_fc = { Alllevels_Bird_LandedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_LandedWatchState_enter_fc = { Alllevels_Bird_LandedWatchState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_LandedWatchState_destroy_fc = { Alllevels_Bird_LandedWatchState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_LandedWatchState_run_fc = { Alllevels_Bird_LandedWatchState_run, sizeof(Alllevels_Bird_LandedWatchState_run_Frame), SC_LOCALS_SIZE(Alllevels_Bird_LandedWatchState_run_Frame, selectionRoll), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_StandingIdleState_enter_fc = { Alllevels_Bird_StandingIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_StandingIdleState_run_fc = { Alllevels_Bird_StandingIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_LandedState_run_fc = { Alllevels_Bird_LandedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_PlaySecondSound_fc = { Alllevels_Bird_PlaySecondSound, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_PlayProximitySound_fc = { Alllevels_Bird_PlayProximitySound, sizeof(Alllevels_Bird_PlayProximitySound_Frame), SC_LOCALS_SIZE(Alllevels_Bird_PlayProximitySound_Frame, distancetoobject), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_root_run_fc = { Alllevels_Bird_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_ConfigureBoidFlockingWithClip_fc = { Alllevels_Bird_ConfigureBoidFlockingWithClip, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_PlayRandomStandingAnimation_fc = { Alllevels_Bird_PlayRandomStandingAnimation, sizeof(Alllevels_Bird_PlayRandomStandingAnimation_Frame), SC_LOCALS_SIZE(Alllevels_Bird_PlayRandomStandingAnimation_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_PeckAtGroundRandomly_fc = { Alllevels_Bird_PeckAtGroundRandomly, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_StopSound_fc = { Alllevels_Bird_StopSound, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FallWhenShotDown_fc = { Alllevels_Bird_FallWhenShotDown, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_Land_fc = { Alllevels_Bird_Land, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_DieAndLand_fc = { Alllevels_Bird_DieAndLand, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_FlyToNewPosition_fc = { Alllevels_Bird_FlyToNewPosition, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Bird_ConfigureBoidFlocking_fc = { Alllevels_Bird_ConfigureBoidFlocking, sizeof(LocalVarEntry), 0, 0 };
static unsigned short Alllevels_Bird_root_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(Alllevels_Bird_Variables, watchThread), SC_MEMBER_END(Alllevels_Bird_Variables, watchThread), FIXUP_END };
const STATECONTROLLER Alllevels_Bird_root = { &Alllevels_Bird_root_run_fc, &Alllevels_Bird_root_enter_fc, 0, 0, Alllevels_Bird_functions, 1, 2, &Alllevels_Baseboid_root, Alllevels_Bird_root_strings };
const STATECONTROLLER Alllevels_Bird_ShotDownFallState = { &Alllevels_Bird_ShotDownFallState_run_fc, &Alllevels_Bird_ShotDownFallState_enter_fc, 0, Alllevels_Bird_ShotDownFallState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_StartFlyingState, 0 };
const STATECONTROLLER Alllevels_Bird_CruiseFlightState = { &Alllevels_Bird_CruiseFlightState_run_fc, &Alllevels_Bird_CruiseFlightState_enter_fc, &Alllevels_Bird_CruiseFlightState_destroy_fc, Alllevels_Bird_CruiseFlightState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_StartFlyingState, 0 };
const STATECONTROLLER Alllevels_Bird_FlockingFlightState = { &Alllevels_Bird_FlockingFlightState_run_fc, &Alllevels_Bird_FlockingFlightState_enter_fc, 0, Alllevels_Bird_CruiseFlightState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_StartFlyingState, 0 };
const STATECONTROLLER Alllevels_Bird_DescendingApproachState = { &Alllevels_Bird_DescendingApproachState_run_fc, &Alllevels_Bird_DescendingApproachState_enter_fc, 0, Alllevels_Bird_CruiseFlightState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_StartFlyingState, 0 };
const STATECONTROLLER Alllevels_Bird_FlyToLandingSpotState = { &Alllevels_Bird_FlyToLandingSpotState_run_fc, &Alllevels_Bird_FlyToLandingSpotState_enter_fc, 0, Alllevels_Bird_CruiseFlightState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_StartFlyingState, 0 };
const STATECONTROLLER Alllevels_Bird_StartFlyingState = { &Alllevels_Bird_StartFlyingState_run_fc, 0, 0, Alllevels_Bird_CruiseFlightState_messages, Alllevels_Bird_functions, 2, 2, &Alllevels_Bird_root, 0 };
const STATECONTROLLER Alllevels_Bird_FlyToPositionState = { &Alllevels_Bird_FlyToPositionState_run_fc, &Alllevels_Bird_FlyToPositionState_enter_fc, &Alllevels_Bird_FlyToPositionState_destroy_fc, Alllevels_Bird_CruiseFlightState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_StartFlyingState, 0 };
const STATECONTROLLER Alllevels_Bird_WatchForPlayerState = { &Alllevels_Bird_WatchForPlayerState_run_fc, 0, 0, Alllevels_Bird_WatchForPlayerState_messages, Alllevels_Bird_functions, 2, 2, &Alllevels_Bird_root, 0 };
const STATECONTROLLER Alllevels_Bird_DieAndLandState = { &Alllevels_Bird_DieAndLandState_run_fc, 0, 0, Alllevels_Bird_DieAndLandState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_LandedState, 0 };
const STATECONTROLLER Alllevels_Bird_LandedWatchState = { &Alllevels_Bird_LandedWatchState_run_fc, &Alllevels_Bird_LandedWatchState_enter_fc, &Alllevels_Bird_LandedWatchState_destroy_fc, Alllevels_Bird_LandedWatchState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_LandedState, 0 };
const STATECONTROLLER Alllevels_Bird_StandingIdleState = { &Alllevels_Bird_StandingIdleState_run_fc, &Alllevels_Bird_StandingIdleState_enter_fc, 0, Alllevels_Bird_StandingIdleState_messages, Alllevels_Bird_functions, 3, 2, &Alllevels_Bird_LandedState, 0 };
const STATECONTROLLER Alllevels_Bird_LandedState = { &Alllevels_Bird_LandedState_run_fc, &Alllevels_Bird_LandedState_enter_fc, 0, Alllevels_Bird_LandedState_messages, Alllevels_Bird_functions, 2, 2, &Alllevels_Bird_root, 0 };
static const SCRIPTIMPORT Alllevels_Bird_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_FLOAT, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS Alllevels_Bird_statics[] = { { SGST_END, 0, 0 } };

const SCRIPTCREATOR __ob_script_Alllevels_Bird = {
    "Alllevels_Bird",
    sizeof(Alllevels_Bird_Variables),
    sizeof(Alllevels_Bird_StateVariables),
    &Alllevels_Bird_root,
    &__ob_script_Alllevels_Baseboid,
    Alllevels_Bird_virtual_states,
    0,
    Alllevels_Bird_Initialize,
    Alllevels_Bird_statics,
    Alllevels_Bird_Imports,
    Alllevels_Bird_StaticImports,
    Alllevels_Bird_UnpackResources,
    Alllevels_Bird_UnpackStaticResources,
    Alllevels_Bird_properties
};



#ifndef ALLLEVELS_BASEBOID_ANIM_HELPERS_IN_BASEBOID
f32 Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *frame;
    const volatile Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *vframe;
    s32 playbackId;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *)pFrame;
    vframe = (const volatile Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playaniminterpolated(pSS->m_rThis, vframe->clip, &frame->position, &frame->direction, vframe->landingTime, vframe->start, vframe->end, vframe->speed, vframe->playbackMode);
        pScriptVariables->secondaryAnimId = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->boidFlags & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Baseboid_PlayPrimaryAnimationSegment(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->primaryAnimId = 0;
        pScriptVariables->primaryAnimPlaying = 0;
        pScriptVariables->primaryAnimId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, playback->clip, playback->playbackMode, playback->from, playback->to, playback->speed);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame *playback;
    s32 playbackId;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    playback = (const volatile Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, playback->clip, playback->playbackMode, playback->from, playback->to, playback->speed);
        pScriptVariables->secondaryAnimId = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->boidFlags & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
        }
    }
    return __ob_rt_return(pSS);
}

#ifndef ALLLEVELS_BASEBOID_SECONDARY_CLIP_IN_MODULE_SUPPORT
f32 Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame *vframe;
    s32 playbackId;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, vframe->clip, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
        pScriptVariables->secondaryAnimId = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->boidFlags & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}
#endif
#endif

f32 Alllevels_Bird_ActivateListedObjectsAtOwnPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame *frame;
    const volatile Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame *vframe;
    s16 nr2;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame *)pFrame;
    vframe = (const volatile Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nr = 0;
        for (;;) {
        case 2:
        case 5:
            nr2 = (s16)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(pScriptVariables->activationList)) {
                break;
            }
            ScriptImports.Zgeom__Getposition((v3 *)&frame->x, pSS->m_rThis);
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->activationList, (s32)(s16)vframe->nr);
            ScriptImports.Zgeom__Setposition(vframe->ref, vframe->x, vframe->y, vframe->z);
            SF.SendCommand(ScriptImports.Zlist__Getref(pScriptVariables->activationList, (s32)(s16)vframe->nr), MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
        break;
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_AddDestinationToList(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 destination;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        destination = pScriptVariables->destination;
        if (destination != 0 && ScriptImports.Scene__Isbox(destination) == 0) {
            if (ScriptImports.Zlist__Contains(pScriptVariables->destinations, pScriptVariables->destination) == 0) {
                ScriptImports.Zlist__Add(pScriptVariables->destinations, pScriptVariables->destination);
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_ShotDownFallState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Bird_ShotDownFallState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->stateFlags &= 0xFE;
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Bird_ShotDownFallState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Bird_ShotDownFallState_on_groundhit(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Bird_ShotDownFallState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
    pStateVariables->hitGround = 1;
    ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
    ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
}

void Alllevels_Bird_ShotDownFallState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Bird_CruiseFlightState_messages(pSS, msg, pData);
}

void Alllevels_Bird_ShotDownFallState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Bird_ShotDownFallState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_groundhit:
        Alllevels_Bird_ShotDownFallState_on_groundhit(pSS, msg, pData);
        return;
    }
    Alllevels_Bird_ShotDownFallState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame Alllevels_Bird_ActivateListedObjectsAtOwnPosition;
    Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame Alllevels_Baseboid_PlayPrimaryAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Bird_ShotDownFallState_run_Children;

f32 Alllevels_Bird_ShotDownFallState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 minimumFallSpeed;
    typedef struct {
        u8 grounded : 1;
        u8 : 7;
    } FallingState;
    const FallingState *state;
    Alllevels_Bird_ShotDownFallState_run_Frame *birdFrame;
    Alllevels_Bird_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    birdFrame = (Alllevels_Bird_ShotDownFallState_run_Frame *)pFrame;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Bird_ShotDownFallState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_ShotDownFallState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        minimumFallSpeed = 10.0f;
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 0);
        ScriptImports.Zhm3Boid__Die(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enablefallbehavior(pSS->m_rThis, 0.0f, -982.0f, 0.0f, 1);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 982.0f);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, minimumFallSpeed, 650.0f);
        birdFrame->deadline = ScriptImports.Engine__Gettime() + minimumFallSpeed;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback =
            (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)pFrame->m_pNextVariables;
        playback->clip = variables->dieTumbleAnim;
        playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        playback->from = 0.0f;
        playback->to = -1.0f;
        playback->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (!(state->grounded || birdFrame->deadline <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        } else {
        case 8:
            ScriptImports.Zhm3Boid__Disableboid(pSS->m_rThis);
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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
typedef union {
    Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame Alllevels_Baseboid_PlayPrimaryAnimationSegment;
    Alllevels_Bird_PlayProximitySound_Frame Alllevels_Bird_PlayProximitySound;
} Alllevels_Bird_CruiseFlightState_enter_Children;

f32 Alllevels_Bird_CruiseFlightState_enter(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 upwardForce;
    Alllevels_Bird_Variables *pScriptVariables;
    Alllevels_Bird_CruiseFlightState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Bird_CruiseFlightState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_CruiseFlightState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        upwardForce = 30.0f;
        pStateVariables->chance = 0.5f;
        ScriptImports.Zhm3Boid__Applyconstantforce(pSS->m_rThis, 0.0f, upwardForce, 0.0f, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 150.0f, pScriptVariables->maximumSpeed + (ScriptImports.Engine__Random() * upwardForce));
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, pScriptVariables->maximumForce + (ScriptImports.Engine__Random() * 50.0f));
        next = pFrame->m_pNextVariables;
        {
            volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback = (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)next;
            playback->clip = pScriptVariables->cruiseClip;
            playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            playback->from = 0.0f;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Bird_PlayProximitySound_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_CruiseFlightState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_StopSound_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_CruiseFlightState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Bird_CruiseFlightState_run_Frame *frame;
    const volatile Alllevels_Bird_CruiseFlightState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 inputSize;
    Alllevels_Bird_CruiseFlightState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Bird_CruiseFlightState_run_Frame *)pFrame;
    vframe = (const volatile Alllevels_Bird_CruiseFlightState_run_Frame *)pFrame;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WaitThenChooseNextBehavior)->m_lInputSize;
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
        ((Alllevels_Bird_WaitThenChooseNextBehavior_Frame *)pFrame->m_pNextVariables)->chance = pStateVariables->chance;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_WaitThenChooseNextBehavior));
        return SC_CONTINUE;
    case 2:
        frame->nextChance = ((volatile Alllevels_Bird_WaitThenChooseNextBehavior_Frame *)pFrame->m_pNextVariables)->nextChance;
        pStateVariables->chance = vframe->nextChance;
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

f32 Alllevels_Bird_FlockingFlightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Bird_FlockingFlightState_enter_Frame *frame;
    const volatile Alllevels_Bird_FlockingFlightState_enter_Frame *vframe;
    u32 positionObject2;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Bird_FlockingFlightState_enter_Frame *)pFrame;
    vframe = (const volatile Alllevels_Bird_FlockingFlightState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, pScriptVariables->minimumSpeed, pScriptVariables->maximumSpeed);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, pScriptVariables->maximumForce);
        positionObject2 = pScriptVariables->positionObject;
        if (positionObject2 != 0) {
            ScriptImports.Zhm3Boid__Enablestayinbox(pSS->m_rThis, positionObject2, 1);
        }
        frame->randomDirection = (f32)((2.0f * ScriptImports.Engine__Random()) - 1.0f);
        ScriptImports.Zhm3Boid__Enablewander2D(pSS->m_rThis, 0.1f, 40.0f, vframe->randomDirection * 30.0f, 100.0f, 1);
        ScriptImports.Zhm3Boid__Enablebanking(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 1);
        if (pScriptVariables->options & 1) {
            ScriptImports.Zhm3Boid__Enablecohesion(pSS->m_rThis, 1);
            ScriptImports.Zhm3Boid__Enableseparation(pSS->m_rThis, 80.0f, 1);
            ScriptImports.Zhm3Boid__Enableallignment(pSS->m_rThis, 1);
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_FlockingFlightState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile Alllevels_Bird_FlockingFlightState_run_Frame *flight = (volatile Alllevels_Bird_FlockingFlightState_run_Frame *)pFrame;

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
        flight->selectionRoll = ScriptImports.Engine__Random();
        if (flight->selectionRoll < 0.5f) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_CruiseFlightState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 2:;
        } else {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_DescendingApproachState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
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
f32 Alllevels_Bird_DescendingApproachState_enter(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Bird_Variables *pScriptVariables;
    Alllevels_Bird_DescendingApproachState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->chance = 0.5f;
        ScriptImports.Zhm3Boid__Applyconstantforce(pSS->m_rThis, 0.0f, -30.0f, 0.0f, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 150.0f, pScriptVariables->maximumSpeed);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, pScriptVariables->maximumForce);
        next = pFrame->m_pNextVariables;
        {
            volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback = (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)next;
            playback->clip = pScriptVariables->approachClip;
            playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            playback->from = 0.0f;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Bird_DescendingApproachState_run_Children;

f32 Alllevels_Bird_DescendingApproachState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    Alllevels_Bird_DescendingApproachState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Bird_DescendingApproachState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_DescendingApproachState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        timeoutSeconds = (2.0f * ScriptImports.Engine__Random()) + 2.0f;
        return timeoutSeconds;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Bird_PlaySecondSound_fc);
        return SC_CONTINUE;
    case 3:
        if (ScriptImports.Engine__Random() < pStateVariables->chance) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_CruiseFlightState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
        pStateVariables->chance = (f32)(pStateVariables->chance + 0.2f);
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

f32 Alllevels_Bird_FlyToLandingSpotState_enter(ScriptState *pSS) {
    typedef struct {
        union {
            u32 word;
            struct {
                u32 destinationIsBox : 1;
                u32 : 31;
            } bits;
        } destinationKind;
        v3 target;
    } BirdState;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    Alllevels_Bird_Variables *variables = pSS->m_pScriptVariables;
    BirdState *state = pSS->m_pStateVariables;
    v3 *target;
    REF list;
    REF destination;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        list = variables->destinations;
        if (list != 0) {
            destination = ScriptImports.Zlist__Getrndref(list);
            variables->destination = destination;
            state->destinationKind.bits.destinationIsBox = ScriptImports.Scene__Isbox(destination);
            if (state->destinationKind.bits.destinationIsBox) {
                ScriptImports.Scene__Getposinbox(&variables->position, variables->destination);
            } else {
                ScriptImports.Scene__Getobjectposition(&variables->position, variables->destination);
                ScriptImports.Zlist__Remove(variables->destinations, variables->destination);
            }
        }
        target = &state->target;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        ScriptImports.Math__Vcpy(target, &variables->position);
        state->target.y += 50.0f;
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, target, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, variables->minimumSpeed, variables->maximumSpeed);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, variables->maximumForce);
        ScriptImports.Zhm3Boid__Enablebanking(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}
f32 Alllevels_Bird_FlyToLandingSpotState_run(ScriptState *pSS) {
    typedef struct {
        u32 destinationIsBox : 1;
        u32 : 31;
        v3 target;
        v3 facing;
    } BirdState;
    typedef struct {
        LocalVarEntry header;
        volatile u8 aimAboveDestination : 1;
        u8 : 7;
        volatile f32 distance;
        volatile f32 angleToDestination;
        volatile f32 playerDistance;
        volatile REF destination;
        volatile REF player;
        v3 destinationDirection;
        v3 destinationPosition;
        v3 direction;
        v3 position;
    } ApproachFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end;
        f32 landingTime;
        f32 speed;
        f32 start;
        anim clip;
        v3 direction;
        v3 position;
    } LandingArguments;
    enum { PlayLanding = 1,
        LoopFlight = 5 };
    enum { PlayerTooCloseSlot = 5,
        LandingFinishedSlot = 8 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Bird_Variables *variables = pSS->m_pScriptVariables;
    BirdState *state = pSS->m_pStateVariables;
    ApproachFrame *frame = (ApproachFrame *)pFrame;
    const FUNCTIONCONTROLLER *const *virtualFunctions;
    LocalVarEntry *child;
    const v3 *position;
    v3 *facing;
    u16 frameSize = sizeof(LandingArguments);
    u16 requiredSize;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        virtualFunctions = pSS->m_pFunctionsVirtualTable;
        requiredSize = virtualFunctions[PlayerTooCloseSlot]->m_lInputSize;
        if (frameSize < requiredSize) {
            frameSize = requiredSize;
        }
        requiredSize = virtualFunctions[LandingFinishedSlot]->m_lInputSize;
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
        frame->aimAboveDestination = 1;
        frame->distance = ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, &variables->position);
        {
            volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *args = (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->cruiseClip;
            args->playbackMode = LoopFlight;
            args->from = 0.0f;
            args->to = -1.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 7:
check_distance:
        if (!(frame->distance <= 250.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.1f;
        } else {
        case 8:
            frame->player = Alllevels_Baseboid_savedHitman;
            frame->playerDistance = ScriptImports.Zgeom__Getdistancetopos(frame->player, &variables->position);
            if (frame->playerDistance < variables->playerAlarmDistance) {
                __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, PlayerTooCloseSlot));
                return SC_CONTINUE;
            }
        case 9:
            facing = &state->facing;
            ScriptImports.Zhm3Boid__Enablebanking(pSS->m_rThis, 0);
            ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 0);
            ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
            ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
            ScriptImports.Zhm3Boid__Getfacing(facing, pSS->m_rThis);
            state->facing.y = 0.0f;
            ScriptImports.Math__Vnorm(facing);
            if (state->destinationIsBox) {
                {
                    volatile Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *args = (volatile Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->flyFlapBeforeLandingAnim;
                    args->position = variables->position;
                    args->direction = state->facing;
                    args->landingTime = -1.0f;
                    args->start = 0.0f;
                    args->end = -1.0f;
                    args->speed = 2.0f;
                    args->playbackMode = PlayLanding;
                }
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_fc);
                return SC_CONTINUE;
            case 10:;
            } else {
                frame->destination = variables->destination;
                ScriptImports.Zgeom__Getposdir(frame->destination, &frame->destinationPosition, &frame->destinationDirection);
                ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->position, &frame->direction);
                frame->direction.y = 0.0f;
                frame->angleToDestination = ScriptImports.Zgeom__Getangletodir(frame->destination, &frame->direction);
                if (frame->angleToDestination < 0.0f) {
                    frame->angleToDestination = -frame->angleToDestination;
                }
                if (frame->angleToDestination < 90.0f) {
                    ScriptImports.Math__Vneg(&frame->destinationDirection);
                }
                {
                    volatile Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *args = (volatile Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->flyFlapBeforeLandingAnim;
                    args->position = variables->position;
                    args->direction = frame->destinationDirection;
                    args->landingTime = -1.0f;
                    args->start = 0.0f;
                    args->end = -1.0f;
                    args->speed = 1.0f;
                    args->playbackMode = PlayLanding;
                }
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_fc);
                return SC_CONTINUE;
            case 11:;
            }
            __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, LandingFinishedSlot));
            return SC_CONTINUE;
        }
    case 6:
        position = &variables->position;
        frame->distance = ScriptImports.Scene__Getdistbetweenobjectandpos(pSS->m_rThis, position);
        if (frame->aimAboveDestination && frame->distance < 400.0f) {
            frame->aimAboveDestination = 0;
            ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, position, 1);
            {
                volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *args = (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)pFrame->m_pNextVariables;
                args->clip = variables->approachClip;
                args->playbackMode = LoopFlight;
                args->from = 0.0f;
                args->to = -1.0f;
                args->speed = 1.0f;
            }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
            return SC_CONTINUE;
        }
        goto check_distance;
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
void Alllevels_Bird_CruiseFlightState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FallWhenShotDown)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 0xa, SC_VIRTUAL_FUNCTION(pSS, VSlot_FallWhenShotDown));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void Alllevels_Bird_CruiseFlightState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FallWhenShotDown)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        LocalVarEntry *allocated = SF.Alloc(frameSize);
        int allocationFailed = allocated == NULL;
        frame = allocated;
        if (allocationFailed) {
            ZDebugBreak();
        }
    }
    __ob_rt_call(pSS, frame, 0xb, SC_VIRTUAL_FUNCTION(pSS, VSlot_FallWhenShotDown));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void Alllevels_Bird_CruiseFlightState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actordamage:
        Alllevels_Bird_CruiseFlightState_on_actordamage(pSS, MSG_actordamage, pData);
        return;
    case MSG_actordead:
        Alllevels_Bird_CruiseFlightState_on_actordead(pSS, MSG_actordead, pData);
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

f32 Alllevels_Bird_StartFlyingState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_FlockingFlightState;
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

f32 Alllevels_Bird_FlyToPositionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Bird_PlayProximitySound_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_PlayProximitySound_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->options & 4) {
            ScriptImports.Scene__Getobjectposition(&pScriptVariables->seekPosition, pScriptVariables->positionObject);
        }
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enablebanking(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, pScriptVariables->minimumSpeed, pScriptVariables->maximumSpeed);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, pScriptVariables->maximumForce);
        ScriptImports.Zhm3Boid__Applyconstantforce(pSS->m_rThis, 0.0f, 50.0f, 0.0f, 1);
        ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &pScriptVariables->seekPosition, 1);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_PlayProximitySound_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_FlyToPositionState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_StopSound_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame Alllevels_Baseboid_PlayPrimaryAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Bird_FlyToPositionState_run_Children;

f32 Alllevels_Bird_FlyToPositionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    typedef struct {
        LocalVarEntry header;
        volatile f32 distance;
    } BirdFrame;
    typedef struct {
        u8 beforeClip[SC_MEMBER_OFFSET(Alllevels_Bird_Variables, cruiseClip)];
        anim approachClip;
        u8 beforeSeekPosition[SC_MEMBER_OFFSET(Alllevels_Bird_Variables, seekPosition) - SC_MEMBER_END(Alllevels_Bird_Variables, cruiseClip)];
        v3 seekPosition;
    } BirdVariables;
    BirdFrame *birdFrame;
    BirdVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    birdFrame = (BirdFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Bird_FlyToPositionState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_FlyToPositionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        birdFrame->distance = ScriptImports.Scene__Getdistbetweenobjectandpos(
            pSS->m_rThis, &variables->seekPosition);
        {
            volatile ScriptAnimationSegmentFrame *playback =
                (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            playback->clip = variables->approachClip;
            playback->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            playback->from = 0.0f;
            playback->to = -1.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 6:
        if (!(birdFrame->distance <= 200.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            birdFrame->distance = ScriptImports.Scene__Getdistbetweenobjectandpos(
                pSS->m_rThis, &variables->seekPosition);
            pFrame->m_lFunctionIndex = 6;
            return 0.5f;
        } else {
        case 7:
            ScriptImports.Zhm3Boid__Enableseekpos(pSS->m_rThis, &variables->seekPosition, 0);
            ScriptImports.Zhm3Boid__Applyconstantforce(pSS->m_rThis, 0.0f, 0.0f, 0.0f, 0);
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_FlockingFlightState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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
void Alllevels_Bird_WatchForPlayerState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Bird_WatchForPlayerState_on_killthread(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &TerminateState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void Alllevels_Bird_WatchForPlayerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_killthread:
        Alllevels_Bird_WatchForPlayerState_on_killthread(pSS, msg, pData);
        return;
    }
    Alllevels_Bird_WatchForPlayerState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Bird_WatchForPlayerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    typedef struct {
        LocalVarEntry header;
        f32 distance;
    } AlertFrame;
    const Alllevels_Bird_Variables *variables;
    AlertFrame *alert;
    REF bird;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    alert = (AlertFrame *)pFrame;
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
        alert->distance = ScriptImports.Zgeom__Getdistancetoobject(
            pSS->m_rThis, Alllevels_Baseboid_savedHitman);
        if (((const volatile AlertFrame *)alert)->distance < variables->playerAlarmDistance) {
            bird = pSS->m_rThis;
            SF.SendCommand(bird, MSG_stopcheckforhitmanthread, NULL, bird);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
        case 3:
            pFrame->m_lFunctionIndex = 4;
            return 0.1f;
        }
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
f32 Alllevels_Bird_WaitThenChooseNextBehavior(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 nextChance;
        volatile f32 chance;
        f32 destinationRoll;
    } IdleWaitFrame;
    enum { ChooseDestination = 1 << 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const Alllevels_Bird_Variables *variables = pSS->m_pScriptVariables;
    IdleWaitFrame *idle = (IdleWaitFrame *)pFrame;
    f32 waitTime;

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
        waitTime = 2.0f * ScriptImports.Engine__Random() + 3.0f;
        return waitTime;
    case 2:
        if (ScriptImports.Engine__Random() < idle->chance) {
            if (!(variables->options & ChooseDestination)) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_DescendingApproachState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            ((volatile IdleWaitFrame *)idle)->destinationRoll = ScriptImports.Engine__Random();
            if (((const volatile IdleWaitFrame *)idle)->destinationRoll < 0.9f) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_DescendingApproachState;
                __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                return SC_CONTINUE;
            } else {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_FlyToLandingSpotState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 3:
    case 4:
    case 5:
        idle->chance += 0.1f;
        idle->nextChance = idle->chance;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
f32 Alllevels_Bird_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    Alllevels_Bird_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->cruiseClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Fly_Flap");
        pScriptVariables->approachClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Fly_Glide");
        pScriptVariables->flyFlapBeforeLandingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Fly_Flap_BeforeLanding");
        pScriptVariables->landingClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/HeadShot");
        pScriptVariables->fallClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Die_01");
        pScriptVariables->dieTumbleAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Die_Tumble");
        pScriptVariables->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Run_Forward");
        pScriptVariables->standPeckingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand_Pecking");
        pScriptVariables->standRelaxedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand_Relaxed");
        pScriptVariables->standTenseAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Stand_Tense");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Walk_Forward");
        pScriptVariables->soundHandle = 0;
        pScriptVariables->hasDestinations = 1;
        pScriptVariables->usePositionObject = 1;
        pScriptVariables->initialClip = anim;
        pScriptVariables->playerAlarmDistance = 350.0f;
        pScriptVariables->watchThread = NULL;
        ScriptImports.Zhm3Boid__Setvisionrangeandangle(pSS->m_rThis, pScriptVariables->maximumSpeed * 1.5f, 270.0f);
        if (pScriptVariables->destinations == 0) {
            pScriptVariables->hasDestinations = 0;
        }
        if (pScriptVariables->landingClip == 0) {
            pScriptVariables->landingClip = pScriptVariables->fallClip;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Bird_Imports(ScriptState *pSS) {
    u8 importedValue;
    Alllevels_Bird_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Baseboid_Imports(pSS);
    SF.Input(&pScriptVariables->positionObject, sizeof(pScriptVariables->positionObject));
    SF.Input(&pScriptVariables->importedRef2C, sizeof(pScriptVariables->importedRef2C));
    SF.Input(&pScriptVariables->destinations, sizeof(pScriptVariables->destinations));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->enableFlocking = importedValue;
    SF.Input(&pScriptVariables->minimumSpeed, sizeof(pScriptVariables->minimumSpeed));
    SF.Input(&pScriptVariables->maximumSpeed, sizeof(pScriptVariables->maximumSpeed));
    SF.Input(&pScriptVariables->maximumForce, sizeof(pScriptVariables->maximumForce));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->watchForPlayer = importedValue;
    SF.Input(&pScriptVariables->secondSoundResource, sizeof(pScriptVariables->secondSoundResource));
    SF.Input(&pScriptVariables->soundResource, sizeof(pScriptVariables->soundResource));
    SF.Input(&pScriptVariables->importedInt34, sizeof(pScriptVariables->importedInt34));
    SF.Input(&pScriptVariables->activationList, sizeof(pScriptVariables->activationList));
}

void Alllevels_Bird_DieAndLandState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void Alllevels_Bird_DieAndLandState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Bird_LandedState_messages(pSS, msg, pData);
}

void Alllevels_Bird_DieAndLandState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        Alllevels_Bird_DieAndLandState_on_lnkanimend(pSS, msg, pData);
        return;
    }
    Alllevels_Bird_DieAndLandState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame Alllevels_Bird_ActivateListedObjectsAtOwnPosition;
    Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone;
    Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Bird_DieAndLandState_run_Children;

f32 Alllevels_Bird_DieAndLandState_run(ScriptState *pSS) {
    enum { PlayLandingClip = 1 };
    enum { PlayAnimation = 1,
        MirrorAnimation = 0x8000 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const Alllevels_Bird_Variables *variables;
    const Alllevels_Bird_DieAndLandState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Bird_DieAndLandState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_DieAndLandState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Die(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enablefallbehavior(pSS->m_rThis, 0.0f, -982.0f, 0.0f, 1);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 0.0f);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 0.0f, 0.0f);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_StopSound_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Bird_ActivateListedObjectsAtOwnPosition_fc);
        return SC_CONTINUE;
    case 3:
        if (state->animationMode == PlayLandingClip) {
            ((Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame->m_pNextVariables)->clip = variables->landingClip;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
            return SC_CONTINUE;
        case 4:;
        } else {
            if (0.5f < ScriptImports.Engine__Random()) {
                {
                    volatile Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame *args = (volatile Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->fallClip;
                    args->playbackMode = PlayAnimation;
                    args->from = 0.0f;
                    args->to = -1.0f;
                    args->speed = 1.0f;
                }
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc);
                return SC_CONTINUE;
            case 5:;
            } else {
                {
                    volatile Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame *args = (volatile Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame *)pFrame->m_pNextVariables;
                    args->clip = variables->fallClip;
                    args->playbackMode = PlayAnimation | MirrorAnimation;
                    args->from = 0.0f;
                    args->to = -1.0f;
                    args->speed = 1.0f;
                }
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_fc);
                return SC_CONTINUE;
            case 6:;
            }
        }
        ScriptImports.Zhm3Boid__Disableboid(pSS->m_rThis);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &TerminateState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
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
f32 Alllevels_Bird_LandedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_LandedWatchState_enter(ScriptState *pSS) {
    typedef struct {
        u8 beforeBehaviorOptions[0xC];
        u8 : 3;
        u8 watchForPlayer : 1;
        u8 : 4;
        u8 optionPadding[3];
        u8 beforeWatchThread[0x3C - 0x10];
        ScriptState *watchThread;
    } BirdVariables;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BirdVariables *variables = pSS->m_pScriptVariables;
    Alllevels_Bird_LandedWatchState_Variables *state = pSS->m_pStateVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        state->animationProbability = 0.0f;
        state->animationBias = 0.5f;
        if (variables->watchForPlayer) {
        case 2:
            SF.SetForkStateController(&Alllevels_Bird_WatchForPlayerState);
            pFrame->m_lFunctionIndex = 3;
            return SC_FORK;
        }
        break;
    case 3:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        variables->watchThread = SF.GetForkThread();
    }
    return __ob_rt_return(pSS);
}
f32 Alllevels_Bird_LandedWatchState_destroy(ScriptState *pSS) {
    ScriptState *messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    u32 self;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        messageData = NULL;
        SF.SendCommand(self, MSG_killthread, &messageData, self);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

void Alllevels_Bird_LandedWatchState_on_stopcheckforhitmanthread(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 lSize;
    LocalVarEntry *callFrame;
    u32 inputSize;

    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition)->m_lInputSize;
    lSize = sizeof(LocalVarEntry);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    callFrame = SF.Alloc(lSize);
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 3, &Alllevels_Bird_PlaySecondSound_fc);
    __ob_rt_call(pSS, callFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition));
    SF.Free(callFrame);
}

void Alllevels_Bird_LandedWatchState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_stopcheckforhitmanthread:
        Alllevels_Bird_LandedWatchState_on_stopcheckforhitmanthread(pSS, msg, pData);
        return;
    }
    Alllevels_Bird_LandedState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Bird_PlayRandomStandingAnimation_Frame Alllevels_Bird_PlayRandomStandingAnimation;
    LocalVarEntry Alllevels_Bird_ConfigureBoidFlocking;
    Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone;
} Alllevels_Bird_LandedWatchState_run_Children;

f32 Alllevels_Bird_LandedWatchState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 selectionRoll;
    } IdleFrame;
    typedef struct {
        LocalVarEntry header;
        anim clip;
    } PlaybackRequest;
    LocalVarEntry *pFrame;
    IdleFrame *frame;
    Alllevels_Bird_LandedWatchState_Variables *state;
    Alllevels_Bird_Variables *variables;
    f32 previousBias;
    u16 capacity = sizeof(Alllevels_Bird_LandedWatchState_run_Children);
    u16 required;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    frame = (IdleFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        required = SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition)->m_lInputSize;
        if (capacity < required) {
            capacity = required;
        }
        pFrame->m_pNextVariables = SF.Alloc(capacity);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = capacity;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        previousBias = state->animationBias;
        if (previousBias < 0.0f) {
            state->animationBias = 0.0f;
        } else if (1.0f < previousBias) {
            state->animationBias = 1.0f;
        }
        frame->selectionRoll = ScriptImports.Engine__Random() + state->animationBias;
        if (frame->selectionRoll < 0.95f) {
            if (frame->selectionRoll < 0.5f) {
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_PlayRandomStandingAnimation_fc);
                return SC_CONTINUE;
            case 2:
                state->animationBias += 0.1f;
            } else {
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Bird_ConfigureBoidFlocking_fc);
                return SC_CONTINUE;
            case 3:
                state->animationBias -= 0.1f;
            }
        } else {
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Bird_ConfigureBoidFlockingWithClip_fc);
            return SC_CONTINUE;
        case 4:
            state->animationBias -= 0.1f;
        }
        if (ScriptImports.Engine__Random() < state->animationProbability) {
            ((PlaybackRequest *)pFrame->m_pNextVariables)->clip = variables->clip;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
            return SC_CONTINUE;
        }
    case 6:
        state->animationProbability += 0.05f;
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case 5:
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}
void Alllevels_Bird_LandedState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *damage = pData;
    Alllevels_Bird_LandedState_Variables *state = pSS->m_pStateVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_DieAndLand)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    state->hitLink = damage->ihitlink;
    __ob_rt_call(pSS, frame, 0xA, SC_VIRTUAL_FUNCTION(pSS, VSlot_DieAndLand));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void Alllevels_Bird_LandedState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Bird_LandedState_Variables *state = pSS->m_pStateVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_DieAndLand)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    state->hitLink = 1;
    __ob_rt_call(pSS, frame, 0xB, SC_VIRTUAL_FUNCTION(pSS, VSlot_DieAndLand));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void Alllevels_Bird_LandedState_on_scarysound(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 lSize;
    LocalVarEntry *callFrame;
    u32 inputSize;

    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition)->m_lInputSize;
    lSize = sizeof(LocalVarEntry);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    callFrame = SF.Alloc(lSize);
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 8, &Alllevels_Bird_PlaySecondSound_fc);
    __ob_rt_call(pSS, callFrame, 9, SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition));
    SF.Free(callFrame);
}

f32 Alllevels_Bird_StandingIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Bird_Variables *pScriptVariables;
    Alllevels_Bird_StandingIdleState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->animationProbability = 0;
        if (!(pScriptVariables->options & 8)) {
            break;
        }
    case 2:
        SF.SetForkStateController(&Alllevels_Bird_WatchForPlayerState);
        pFrame->m_lFunctionIndex = 3;
        return SC_FORK;
    case 3:
        if (SF.GetForkThread() == NULL) {
            pFrame->m_lFunctionIndex = 2;
            return SC_YIELD;
        }
        pScriptVariables->watchThread = SF.GetForkThread();
    }
    return __ob_rt_return(pSS);
}

void Alllevels_Bird_StandingIdleState_on_stopcheckforhitmanthread(ScriptState *pSS, ZMSG msg, void *pData) {
    u32 lSize;
    LocalVarEntry *callFrame;
    u32 inputSize;

    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition)->m_lInputSize;
    lSize = sizeof(LocalVarEntry);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    callFrame = SF.Alloc(lSize);
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 4, &Alllevels_Bird_PlaySecondSound_fc);
    __ob_rt_call(pSS, callFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition));
    SF.Free(callFrame);
}

void Alllevels_Bird_StandingIdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_stopcheckforhitmanthread:
        Alllevels_Bird_StandingIdleState_on_stopcheckforhitmanthread(pSS, msg, pData);
        return;
    }
    Alllevels_Bird_LandedState_messages(pSS, msg, pData);
    bHandled = 0;
}

f32 Alllevels_Bird_StandingIdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u16 frameSize = sizeof(Alllevels_Bird_PlayRandomStandingAnimation_Frame);
    u16 requiredSize;
    Alllevels_Bird_StandingIdleState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_FlyToNewPosition)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_PlayRandomStandingAnimation_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Engine__Random();
    case 3:
        state->animationProbability += 0.05f;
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
void Alllevels_Bird_LandedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_scarysound:
        Alllevels_Bird_LandedState_on_scarysound(pSS, msg, pData);
        return;
    case MSG_actordead:
        Alllevels_Bird_LandedState_on_actordead(pSS, msg, pData);
        return;
    case MSG_actordamage:
        Alllevels_Bird_LandedState_on_actordamage(pSS, msg, pData);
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

f32 Alllevels_Bird_LandedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const Alllevels_Bird_Variables *variables;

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
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
        if (ScriptImports.Scene__Isbox(variables->destination)) {
            ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        }
        ScriptImports.Zhm3Boid__Enablebanking(pSS->m_rThis, 0);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 0.0f, 0.0f);
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        if (ScriptImports.Scene__Isbox(variables->destination)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_LandedWatchState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 2:;
        } else {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_StandingIdleState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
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
f32 Alllevels_Bird_PlaySecondSound(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Audio__Playsound3D(pScriptVariables->secondSoundResource, pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_PlayProximitySound(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Bird_PlayProximitySound_Frame *frame;
    const volatile Alllevels_Bird_PlayProximitySound_Frame *vframe;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Bird_PlayProximitySound_Frame *)pFrame;
    vframe = (const volatile Alllevels_Bird_PlayProximitySound_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Baseboid_savedHitman);
        if (vframe->distancetoobject < 3000.0f && pScriptVariables->soundHandle == 0) {
            pScriptVariables->soundHandle = ScriptImports.Audio__Playsound3D(pScriptVariables->soundResource, pSS->m_rThis);
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Bird_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_StartFlyingState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 Alllevels_Bird_ConfigureBoidFlockingWithClip(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 separationDistance;
    f32 playbackSpeed;
    f32 timeoutSeconds;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        playbackSpeed = 1.0f;
        separationDistance = 50.0f;
        ScriptImports.Zhm3Boid__Setforceconstraint(pSS->m_rThis, playbackSpeed, 0.0f, playbackSpeed);
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enableseparation(pSS->m_rThis, separationDistance, 1);
        ScriptImports.Zhm3Boid__Enablewander2D(pSS->m_rThis, 0.3f, separationDistance, 0.0f, 75.0f, 1);
        ScriptImports.Zhm3Boid__Enablestayinbox(pSS->m_rThis, pScriptVariables->destination, 1);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 100.0f);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 40.0f, 120.0f);
        ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        next = pFrame->m_pNextVariables;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback = (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)next;
            playback->clip = pScriptVariables->clip;
            playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            playback->from = 0.0f;
            playback->to = -1.0f;
            playback->speed = playbackSpeed;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        timeoutSeconds = (ScriptImports.Engine__Random() * 4.0f) + 1.0f;
        return timeoutSeconds;
    case 3:
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 0.0f, 0.0f);
        ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 0);
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Bird_StaticImports(ScriptState *pSS) {
}

void Alllevels_Bird_Initialize(void) {
}

f32 Alllevels_Bird_PlayRandomStandingAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Bird_PlayRandomStandingAnimation_Frame *frame;
    const volatile Alllevels_Bird_PlayRandomStandingAnimation_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Bird_PlayRandomStandingAnimation_Frame *)pFrame;
    vframe = (const volatile Alllevels_Bird_PlayRandomStandingAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->randomValue = ScriptImports.Engine__Random();
        if (vframe->randomValue < 0.5f) {
            animationClip = pScriptVariables->standPeckingAnim;
            ((Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame->m_pNextVariables)->clip = animationClip;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
            return SC_CONTINUE;
        }
        animationClip = pScriptVariables->standRelaxedAnim;
        ((Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame->m_pNextVariables)->clip = animationClip;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_PeckAtGroundRandomly(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if (0.8f <= ScriptImports.Engine__Random()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->standPeckingAnim;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_StopSound(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    s32 soundHandle2;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        soundHandle2 = pScriptVariables->soundHandle;
        if (soundHandle2 != 0) {
            ScriptImports.Audio__Stopsound(soundHandle2);
            pScriptVariables->soundHandle = 0;
        }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_FallWhenShotDown(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_ShotDownFallState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Bird_Land(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_LandedState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Bird_DieAndLand_Children;

f32 Alllevels_Bird_DieAndLand(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Bird_DieAndLand_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_DieAndLand_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_AddDestinationToList_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_DieAndLandState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} Alllevels_Bird_FlyToNewPosition_Children;

f32 Alllevels_Bird_FlyToNewPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Bird_FlyToNewPosition_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Bird_FlyToNewPosition_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Bird_AddDestinationToList_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Bird_FlyToPositionState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void Alllevels_Bird_UnpackResources(ScriptState *pSS) {
}

void Alllevels_Bird_UnpackStaticResources(ScriptState *pSS) {
}

f32 Alllevels_Bird_ConfigureBoidFlocking(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 separationDistance;
    f32 playbackSpeed;
    f32 timeoutSeconds;
    Alllevels_Bird_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        playbackSpeed = 1.0f;
        separationDistance = 50.0f;
        ScriptImports.Zhm3Boid__Setforceconstraint(pSS->m_rThis, playbackSpeed, 0.0f, playbackSpeed);
        ScriptImports.Zhm3Boid__Resetspeed(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Enableseparation(pSS->m_rThis, separationDistance, 1);
        ScriptImports.Zhm3Boid__Enablewander2D(pSS->m_rThis, 0.3f, separationDistance, 0.0f, 75.0f, 1);
        ScriptImports.Zhm3Boid__Enablestayinbox(pSS->m_rThis, pScriptVariables->destination, 1);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 1);
        ScriptImports.Zhm3Boid__Setminmaxforce(pSS->m_rThis, 0.0f, 100.0f);
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 40.0f, 60.0f);
        ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        next = pFrame->m_pNextVariables;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        {
            volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *playback = (volatile Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame *)next;
            playback->clip = pScriptVariables->initialClip;
            playback->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            playback->from = 0.0f;
            playback->to = -1.0f;
            playback->speed = playbackSpeed;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Baseboid_PlayPrimaryAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        timeoutSeconds = (ScriptImports.Engine__Random() * 4.0f) + 1.0f;
        return timeoutSeconds;
    case 3:
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Boid__Setminmaxspeed(pSS->m_rThis, 0.0f, 0.0f);
        ScriptImports.Zhm3Boid__Shootintoground(pSS->m_rThis);
        ScriptImports.Zhm3Boid__Updatelocalspace(pSS->m_rThis, 0);
        ScriptImports.Zhm3Boid__Disableallbehaviors(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
