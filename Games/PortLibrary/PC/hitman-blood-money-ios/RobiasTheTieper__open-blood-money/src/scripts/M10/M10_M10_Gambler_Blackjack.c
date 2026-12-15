#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M10_M10_GAMBLER_BLACKJACK_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    REF table; \
    const char *unknown294; \
    const char *unknown298; \
    const char *unknown29C; \
    const char *unknown2A0; \
    REF cards;

typedef struct {
    M10_M10_GAMBLER_BLACKJACK_VARIABLES
} M10_M10_Gambler_Blackjack_Variables;
typedef char check_m10_m10_gambler_blackjack_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Gambler_Blackjack_Variables) == 0x2a8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *state;
} M10_M10_Gambler_Blackjack_SetIdleState_Frame;
typedef char check_m10_m10_gambler_blackjack_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Gambler_Blackjack_SetIdleState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Gambler_Blackjack_IsObjectInsideBox_Frame;
typedef char check_m10_m10_gambler_blackjack_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Gambler_Blackjack_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Gambler_Blackjack_RandomIntInRange_Frame;
typedef char check_m10_m10_gambler_blackjack_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Gambler_Blackjack_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim getCard;
    anim lose;
    anim win;
    u8 unknown1A[2];
} M10_M10_Gambler_Blackjack_root_enter_Frame;
typedef char check_m10_m10_gambler_blackjack_root_enter_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Gambler_Blackjack_root_enter_Frame) == 0x1c) ? 1 : -1];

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
    s32 approachResult;
} M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run_Frame;
typedef char check_m10_m10_gambler_blackjack_walktoblackjacktablestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    f32 winDelay;
    f32 timeSinceWin;
} M10_M10_Gambler_Blackjack_PlayBlackjackState_run_Frame;
typedef char check_m10_m10_gambler_blackjack_playblackjackstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Gambler_Blackjack_PlayBlackjackState_run_Frame) == 0x20) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Civilian_IdleState;
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsActorBeingPushed_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
extern const STATECONTROLLER Alllevels_Human_AttackTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MakeActorVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SaveInterruptedState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartEatingBites_fc;
extern const STATECONTROLLER Alllevels_Human_ConsumeItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayWaitingIdle_fc;
extern const STATECONTROLLER Alllevels_Human_DropRightHandItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItem_fc;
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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_Loose;
extern anim M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_GetCard;
extern anim M10_M10_Gambler_Blackjack_savedAnim__Special_RouletteWin_01;

extern f32 M10_M10_Gambler_Blackjack_savedStatic3;

