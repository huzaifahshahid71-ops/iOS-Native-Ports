#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "payloads.h"

#define M03_M03_BODYGUARDSLEEPING_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 sleepFlags; \
        struct { \
            u8 hitmanInsideArea : 1; \
            u8 awake : 1; \
            u8 flag2DC_2 : 1; \
            u8 : 5; \
            s8 sleepWarningCount; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 wakeTime2; \
    s32 firstSuit; \
    s32 secondSuit; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state1NextState; \
    REF chair; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state3NextState; \
    REF blockingWaypoint; \
    s32 watchedArea; \
    s16 seatedAnim; \
    u8 unknown302[2];

typedef struct {
    M03_M03_BODYGUARDSLEEPING_VARIABLES
} M03_M03_Bodyguardsleeping_Variables;
typedef char check_m03_m03_bodyguardsleeping_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardsleeping_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel_Frame;
typedef char check_m03_m03_bodyguardsleeping_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Frame;
typedef char check_m03_m03_bodyguardsleeping_followtowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Frame) == 0x18) ? 1 : -1];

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
} M03_M03_Bodyguardsleeping_SleepingInChairState_run_Frame;
typedef char check_m03_m03_bodyguardsleeping_sleepinginchairstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardsleeping_SleepingInChairState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Frame;
typedef char check_m03_m03_bodyguardsleeping_walkafterwakingstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingHitman : 1;
            u8 turnedToHitman : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M03_M03_Bodyguardsleeping_WarnHitmanState_run_Frame;
