#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M03_M03_SCREAMINGCIVILIANGIRL_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 screamFlags; \
        struct { \
            u8 screamPending : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 lastScreamTime; \
    REF showerWaypoint; \
    s32 screamSpeech; \
    anim screamLoopClip; \
    anim screamClip; \
    v3 startDirection; \
    v3 startPosition;

typedef struct {
    M03_M03_SCREAMINGCIVILIANGIRL_VARIABLES
} M03_M03_Screamingciviliangirl_Variables;
typedef char check_m03_m03_screamingciviliangirl_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Screamingciviliangirl_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingStart : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M03_M03_Screamingciviliangirl_ReturnToStartState_run_Frame;
typedef char check_m03_m03_screamingciviliangirl_returntostartstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Screamingciviliangirl_ReturnToStartState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame;
typedef char check_m03_m03_screamingciviliangirl_runtoshowerandscreamstate_f181_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_Frame;
typedef char check_m03_m03_screamingciviliangirl_runtoshowerandscreamstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_Frame) == 0x18) ? 1 : -1];

extern s8 M03_M03_Screamingciviliangirl_savedStatic1;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern u8 M03_M03_Screamingciviliangirl_savedRunGirlsPending;
extern REF M03_M03_Screamingciviliangirl_savedGirls[3];
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_root_run_fc;
const STATECONTROLLER M03_M03_Screamingciviliangirl_root;
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_state1_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_ReturnToStartState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_ReturnToStartState_run_fc;
const STATECONTROLLER M03_M03_Screamingciviliangirl_ReturnToStartState;
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_fc;
const STATECONTROLLER M03_M03_Screamingciviliangirl_RunToShowerAndScreamState;
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_PlayScreamIfDue_fc;
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_fc;
const STATECONTROLLER M03_M03_Screamingciviliangirl_state1;
f32 M03_M03_Screamingciviliangirl_root_enter(ScriptState *pSS);
void M03_M03_Screamingciviliangirl_Imports(ScriptState *pSS);
void M03_M03_Screamingciviliangirl_on_evm03_rungirls(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Screamingciviliangirl_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Screamingciviliangirl_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Screamingciviliangirl_root_run(ScriptState *pSS);
void M03_M03_Screamingciviliangirl_StaticImports(ScriptState *pSS);
void M03_M03_Screamingciviliangirl_Initialize(void);
f32 M03_M03_Screamingciviliangirl_state1_enter(ScriptState *pSS);
f32 M03_M03_Screamingciviliangirl_ReturnToStartState_enter(ScriptState *pSS);
f32 M03_M03_Screamingciviliangirl_ReturnToStartState_run(ScriptState *pSS);
void M03_M03_Screamingciviliangirl_ReturnToStartState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Screamingciviliangirl_ReturnToStartState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter(ScriptState *pSS);
f32 M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run(ScriptState *pSS);
f32 M03_M03_Screamingciviliangirl_PlayScreamIfDue(ScriptState *pSS);
f32 M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181(ScriptState *pSS);
void M03_M03_Screamingciviliangirl_UnpackResources(ScriptState *pSS);
void M03_M03_Screamingciviliangirl_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Screamingciviliangirl_functions[] = {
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
};
static const FUNCTIONCONTROLLER *const M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_functions[] = {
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
    &M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_fc,
    &SuspendState_run_fc,
    &M03_M03_Screamingciviliangirl_state1_enter_fc,
};
static const STATECONTROLLER *const M03_M03_Screamingciviliangirl_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_root_enter_fc = { M03_M03_Screamingciviliangirl_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_root_run_fc = { M03_M03_Screamingciviliangirl_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_state1_enter_fc = { M03_M03_Screamingciviliangirl_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_ReturnToStartState_enter_fc = { M03_M03_Screamingciviliangirl_ReturnToStartState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_ReturnToStartState_run_fc = { M03_M03_Screamingciviliangirl_ReturnToStartState_run, sizeof(M03_M03_Screamingciviliangirl_ReturnToStartState_run_Frame), SC_LOCALS_SIZE(M03_M03_Screamingciviliangirl_ReturnToStartState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter_fc = { M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_fc = { M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run, sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_Frame), SC_LOCALS_SIZE(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_PlayScreamIfDue_fc = { M03_M03_Screamingciviliangirl_PlayScreamIfDue, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_fc = { M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181, sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame), SC_LOCALS_SIZE(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame, unknown17), 0 };
const STATECONTROLLER M03_M03_Screamingciviliangirl_root = { &M03_M03_Screamingciviliangirl_root_run_fc, &M03_M03_Screamingciviliangirl_root_enter_fc, 0, 0, M03_M03_Screamingciviliangirl_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Screamingciviliangirl_ReturnToStartState = { &M03_M03_Screamingciviliangirl_ReturnToStartState_run_fc, &M03_M03_Screamingciviliangirl_ReturnToStartState_enter_fc, 0, M03_M03_Screamingciviliangirl_ReturnToStartState_messages, M03_M03_Screamingciviliangirl_functions, 3, 5, &M03_M03_Screamingciviliangirl_state1, 0 };
const STATECONTROLLER M03_M03_Screamingciviliangirl_RunToShowerAndScreamState = { &M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_fc, &M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter_fc, 0, M03_M03_Screamingciviliangirl_ReturnToStartState_messages, M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_functions, 3, 5, &M03_M03_Screamingciviliangirl_state1, 0 };
const STATECONTROLLER M03_M03_Screamingciviliangirl_state1 = { &SuspendState_run_fc, &M03_M03_Screamingciviliangirl_state1_enter_fc, 0, M03_M03_Screamingciviliangirl_ReturnToStartState_messages, M03_M03_Screamingciviliangirl_functions, 2, 5, &M03_M03_Screamingciviliangirl_root, 0 };
static const SCRIPTIMPORT M03_M03_Screamingciviliangirl_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
extern REF M03_M03_Screamingciviliangirl_savedGirls[3];
extern u8 M03_M03_Screamingciviliangirl_savedRunGirlsPending;
static const SAVEGAMESTATICS M03_M03_Screamingciviliangirl_statics[] = { { SGST_RAW, sizeof(M03_M03_Screamingciviliangirl_savedGirls), M03_M03_Screamingciviliangirl_savedGirls }, { SGST_RAW, sizeof(M03_M03_Screamingciviliangirl_savedStatic1), &M03_M03_Screamingciviliangirl_savedStatic1 }, { SGST_RAW, sizeof(M03_M03_Screamingciviliangirl_savedRunGirlsPending), &M03_M03_Screamingciviliangirl_savedRunGirlsPending }, { SGST_END, 0, 0 } };
typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 returnToStart : 1;
            u8 : 7;
        };
    };
    u8 flags0Pad[3];
    u8 unknown4[56];
} M03_M03_Screamingciviliangirl_ReturnToStartState_Variables;
typedef char check_m03_m03_screamingciviliangirl_returntostartstate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Screamingciviliangirl_ReturnToStartState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    f32 calmDownTime;
    u8 unknown4[56];
} M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_Variables;
typedef char check_m03_m03_screamingciviliangirl_runtoshowerandscreamstate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M03_M03_Screamingciviliangirl_ReturnToStartState_Variables returnToStartState;
    M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_Variables runToShowerAndScreamState;
    Alllevels_Civilian_StateVariables inherited;
} M03_M03_Screamingciviliangirl_StateVariables;

const SCRIPTCREATOR __ob_script_M03_M03_Screamingciviliangirl = {
    "M03_M03_Screamingciviliangirl",
    sizeof(M03_M03_Screamingciviliangirl_Variables),
    sizeof(M03_M03_Screamingciviliangirl_StateVariables),
    &M03_M03_Screamingciviliangirl_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Screamingciviliangirl_virtual_states,
    M03_M03_Screamingciviliangirl_ProcessMessage,
    M03_M03_Screamingciviliangirl_Initialize,
    M03_M03_Screamingciviliangirl_statics,
    M03_M03_Screamingciviliangirl_Imports,
    M03_M03_Screamingciviliangirl_StaticImports,
    M03_M03_Screamingciviliangirl_UnpackResources,
    M03_M03_Screamingciviliangirl_UnpackStaticResources,
    M03_M03_Screamingciviliangirl_properties
};



f32 M03_M03_Screamingciviliangirl_root_enter(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord baseFlags;
        u8 beforeDefaultState[SC_MEMBER_OFFSET(M03_M03_Screamingciviliangirl_Variables, idleState) - SC_MEMBER_OFFSET(M03_M03_Screamingciviliangirl_Variables, lastVisualFlags)];
        const STATECONTROLLER *defaultState;
        u8 beforeCivilianFlags[SC_MEMBER_OFFSET(M03_M03_Screamingciviliangirl_Variables, civFlags) - SC_MEMBER_OFFSET(M03_M03_Screamingciviliangirl_Variables, approachSource)];
        ScriptFlagWord civilianFlags;
        u8 beforeGirlFlags[SC_MEMBER_OFFSET(M03_M03_Screamingciviliangirl_Variables, screamFlags) - SC_MEMBER_OFFSET(M03_M03_Screamingciviliangirl_Variables, warnedDress)];
        ScriptFlagWord girlFlags;
        f32 screamTimer;
        u8 beforeClips[SC_MEMBER_OFFSET(M03_M03_Screamingciviliangirl_Variables, screamLoopClip) - SC_MEMBER_OFFSET(M03_M03_Screamingciviliangirl_Variables, showerWaypoint)];
        anim screamLoopClip;
        anim screamClip;
        v3 initialDir;
        v3 initialPos;
    } ScreamingGirlVariables;
    typedef char check_screaming_girl_layout[(sizeof(void *) != 4 ||
                                                 sizeof(ScreamingGirlVariables) == 0x2bc)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ScreamingGirlVariables *vars = (ScreamingGirlVariables *)pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        vars->screamTimer = 0.0f;
        vars->girlFlags.bits.b0 = 1;
        vars->screamClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shower_Scream");
        vars->screamLoopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shower_Scream_Loop");
        vars->baseFlags.bits.b9 = 0;
        vars->civilianFlags.bits.b2 = 0;
        M03_M03_Screamingciviliangirl_savedGirls[(s8)M03_M03_Screamingciviliangirl_savedStatic1] = pSS->m_rThis;
        M03_M03_Screamingciviliangirl_savedStatic1 += 1;
        vars->defaultState = &M03_M03_Screamingciviliangirl_ReturnToStartState;
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &vars->initialPos, &vars->initialDir);
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Screamingciviliangirl_Imports(ScriptState *pSS) {
    M03_M03_Screamingciviliangirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->showerWaypoint, sizeof(pScriptVariables->showerWaypoint));
    SF.Input(&pScriptVariables->screamSpeech, sizeof(pScriptVariables->screamSpeech));
}

void M03_M03_Screamingciviliangirl_on_evm03_rungirls(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Screamingciviliangirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Screamingciviliangirl_RunToShowerAndScreamState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Screamingciviliangirl_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Screamingciviliangirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->subject == Alllevels_Perceptionconverter_savedHitman) && ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Screamingciviliangirl_RunToShowerAndScreamState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Screamingciviliangirl_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Screamingciviliangirl_on_objectvisible(pSS, MSG_objectvisible, pData);
        return;
    case MSG_evm03_rungirls:
        M03_M03_Screamingciviliangirl_on_evm03_rungirls(pSS, MSG_evm03_rungirls, pData);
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

f32 M03_M03_Screamingciviliangirl_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Screamingciviliangirl_root_enter_fc);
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

void M03_M03_Screamingciviliangirl_StaticImports(ScriptState *pSS) {
}

void M03_M03_Screamingciviliangirl_Initialize(void) {
    M03_M03_Screamingciviliangirl_savedStatic1 = 0;
    M03_M03_Screamingciviliangirl_savedRunGirlsPending = 1;
}

f32 M03_M03_Screamingciviliangirl_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Screamingciviliangirl_Variables *pScriptVariables;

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

f32 M03_M03_Screamingciviliangirl_ReturnToStartState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Screamingciviliangirl_ReturnToStartState_Variables *pStateVariables;
    M03_M03_Screamingciviliangirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Screamingciviliangirl_ReturnToStartState;
        pStateVariables->stateFlags |= 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M03_M03_Screamingciviliangirl_ReturnToStartState_run_Children;

f32 M03_M03_Screamingciviliangirl_ReturnToStartState_run(ScriptState *pSS) {
    typedef struct {
        u8 returnToStart : 1;
        u8 : 7;
    } ScreamingGirlStateVariables;
    typedef struct {
        LocalVarEntry header;
        u8 facingStart : 1;
        u8 : 7;
        ScriptArgumentWord moveResult;
    } ReturnFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 instant : 1;
        u8 : 7;
        f32 tolerance;
        v3 direction;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        sptr duration;
    } IdleArguments;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    volatile ReturnFrame *frame;
    const M03_M03_Screamingciviliangirl_Variables *variables;
    ScreamingGirlStateVariables *state;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile ReturnFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Screamingciviliangirl_ReturnToStartState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Screamingciviliangirl_ReturnToStartState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (state->returnToStart) {
            state->returnToStart = 0;
            {
                volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
                move->destination = variables->startPosition;
                move->followUp = NULL;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        }
idle:
        ((volatile IdleArguments *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        frame->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->direction = variables->startDirection;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->instant = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 3:
        frame->facingStart = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        goto idle;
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

void M03_M03_Screamingciviliangirl_ReturnToStartState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if ((u32)payload->level >= eInterestlevel_Threatening) {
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

void M03_M03_Screamingciviliangirl_ReturnToStartState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Screamingciviliangirl_ReturnToStartState_on_perception(pSS, msg, pData);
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
    LocalVarEntry header;
    M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181;
} M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter_Children;

f32 M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Screamingciviliangirl_PlayScreamIfDue_fc);
        return SC_CONTINUE;
    case 3:
        pStateVariables->calmDownTime = (f32)(ScriptImports.Engine__Gettime() + 200.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_Children;

f32 M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord waypointResult;
    } ScreamFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WaypointArguments;
    enum { PlayOnce = 1 };
    const f32 hitmanCloseDistance = 100.0f;
    const f32 hitmanGoneDistance = 1000.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Screamingciviliangirl_Variables *variables;
    const M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->showerWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile ScreamFrame *)pFrame)->waypointResult = ((const WaypointArguments *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->screamClip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 9:
wait:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        if (ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < hitmanCloseDistance) {
            __ob_rt_call(pSS, pFrame, 7, &M03_M03_Screamingciviliangirl_PlayScreamIfDue_fc);
            return SC_CONTINUE;
        }
    case 7: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->screamLoopClip;
        args->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 8:
        if (state->calmDownTime < ScriptImports.Engine__Gettime() &&
            hitmanGoneDistance < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            variables->perception.level = eInterestlevel_Neutral;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Screamingciviliangirl_ReturnToStartState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        goto wait;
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

f32 M03_M03_Screamingciviliangirl_PlayScreamIfDue(ScriptState *pSS) {
    const f32 screamInterval = 5.0f;
    LocalVarEntry *pFrame;
    M03_M03_Screamingciviliangirl_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Engine__Gettime() > variables->lastScreamTime + screamInterval) {
            variables->lastScreamTime = ScriptImports.Engine__Gettime();
            variables->screamPending = 0;
            ScriptImports.Zhm3Actor__Playresourceasspeech(pSS->m_rThis, variables->screamSpeech);
            ScriptImports.Silevelcontrol__Audioaddpauseobject(variables->screamSpeech);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame *frame;
    const volatile M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame *vframe;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame *)pFrame;
    vframe = (const volatile M03_M03_Screamingciviliangirl_RunToShowerAndScreamState_F181_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!M03_M03_Screamingciviliangirl_savedRunGirlsPending) {
            break;
        }
        M03_M03_Screamingciviliangirl_savedRunGirlsPending = 0;
        frame->counter = 0;
        for (;;) {
        case 2:
        case 5:
            if ((s8)vframe->counter >= (s8)M03_M03_Screamingciviliangirl_savedStatic1) {
                return __ob_rt_return(pSS);
            }
            self = pSS->m_rThis;
            if (M03_M03_Screamingciviliangirl_savedGirls[(s8)vframe->counter] != self) {
                SF.SendScriptCommand(M03_M03_Screamingciviliangirl_savedGirls[(s8)vframe->counter], MSG_evm03_rungirls, NULL, self);
                if (__ob_rt_check_timeout(pSS, 3)) {
                    return 0.0f;
                }
            }
        case 3:
        case 4:
            frame->counter = vframe->counter + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Screamingciviliangirl_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Screamingciviliangirl_UnpackStaticResources(ScriptState *pSS) {
}