const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run_fc;
const STATECONTROLLER M10_M10_Gambler_Blackjack_WalkToBlackjackTableState;
const STATECONTROLLER M10_M10_Gambler_Blackjack_state1;
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_PlayBlackjackState_run_fc;
const STATECONTROLLER M10_M10_Gambler_Blackjack_PlayBlackjackState;
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_root_run_fc;
const STATECONTROLLER M10_M10_Gambler_Blackjack_root;
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_SetIdleState_fc;
f32 M10_M10_Gambler_Blackjack_root_enter(ScriptState *pSS);
void M10_M10_Gambler_Blackjack_Imports(ScriptState *pSS);
f32 M10_M10_Gambler_Blackjack_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Gambler_Blackjack_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_on_evm10_startplaying(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run(ScriptState *pSS);
f32 M10_M10_Gambler_Blackjack_PlayBlackjackState_run(ScriptState *pSS);
f32 M10_M10_Gambler_Blackjack_root_run(ScriptState *pSS);
void M10_M10_Gambler_Blackjack_StaticImports(ScriptState *pSS);
void M10_M10_Gambler_Blackjack_Initialize(void);
f32 M10_M10_Gambler_Blackjack_SetIdleState(ScriptState *pSS);
void M10_M10_Gambler_Blackjack_UnpackResources(ScriptState *pSS);
void M10_M10_Gambler_Blackjack_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Gambler_Blackjack_functions[] = {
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
    &M10_M10_Gambler_Blackjack_IsObjectInsideBox_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Gambler_Blackjack_virtual_states[] = {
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
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_root_enter_fc = { M10_M10_Gambler_Blackjack_root_enter, sizeof(M10_M10_Gambler_Blackjack_root_enter_Frame), SC_LOCALS_SIZE(M10_M10_Gambler_Blackjack_root_enter_Frame, lose), 0 };
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_RandomIntInRange_fc = { M10_M10_Gambler_Blackjack_RandomIntInRange, sizeof(M10_M10_Gambler_Blackjack_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Gambler_Blackjack_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_IsObjectInsideBox_fc = { M10_M10_Gambler_Blackjack_IsObjectInsideBox, sizeof(M10_M10_Gambler_Blackjack_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Gambler_Blackjack_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run_fc = { M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run, sizeof(M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run_Frame), SC_LOCALS_SIZE(M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_PlayBlackjackState_run_fc = { M10_M10_Gambler_Blackjack_PlayBlackjackState_run, sizeof(M10_M10_Gambler_Blackjack_PlayBlackjackState_run_Frame), SC_LOCALS_SIZE(M10_M10_Gambler_Blackjack_PlayBlackjackState_run_Frame, flags), 0 };
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_root_run_fc = { M10_M10_Gambler_Blackjack_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Gambler_Blackjack_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Gambler_Blackjack_SetIdleState_Frame, state), SC_MEMBER_END(M10_M10_Gambler_Blackjack_SetIdleState_Frame, state), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Gambler_Blackjack_SetIdleState_fc = { M10_M10_Gambler_Blackjack_SetIdleState, sizeof(M10_M10_Gambler_Blackjack_SetIdleState_Frame), 0, M10_M10_Gambler_Blackjack_SetIdleState_fc_strings };
static unsigned short M10_M10_Gambler_Blackjack_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M10_M10_Gambler_Blackjack_Variables, unknown294), SC_MEMBER_END(M10_M10_Gambler_Blackjack_Variables, unknown2A0), FIXUP_END };
const STATECONTROLLER M10_M10_Gambler_Blackjack_root = { &M10_M10_Gambler_Blackjack_root_run_fc, &M10_M10_Gambler_Blackjack_root_enter_fc, 0, 0, M10_M10_Gambler_Blackjack_functions, 1, 5, &Alllevels_Civilian_root, M10_M10_Gambler_Blackjack_root_strings };
const STATECONTROLLER M10_M10_Gambler_Blackjack_WalkToBlackjackTableState = { &M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run_fc, 0, 0, M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_messages, M10_M10_Gambler_Blackjack_functions, 3, 5, &M10_M10_Gambler_Blackjack_state1, 0 };
const STATECONTROLLER M10_M10_Gambler_Blackjack_state1 = { &SuspendState_run_fc, 0, 0, 0, M10_M10_Gambler_Blackjack_functions, 2, 5, &M10_M10_Gambler_Blackjack_root, 0 };
const STATECONTROLLER M10_M10_Gambler_Blackjack_PlayBlackjackState = { &M10_M10_Gambler_Blackjack_PlayBlackjackState_run_fc, 0, 0, 0, M10_M10_Gambler_Blackjack_functions, 3, 5, &M10_M10_Gambler_Blackjack_state1, 0 };
static const SCRIPTIMPORT M10_M10_Gambler_Blackjack_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern anim M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_GetCard;
extern anim M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_Loose;
extern anim M10_M10_Gambler_Blackjack_savedAnim__Special_RouletteWin_01;
static const SAVEGAMESTATICS M10_M10_Gambler_Blackjack_statics[] = { { SGST_RAW, sizeof(M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_GetCard), &M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_GetCard }, { SGST_RAW, sizeof(M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_Loose), &M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_Loose }, { SGST_RAW, sizeof(M10_M10_Gambler_Blackjack_savedAnim__Special_RouletteWin_01), &M10_M10_Gambler_Blackjack_savedAnim__Special_RouletteWin_01 }, { SGST_RAW, sizeof(M10_M10_Gambler_Blackjack_savedStatic3), &M10_M10_Gambler_Blackjack_savedStatic3 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Gambler_Blackjack = {
    "M10_M10_Gambler_Blackjack",
    sizeof(M10_M10_Gambler_Blackjack_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Gambler_Blackjack_root,
    &__ob_script_Alllevels_Civilian,
    M10_M10_Gambler_Blackjack_virtual_states,
    0,
    M10_M10_Gambler_Blackjack_Initialize,
    M10_M10_Gambler_Blackjack_statics,
    M10_M10_Gambler_Blackjack_Imports,
    M10_M10_Gambler_Blackjack_StaticImports,
    M10_M10_Gambler_Blackjack_UnpackResources,
    M10_M10_Gambler_Blackjack_UnpackStaticResources,
    M10_M10_Gambler_Blackjack_properties
};

f32 M10_M10_Gambler_Blackjack_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile anim getCard;
        volatile anim lose;
        volatile anim win;
    } LookupFrame;
    typedef char check_lookup_frame[(sizeof(void *) != 4 || sizeof(LookupFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        anim clip;
        const char *path;
        anim cached;
    } AnimationLookup;
    typedef char check_animation_lookup[(sizeof(void *) != 4 || sizeof(AnimationLookup) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } QueueStateArguments;
    anim *const winClip = &M10_M10_Gambler_Blackjack_savedAnim__Special_RouletteWin_01;
    LocalVarEntry *pFrame;
    M10_M10_Gambler_Blackjack_Variables *variables;
    LookupFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (LookupFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(AnimationLookup));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AnimationLookup);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->lookAtEnabled = 0;
        {
            volatile AnimationLookup *args = (volatile AnimationLookup *)pFrame->m_pNextVariables;
            args->path = "/_Special/BlackJack_P1_GetCard";
            args->cached = M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_GetCard;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 3: {
        AnimationLookup *lookup = (AnimationLookup *)pFrame->m_pNextVariables;
        lookup->path = "/_Special/BlackJack_P1_Loose";
        frame->getCard = lookup->clip;
        M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_GetCard = frame->getCard;
    }
        ((volatile AnimationLookup *)pFrame->m_pNextVariables)->cached = M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_Loose;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 4: {
        AnimationLookup *lookup = (AnimationLookup *)pFrame->m_pNextVariables;
        lookup->path = "/_Special/RouletteWin_01";
        frame->lose = lookup->clip;
        M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_Loose = frame->lose;
    }
        ((volatile AnimationLookup *)pFrame->m_pNextVariables)->cached = *winClip;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 5: {
        AnimationLookup *lookup = (AnimationLookup *)pFrame->m_pNextVariables;
        frame->win = lookup->clip;
        *winClip = frame->win;
        ((volatile QueueStateArguments *)lookup)->state = &M10_M10_Gambler_Blackjack_WalkToBlackjackTableState;
    }
        __ob_rt_call(pSS, pFrame, 6, &M10_M10_Gambler_Blackjack_SetIdleState_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Gambler_Blackjack_Imports(ScriptState *pSS) {
    M10_M10_Gambler_Blackjack_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->table, sizeof(pScriptVariables->table));
    SF.Input(&pScriptVariables->cards, sizeof(pScriptVariables->cards));
}

f32 M10_M10_Gambler_Blackjack_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Gambler_Blackjack_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Gambler_Blackjack_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Gambler_Blackjack_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Gambler_Blackjack_RandomIntInRange_Frame *)pFrame;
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

f32 M10_M10_Gambler_Blackjack_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Gambler_Blackjack_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Gambler_Blackjack_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Gambler_Blackjack_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Gambler_Blackjack_IsObjectInsideBox_Frame *)pFrame;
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

void M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_on_evm10_startplaying(ScriptState *pSS, ZMSG msg, void *pData) {
    M10_M10_Gambler_Blackjack_SetIdleState_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Gambler_Blackjack_SetIdleState_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->state = &M10_M10_Gambler_Blackjack_PlayBlackjackState;
    __ob_rt_call(pSS, &callFrame->header, 5, &M10_M10_Gambler_Blackjack_SetIdleState_fc);
    SF.Free(callFrame);
}

void M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm10_startplaying:
        M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_on_evm10_startplaying(pSS, msg, pData);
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

f32 M10_M10_Gambler_Blackjack_WalkToBlackjackTableState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 padding[3];
        s32 approachResult;
    } TableFrame;
    typedef struct {
        LocalVarEntry header;
        s32 movementResult;
        u8 useFollowupApproach : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *approachOverride;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    enum { CallFrameSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame),
        TurnToWaypointSlot = 50 };
    const f32 turnTolerance = 10.0f;
    u16 frameSize = CallFrameSize;
    LocalVarEntry *pFrame;
    TableFrame *frame;
    volatile TableFrame *vframe;
    const M10_M10_Gambler_Blackjack_Variables *variables;
    u16 turnFrameSize;
    LocalVarEntry *allocated;
    LocalVarEntry *child;
    volatile ApproachArguments *approach;
    volatile TurnArguments *turn;
    REF table;

    pFrame = __ob_rt_frame(pSS);
    frame = (TableFrame *)pFrame;
    vframe = (volatile TableFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        turnFrameSize = SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot)->m_lInputSize;
        if (frameSize < turnFrameSize) {
            frameSize = turnFrameSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->table;
        approach->approachOverride = NULL;
        approach->useFollowupApproach = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        table = variables->table;
        frame->approachResult = ((ApproachArguments *)child)->movementResult;
        turn = (volatile TurnArguments *)child;
        turn->waypoint = table;
        turn->quickTurn = 0;
        ((TurnArguments *)pFrame->m_pNextVariables)->tolerance = turnTolerance;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot));
        return SC_CONTINUE;
    case 3:
        vframe->turned = ((TurnArguments *)pFrame->m_pNextVariables)->turned;
        ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis,
            ScriptImports.Engine__Random() < 0.5f ? eAudioType_IDLE : eAudioType_CHATTER, eAudioEvent_NONE);
        pFrame->m_lFunctionIndex = 4;
        return SC_SUSPEND;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_PlaceRightHandItem_Frame Alllevels_Human_PlaceRightHandItem;
    M10_M10_Gambler_Blackjack_SetIdleState_Frame M10_M10_Gambler_Blackjack_SetIdleState;
} M10_M10_Gambler_Blackjack_PlayBlackjackState_run_Children;

f32 M10_M10_Gambler_Blackjack_PlayBlackjackState_run(ScriptState *pSS) {
    typedef union {
        u8 flags;
        struct {
            u8 cardsDetached : 1;
            u8 cardsAttached : 1;
            u8 won : 1;
            u8 : 5;
        } bits;
    } BlackjackResult;
    typedef struct {
        LocalVarEntry header;
        BlackjackResult result;
        volatile f32 winDelay;
        volatile f32 timeSinceWin;
    } BlackjackFrame;
    typedef struct {
        LocalVarEntry header;
        s8 result;
        u8 resultPadding[3];
        REF actor;
        REF item;
    } HandItemArguments;
    typedef struct {
        LocalVarEntry header;
        REF item;
    } DropArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } QueueStateArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Gambler_Blackjack_PlayBlackjackState_run_Children),
        PlayOnce = 1,
        Detached = 1,
        Attached = 2,
        Won = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    BlackjackFrame *frame = (BlackjackFrame *)pFrame;
    volatile BlackjackFrame *saved = frame;
    M10_M10_Gambler_Blackjack_Variables *variables = pSS->m_pScriptVariables;
    f32 *const lastWinTime = &M10_M10_Gambler_Blackjack_savedStatic3;
    const anim *const winClip = &M10_M10_Gambler_Blackjack_savedAnim__Special_RouletteWin_01;

resume:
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
        pFrame->m_lFunctionIndex = 2;
        return 2.0f * ScriptImports.Engine__Random();
    case 2:
        ((volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables)->clip =
            M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_GetCard;
        {
            volatile ScriptAnimationSegmentFrame *args = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            args->mode = PlayOnce;
            args->from = 0.0f;
            args->to = 13.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3: {
        volatile HandItemArguments *args = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->cards;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 4:
        frame->result.flags = (frame->result.flags & ~Attached) |
            ((((const volatile HandItemArguments *)pFrame->m_pNextVariables)->result & 1) << 1);
        ((volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables)->clip =
            M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_GetCard;
        {
            volatile ScriptAnimationSegmentFrame *args = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            args->mode = PlayOnce;
            args->from = 14.0f;
            args->to = -1.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 2.0f * ScriptImports.Engine__Random() + 1.0f;
    case 6:
        frame->result.flags = saved->result.flags & ~Won;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        frame->timeSinceWin = ScriptImports.Engine__Gettime() - *lastWinTime;
        frame->winDelay = ScriptImports.Engine__Random() * 15.0f + 25.0f;
        if (frame->timeSinceWin > frame->winDelay) {
            f32 now = ScriptImports.Engine__Gettime();
            u8 flags = frame->result.flags;
            *lastWinTime = now;
            frame->result.flags = flags | Won;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        if (saved->result.flags & Won) {
            {
                volatile PlaybackArguments *args = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
                args->clip = *winClip;
                args->mode = PlayOnce;
            }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        ((volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables)->clip =
            M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_Loose;
        {
            volatile ScriptAnimationSegmentFrame *args = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            args->mode = PlayOnce;
            args->from = 0.0f;
            args->to = 22.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 7: {
        REF cards = variables->cards;
        ((DropArguments *)pFrame->m_pNextVariables)->item = cards;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaceRightHandItem_fc);
        return SC_CONTINUE;
    }
    case 8:
    case 11:
        ((QueueStateArguments *)pFrame->m_pNextVariables)->state = &M10_M10_Gambler_Blackjack_WalkToBlackjackTableState;
        __ob_rt_call(pSS, pFrame, 12, &M10_M10_Gambler_Blackjack_SetIdleState_fc);
        return SC_CONTINUE;
    case 9: {
        volatile HandItemArguments *args = (volatile HandItemArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->cards;
    }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    case 10: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        saved->result.bits.cardsDetached = ((const HandItemArguments *)child)->result;
        {
            volatile ScriptAnimationSegmentFrame *vargs = (volatile ScriptAnimationSegmentFrame *)child;
            vargs->clip = M10_M10_Gambler_Blackjack_savedAnim__Special_BlackJack_P1_Loose;
            vargs->mode = PlayOnce;
            vargs->from = 23.0f;
            vargs->to = -1.0f;
            vargs->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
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

f32 M10_M10_Gambler_Blackjack_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M10_M10_Gambler_Blackjack_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Gambler_Blackjack_root_enter_fc);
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

void M10_M10_Gambler_Blackjack_StaticImports(ScriptState *pSS) {
}

void M10_M10_Gambler_Blackjack_Initialize(void) {
    M10_M10_Gambler_Blackjack_savedStatic3 = 0.0f;
}

f32 M10_M10_Gambler_Blackjack_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Gambler_Blackjack_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Gambler_Blackjack_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Gambler_Blackjack_SetIdleState_Frame *)pFrame;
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

void M10_M10_Gambler_Blackjack_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Gambler_Blackjack_UnpackStaticResources(ScriptState *pSS) {
}
