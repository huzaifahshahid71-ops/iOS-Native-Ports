#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M04_M04_MEDICALWINGPATIENT_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 patientFlags; \
        struct { \
            u8 lyingInBed : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 panicStart; \
    const STATECONTROLLER *savedState; \
    anim bangDoorClip; \
    anim getUpClip; \
    anim getUpFrontFastAnim; \
    anim panicClip; \
    anim dopedClip; \
    anim sitDownClip; \
    REF approachTarget; \
    REF door; \
    REF doorSpot; \
    REF panicSpot; \
    REF doorTrigger;

typedef struct {
    M04_M04_MEDICALWINGPATIENT_VARIABLES
} M04_M04_Medicalwingpatient_Variables;
typedef char check_m04_m04_medicalwingpatient_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Medicalwingpatient_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[7];
    v3 direction;
    v3 position;
} M04_M04_Medicalwingpatient_BangOnDoorState_run_Frame;
typedef char check_m04_m04_medicalwingpatient_bangondoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Medicalwingpatient_BangOnDoorState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M04_M04_Medicalwingpatient_PanicState_run_Frame;
typedef char check_m04_m04_medicalwingpatient_panicstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Medicalwingpatient_PanicState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[7];
} M04_M04_Medicalwingpatient_LieInBedState_run_Frame;
typedef char check_m04_m04_medicalwingpatient_lieinbedstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Medicalwingpatient_LieInBedState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_BangOnDoorState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_BangOnDoorState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_BangOnDoorState_run_fc;
const STATECONTROLLER M04_M04_Medicalwingpatient_BangOnDoorState;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_root_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_GetUpFromBedState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_GetUpFromBedState_run_fc;
const STATECONTROLLER M04_M04_Medicalwingpatient_GetUpFromBedState;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_IdleState_run_fc;
const STATECONTROLLER M04_M04_Medicalwingpatient_IdleState;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_PanicState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_PanicState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_PanicState_run_fc;
const STATECONTROLLER M04_M04_Medicalwingpatient_PanicState;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_root_run_fc;
const STATECONTROLLER M04_M04_Medicalwingpatient_root;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_LieInBedState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_LieInBedState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_LieInBedState_run_fc;
const STATECONTROLLER M04_M04_Medicalwingpatient_LieInBedState;
f32 M04_M04_Medicalwingpatient_BangOnDoorState_enter(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_BangOnDoorState_destroy(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_BangOnDoorState_run(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_root_enter(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_root_destroy(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_GetUpFromBedState_destroy(ScriptState *pSS);
void M04_M04_Medicalwingpatient_GetUpFromBedState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Medicalwingpatient_GetUpFromBedState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Medicalwingpatient_GetUpFromBedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Medicalwingpatient_GetUpFromBedState_run(ScriptState *pSS);
void M04_M04_Medicalwingpatient_Imports(ScriptState *pSS);
void M04_M04_Medicalwingpatient_IdleState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Medicalwingpatient_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Medicalwingpatient_IdleState_run(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_ReactToSuspiciousPerception(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_ReactToThreateningPerception(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_PanicState_enter(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_PanicState_destroy(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_PanicState_run(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_root_run(ScriptState *pSS);
void M04_M04_Medicalwingpatient_StaticImports(ScriptState *pSS);
void M04_M04_Medicalwingpatient_Initialize(void);
f32 M04_M04_Medicalwingpatient_LieInBedState_enter(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_LieInBedState_destroy(ScriptState *pSS);
f32 M04_M04_Medicalwingpatient_LieInBedState_run(ScriptState *pSS);
void M04_M04_Medicalwingpatient_UnpackResources(ScriptState *pSS);
void M04_M04_Medicalwingpatient_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Medicalwingpatient_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &M04_M04_Medicalwingpatient_ReactToSuspiciousPerception_fc,
    &M04_M04_Medicalwingpatient_ReactToThreateningPerception_fc,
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
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M04_M04_Medicalwingpatient_virtual_states[] = {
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
    &M04_M04_Medicalwingpatient_PanicState,
    &M04_M04_Medicalwingpatient_LieInBedState,
};
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_BangOnDoorState_enter_fc = { M04_M04_Medicalwingpatient_BangOnDoorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_BangOnDoorState_destroy_fc = { M04_M04_Medicalwingpatient_BangOnDoorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_BangOnDoorState_run_fc = { M04_M04_Medicalwingpatient_BangOnDoorState_run, sizeof(M04_M04_Medicalwingpatient_BangOnDoorState_run_Frame), SC_LOCALS_SIZE(M04_M04_Medicalwingpatient_BangOnDoorState_run_Frame, resultFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_root_enter_fc = { M04_M04_Medicalwingpatient_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_root_destroy_fc = { M04_M04_Medicalwingpatient_root_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_GetUpFromBedState_destroy_fc = { M04_M04_Medicalwingpatient_GetUpFromBedState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_GetUpFromBedState_run_fc = { M04_M04_Medicalwingpatient_GetUpFromBedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_IdleState_run_fc = { M04_M04_Medicalwingpatient_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_ReactToSuspiciousPerception_fc = { M04_M04_Medicalwingpatient_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_ReactToThreateningPerception_fc = { M04_M04_Medicalwingpatient_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_PanicState_enter_fc = { M04_M04_Medicalwingpatient_PanicState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_PanicState_destroy_fc = { M04_M04_Medicalwingpatient_PanicState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_PanicState_run_fc = { M04_M04_Medicalwingpatient_PanicState_run, sizeof(M04_M04_Medicalwingpatient_PanicState_run_Frame), SC_LOCALS_SIZE(M04_M04_Medicalwingpatient_PanicState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_root_run_fc = { M04_M04_Medicalwingpatient_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_LieInBedState_enter_fc = { M04_M04_Medicalwingpatient_LieInBedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_LieInBedState_destroy_fc = { M04_M04_Medicalwingpatient_LieInBedState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Medicalwingpatient_LieInBedState_run_fc = { M04_M04_Medicalwingpatient_LieInBedState_run, sizeof(M04_M04_Medicalwingpatient_LieInBedState_run_Frame), SC_LOCALS_SIZE(M04_M04_Medicalwingpatient_LieInBedState_run_Frame, resultFlags), 0 };
static unsigned short M04_M04_Medicalwingpatient_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M04_M04_Medicalwingpatient_Variables, savedState), SC_MEMBER_END(M04_M04_Medicalwingpatient_Variables, savedState), FIXUP_END };
const STATECONTROLLER M04_M04_Medicalwingpatient_root = { &M04_M04_Medicalwingpatient_root_run_fc, &M04_M04_Medicalwingpatient_root_enter_fc, &M04_M04_Medicalwingpatient_root_destroy_fc, 0, M04_M04_Medicalwingpatient_functions, 1, 5, &Alllevels_Civilian_root, M04_M04_Medicalwingpatient_root_strings };
const STATECONTROLLER M04_M04_Medicalwingpatient_BangOnDoorState = { &M04_M04_Medicalwingpatient_BangOnDoorState_run_fc, &M04_M04_Medicalwingpatient_BangOnDoorState_enter_fc, &M04_M04_Medicalwingpatient_BangOnDoorState_destroy_fc, 0, M04_M04_Medicalwingpatient_functions, 2, 5, &M04_M04_Medicalwingpatient_root, 0 };
const STATECONTROLLER M04_M04_Medicalwingpatient_GetUpFromBedState = { &M04_M04_Medicalwingpatient_GetUpFromBedState_run_fc, 0, &M04_M04_Medicalwingpatient_GetUpFromBedState_destroy_fc, M04_M04_Medicalwingpatient_GetUpFromBedState_messages, M04_M04_Medicalwingpatient_functions, 2, 5, &M04_M04_Medicalwingpatient_root, 0 };
const STATECONTROLLER M04_M04_Medicalwingpatient_IdleState = { &M04_M04_Medicalwingpatient_IdleState_run_fc, 0, 0, M04_M04_Medicalwingpatient_IdleState_messages, M04_M04_Medicalwingpatient_functions, 2, 5, &M04_M04_Medicalwingpatient_root, 0 };
const STATECONTROLLER M04_M04_Medicalwingpatient_PanicState = { &M04_M04_Medicalwingpatient_PanicState_run_fc, &M04_M04_Medicalwingpatient_PanicState_enter_fc, &M04_M04_Medicalwingpatient_PanicState_destroy_fc, 0, M04_M04_Medicalwingpatient_functions, 2, 5, &M04_M04_Medicalwingpatient_root, 0 };
const STATECONTROLLER M04_M04_Medicalwingpatient_LieInBedState = { &M04_M04_Medicalwingpatient_LieInBedState_run_fc, &M04_M04_Medicalwingpatient_LieInBedState_enter_fc, &M04_M04_Medicalwingpatient_LieInBedState_destroy_fc, 0, M04_M04_Medicalwingpatient_functions, 2, 5, &M04_M04_Medicalwingpatient_root, 0 };
static const SCRIPTIMPORT M04_M04_Medicalwingpatient_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Medicalwingpatient_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Medicalwingpatient = {
    "M04_M04_Medicalwingpatient",
    sizeof(M04_M04_Medicalwingpatient_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M04_M04_Medicalwingpatient_root,
    &__ob_script_Alllevels_Civilian,
    M04_M04_Medicalwingpatient_virtual_states,
    0,
    M04_M04_Medicalwingpatient_Initialize,
    M04_M04_Medicalwingpatient_statics,
    M04_M04_Medicalwingpatient_Imports,
    M04_M04_Medicalwingpatient_StaticImports,
    M04_M04_Medicalwingpatient_UnpackResources,
    M04_M04_Medicalwingpatient_UnpackStaticResources,
    M04_M04_Medicalwingpatient_properties
};

enum { VState_DeadState = 3 };

f32 M04_M04_Medicalwingpatient_BangOnDoorState_enter(ScriptState *pSS) {
    volatile Alllevels_Perceptionconverter_StorePerception_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        next = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        next->type = ePerceptionType_InterestPoint;
        next->level = eInterestlevel_Suspicious;
        next->target = 0;
        next->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M04_M04_Medicalwingpatient_BangOnDoorState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Medicalwingpatient_BangOnDoorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Medicalwingpatient_BangOnDoorState_run(ScriptState *pSS) {
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        ApproachResult result;
        u8 faceTarget : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        ApproachResult approachResult;
        v3 direction;
        v3 position;
    } DoorFrame;
    typedef char check_door_frame_layout[(sizeof(void *) != 4 || sizeof(DoorFrame) == 0x34) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end, landing, speed, start;
        anim clip;
        v3 direction, position;
    } InterpolatedPlaybackArguments;
    typedef char check_playback_layout[(sizeof(void *) != 4 || sizeof(InterpolatedPlaybackArguments) == 0x44) ? 1 : -1];
    enum {
        Turned = 1,
        PlaybackFinished = 0x100,
        PlayOnce = 1,
        IdleSlot = 3,
        TurnToTargetSlot = 50
    };
    u16 frameSize = sizeof(InterpolatedPlaybackArguments);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Medicalwingpatient_Variables *variables = pSS->m_pScriptVariables;
    DoorFrame *door = (DoorFrame *)pFrame;
    const FUNCTIONCONTROLLER *const *table;
    u16 requiredSize;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        table = (const FUNCTIONCONTROLLER *const *)pSS->m_pFunctionsVirtualTable;
        requiredSize = table[IdleSlot]->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        requiredSize = table[TurnToTargetSlot]->m_lInputSize;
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
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->target = variables->doorSpot;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile DoorFrame *)pFrame)->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = variables->doorSpot;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, TurnToTargetSlot));
        return SC_CONTINUE;
    case 3:
        door->resultFlags = (door->resultFlags & ~Turned) |
            (((const TurnArguments *)pFrame->m_pNextVariables)->turned & Turned);
        ScriptImports.Zgeom__Getposdir(variables->doorSpot, &door->position, &door->direction);
        variables->idleState = &M04_M04_Medicalwingpatient_LieInBedState;
        {
            volatile DoorFrame *vargs = (volatile DoorFrame *)door;
            vargs->direction.x = -vargs->direction.x;
            vargs->direction.y = -vargs->direction.y;
            vargs->direction.z = -vargs->direction.z;
        }
    case 4:
    case 5:
    case 14:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6: {
        volatile InterpolatedPlaybackArguments *playback =
            (volatile InterpolatedPlaybackArguments *)pFrame->m_pNextVariables;
        playback->clip = variables->bangDoorClip;
        playback->position = ((volatile DoorFrame *)door)->position;
        playback->direction = ((volatile DoorFrame *)door)->direction;
        playback->landing = 10.0f;
        playback->start = 0.0f;
        playback->end = -1.0f;
        playback->speed = 1.0f;
        playback->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc);
        return SC_CONTINUE;
    }
    case 7:
    case 8:
    case 9:
    case 11:
        if (!(variables->status & PlaybackFinished) && !ScriptImports.Silevelcontrol__Isdooropen(variables->door) &&
            !(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->doorTrigger) <= 300.0f)) {
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10:
            pFrame->m_lFunctionIndex = 11;
            return 0.0f;
        }
    case 12:
        if (ScriptImports.Silevelcontrol__Isdooropen(variables->door) ||
            ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->doorTrigger) <= 300.0f) {
            ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M04_M04_Medicalwingpatient_PanicState;
            __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return ScriptImports.Engine__Random() * 3.0f;
    case 15:
        __ob_rt_call(pSS, pFrame, 16, SC_VIRTUAL_FUNCTION(pSS, IdleSlot));
        return SC_CONTINUE;
    case 16:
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

f32 M04_M04_Medicalwingpatient_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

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
        pScriptVariables->savedState = 0;
        pScriptVariables->sitDownClip = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Sit/SitDownFront");
        pScriptVariables->getUpClip = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Sit/GetUpFront");
        pScriptVariables->getUpFrontFastAnim = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/Sit/GetUpFrontFast");
        pScriptVariables->dopedClip = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/_Special/SitDopedBed");
        pScriptVariables->bangDoorClip = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/_Special/Bang_Door");
        pScriptVariables->panicClip = ScriptImports.Zlink__Getanim((*(ScriptReference *)&pSS->m_rThis), "/AI/Panic");
        pScriptVariables->panicStart = 0.0f;
        pScriptVariables->lyingInBed = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Medicalwingpatient_root_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Medicalwingpatient_GetUpFromBedState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Medicalwingpatient_GetUpFromBedState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M04_M04_Medicalwingpatient_GetUpFromBedState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M04_M04_Medicalwingpatient_GetUpFromBedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        M04_M04_Medicalwingpatient_GetUpFromBedState_on_lnkanimend(pSS, msg, pData);
        return;
    }
    M04_M04_Medicalwingpatient_GetUpFromBedState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Medicalwingpatient_GetUpFromBedState_run_Children;

f32 M04_M04_Medicalwingpatient_GetUpFromBedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    sptr savedState;
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Medicalwingpatient_GetUpFromBedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Medicalwingpatient_GetUpFromBedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->getUpFrontFastAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        savedState = ((sptr)pScriptVariables->savedState);
        pScriptVariables->lyingInBed = 0;
        if (savedState != 0) {
            *(sptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = savedState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

void M04_M04_Medicalwingpatient_Imports(ScriptState *pSS) {
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->doorSpot, sizeof(pScriptVariables->doorSpot));
    SF.Input(&pScriptVariables->approachTarget, sizeof(pScriptVariables->approachTarget));
    SF.Input(&pScriptVariables->panicSpot, sizeof(pScriptVariables->panicSpot));
    SF.Input(&pScriptVariables->door, sizeof(pScriptVariables->door));
    SF.Input(&pScriptVariables->doorTrigger, sizeof(pScriptVariables->doorTrigger));
}

void M04_M04_Medicalwingpatient_IdleState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M04_M04_Medicalwingpatient_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    M04_M04_Medicalwingpatient_IdleState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M04_M04_Medicalwingpatient_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 inputSize;
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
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
        pFrame->m_lFunctionIndex = 2;
        return 15.0f;
    case 2:
        pScriptVariables->idleState = &M04_M04_Medicalwingpatient_LieInBedState;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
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

f32 M04_M04_Medicalwingpatient_ReactToSuspiciousPerception(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Medicalwingpatient_PanicState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Medicalwingpatient_ReactToThreateningPerception(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Medicalwingpatient_PanicState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Medicalwingpatient_PanicState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->panicStart = ScriptImports.Engine__Gettime();
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Medicalwingpatient_PanicState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->panicStart = 0.0f;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
} M04_M04_Medicalwingpatient_PanicState_run_Children;

f32 M04_M04_Medicalwingpatient_PanicState_run(ScriptState *pSS) {
    enum { InteractionFrameSize = sizeof(M04_M04_Medicalwingpatient_PanicState_run_Children),
        LoopAnimation = 1,
        IdleSlot = 3 };
    u16 frameSize = InteractionFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Medicalwingpatient_PanicState_run_Frame *frame = (M04_M04_Medicalwingpatient_PanicState_run_Frame *)pFrame;
    const M04_M04_Medicalwingpatient_Variables *variables = pSS->m_pScriptVariables;
    u16 requiredSize;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, IdleSlot)->m_lInputSize;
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
    case 1: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->panicSpot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->approachResult =
            ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
    case 3:
    case 4:
    case 6:
        if (!(ScriptImports.Engine__Gettime() >= variables->panicStart + 30.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->panicClip;
            args->playbackMode = LoopAnimation;
        }
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, IdleSlot));
        return SC_CONTINUE;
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

f32 M04_M04_Medicalwingpatient_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Medicalwingpatient_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Medicalwingpatient_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Medicalwingpatient_StaticImports(ScriptState *pSS) {
}

void M04_M04_Medicalwingpatient_Initialize(void) {
}

f32 M04_M04_Medicalwingpatient_LieInBedState_enter(ScriptState *pSS) {
    volatile Alllevels_Perceptionconverter_StorePerception_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        next = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        next->type = ePerceptionType_InterestPoint;
        next->level = eInterestlevel_Suspicious;
        next->target = 0;
        next->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M04_M04_Medicalwingpatient_LieInBedState;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Medicalwingpatient_LieInBedState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const STATECONTROLLER *nextStateController;
    M04_M04_Medicalwingpatient_Variables *pScriptVariables;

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
        nextStateController = pSS->m_pNextStateController;
        pScriptVariables->savedState = nextStateController;
        if ((pScriptVariables->patientFlags & 1) && nextStateController != SC_VIRTUAL_STATE(pSS, VState_DeadState)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Medicalwingpatient_GetUpFromBedState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M04_M04_Medicalwingpatient_LieInBedState_run_Children;

f32 M04_M04_Medicalwingpatient_LieInBedState_run(ScriptState *pSS) {
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        ApproachResult approachResult;
    } BedFrame;
    enum { ApproachFrameSize = sizeof(M04_M04_Medicalwingpatient_LieInBedState_run_Children),
        Turned = 1,
        LoopAnimation = 1,
        IdleSlot = 3,
        TurnToTargetSlot = 50 };
    u16 frameSize = ApproachFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Medicalwingpatient_Variables *variables = pSS->m_pScriptVariables;
    M04_M04_Medicalwingpatient_LieInBedState_run_Frame *bed = (M04_M04_Medicalwingpatient_LieInBedState_run_Frame *)pFrame;
    const FUNCTIONCONTROLLER *const *table;
    u16 requiredSize;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        table = (const FUNCTIONCONTROLLER *const *)pSS->m_pFunctionsVirtualTable;
        requiredSize = table[IdleSlot]->m_lInputSize;
        if (requiredSize > frameSize) {
            frameSize = requiredSize;
        }
        requiredSize = table[TurnToTargetSlot]->m_lInputSize;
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
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = variables->approachTarget;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile BedFrame *)pFrame)->approachResult = ((ApproachResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->target = variables->approachTarget;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, TurnToTargetSlot));
        return SC_CONTINUE;
    case 3:
        bed->resultFlags = (bed->resultFlags & ~Turned) |
            (((Alllevels_Basefunc_CopyActorToReference_Frame *)pFrame->m_pNextVariables)->result & Turned);
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->sitDownClip;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        variables->lyingInBed = 1;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->dopedClip;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->dopedClip;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->dopedClip;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = variables->getUpClip;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 8:
        variables->lyingInBed = 0;
        variables->idleState = &M04_M04_Medicalwingpatient_BangOnDoorState;
        __ob_rt_call(pSS, pFrame, 9, SC_VIRTUAL_FUNCTION(pSS, IdleSlot));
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

void M04_M04_Medicalwingpatient_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Medicalwingpatient_UnpackStaticResources(ScriptState *pSS) {
}
