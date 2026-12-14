#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M02_M02_PILOT_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 pilotFlags; \
        struct { \
            u8 checkingEnabled : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 nextCheckTime; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state4Waypoint; \
    REF fleeWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    walkToSeatWaypoint; \
    REF importedRef2F0; \
    s16 seatedAnim; \
    u8 unknown2F6[2];

typedef struct {
    M02_M02_PILOT_VARIABLES
} M02_M02_Pilot_Variables;
typedef char check_m02_m02_pilot_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Pilot_Variables) == 0x2f8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M02_M02_Pilot_AdjustSoundPerceptionLevel_Frame;
typedef char check_m02_m02_pilot_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pilot_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sptr delayedMessageHandle;
    s16 messageId;
    u8 unknown1A[2];
    s32 messageData;
} M02_M02_Pilot_PlaySeatedAnimation_Frame;
typedef char check_m02_m02_pilot_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pilot_PlaySeatedAnimation_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M02_M02_Pilot_WalkToSeatState_run_Frame;
typedef char check_m02_m02_pilot_walktoseatstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pilot_WalkToSeatState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M02_M02_Pilot_FleeToWaypointState_run_Frame;
typedef char check_m02_m02_pilot_fleetowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pilot_FleeToWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M02_M02_Pilot_SitDownState_run_Frame;
typedef char check_m02_m02_pilot_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pilot_SitDownState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M02_M02_Pilot_ApproachSeatState_run_Frame;
typedef char check_m02_m02_pilot_approachseatstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Pilot_ApproachSeatState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M02_M02_Pilot_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_WalkToSeatState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_WalkToSeatState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_WalkToSeatState_run_fc;
const STATECONTROLLER M02_M02_Pilot_WalkToSeatState;
const FUNCTIONCONTROLLER M02_M02_Pilot_OnStandUp_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_root_run_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_FleeToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_FleeToWaypointState_run_fc;
const STATECONTROLLER M02_M02_Pilot_FleeToWaypointState;
const STATECONTROLLER M02_M02_Pilot_root;
const FUNCTIONCONTROLLER M02_M02_Pilot_SitDownState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_SitDownState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_SitDownState_run_fc;
const STATECONTROLLER M02_M02_Pilot_SitDownState;
const FUNCTIONCONTROLLER M02_M02_Pilot_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_ApproachSeatState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Pilot_ApproachSeatState_run_fc;
const STATECONTROLLER M02_M02_Pilot_ApproachSeatState;
f32 M02_M02_Pilot_root_enter(ScriptState *pSS);
f32 M02_M02_Pilot_WalkToSeatState_enter(ScriptState *pSS);
f32 M02_M02_Pilot_WalkToSeatState_destroy(ScriptState *pSS);
f32 M02_M02_Pilot_WalkToSeatState_run(ScriptState *pSS);
void M02_M02_Pilot_Imports(ScriptState *pSS);
void M02_M02_Pilot_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pilot_on_m02_masterdead(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Pilot_on_m02_mumbleinsleep(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pilot_OnStandUp(ScriptState *pSS);
f32 M02_M02_Pilot_AdjustSoundPerceptionLevel(ScriptState *pSS);
void M02_M02_Pilot_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Pilot_root_run(ScriptState *pSS);
f32 M02_M02_Pilot_FleeToWaypointState_enter(ScriptState *pSS);
f32 M02_M02_Pilot_FleeToWaypointState_run(ScriptState *pSS);
void M02_M02_Pilot_StaticImports(ScriptState *pSS);
void M02_M02_Pilot_Initialize(void);
f32 M02_M02_Pilot_SitDownState_enter(ScriptState *pSS);
f32 M02_M02_Pilot_SitDownState_destroy(ScriptState *pSS);
f32 M02_M02_Pilot_SitDownState_run(ScriptState *pSS);
f32 M02_M02_Pilot_PlaySeatedAnimation(ScriptState *pSS);
f32 M02_M02_Pilot_ApproachSeatState_enter(ScriptState *pSS);
f32 M02_M02_Pilot_ApproachSeatState_run(ScriptState *pSS);
void M02_M02_Pilot_UnpackResources(ScriptState *pSS);
void M02_M02_Pilot_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Pilot_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M02_M02_Pilot_AdjustSoundPerceptionLevel_fc,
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
    &M02_M02_Pilot_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M02_M02_Pilot_OnStandUp_fc,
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
static const STATECONTROLLER *const M02_M02_Pilot_virtual_states[] = {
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
    &M02_M02_Pilot_SitDownState,
    &M02_M02_Pilot_FleeToWaypointState,
};
const FUNCTIONCONTROLLER M02_M02_Pilot_root_enter_fc = { M02_M02_Pilot_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_WalkToSeatState_enter_fc = { M02_M02_Pilot_WalkToSeatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_WalkToSeatState_destroy_fc = { M02_M02_Pilot_WalkToSeatState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_WalkToSeatState_run_fc = { M02_M02_Pilot_WalkToSeatState_run, sizeof(M02_M02_Pilot_WalkToSeatState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pilot_WalkToSeatState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_OnStandUp_fc = { M02_M02_Pilot_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_AdjustSoundPerceptionLevel_fc = { M02_M02_Pilot_AdjustSoundPerceptionLevel, sizeof(M02_M02_Pilot_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_root_run_fc = { M02_M02_Pilot_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_FleeToWaypointState_enter_fc = { M02_M02_Pilot_FleeToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_FleeToWaypointState_run_fc = { M02_M02_Pilot_FleeToWaypointState_run, sizeof(M02_M02_Pilot_FleeToWaypointState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pilot_FleeToWaypointState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_SitDownState_enter_fc = { M02_M02_Pilot_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_SitDownState_destroy_fc = { M02_M02_Pilot_SitDownState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_SitDownState_run_fc = { M02_M02_Pilot_SitDownState_run, sizeof(M02_M02_Pilot_SitDownState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pilot_SitDownState_run_Frame, unknown17), 0 };
static unsigned short M02_M02_Pilot_PlaySeatedAnimation_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M02_M02_Pilot_PlaySeatedAnimation_Frame, delayedMessageHandle), SC_MEMBER_END(M02_M02_Pilot_PlaySeatedAnimation_Frame, delayedMessageHandle), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M02_M02_Pilot_PlaySeatedAnimation_Frame, messageId), SC_MEMBER_END(M02_M02_Pilot_PlaySeatedAnimation_Frame, messageData), FIXUP_END };
const FUNCTIONCONTROLLER M02_M02_Pilot_PlaySeatedAnimation_fc = { M02_M02_Pilot_PlaySeatedAnimation, sizeof(M02_M02_Pilot_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M02_M02_Pilot_PlaySeatedAnimation_Frame, delayedMessageHandle), M02_M02_Pilot_PlaySeatedAnimation_fc_strings };
const FUNCTIONCONTROLLER M02_M02_Pilot_ApproachSeatState_enter_fc = { M02_M02_Pilot_ApproachSeatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Pilot_ApproachSeatState_run_fc = { M02_M02_Pilot_ApproachSeatState_run, sizeof(M02_M02_Pilot_ApproachSeatState_run_Frame), SC_LOCALS_SIZE(M02_M02_Pilot_ApproachSeatState_run_Frame, moveResult), 0 };
const STATECONTROLLER M02_M02_Pilot_root = { &M02_M02_Pilot_root_run_fc, &M02_M02_Pilot_root_enter_fc, 0, 0, M02_M02_Pilot_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M02_M02_Pilot_WalkToSeatState = { &M02_M02_Pilot_WalkToSeatState_run_fc, &M02_M02_Pilot_WalkToSeatState_enter_fc, &M02_M02_Pilot_WalkToSeatState_destroy_fc, 0, M02_M02_Pilot_functions, 2, 6, &M02_M02_Pilot_root, 0 };
const STATECONTROLLER M02_M02_Pilot_FleeToWaypointState = { &M02_M02_Pilot_FleeToWaypointState_run_fc, &M02_M02_Pilot_FleeToWaypointState_enter_fc, 0, 0, M02_M02_Pilot_functions, 2, 6, &M02_M02_Pilot_root, 0 };
const STATECONTROLLER M02_M02_Pilot_SitDownState = { &M02_M02_Pilot_SitDownState_run_fc, &M02_M02_Pilot_SitDownState_enter_fc, &M02_M02_Pilot_SitDownState_destroy_fc, 0, M02_M02_Pilot_functions, 2, 6, &M02_M02_Pilot_root, 0 };
const STATECONTROLLER M02_M02_Pilot_ApproachSeatState = { &M02_M02_Pilot_ApproachSeatState_run_fc, &M02_M02_Pilot_ApproachSeatState_enter_fc, 0, 0, M02_M02_Pilot_functions, 2, 6, &M02_M02_Pilot_root, 0 };
static const SCRIPTIMPORT M02_M02_Pilot_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Pilot_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M02_M02_Pilot = {
    "M02_M02_Pilot",
    sizeof(M02_M02_Pilot_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M02_M02_Pilot_root,
    &__ob_script_Alllevels_Guard,
    M02_M02_Pilot_virtual_states,
    M02_M02_Pilot_ProcessMessage,
    M02_M02_Pilot_Initialize,
    M02_M02_Pilot_statics,
    M02_M02_Pilot_Imports,
    M02_M02_Pilot_StaticImports,
    M02_M02_Pilot_UnpackResources,
    M02_M02_Pilot_UnpackStaticResources,
    M02_M02_Pilot_properties
};

f32 M02_M02_Pilot_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M02_M02_Pilot_Variables *pScriptVariables;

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
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitSleeping");
        pScriptVariables->idleState = &M02_M02_Pilot_WalkToSeatState;
        pScriptVariables->seatedAnim = anim;
        pScriptVariables->checkingEnabled = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pilot_WalkToSeatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Pilot_WalkToSeatState;
        pScriptVariables->upperBodyLocked = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pilot_WalkToSeatState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pilot_WalkToSeatState_run_Children;

f32 M02_M02_Pilot_WalkToSeatState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pilot_WalkToSeatState_run_Frame *frame;
    M02_MoveToTarget_Frame *next;
    LocalVarEntry *child;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Pilot_WalkToSeatState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Pilot_WalkToSeatState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pilot_WalkToSeatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->walkToSeatWaypoint;
        args->followCallback = NULL;
        args->flag18_0 = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Pilot_SitDownState;
        frame->walkResult = next->result;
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

void M02_M02_Pilot_Imports(ScriptState *pSS) {
    M02_M02_Pilot_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->walkToSeatWaypoint, sizeof(pScriptVariables->walkToSeatWaypoint));
    SF.Input(&pScriptVariables->importedRef2F0, sizeof(pScriptVariables->importedRef2F0));
    SF.Input(&pScriptVariables->state4Waypoint, sizeof(pScriptVariables->state4Waypoint));
    SF.Input(&pScriptVariables->fleeWaypoint, sizeof(pScriptVariables->fleeWaypoint));
}

void M02_M02_Pilot_on_other(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M02_M02_Pilot_on_m02_masterdead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M02_M02_Pilot_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Pilot_FleeToWaypointState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M02_M02_Pilot_on_m02_mumbleinsleep(ScriptState *pSS, ZMSG msg, void *pData) {
    if (ScriptImports.Engine__Random() < 0.5f) {
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/BodyguardPilotMumblesInSleep/M02_BPMIS_01BGAsPilot");
    } else {
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/BodyguardPilotMumblesInSleep/M02_BPMIS_02BGAsPilot");
    }
}

f32 M02_M02_Pilot_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s8 *speechResource;
    M02_M02_Pilot_Variables *pScriptVariables;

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
        if (ScriptImports.Engine__Random() < 0.5f) {
            speechResource = "/M02/Oneliners/BodyguardPilotWakesUp/M02_BPWU_01BGAsPilot";
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, speechResource);
            pScriptVariables->visionSuppressed = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnStandUp_fc);
            return SC_CONTINUE;
        }
        speechResource = "/M02/Oneliners/BodyguardPilotWakesUp/M02_BPWU_02BGAsPilot";
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, speechResource);
        pScriptVariables->visionSuppressed = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pilot_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        volatile s32 reason;
        volatile ePerceptionType perceptionType;
    } PilotFilterFrame;
    enum {
        IgnoredPerceptionA = 0x1d,
        IgnoredPerceptionB = 0x20
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Pilot_Variables *vars = pSS->m_pScriptVariables;
    PilotFilterFrame *frame = (PilotFilterFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->reason != 0 || (frame->perceptionType != IgnoredPerceptionA && frame->perceptionType != IgnoredPerceptionB)) {
            vars->visionSuppressed = 0;
            vars->checkingEnabled = 1;
        }
        frame->result = frame->reason;
        break;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Pilot_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m02_masterdead:
        M02_M02_Pilot_on_m02_masterdead(pSS, msg, pData);
        return;
    case MSG_m02_mumbleinsleep:
        M02_M02_Pilot_on_m02_mumbleinsleep(pSS, msg, pData);
        return;
    }
    M02_M02_Pilot_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M02_M02_Pilot_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Pilot_root_enter_fc);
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

f32 M02_M02_Pilot_FleeToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pilot_FleeToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M02_M02_Pilot_FleeToWaypointState_run_Frame *vframe;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *child;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Pilot_FleeToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_RunToWaypoint_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_RunToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->fleeWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        vframe->runResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        return 1.0f;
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

void M02_M02_Pilot_StaticImports(ScriptState *pSS) {
}

void M02_M02_Pilot_Initialize(void) {
}

f32 M02_M02_Pilot_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Pilot_ApproachSeatState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pilot_SitDownState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyLocked = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pilot_SitDownState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 waitResult;
    } PilotState3Frame;
    typedef struct {
        LocalVarEntry header;
        struct { u8 sitting : 1; } resultFlags;
        u8 options;
        u8 pad16[2];
        s32 unusedArg;
        s32 waitDuration;
        u8 tail[8];
    } PilotWaitArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Pilot_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(PilotWaitArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(PilotWaitArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        f32 nextCheck = ScriptImports.Engine__Gettime() + 10.0f;
        volatile PilotWaitArguments *args = (volatile PilotWaitArguments *)pFrame->m_pNextVariables;
        args->waitDuration = 45;
        args->unusedArg = 0;
        vars->nextCheckTime = nextCheck;
        args->options &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    }
    case 2: {
        const PilotWaitArguments *args = (const PilotWaitArguments *)pFrame->m_pNextVariables;
        ((PilotState3Frame *)pFrame)->waitResult.b0 = args->resultFlags.sitting;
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

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame Alllevels_Basefunc_SendDelayedMessageInFork;
    LocalVarEntry header;
} M02_M02_Pilot_PlaySeatedAnimation_Children;

f32 M02_M02_Pilot_PlaySeatedAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame *next;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *next2;
    LocalVarEntry *pFrame;
    M02_M02_Pilot_PlaySeatedAnimation_Frame *frame;
    volatile M02_M02_Pilot_PlaySeatedAnimation_Frame *vframe;
    LocalVarEntry *child;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Pilot_PlaySeatedAnimation_Frame *)pFrame;
    vframe = (volatile M02_M02_Pilot_PlaySeatedAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Pilot_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pilot_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->nextCheckTime < ScriptImports.Engine__Gettime() && (pScriptVariables->pilotFlags & 1)) {
            vframe->messageData = 0;
            next = (Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables;
            vframe->messageId = MSG_m02_mumbleinsleep;
            ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next)->target = pSS->m_rThis;
            *(volatile s32 *)&next->event.zmsg = *(volatile s32 *)&frame->messageId;
            *(volatile sptr *)&next->event.pData = (sptr)vframe->messageData;
            ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next)->delay = 20.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
            return SC_CONTINUE;
        }
play_seated_animation:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySeatedAnimation_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables;
        vframe->delayedMessageHandle = (sptr)((Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next2)->result;
        *(volatile u16 *)&next2->clip = (u16)pScriptVariables->seatedAnim;
        *(volatile u8 *)&next2->frameFlags = *(volatile u8 *)&((Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)next2)->result & 0xFE;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->checkingEnabled = 0;
        pScriptVariables->visionSuppressed = 1;
        goto play_seated_animation;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Pilot_ApproachSeatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Pilot_ApproachSeatState;
        pScriptVariables->visionSuppressed = 0;
        pScriptVariables->checkingEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Pilot_ApproachSeatState_run_Children;

f32 M02_M02_Pilot_ApproachSeatState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Pilot_ApproachSeatState_run_Frame *frame;
    LocalVarEntry *child;
    M02_M02_Pilot_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Pilot_ApproachSeatState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Pilot_ApproachSeatState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Pilot_ApproachSeatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state4Waypoint;
        args->followCallback = NULL;
        args->flag18_0 = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->moveResult = ((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Pilot_WalkToSeatState;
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

void M02_M02_Pilot_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Pilot_UnpackStaticResources(ScriptState *pSS) {
}
