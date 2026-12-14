#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M04_M04_OUTSIDEDRINKINGPATIENT_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 drinkingPatientFlags; \
        struct { \
            u8 leanLeftNext : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 idleSpeech; \
    const STATECONTROLLER *exitState; \
    u16 leanLeftAnim; \
    u16 leanRightAnim; \
    REF glass; \
    REF drinkingSpot; \
    s32 leanLeftWaypoint; \
    s32 leanRightWaypoint; \
    anim drinkAnimation; \
    u8 unknown2B2[2];

typedef struct {
    M04_M04_OUTSIDEDRINKINGPATIENT_VARIABLES
} M04_M04_Outsidedrinkingpatient_Variables;
typedef char check_m04_m04_outsidedrinkingpatient_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidedrinkingpatient_Variables) == 0x2b4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 glassFlags;
    u8 unknown15[3];
    s32 speech;
} M04_M04_Outsidedrinkingpatient_DrinkFromGlass_Frame;
typedef char check_m04_m04_outsidedrinkingpatient_drinkfromglass_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidedrinkingpatient_DrinkFromGlass_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speech;
    s32 speech2;
    f32 roll;
} M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame;
typedef char check_m04_m04_outsidedrinkingpatient_sayidlespeech_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_Frame;
typedef char check_m04_m04_outsidedrinkingpatient_drinkfromglassstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstRunResult;
    s32 secondRunResult;
} M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Frame;
typedef char check_m04_m04_outsidedrinkingpatient_leanleftstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstRunResult;
    s32 secondRunResult;
} M04_M04_Outsidedrinkingpatient_LeanRightState_run_Frame;
typedef char check_m04_m04_outsidedrinkingpatient_leanrightstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Outsidedrinkingpatient_LeanRightState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;

