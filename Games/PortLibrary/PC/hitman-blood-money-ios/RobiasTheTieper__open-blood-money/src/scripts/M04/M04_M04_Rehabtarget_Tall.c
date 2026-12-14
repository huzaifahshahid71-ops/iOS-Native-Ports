#include "openblood/decompiled.h"
#include "M04_M04_Rehabtargetbase.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M04_M04_REHABTARGET_TALL_VARIABLES \
    M04_M04_REHABTARGETBASE_VARIABLES \
    union { \
        s32 tallTargetFlags; \
        struct { \
            u8 actionPending : 1; \
            u8 eventCameraShown : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    u8 unknown314[4]; \
    f32 cookStartTime; \
    REF stoveMarker; \
    REF activateTarget; \
    REF activityItem; \
    REF activitySpot; \
    REF panItem; \
    v3 spotDirection; \
    v3 spotPosition; \
    v3 panDirection; \
    v3 panPosition;

typedef struct {
    M04_M04_REHABTARGET_TALL_VARIABLES
} M04_M04_Rehabtarget_Tall_Variables;
typedef char check_m04_m04_rehabtarget_tall_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Tall_Variables) == 0x360) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 vector;
    s32 stovePositionX;
    s32 stovePositionY;
    s32 stovePositionZ;
} M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Frame;
typedef char check_m04_m04_rehabtarget_tall_cookatstovestate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
} M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_Frame;
typedef char check_m04_m04_rehabtarget_tall_drinksecretfloorstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 detachResult;
    u8 unknown15[2];
    u8 unknown17;
} M04_M04_Rehabtarget_Tall_UsePanState_destroy_Frame;
typedef char check_m04_m04_rehabtarget_tall_usepanstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Tall_UsePanState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[8];
    v3 stoveDir;
    v3 stovePos;
} M04_M04_Rehabtarget_Tall_UsePanState_run_Frame;
typedef char check_m04_m04_rehabtarget_tall_usepanstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Tall_UsePanState_run_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run_Frame;
typedef char check_m04_m04_rehabtarget_tall_walktowaypointandactivatestate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_root_enter_fc;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_CheckAtTherapist_fc;
extern const SCRIPTCREATOR __ob_script_M04_M04_Rehabtargetbase;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_root;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_F181_fc;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_SitDownState;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState;
void M04_M04_Rehabtargetbase_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_CookAtStoveState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_CookAtStoveState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_CookAtStoveState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Tall_CookAtStoveState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Tall_DrinkSecretFloorState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_UsePanState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_UsePanState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_UsePanState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Tall_UsePanState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_root_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Tall_root;
f32 M04_M04_Rehabtarget_Tall_CookAtStoveState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_CookAtStoveState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_CookAtStoveState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_root_enter(ScriptState *pSS);
void M04_M04_Rehabtarget_Tall_Imports(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_UsePanState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_UsePanState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_UsePanState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run(ScriptState *pSS);
void M04_M04_Rehabtarget_Tall_on_m04_closegas(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtarget_Tall_on_m04_opengas(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtarget_Tall_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Rehabtarget_Tall_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Rehabtarget_Tall_root_run(ScriptState *pSS);
void M04_M04_Rehabtarget_Tall_StaticImports(ScriptState *pSS);
void M04_M04_Rehabtarget_Tall_Initialize(void);
void M04_M04_Rehabtarget_Tall_UnpackResources(ScriptState *pSS);
void M04_M04_Rehabtarget_Tall_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Rehabtarget_Tall_functions[] = {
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
    &M04_M04_Rehabtargetbase_ReactToDamageStatus_fc,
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
    &M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc,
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
    &M04_M04_Rehabtargetbase_F181_fc,
    &M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc,
    &M04_M04_Rehabtargetbase_CheckAtTherapist_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M04_M04_Rehabtarget_Tall_virtual_states[] = {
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
    &M04_M04_Rehabtargetbase_SeekTherapistState,
    &M04_M04_Rehabtargetbase_SitDownState,
    &M04_M04_Rehabtarget_Tall_CookAtStoveState,
    &M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState,
};
enum {
    VState_DeadState = 3
};
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_CookAtStoveState_enter_fc = { M04_M04_Rehabtarget_Tall_CookAtStoveState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_CookAtStoveState_destroy_fc = { M04_M04_Rehabtarget_Tall_CookAtStoveState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_CookAtStoveState_run_fc = { M04_M04_Rehabtarget_Tall_CookAtStoveState_run, sizeof(M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Frame, vector), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_root_enter_fc = { M04_M04_Rehabtarget_Tall_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_enter_fc = { M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_destroy_fc = { M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_fc = { M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run, sizeof(M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_UsePanState_enter_fc = { M04_M04_Rehabtarget_Tall_UsePanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_UsePanState_destroy_fc = { M04_M04_Rehabtarget_Tall_UsePanState_destroy, sizeof(M04_M04_Rehabtarget_Tall_UsePanState_destroy_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Tall_UsePanState_destroy_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_UsePanState_run_fc = { M04_M04_Rehabtarget_Tall_UsePanState_run, sizeof(M04_M04_Rehabtarget_Tall_UsePanState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Tall_UsePanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run_fc = { M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run, sizeof(M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Tall_root_run_fc = { M04_M04_Rehabtarget_Tall_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Tall_root = { &M04_M04_Rehabtarget_Tall_root_run_fc, &M04_M04_Rehabtarget_Tall_root_enter_fc, 0, 0, M04_M04_Rehabtarget_Tall_functions, 1, 6, &M04_M04_Rehabtargetbase_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Tall_CookAtStoveState = { &M04_M04_Rehabtarget_Tall_CookAtStoveState_run_fc, &M04_M04_Rehabtarget_Tall_CookAtStoveState_enter_fc, &M04_M04_Rehabtarget_Tall_CookAtStoveState_destroy_fc, 0, M04_M04_Rehabtarget_Tall_functions, 2, 6, &M04_M04_Rehabtarget_Tall_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Tall_DrinkSecretFloorState = { &M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_fc, &M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_enter_fc, &M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_destroy_fc, 0, M04_M04_Rehabtarget_Tall_functions, 2, 6, &M04_M04_Rehabtarget_Tall_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Tall_UsePanState = { &M04_M04_Rehabtarget_Tall_UsePanState_run_fc, &M04_M04_Rehabtarget_Tall_UsePanState_enter_fc, &M04_M04_Rehabtarget_Tall_UsePanState_destroy_fc, 0, M04_M04_Rehabtarget_Tall_functions, 2, 6, &M04_M04_Rehabtarget_Tall_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState = { &M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run_fc, 0, 0, 0, M04_M04_Rehabtarget_Tall_functions, 2, 6, &M04_M04_Rehabtarget_Tall_root, 0 };
static const SCRIPTIMPORT M04_M04_Rehabtarget_Tall_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Rehabtarget_Tall_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Rehabtarget_Tall = {
    "M04_M04_Rehabtarget_Tall",
    sizeof(M04_M04_Rehabtarget_Tall_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M04_M04_Rehabtarget_Tall_root,
    &__ob_script_M04_M04_Rehabtargetbase,
    M04_M04_Rehabtarget_Tall_virtual_states,
    M04_M04_Rehabtarget_Tall_ProcessMessage,
    M04_M04_Rehabtarget_Tall_Initialize,
    M04_M04_Rehabtarget_Tall_statics,
    M04_M04_Rehabtarget_Tall_Imports,
    M04_M04_Rehabtarget_Tall_StaticImports,
    M04_M04_Rehabtarget_Tall_UnpackResources,
    M04_M04_Rehabtarget_Tall_UnpackStaticResources,
    M04_M04_Rehabtarget_Tall_properties
};

f32 M04_M04_Rehabtarget_Tall_CookAtStoveState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Tall_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->visionSuppressed = 1;
        pScriptVariables->hearingSuppressed = 1;
        pScriptVariables->upperBodyLocked = 1;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Tall_CookAtStoveState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Incaccidentkill(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Children;

f32 M04_M04_Rehabtarget_Tall_CookAtStoveState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Frame *frame;
    volatile M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Frame *vframe;
    volatile Alllevels_Basefunc_StartEventCamera_Frame *next;
    LocalVarEntry *child;
    M04_M04_Rehabtarget_Tall_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Frame *)pFrame;
    vframe = (volatile M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Rehabtarget_Tall_CookAtStoveState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->flags & 0x8000)) {
            next = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)pFrame->m_pNextVariables;
            next->subject = pSS->m_rThis;
            next->type = eEventCameraType_TopView;
            next->priority = 3;
            next->duration = 5.0f;
            next->lookAt = pSS->m_rThis;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 2:
        ScriptImports.Zgeom__Getposdir(pScriptVariables->stoveMarker, (v3 *)&frame->stovePositionX, &frame->vector);
        vframe->vector.x = -vframe->vector.x;
        vframe->vector.y = -vframe->vector.y;
        vframe->vector.z = -vframe->vector.z;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->cookStartAnim;
        *(volatile s32 *)&((Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables)->pos.x = vframe->stovePositionX;
        *(volatile s32 *)&((Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables)->pos.y = vframe->stovePositionY;
        *(volatile s32 *)&((Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables)->pos.z = vframe->stovePositionZ;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            args->dir = vframe->vector;
            args->blendOut = 30.0f;
            args->start = 0.0f;
            args->blendIn = 30.0f;
            args->blendInFrames = 1.0f;
            args->flags = 1;
            args->followUp = NULL;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        SF.SendCommand(pScriptVariables->activateTarget, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M04_M04_Rehabtarget_Tall_root_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(LocalVarEntry) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Rehabtarget_Tall_Variables *variables = pSS->m_pScriptVariables;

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
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M04_M04_Rehabtargetbase_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->seekingTherapist = "M04/Oneliners/TargetToHMSeekingTherapist/M04_TTHMST_03RehabTargThree";
        variables->therapistGreeting = "M04/Oneliners/TargetToHMAsTherapist/M04_TTHMAT_03RehabTargThree";
        variables->monologue = "M04/Oneliners/TherapyMonologues/M04_TM_03RehabTargThree";
        variables->dissatisfaction = "M04/Oneliners/TherapyDissatisfaction/M04_TD_03RehabTargThree";
        variables->identification = "M04/Oneliners/TherapyHMIdentification/M04_THMID_03RehabTargThree";
        variables->actionPending = 0;
        variables->eventCameraShown = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Rehabtarget_Tall_Imports(ScriptState *pSS) {
    M04_M04_Rehabtarget_Tall_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M04_M04_Rehabtargetbase_Imports(pSS);
    SF.Input(&pScriptVariables->activityItem, sizeof(pScriptVariables->activityItem));
    SF.Input(&pScriptVariables->activitySpot, sizeof(pScriptVariables->activitySpot));
    SF.Input(&pScriptVariables->stoveMarker, sizeof(pScriptVariables->stoveMarker));
    SF.Input(&pScriptVariables->panItem, sizeof(pScriptVariables->panItem));
    SF.Input(&pScriptVariables->activateTarget, sizeof(pScriptVariables->activateTarget));
}

f32 M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_deactivate, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation;
} M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_Children;

f32 M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run(ScriptState *pSS) {
    typedef volatile struct {
        LocalVarEntry header;
        u8 unknown[4];
        u8 runFollowUp : 1;
        u8 unknown2[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_layout[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
    } InteractionResult;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord spotApproachResult;
        ScriptArgumentWord returnApproachResult;
    } ActivityFrame;
    typedef char check_activity_frame_layout[(sizeof(void *) != 4 || sizeof(ActivityFrame) == 0x1C) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M04_M04_Rehabtarget_Tall_DrinkSecretFloorState_run_Children) };
    LocalVarEntry *pFrame;
    u16 frameSize = ChildFrameSize;
    const M04_M04_Rehabtarget_Tall_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    volatile ActivityFrame *vframe = (volatile ActivityFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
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
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->activitySpot;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->spotApproachResult =
            ((const InteractionResult *)pFrame->m_pNextVariables)->result;
        {
            volatile M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame *args = (volatile M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_Frame *)pFrame->m_pNextVariables;
            args->item = variables->activityItem;
            args->seat = variables->activitySpot;
            args->position = variables->spotPosition;
            args->direction = variables->spotDirection;
        }
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc);
        return SC_CONTINUE;
    case 3: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->currentWaypoint;
        arguments->callback = NULL;
        arguments->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        vframe->returnApproachResult =
            ((const volatile InteractionResult *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pSS->m_rThis, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        } else {
            goto resume;
        }
    }
    return 0.0f;
}

f32 M04_M04_Rehabtarget_Tall_UsePanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;
    M04_M04_Rehabtarget_Tall_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_deactivate, NULL, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zgeom__Getposdir(pScriptVariables->panItem, &pScriptVariables->panPosition, &pScriptVariables->panDirection);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Tall_UsePanState_destroy(ScriptState *pSS) {
    Alllevels_Human_DetachItemFromLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Tall_UsePanState_destroy_Frame *frame;
    LocalVarEntry *child;
    u32 owner;
    M04_M04_Rehabtarget_Tall_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Rehabtarget_Tall_UsePanState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_DetachItemFromLeftHand_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_DetachItemFromLeftHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->tallTargetFlags & 2) {
            break;
        }
        owner = ScriptImports.Item__Getowner(pScriptVariables->panItem);
        if (owner == pSS->m_rThis) {
            next = (Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables;
            next->actor = owner;
            next->item = pScriptVariables->panItem;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        }
restore_pan_transform:
        ScriptImports.Zgeom__Setposdir(pScriptVariables->panItem, &pScriptVariables->panPosition, &pScriptVariables->panDirection);
        pScriptVariables->upperBodyLocked = 0;
        break;
    case 2:
        frame->detachResult = (frame->detachResult & 0xFE) | (((Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto restore_pan_transform;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Rehabtarget_Tall_UsePanState_run_Children;

f32 M04_M04_Rehabtarget_Tall_UsePanState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct RehabTallVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, currentWaypoint) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, lastVisualFlags)];
        REF currentWaypoint;
        uptr pad_130;
        u8 pad_130Tail[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, cookLoopAnim) - SC_MEMBER_END(M04_M04_Rehabtarget_Tall_Variables, infectionThread)];
        anim cookLoopAnim;
        anim cookStartAnim;
        anim cookStopAnim;
        u8 pad_2CC[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, tallTargetFlags) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, drinkGlobeAnimation)];
        ScriptFlagWord cookFlags;
        u8 pad_314[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, cookStartTime) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, unknown314)];
        f32 cookStartTime;
        REF stoveMarker;
        u8 pad_320[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, panItem) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, activateTarget)];
        REF panItem;
        u8 pad_330[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, panDirection) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Tall_Variables, spotDirection)];
        v3 panDir;
        v3 panPos;
    };
    struct RehabTallFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult leaveMoveResult;
        enum MoveResult approachMoveResult;
        v3 stoveDir;
        v3 stovePos;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct EventCamArgs {
        LocalVarEntry header;
        s32 type;
        f32 duration;
        REF subject;
        REF lookAt;
        s32 priority;
    };
    struct InterpAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 toFrame;
        f32 fromFrame;
        f32 speed;
        s32 startTime;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        u8 pad_2E[2];
        v3 dir;
        v3 pos;
    };
    struct ItemAttachArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    struct AnimCallArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RehabTallVars) == 0x360 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RehabTallFrame) == 0x38 ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Rehabtarget_Tall_UsePanState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct RehabTallVars *vars = (struct RehabTallVars *)pSS->m_pScriptVariables;
    struct RehabTallFrame *frame = (struct RehabTallFrame *)pFrame;
    volatile struct RehabTallFrame *vframe = (volatile struct RehabTallFrame *)pFrame;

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
    case 1: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->stoveMarker;
        move->followUp = NULL;
        move->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachMoveResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        vars->baseFlags.bits.b4 = 1;
        ScriptImports.Zgeom__Getposdir(vars->stoveMarker, &frame->stovePos, &frame->stoveDir);
        vframe->stoveDir.x = -vframe->stoveDir.x;
        vframe->stoveDir.y = -vframe->stoveDir.y;
        vframe->stoveDir.z = -vframe->stoveDir.z;
        if (vars->cookFlags.signedWord & 2) {
            ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M04_M04_Rehabtarget_Tall_CookAtStoveState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        if (!(vars->baseFlags.signedWord & 0x8000) && !(vars->cookFlags.signedWord & 3)) {
            volatile struct EventCamArgs *cam = (volatile struct EventCamArgs *)pFrame->m_pNextVariables;
            cam->lookAt = pSS->m_rThis;
            cam->priority = 3;
            cam->type = 1;
            cam->duration = 10.0f;
            cam->subject = pSS->m_rThis;
            __ob_rt_call_any(pSS, pFrame, 4, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
start_cook:
        {
            volatile struct InterpAnimArgs *interp = (volatile struct InterpAnimArgs *)pFrame->m_pNextVariables;
            interp->clip = vars->cookStartAnim;
            interp->pos = vframe->stovePos;
            interp->dir = vframe->stoveDir;
            interp->fromFrame = 50.0f;
            interp->startTime = 0;
            interp->toFrame = 57.0f;
            interp->speed = 1.0f;
            interp->mode = ANIMCON_StopMatching;
            interp->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 4:
        vars->cookFlags.bits.b0 = 1;
        goto start_cook;
    case 5: {
        volatile struct ItemAttachArgs *attach = (volatile struct ItemAttachArgs *)pFrame->m_pNextVariables;
        attach->actor = pSS->m_rThis;
        attach->item = vars->panItem;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        struct ItemAttachArgs *prev = (struct ItemAttachArgs *)pFrame->m_pNextVariables;
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)prev;
        ((FlagBits8 *)&frame->flags)->b1 = ((FlagBits8 *)&prev->result)->b0;
        playback->clip = vars->cookStartAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 57.0f;
        playback->to = 95.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        vars->cookStartTime = ScriptImports.Engine__Gettime();
    case 8:
    case 9:
    case 11:
        if (!(ScriptImports.Engine__Gettime() >= vars->cookStartTime + 60.0f)) {
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10: {
            volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
            args->clip = vars->cookLoopAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        }
    case 12: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->cookStopAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = 221.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile struct ItemAttachArgs *detach = (volatile struct ItemAttachArgs *)pFrame->m_pNextVariables;
        detach->actor = pSS->m_rThis;
        detach->item = vars->panItem;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile ScriptAnimationSegmentFrame *playback;
        ((FlagBits8 *)&frame->flags)->b0 =
            ((volatile FlagBits8 *)&((struct ItemAttachArgs *)pFrame->m_pNextVariables)->result)->b0;
        ScriptImports.Zgeom__Setposdir(vars->panItem, &vars->panPos, &vars->panDir);
        playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->cookStopAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 221.0f;
        playback->to = 263.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 15: {
        volatile struct MoveObjArgs *move;
        vars->baseFlags.bits.b4 = 0;
        move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->currentWaypoint;
        move->followUp = NULL;
        move->faceTarget = 0;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 16:
        vframe->leaveMoveResult = ((struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pSS->m_rThis, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 17)) {
            return 0.0f;
        }
    case 17:
        __ob_rt_call(pSS, pFrame, 18, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 18:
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

f32 M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState_run(ScriptState *pSS) {
    typedef enum { ApproachCouldNotStart = 1,
        ApproachComplete = 2 } ApproachResult;
    typedef struct {
        LocalVarEntry header;
        ApproachResult approachResult;
    } ApproachResultFrame;
    enum { ApproachFrameSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame),
        IdleSlot = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M04_M04_Rehabtarget_Tall_Variables *variables = pSS->m_pScriptVariables;
    u16 frameSize = ApproachFrameSize;
    u16 requiredSize;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        requiredSize = SC_VIRTUAL_FUNCTION(pSS, IdleSlot)->m_lInputSize;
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
        pFrame->m_lFunctionIndex = 2;
        return 30.0f;
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->currentWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ApproachResultFrame *)pFrame)->approachResult = ((ApproachResult)((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        SF.SendCommand(pSS->m_rThis, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, IdleSlot));
        return SC_CONTINUE;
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

void M04_M04_Rehabtarget_Tall_on_m04_closegas(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Rehabtarget_Tall_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->eventCameraShown = 0;
}

void M04_M04_Rehabtarget_Tall_on_m04_opengas(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Rehabtarget_Tall_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->eventCameraShown = 1;
}

void M04_M04_Rehabtarget_Tall_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Tall_DrinkSecretFloorState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    if (payload->event == 2) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Tall_WalkToWaypointAndActivateState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    if (payload->event == 3) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Tall_UsePanState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_9:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_9;
        }
    }
    SF.Free(stateFrame);
}

void M04_M04_Rehabtarget_Tall_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m04_opengas:
        M04_M04_Rehabtarget_Tall_on_m04_opengas(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M04_M04_Rehabtarget_Tall_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_m04_closegas:
        M04_M04_Rehabtarget_Tall_on_m04_closegas(pSS, msg, pData);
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

f32 M04_M04_Rehabtarget_Tall_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Rehabtarget_Tall_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Rehabtargetbase_WaitToMoveState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Rehabtarget_Tall_StaticImports(ScriptState *pSS) {
}

void M04_M04_Rehabtarget_Tall_Initialize(void) {
}

void M04_M04_Rehabtarget_Tall_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Rehabtarget_Tall_UnpackStaticResources(ScriptState *pSS) {
}
