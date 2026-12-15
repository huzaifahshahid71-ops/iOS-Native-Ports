#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M02_M02_PORNBOSS_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 pornbossFlags; \
        struct { \
            u8 casanovaDead : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 patTargetIndex; \
    u32 patTarget; \
    REF lookoutSpot; \
    REF importedRef2A0; \
    REF turnTarget; \
    REF bunny; \
    REF importedRef2AC; \
    u16 secondClip; \
    u16 firstClip; \
    anim patClip; \
    anim petDogAnim; \
    anim pickUpDogAnim; \
    anim putDownDogAnim; \
    REF targetList;

typedef struct {
    M02_M02_PORNBOSS_VARIABLES
} M02_M02_Pornboss_Variables;
typedef char check_m02_m02_pornboss_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Pornboss_Variables) == 0x2c0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 lineRoll;
} M02_M02_Pornboss_PlayPoodleSpeech_Frame;
typedef char check_m02_m02_pornboss_playpoodlespeech_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pornboss_PlayPoodleSpeech_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M02_M02_Pornboss_WatchDogState_run_Frame;
typedef char check_m02_m02_pornboss_watchdogstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pornboss_WatchDogState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 actor;
} M02_M02_Pornboss_FindPatTargetState_run_Frame;
typedef char check_m02_m02_pornboss_findpattargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pornboss_FindPatTargetState_run_Frame) == 0x18) ? 1 : -1];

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
    f32 speechRoll;
    REF bunnyRef;
} M02_M02_Pornboss_PatBunnyState_run_Frame;
typedef char check_m02_m02_pornboss_patbunnystate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pornboss_PatBunnyState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M02_M02_Pornboss_WatchDogState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_WatchDogState_run_fc;
const STATECONTROLLER M02_M02_Pornboss_WatchDogState;
const FUNCTIONCONTROLLER M02_M02_Pornboss_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_HandleDeath_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_PrepareForDeath_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_AskForHelp_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_PatBunnyState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_PatBunnyState_run_fc;
const STATECONTROLLER M02_M02_Pornboss_PatBunnyState;
const FUNCTIONCONTROLLER M02_M02_Pornboss_FindPatTargetState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_FindPatTargetState_run_fc;
const STATECONTROLLER M02_M02_Pornboss_FindPatTargetState;
const FUNCTIONCONTROLLER M02_M02_Pornboss_root_run_fc;
const STATECONTROLLER M02_M02_Pornboss_root;
const FUNCTIONCONTROLLER M02_M02_Pornboss_PlayPoodleSpeech_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_PoodleSpeechState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_PoodleSpeechState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Pornboss_PoodleSpeechState_run_fc;
const STATECONTROLLER M02_M02_Pornboss_PoodleSpeechState;
f32 M02_M02_Pornboss_WatchDogState_enter(ScriptState *pSS);
void M02_M02_Pornboss_WatchDogState_on_evsmdog_endshitting(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pornboss_WatchDogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pornboss_WatchDogState_run(ScriptState *pSS);
f32 M02_M02_Pornboss_root_enter(ScriptState *pSS);
void M02_M02_Pornboss_Imports(ScriptState *pSS);
void M02_M02_Pornboss_on_crossingdoor(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pornboss_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pornboss_on_m02casanovadead(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pornboss_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pornboss_HandleDeath(ScriptState *pSS);
f32 M02_M02_Pornboss_PrepareForDeath(ScriptState *pSS);
void M02_M02_Pornboss_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pornboss_AskForHelp(ScriptState *pSS);
f32 M02_M02_Pornboss_PatBunnyState_enter(ScriptState *pSS);
f32 M02_M02_Pornboss_PatBunnyState_run(ScriptState *pSS);
f32 M02_M02_Pornboss_FindPatTargetState_enter(ScriptState *pSS);
void M02_M02_Pornboss_PatBunnyState_on_evm02_patresponse(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pornboss_PatBunnyState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pornboss_PatBunnyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pornboss_FindPatTargetState_run(ScriptState *pSS);
f32 M02_M02_Pornboss_root_run(ScriptState *pSS);
void M02_M02_Pornboss_StaticImports(ScriptState *pSS);
void M02_M02_Pornboss_Initialize(void);
f32 M02_M02_Pornboss_PlayPoodleSpeech(ScriptState *pSS);
f32 M02_M02_Pornboss_PoodleSpeechState_enter(ScriptState *pSS);
f32 M02_M02_Pornboss_PoodleSpeechState_destroy(ScriptState *pSS);
f32 M02_M02_Pornboss_PoodleSpeechState_run(ScriptState *pSS);
void M02_M02_Pornboss_UnpackResources(ScriptState *pSS);
void M02_M02_Pornboss_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Pornboss_functions[] = {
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
    &M02_M02_Pornboss_PrepareForDeath_fc,
    &M02_M02_Pornboss_HandleDeath_fc,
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
    &M02_M02_Pornboss_AskForHelp_fc,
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
static const STATECONTROLLER *const M02_M02_Pornboss_virtual_states[] = {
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
    &M02_M02_Pornboss_FindPatTargetState,
};
const FUNCTIONCONTROLLER M02_M02_Pornboss_WatchDogState_enter_fc = { M02_M02_Pornboss_WatchDogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_WatchDogState_run_fc = { M02_M02_Pornboss_WatchDogState_run, sizeof(M02_M02_Pornboss_WatchDogState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pornboss_WatchDogState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_root_enter_fc = { M02_M02_Pornboss_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_HandleDeath_fc = { M02_M02_Pornboss_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_PrepareForDeath_fc = { M02_M02_Pornboss_PrepareForDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_AskForHelp_fc = { M02_M02_Pornboss_AskForHelp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_PatBunnyState_enter_fc = { M02_M02_Pornboss_PatBunnyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_PatBunnyState_run_fc = { M02_M02_Pornboss_PatBunnyState_run, sizeof(M02_M02_Pornboss_PatBunnyState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pornboss_PatBunnyState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_FindPatTargetState_enter_fc = { M02_M02_Pornboss_FindPatTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_FindPatTargetState_run_fc = { M02_M02_Pornboss_FindPatTargetState_run, sizeof(M02_M02_Pornboss_FindPatTargetState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pornboss_FindPatTargetState_run_Frame, actor), 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_root_run_fc = { M02_M02_Pornboss_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_PlayPoodleSpeech_fc = { M02_M02_Pornboss_PlayPoodleSpeech, sizeof(M02_M02_Pornboss_PlayPoodleSpeech_Frame), SC_LOCALS_SIZE(M02_M02_Pornboss_PlayPoodleSpeech_Frame, lineRoll), 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_PoodleSpeechState_enter_fc = { M02_M02_Pornboss_PoodleSpeechState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_PoodleSpeechState_destroy_fc = { M02_M02_Pornboss_PoodleSpeechState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pornboss_PoodleSpeechState_run_fc = { M02_M02_Pornboss_PoodleSpeechState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M02_M02_Pornboss_root = { &M02_M02_Pornboss_root_run_fc, &M02_M02_Pornboss_root_enter_fc, 0, 0, M02_M02_Pornboss_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M02_M02_Pornboss_WatchDogState = { &M02_M02_Pornboss_WatchDogState_run_fc, &M02_M02_Pornboss_WatchDogState_enter_fc, 0, M02_M02_Pornboss_WatchDogState_messages, M02_M02_Pornboss_functions, 2, 5, &M02_M02_Pornboss_root, 0 };
const STATECONTROLLER M02_M02_Pornboss_PatBunnyState = { &M02_M02_Pornboss_PatBunnyState_run_fc, &M02_M02_Pornboss_PatBunnyState_enter_fc, 0, M02_M02_Pornboss_PatBunnyState_messages, M02_M02_Pornboss_functions, 3, 5, &M02_M02_Pornboss_FindPatTargetState, 0 };
const STATECONTROLLER M02_M02_Pornboss_FindPatTargetState = { &M02_M02_Pornboss_FindPatTargetState_run_fc, &M02_M02_Pornboss_FindPatTargetState_enter_fc, 0, M02_M02_Pornboss_PatBunnyState_messages, M02_M02_Pornboss_functions, 2, 5, &M02_M02_Pornboss_root, 0 };
const STATECONTROLLER M02_M02_Pornboss_PoodleSpeechState = { &M02_M02_Pornboss_PoodleSpeechState_run_fc, &M02_M02_Pornboss_PoodleSpeechState_enter_fc, &M02_M02_Pornboss_PoodleSpeechState_destroy_fc, 0, M02_M02_Pornboss_functions, 2, 5, &M02_M02_Pornboss_root, 0 };
static const SCRIPTIMPORT M02_M02_Pornboss_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Pornboss_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 endTime;
    u8 unknown4[56];
} M02_M02_Pornboss_WatchDogState_Variables;
typedef char check_m02_m02_pornboss_watchdogstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Pornboss_WatchDogState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    u8 unknown0[4];
    s32 attemptsLeft;
    u8 unknown8[52];
} M02_M02_Pornboss_PatBunnyState_Variables;
typedef char check_m02_m02_pornboss_patbunnystate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Pornboss_PatBunnyState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 listIndex;
    s32 attemptsLeft;
    u8 unknown8[52];
} M02_M02_Pornboss_FindPatTargetState_Variables;
typedef char check_m02_m02_pornboss_findpattargetstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Pornboss_FindPatTargetState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M02_M02_Pornboss_WatchDogState_Variables watchDogState;
    M02_M02_Pornboss_PatBunnyState_Variables patBunnyState;
    M02_M02_Pornboss_FindPatTargetState_Variables findPatTargetState;
    Alllevels_Civilian_StateVariables inherited;
} M02_M02_Pornboss_StateVariables;

const SCRIPTCREATOR __ob_script_M02_M02_Pornboss = {
    "M02_M02_Pornboss",
    sizeof(M02_M02_Pornboss_Variables),
    sizeof(M02_M02_Pornboss_StateVariables),
    &M02_M02_Pornboss_root,
    &__ob_script_Alllevels_Civilian,
    M02_M02_Pornboss_virtual_states,
    M02_M02_Pornboss_ProcessMessage,
    M02_M02_Pornboss_Initialize,
    M02_M02_Pornboss_statics,
    M02_M02_Pornboss_Imports,
    M02_M02_Pornboss_StaticImports,
    M02_M02_Pornboss_UnpackResources,
    M02_M02_Pornboss_UnpackStaticResources,
    M02_M02_Pornboss_properties
};



f32 M02_M02_Pornboss_WatchDogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 now;
    M02_M02_Pornboss_WatchDogState_Variables *pStateVariables;
    M02_M02_Pornboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        now = ScriptImports.Engine__Gettime();
        pScriptVariables->idleState = &M02_M02_Pornboss_WatchDogState;
        pStateVariables->endTime = (f32)(now + 60.0f);
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Pornboss_WatchDogState_on_evsmdog_endshitting(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_FollowPathState;
    __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Pornboss_WatchDogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evsmdog_endshitting:
        M02_M02_Pornboss_WatchDogState_on_evsmdog_endshitting(pSS, msg, pData);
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
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pornboss_WatchDogState_run_Children;

f32 M02_M02_Pornboss_WatchDogState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        u16 clip;
    } AnimArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookArguments;
    enum { CallFrameSize = sizeof(M02_M02_Pornboss_WatchDogState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M02_M02_Pornboss_WatchDogState_run_Frame *vframe = (volatile M02_M02_Pornboss_WatchDogState_run_Frame *)pFrame;
    const M02_M02_Pornboss_Variables *vars = pSS->m_pScriptVariables;
    const M02_M02_Pornboss_WatchDogState_Variables *state = pSS->m_pStateVariables;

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
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->lookoutSpot;
        move->callback = NULL;
        move->moveFlags &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        u16 clip = vars->firstClip;
        MoveArguments *prev = (MoveArguments *)pFrame->m_pNextVariables;
        volatile AnimArguments *animArgs = (volatile AnimArguments *)prev;
        vframe->moveResult = prev->moveResult;
        animArgs->clip = clip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((LookArguments *)pFrame->m_pNextVariables)->target = vars->lookoutSpot;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4: {
        volatile AnimArguments *animArgs = (volatile AnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = vars->secondClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        ((LookArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 6:
    case 7:
    case 8:
    case 10:
        if (!(state->endTime <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            pFrame->m_lFunctionIndex = 10;
            return 0.5f;
        }
    case 11:
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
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

f32 M02_M02_Pornboss_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Pornboss_Variables *pScriptVariables;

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
        pScriptVariables->patClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pat_Bunny");
        pScriptVariables->firstClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/UB_Look_Left_Right");
        pScriptVariables->secondClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Grumble");
        pScriptVariables->pickUpDogAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PickUp_Dog");
        pScriptVariables->putDownDogAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PutDown_Dog");
        pScriptVariables->petDogAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Pet_Dog");
        pScriptVariables->casanovaDead = 0;
        pScriptVariables->patTargetIndex = -1;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Pornboss_Imports(ScriptState *pSS) {
    M02_M02_Pornboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->targetList, sizeof(pScriptVariables->targetList));
    SF.Input(&pScriptVariables->importedRef2A0, sizeof(pScriptVariables->importedRef2A0));
    SF.Input(&pScriptVariables->lookoutSpot, sizeof(pScriptVariables->lookoutSpot));
    SF.Input(&pScriptVariables->bunny, sizeof(pScriptVariables->bunny));
    SF.Input(&pScriptVariables->importedRef2AC, sizeof(pScriptVariables->importedRef2AC));
    SF.Input(&pScriptVariables->turnTarget, sizeof(pScriptVariables->turnTarget));
}

void M02_M02_Pornboss_on_crossingdoor(ScriptState *pSS, ZMSG msg, void *pData) {
    SF.SendCommand(((u32)((M02_M02_Pornboss_Variables *)pSS->m_pScriptVariables)->lookoutSpot), MSG_evsmdog_ownerwalksdoor, NULL, pSS->m_rThis);
}

void M02_M02_Pornboss_on_other(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M02_M02_Pornboss_on_m02casanovadead(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Pornboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->casanovaDead = 1;
}

typedef union {
    M02_M02_Pornboss_PlayPoodleSpeech_Frame M02_M02_Pornboss_PlayPoodleSpeech;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pornboss_on_waypointnotify_Children;

void M02_M02_Pornboss_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Pornboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M02_M02_Pornboss_on_waypointnotify_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 0xA) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Pornboss_PatBunnyState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    if ((payload->event == 0xF) && !(pScriptVariables->pornbossFlags & 1)) {
        __ob_rt_call(pSS, stateFrame, 3, &M02_M02_Pornboss_PlayPoodleSpeech_fc);
    }
    SF.Free(stateFrame);
}

f32 M02_M02_Pornboss_HandleDeath(ScriptState *pSS) {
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
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pornboss_PrepareForDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Pornboss_Variables *pScriptVariables;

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
        SF.SendCommand(pScriptVariables->lookoutSpot, MSG_m02_idied, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PrepareForDeath_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Pornboss_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_crossingdoor:
        M02_M02_Pornboss_on_crossingdoor(pSS, msg, pData);
        return;
    case MSG_m02casanovadead:
        M02_M02_Pornboss_on_m02casanovadead(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M02_M02_Pornboss_on_waypointnotify(pSS, msg, pData);
        return;
    }
    M02_M02_Pornboss_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M02_M02_Pornboss_AskForHelp(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PornBossBegsForLife/M02_PBBFL_01PB");
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pornboss_PatBunnyState_enter(ScriptState *pSS) {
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
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pornboss_PatBunnyState_run_Children;

f32 M02_M02_Pornboss_PatBunnyState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turned;
        u8 pad15[3];
        volatile f32 speechRoll;
        volatile REF bunnyRef;
    } PornbossState3Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 finished;
        u8 turnFlags;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    } AnimArguments;
    enum { CallFrameSize = sizeof(M02_M02_Pornboss_PatBunnyState_run_Children),
        FlagSpeechFinished = 0x400000 };
    REF messageSender;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Pornboss_Variables *vars = pSS->m_pScriptVariables;
    PornbossState3Frame *frame = (PornbossState3Frame *)pFrame;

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
        frame->bunnyRef = vars->bunny;
        if (ScriptImports.Zactor__Isdead(frame->bunnyRef)) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        vars->dialogueLineFinished = 0;
        frame->speechRoll = ScriptImports.Engine__Random() * 6.0f;
        if (frame->speechRoll < 3.0f) {
            if (frame->speechRoll < 2.0f) {
                if (frame->speechRoll < 1.0f) {
                    vars->activeSpeechId = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M02/Oneliners/PornBossSweetheart/M02_PBS_01PB");
                } else {
                    vars->activeSpeechId = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M02/Oneliners/PornBossSweetheart/M02_PBS_02PB");
                }
            } else {
                vars->activeSpeechId = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M02/Oneliners/PornBossSweetheart/M02_PBS_03PB");
            }
        } else {
            if (frame->speechRoll < 5.0f) {
                if (frame->speechRoll < 4.0f) {
                    vars->activeSpeechId = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M02/Oneliners/PornBossSweetheart/M02_PBS_04PB");
                } else {
                    vars->activeSpeechId = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/M02/Oneliners/PornBossSweetheart/M02_PBS_05PB");
                }
            } else {
                vars->activeSpeechId = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M02/Oneliners/PornBossSweetheart/M02_PBS_06PB");
            }
        }
        messageSender = pSS->m_rThis;
        SF.SendCommand(vars->bunny, MSG_evm02_patbunny, &messageSender, messageSender);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3: {
        REF target = vars->turnTarget;
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        turn->target = target;
        turn->turnFlags &= (u8)~1;
        ((TurnArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 4: {
        TurnArguments *turn = (TurnArguments *)pFrame->m_pNextVariables;
        volatile AnimArguments *animArgs = (volatile AnimArguments *)turn;
        frame->turned.b0 = turn->finished.b0;
        animArgs->clip = vars->patClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 5:
        if (vars->activeSpeechId != 0) {
            ScriptImports.Audio__Setnotifytarget(pSS->m_rThis, vars->activeSpeechId);
        case 6:
            if (!(vars->actorFlags & FlagSpeechFinished) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 6;
                return SC_YIELD;
            }
        }
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 M02_M02_Pornboss_FindPatTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Pornboss_PatBunnyState_on_evm02_patresponse(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_patresponse_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Pornboss_PatBunnyState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->allowed != 0) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Pornboss_PatBunnyState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    } else {
        pStateVariables->attemptsLeft = 0;
    }
    SF.Free(stateFrame);
}

void M02_M02_Pornboss_PatBunnyState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    if (payload->type == ePerceptionType_Sound_Explosion) {
        SF.Sleep(1.0f);
    }
    if (payload->type == ePerceptionType_Sound_HelpRequest) {
        SF.Sleep(20.0f);
    }
}

void M02_M02_Pornboss_PatBunnyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_patresponse:
        M02_M02_Pornboss_PatBunnyState_on_evm02_patresponse(pSS, msg, pData);
        return;
    case MSG_perception:
        M02_M02_Pornboss_PatBunnyState_on_perception(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pornboss_FindPatTargetState_run_Children;

f32 M02_M02_Pornboss_FindPatTargetState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M02_M02_Pornboss_FindPatTargetState_run_Frame *frame;
    const volatile M02_M02_Pornboss_FindPatTargetState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    u32 ref;
    M02_M02_Pornboss_Variables *pScriptVariables;
    M02_M02_Pornboss_FindPatTargetState_Variables *pStateVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Pornboss_FindPatTargetState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Pornboss_FindPatTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Pornboss_FindPatTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pornboss_FindPatTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->listIndex++;
        *(s32 *)&pScriptVariables->patTargetIndex = *(s32 *)&pScriptVariables->patTargetIndex + 1;
        if (*(s32 *)&pScriptVariables->patTargetIndex >= ScriptImports.Zlist__Getcount(*(u32 *)&pScriptVariables->targetList)) {
            *(s32 *)&pScriptVariables->patTargetIndex = 0;
        }
        ref = ScriptImports.Zlist__Getref(*(u32 *)&pScriptVariables->targetList, *(s32 *)&pScriptVariables->patTargetIndex);
        *(u32 *)&pScriptVariables->patTarget = ref;
        frame->actor = ref;
        if (!ScriptImports.Zactor__Isdead(vframe->actor)) {
            pStateVariables->attemptsLeft = 5;
            self = pSS->m_rThis;
            messageData = self;
            SF.SendCommand(*(u32 *)&pScriptVariables->patTarget, MSG_evm02_ispatallowed, &messageData, self);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
        case 3:
        case 4:
retry_check:
            if (pStateVariables->attemptsLeft > 0) {
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
                return SC_CONTINUE;
            } else {
            case 7:
list_loop_check:
                if (pStateVariables->listIndex >= ScriptImports.Zlist__Getcount(*(u32 *)&pScriptVariables->targetList)) {
                    ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
                    __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
            case 8:
            default:
                pFrame->m_lFunctionIndex = 1;
                if (!SF.CheckTimeout()) {
                    goto resume;
                }
            }
            return 0.0f;
        }
        goto list_loop_check;
    case 6:
        pStateVariables->attemptsLeft--;
        goto retry_check;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M02_M02_Pornboss_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Pornboss_root_enter_fc);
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

void M02_M02_Pornboss_StaticImports(ScriptState *pSS) {
}

void M02_M02_Pornboss_Initialize(void) {
}

f32 M02_M02_Pornboss_PlayPoodleSpeech(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 lineRoll;
    } SpeechChoiceFrame;
    typedef char check_speech_choice_frame[(sizeof(void *) != 4 || sizeof(SpeechChoiceFrame) == 0x18) ? 1 : -1];
    SpeechChoiceFrame *frame = (SpeechChoiceFrame *)__ob_rt_frame(pSS);

    switch ((u16)(frame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->lineRoll = ScriptImports.Engine__Random() * 3.0f;
        if (((volatile SpeechChoiceFrame *)frame)->lineRoll < 2.0f) {
            if (((volatile SpeechChoiceFrame *)frame)->lineRoll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PornBossPoodle/M02_PBP_01PB");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PornBossPoodle/M02_PBP_02PB");
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PornBossPoodle/M02_PBP_03PB");
        }
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pornboss_PoodleSpeechState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pornboss_Variables *pScriptVariables;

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

f32 M02_M02_Pornboss_PoodleSpeechState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_M02_Pornboss_PlayPoodleSpeech_Frame M02_M02_Pornboss_PlayPoodleSpeech;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pornboss_PoodleSpeechState_run_Children;

f32 M02_M02_Pornboss_PoodleSpeechState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Pornboss_PoodleSpeechState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pornboss_PoodleSpeechState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M02_M02_Pornboss_PlayPoodleSpeech_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M02_M02_Pornboss_PlayPoodleSpeech_fc);
        return SC_CONTINUE;
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M02_M02_Pornboss_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Pornboss_UnpackStaticResources(ScriptState *pSS) {
}