const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_fc;
const STATECONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlassState;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlass_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_root_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanLeftState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanLeftState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanLeftState_run_fc;
const STATECONTROLLER M04_M04_Outsidedrinkingpatient_LeanLeftState;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanRightState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanRightState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanRightState_run_fc;
const STATECONTROLLER M04_M04_Outsidedrinkingpatient_LeanRightState;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_SayIdleSpeech_fc;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_root_run_fc;
const STATECONTROLLER M04_M04_Outsidedrinkingpatient_root;
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_CallEnterIdle_fc;
f32 M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_enter(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_destroy(ScriptState *pSS);
void M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_on_msg_soundnotifystopped(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_DrinkFromGlass(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_root_enter(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_root_destroy(ScriptState *pSS);
void M04_M04_Outsidedrinkingpatient_Imports(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_LeanLeftState_enter(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_LeanLeftState_destroy(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_LeanLeftState_run(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_LeanRightState_enter(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_LeanRightState_destroy(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_LeanRightState_run(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_SayIdleSpeech(ScriptState *pSS);
f32 M04_M04_Outsidedrinkingpatient_root_run(ScriptState *pSS);
void M04_M04_Outsidedrinkingpatient_StaticImports(ScriptState *pSS);
void M04_M04_Outsidedrinkingpatient_Initialize(void);
f32 M04_M04_Outsidedrinkingpatient_CallEnterIdle(ScriptState *pSS);
void M04_M04_Outsidedrinkingpatient_UnpackResources(ScriptState *pSS);
void M04_M04_Outsidedrinkingpatient_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Outsidedrinkingpatient_functions[] = {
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
    &M04_M04_Outsidedrinkingpatient_SayIdleSpeech_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M04_M04_Outsidedrinkingpatient_virtual_states[] = {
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
    &M04_M04_Outsidedrinkingpatient_LeanLeftState,
};
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_enter_fc = { M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_destroy_fc = { M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_fc = { M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run, sizeof(M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_Frame), SC_LOCALS_SIZE(M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlass_fc = { M04_M04_Outsidedrinkingpatient_DrinkFromGlass, sizeof(M04_M04_Outsidedrinkingpatient_DrinkFromGlass_Frame), SC_LOCALS_SIZE(M04_M04_Outsidedrinkingpatient_DrinkFromGlass_Frame, glassFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_root_enter_fc = { M04_M04_Outsidedrinkingpatient_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_root_destroy_fc = { M04_M04_Outsidedrinkingpatient_root_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanLeftState_enter_fc = { M04_M04_Outsidedrinkingpatient_LeanLeftState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanLeftState_destroy_fc = { M04_M04_Outsidedrinkingpatient_LeanLeftState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanLeftState_run_fc = { M04_M04_Outsidedrinkingpatient_LeanLeftState_run, sizeof(M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Frame), SC_LOCALS_SIZE(M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Frame, firstRunResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanRightState_enter_fc = { M04_M04_Outsidedrinkingpatient_LeanRightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanRightState_destroy_fc = { M04_M04_Outsidedrinkingpatient_LeanRightState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_LeanRightState_run_fc = { M04_M04_Outsidedrinkingpatient_LeanRightState_run, sizeof(M04_M04_Outsidedrinkingpatient_LeanRightState_run_Frame), SC_LOCALS_SIZE(M04_M04_Outsidedrinkingpatient_LeanRightState_run_Frame, firstRunResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_SayIdleSpeech_fc = { M04_M04_Outsidedrinkingpatient_SayIdleSpeech, sizeof(M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame), SC_LOCALS_SIZE(M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame, speech2), 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_root_run_fc = { M04_M04_Outsidedrinkingpatient_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Outsidedrinkingpatient_CallEnterIdle_fc = { M04_M04_Outsidedrinkingpatient_CallEnterIdle, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M04_M04_Outsidedrinkingpatient_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M04_M04_Outsidedrinkingpatient_Variables, exitState), SC_MEMBER_END(M04_M04_Outsidedrinkingpatient_Variables, exitState), FIXUP_END };
const STATECONTROLLER M04_M04_Outsidedrinkingpatient_root = { &M04_M04_Outsidedrinkingpatient_root_run_fc, &M04_M04_Outsidedrinkingpatient_root_enter_fc, &M04_M04_Outsidedrinkingpatient_root_destroy_fc, 0, M04_M04_Outsidedrinkingpatient_functions, 1, 5, &Alllevels_Civilian_root, M04_M04_Outsidedrinkingpatient_root_strings };
const STATECONTROLLER M04_M04_Outsidedrinkingpatient_DrinkFromGlassState = { &M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_fc, &M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_enter_fc, &M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_destroy_fc, M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_messages, M04_M04_Outsidedrinkingpatient_functions, 2, 5, &M04_M04_Outsidedrinkingpatient_root, 0 };
const STATECONTROLLER M04_M04_Outsidedrinkingpatient_LeanLeftState = { &M04_M04_Outsidedrinkingpatient_LeanLeftState_run_fc, &M04_M04_Outsidedrinkingpatient_LeanLeftState_enter_fc, &M04_M04_Outsidedrinkingpatient_LeanLeftState_destroy_fc, 0, M04_M04_Outsidedrinkingpatient_functions, 2, 5, &M04_M04_Outsidedrinkingpatient_root, 0 };
const STATECONTROLLER M04_M04_Outsidedrinkingpatient_LeanRightState = { &M04_M04_Outsidedrinkingpatient_LeanRightState_run_fc, &M04_M04_Outsidedrinkingpatient_LeanRightState_enter_fc, &M04_M04_Outsidedrinkingpatient_LeanRightState_destroy_fc, 0, M04_M04_Outsidedrinkingpatient_functions, 2, 5, &M04_M04_Outsidedrinkingpatient_root, 0 };
static const SCRIPTIMPORT M04_M04_Outsidedrinkingpatient_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Outsidedrinkingpatient_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Outsidedrinkingpatient = {
    "M04_M04_Outsidedrinkingpatient",
    sizeof(M04_M04_Outsidedrinkingpatient_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M04_M04_Outsidedrinkingpatient_root,
    &__ob_script_Alllevels_Civilian,
    M04_M04_Outsidedrinkingpatient_virtual_states,
    0,
    M04_M04_Outsidedrinkingpatient_Initialize,
    M04_M04_Outsidedrinkingpatient_statics,
    M04_M04_Outsidedrinkingpatient_Imports,
    M04_M04_Outsidedrinkingpatient_StaticImports,
    M04_M04_Outsidedrinkingpatient_UnpackResources,
    M04_M04_Outsidedrinkingpatient_UnpackStaticResources,
    M04_M04_Outsidedrinkingpatient_properties
};

f32 M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Outsidedrinkingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M04_M04_Outsidedrinkingpatient_DrinkFromGlassState;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_on_msg_soundnotifystopped(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_msg_soundnotifystopped_Payload *payload = pData;
    M04_M04_Outsidedrinkingpatient_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->sound == pScriptVariables->idleSpeech) {
        pScriptVariables->idleSpeech = 0;
    }
}

void M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_msg_soundnotifystopped:
        M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_on_msg_soundnotifystopped(pSS, msg, pData);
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
    M04_M04_Outsidedrinkingpatient_DrinkFromGlass_Frame M04_M04_Outsidedrinkingpatient_DrinkFromGlass;
    LocalVarEntry header;
} M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_Children;

f32 M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_Frame *frame = (M04_M04_Outsidedrinkingpatient_DrinkFromGlassState_run_Frame *)pFrame;
    M04_M04_Outsidedrinkingpatient_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->drinkingSpot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->approachResult =
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Outsidedrinkingpatient_DrinkFromGlass_fc);
        return SC_CONTINUE;
    case 3:
        if (variables->leanLeftNext) {
            variables->idleState = &M04_M04_Outsidedrinkingpatient_LeanLeftState;
            variables->leanLeftNext = 0;
        } else {
            variables->idleState = &M04_M04_Outsidedrinkingpatient_LeanRightState;
            variables->leanLeftNext = 1;
        }
        __ob_rt_call(pSS, pFrame, 4, &M04_M04_Outsidedrinkingpatient_CallEnterIdle_fc);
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame M04_M04_Outsidedrinkingpatient_SayIdleSpeech;
} M04_M04_Outsidedrinkingpatient_DrinkFromGlass_Children;

f32 M04_M04_Outsidedrinkingpatient_DrinkFromGlass(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        REF actor;
        REF item;
    } ItemTransferArguments;
    typedef char check_item_transfer_layout[(sizeof(void *) != 4 || sizeof(ItemTransferArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 glassFlags;
        s32 speech;
    } DrinkFrame;
    typedef char check_drink_frame_layout[(sizeof(void *) != 4 || sizeof(DrinkFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 speech;
    } IdleSpeechResult;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } LoopAnimationArguments;
    enum { PutDownOnExit = 1,
        PickedUpGlass = 2,
        PutDownGlass = 4,
        TransferSucceeded = 1 };
    enum { ChildFrameSize = sizeof(M04_M04_Outsidedrinkingpatient_DrinkFromGlass_Children),
        ExitIndex = 9,
        LoopAnimation = 1,
        UpperBodySegment = 0x800 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DrinkFrame *drinking = (DrinkFrame *)pFrame;
    M04_M04_Outsidedrinkingpatient_Variables *variables = pSS->m_pScriptVariables;
    volatile ScriptAnimationSegmentFrame *segment;
    volatile ItemTransferArguments *transfer;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = ExitIndex;
    }
    case 1:
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        __ob_rt_call(pSS, pFrame, 2, &M04_M04_Outsidedrinkingpatient_SayIdleSpeech_fc);
        return SC_CONTINUE;
    case 2: {
        volatile LoopAnimationArguments *loop;
        drinking->speech = ((const volatile IdleSpeechResult *)pFrame->m_pNextVariables)->speech;
        variables->idleSpeech = ((volatile DrinkFrame *)drinking)->speech;
        if (variables->idleSpeech != 0) {
            ScriptImports.Audio__Setnotifytarget(pSS->m_rThis, variables->idleSpeech);
        }
        loop = (volatile LoopAnimationArguments *)pFrame->m_pNextVariables;
        loop->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
        loop->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkAnimation;
        segment->mode = UpperBodySegment;
        segment->from = 0.0f;
        segment->to = 20.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->glass;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 5:
        drinking->glassFlags = (drinking->glassFlags & ~PickedUpGlass) |
            (((const volatile ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & TransferSucceeded) *
                PickedUpGlass;
        ScriptImports.Item__Showitem(variables->glass);
        segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkAnimation;
        segment->mode = UpperBodySegment;
        segment->from = 20.0f;
        segment->to = 70.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 6:
        transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->glass;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    case 7:
        drinking->glassFlags = (drinking->glassFlags & ~PutDownGlass) |
            (((const volatile ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & TransferSucceeded) *
                PutDownGlass;
        ScriptImports.Item__Hideitem(variables->glass);
        segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkAnimation;
        segment->mode = UpperBodySegment;
        segment->from = 70.0f;
        segment->to = 90.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 8:
        if (__ob_rt_check_timeout(pSS, ExitIndex)) {
            return 0.0f;
        }
    case ExitIndex:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        variables->exitState = pSS->m_pNextStateController;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        if (variables->idleSpeech != 0) {
            ScriptImports.Audio__Stopsound(variables->idleSpeech);
            variables->idleSpeech = 0;
        }
        if (ScriptImports.Item__Getowner(variables->glass) == pSS->m_rThis &&
            (variables->exitState == variables->turnTowardSource || variables->exitState == variables->approachSource ||
                variables->exitState == variables->protectDoor || variables->exitState == variables->respondToThreat ||
                variables->exitState == variables->objectInteraction)) {
            transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
            transfer->actor = pSS->m_rThis;
            transfer->item = variables->glass;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
        break;
    case 10:
        drinking->glassFlags = (drinking->glassFlags & ~PutDownOnExit) |
            (((const volatile ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & TransferSucceeded);
        ScriptImports.Item__Hideitem(variables->glass);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidedrinkingpatient_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Outsidedrinkingpatient_Variables *pScriptVariables;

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
        pScriptVariables->exitState = 0;
        pScriptVariables->leanRightAnim = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Movement/Ambient/LeanRight");
        pScriptVariables->leanLeftAnim = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Movement/Ambient/LeanLeft");
        pScriptVariables->drinkAnimation = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Eat_Drink/UB_Guard_Drink");
        ScriptImports.Item__Hideitem(pScriptVariables->glass);
        ScriptImports.Item__Setforceunpickablebyhm(pScriptVariables->glass, 1);
        pScriptVariables->idleSpeech = 0;
        pScriptVariables->leanLeftNext = 0;
        pScriptVariables->idleState = &M04_M04_Outsidedrinkingpatient_DrinkFromGlassState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidedrinkingpatient_root_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Outsidedrinkingpatient_Imports(ScriptState *pSS) {
    M04_M04_Outsidedrinkingpatient_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->drinkingSpot, sizeof(pScriptVariables->drinkingSpot));
    SF.Input(&pScriptVariables->leanRightWaypoint, sizeof(pScriptVariables->leanRightWaypoint));
    SF.Input(&pScriptVariables->leanLeftWaypoint, sizeof(pScriptVariables->leanLeftWaypoint));
    SF.Input(&pScriptVariables->glass, sizeof(pScriptVariables->glass));
}

f32 M04_M04_Outsidedrinkingpatient_LeanLeftState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidedrinkingpatient_LeanLeftState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    LocalVarEntry header;
} M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Children;

f32 M04_M04_Outsidedrinkingpatient_LeanLeftState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Frame *vframe;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    s32 waypointTarget;
    M04_M04_Outsidedrinkingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Outsidedrinkingpatient_LeanLeftState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = pScriptVariables->leanLeftWaypoint;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        vframe->firstRunResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next2;
            vargs->clip = pScriptVariables->leanLeftAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayTenseStandAnimation_fc);
        return SC_CONTINUE;
    case 4:
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = pScriptVariables->leanLeftAnim;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        waypointTarget = pScriptVariables->drinkingSpot;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 6:
        pScriptVariables->idleState = &M04_M04_Outsidedrinkingpatient_DrinkFromGlassState;
        vframe->secondRunResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 7, &M04_M04_Outsidedrinkingpatient_CallEnterIdle_fc);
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

f32 M04_M04_Outsidedrinkingpatient_LeanRightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidedrinkingpatient_LeanRightState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    LocalVarEntry header;
} M04_M04_Outsidedrinkingpatient_LeanRightState_run_Children;

f32 M04_M04_Outsidedrinkingpatient_LeanRightState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M04_M04_Outsidedrinkingpatient_LeanRightState_run_Frame *vframe;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    s32 waypointTarget;
    M04_M04_Outsidedrinkingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M04_M04_Outsidedrinkingpatient_LeanRightState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Outsidedrinkingpatient_LeanRightState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Outsidedrinkingpatient_LeanRightState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = pScriptVariables->leanRightWaypoint;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        vframe->firstRunResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next2;
            vargs->clip = pScriptVariables->leanRightAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayTenseStandAnimation_fc);
        return SC_CONTINUE;
    case 4:
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = pScriptVariables->leanRightAnim;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        waypointTarget = pScriptVariables->drinkingSpot;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 6:
        pScriptVariables->idleState = &M04_M04_Outsidedrinkingpatient_DrinkFromGlassState;
        vframe->secondRunResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 7, &M04_M04_Outsidedrinkingpatient_CallEnterIdle_fc);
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

f32 M04_M04_Outsidedrinkingpatient_SayIdleSpeech(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame *idle = (M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame *)pFrame;
    volatile M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame *live = (volatile M04_M04_Outsidedrinkingpatient_SayIdleSpeech_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        live->speech2 = 0;
        idle->roll = ScriptImports.Engine__Random();
        if (live->roll < 0.8f) {
            if (live->roll < 0.4f) {
                live->speech2 = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M04/Oneliners/PatientIdles/M04_PI_01CPM");
            } else {
                live->speech2 = ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M04/Oneliners/PatientIdles/M04_PI_05CPM");
            }
        } else {
            live->speech2 = 0;
        }
        idle->speech = live->speech2;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Outsidedrinkingpatient_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Outsidedrinkingpatient_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Outsidedrinkingpatient_DrinkFromGlassState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Outsidedrinkingpatient_StaticImports(ScriptState *pSS) {
}

void M04_M04_Outsidedrinkingpatient_Initialize(void) {
}

f32 M04_M04_Outsidedrinkingpatient_CallEnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Outsidedrinkingpatient_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Outsidedrinkingpatient_UnpackStaticResources(ScriptState *pSS) {
}