typedef char check_m03_m03_bodyguardsleeping_warnhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardsleeping_WarnHitmanState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Sit_GetUpFrontFast;
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_FollowToWaypointState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardsleeping_FollowToWaypointState;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_SleepingInChairState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_SleepingInChairState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardsleeping_SleepingInChairState;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_PlayWarningSpeech_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_OnStandUp_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_root_run_fc;
const STATECONTROLLER M03_M03_Bodyguardsleeping_root;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WalkAfterWakingState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardsleeping_WalkAfterWakingState;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WarnHitmanState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WarnHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WarnHitmanState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardsleeping_WarnHitmanState;
f32 M03_M03_Bodyguardsleeping_root_enter(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_FollowToWaypointState_run(ScriptState *pSS);
void M03_M03_Bodyguardsleeping_Imports(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_SleepingInChairState_enter(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_SleepingInChairState_run(ScriptState *pSS);
void M03_M03_Bodyguardsleeping_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardsleeping_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardsleeping_on_evm03_bodyguardfollowme(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardsleeping_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Bodyguardsleeping_PlayWarningSpeech(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_OnStandUp(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel(ScriptState *pSS);
void M03_M03_Bodyguardsleeping_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Bodyguardsleeping_root_run(ScriptState *pSS);
void M03_M03_Bodyguardsleeping_StaticImports(ScriptState *pSS);
void M03_M03_Bodyguardsleeping_Initialize(void);
f32 M03_M03_Bodyguardsleeping_PlaySeatedAnimation(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_WalkAfterWakingState_enter(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_WalkAfterWakingState_run(ScriptState *pSS);
void M03_M03_Bodyguardsleeping_UnpackResources(ScriptState *pSS);
void M03_M03_Bodyguardsleeping_UnpackStaticResources(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_WarnHitmanState_enter(ScriptState *pSS);
f32 M03_M03_Bodyguardsleeping_WarnHitmanState_destroy(ScriptState *pSS);
void M03_M03_Bodyguardsleeping_WarnHitmanState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardsleeping_WarnHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Bodyguardsleeping_WarnHitmanState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Bodyguardsleeping_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel_fc,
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
    &M03_M03_Bodyguardsleeping_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M03_M03_Bodyguardsleeping_OnStandUp_fc,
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
    &M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman_fc,
};
static const STATECONTROLLER *const M03_M03_Bodyguardsleeping_virtual_states[] = {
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
    &M03_M03_Bodyguardsleeping_WalkAfterWakingState,
    &M03_M03_Bodyguardsleeping_FollowToWaypointState,
};
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_root_enter_fc = { M03_M03_Bodyguardsleeping_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_FollowToWaypointState_run_fc = { M03_M03_Bodyguardsleeping_FollowToWaypointState_run, sizeof(M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_SleepingInChairState_enter_fc = { M03_M03_Bodyguardsleeping_SleepingInChairState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_SleepingInChairState_run_fc = { M03_M03_Bodyguardsleeping_SleepingInChairState_run, sizeof(M03_M03_Bodyguardsleeping_SleepingInChairState_run_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardsleeping_SleepingInChairState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_PlayWarningSpeech_fc = { M03_M03_Bodyguardsleeping_PlayWarningSpeech, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_OnStandUp_fc = { M03_M03_Bodyguardsleeping_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel_fc = { M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel, sizeof(M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_root_run_fc = { M03_M03_Bodyguardsleeping_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_PlaySeatedAnimation_fc = { M03_M03_Bodyguardsleeping_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WalkAfterWakingState_enter_fc = { M03_M03_Bodyguardsleeping_WalkAfterWakingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_fc = { M03_M03_Bodyguardsleeping_WalkAfterWakingState_run, sizeof(M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman_fc = { M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WarnHitmanState_enter_fc = { M03_M03_Bodyguardsleeping_WarnHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WarnHitmanState_destroy_fc = { M03_M03_Bodyguardsleeping_WarnHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardsleeping_WarnHitmanState_run_fc = { M03_M03_Bodyguardsleeping_WarnHitmanState_run, sizeof(M03_M03_Bodyguardsleeping_WarnHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardsleeping_WarnHitmanState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M03_M03_Bodyguardsleeping_root = { &M03_M03_Bodyguardsleeping_root_run_fc, &M03_M03_Bodyguardsleeping_root_enter_fc, 0, 0, M03_M03_Bodyguardsleeping_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M03_M03_Bodyguardsleeping_FollowToWaypointState = { &M03_M03_Bodyguardsleeping_FollowToWaypointState_run_fc, 0, 0, 0, M03_M03_Bodyguardsleeping_functions, 2, 6, &M03_M03_Bodyguardsleeping_root, 0 };
const STATECONTROLLER M03_M03_Bodyguardsleeping_SleepingInChairState = { &M03_M03_Bodyguardsleeping_SleepingInChairState_run_fc, &M03_M03_Bodyguardsleeping_SleepingInChairState_enter_fc, 0, 0, M03_M03_Bodyguardsleeping_functions, 2, 6, &M03_M03_Bodyguardsleeping_root, 0 };
const STATECONTROLLER M03_M03_Bodyguardsleeping_WalkAfterWakingState = { &M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_fc, &M03_M03_Bodyguardsleeping_WalkAfterWakingState_enter_fc, 0, 0, M03_M03_Bodyguardsleeping_functions, 2, 6, &M03_M03_Bodyguardsleeping_root, 0 };
const STATECONTROLLER M03_M03_Bodyguardsleeping_WarnHitmanState = { &M03_M03_Bodyguardsleeping_WarnHitmanState_run_fc, &M03_M03_Bodyguardsleeping_WarnHitmanState_enter_fc, &M03_M03_Bodyguardsleeping_WarnHitmanState_destroy_fc, M03_M03_Bodyguardsleeping_WarnHitmanState_messages, M03_M03_Bodyguardsleeping_functions, 2, 6, &M03_M03_Bodyguardsleeping_root, 0 };
static const SCRIPTIMPORT M03_M03_Bodyguardsleeping_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Bodyguardsleeping_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Bodyguardsleeping = {
    "M03_M03_Bodyguardsleeping",
    sizeof(M03_M03_Bodyguardsleeping_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M03_M03_Bodyguardsleeping_root,
    &__ob_script_Alllevels_Guard,
    M03_M03_Bodyguardsleeping_virtual_states,
    M03_M03_Bodyguardsleeping_ProcessMessage,
    M03_M03_Bodyguardsleeping_Initialize,
    M03_M03_Bodyguardsleeping_statics,
    M03_M03_Bodyguardsleeping_Imports,
    M03_M03_Bodyguardsleeping_StaticImports,
    M03_M03_Bodyguardsleeping_UnpackResources,
    M03_M03_Bodyguardsleeping_UnpackStaticResources,
    M03_M03_Bodyguardsleeping_properties
};

f32 M03_M03_Bodyguardsleeping_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M03_M03_Bodyguardsleeping_SleepingInChairState;
        pScriptVariables->seatedAnim = anim;
        pScriptVariables->awake = 1;
        pScriptVariables->hitmanInsideArea = 0;
        pScriptVariables->sleepWarningCount = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Children;

f32 M03_M03_Bodyguardsleeping_FollowToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Bodyguardsleeping_FollowToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state1NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Bodyguardsleeping_SleepingInChairState;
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

void M03_M03_Bodyguardsleeping_Imports(ScriptState *pSS) {
    u8 importedValue;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag2DC_2 = importedValue;
    SF.Input(&pScriptVariables->chair, sizeof(pScriptVariables->chair));
    SF.Input(&pScriptVariables->state3NextState, sizeof(pScriptVariables->state3NextState));
    SF.Input(&pScriptVariables->blockingWaypoint, sizeof(pScriptVariables->blockingWaypoint));
    SF.Input(&pScriptVariables->watchedArea, sizeof(pScriptVariables->watchedArea));
    SF.Input(&pScriptVariables->firstSuit, sizeof(pScriptVariables->firstSuit));
    SF.Input(&pScriptVariables->secondSuit, sizeof(pScriptVariables->secondSuit));
    SF.Input(&pScriptVariables->state1NextState, sizeof(pScriptVariables->state1NextState));
}

f32 M03_M03_Bodyguardsleeping_SleepingInChairState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    LocalVarEntry header;
} M03_M03_Bodyguardsleeping_SleepingInChairState_run_Children;

f32 M03_M03_Bodyguardsleeping_SleepingInChairState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 seated : 1;
            u8 : 7;
        } flags;
        u8 padding[3];
        ScriptArgumentWord moveResult;
    } SleepFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runArrivalCallback : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 seated : 1;
        u8 : 7;
        u8 staySeated : 1;
        u8 : 7;
        u8 padding[2];
        s32 bodyPosition;
        s32 duration;
    } SitDownArguments;
    enum { SleepSeconds = 45 };
    const f32 wakeDelay = 10.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    SleepFrame *frame;
    volatile SleepFrame *vframe;
    M03_M03_Bodyguardsleeping_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (SleepFrame *)pFrame;
    vframe = (volatile SleepFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Bodyguardsleeping_SleepingInChairState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Bodyguardsleeping_SleepingInChairState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman_fc);
        return SC_CONTINUE;
    case 2:
        variables->idleState = &M03_M03_Bodyguardsleeping_WalkAfterWakingState;
        {
            volatile MoveArguments *args = (volatile MoveArguments *)pFrame->m_pNextVariables;
            args->waypoint = variables->chair;
            args->followUp = NULL;
            args->runArrivalCallback = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        frame->moveResult = ((volatile MoveArguments *)pFrame->m_pNextVariables)->result;
        variables->wakeTime2 = ScriptImports.Engine__Gettime() + wakeDelay;
        {
            volatile SitDownArguments *args = (volatile SitDownArguments *)pFrame->m_pNextVariables;
            args->duration = SleepSeconds;
            args->bodyPosition = 0;
            args->staySeated = 0;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 4:
        vframe->flags.seated = ((const SitDownArguments *)pFrame->m_pNextVariables)->seated;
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

void M03_M03_Bodyguardsleeping_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *callFrame;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->area == pScriptVariables->watchedArea) {
        pScriptVariables->hitmanInsideArea = 1;
        __ob_rt_call(pSS, callFrame, 3, &M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman_fc);
    }
    SF.Free(callFrame);
}

void M03_M03_Bodyguardsleeping_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->watchedArea) {
        pScriptVariables->hitmanInsideArea = 0;
    }
}

void M03_M03_Bodyguardsleeping_on_evm03_bodyguardfollowme(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Bodyguardsleeping_FollowToWaypointState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Bodyguardsleeping_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->subject == Alllevels_Perceptionconverter_savedHitman) {
        __ob_rt_call(pSS, callFrame, 4, &M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman_fc);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_5:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_5;
        }
    }
    SF.Free(callFrame);
}

f32 M03_M03_Bodyguardsleeping_PlayWarningSpeech(ScriptState *pSS) {
    typedef struct {
        u8 beforeWarningCount[SC_MEMBER_OFFSET(M03_M03_Bodyguardsleeping_Variables, sleepFlags) + 1];
        s8 warningCount;
    } SleepingBodyguardVariables;
    typedef char check_sleeping_bodyguard_layout[(sizeof(void *) != 4 || sizeof(SleepingBodyguardVariables) == 0x2DE) ? 1 : -1];
    LocalVarEntry *pFrame;
    const SleepingBodyguardVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            switch (variables->warningCount) {
            case 1:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/SecurityGuardingOperaS/Male03/M03_SGOS_M03_01G");
                break;
            case 2:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/SecurityGuardingOperaS/Male03/M03_SGOS_M03_02G");
                break;
            case 3:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/SecurityGuardingOperaS/Male03/M03_SGOS_M03_03G");
                break;
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Bodyguardsleeping_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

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
        self = pSS->m_rThis;
        ScriptImports.Zhm3Actor__Enablevision(self, self);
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

f32 M03_M03_Bodyguardsleeping_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        eInterestlevel result;
        volatile eInterestlevel level;
        volatile ePerceptionType type;
    } InterestFilterFrame;
    typedef char check_interest_filter_frame[(sizeof(void *) != 4 || sizeof(InterestFilterFrame) == 0x20) ? 1 : -1];
    LocalVarEntry *pFrame;
    InterestFilterFrame *filter;
    M03_M03_Bodyguardsleeping_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    filter = (InterestFilterFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (filter->level != eInterestlevel_Neutral || (filter->type != ePerceptionType_Sound_FootStep && filter->type != ePerceptionType_Sound_Door)) {
            ScriptImports.Zhm3Actor__Enablevision(pSS->m_rThis, pSS->m_rThis);
            variables->visionSuppressed = 0;
            variables->awake = 1;
        }
        filter->result = filter->level;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Bodyguardsleeping_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Bodyguardsleeping_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_evm03_bodyguardfollowme:
        M03_M03_Bodyguardsleeping_on_evm03_bodyguardfollowme(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M03_M03_Bodyguardsleeping_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M03_M03_Bodyguardsleeping_on_checkinsideenter(pSS, msg, pData);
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

f32 M03_M03_Bodyguardsleeping_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Bodyguardsleeping_root_enter_fc);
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

void M03_M03_Bodyguardsleeping_StaticImports(ScriptState *pSS) {
}

void M03_M03_Bodyguardsleeping_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    LocalVarEntry header;
} M03_M03_Bodyguardsleeping_PlaySeatedAnimation_Children;

f32 M03_M03_Bodyguardsleeping_PlaySeatedAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Bodyguardsleeping_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Bodyguardsleeping_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->wakeTime2 < ScriptImports.Engine__Gettime()) {
            pScriptVariables->awake = 0;
            self = pSS->m_rThis;
            ScriptImports.Zhm3Actor__Disablevision(self, self);
            pScriptVariables->visionSuppressed = 1;
            next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            *(volatile u16 *)&next->clip = (u16)pScriptVariables->seatedAnim;
            *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySeatedAnimation_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Bodyguardsleeping_WalkAfterWakingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        pScriptVariables->idleState = &M03_M03_Bodyguardsleeping_WalkAfterWakingState;
        ScriptImports.Zhm3Actor__Enablevision(self, self);
        pScriptVariables->visionSuppressed = 0;
        pScriptVariables->awake = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Children;

f32 M03_M03_Bodyguardsleeping_WalkAfterWakingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Bodyguardsleeping_WalkAfterWakingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state3NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Bodyguardsleeping_SleepingInChairState;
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

void M03_M03_Bodyguardsleeping_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Bodyguardsleeping_UnpackStaticResources(ScriptState *pSS) {
}

f32 M03_M03_Bodyguardsleeping_WakeUpOnSuspiciousHitman(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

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
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) == 0 || (u32)pScriptVariables->perception.level >= eInterestlevel_Strange) {
            break;
        }
        if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == pScriptVariables->secondSuit || ScriptImports.Silevelcontrol__Getcurrenthitmansuit() == pScriptVariables->firstSuit) {
            break;
        }
        if (!(pScriptVariables->flags & 2) && (pScriptVariables->sleepFlags & 1)) {
            pScriptVariables->getUpAnim = Alllevels_Human_savedAnim_Sit_GetUpFrontFast;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Bodyguardsleeping_WarnHitmanState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Bodyguardsleeping_WarnHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Bodyguardsleeping_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->sleepWarningCount = (u8)pScriptVariables->sleepWarningCount + 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Bodyguardsleeping_WarnHitmanState_destroy(ScriptState *pSS) {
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
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Bodyguardsleeping_WarnHitmanState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M03_M03_Bodyguardsleeping_WarnHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M03_M03_Bodyguardsleeping_WarnHitmanState_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardsleeping_WarnHitmanState_run_Children;

f32 M03_M03_Bodyguardsleeping_WarnHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M03_M03_Bodyguardsleeping_Variables, sleepFlags)];
        u32 hitmanInsideArea : 1;
        u32 awake : 1;
        u32 : 6;
        s32 warningCount : 8;
        u32 : 16;
        u8 beforeBlockingWaypoint[SC_MEMBER_OFFSET(M03_M03_Bodyguardsleeping_Variables, blockingWaypoint) - SC_MEMBER_OFFSET(M03_M03_Bodyguardsleeping_Variables, wakeTime2)];
        REF blockingWaypoint;
    } SleepingBodyguardVariables;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 facingHitman : 1;
            u8 turnedToHitman : 1;
            u8 : 6;
        } flags;
        u8 padding[3];
        ScriptArgumentWord moveResult;
    } DenyAccessFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 instant : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } FaceArguments;
    typedef volatile struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runArrivalCallback : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    enum { WarningsBeforeAttack = 4,
        PlayOnce = 1 };
    const f32 faceTolerance = 10.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    DenyAccessFrame *frame;
    volatile DenyAccessFrame *vframe;
    const SleepingBodyguardVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (DenyAccessFrame *)pFrame;
    vframe = (volatile DenyAccessFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Bodyguardsleeping_WarnHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Bodyguardsleeping_WarnHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->warningCount >= WarningsBeforeAttack) {
            ((volatile Alllevels_Human_MakeActorVisible_Frame *)pFrame->m_pNextVariables)->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_MakeActorVisible_fc);
            return SC_CONTINUE;
        }
    case 2:
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->instant = 1;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->tolerance = faceTolerance;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        vframe->flags.turnedToHitman = ((const FaceArguments *)pFrame->m_pNextVariables)->turned;
        ((MoveArguments *)pFrame->m_pNextVariables)->waypoint = variables->blockingWaypoint;
        ((MoveArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        ((MoveArguments *)pFrame->m_pNextVariables)->runArrivalCallback = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        frame->moveResult = ((MoveArguments *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 5, &M03_M03_Bodyguardsleeping_PlayWarningSpeech_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
    case 7:
    case 8:
watch:
        if (variables->hitmanInsideArea) {
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 12:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Bodyguardsleeping_SleepingInChairState;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->instant = 1;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->tolerance = faceTolerance;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 11:
        vframe->flags.facingHitman = ((const FaceArguments *)pFrame->m_pNextVariables)->turned;
        goto watch;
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
