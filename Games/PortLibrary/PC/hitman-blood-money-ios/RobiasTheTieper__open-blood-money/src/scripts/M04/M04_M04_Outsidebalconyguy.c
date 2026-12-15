#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

enum {
    AlienUseableTryReserveOffset = 0,
    AlienUseableUseObjectOffset = 0x18
};

#define M04_M04_OUTSIDEBALCONYGUY_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 balconyGuyFlags; \
        struct { \
            u8 reactedToPaper : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 waitStartTime; \
    const char *idleSpeechLines[3]; \
    anim reactionClip; \
    u8 unknown2A6[2]; \
    REF admissionPaper; \
    REF usePointObj; \
    REF balconySpot;

typedef struct {
    M04_M04_OUTSIDEBALCONYGUY_VARIABLES
} M04_M04_Outsidebalconyguy_Variables;
typedef char check_m04_m04_outsidebalconyguy_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidebalconyguy_Variables) == 0x2b4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M04_M04_Outsidebalconyguy_PlayIdleSpeech_Frame;
typedef char check_m04_m04_outsidebalconyguy_playidlespeech_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidebalconyguy_PlayIdleSpeech_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 idleResult;
    u8 unknown1C[4];
} M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_Frame;
typedef char check_m04_m04_outsidebalconyguy_idleonbalconystate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 reactionFlags;
    u8 unknown15[3];
    f32 roll;
} M04_M04_Outsidebalconyguy_ReactToHitmanState_run_Frame;
typedef char check_m04_m04_outsidebalconyguy_reacttohitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidebalconyguy_ReactToHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[7];
} M04_M04_Outsidebalconyguy_MoveToObjectState_run_Frame;
typedef char check_m04_m04_outsidebalconyguy_movetoobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidebalconyguy_MoveToObjectState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    f32 angleToHitman;
} M04_M04_Outsidebalconyguy_WatchHitmanState_run_Frame;
typedef char check_m04_m04_outsidebalconyguy_watchhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidebalconyguy_WatchHitmanState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_root_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_PlayIdleSpeech_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_IdleOnBalconyState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_IdleOnBalconyState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_fc;
const STATECONTROLLER M04_M04_Outsidebalconyguy_IdleOnBalconyState;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_ReactToHitmanState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_ReactToHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_ReactToHitmanState_run_fc;
const STATECONTROLLER M04_M04_Outsidebalconyguy_ReactToHitmanState;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_root_run_fc;
const STATECONTROLLER M04_M04_Outsidebalconyguy_root;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_MoveToObjectState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_MoveToObjectState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_MoveToObjectState_run_fc;
const STATECONTROLLER M04_M04_Outsidebalconyguy_MoveToObjectState;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_WatchHitmanState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_WatchHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_WatchHitmanState_run_fc;
const STATECONTROLLER M04_M04_Outsidebalconyguy_WatchHitmanState;
f32 M04_M04_Outsidebalconyguy_root_enter(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_root_destroy(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_Imports(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_PlayIdleSpeech(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Outsidebalconyguy_on_m04_hitmanpickedupadmissionpaper(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Outsidebalconyguy_IdleOnBalconyState_enter(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_IdleOnBalconyState_destroy(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_IdleOnBalconyState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Outsidebalconyguy_IdleOnBalconyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Outsidebalconyguy_IdleOnBalconyState_run(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Outsidebalconyguy_ReactToHitmanState_enter(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_ReactToHitmanState_destroy(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_ReactToHitmanState_run(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_root_run(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_StaticImports(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_Initialize(void);
f32 M04_M04_Outsidebalconyguy_MoveToObjectState_enter(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_MoveToObjectState_destroy(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_MoveToObjectState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Outsidebalconyguy_MoveToObjectState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Outsidebalconyguy_MoveToObjectState_run(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_UnpackResources(ScriptState *pSS);
void M04_M04_Outsidebalconyguy_UnpackStaticResources(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_WatchHitmanState_enter(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_WatchHitmanState_destroy(ScriptState *pSS);
f32 M04_M04_Outsidebalconyguy_WatchHitmanState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Outsidebalconyguy_functions[] = {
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
    &M04_M04_Outsidebalconyguy_PlayIdleSpeech_fc,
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
enum {
    VSlot_EnterIdle = 3,
    VSlot_CopyActorToReference = 50
};
static const STATECONTROLLER *const M04_M04_Outsidebalconyguy_virtual_states[] = {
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
    &M04_M04_Outsidebalconyguy_IdleOnBalconyState,
    &M04_M04_Outsidebalconyguy_ReactToHitmanState,
};
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_root_enter_fc = { M04_M04_Outsidebalconyguy_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_root_destroy_fc = { M04_M04_Outsidebalconyguy_root_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_PlayIdleSpeech_fc = { M04_M04_Outsidebalconyguy_PlayIdleSpeech, sizeof(M04_M04_Outsidebalconyguy_PlayIdleSpeech_Frame), SC_LOCALS_SIZE(M04_M04_Outsidebalconyguy_PlayIdleSpeech_Frame, roll), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_IdleOnBalconyState_enter_fc = { M04_M04_Outsidebalconyguy_IdleOnBalconyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_IdleOnBalconyState_destroy_fc = { M04_M04_Outsidebalconyguy_IdleOnBalconyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_fc = { M04_M04_Outsidebalconyguy_IdleOnBalconyState_run, sizeof(M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_Frame), SC_LOCALS_SIZE(M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_Frame, flags), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_ReactToHitmanState_enter_fc = { M04_M04_Outsidebalconyguy_ReactToHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_ReactToHitmanState_destroy_fc = { M04_M04_Outsidebalconyguy_ReactToHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_ReactToHitmanState_run_fc = { M04_M04_Outsidebalconyguy_ReactToHitmanState_run, sizeof(M04_M04_Outsidebalconyguy_ReactToHitmanState_run_Frame), SC_LOCALS_SIZE(M04_M04_Outsidebalconyguy_ReactToHitmanState_run_Frame, reactionFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_root_run_fc = { M04_M04_Outsidebalconyguy_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_MoveToObjectState_enter_fc = { M04_M04_Outsidebalconyguy_MoveToObjectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_MoveToObjectState_destroy_fc = { M04_M04_Outsidebalconyguy_MoveToObjectState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_MoveToObjectState_run_fc = { M04_M04_Outsidebalconyguy_MoveToObjectState_run, sizeof(M04_M04_Outsidebalconyguy_MoveToObjectState_run_Frame), SC_LOCALS_SIZE(M04_M04_Outsidebalconyguy_MoveToObjectState_run_Frame, flags), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_WatchHitmanState_enter_fc = { M04_M04_Outsidebalconyguy_WatchHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_WatchHitmanState_destroy_fc = { M04_M04_Outsidebalconyguy_WatchHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidebalconyguy_WatchHitmanState_run_fc = { M04_M04_Outsidebalconyguy_WatchHitmanState_run, sizeof(M04_M04_Outsidebalconyguy_WatchHitmanState_run_Frame), SC_LOCALS_SIZE(M04_M04_Outsidebalconyguy_WatchHitmanState_run_Frame, flags), 0 };
static unsigned short M04_M04_Outsidebalconyguy_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M04_M04_Outsidebalconyguy_Variables, idleSpeechLines), SC_MEMBER_END(M04_M04_Outsidebalconyguy_Variables, idleSpeechLines[2]), FIXUP_END };
const STATECONTROLLER M04_M04_Outsidebalconyguy_root = { &M04_M04_Outsidebalconyguy_root_run_fc, &M04_M04_Outsidebalconyguy_root_enter_fc, &M04_M04_Outsidebalconyguy_root_destroy_fc, 0, M04_M04_Outsidebalconyguy_functions, 1, 5, &Alllevels_Civilian_root, M04_M04_Outsidebalconyguy_root_strings };
const STATECONTROLLER M04_M04_Outsidebalconyguy_IdleOnBalconyState = { &M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_fc, &M04_M04_Outsidebalconyguy_IdleOnBalconyState_enter_fc, &M04_M04_Outsidebalconyguy_IdleOnBalconyState_destroy_fc, M04_M04_Outsidebalconyguy_IdleOnBalconyState_messages, M04_M04_Outsidebalconyguy_functions, 2, 5, &M04_M04_Outsidebalconyguy_root, 0 };
const STATECONTROLLER M04_M04_Outsidebalconyguy_ReactToHitmanState = { &M04_M04_Outsidebalconyguy_ReactToHitmanState_run_fc, &M04_M04_Outsidebalconyguy_ReactToHitmanState_enter_fc, &M04_M04_Outsidebalconyguy_ReactToHitmanState_destroy_fc, 0, M04_M04_Outsidebalconyguy_functions, 2, 5, &M04_M04_Outsidebalconyguy_root, 0 };
const STATECONTROLLER M04_M04_Outsidebalconyguy_MoveToObjectState = { &M04_M04_Outsidebalconyguy_MoveToObjectState_run_fc, &M04_M04_Outsidebalconyguy_MoveToObjectState_enter_fc, &M04_M04_Outsidebalconyguy_MoveToObjectState_destroy_fc, M04_M04_Outsidebalconyguy_MoveToObjectState_messages, M04_M04_Outsidebalconyguy_functions, 2, 5, &M04_M04_Outsidebalconyguy_root, 0 };
const STATECONTROLLER M04_M04_Outsidebalconyguy_WatchHitmanState = { &M04_M04_Outsidebalconyguy_WatchHitmanState_run_fc, &M04_M04_Outsidebalconyguy_WatchHitmanState_enter_fc, &M04_M04_Outsidebalconyguy_WatchHitmanState_destroy_fc, 0, M04_M04_Outsidebalconyguy_functions, 2, 5, &M04_M04_Outsidebalconyguy_root, 0 };
static const SCRIPTIMPORT M04_M04_Outsidebalconyguy_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Outsidebalconyguy_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    u32 useableScriptRef;
    u8 unknown4[56];
} M04_M04_Outsidebalconyguy_MoveToObjectState_Variables;
typedef char check_m04_m04_outsidebalconyguy_movetoobjectstate_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidebalconyguy_MoveToObjectState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M04_M04_Outsidebalconyguy_MoveToObjectState_Variables moveToObjectState;
    Alllevels_Civilian_StateVariables inherited;
} M04_M04_Outsidebalconyguy_StateVariables;

const SCRIPTCREATOR __ob_script_M04_M04_Outsidebalconyguy = {
    "M04_M04_Outsidebalconyguy",
    sizeof(M04_M04_Outsidebalconyguy_Variables),
    sizeof(M04_M04_Outsidebalconyguy_StateVariables),
    &M04_M04_Outsidebalconyguy_root,
    &__ob_script_Alllevels_Civilian,
    M04_M04_Outsidebalconyguy_virtual_states,
    M04_M04_Outsidebalconyguy_ProcessMessage,
    M04_M04_Outsidebalconyguy_Initialize,
    M04_M04_Outsidebalconyguy_statics,
    M04_M04_Outsidebalconyguy_Imports,
    M04_M04_Outsidebalconyguy_StaticImports,
    M04_M04_Outsidebalconyguy_UnpackResources,
    M04_M04_Outsidebalconyguy_UnpackStaticResources,
    M04_M04_Outsidebalconyguy_properties
};


f32 M04_M04_Outsidebalconyguy_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Outsidebalconyguy_Variables *pScriptVariables;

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
        pScriptVariables->idleSpeechLines[0] = "M04/Oneliners/WanderingManIdles/M04_WMI_01CPM";
        pScriptVariables->idleSpeechLines[1] = "M04/Oneliners/WanderingManIdles/M04_WMI_02CPM";
        pScriptVariables->idleSpeechLines[2] = "M04/Oneliners/WanderingManIdles/M04_WMI_03CPM";
        pScriptVariables->reactionClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Deny_Access_02");
        pScriptVariables->waitStartTime = 0.0f;
        pScriptVariables->reactedToPaper = 0;
        pScriptVariables->idleState = &M04_M04_Outsidebalconyguy_MoveToObjectState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidebalconyguy_root_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Outsidebalconyguy_Imports(ScriptState *pSS) {
    M04_M04_Outsidebalconyguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->usePointObj, sizeof(pScriptVariables->usePointObj));
    SF.Input(&pScriptVariables->balconySpot, sizeof(pScriptVariables->balconySpot));
    SF.Input(&pScriptVariables->admissionPaper, sizeof(pScriptVariables->admissionPaper));
}

f32 M04_M04_Outsidebalconyguy_PlayIdleSpeech(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } PatientIdleFrame;
    typedef char check_patient_idle_frame[(sizeof(void *) != 4 || sizeof(PatientIdleFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    PatientIdleFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    frame = (PatientIdleFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->roll = ScriptImports.Engine__Random();
        if (frame->roll < 0.5f) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M04/Oneliners/PatientIdles/M04_PI_04CPM");
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M04/Oneliners/PatientIdles/M04_PI_06CPM");
        }
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Outsidebalconyguy_on_other(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M04_M04_Outsidebalconyguy_on_m04_hitmanpickedupadmissionpaper(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *nextState;
    } StateArguments;
    typedef struct { REF admissionPaper; } AdmissionPaperMessage;
    const AdmissionPaperMessage *event = pData;
    M04_M04_Outsidebalconyguy_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->admissionPaper == variables->admissionPaper && ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) &&
        (variables->perception.level) < 4U) {
        if (!variables->reactedToPaper) {
            StateArguments *arguments = (StateArguments *)frame;
            variables->reactedToPaper = 1;
            arguments->nextState = &M04_M04_Outsidebalconyguy_ReactToHitmanState;
            __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

f32 M04_M04_Outsidebalconyguy_IdleOnBalconyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Outsidebalconyguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M04_M04_Outsidebalconyguy_IdleOnBalconyState;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidebalconyguy_IdleOnBalconyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Outsidebalconyguy_IdleOnBalconyState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->type == ePerceptionType_Sound_FootStep) {
        typedef struct {
            LocalVarEntry header;
            const STATECONTROLLER **enterStates;
            u16 enterCount;
            u16 exitCount;
            const STATECONTROLLER *nextState;
        } StateArguments;
        StateArguments *arguments = (StateArguments *)frame;
        arguments->nextState = &M04_M04_Outsidebalconyguy_WatchHitmanState;
        __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, u16, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = creator->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M04_M04_Outsidebalconyguy_IdleOnBalconyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M04_M04_Outsidebalconyguy_IdleOnBalconyState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_Children;

f32 M04_M04_Outsidebalconyguy_IdleOnBalconyState_run(ScriptState *pSS) {
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct BalconyGuyVars {
        u8 pad_000[SC_MEMBER_OFFSET(M04_M04_Outsidebalconyguy_Variables, idleState)];
        const STATECONTROLLER *nextState;
        uptr pad_02C[3];
        u8 pad_02CTail[SC_MEMBER_OFFSET(M04_M04_Outsidebalconyguy_Variables, waitStartTime) - SC_MEMBER_OFFSET(M04_M04_Outsidebalconyguy_Variables, alertLevel)];
        f32 waitStartTime;
        SC_POINTER_SLOT(s32) idleChoices[3];
        u8 pad_2A8[SC_MEMBER_OFFSET(M04_M04_Outsidebalconyguy_Variables, balconySpot) - SC_MEMBER_END(M04_M04_Outsidebalconyguy_Variables, idleSpeechLines)];
        REF balconySpot;
    };
    struct BalconyState1Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 idleResult;
        enum MoveResult moveResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 flag : 1;
        f32 tolerance;
        REF target;
    };
    struct WaitArgs {
        LocalVarEntry header;
        s32 duration;
    };
    struct IdleAnimArgs {
        LocalVarEntry header;
        s32 result;
        sptr choice;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BalconyGuyVars) == 0x2B4 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BalconyState1Frame) == 0x20 ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BalconyGuyVars *vars = (struct BalconyGuyVars *)pSS->m_pScriptVariables;
    M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_Frame *frame = (M04_M04_Outsidebalconyguy_IdleOnBalconyState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        move->target = vars->balconySpot;
        move->followUp = NULL;
        move->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((volatile struct BalconyState1Frame *)pFrame)->moveResult = ((enum MoveResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->target = vars->balconySpot;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    case 3:
        frame->flags = (frame->flags & 0xFEU) | (((volatile struct TurnArgs *)pFrame->m_pNextVariables)->result & 1U);
        if (vars->waitStartTime == 0.0f) {
            vars->waitStartTime = ScriptImports.Engine__Gettime();
        }
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile struct IdleAnimArgs *)pFrame->m_pNextVariables)->choice =
            vars->idleChoices[ScriptImports.Engine__Randomrange(0, 3)];
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 5:
        frame->idleResult = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    case 6:
    case 7:
    case 9:
        if (!(ScriptImports.Engine__Gettime() >= vars->waitStartTime + 20.0f)) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 10:
        vars->nextState = &M04_M04_Outsidebalconyguy_MoveToObjectState;
        vars->waitStartTime = 0.0f;
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

void M04_M04_Outsidebalconyguy_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m04_hitmanpickedupadmissionpaper:
        M04_M04_Outsidebalconyguy_on_m04_hitmanpickedupadmissionpaper(pSS, msg, pData);
        return;
    }
    M04_M04_Outsidebalconyguy_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M04_M04_Outsidebalconyguy_ReactToHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidebalconyguy_ReactToHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptSendPerceptionFrame SendPerception;
} M04_M04_Outsidebalconyguy_ReactToHitmanState_run_Children;

f32 M04_M04_Outsidebalconyguy_ReactToHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeReactionClip[SC_MEMBER_OFFSET(M04_M04_Outsidebalconyguy_Variables, reactionClip)];
        anim reactionClip;
        u8 afterReactionClip[sizeof(M04_M04_Outsidebalconyguy_Variables) - SC_MEMBER_OFFSET(M04_M04_Outsidebalconyguy_Variables, unknown2A6)];
    } BalconyGuyVariables;
    typedef char check_balcony_guy_layout[(sizeof(void *) != 4 || sizeof(BalconyGuyVariables) == 0x2B4) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 approached;
        f32 roll;
    } ReactionFrame;
    typedef struct {
        LocalVarEntry header;
        u8 result;
    } ChildResult;
    enum { ChildFrameSize = sizeof(M04_M04_Outsidebalconyguy_ReactToHitmanState_run_Children),
        Approached = 1,
        ChildSucceeded = 1,
        PlayOnce = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const volatile ReactionFrame *vframe = (const volatile ReactionFrame *)pFrame;
    const BalconyGuyVariables *variables = pSS->m_pScriptVariables;
    M04_M04_Outsidebalconyguy_ReactToHitmanState_run_Frame *frame = (M04_M04_Outsidebalconyguy_ReactToHitmanState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        ((volatile ReactionFrame *)pFrame)->approached = (frame->reactionFlags & ~Approached) |
            (((const volatile ChildResult *)pFrame->m_pNextVariables)->result & ChildSucceeded);
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.66f) {
            if (vframe->roll < 0.33f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male02/All_G_G_E_HMSI_M2_01G");
                ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->reactionClip;
                ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = PlayOnce;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male02/All_G_G_E_HMSI_M2_02G");
                ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->reactionClip;
                ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = PlayOnce;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male02/All_G_G_E_HMSI_M2_03G");
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->reactionClip;
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = PlayOnce;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    }
    case 3: {
        volatile ScriptPerceptionArguments *perception = (volatile ScriptPerceptionArguments *)pFrame->m_pNextVariables;
        perception->type = ePerceptionType_HitmanVisible;
        perception->level = eInterestlevel_Threatening;
        perception->source = Alllevels_Perceptionconverter_savedHitman;
        perception->info = ePerceptionInfo_HELPREQUEST;
        __ob_rt_call(pSS, pFrame, 4, &SendPerception_fc);
        return SC_CONTINUE;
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

f32 M04_M04_Outsidebalconyguy_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Outsidebalconyguy_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Outsidebalconyguy_MoveToObjectState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Outsidebalconyguy_StaticImports(ScriptState *pSS) {
}

void M04_M04_Outsidebalconyguy_Initialize(void) {
}

f32 M04_M04_Outsidebalconyguy_MoveToObjectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Outsidebalconyguy_Variables *pScriptVariables;
    M04_M04_Outsidebalconyguy_MoveToObjectState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->useableScriptRef = 0;
        pScriptVariables->idleState = &M04_M04_Outsidebalconyguy_MoveToObjectState;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidebalconyguy_MoveToObjectState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Outsidebalconyguy_MoveToObjectState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->type == ePerceptionType_Sound_FootStep) {
        typedef struct {
            LocalVarEntry header;
            const STATECONTROLLER **enterStates;
            u16 enterCount;
            u16 exitCount;
            const STATECONTROLLER *nextState;
        } StateArguments;
        StateArguments *arguments = (StateArguments *)frame;
        arguments->nextState = &M04_M04_Outsidebalconyguy_WatchHitmanState;
        __ob_rt_call_state(pSS, frame, 2, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, u16, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = creator->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M04_M04_Outsidebalconyguy_MoveToObjectState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M04_M04_Outsidebalconyguy_MoveToObjectState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M04_M04_Outsidebalconyguy_MoveToObjectState_run_Children;

f32 M04_M04_Outsidebalconyguy_MoveToObjectState_run(ScriptState *pSS) {
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct BalconyGuyState3Vars {
        u8 pad_000[0x28];
        const STATECONTROLLER *nextState;
        u8 pad_02C[0x280];
        REF usePointObj;
    };
    struct BalconyStateVars {
        u32 useableScriptRef;
    };
    struct BalconyState3Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult moveResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct WaitArgs {
        LocalVarEntry header;
        s32 duration;
    };
    struct LockUseableArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        u32 actorScriptRef;
    };
    struct RunUseableArgs {
        LocalVarEntry header;
        u32 actorScriptRef;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BalconyGuyState3Vars) == 0x2B0 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BalconyState3Frame) == 0x1C ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Outsidebalconyguy_MoveToObjectState_run_Children);
    const FUNCTIONCONTROLLER *fc;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Outsidebalconyguy_Variables *vars = pSS->m_pScriptVariables;
    M04_M04_Outsidebalconyguy_MoveToObjectState_Variables *stateVars = pSS->m_pStateVariables;
    struct BalconyState3Frame *frame = (struct BalconyState3Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize;
        LocalVarEntry *nextVars;
        if (stateVars->useableScriptRef != 0) {
            slotSize = SF.GetAlienVirtualTableEntry(stateVars->useableScriptRef, AlienUseableTryReserveOffset)->m_lInputSize;
            if (frameSize < slotSize) {
                frameSize = slotSize;
            }
        }
        if (stateVars->useableScriptRef != 0) {
            slotSize = SF.GetAlienVirtualTableEntry(stateVars->useableScriptRef, AlienUseableUseObjectOffset)->m_lInputSize;
            if (frameSize < slotSize) {
                frameSize = slotSize;
            }
        }
        slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *move = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        move->target = vars->usePointObj;
        move->followUp = NULL;
        move->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((enum MoveResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        if (ScriptImports.Scene__Objecthascontroller(vars->usePointObj, "ScriptC") != 0) {
            struct LockUseableArgs *lockArgs;
            u32 useableRef = SF.FindScriptStateByRef(vars->usePointObj, "alllevels.useable.useable_object");
            stateVars->useableScriptRef = useableRef;
            fc = SF.GetAlienVirtualTableEntry(useableRef, AlienUseableTryReserveOffset);
            if (stateVars->useableScriptRef != 0) {
                u16 req = fc->m_lInputSize;
                if ((u16)pFrame->m_lNextVariablesSize < req) {
                    __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, req);
                }
            }
            lockArgs = (struct LockUseableArgs *)pFrame->m_pNextVariables;
            lockArgs->actorScriptRef = SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
            return __ob_rt_alien_call(pSS, stateVars->useableScriptRef, pFrame, 3, fc);
        } else {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 30;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 3: {
        struct RunUseableArgs *runArgs;
        frame->flags = (frame->flags & 0xFEU) | (((volatile struct LockUseableArgs *)pFrame->m_pNextVariables)->result & 1U);
        fc = SF.GetAlienVirtualTableEntry(stateVars->useableScriptRef, AlienUseableUseObjectOffset);
        if (stateVars->useableScriptRef != 0) {
            u16 req = fc->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < req) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, req);
            }
        }
        runArgs = (struct RunUseableArgs *)pFrame->m_pNextVariables;
        runArgs->actorScriptRef = SF.GetRootScriptStateRef();
        return __ob_rt_alien_call(pSS, stateVars->useableScriptRef, pFrame, 4, fc);
    }
    case 4:
        goto next_state;
    case 5:
next_state:
        vars->idleState = &M04_M04_Outsidebalconyguy_IdleOnBalconyState;
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

void M04_M04_Outsidebalconyguy_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Outsidebalconyguy_UnpackStaticResources(ScriptState *pSS) {
}

f32 M04_M04_Outsidebalconyguy_WatchHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Outsidebalconyguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Interesting;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs((*(ScriptReference *)&pSS->m_rThis), Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, 150.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, 150.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidebalconyguy_WatchHitmanState_destroy(ScriptState *pSS) {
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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M04_M04_Outsidebalconyguy_WatchHitmanState_run_Children;

f32 M04_M04_Outsidebalconyguy_WatchHitmanState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BalconyGuyWatchVars {
        u8 pad_000[0xF4];
        s32 standAnimHandle;
    };
    struct BalconyState4Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        f32 angleToHitman;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        REF target;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtIfNotAlreadyArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct IdleAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BalconyGuyWatchVars) == 0xF8 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BalconyState4Frame) == 0x1C ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Outsidebalconyguy_WatchHitmanState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Outsidebalconyguy_Variables *vars = pSS->m_pScriptVariables;
    M04_M04_Outsidebalconyguy_WatchHitmanState_run_Frame *frame = (M04_M04_Outsidebalconyguy_WatchHitmanState_run_Frame *)pFrame;
    volatile M04_M04_Outsidebalconyguy_WatchHitmanState_run_Frame *vframe = (volatile M04_M04_Outsidebalconyguy_WatchHitmanState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
    case 2:
    case 3:
    case 8:
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) >= 300.0f)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
    case 9:
        __ob_rt_call(pSS, pFrame, 10, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 5:
        frame->angleToHitman = ScriptImports.Zgeom__Getangletoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        if (vframe->angleToHitman < 0.0f) {
            frame->angleToHitman = vframe->angleToHitman + 360.0f;
        }
        if (vframe->angleToHitman > 45.0f && vframe->angleToHitman < 315.0f) {
            volatile struct LookAtIfNotAlreadyArgs *turn = (volatile struct LookAtIfNotAlreadyArgs *)pFrame->m_pNextVariables;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)turn)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile FlagBits8 *)&turn->options)->b0 = 1;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        if (!ScriptImports.Zlink__Checkanimrunning(pSS->m_rThis, vars->idleAnimation)) {
            volatile struct IdleAnimArgs *idle = (volatile struct IdleAnimArgs *)pFrame->m_pNextVariables;
            idle->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            idle->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 7:
wait_tick:
        pFrame->m_lFunctionIndex = 8;
        return 0.01f;
    case 6:
        vframe->flags = (vframe->flags & 0xFEU) | (((struct TurnArgs *)pFrame->m_pNextVariables)->result & 1U);
        goto wait_tick;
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
