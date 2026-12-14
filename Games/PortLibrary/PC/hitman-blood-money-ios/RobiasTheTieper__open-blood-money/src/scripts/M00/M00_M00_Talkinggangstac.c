#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M00_M00_TALKINGGANGSTAC_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 transitionFlags; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 isGrumbling : 1; \
            u8 dialogActive : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF importedRef2E0; \
    REF partnerRef; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followUpState; \
    REF perceptionBox; \
    anim idleClip; \
    anim talkClip;

typedef struct {
    M00_M00_TALKINGGANGSTAC_VARIABLES
} M00_M00_Talkinggangstac_Variables;
typedef char check_m00_m00_talkinggangstac_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Talkinggangstac_Variables) == 0x2f4) ? 1 : -1];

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
    s32 moveResult;
} M00_M00_Talkinggangstac_DisturbedDialogueState_run_Frame;
typedef char check_m00_m00_talkinggangstac_disturbeddialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Talkinggangstac_DisturbedDialogueState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M00_M00_Talkinggangstac_AwaitDistractionState_run_Frame;
typedef char check_m00_m00_talkinggangstac_awaitdistractionstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Talkinggangstac_AwaitDistractionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[2];
    u8 unknown17;
} M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_Frame;
typedef char check_m00_m00_talkinggangstac_wonderlawyerdialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_Frame;
typedef char check_m00_m00_talkinggangstac_walktowaypointandidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M00_M00_Talkinggangstac_WalkToWaypointState_run_Frame;
typedef char check_m00_m00_talkinggangstac_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_M00_Talkinggangstac_WalkToWaypointState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_Grumble;

