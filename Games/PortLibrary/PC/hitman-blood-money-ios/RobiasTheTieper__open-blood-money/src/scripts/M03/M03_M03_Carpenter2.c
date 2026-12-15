#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M03_M03_CARPENTER2_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    REF hammer; \
    REF workSpot; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state2NextState; \
    REF toiletSpot; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state7NextState; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state8NextState; \
    anim hammering; \
    anim newNail; \
    anim startHammering; \
    anim stopHammering;

typedef struct {
    M03_M03_CARPENTER2_VARIABLES
} M03_M03_Carpenter2_Variables;
typedef char check_m03_m03_carpenter2_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_Variables) == 0x2b0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Carpenter2_root_enter_Frame;
typedef char check_m03_m03_carpenter2_root_enter_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitResult;
    u8 duration;
    u8 unknown16[2];
    s32 walkResult;
} M03_M03_Carpenter2_SitDownState_run_Frame;
typedef char check_m03_m03_carpenter2_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_SitDownState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 rounds;
    u8 unknown15[7];
    REF spot;
    v3 spotDirection;
    v3 spotPosition;
} M03_M03_Carpenter2_HammeringState_run_Frame;
typedef char check_m03_m03_carpenter2_hammeringstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_HammeringState_run_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Carpenter2_WaitForComeTalkState_run_Frame;
typedef char check_m03_m03_carpenter2_waitforcometalkstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_WaitForComeTalkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M03_M03_Carpenter2_PostToiletSpeechState_run_Frame;
typedef char check_m03_m03_carpenter2_posttoiletspeechstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_PostToiletSpeechState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingSpot : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 waitDeadline;
    u8 unknown1C[4];
    v3 spotDirection;
    u8 unknown2C[12];
    REF spot;
} M03_M03_Carpenter2_WalkToToiletState_run_Frame;
typedef char check_m03_m03_carpenter2_walktotoiletstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_WalkToToiletState_run_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M03_M03_Carpenter2_WalkToFirstWaypointState_run_Frame;
typedef char check_m03_m03_carpenter2_walktofirstwaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_WalkToFirstWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M03_M03_Carpenter2_WalkToToiletApproachState_run_Frame;
typedef char check_m03_m03_carpenter2_walktotoiletapproachstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpenter2_WalkToToiletApproachState_run_Frame) == 0x18) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartAnimationSegment_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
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
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M03_M03_Carpenter2_SitDownState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_SitDownState_run_fc;
const STATECONTROLLER M03_M03_Carpenter2_SitDownState;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_HammeringState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_HammeringState_run_fc;
const STATECONTROLLER M03_M03_Carpenter2_HammeringState;
const STATECONTROLLER M03_M03_Carpenter2_state1;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WaitForComeTalkState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WaitForComeTalkState_run_fc;
const STATECONTROLLER M03_M03_Carpenter2_WaitForComeTalkState;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_PostToiletSpeechState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_PostToiletSpeechState_run_fc;
const STATECONTROLLER M03_M03_Carpenter2_PostToiletSpeechState;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_root_run_fc;
const STATECONTROLLER M03_M03_Carpenter2_root;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToToiletState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToToiletState_run_fc;
const STATECONTROLLER M03_M03_Carpenter2_WalkToToiletState;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToFirstWaypointState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToFirstWaypointState_run_fc;
const STATECONTROLLER M03_M03_Carpenter2_WalkToFirstWaypointState;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToToiletApproachState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToToiletApproachState_run_fc;
const STATECONTROLLER M03_M03_Carpenter2_WalkToToiletApproachState;
f32 M03_M03_Carpenter2_SitDownState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter2_SitDownState_run(ScriptState *pSS);
f32 M03_M03_Carpenter2_HammeringState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter2_HammeringState_run(ScriptState *pSS);
f32 M03_M03_Carpenter2_WaitForComeTalkState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter2_WaitForComeTalkState_run(ScriptState *pSS);
f32 M03_M03_Carpenter2_root_enter(ScriptState *pSS);
void M03_M03_Carpenter2_Imports(ScriptState *pSS);
void M03_M03_Carpenter2_on_evm03_cartentercometalktome(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter2_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpenter2_PostToiletSpeechState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter2_PostToiletSpeechState_run(ScriptState *pSS);
void M03_M03_Carpenter2_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpenter2_root_run(ScriptState *pSS);
void M03_M03_Carpenter2_StaticImports(ScriptState *pSS);
void M03_M03_Carpenter2_Initialize(void);
f32 M03_M03_Carpenter2_WalkToToiletState_enter(ScriptState *pSS);
void M03_M03_Carpenter2_WalkToToiletState_on_evm03pissoneliner(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpenter2_WalkToToiletState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpenter2_WalkToToiletState_run(ScriptState *pSS);
void M03_M03_Carpenter2_UnpackResources(ScriptState *pSS);
void M03_M03_Carpenter2_UnpackStaticResources(ScriptState *pSS);
f32 M03_M03_Carpenter2_WalkToFirstWaypointState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter2_WalkToFirstWaypointState_run(ScriptState *pSS);
f32 M03_M03_Carpenter2_WalkToToiletApproachState_enter(ScriptState *pSS);
f32 M03_M03_Carpenter2_WalkToToiletApproachState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Carpenter2_functions[] = {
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
static const STATECONTROLLER *const M03_M03_Carpenter2_virtual_states[] = {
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
    &M03_M03_Carpenter2_WalkToToiletApproachState,
    &M03_M03_Carpenter2_PostToiletSpeechState,
    &M03_M03_Carpenter2_WaitForComeTalkState,
};
const FUNCTIONCONTROLLER M03_M03_Carpenter2_SitDownState_enter_fc = { M03_M03_Carpenter2_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_SitDownState_run_fc = { M03_M03_Carpenter2_SitDownState_run, sizeof(M03_M03_Carpenter2_SitDownState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter2_SitDownState_run_Frame, sitResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_HammeringState_enter_fc = { M03_M03_Carpenter2_HammeringState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_HammeringState_run_fc = { M03_M03_Carpenter2_HammeringState_run, sizeof(M03_M03_Carpenter2_HammeringState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter2_HammeringState_run_Frame, rounds), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WaitForComeTalkState_enter_fc = { M03_M03_Carpenter2_WaitForComeTalkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WaitForComeTalkState_run_fc = { M03_M03_Carpenter2_WaitForComeTalkState_run, sizeof(M03_M03_Carpenter2_WaitForComeTalkState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter2_WaitForComeTalkState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_root_enter_fc = { M03_M03_Carpenter2_root_enter, sizeof(M03_M03_Carpenter2_root_enter_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter2_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_PostToiletSpeechState_enter_fc = { M03_M03_Carpenter2_PostToiletSpeechState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_PostToiletSpeechState_run_fc = { M03_M03_Carpenter2_PostToiletSpeechState_run, sizeof(M03_M03_Carpenter2_PostToiletSpeechState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter2_PostToiletSpeechState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_root_run_fc = { M03_M03_Carpenter2_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToToiletState_enter_fc = { M03_M03_Carpenter2_WalkToToiletState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToToiletState_run_fc = { M03_M03_Carpenter2_WalkToToiletState_run, sizeof(M03_M03_Carpenter2_WalkToToiletState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter2_WalkToToiletState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToFirstWaypointState_enter_fc = { M03_M03_Carpenter2_WalkToFirstWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToFirstWaypointState_run_fc = { M03_M03_Carpenter2_WalkToFirstWaypointState_run, sizeof(M03_M03_Carpenter2_WalkToFirstWaypointState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter2_WalkToFirstWaypointState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToToiletApproachState_enter_fc = { M03_M03_Carpenter2_WalkToToiletApproachState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpenter2_WalkToToiletApproachState_run_fc = { M03_M03_Carpenter2_WalkToToiletApproachState_run, sizeof(M03_M03_Carpenter2_WalkToToiletApproachState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpenter2_WalkToToiletApproachState_run_Frame, result), 0 };
const STATECONTROLLER M03_M03_Carpenter2_root = { &M03_M03_Carpenter2_root_run_fc, &M03_M03_Carpenter2_root_enter_fc, 0, 0, M03_M03_Carpenter2_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Carpenter2_SitDownState = { &M03_M03_Carpenter2_SitDownState_run_fc, &M03_M03_Carpenter2_SitDownState_enter_fc, 0, 0, M03_M03_Carpenter2_functions, 3, 5, &M03_M03_Carpenter2_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter2_HammeringState = { &M03_M03_Carpenter2_HammeringState_run_fc, &M03_M03_Carpenter2_HammeringState_enter_fc, 0, 0, M03_M03_Carpenter2_functions, 3, 5, &M03_M03_Carpenter2_state1, 0 };
const STATECONTROLLER M03_M03_Carpenter2_state1 = { &SuspendState_run_fc, 0, 0, 0, M03_M03_Carpenter2_functions, 2, 5, &M03_M03_Carpenter2_root, 0 };
const STATECONTROLLER M03_M03_Carpenter2_WaitForComeTalkState = { &M03_M03_Carpenter2_WaitForComeTalkState_run_fc, &M03_M03_Carpenter2_WaitForComeTalkState_enter_fc, 0, 0, M03_M03_Carpenter2_functions, 2, 5, &M03_M03_Carpenter2_root, 0 };
const STATECONTROLLER M03_M03_Carpenter2_PostToiletSpeechState = { &M03_M03_Carpenter2_PostToiletSpeechState_run_fc, &M03_M03_Carpenter2_PostToiletSpeechState_enter_fc, 0, 0, M03_M03_Carpenter2_functions, 2, 5, &M03_M03_Carpenter2_root, 0 };
const STATECONTROLLER M03_M03_Carpenter2_WalkToToiletState = { &M03_M03_Carpenter2_WalkToToiletState_run_fc, &M03_M03_Carpenter2_WalkToToiletState_enter_fc, 0, M03_M03_Carpenter2_WalkToToiletState_messages, M03_M03_Carpenter2_functions, 2, 5, &M03_M03_Carpenter2_root, 0 };
const STATECONTROLLER M03_M03_Carpenter2_WalkToFirstWaypointState = { &M03_M03_Carpenter2_WalkToFirstWaypointState_run_fc, &M03_M03_Carpenter2_WalkToFirstWaypointState_enter_fc, 0, 0, M03_M03_Carpenter2_functions, 2, 5, &M03_M03_Carpenter2_root, 0 };
const STATECONTROLLER M03_M03_Carpenter2_WalkToToiletApproachState = { &M03_M03_Carpenter2_WalkToToiletApproachState_run_fc, &M03_M03_Carpenter2_WalkToToiletApproachState_enter_fc, 0, 0, M03_M03_Carpenter2_functions, 2, 5, &M03_M03_Carpenter2_root, 0 };
static const SCRIPTIMPORT M03_M03_Carpenter2_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Carpenter2_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Carpenter2 = {
    "M03_M03_Carpenter2",
    sizeof(M03_M03_Carpenter2_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Carpenter2_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Carpenter2_virtual_states,
    M03_M03_Carpenter2_ProcessMessage,
    M03_M03_Carpenter2_Initialize,
    M03_M03_Carpenter2_statics,
    M03_M03_Carpenter2_Imports,
    M03_M03_Carpenter2_StaticImports,
    M03_M03_Carpenter2_UnpackResources,
    M03_M03_Carpenter2_UnpackStaticResources,
    M03_M03_Carpenter2_properties
};

f32 M03_M03_Carpenter2_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter2_HammeringState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter2_SitDownState_run_Children;

f32 M03_M03_Carpenter2_SitDownState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Carpenter2_SitDownState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Carpenter2_SitDownState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter2_SitDownState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter2_SitDownState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state2NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        vframe->duration = 0x1E;
        if (ScriptImports.Item__Getowner(pScriptVariables->hammer) != pSS->m_rThis) {
            vframe->duration = 0;
        }
        {
            volatile Alllevels_Human_SitDown_Frame *sit = (volatile Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
            sit->duration = (s8)vframe->duration;
            sit->postureArg = 0;
            sit->staySeatedByte &= 0xFE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 3:
        vframe->sitResult = (vframe->sitResult & 0xFE) | (((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter2_HammeringState;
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

f32 M03_M03_Carpenter2_HammeringState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter2_HammeringState_run_Children;

f32 M03_M03_Carpenter2_HammeringState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        s8 rounds;
        u8 padding[3];
        ScriptArgumentWord waypointResult;
        REF spot;
        v3 spotDirection;
        v3 spotPosition;
    } HammeringFrame;
    enum { PlayOnce = 1,
        HammeringRounds = 2 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    HammeringFrame *frame = (HammeringFrame *)pFrame;
    volatile HammeringFrame *vframe = (volatile HammeringFrame *)pFrame;
    const M03_M03_Carpenter2_Variables *variables = pSS->m_pScriptVariables;
    u16 clip;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M03_M03_Carpenter2_HammeringState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter2_HammeringState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Item__Getowner(variables->hammer) != pSS->m_rThis) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter2_SitDownState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->workSpot;
        approach->followUp = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3: {
        v3 *direction = &frame->spotDirection;
        vframe->waypointResult = ((const WaypointArguments *)pFrame->m_pNextVariables)->result;
        vframe->spot = variables->workSpot;
        ScriptImports.Zgeom__Getposdir(vframe->spot, &frame->spotPosition, direction);
        ScriptImports.Math__Vneg(direction);
        frame->rounds = 0;
    }
    case 4:
    case 17:
next_round:
        if (vframe->rounds < HammeringRounds) {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *animation =
                (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            animation->clip = variables->newNail;
            animation->pos = vframe->spotPosition;
            animation->dir = vframe->spotDirection;
            animation->blendOut = -1.0f;
            animation->start = 0.0f;
            animation->blendIn = -1.0f;
            animation->blendInFrames = 1.0f;
            animation->flags = PlayOnce;
            animation->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 18:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter2_SitDownState;
        __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        clip = (u16)variables->hammering;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        clip = variables->hammering;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        clip = variables->newNail;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 8:
        clip = variables->hammering;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9:
        clip = variables->newNail;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 10:
        clip = variables->hammering;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 11:
        clip = variables->hammering;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 12:
        clip = variables->newNail;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 13:
        clip = variables->hammering;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 14:
        clip = variables->stopHammering;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = clip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 15:
    case 16:
        frame->rounds++;
        if (__ob_rt_check_timeout(pSS, 17)) {
            return 0.0f;
        }
        goto next_round;
    case 19:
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

f32 M03_M03_Carpenter2_WaitForComeTalkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter2_WaitForComeTalkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter2_WaitForComeTalkState_run_Children;

f32 M03_M03_Carpenter2_WaitForComeTalkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_WaitForComeTalkState_run_Frame *frame;
    const volatile M03_M03_Carpenter2_WaitForComeTalkState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter2_WaitForComeTalkState_run_Frame *)pFrame;
    vframe = (const volatile M03_M03_Carpenter2_WaitForComeTalkState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter2_WaitForComeTalkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter2_WaitForComeTalkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->counter = 0;
    case 2:
    case 5:
loop_check:
        if ((s8)vframe->counter < 3) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpenter2_WalkToFirstWaypointState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    case 4:
        frame->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto loop_check;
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

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M03_M03_Carpenter2_root_enter_Children;

f32 M03_M03_Carpenter2_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 attached;
        u8 padding[3];
        REF actor, item;
    } AttachItemArguments;
    enum { HammerAttached = 1,
        ActorFlag9 = 0x200,
        CivilianFlag2 = 0x4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Carpenter2_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M03_M03_Carpenter2_root_enter_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter2_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->hammering = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Hammer");
        variables->newNail = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Hammer_NewNail");
        variables->startHammering = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Hammer_Start");
        variables->stopHammering = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Hammer_Stop");
        {
            Alllevels_Human_AttachItemToRightHand_Frame *args = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
            args->actor = pSS->m_rThis;
            args->item = variables->hammer;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 3: {
        LocalVarEntry *pAttachmentFrame = pFrame->m_pNextVariables;
        M03_M03_Carpenter2_root_enter_Frame *entry = (M03_M03_Carpenter2_root_enter_Frame *)pFrame;
        entry->resultFlags = (entry->resultFlags & ~HammerAttached) |
            (((AttachItemArguments *)pAttachmentFrame)->attached & HammerAttached);
        variables->flags &= ~ActorFlag9;
        variables->idleState = &M03_M03_Carpenter2_WalkToFirstWaypointState;
        variables->civFlags |= CivilianFlag2;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Carpenter2_Imports(ScriptState *pSS) {
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->toiletSpot, sizeof(pScriptVariables->toiletSpot));
    SF.Input(&pScriptVariables->state7NextState, sizeof(pScriptVariables->state7NextState));
    SF.Input(&pScriptVariables->state8NextState, sizeof(pScriptVariables->state8NextState));
    SF.Input(&pScriptVariables->workSpot, sizeof(pScriptVariables->workSpot));
    SF.Input(&pScriptVariables->hammer, sizeof(pScriptVariables->hammer));
    SF.Input(&pScriptVariables->state2NextState, sizeof(pScriptVariables->state2NextState));
}

void M03_M03_Carpenter2_on_evm03_cartentercometalktome(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Carpenter2_WaitForComeTalkState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Carpenter2_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (payload->event == 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Carpenter2_HammeringState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M03_M03_Carpenter2_PostToiletSpeechState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter2_PostToiletSpeechState_run_Children;

f32 M03_M03_Carpenter2_PostToiletSpeechState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Carpenter2_PostToiletSpeechState_run_Frame *vframe;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Carpenter2_PostToiletSpeechState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter2_PostToiletSpeechState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter2_PostToiletSpeechState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M03/Dialogue/CarpenterWardrobeGuyToilet/M03_CWGT_04OpWork";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        vframe->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        return 8.0f;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M03_M03_Carpenter2_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M03_M03_Carpenter2_on_waypointnotify(pSS, MSG_waypointnotify, pData);
        return;
    case MSG_evm03_cartentercometalktome:
        M03_M03_Carpenter2_on_evm03_cartentercometalktome(pSS, MSG_evm03_cartentercometalktome, pData);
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

f32 M03_M03_Carpenter2_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M03_M03_Carpenter2_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpenter2_root_enter_fc);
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

void M03_M03_Carpenter2_StaticImports(ScriptState *pSS) {
}

void M03_M03_Carpenter2_Initialize(void) {
}

f32 M03_M03_Carpenter2_WalkToToiletState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Carpenter2_WalkToToiletState_on_evm03pissoneliner(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Carpenter2_PostToiletSpeechState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Carpenter2_WalkToToiletState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03pissoneliner:
        M03_M03_Carpenter2_WalkToToiletState_on_evm03pissoneliner(pSS, msg, pData);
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
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter2_WalkToToiletState_run_Children;

f32 M03_M03_Carpenter2_WalkToToiletState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        u8 facingSpot : 1;
        u8 : 7;
        f32 waitDeadline;
        ScriptArgumentWord waypointResult;
        v3 spotDirection;
        v3 spotPosition;
        REF spot;
    } ToiletFrame;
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
    typedef char check_toilet_layout[(sizeof(void *) != 4 ||
                                         (sizeof(ToiletFrame) == 0x3C && sizeof(WaypointArguments) == 0x24 &&
                                             sizeof(TurnArguments) == 0x28))
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ToiletFrame *frame = (ToiletFrame *)pFrame;
    volatile ToiletFrame *vframe = (volatile ToiletFrame *)pFrame;
    const M03_M03_Carpenter2_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M03_M03_Carpenter2_WalkToToiletState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter2_WalkToToiletState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile WaypointArguments *approach = (volatile WaypointArguments *)pFrame->m_pNextVariables;
        approach->waypoint = variables->toiletSpot;
        approach->followUp = NULL;
        approach->faceWaypoint = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vframe->waypointResult = ((const WaypointArguments *)pFrame->m_pNextVariables)->result;
        vframe->spot = variables->toiletSpot;
        ScriptImports.Zgeom__Getposdir(vframe->spot, &frame->spotPosition, &frame->spotDirection);
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->direction = frame->spotDirection;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->instant = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 3:
        vframe->facingSpot = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        frame->waitDeadline = ScriptImports.Engine__Gettime() + 50.0f;
    case 4:
    case 5:
    case 7:
        if (!(frame->waitDeadline <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            ((volatile IdleArguments *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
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

void M03_M03_Carpenter2_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Carpenter2_UnpackStaticResources(ScriptState *pSS) {
}

f32 M03_M03_Carpenter2_WalkToFirstWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter2_WalkToFirstWaypointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter2_WalkToFirstWaypointState_run_Children;

f32 M03_M03_Carpenter2_WalkToFirstWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_WalkToFirstWaypointState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter2_WalkToFirstWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter2_WalkToFirstWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter2_WalkToFirstWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state7NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M03_M03_Carpenter2_WalkToToiletApproachState;
        frame->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M03_M03_Carpenter2_WalkToToiletApproachState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Carpenter2_WalkToToiletApproachState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpenter2_WalkToToiletApproachState_run_Children;

f32 M03_M03_Carpenter2_WalkToToiletApproachState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpenter2_WalkToToiletApproachState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M03_M03_Carpenter2_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpenter2_WalkToToiletApproachState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpenter2_WalkToToiletApproachState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpenter2_WalkToToiletApproachState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state8NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M03_M03_Carpenter2_WalkToToiletState;
        frame->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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
