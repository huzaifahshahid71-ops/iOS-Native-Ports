#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Guard.h"

#define M10_M10_GUARD_DIALOG_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 dialogFlags; \
        struct { \
            u8 dialogActive : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF meetingPoint; \
    const char *speakerPostfix; \
    const char *partnerPostfix; \
    const char *prefix; \
    REF master; \
    anim standRelaxedAnim; \
    u8 unknown2F6[2]; \
    REF partner2;

typedef struct {
    M10_M10_GUARD_DIALOG_VARIABLES
} M10_M10_Guard_Dialog_Variables;
typedef char check_m10_m10_guard_dialog_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_Variables) == 0x2fc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Guard_Dialog_IsObjectInsideBox_Frame;
typedef char check_m10_m10_guard_dialog_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Guard_Dialog_RandomIntInRange_Frame;
typedef char check_m10_m10_guard_dialog_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 controller;
} M10_M10_Guard_Dialog_DialogFinishedState_enter_Frame;
typedef char check_m10_m10_guard_dialog_dialogfinishedstate_enter_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_DialogFinishedState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Frame;
typedef char check_m10_m10_guard_dialog_walktodialogspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Guard_Dialog_TalkWithPartnerState_run_Frame;
typedef char check_m10_m10_guard_dialog_talkwithpartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_TalkWithPartnerState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Guard_root_enter_fc;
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
extern const SCRIPTCREATOR __ob_script_Alllevels_Guard;
extern const STATECONTROLLER Alllevels_Guard_root;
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
void Alllevels_Guard_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_DialogFinishedState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_DialogFinishedState_run_fc;
const STATECONTROLLER M10_M10_Guard_Dialog_DialogFinishedState;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_ChooseDialogRoleState_run_fc;
const STATECONTROLLER M10_M10_Guard_Dialog_ChooseDialogRoleState;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_MasterWalkToMeetingState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_fc;
const STATECONTROLLER M10_M10_Guard_Dialog_MasterWalkToMeetingState;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_root_run_fc;
const STATECONTROLLER M10_M10_Guard_Dialog_root;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_WalkToDialogSpotState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_WalkToDialogSpotState_run_fc;
const STATECONTROLLER M10_M10_Guard_Dialog_WalkToDialogSpotState;
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_TalkWithPartnerState_run_fc;
const STATECONTROLLER M10_M10_Guard_Dialog_TalkWithPartnerState;
f32 M10_M10_Guard_Dialog_DialogFinishedState_enter(ScriptState *pSS);
f32 M10_M10_Guard_Dialog_DialogFinishedState_run(ScriptState *pSS);
f32 M10_M10_Guard_Dialog_root_enter(ScriptState *pSS);
f32 M10_M10_Guard_Dialog_ChooseDialogRoleState_run(ScriptState *pSS);
void M10_M10_Guard_Dialog_Imports(ScriptState *pSS);
f32 M10_M10_Guard_Dialog_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Guard_Dialog_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Guard_Dialog_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Guard_Dialog_MasterWalkToMeetingState_enter(ScriptState *pSS);
void M10_M10_Guard_Dialog_MasterWalkToMeetingState_on_m10_arrived(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Guard_Dialog_MasterWalkToMeetingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Guard_Dialog_MasterWalkToMeetingState_run(ScriptState *pSS);
void M10_M10_Guard_Dialog_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Guard_Dialog_root_run(ScriptState *pSS);
void M10_M10_Guard_Dialog_StaticImports(ScriptState *pSS);
void M10_M10_Guard_Dialog_Initialize(void);
f32 M10_M10_Guard_Dialog_SetIdleState(ScriptState *pSS);
f32 M10_M10_Guard_Dialog_WalkToDialogSpotState_enter(ScriptState *pSS);
void M10_M10_Guard_Dialog_WalkToDialogSpotState_on_m10_dialogfinished(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Guard_Dialog_WalkToDialogSpotState_on_m10_masterarrived(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Guard_Dialog_WalkToDialogSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Guard_Dialog_WalkToDialogSpotState_run(ScriptState *pSS);
f32 M10_M10_Guard_Dialog_TalkWithPartnerState_run(ScriptState *pSS);
void M10_M10_Guard_Dialog_UnpackResources(ScriptState *pSS);
void M10_M10_Guard_Dialog_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Guard_Dialog_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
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
    &M10_M10_Guard_Dialog_IsObjectInsideBox_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Guard_Dialog_virtual_states[] = {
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
    &M10_M10_Guard_Dialog_MasterWalkToMeetingState,
    &M10_M10_Guard_Dialog_WalkToDialogSpotState,
};
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_DialogFinishedState_enter_fc = { M10_M10_Guard_Dialog_DialogFinishedState_enter, sizeof(M10_M10_Guard_Dialog_DialogFinishedState_enter_Frame), SC_LOCALS_SIZE(M10_M10_Guard_Dialog_DialogFinishedState_enter_Frame, controller), 0 };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_DialogFinishedState_run_fc = { M10_M10_Guard_Dialog_DialogFinishedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_root_enter_fc = { M10_M10_Guard_Dialog_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_ChooseDialogRoleState_run_fc = { M10_M10_Guard_Dialog_ChooseDialogRoleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_RandomIntInRange_fc = { M10_M10_Guard_Dialog_RandomIntInRange, sizeof(M10_M10_Guard_Dialog_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Guard_Dialog_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_IsObjectInsideBox_fc = { M10_M10_Guard_Dialog_IsObjectInsideBox, sizeof(M10_M10_Guard_Dialog_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Guard_Dialog_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_MasterWalkToMeetingState_enter_fc = { M10_M10_Guard_Dialog_MasterWalkToMeetingState_enter, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    ZMSG message;
    u8 unknown16[2];
    void *pData;
    REF master;
    s32 walkResult;
} M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_Frame;
typedef char check_m10_m10_guard_dialog_masterwalktomeetingstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_Frame) == 0x24) ? 1 : -1];
static unsigned short M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_Frame, message), SC_MEMBER_END(M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_fc = { M10_M10_Guard_Dialog_MasterWalkToMeetingState_run, sizeof(M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_Frame), SC_LOCALS_SIZE(M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_Frame, message), M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_root_run_fc = { M10_M10_Guard_Dialog_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *state;
} M10_M10_Guard_Dialog_SetIdleState_Frame;
typedef char check_m10_m10_guard_dialog_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_SetIdleState_Frame) == 0x18) ? 1 : -1];
static unsigned short M10_M10_Guard_Dialog_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Guard_Dialog_SetIdleState_Frame, state), SC_MEMBER_END(M10_M10_Guard_Dialog_SetIdleState_Frame, state), FIXUP_END };

const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_SetIdleState_fc = { M10_M10_Guard_Dialog_SetIdleState, sizeof(M10_M10_Guard_Dialog_SetIdleState_Frame), 0, M10_M10_Guard_Dialog_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_WalkToDialogSpotState_enter_fc = { M10_M10_Guard_Dialog_WalkToDialogSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_WalkToDialogSpotState_run_fc = { M10_M10_Guard_Dialog_WalkToDialogSpotState_run, sizeof(M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Frame), SC_LOCALS_SIZE(M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Guard_Dialog_TalkWithPartnerState_run_fc = { M10_M10_Guard_Dialog_TalkWithPartnerState_run, sizeof(M10_M10_Guard_Dialog_TalkWithPartnerState_run_Frame), SC_LOCALS_SIZE(M10_M10_Guard_Dialog_TalkWithPartnerState_run_Frame, unknown17), 0 };
static unsigned short M10_M10_Guard_Dialog_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M10_M10_Guard_Dialog_Variables, speakerPostfix), SC_MEMBER_END(M10_M10_Guard_Dialog_Variables, prefix), FIXUP_END };
const STATECONTROLLER M10_M10_Guard_Dialog_root = { &M10_M10_Guard_Dialog_root_run_fc, &M10_M10_Guard_Dialog_root_enter_fc, 0, 0, M10_M10_Guard_Dialog_functions, 1, 6, &Alllevels_Guard_root, M10_M10_Guard_Dialog_root_strings };
const STATECONTROLLER M10_M10_Guard_Dialog_DialogFinishedState = { &M10_M10_Guard_Dialog_DialogFinishedState_run_fc, &M10_M10_Guard_Dialog_DialogFinishedState_enter_fc, 0, 0, M10_M10_Guard_Dialog_functions, 2, 6, &M10_M10_Guard_Dialog_root, 0 };
const STATECONTROLLER M10_M10_Guard_Dialog_ChooseDialogRoleState = { &M10_M10_Guard_Dialog_ChooseDialogRoleState_run_fc, 0, 0, 0, M10_M10_Guard_Dialog_functions, 2, 6, &M10_M10_Guard_Dialog_root, 0 };
const STATECONTROLLER M10_M10_Guard_Dialog_MasterWalkToMeetingState = { &M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_fc, &M10_M10_Guard_Dialog_MasterWalkToMeetingState_enter_fc, 0, M10_M10_Guard_Dialog_MasterWalkToMeetingState_messages, M10_M10_Guard_Dialog_functions, 2, 6, &M10_M10_Guard_Dialog_root, 0 };
const STATECONTROLLER M10_M10_Guard_Dialog_WalkToDialogSpotState = { &M10_M10_Guard_Dialog_WalkToDialogSpotState_run_fc, &M10_M10_Guard_Dialog_WalkToDialogSpotState_enter_fc, 0, M10_M10_Guard_Dialog_WalkToDialogSpotState_messages, M10_M10_Guard_Dialog_functions, 2, 6, &M10_M10_Guard_Dialog_root, 0 };
const STATECONTROLLER M10_M10_Guard_Dialog_TalkWithPartnerState = { &M10_M10_Guard_Dialog_TalkWithPartnerState_run_fc, 0, 0, 0, M10_M10_Guard_Dialog_functions, 2, 6, &M10_M10_Guard_Dialog_root, 0 };
static const SCRIPTIMPORT M10_M10_Guard_Dialog_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_STRING, 1 }, { SIT_STRING, 1 }, { SIT_STRING, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Guard_Dialog_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 partnerArrived : 1;
            u8 : 7;
        };
    };
    u8 flags0Pad[3];
    u8 unknown4[56];
} M10_M10_Guard_Dialog_MasterWalkToMeetingState_Variables;
typedef char check_m10_m10_guard_dialog_masterwalktomeetingstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_MasterWalkToMeetingState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        s32 arrivalFlags;
        struct {
            u8 masterArrived : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 master;
    u8 unknown8[52];
} M10_M10_Guard_Dialog_WalkToDialogSpotState_Variables;
typedef char check_m10_m10_guard_dialog_walktodialogspotstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Guard_Dialog_WalkToDialogSpotState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M10_M10_Guard_Dialog_MasterWalkToMeetingState_Variables masterWalkToMeetingState;
    M10_M10_Guard_Dialog_WalkToDialogSpotState_Variables walkToDialogSpotState;
    Alllevels_Guard_StateVariables inherited;
} M10_M10_Guard_Dialog_StateVariables;

const SCRIPTCREATOR __ob_script_M10_M10_Guard_Dialog = {
    "M10_M10_Guard_Dialog",
    sizeof(M10_M10_Guard_Dialog_Variables),
    sizeof(M10_M10_Guard_Dialog_StateVariables),
    &M10_M10_Guard_Dialog_root,
    &__ob_script_Alllevels_Guard,
    M10_M10_Guard_Dialog_virtual_states,
    M10_M10_Guard_Dialog_ProcessMessage,
    M10_M10_Guard_Dialog_Initialize,
    M10_M10_Guard_Dialog_statics,
    M10_M10_Guard_Dialog_Imports,
    M10_M10_Guard_Dialog_StaticImports,
    M10_M10_Guard_Dialog_UnpackResources,
    M10_M10_Guard_Dialog_UnpackStaticResources,
    M10_M10_Guard_Dialog_properties
};



f32 M10_M10_Guard_Dialog_DialogFinishedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Guard_Dialog_DialogFinishedState_enter_Frame *frame;
    const volatile M10_M10_Guard_Dialog_DialogFinishedState_enter_Frame *vframe;
    M10_M10_Guard_Dialog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Guard_Dialog_DialogFinishedState_enter_Frame *)pFrame;
    vframe = (const volatile M10_M10_Guard_Dialog_DialogFinishedState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->master == 0) {
            SF.SendCommand(pScriptVariables->partner2, MSG_m10_dialogfinished, NULL, (*(ScriptReference *)&pSS->m_rThis));
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        frame->controller = ScriptImports.Zgeom__Getcontroller((*(ScriptReference *)&pSS->m_rThis), "PathFollower");
        if (ScriptImports.Pathfollower__Numwaypointlists(vframe->controller) >= 2) {
            ScriptImports.Pathfollower__Setwaypointlist(vframe->controller, 1);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Guard_Dialog_DialogFinishedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Guard_Dialog_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Guard_Dialog_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Guard_Dialog_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Guard_Dialog_SetIdleState_fc);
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

f32 M10_M10_Guard_Dialog_root_enter(ScriptState *pSS) {
    struct GuardDialogVars {
        u8 pad_000[0x2DC];
        u32 dialogActive : 1;
        u32 pad_flags : 31;
        u8 pad_2E0[0x14];
        anim standRelaxedAnim;
    };
    struct GuardDialogCallFrame {
        LocalVarEntry header;
        union {
            struct {
                s32 idleSlot;
                anim idleAnim;
            } setIdle;
            struct {
                const STATECONTROLLER *nextState;
            } saveNextState;
        } args;
    };
    typedef char CheckGuardDialogVars[sizeof(void *) != 4 || sizeof(struct GuardDialogVars) == 0x2F8 ? 1 : -1];
    typedef char CheckGuardDialogFrame[sizeof(void *) != 4 || sizeof(struct GuardDialogCallFrame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M10_M10_Guard_Dialog_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(struct GuardDialogCallFrame));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct GuardDialogCallFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2: {
        anim standAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        struct GuardDialogCallFrame *callFrame;
        vars->standRelaxedAnim = standAnim;
        vars->dialogActive = 0;
        callFrame = (struct GuardDialogCallFrame *)pFrame->m_pNextVariables;
        callFrame->args.setIdle.idleSlot = 1;
        callFrame->args.setIdle.idleAnim = standAnim;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((struct GuardDialogCallFrame *)pFrame->m_pNextVariables)->args.saveNextState.nextState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Guard_Dialog_SetIdleState_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Guard_Dialog_ChooseDialogRoleState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } QueueStateArguments;
    typedef char check_queue_state_arguments[(sizeof(void *) != 4 || sizeof(QueueStateArguments) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame;
    const M10_M10_Guard_Dialog_Variables *variables;
    LocalVarEntry *allocated;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(QueueStateArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(QueueStateArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->master == 0) {
            ((M10_M10_Guard_Dialog_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Guard_Dialog_MasterWalkToMeetingState;
            __ob_rt_call(pSS, pFrame, 2, &M10_M10_Guard_Dialog_SetIdleState_fc);
            return SC_CONTINUE;
        case 2:;
        } else {
            ((M10_M10_Guard_Dialog_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Guard_Dialog_WalkToDialogSpotState;
            __ob_rt_call(pSS, pFrame, 3, &M10_M10_Guard_Dialog_SetIdleState_fc);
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

void M10_M10_Guard_Dialog_Imports(ScriptState *pSS) {
    M10_M10_Guard_Dialog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
    SF.Input(&pScriptVariables->master, sizeof(pScriptVariables->master));
    SF.Input(&pScriptVariables->prefix, sizeof(pScriptVariables->prefix));
    SF.Input(&pScriptVariables->speakerPostfix, sizeof(pScriptVariables->speakerPostfix));
    SF.Input(&pScriptVariables->partnerPostfix, sizeof(pScriptVariables->partnerPostfix));
    SF.Input(&pScriptVariables->meetingPoint, sizeof(pScriptVariables->meetingPoint));
}

f32 M10_M10_Guard_Dialog_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Guard_Dialog_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Guard_Dialog_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Guard_Dialog_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Guard_Dialog_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minSec2 = vframe->minSec;
        frame->randomValue = (s32)((f32)minSec2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxSec - vframe->minSec) + 1)));
        if (vframe->randomValue > vframe->maxSec) {
            frame->randomValue = vframe->maxSec;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Guard_Dialog_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Guard_Dialog_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Guard_Dialog_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Guard_Dialog_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Guard_Dialog_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->result = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Guard_Dialog_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Guard_Dialog_SetIdleState_Frame *callFrame;
    s32 dialogFlags2;
    M10_M10_Guard_Dialog_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M10_M10_Guard_Dialog_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (ScriptImports.Zactor__Isawake(pScriptVariables->partner2)) {
        dialogFlags2 = pScriptVariables->dialogFlags;
        if (!(dialogFlags2 & 1)) {
            pScriptVariables->dialogFlags = dialogFlags2 | 1;
            SF.SendCommand(pScriptVariables->partner2, MSG_activate, NULL, pSS->m_rThis);
            callFrame->state = &M10_M10_Guard_Dialog_ChooseDialogRoleState;
            __ob_rt_call(pSS, &callFrame->header, 3, &M10_M10_Guard_Dialog_SetIdleState_fc);
        }
    }
    SF.Free(callFrame);
}

f32 M10_M10_Guard_Dialog_MasterWalkToMeetingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Guard_Dialog_MasterWalkToMeetingState_Variables *pStateVariables;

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

void M10_M10_Guard_Dialog_MasterWalkToMeetingState_on_m10_arrived(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Guard_Dialog_MasterWalkToMeetingState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->stateFlags |= 1;
}

void M10_M10_Guard_Dialog_MasterWalkToMeetingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_arrived:
        M10_M10_Guard_Dialog_MasterWalkToMeetingState_on_m10_arrived(pSS, msg, pData);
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
    M10_M10_Guard_Dialog_SetIdleState_Frame M10_M10_Guard_Dialog_SetIdleState;
} M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_Children;

f32 M10_M10_Guard_Dialog_MasterWalkToMeetingState_run(ScriptState *pSS) {
    typedef struct {
        u8 partnerArrived : 1;
        u8 : 7;
    } MeetingState;
    typedef struct {
        LocalVarEntry header;
        ZMSG message;
        void *pData;
        REF master;
        s32 walkResult;
    } MeetingFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WalkArguments;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } QueueStateArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Guard_Dialog_MasterWalkToMeetingState_run_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    const M10_M10_Guard_Dialog_Variables *variables;
    const MeetingState *state;
    volatile WalkArguments *walk;
    volatile MeetingFrame *meeting;
    REF master;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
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
        walk = (volatile WalkArguments *)pFrame->m_pNextVariables;
        walk->waypoint = variables->meetingPoint;
        walk->followUp = NULL;
        walk->faceWaypoint = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        meeting = (volatile MeetingFrame *)pFrame;
        master = pSS->m_rThis;
        meeting->walkResult = ((const WalkArguments *)pFrame->m_pNextVariables)->result;
        meeting->master = master;
        meeting->pData = (void *)&meeting->master;
        meeting->message = MSG_m10_masterarrived;
        SF.SendCommand(variables->partner2, meeting->message, meeting->pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
    case 4:
    case 5:
    case 7:
        if (!state->partnerArrived) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((QueueStateArguments *)pFrame->m_pNextVariables)->state = &M10_M10_Guard_Dialog_TalkWithPartnerState;
        __ob_rt_call(pSS, pFrame, 9, &M10_M10_Guard_Dialog_SetIdleState_fc);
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

void M10_M10_Guard_Dialog_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_activate:
        M10_M10_Guard_Dialog_on_activate(pSS, msg, pData);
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

f32 M10_M10_Guard_Dialog_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Guard_Dialog_root_enter_fc);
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

void M10_M10_Guard_Dialog_StaticImports(ScriptState *pSS) {
}

void M10_M10_Guard_Dialog_Initialize(void) {
}

f32 M10_M10_Guard_Dialog_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Guard_Dialog_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Guard_Dialog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Guard_Dialog_SetIdleState_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->state;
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

f32 M10_M10_Guard_Dialog_WalkToDialogSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Guard_Dialog_WalkToDialogSpotState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->masterArrived = 0;
    }
    return __ob_rt_return(pSS);
}

void M10_M10_Guard_Dialog_WalkToDialogSpotState_on_m10_dialogfinished(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Guard_Dialog_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Guard_Dialog_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->state = &M10_M10_Guard_Dialog_DialogFinishedState;
    __ob_rt_call(pSS, &callFrame->header, 0xE, &M10_M10_Guard_Dialog_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Guard_Dialog_WalkToDialogSpotState_on_m10_masterarrived(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m10_masterarrived_Payload *payload = pData;
    M10_M10_Guard_Dialog_WalkToDialogSpotState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->master = payload->master;
    pStateVariables->masterArrived = 1;
}

void M10_M10_Guard_Dialog_WalkToDialogSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_masterarrived:
        M10_M10_Guard_Dialog_WalkToDialogSpotState_on_m10_masterarrived(pSS, MSG_m10_masterarrived, pData);
        return;
    case MSG_m10_dialogfinished:
        M10_M10_Guard_Dialog_WalkToDialogSpotState_on_m10_dialogfinished(pSS, MSG_m10_dialogfinished, pData);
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
} M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Children;

f32 M10_M10_Guard_Dialog_WalkToDialogSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Guard_Dialog_WalkToDialogSpotState_Variables *pStateVariables;
    M10_M10_Guard_Dialog_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Guard_Dialog_WalkToDialogSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->meetingPoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->callResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
        if (!(pStateVariables->arrivalFlags & 1)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        } else {
        case 7:
            pScriptVariables->idleState = &M10_M10_Guard_Dialog_DialogFinishedState;
            SF.SendCommand(pStateVariables->master, MSG_m10_arrived, NULL, pSS->m_rThis);
            if (!__ob_rt_check_timeout(pSS, 8)) {
            case 12:
check_timeout:
                if (__ob_rt_check_timeout(pSS, 11)) {
                    return 0.0f;
                }
            case 11:
                ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
                __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlayStandAnimationByTension_fc);
                return SC_CONTINUE;
            }
        }
        return 0.0f;
    case 8:
    case 9:
    case 10:
        goto check_timeout;
    case 13:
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

f32 M10_M10_Guard_Dialog_TalkWithPartnerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 dialogueOption : 1;
        u8 : 7;
        const char *prefix;
        const char *speakerPostfix, *partnerPostfix;
        REF partner;
    } DialogueArguments;
    typedef char check_dialogue_arguments[(sizeof(void *) != 4 || sizeof(DialogueArguments) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
    } ConversationFrame;
    enum { ChildFrameSize = sizeof(Alllevels_Human_StartDialogue_Frame),
        DialogueSucceeded = 1 };
    LocalVarEntry *pFrame;
    M10_M10_Guard_Dialog_TalkWithPartnerState_run_Frame *frame;
    volatile M10_M10_Guard_Dialog_TalkWithPartnerState_run_Frame *vframe;
    LocalVarEntry *nextFrame;
    M10_M10_Guard_Dialog_Variables *variables;
    DialogueArguments *dialogue, *nextDialogue;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Guard_Dialog_TalkWithPartnerState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Guard_Dialog_TalkWithPartnerState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        dialogue = (DialogueArguments *)pFrame->m_pNextVariables;
        variables->idleState = &M10_M10_Guard_Dialog_DialogFinishedState;
        dialogue->prefix = variables->prefix;
        dialogue->partner = SF.FindScriptStateByRef(variables->partner2, "alllevels.human");
        nextDialogue = (DialogueArguments *)pFrame->m_pNextVariables;
        nextDialogue->speakerPostfix = variables->speakerPostfix;
        nextDialogue->partnerPostfix = variables->partnerPostfix;
        nextDialogue->dialogueOption = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    case 2:
        vframe->resultFlags =
            (frame->resultFlags & ~DialogueSucceeded) |
            (((const volatile ConversationFrame *)pFrame->m_pNextVariables)->resultFlags & DialogueSucceeded);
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

void M10_M10_Guard_Dialog_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Guard_Dialog_UnpackStaticResources(ScriptState *pSS) {
}
