#include "openblood/decompiled.h"
#include "payloads.h"
#include "M12_M12_Marinebase.h"
#include "module-support.h"
#include "M12_M12_Guardbase.h"

#define M12_M12_MARINECAMERAGUARD_VARIABLES \
    M12_M12_MARINEBASE_VARIABLES \
    union { \
        u32 cameraGuardFlags; \
        struct { \
            u8 playDeskAnimation : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF deskPath; \
    REF importedRef32C; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followUpState; \
    REF lookTarget; \
    REF guards; \
    REF alarmTargets;

typedef struct {
    M12_M12_MARINECAMERAGUARD_VARIABLES
} M12_M12_Marinecameraguard_Variables;
typedef char check_m12_m12_marinecameraguard_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Marinecameraguard_Variables) == 0x340) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M12_M12_Marinecameraguard_WalkToPostState_run_Frame;
typedef char check_m12_m12_marinecameraguard_walktopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinecameraguard_WalkToPostState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitResults;
    u8 unknown15[7];
} M12_M12_Marinecameraguard_SitAtDeskState_run_Frame;
typedef char check_m12_m12_marinecameraguard_sitatdeskstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Marinecameraguard_SitAtDeskState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_WarnAboutTrespassing_fc;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
extern const STATECONTROLLER Alllevels_Civilian_IdleState;
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskHitmanState;
extern const STATECONTROLLER Alllevels_Guard_WalkToBodyToBagState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_FinishQuartersTask_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_DenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetupFriskOperation_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskSearchState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Guard_KeyholeReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RespondToTrespassingHitman_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PutAwaySecurityDevice_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Guard_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_MoveToWarnedActor_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_OnFriskWeaponWaitFailed_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PlayFriskOkAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StartFrisk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleFriskFailure_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_AfterFriskTurn_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakAttackingPain_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakTrespassWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskOk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ShouldDenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskStart_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpProjectileWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskConfiscate_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWontStandStillWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StoreConfiscatedWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportDeadBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportCorpseVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToDroppedWeapon_fc;
extern const STATECONTROLLER Alllevels_Guard_StoreHeldWeaponState;
extern const STATECONTROLLER Alllevels_Guard_DeliverItemToStorageState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomFriendlyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetReactionLevels_fc;
extern const STATECONTROLLER Alllevels_Guard_NotorietyResponseState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleSurrenderWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRandomSpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SearchAroundCovers_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAngryMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomHappyMood_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyVisualPerception_fc;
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
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_root_enter_fc;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayRandomTalkGesture_fc;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_PlayTalkingAnimation_fc;
extern const STATECONTROLLER M12_M12_Marinebase_RespondToAlarmState;
extern const SCRIPTCREATOR __ob_script_M12_M12_Marinebase;
extern const STATECONTROLLER M12_M12_Marinebase_root;
extern const FUNCTIONCONTROLLER M12_M12_Marinebase_SetAlertLevel_fc;
void M12_M12_Marinebase_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_root_run_fc;
const STATECONTROLLER M12_M12_Marinecameraguard_root;
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_WalkToPostState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_WalkToPostState_run_fc;
const STATECONTROLLER M12_M12_Marinecameraguard_WalkToPostState;
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_SitAtDeskState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_SitAtDeskState_run_fc;
const STATECONTROLLER M12_M12_Marinecameraguard_SitAtDeskState;
f32 M12_M12_Marinecameraguard_root_enter(ScriptState *pSS);
void M12_M12_Marinecameraguard_Imports(ScriptState *pSS);
void M12_M12_Marinecameraguard_on_cameraperception(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinecameraguard_on_securitycamera_activate(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinecameraguard_on_securitycamera_deactivate(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinecameraguard_on_securitycamera_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinecameraguard_on_securitycamera_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinecameraguard_on_securitycamera_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Marinecameraguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Marinecameraguard_root_run(ScriptState *pSS);
void M12_M12_Marinecameraguard_StaticImports(ScriptState *pSS);
void M12_M12_Marinecameraguard_Initialize(void);
void M12_M12_Marinecameraguard_UnpackResources(ScriptState *pSS);
void M12_M12_Marinecameraguard_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Marinecameraguard_WalkToPostState_enter(ScriptState *pSS);
f32 M12_M12_Marinecameraguard_WalkToPostState_run(ScriptState *pSS);
f32 M12_M12_Marinecameraguard_SitAtDeskState_enter(ScriptState *pSS);
f32 M12_M12_Marinecameraguard_SitAtDeskState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Marinecameraguard_functions[] = {
    &M12_M12_Marinebase_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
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
    &Alllevels_Guard_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Guard_SetRandomMood_fc,
    &Alllevels_Guard_SetRandomFriendlyMood_fc,
    &Alllevels_Human_SetRandomHappyMood_fc,
    &Alllevels_Human_SetRandomAngryMood_fc,
    &Alllevels_Human_SetRandomDistressedMood_fc,
    &Alllevels_Human_SetRandomAnxiousMood_fc,
    &Alllevels_Human_IsActorBeingPushed_fc,
    &M12_M12_Marinebase_PlayTalkingAnimation_fc,
    &M12_M12_Marinebase_PlayRandomTalkGesture_fc,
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
    &Alllevels_Guard_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Guard_ReactToDroppedWeapon_fc,
    &Alllevels_Guard_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Guard_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &Alllevels_Guard_ReportDeadBody_fc,
    &Alllevels_Guard_ReportCorpseVisible_fc,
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
    &Alllevels_Guard_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Guard_ReactToPerceivedEvent_fc,
    &Alllevels_Guard_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Guard_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Guard_InvestigateDistractionSound_fc,
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Guard_SetReactionLevels_fc,
    &Alllevels_Guard_RespondToTrespassingHitman_fc,
    &Alllevels_Guard_FinishQuartersTask_fc,
    &Alllevels_Guard_StoreConfiscatedWeapon_fc,
    &Alllevels_Guard_SetupFriskOperation_fc,
    &Alllevels_Guard_SpeakFriskWontStandStillWarning_fc,
    &Alllevels_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &Alllevels_Guard_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &Alllevels_Guard_SpeakTrespassWarning_fc,
    &Alllevels_Guard_ShouldDenyAccess_fc,
    &Alllevels_Guard_AfterFriskTurn_fc,
    &Alllevels_Guard_PutAwaySecurityDevice_fc,
    &Alllevels_Guard_MoveToWarnedActor_fc,
    &Alllevels_Guard_StartFrisk_fc,
    &Alllevels_Guard_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
};
static const STATECONTROLLER *const M12_M12_Marinecameraguard_virtual_states[] = {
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
    &Alllevels_Guard_KeyholeReactionState,
    &Alllevels_Civilian_RunToDisturbanceState,
    &Alllevels_Civilian_PerceptionReactionState,
    &Alllevels_Civilian_ThreatReactionState,
    &Alllevels_Guard_WalkToBodyToBagState,
    &Alllevels_Guard_DeliverItemToStorageState,
    &Alllevels_Guard_StoreHeldWeaponState,
    &Alllevels_Guard_WalkToSuitcasePlaceState,
    &Alllevels_Guard_NotorietyResponseState,
    &Alllevels_Guard_FriskSearchState,
    &Alllevels_Guard_FriskHitmanState,
    &M12_M12_Marinebase_RespondToAlarmState,
    &M12_M12_Marinecameraguard_WalkToPostState,
};
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_root_enter_fc = { M12_M12_Marinecameraguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_root_run_fc = { M12_M12_Marinecameraguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_WalkToPostState_enter_fc = { M12_M12_Marinecameraguard_WalkToPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_WalkToPostState_run_fc = { M12_M12_Marinecameraguard_WalkToPostState_run, sizeof(M12_M12_Marinecameraguard_WalkToPostState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinecameraguard_WalkToPostState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_SitAtDeskState_enter_fc = { M12_M12_Marinecameraguard_SitAtDeskState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Marinecameraguard_SitAtDeskState_run_fc = { M12_M12_Marinecameraguard_SitAtDeskState_run, sizeof(M12_M12_Marinecameraguard_SitAtDeskState_run_Frame), SC_LOCALS_SIZE(M12_M12_Marinecameraguard_SitAtDeskState_run_Frame, sitResults), 0 };
const STATECONTROLLER M12_M12_Marinecameraguard_root = { &M12_M12_Marinecameraguard_root_run_fc, &M12_M12_Marinecameraguard_root_enter_fc, 0, 0, M12_M12_Marinecameraguard_functions, 1, 8, &M12_M12_Marinebase_root, 0 };
const STATECONTROLLER M12_M12_Marinecameraguard_WalkToPostState = { &M12_M12_Marinecameraguard_WalkToPostState_run_fc, &M12_M12_Marinecameraguard_WalkToPostState_enter_fc, 0, 0, M12_M12_Marinecameraguard_functions, 2, 8, &M12_M12_Marinecameraguard_root, 0 };
const STATECONTROLLER M12_M12_Marinecameraguard_SitAtDeskState = { &M12_M12_Marinecameraguard_SitAtDeskState_run_fc, &M12_M12_Marinecameraguard_SitAtDeskState_enter_fc, 0, 0, M12_M12_Marinecameraguard_functions, 2, 8, &M12_M12_Marinecameraguard_root, 0 };
static const SCRIPTIMPORT M12_M12_Marinecameraguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Marinecameraguard_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    anim deskAnimation;
    u8 unknown2[58];
} M12_M12_Marinecameraguard_SitAtDeskState_Variables;
typedef char check_m12_m12_marinecameraguard_sitatdeskstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Marinecameraguard_SitAtDeskState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M12_M12_Marinecameraguard_SitAtDeskState_Variables sitAtDeskState;
    M12_M12_Guardbase_StateVariables inherited;
} M12_M12_Marinecameraguard_StateVariables;

const SCRIPTCREATOR __ob_script_M12_M12_Marinecameraguard = {
    "M12_M12_Marinecameraguard",
    sizeof(M12_M12_Marinecameraguard_Variables),
    sizeof(M12_M12_Marinecameraguard_StateVariables),
    &M12_M12_Marinecameraguard_root,
    &__ob_script_M12_M12_Marinebase,
    M12_M12_Marinecameraguard_virtual_states,
    M12_M12_Marinecameraguard_ProcessMessage,
    M12_M12_Marinecameraguard_Initialize,
    M12_M12_Marinecameraguard_statics,
    M12_M12_Marinecameraguard_Imports,
    M12_M12_Marinecameraguard_StaticImports,
    M12_M12_Marinecameraguard_UnpackResources,
    M12_M12_Marinecameraguard_UnpackStaticResources,
    M12_M12_Marinecameraguard_properties
};


f32 M12_M12_Marinecameraguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Marinecameraguard_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Marinebase_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M12_M12_Marinecameraguard_SitAtDeskState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Marinecameraguard_Imports(ScriptState *pSS) {
    u8 importedValue;
    M12_M12_Marinecameraguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M12_M12_Marinebase_Imports(pSS);
    SF.Input(&pScriptVariables->deskPath, sizeof(pScriptVariables->deskPath));
    SF.Input(&pScriptVariables->importedRef32C, sizeof(pScriptVariables->importedRef32C));
    SF.Input(&pScriptVariables->lookTarget, sizeof(pScriptVariables->lookTarget));
    SF.Input(&pScriptVariables->guards, sizeof(pScriptVariables->guards));
    SF.Input(&pScriptVariables->alarmTargets, sizeof(pScriptVariables->alarmTargets));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->playDeskAnimation = importedValue;
    SF.Input(&pScriptVariables->followUpState, sizeof(pScriptVariables->followUpState));
}

void M12_M12_Marinecameraguard_on_cameraperception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF camera;
        ScriptPerception perception;
    } CameraPerception;
    typedef char check_camera_perception[(sizeof(void *) != 4 || sizeof(CameraPerception) == 0x2C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef char check_look_at_arguments[(sizeof(void *) != 4 || sizeof(LookAtArguments) == 0x18) ? 1 : -1];
    const M12_M12_Marinecameraguard_Variables *variables = pSS->m_pScriptVariables;
    const CameraPerception *seen = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(LookAtArguments));
    ZSC_EVENT report;
    ScriptPerception targetSeen;
    ScriptPerception suspicion;
    s8 guardIndex;
    s8 targetIndex;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (seen->perception.level >= eInterestlevel_Strange) {
        if (seen->perception.level >= eInterestlevel_Threatening &&
            seen->perception.source == Alllevels_Perceptionconverter_savedHitman) {
            f32 perceivedAt = seen->perception.time;

            targetSeen.type = ePerceptionType_Radio_TargetLost;
            targetSeen.distance = 0.0f;
            targetSeen.pos = seen->perception.pos;
            targetSeen.source = seen->perception.source;
            targetSeen.level = seen->perception.level;
            targetSeen.dress = seen->perception.dress;
            targetSeen.time = perceivedAt;
            targetSeen.info = ePerceptionInfo_NONE;
            report.pData = &targetSeen;
            report.zmsg = MSG_perception;
        } else {
            f32 perceivedAt = seen->perception.time;

            suspicion.type = ePerceptionType_Radio_TargetLost;
            suspicion.distance = 0.0f;
            suspicion.pos = seen->perception.pos;
            suspicion.source = seen->perception.source;
            suspicion.level = eInterestlevel_Suspicious;
            suspicion.dress = 0;
            suspicion.time = perceivedAt;
            suspicion.info = ePerceptionInfo_NONE;
            report.pData = &suspicion;
            report.zmsg = MSG_perception;
        }
        if (variables->guards != 0 && ScriptImports.Zlist__Getcount(variables->guards) > 0) {
            ScriptImports.Zhm3Securitycamera__Getradiochannel(seen->camera);
            guardIndex = 0;
nextGuard:
            if (guardIndex < ScriptImports.Zlist__Getcount(variables->guards)) {
                ScriptState *guard = SF.GetAlienScriptState(SF.FindScriptStateByRef(
                    ScriptImports.Zlist__Getref(variables->guards, guardIndex), "alllevels.guard"));
                if (guard == NULL) {
                    SF.Sleep(SC_TERMINATE);
                    return;
                }
                SF.SendCommand(guard->m_rThis, report.zmsg, report.pData, pSS->m_rThis);
                guardIndex++;
                goto nextGuard;
            }
        } else {
            ((volatile LookAtArguments *)frame)->target = 0;
            __ob_rt_call(pSS, frame, 8, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            SF.SendCommand(pSS->m_rThis, report.zmsg, report.pData, pSS->m_rThis);
        }
    }
    if (seen->perception.level >= eInterestlevel_Strange && variables->alarmTargets != 0) {
        targetIndex = 0;
nextTarget:
        if (targetIndex < ScriptImports.Zlist__Getcount(variables->alarmTargets)) {
            SF.SendCommand(ScriptImports.Zlist__Getref(variables->alarmTargets, targetIndex),
                MSG_activate, NULL, pSS->m_rThis);
            targetIndex++;
            goto nextTarget;
        }
    }
    SF.Free(frame);
}

void M12_M12_Marinecameraguard_on_securitycamera_activate(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M12_M12_Marinecameraguard_on_securitycamera_deactivate(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF camera;
    } CameraDeactivation;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef char check_look_at_arguments[(sizeof(void *) != 4 || sizeof(LookAtArguments) == 0x18) ? 1 : -1];
    const M12_M12_Marinecameraguard_Variables *variables = pSS->m_pScriptVariables;
    const CameraDeactivation *deactivation = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(LookAtArguments));
    ZSC_EVENT report;
    v3 cameraPosition;
    v3 lowering;
    ScriptPerception perception;
    s8 guardIndex;

    if (frame == NULL) {
        ZDebugBreak();
    }
    ScriptImports.Scene__Getobjectposition(&cameraPosition, deactivation->camera);
    ScriptImports.Math__Vreset(&lowering);
    lowering.y = -2.0f;
    ScriptImports.Math__Vsub(&cameraPosition, &cameraPosition, &lowering);
    perception.type = ePerceptionType_Radio_TargetLost;
    perception.distance = 0.0f;
    perception.pos = cameraPosition;
    perception.source = deactivation->camera;
    perception.level = eInterestlevel_Suspicious;
    perception.dress = 0;
    perception.time = ScriptImports.Engine__Gettime();
    perception.info = ePerceptionInfo_NONE;
    report.pData = &perception;
    report.zmsg = MSG_perception;
    if (variables->guards != 0 && ScriptImports.Zlist__Getcount(variables->guards) > 0) {
        ScriptImports.Zhm3Securitycamera__Getradiochannel(deactivation->camera);
        guardIndex = 0;
nextGuard:
        if (guardIndex < ScriptImports.Zlist__Getcount(variables->guards)) {
            ScriptState *guard = SF.GetAlienScriptState(SF.FindScriptStateByRef(
                ScriptImports.Zlist__Getref(variables->guards, guardIndex), "alllevels.guard"));
            if (guard == NULL) {
                SF.Sleep(SC_TERMINATE);
                return;
            }
            SF.SendCommand(guard->m_rThis, report.zmsg, report.pData, pSS->m_rThis);
            guardIndex++;
            goto nextGuard;
        }
    } else {
        ((LookAtArguments *)frame)->target = 0;
        __ob_rt_call(pSS, frame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        SF.SendCommand(pSS->m_rThis, report.zmsg, report.pData, pSS->m_rThis);
    }
    SF.Free(frame);
}

void M12_M12_Marinecameraguard_on_securitycamera_objectnotvisible(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M12_M12_Marinecameraguard_on_securitycamera_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_securitycamera_objectvisible_Payload *payload = pData;
    Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *callFrame;
    M12_M12_Marinecameraguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        {
            Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *args = (Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *)callFrame;
            args->subject = payload->subject;
            args->flags = payload->flags;
            args->extraFlags = payload->extraFlags;
            args->cameraRef = payload->cameraRef;
        }
        __ob_rt_call(pSS, &callFrame->header, 5, &Alllevels_Perceptionconverter_ClassifyVisualPerception_fc);
    }
    SF.Free(callFrame);
}

void M12_M12_Marinecameraguard_on_securitycamera_objectvisibleupdate(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_securitycamera_objectvisibleupdate_Payload *payload = pData;
    Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *callFrame;
    M12_M12_Marinecameraguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        {
            Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *args = (Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame *)callFrame;
            args->subject = payload->subject;
            args->flags = payload->flags;
            args->extraFlags = payload->extraFlags;
            args->cameraRef = payload->cameraRef;
        }
        __ob_rt_call(pSS, &callFrame->header, 6, &Alllevels_Perceptionconverter_ClassifyVisualPerception_fc);
    }
    SF.Free(callFrame);
}

void M12_M12_Marinecameraguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_securitycamera_objectnotvisible:
        M12_M12_Marinecameraguard_on_securitycamera_objectnotvisible(pSS, msg, pData);
        return;
    case MSG_securitycamera_objectvisible:
        M12_M12_Marinecameraguard_on_securitycamera_objectvisible(pSS, msg, pData);
        return;
    case MSG_cameraperception:
        M12_M12_Marinecameraguard_on_cameraperception(pSS, msg, pData);
        return;
    case MSG_securitycamera_activate:
        M12_M12_Marinecameraguard_on_securitycamera_activate(pSS, msg, pData);
        return;
    case MSG_securitycamera_deactivate:
        M12_M12_Marinecameraguard_on_securitycamera_deactivate(pSS, msg, pData);
        return;
    case MSG_securitycamera_objectvisibleupdate:
        M12_M12_Marinecameraguard_on_securitycamera_objectvisibleupdate(pSS, msg, pData);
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

f32 M12_M12_Marinecameraguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Marinecameraguard_root_enter_fc);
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

void M12_M12_Marinecameraguard_StaticImports(ScriptState *pSS) {
}

void M12_M12_Marinecameraguard_Initialize(void) {
}

void M12_M12_Marinecameraguard_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Marinecameraguard_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Marinecameraguard_WalkToPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Marinecameraguard_WalkToPostState_run_Children;

f32 M12_M12_Marinecameraguard_WalkToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinecameraguard_WalkToPostState_run_Frame *frame;
    LocalVarEntry *child;
    M12_M12_Marinecameraguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Marinecameraguard_WalkToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Marinecameraguard_WalkToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinecameraguard_WalkToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->followUpState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0x14;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Marinecameraguard_SitAtDeskState;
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

f32 M12_M12_Marinecameraguard_SitAtDeskState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Marinecameraguard_SitAtDeskState_Variables *pStateVariables;
    M12_M12_Marinecameraguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->deskAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/Office_Writing");
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_M12_Marinecameraguard_SitAtDeskState_run_Children;

f32 M12_M12_Marinecameraguard_SitAtDeskState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 sitResults;
        ScriptArgumentWord pathResult;
    } DeskFrame;
    typedef char check_desk_frame[(sizeof(void *) != 4 || sizeof(DeskFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 followPath : 1;
        u8 : 7;
        uptr path;
        const FUNCTIONCONTROLLER *arrivalCallback;
    } FollowPathArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        u8 staySeated : 1;
        u8 : 7;
        u8 padding[2];
        s32 bodyPosition;
        s32 durationSeconds;
    } BodyPositionArguments;
    enum { SatBeforePatrol = 1,
        SatAtDesk = 2 };
    enum { SittingBodyPosition = 2,
        SitBeforePatrolSeconds = 30 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    M12_M12_Marinecameraguard_Variables *variables;
    const M12_M12_Marinecameraguard_SitAtDeskState_Variables *state;
    DeskFrame *desk;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
    desk = (DeskFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M12_M12_Marinecameraguard_SitAtDeskState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Marinecameraguard_SitAtDeskState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile FollowPathArguments *followPath = (volatile FollowPathArguments *)pFrame->m_pNextVariables;
        followPath->path = variables->deskPath;
        followPath->arrivalCallback = NULL;
        followPath->followPath = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((volatile DeskFrame *)desk)->pathResult = ((FollowPathArguments *)pFrame->m_pNextVariables)->result;
        if (variables->lookTarget != 0) {
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = variables->lookTarget;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
    case 3:
        if (variables->playDeskAnimation && state->deskAnimation != 0) {
            variables->pullChair = 1;
            variables->savedClip = state->deskAnimation;
        }
        if (((uptr)variables->followUpState) != 0) {
            volatile BodyPositionArguments *sit = (volatile BodyPositionArguments *)pFrame->m_pNextVariables;
            sit->durationSeconds = SitBeforePatrolSeconds;
            variables->idleState = &M12_M12_Marinecameraguard_WalkToPostState;
            sit->bodyPosition = SittingBodyPosition;
            sit->staySeated = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_SitDown_fc);
            return SC_CONTINUE;
        } else {
            volatile BodyPositionArguments *sit = (volatile BodyPositionArguments *)pFrame->m_pNextVariables;
            sit->durationSeconds = 0;
            sit->bodyPosition = SittingBodyPosition;
            sit->staySeated = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_SitDown_fc);
            return SC_CONTINUE;
        }
    case 4:
        ((volatile DeskFrame *)desk)->sitResults = (desk->sitResults & ~SatBeforePatrol) |
            (((const BodyPositionArguments *)pFrame->m_pNextVariables)->succeeded & SatBeforePatrol);
    default:
restart:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 5:
        ((volatile DeskFrame *)desk)->sitResults = (desk->sitResults & ~SatAtDesk) |
            (((const BodyPositionArguments *)pFrame->m_pNextVariables)->succeeded * SatAtDesk);
        goto restart;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}