const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_GrumbleState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_GrumbleState_run_fc;
const STATECONTROLLER M00_M00_Talkinggangstac_GrumbleState;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_DisturbedDialogueState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_DisturbedDialogueState_run_fc;
const STATECONTROLLER M00_M00_Talkinggangstac_DisturbedDialogueState;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_IdleState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_IdleState_destroy_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_IdleState_run_fc;
const STATECONTROLLER M00_M00_Talkinggangstac_IdleState;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_AwaitDistractionState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_AwaitDistractionState_run_fc;
const STATECONTROLLER M00_M00_Talkinggangstac_AwaitDistractionState;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_root_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WonderLawyerDialogueState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_fc;
const STATECONTROLLER M00_M00_Talkinggangstac_WonderLawyerDialogueState;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_InvestigateDistractionSound_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_fc;
const STATECONTROLLER M00_M00_Talkinggangstac_WalkToWaypointAndIdleState;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_root_run_fc;
const STATECONTROLLER M00_M00_Talkinggangstac_root;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WalkToWaypointState_run_fc;
const STATECONTROLLER M00_M00_Talkinggangstac_WalkToWaypointState;
f32 M00_M00_Talkinggangstac_GrumbleState_enter(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_GrumbleState_run(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_DisturbedDialogueState_enter(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_DisturbedDialogueState_run(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_IdleState_enter(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_IdleState_destroy(ScriptState *pSS);
void M00_M00_Talkinggangstac_IdleState_on_m00_hitmanisinshop(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Talkinggangstac_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Talkinggangstac_IdleState_run(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_AwaitDistractionState_enter(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_AwaitDistractionState_run(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_root_enter(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_WonderLawyerDialogueState_enter(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_WonderLawyerDialogueState_run(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_InvestigateDistractionSound(ScriptState *pSS);
void M00_M00_Talkinggangstac_Imports(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_enter(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run(ScriptState *pSS);
void M00_M00_Talkinggangstac_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Talkinggangstac_on_m00_distractdialog01(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Talkinggangstac_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M00_M00_Talkinggangstac_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_M00_Talkinggangstac_root_run(ScriptState *pSS);
void M00_M00_Talkinggangstac_StaticImports(ScriptState *pSS);
void M00_M00_Talkinggangstac_Initialize(void);
f32 M00_M00_Talkinggangstac_WalkToWaypointState_enter(ScriptState *pSS);
f32 M00_M00_Talkinggangstac_WalkToWaypointState_run(ScriptState *pSS);
void M00_M00_Talkinggangstac_UnpackResources(ScriptState *pSS);
void M00_M00_Talkinggangstac_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_M00_Talkinggangstac_functions[] = {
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
    &M00_M00_Talkinggangstac_InvestigateDistractionSound_fc,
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
static const STATECONTROLLER *const M00_M00_Talkinggangstac_virtual_states[] = {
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
    &M00_M00_Talkinggangstac_IdleState,
    &M00_M00_Talkinggangstac_WonderLawyerDialogueState,
    &M00_M00_Talkinggangstac_DisturbedDialogueState,
};
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_GrumbleState_enter_fc = { M00_M00_Talkinggangstac_GrumbleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_GrumbleState_run_fc = { M00_M00_Talkinggangstac_GrumbleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_DisturbedDialogueState_enter_fc = { M00_M00_Talkinggangstac_DisturbedDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_DisturbedDialogueState_run_fc = { M00_M00_Talkinggangstac_DisturbedDialogueState_run, sizeof(M00_M00_Talkinggangstac_DisturbedDialogueState_run_Frame), SC_LOCALS_SIZE(M00_M00_Talkinggangstac_DisturbedDialogueState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_IdleState_enter_fc = { M00_M00_Talkinggangstac_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_IdleState_destroy_fc = { M00_M00_Talkinggangstac_IdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_IdleState_run_fc = { M00_M00_Talkinggangstac_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_AwaitDistractionState_enter_fc = { M00_M00_Talkinggangstac_AwaitDistractionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_AwaitDistractionState_run_fc = { M00_M00_Talkinggangstac_AwaitDistractionState_run, sizeof(M00_M00_Talkinggangstac_AwaitDistractionState_run_Frame), SC_LOCALS_SIZE(M00_M00_Talkinggangstac_AwaitDistractionState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_root_enter_fc = { M00_M00_Talkinggangstac_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WonderLawyerDialogueState_enter_fc = { M00_M00_Talkinggangstac_WonderLawyerDialogueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_fc = { M00_M00_Talkinggangstac_WonderLawyerDialogueState_run, sizeof(M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_Frame), SC_LOCALS_SIZE(M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_InvestigateDistractionSound_fc = { M00_M00_Talkinggangstac_InvestigateDistractionSound, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_enter_fc = { M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_fc = { M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run, sizeof(M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_Frame), SC_LOCALS_SIZE(M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_root_run_fc = { M00_M00_Talkinggangstac_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WalkToWaypointState_enter_fc = { M00_M00_Talkinggangstac_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_M00_Talkinggangstac_WalkToWaypointState_run_fc = { M00_M00_Talkinggangstac_WalkToWaypointState_run, sizeof(M00_M00_Talkinggangstac_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M00_M00_Talkinggangstac_WalkToWaypointState_run_Frame, walkToWaypointResult), 0 };
const STATECONTROLLER M00_M00_Talkinggangstac_root = { &M00_M00_Talkinggangstac_root_run_fc, &M00_M00_Talkinggangstac_root_enter_fc, 0, 0, M00_M00_Talkinggangstac_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M00_M00_Talkinggangstac_GrumbleState = { &M00_M00_Talkinggangstac_GrumbleState_run_fc, &M00_M00_Talkinggangstac_GrumbleState_enter_fc, 0, 0, M00_M00_Talkinggangstac_functions, 2, 6, &M00_M00_Talkinggangstac_root, 0 };
const STATECONTROLLER M00_M00_Talkinggangstac_DisturbedDialogueState = { &M00_M00_Talkinggangstac_DisturbedDialogueState_run_fc, &M00_M00_Talkinggangstac_DisturbedDialogueState_enter_fc, 0, 0, M00_M00_Talkinggangstac_functions, 2, 6, &M00_M00_Talkinggangstac_root, 0 };
const STATECONTROLLER M00_M00_Talkinggangstac_IdleState = { &M00_M00_Talkinggangstac_IdleState_run_fc, &M00_M00_Talkinggangstac_IdleState_enter_fc, &M00_M00_Talkinggangstac_IdleState_destroy_fc, M00_M00_Talkinggangstac_IdleState_messages, M00_M00_Talkinggangstac_functions, 2, 6, &M00_M00_Talkinggangstac_root, 0 };
const STATECONTROLLER M00_M00_Talkinggangstac_AwaitDistractionState = { &M00_M00_Talkinggangstac_AwaitDistractionState_run_fc, &M00_M00_Talkinggangstac_AwaitDistractionState_enter_fc, 0, 0, M00_M00_Talkinggangstac_functions, 2, 6, &M00_M00_Talkinggangstac_root, 0 };
const STATECONTROLLER M00_M00_Talkinggangstac_WonderLawyerDialogueState = { &M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_fc, &M00_M00_Talkinggangstac_WonderLawyerDialogueState_enter_fc, 0, 0, M00_M00_Talkinggangstac_functions, 2, 6, &M00_M00_Talkinggangstac_root, 0 };
const STATECONTROLLER M00_M00_Talkinggangstac_WalkToWaypointAndIdleState = { &M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_fc, &M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_enter_fc, 0, 0, M00_M00_Talkinggangstac_functions, 2, 6, &M00_M00_Talkinggangstac_root, 0 };
const STATECONTROLLER M00_M00_Talkinggangstac_WalkToWaypointState = { &M00_M00_Talkinggangstac_WalkToWaypointState_run_fc, &M00_M00_Talkinggangstac_WalkToWaypointState_enter_fc, 0, 0, M00_M00_Talkinggangstac_functions, 2, 6, &M00_M00_Talkinggangstac_root, 0 };
static const SCRIPTIMPORT M00_M00_Talkinggangstac_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_M00_Talkinggangstac_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_M00_Talkinggangstac = {
    "M00_M00_Talkinggangstac",
    sizeof(M00_M00_Talkinggangstac_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M00_M00_Talkinggangstac_root,
    &__ob_script_Alllevels_Guard,
    M00_M00_Talkinggangstac_virtual_states,
    M00_M00_Talkinggangstac_ProcessMessage,
    M00_M00_Talkinggangstac_Initialize,
    M00_M00_Talkinggangstac_statics,
    M00_M00_Talkinggangstac_Imports,
    M00_M00_Talkinggangstac_StaticImports,
    M00_M00_Talkinggangstac_UnpackResources,
    M00_M00_Talkinggangstac_UnpackStaticResources,
    M00_M00_Talkinggangstac_properties
};

f32 M00_M00_Talkinggangstac_GrumbleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Talkinggangstac_GrumbleState;
        pScriptVariables->isGrumbling = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Talkinggangstac_GrumbleState_run_Children;

f32 M00_M00_Talkinggangstac_GrumbleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Talkinggangstac_GrumbleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Talkinggangstac_GrumbleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(volatile u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = (u16)Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile u32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_Grumble;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->rightHand = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 10.0f;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_M00_Talkinggangstac_WalkToWaypointAndIdleState;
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

f32 M00_M00_Talkinggangstac_DisturbedDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M00_M00_Talkinggangstac_DisturbedDialogueState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
} M00_M00_Talkinggangstac_DisturbedDialogueState_run_Children;

f32 M00_M00_Talkinggangstac_DisturbedDialogueState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GangstaVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *returnState;
        u8 pad_02C[0x2C];
        v3 perceptionPos;
        u8 pad_064[0x280];
        REF partnerRef;
    };
    struct State2Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 moveResult;
    };
    struct MovePosArgs {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *callback;
        v3 targetPos;
    };
    struct PlayUbArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    struct DialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *prefix;
        const char *speakerA;
        const char *speakerB;
        REF partner;
    };
    typedef char CheckGangstaVars[sizeof(void *) != 4 || sizeof(struct GangstaVars) == 0x2E8 ? 1 : -1];
    typedef char CheckMovePosArgs[sizeof(void *) != 4 || sizeof(struct MovePosArgs) == 0x28 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M00_M00_Talkinggangstac_Variables *vars = pSS->m_pScriptVariables;
    struct State2Frame *frame = (struct State2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Talkinggangstac_DisturbedDialogueState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Talkinggangstac_DisturbedDialogueState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MovePosArgs *args;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -70.0f);
        args = (volatile struct MovePosArgs *)pFrame->m_pNextVariables;
        args->targetPos = vars->perception.pos;
        args->callback = NULL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayUbArgs *args = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
        ((volatile struct State2Frame *)frame)->moveResult = ((const struct MovePosArgs *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Human_savedAnim_UpperBody_Grumble;
        ((volatile FlagBits8 *)&args->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        struct DialogArgs *args = (struct DialogArgs *)pFrame->m_pNextVariables;
        struct DialogArgs *reloaded;
        vars->idleState = &M00_M00_Talkinggangstac_GrumbleState;
        args->prefix = "/M00/Dialogue/GangBangersGetDisturbed/M00_GBGDi_";
        args->partner = SF.FindScriptStateByRef(vars->partnerRef, "alllevels.human");
        reloaded = (struct DialogArgs *)pFrame->m_pNextVariables;
        reloaded->speakerA = "GBA";
        reloaded->speakerB = "GBC";
        ((FlagBits8 *)&reloaded->options)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((volatile FlagBits8 *)&frame->flags)->b0 =
            ((const FlagBits8 *)&((const struct DialogArgs *)pFrame->m_pNextVariables)->result)->b0;
        pFrame->m_lFunctionIndex = 5;
        return 100.0f;
    case 5:
    case 6:
    case 7:
    case 9:
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 1.0f;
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

f32 M00_M00_Talkinggangstac_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_SetSpeechContext_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_SetSpeechContext_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 5;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->visionSuppressed = 1;
        pScriptVariables->hearingSuppressed = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Talkinggangstac_IdleState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_SetSpeechContext_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_SetSpeechContext_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->visionSuppressed = 0;
        pScriptVariables->hearingSuppressed = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_M00_Talkinggangstac_IdleState_on_m00_hitmanisinshop(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_M00_Talkinggangstac_WalkToWaypointAndIdleState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_M00_Talkinggangstac_IdleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m00_hitmanisinshop:
        M00_M00_Talkinggangstac_IdleState_on_m00_hitmanisinshop(pSS, msg, pData);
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

f32 M00_M00_Talkinggangstac_IdleState_run(ScriptState *pSS) {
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

f32 M00_M00_Talkinggangstac_AwaitDistractionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Dialog__Stopdialog();
    }
    return __ob_rt_return(pSS);
}

f32 M00_M00_Talkinggangstac_AwaitDistractionState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        anim clip;
    } TalkArguments;
    enum { AwaitingDistractionCue = 1 << 2,
        LoopAnimation = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M00_M00_Talkinggangstac_AwaitDistractionState_run_Frame *frame = (M00_M00_Talkinggangstac_AwaitDistractionState_run_Frame *)pFrame;
    const M00_M00_Talkinggangstac_Variables *variables = pSS->m_pScriptVariables;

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
    case 1: {
        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *idle = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        idle->clip = variables->idleClip;
        idle->playbackMode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
    case 3: {
        if ((variables->transitionFlags & AwaitingDistractionCue) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 3;
            return SC_YIELD;
        }
        volatile TalkArguments *talk = (volatile TalkArguments *)pFrame->m_pNextVariables;
        talk->clip = variables->talkClip;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)talk)->mirror = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M00/Dialogue/GangBangersGetDistracted/M00_GBGD_02GBC";
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 5:
        frame->result =
            ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 6:
        SF.SendScriptCommand(variables->partnerRef, MSG_m00_distractdialog01, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_M00_Talkinggangstac_DisturbedDialogueState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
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

f32 M00_M00_Talkinggangstac_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Guard_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Guard_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag2DC_0 = 1;
        pScriptVariables->isGrumbling = 0;
        pScriptVariables->talkClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Talk_Listen/Talk_01");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Stand_Relaxed_01");
        pScriptVariables->idleState = &M00_M00_Talkinggangstac_WalkToWaypointState;
        pScriptVariables->idleClip = anim;
        pScriptVariables->dialogActive = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_M00_Talkinggangstac_WonderLawyerDialogueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Talkinggangstac_WalkToWaypointAndIdleState;
        pScriptVariables->isGrumbling = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M00_M00_Talkinggangstac_WonderLawyerDialogueState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 dialogueOption : 1;
        const char *prefix;
        const char *speakerPostfix;
        const char *partnerPostfix;
        REF partner;
        u8 dialogueState;
    } DialogueArguments;
    enum { DialogueResult = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_M00_Talkinggangstac_Variables *variables = pSS->m_pScriptVariables;
    M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_Frame *run = (M00_M00_Talkinggangstac_WonderLawyerDialogueState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(DialogueArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(DialogueArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        Alllevels_Human_StartDialogue_Frame *arguments = (Alllevels_Human_StartDialogue_Frame *)pFrame->m_pNextVariables;
        arguments->prefix = "/M00/Dialogue/GangBangersWonderLawyer/M00_GBWL_";
        REF partner = SF.FindScriptStateByRef(variables->partnerRef, "alllevels.human");
        Alllevels_Human_StartDialogue_Frame *next = (Alllevels_Human_StartDialogue_Frame *)pFrame->m_pNextVariables;
        arguments->partner = partner;
        next->speakerPostfix = "GBC";
        next->partnerPostfix = "GBB";
        ((volatile Alllevels_Human_StartDialogue_Frame *)next)->dialogueOption = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        run->result = (run->result & ~DialogueResult) |
            (((const DialogueArguments *)child)->result & DialogueResult);
        ((volatile ScriptStateTransitionFrame *)child)->target = &M00_M00_Talkinggangstac_WalkToWaypointAndIdleState;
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

f32 M00_M00_Talkinggangstac_InvestigateDistractionSound(ScriptState *pSS) {
    typedef struct {
        u8 beforeTransitionFlags[SC_MEMBER_OFFSET(M00_M00_Talkinggangstac_Variables, transitionFlags)];
        volatile u32 transitionFlags;
    } TransitionVariables;
    enum { StateChangePending = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TransitionVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        u32 flags = variables->transitionFlags;
        if (flags & StateChangePending) {
            variables->transitionFlags = flags & ~StateChangePending;
            LocalVarEntry *child = ((volatile LocalVarEntry *)pFrame)->m_pNextVariables;
            ((ScriptStateTransitionFrame *)child)->target = &M00_M00_Talkinggangstac_AwaitDistractionState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    }
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_M00_Talkinggangstac_Imports(ScriptState *pSS) {
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->partnerRef, sizeof(pScriptVariables->partnerRef));
    SF.Input(&pScriptVariables->importedRef2E0, sizeof(pScriptVariables->importedRef2E0));
    SF.Input(&pScriptVariables->followUpState, sizeof(pScriptVariables->followUpState));
    SF.Input(&pScriptVariables->perceptionBox, sizeof(pScriptVariables->perceptionBox));
}

f32 M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2DC_0 = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_Children;

f32 M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GangstaVars {
        u8 pad_000[SC_MEMBER_OFFSET(M00_M00_Talkinggangstac_Variables, transitionFlags)];
        ScriptFlagWord flags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M00_M00_Talkinggangstac_Variables, followUpState) - SC_MEMBER_OFFSET(M00_M00_Talkinggangstac_Variables, importedRef2E0)];
        REF talkPoint;
        u8 pad_2EC[SC_MEMBER_OFFSET(M00_M00_Talkinggangstac_Variables, idleClip) - SC_MEMBER_OFFSET(M00_M00_Talkinggangstac_Variables, perceptionBox)];
        anim idleAnim;
    };
    struct State6Frame {
        LocalVarEntry header;
        s32 moveResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckGangstaVars[sizeof(void *) != 4 || sizeof(struct GangstaVars) == 0x2F4 ? 1 : -1];
    typedef char CheckPlayAnimArgs[sizeof(void *) != 4 || sizeof(struct PlayAnimArgs) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct GangstaVars *vars = (const struct GangstaVars *)pSS->m_pScriptVariables;
    struct State6Frame *frame = (struct State6Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Talkinggangstac_WalkToWaypointAndIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
        args->target = vars->talkPoint;
        args->callback = NULL;
        ((volatile FlagBits8 *)&args->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct PlayAnimArgs *args = (struct PlayAnimArgs *)pFrame->m_pNextVariables;
        ((volatile struct State6Frame *)frame)->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile struct PlayAnimArgs *)args)->clip = vars->idleAnim;
        ((volatile struct PlayAnimArgs *)args)->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (vars->flags.bits.b1) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M00_M00_Talkinggangstac_WonderLawyerDialogueState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:
            goto wait_loop;
        }
    case 5:
    case 6:
    case 8:
wait_loop:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 1.0f;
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

void M00_M00_Talkinggangstac_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        pScriptVariables->isGrumbling = 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M00_M00_Talkinggangstac_WonderLawyerDialogueState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M00_M00_Talkinggangstac_on_m00_distractdialog01(ScriptState *pSS, ZMSG msg, void *pData) {
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->dialogActive = 0;
}

void M00_M00_Talkinggangstac_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptPerception *payload = pData;
    M00_M00_Talkinggangstac_Variables *pScriptVariables = pSS->m_pScriptVariables;

    if ((payload->type != ePerceptionType_Sound_Distraction) || (ScriptImports.Scene__Isposinsidebox(pScriptVariables->perceptionBox, &payload->pos) == 0)) {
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

void M00_M00_Talkinggangstac_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M00_M00_Talkinggangstac_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m00_distractdialog01:
        M00_M00_Talkinggangstac_on_m00_distractdialog01(pSS, msg, pData);
        return;
    case MSG_perception:
        M00_M00_Talkinggangstac_on_perception(pSS, msg, pData);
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

f32 M00_M00_Talkinggangstac_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_M00_Talkinggangstac_root_enter_fc);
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

void M00_M00_Talkinggangstac_StaticImports(ScriptState *pSS) {
}

void M00_M00_Talkinggangstac_Initialize(void) {
}

f32 M00_M00_Talkinggangstac_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_M00_Talkinggangstac_WalkToWaypointAndIdleState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M00_M00_Talkinggangstac_WalkToWaypointState_run_Children;

f32 M00_M00_Talkinggangstac_WalkToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_M00_Talkinggangstac_WalkToWaypointState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M00_M00_Talkinggangstac_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_M00_Talkinggangstac_WalkToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_M00_Talkinggangstac_WalkToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_M00_Talkinggangstac_WalkToWaypointState_run_Children);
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
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M00_M00_Talkinggangstac_IdleState;
        frame->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

void M00_M00_Talkinggangstac_UnpackResources(ScriptState *pSS) {
}

void M00_M00_Talkinggangstac_UnpackStaticResources(ScriptState *pSS) {
}
