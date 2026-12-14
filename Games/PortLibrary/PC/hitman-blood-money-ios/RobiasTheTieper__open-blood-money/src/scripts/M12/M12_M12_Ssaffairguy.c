#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M12_M12_SSAFFAIRGUY_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 affairFlags; \
        struct { \
            u8 returningToPatrol : 1; \
            u8 affairStarted : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF firstLadyRef; \
    REF externalWaypoints; \
    s32 patrolWaypoints; \
    REF waypoints; \
    REF meetPointRef; \
    REF importedRef2F4; \
    anim loopAnim; \
    anim startAnim; \
    anim endAnim; \
    u8 unknown2FE[2]; \
    REF activatedObject; \
    u32 controller;

typedef struct {
    M12_M12_SSAFFAIRGUY_VARIABLES
} M12_M12_Ssaffairguy_Variables;
typedef char check_m12_m12_ssaffairguy_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Ssaffairguy_Variables) == 0x308) ? 1 : -1];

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
    u8 unknown18[4];
} M12_M12_Ssaffairguy_MeetFirstLadyState_run_Frame;
typedef char check_m12_m12_ssaffairguy_meetfirstladystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Ssaffairguy_MeetFirstLadyState_run_Frame) == 0x1c) ? 1 : -1];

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
    REF spotRef;
    v3 spotDir;
    v3 spotPos;
} M12_M12_Ssaffairguy_RomanceDialogState_run_Frame;
typedef char check_m12_m12_ssaffairguy_romancedialogstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Ssaffairguy_RomanceDialogState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M12_M12_Ssaffairguy_ApproachFirstLadyState_run_Frame;
typedef char check_m12_m12_ssaffairguy_approachfirstladystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Ssaffairguy_ApproachFirstLadyState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowWaypointListOnce_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_MeetFirstLadyState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_MeetFirstLadyState_run_fc;
const STATECONTROLLER M12_M12_Ssaffairguy_MeetFirstLadyState;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_StartPatrolState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_StartPatrolState_run_fc;
const STATECONTROLLER M12_M12_Ssaffairguy_StartPatrolState;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_RomanceDialogState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_RomanceDialogState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_RomanceDialogState_run_fc;
const STATECONTROLLER M12_M12_Ssaffairguy_RomanceDialogState;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ApproachFirstLadyState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ApproachFirstLadyState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ApproachFirstLadyState_run_fc;
const STATECONTROLLER M12_M12_Ssaffairguy_ApproachFirstLadyState;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_RendezvousState_run_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ReturnToPatrolState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ReturnToPatrolState_run_fc;
const STATECONTROLLER M12_M12_Ssaffairguy_ReturnToPatrolState;
const STATECONTROLLER M12_M12_Ssaffairguy_RendezvousState;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_WaitForReturnState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_WaitForReturnState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_WaitForReturnState_run_fc;
const STATECONTROLLER M12_M12_Ssaffairguy_WaitForReturnState;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_WalkToRendezvousState_run_fc;
const STATECONTROLLER M12_M12_Ssaffairguy_WalkToRendezvousState;
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_root_run_fc;
const STATECONTROLLER M12_M12_Ssaffairguy_root;
f32 M12_M12_Ssaffairguy_root_enter(ScriptState *pSS);
void M12_M12_Ssaffairguy_Imports(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_MeetFirstLadyState_destroy(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_MeetFirstLadyState_run(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_StartPatrolState_enter(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_StartPatrolState_run(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_RomanceDialogState_enter(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_RomanceDialogState_destroy(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_RomanceDialogState_run(ScriptState *pSS);
void M12_M12_Ssaffairguy_RomanceDialogState_on_m12_letsgoback(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Ssaffairguy_ApproachFirstLadyState_enter(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_ApproachFirstLadyState_destroy(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_ApproachFirstLadyState_run(ScriptState *pSS);
void M12_M12_Ssaffairguy_RomanceDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Ssaffairguy_RendezvousState_run(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_ReturnToPatrolState_enter(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_ReturnToPatrolState_run(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_WaitForReturnState_enter(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_WaitForReturnState_destroy(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_WaitForReturnState_run(ScriptState *pSS);
f32 M12_M12_Ssaffairguy_WalkToRendezvousState_run(ScriptState *pSS);
void M12_M12_Ssaffairguy_on_m12_readyforkiss(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Ssaffairguy_on_m12_talkto1stlady(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Ssaffairguy_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Ssaffairguy_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Ssaffairguy_root_run(ScriptState *pSS);
void M12_M12_Ssaffairguy_StaticImports(ScriptState *pSS);
void M12_M12_Ssaffairguy_Initialize(void);
void M12_M12_Ssaffairguy_UnpackResources(ScriptState *pSS);
void M12_M12_Ssaffairguy_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Ssaffairguy_functions[] = {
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
};
static const STATECONTROLLER *const M12_M12_Ssaffairguy_virtual_states[] = {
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
    &M12_M12_Ssaffairguy_RendezvousState,
};
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_root_enter_fc = { M12_M12_Ssaffairguy_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_MeetFirstLadyState_destroy_fc = { M12_M12_Ssaffairguy_MeetFirstLadyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_MeetFirstLadyState_run_fc = { M12_M12_Ssaffairguy_MeetFirstLadyState_run, sizeof(M12_M12_Ssaffairguy_MeetFirstLadyState_run_Frame), SC_LOCALS_SIZE(M12_M12_Ssaffairguy_MeetFirstLadyState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_StartPatrolState_enter_fc = { M12_M12_Ssaffairguy_StartPatrolState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_StartPatrolState_run_fc = { M12_M12_Ssaffairguy_StartPatrolState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_RomanceDialogState_enter_fc = { M12_M12_Ssaffairguy_RomanceDialogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_RomanceDialogState_destroy_fc = { M12_M12_Ssaffairguy_RomanceDialogState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_RomanceDialogState_run_fc = { M12_M12_Ssaffairguy_RomanceDialogState_run, sizeof(M12_M12_Ssaffairguy_RomanceDialogState_run_Frame), SC_LOCALS_SIZE(M12_M12_Ssaffairguy_RomanceDialogState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ApproachFirstLadyState_enter_fc = { M12_M12_Ssaffairguy_ApproachFirstLadyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ApproachFirstLadyState_destroy_fc = { M12_M12_Ssaffairguy_ApproachFirstLadyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ApproachFirstLadyState_run_fc = { M12_M12_Ssaffairguy_ApproachFirstLadyState_run, sizeof(M12_M12_Ssaffairguy_ApproachFirstLadyState_run_Frame), SC_LOCALS_SIZE(M12_M12_Ssaffairguy_ApproachFirstLadyState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_RendezvousState_run_fc = { M12_M12_Ssaffairguy_RendezvousState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ReturnToPatrolState_enter_fc = { M12_M12_Ssaffairguy_ReturnToPatrolState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_ReturnToPatrolState_run_fc = { M12_M12_Ssaffairguy_ReturnToPatrolState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_WaitForReturnState_enter_fc = { M12_M12_Ssaffairguy_WaitForReturnState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_WaitForReturnState_destroy_fc = { M12_M12_Ssaffairguy_WaitForReturnState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_WaitForReturnState_run_fc = { M12_M12_Ssaffairguy_WaitForReturnState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_WalkToRendezvousState_run_fc = { M12_M12_Ssaffairguy_WalkToRendezvousState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Ssaffairguy_root_run_fc = { M12_M12_Ssaffairguy_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_root = { &M12_M12_Ssaffairguy_root_run_fc, &M12_M12_Ssaffairguy_root_enter_fc, 0, 0, M12_M12_Ssaffairguy_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_MeetFirstLadyState = { &M12_M12_Ssaffairguy_MeetFirstLadyState_run_fc, 0, &M12_M12_Ssaffairguy_MeetFirstLadyState_destroy_fc, 0, M12_M12_Ssaffairguy_functions, 3, 6, &M12_M12_Ssaffairguy_StartPatrolState, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_StartPatrolState = { &M12_M12_Ssaffairguy_StartPatrolState_run_fc, &M12_M12_Ssaffairguy_StartPatrolState_enter_fc, 0, 0, M12_M12_Ssaffairguy_functions, 2, 6, &M12_M12_Ssaffairguy_root, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_RomanceDialogState = { &M12_M12_Ssaffairguy_RomanceDialogState_run_fc, &M12_M12_Ssaffairguy_RomanceDialogState_enter_fc, &M12_M12_Ssaffairguy_RomanceDialogState_destroy_fc, M12_M12_Ssaffairguy_RomanceDialogState_messages, M12_M12_Ssaffairguy_functions, 3, 6, &M12_M12_Ssaffairguy_RendezvousState, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_ApproachFirstLadyState = { &M12_M12_Ssaffairguy_ApproachFirstLadyState_run_fc, &M12_M12_Ssaffairguy_ApproachFirstLadyState_enter_fc, &M12_M12_Ssaffairguy_ApproachFirstLadyState_destroy_fc, M12_M12_Ssaffairguy_RomanceDialogState_messages, M12_M12_Ssaffairguy_functions, 3, 6, &M12_M12_Ssaffairguy_RendezvousState, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_ReturnToPatrolState = { &M12_M12_Ssaffairguy_ReturnToPatrolState_run_fc, &M12_M12_Ssaffairguy_ReturnToPatrolState_enter_fc, 0, M12_M12_Ssaffairguy_RomanceDialogState_messages, M12_M12_Ssaffairguy_functions, 3, 6, &M12_M12_Ssaffairguy_RendezvousState, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_RendezvousState = { &M12_M12_Ssaffairguy_RendezvousState_run_fc, 0, 0, M12_M12_Ssaffairguy_RomanceDialogState_messages, M12_M12_Ssaffairguy_functions, 2, 6, &M12_M12_Ssaffairguy_root, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_WaitForReturnState = { &M12_M12_Ssaffairguy_WaitForReturnState_run_fc, &M12_M12_Ssaffairguy_WaitForReturnState_enter_fc, &M12_M12_Ssaffairguy_WaitForReturnState_destroy_fc, M12_M12_Ssaffairguy_RomanceDialogState_messages, M12_M12_Ssaffairguy_functions, 3, 6, &M12_M12_Ssaffairguy_RendezvousState, 0 };
const STATECONTROLLER M12_M12_Ssaffairguy_WalkToRendezvousState = { &M12_M12_Ssaffairguy_WalkToRendezvousState_run_fc, 0, 0, M12_M12_Ssaffairguy_RomanceDialogState_messages, M12_M12_Ssaffairguy_functions, 3, 6, &M12_M12_Ssaffairguy_RendezvousState, 0 };
static const SCRIPTIMPORT M12_M12_Ssaffairguy_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Ssaffairguy_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Ssaffairguy = {
    "M12_M12_Ssaffairguy",
    sizeof(M12_M12_Ssaffairguy_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M12_M12_Ssaffairguy_root,
    &__ob_script_Alllevels_Guard,
    M12_M12_Ssaffairguy_virtual_states,
    M12_M12_Ssaffairguy_ProcessMessage,
    M12_M12_Ssaffairguy_Initialize,
    M12_M12_Ssaffairguy_statics,
    M12_M12_Ssaffairguy_Imports,
    M12_M12_Ssaffairguy_StaticImports,
    M12_M12_Ssaffairguy_UnpackResources,
    M12_M12_Ssaffairguy_UnpackStaticResources,
    M12_M12_Ssaffairguy_properties
};

f32 M12_M12_Ssaffairguy_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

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
        pScriptVariables->returningToPatrol = 0;
        pScriptVariables->affairStarted = 0;
        pScriptVariables->startAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_Start");
        pScriptVariables->loopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing");
        pScriptVariables->endAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_Stop");
        pScriptVariables->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        pScriptVariables->idleState = &M12_M12_Ssaffairguy_StartPatrolState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Ssaffairguy_Imports(ScriptState *pSS) {
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->firstLadyRef, sizeof(pScriptVariables->firstLadyRef));
    SF.Input(&pScriptVariables->meetPointRef, sizeof(pScriptVariables->meetPointRef));
    SF.Input(&pScriptVariables->importedRef2F4, sizeof(pScriptVariables->importedRef2F4));
    SF.Input(&pScriptVariables->externalWaypoints, sizeof(pScriptVariables->externalWaypoints));
    SF.Input(&pScriptVariables->waypoints, sizeof(pScriptVariables->waypoints));
    SF.Input(&pScriptVariables->patrolWaypoints, sizeof(pScriptVariables->patrolWaypoints));
    SF.Input(&pScriptVariables->activatedObject, sizeof(pScriptVariables->activatedObject));
}

f32 M12_M12_Ssaffairguy_MeetFirstLadyState_destroy(ScriptState *pSS) {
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
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_M12_Ssaffairguy_MeetFirstLadyState_run_Children;

f32 M12_M12_Ssaffairguy_MeetFirstLadyState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AffairVars {
        ScriptFlagWord baseFlags;
        u8 pad_004[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, idleState) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, lastVisualFlags)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, affairFlags) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, approachSource)];
        ScriptFlagWord affairFlags;
        REF firstLadyRef;
        u8 pad_2E4[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, meetPointRef) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, externalWaypoints)];
        REF meetPointRef;
    };
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct AffairFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult moveResult;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct PipCamArgs {
        LocalVarEntry header;
        s32 show;
        f32 duration;
        REF target;
        REF sender;
        s32 camType;
    };
    struct TwoActorDialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *path;
        const char *actor1Name;
        const char *actor2Name;
        REF partnerSS;
    };
    struct PlayIdleAnimationSegmentArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *path;
        const char *actor1Name;
        const char *actor2Name;
        REF partnerSS;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct AffairVars) == 0x2F4 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct AffairVars *vars = (struct AffairVars *)pSS->m_pScriptVariables;
    struct AffairFrame *frame = (struct AffairFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Ssaffairguy_MeetFirstLadyState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Ssaffairguy_MeetFirstLadyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vars->returnState = pSS->m_pStateController;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = vars->firstLadyRef;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->meetPointRef;
        move->followUp = NULL;
        move->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->moveResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        if (!vars->baseFlags.bits.b15 && !vars->affairFlags.bits.b1) {
            volatile Alllevels_Basefunc_StartEventCamera_Frame *pip;
            ScriptImports.Hm3Gui__Displaypipinfo("/M12/Info/PIP_FirstLadyMeetsNSA");
            pip = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)pFrame->m_pNextVariables;
            pip->subject = pSS->m_rThis;
            pip->type = eEventCameraType_SideView;
            pip->priority = 1;
            pip->duration = 10.0f;
            pip->lookAt = 0;
            __ob_rt_call_any(pSS, pFrame, 4, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 4: {
        struct TwoActorDialogArgs *dlg;
        struct TwoActorDialogArgs *dlg2;
        vars->returnState = &M12_M12_Ssaffairguy_RendezvousState;
        vars->affairFlags.bits.b1 = 1;
        dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
        dlg->path = "/M12/Dialogue/FirstLadyRomance/M12_FLR_";
        dlg->partnerSS = SF.FindScriptStateByRef(vars->firstLadyRef, "alllevels.human");
        dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
        dlg2->actor1Name = "NSAGuy";
        dlg2->actor2Name = "FirstLady";
        ((FlagBits8 *)&dlg2->options)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 5: {
        struct PlayIdleAnimationSegmentArgs *prev = (struct PlayIdleAnimationSegmentArgs *)pFrame->m_pNextVariables;
        ((FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&prev->result)->b0;
        ((volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)prev)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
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

f32 M12_M12_Ssaffairguy_StartPatrolState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Ssaffairguy_StartPatrolState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        ScriptImports.Pathfollower__Setexternalwaypointlist(pScriptVariables->controller, pScriptVariables->externalWaypoints);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 M12_M12_Ssaffairguy_RomanceDialogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Makeactive(pScriptVariables->activatedObject);
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Ssaffairguy_RomanceDialogState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        ScriptImports.Scene__Makeinactive(pScriptVariables->activatedObject);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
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
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M12_M12_Ssaffairguy_RomanceDialogState_run_Children;

f32 M12_M12_Ssaffairguy_RomanceDialogState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum WalkMode { WALK_MODE_0 = 0 };
    struct AffairState4Vars {
        u8 pad_000[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, perception.level) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, approachSource)];
        enum WalkMode walkMode;
        u8 pad_06C[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, firstLadyRef) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, perception.dress)];
        REF firstLadyRef;
        u8 pad_2E4[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, meetPointRef) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, externalWaypoints)];
        REF meetPointRef;
        u8 pad_2F4[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, loopAnim) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, importedRef2F4)];
        anim loopAnim;
        anim startAnim;
        anim endAnim;
    };
    struct AffairState4Frame {
        LocalVarEntry header;
        u8 flags;
        u8 loopCount;
        u8 pad_16[2];
        REF spotRef;
        v3 spotDir;
        v3 spotPos;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct PosAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 fromFrame;
        f32 toFrame;
        f32 speed;
        s32 startTime;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        u8 pad_2E[2];
        v3 dir;
        v3 pos;
    };
    struct TwoActorDialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *path;
        const char *actor1Name;
        const char *actor2Name;
        REF partnerSS;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct AffairState4Vars) == 0x300 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct AffairState4Frame) == 0x34 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct AffairState4Vars *vars = (struct AffairState4Vars *)pSS->m_pScriptVariables;
    struct AffairState4Frame *frame = (struct AffairState4Frame *)pFrame;
    volatile struct AffairState4Frame *vframe = (volatile struct AffairState4Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Ssaffairguy_RomanceDialogState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Ssaffairguy_RomanceDialogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        REF lady = vars->firstLadyRef;
        vars->returnState = &M12_M12_Ssaffairguy_ReturnToPatrolState;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = lady;
        vars->walkMode = WALK_MODE_0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 2: {
        u16 clip;
        volatile struct PosAnimArgs *pa;
        vframe->spotRef = vars->meetPointRef;
        ScriptImports.Zgeom__Getposdir(frame->spotRef, &frame->spotPos, &frame->spotDir);
        ScriptImports.Math__Vneg(&frame->spotDir);
        clip = (u16)vars->startAnim;
        pa = (volatile struct PosAnimArgs *)pFrame->m_pNextVariables;
        pa->clip = (anim)clip;
        pa->pos = vframe->spotPos;
        pa->dir = vframe->spotDir;
        pa->toFrame = -1.0f;
        pa->startTime = 0;
        pa->fromFrame = -1.0f;
        pa->speed = 1.0f;
        pa->mode = ANIMCON_StopMatching;
        pa->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->loopCount = 0;
    case 4:
    case 7:
anim_loop:
        if ((s8)vframe->loopCount < 3) {
            u16 clip = vars->loopAnim;
            volatile struct PosAnimArgs *pa = (volatile struct PosAnimArgs *)pFrame->m_pNextVariables;
            pa->clip = (anim)clip;
            pa->pos = vframe->spotPos;
            pa->dir = vframe->spotDir;
            pa->toFrame = -1.0f;
            pa->startTime = 0;
            pa->fromFrame = -1.0f;
            pa->speed = 1.0f;
            pa->mode = ANIMCON_StopMatching;
            pa->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        case 5:
        case 6:
            vframe->loopCount = vframe->loopCount + 1;
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
            goto anim_loop;
        }
    case 8: {
        u16 clip = vars->endAnim;
        volatile struct PosAnimArgs *pa = (volatile struct PosAnimArgs *)pFrame->m_pNextVariables;
        pa->clip = (anim)clip;
        pa->pos = vframe->spotPos;
        pa->dir = vframe->spotDir;
        pa->toFrame = -1.0f;
        pa->startTime = 0;
        pa->fromFrame = -1.0f;
        pa->speed = 1.0f;
        pa->mode = ANIMCON_StopMatching;
        pa->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        struct TwoActorDialogArgs *dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
        struct TwoActorDialogArgs *dlg2;
        dlg->path = "/M12/Dialogue/FirstLadyRomance/M12_FLR_";
        dlg->partnerSS = SF.FindScriptStateByRef(vars->firstLadyRef, "alllevels.human");
        dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
        dlg2->actor1Name = "NSAGuy";
        dlg2->actor2Name = "FirstLady";
        ((FlagBits8 *)&dlg2->options)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 10:
        ((volatile FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result)->b0;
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

void M12_M12_Ssaffairguy_RomanceDialogState_on_m12_letsgoback(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->affairFlags & 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Ssaffairguy_ReturnToPatrolState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M12_M12_Ssaffairguy_ApproachFirstLadyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Makeactive(pScriptVariables->activatedObject);
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Ssaffairguy_ApproachFirstLadyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Makeinactive(pScriptVariables->activatedObject);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Ssaffairguy_ApproachFirstLadyState_run(ScriptState *pSS) {
    enum { TURN_ON_COMPLETION = 1 };
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeAlertLevel[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, perception.level) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, approachSource)];
        enum { ALERT_RELAXED = 0 } alertLevel;
        u8 beforeConversationPartner[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, firstLadyRef) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, perception.dress)];
        REF conversationPartner;
        u8 beforeWaypoint[SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, meetPointRef) - SC_MEMBER_OFFSET(M12_M12_Ssaffairguy_Variables, externalWaypoints)];
        REF waypoint;
    } AffairVariables;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord moveResult;
    } AffairFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 options;
        u8 padding[3];
        uptr destination;
        const FUNCTIONCONTROLLER *followUp;
        u8 locals[0x10];
    } MoveArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    AffairVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *child;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(MoveArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(MoveArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        LookAtArguments *arguments = (LookAtArguments *)pFrame->m_pNextVariables;
        variables->alertLevel = ALERT_RELAXED;
        variables->returnState = &M12_M12_Ssaffairguy_ReturnToPatrolState;
        REF partner = variables->conversationPartner;
        arguments->target = partner;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 2: {
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        volatile MoveArguments *arguments = (volatile MoveArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)arguments;
            vargs->target = variables->waypoint;
            vargs->followUp = NULL;
        }
        arguments->options |= TURN_ON_COMPLETION;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((AffairFrame *)pFrame)->moveResult = ((const volatile MoveArguments *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(variables->conversationPartner, MSG_m12_kiss, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Ssaffairguy_RomanceDialogState;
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

void M12_M12_Ssaffairguy_RomanceDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_letsgoback:
        M12_M12_Ssaffairguy_RomanceDialogState_on_m12_letsgoback(pSS, msg, pData);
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

f32 M12_M12_Ssaffairguy_RendezvousState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        SF.SendScriptCommand(pScriptVariables->firstLadyRef, MSG_m12_letsgokissing, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Ssaffairguy_WalkToRendezvousState;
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

f32 M12_M12_Ssaffairguy_ReturnToPatrolState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Makeinactive(pScriptVariables->activatedObject);
        pScriptVariables->returningToPatrol = 1;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Ssaffairguy_ReturnToPatrolState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->firstLadyRef, MSG_m12_letsgoback, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        {
            volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *args = (volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
            args->waypoints = pScriptVariables->patrolWaypoints;
            args->nextState = &M12_M12_Ssaffairguy_StartPatrolState;
        }
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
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

f32 M12_M12_Ssaffairguy_WaitForReturnState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Makeactive(pScriptVariables->activatedObject);
        pScriptVariables->returningToPatrol = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Ssaffairguy_WaitForReturnState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Makeinactive(pScriptVariables->activatedObject);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Ssaffairguy_WaitForReturnState_run_Children;

f32 M12_M12_Ssaffairguy_WaitForReturnState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Ssaffairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Ssaffairguy_WaitForReturnState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Ssaffairguy_WaitForReturnState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Ssaffairguy_ReturnToPatrolState;
        *(sptr *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        *(sptr *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        *(sptr *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        *(sptr *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        *(sptr *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Ssaffairguy_ReturnToPatrolState;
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

f32 M12_M12_Ssaffairguy_WalkToRendezvousState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF waypoints;
        const STATECONTROLLER *nextState;
        REF pathFollower;
    } FollowWaypointsFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Ssaffairguy_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(FollowWaypointsFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(FollowWaypointsFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->idleState = pSS->m_pStateController;
        {
            volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *args = (volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
            args->waypoints = variables->waypoints;
            args->nextState = &M12_M12_Ssaffairguy_WaitForReturnState;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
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

void M12_M12_Ssaffairguy_on_m12_readyforkiss(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Ssaffairguy_ApproachFirstLadyState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Ssaffairguy_on_m12_talkto1stlady(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Ssaffairguy_MeetFirstLadyState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Ssaffairguy_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

    if (ScriptImports.M12Levelcontrol__Sihighnoonsilenced() == 0) {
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

void M12_M12_Ssaffairguy_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M12_M12_Ssaffairguy_on_perception(pSS, msg, pData);
        return;
    case MSG_m12_readyforkiss:
        M12_M12_Ssaffairguy_on_m12_readyforkiss(pSS, msg, pData);
        return;
    case MSG_m12_talkto1stlady:
        M12_M12_Ssaffairguy_on_m12_talkto1stlady(pSS, msg, pData);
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

f32 M12_M12_Ssaffairguy_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Ssaffairguy_root_enter_fc);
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

void M12_M12_Ssaffairguy_StaticImports(ScriptState *pSS) {
}

void M12_M12_Ssaffairguy_Initialize(void) {
}

void M12_M12_Ssaffairguy_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Ssaffairguy_UnpackStaticResources(ScriptState *pSS) {
}
