#include "openblood/decompiled.h"
#include "M11_M11_Baseguest.h"
#include "module-support.h"

#define M11_M11_BARGIRL_VARIABLES \
    M11_M11_BASEGUEST_VARIABLES \
    union { \
        u32 bargirlFlags; \
        struct { \
            u8 flag2A0_0 : 1; \
            u8 flag2A0_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 nextEventTime; \
    REF bar; \
    anim hangOutBarAnim; \
    anim walkToWaitBar; \
    anim waitBarToWalkAnim; \
    u8 unknown2B2[2]; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    barSpot;

typedef struct {
    M11_M11_BARGIRL_VARIABLES
} M11_M11_Bargirl_Variables;
typedef char check_m11_m11_bargirl_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Bargirl_Variables) == 0x2b8) ? 1 : -1];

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
    s32 lineResult;
} M11_M11_Bargirl_GreetCiaGuy_Frame;
typedef char check_m11_m11_bargirl_greetciaguy_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bargirl_GreetCiaGuy_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 reachedBar : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M11_M11_Bargirl_WaitForAgentAtBarState_run_Frame;
typedef char check_m11_m11_bargirl_waitforagentatbarstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bargirl_WaitForAgentAtBarState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 flag14_1 : 1;
            u16 : 14;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M11_M11_Bargirl_GreetCiaGuyState_run_Frame;
typedef char check_m11_m11_bargirl_greetciaguystate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bargirl_GreetCiaGuyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Bargirl_WalkToBarState_run_Frame;
typedef char check_m11_m11_bargirl_walktobarstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Bargirl_WalkToBarState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayStrikingOutDialogue_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_root_enter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_WonderAboutArranger_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHeavenChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayFemaleHellChatter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_PlayMaleHellChatter_fc;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguest;
extern const STATECONTROLLER M11_M11_Baseguest_root;
extern const FUNCTIONCONTROLLER M11_M11_Baseguest_ReactToStrikingOutGuy_fc;
extern const FUNCTIONCONTROLLER M11_WalkToViewingSpotWhenLevelControlAllows_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M11_M11_Baseguest_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M11_M11_Bargirl_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_StartState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_StartState_run_fc;
const STATECONTROLLER M11_M11_Bargirl_StartState;
const FUNCTIONCONTROLLER M11_M11_Bargirl_RaisedMovePoolWeightState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_RaisedMovePoolWeightState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_WaitForAgentAtBarState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_WaitForAgentAtBarState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_WaitForAgentAtBarState_run_fc;
const STATECONTROLLER M11_M11_Bargirl_WaitForAgentAtBarState;
const STATECONTROLLER M11_M11_Bargirl_RaisedMovePoolWeightState;
const FUNCTIONCONTROLLER M11_M11_Bargirl_GreetCiaGuyState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_GreetCiaGuyState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_GreetCiaGuyState_run_fc;
const STATECONTROLLER M11_M11_Bargirl_GreetCiaGuyState;
const FUNCTIONCONTROLLER M11_M11_Bargirl_state2_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_IdleAtBarState_run_fc;
const STATECONTROLLER M11_M11_Bargirl_IdleAtBarState;
const FUNCTIONCONTROLLER M11_M11_Bargirl_WalkToWaitBarState_run_fc;
const STATECONTROLLER M11_M11_Bargirl_WalkToWaitBarState;
const STATECONTROLLER M11_M11_Bargirl_state2;
const FUNCTIONCONTROLLER M11_M11_Bargirl_WalkToBarState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Bargirl_WalkToBarState_run_fc;
const STATECONTROLLER M11_M11_Bargirl_WalkToBarState;
const FUNCTIONCONTROLLER M11_M11_Bargirl_root_run_fc;
const STATECONTROLLER M11_M11_Bargirl_root;
const FUNCTIONCONTROLLER M11_M11_Bargirl_GreetCiaGuy_fc;
f32 M11_M11_Bargirl_root_enter(ScriptState *pSS);
void M11_M11_Bargirl_Imports(ScriptState *pSS);
f32 M11_M11_Bargirl_StartState_enter(ScriptState *pSS);
f32 M11_M11_Bargirl_StartState_run(ScriptState *pSS);
f32 M11_M11_Bargirl_RaisedMovePoolWeightState_enter(ScriptState *pSS);
f32 M11_M11_Bargirl_RaisedMovePoolWeightState_destroy(ScriptState *pSS);
f32 M11_M11_Bargirl_WaitForAgentAtBarState_enter(ScriptState *pSS);
f32 M11_M11_Bargirl_WaitForAgentAtBarState_destroy(ScriptState *pSS);
f32 M11_M11_Bargirl_WaitForAgentAtBarState_run(ScriptState *pSS);
f32 M11_M11_Bargirl_GreetCiaGuyState_enter(ScriptState *pSS);
f32 M11_M11_Bargirl_GreetCiaGuyState_destroy(ScriptState *pSS);
void M11_M11_Bargirl_GreetCiaGuyState_on_evm11_agentdonetalking(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bargirl_GreetCiaGuyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Bargirl_GreetCiaGuyState_run(ScriptState *pSS);
f32 M11_M11_Bargirl_state2_enter(ScriptState *pSS);
void M11_M11_Bargirl_IdleAtBarState_on_evm11_agentapproachingfemaleheaven(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Bargirl_IdleAtBarState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Bargirl_IdleAtBarState_run(ScriptState *pSS);
f32 M11_M11_Bargirl_WalkToWaitBarState_run(ScriptState *pSS);
f32 M11_M11_Bargirl_WalkToBarState_enter(ScriptState *pSS);
f32 M11_M11_Bargirl_WalkToBarState_run(ScriptState *pSS);
f32 M11_M11_Bargirl_root_run(ScriptState *pSS);
void M11_M11_Bargirl_StaticImports(ScriptState *pSS);
void M11_M11_Bargirl_Initialize(void);
f32 M11_M11_Bargirl_GreetCiaGuy(ScriptState *pSS);
void M11_M11_Bargirl_UnpackResources(ScriptState *pSS);
void M11_M11_Bargirl_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Bargirl_functions[] = {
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
    &M11_M11_Baseguest_PlayHitOnHitmanOneLiner_fc,
    &M11_M11_Baseguest_PlayFemaleHellChatter_fc,
    &M11_M11_Baseguest_PlayFemaleHeavenChatter_fc,
    &M11_M11_Baseguest_PlayMaleHellChatter_fc,
    &M11_M11_Baseguest_ReactToStrikingOutGuy_fc,
    &M11_M11_Baseguest_PlayStrikingOutDialogue_fc,
    &M11_M11_Baseguest_WonderAboutArranger_fc,
};
enum {
    VSlot_PlayHitOnHitmanOneLiner = 181,
    VSlot_PlayFemaleHellChatter = 182,
    VSlot_PlayFemaleHeavenChatter = 183
};
static const STATECONTROLLER *const M11_M11_Bargirl_virtual_states[] = {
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
    &M11_M11_Bargirl_StartState,
};
enum {
    VState_StartState = 24
};
const FUNCTIONCONTROLLER M11_M11_Bargirl_root_enter_fc = { M11_M11_Bargirl_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_StartState_enter_fc = { M11_M11_Bargirl_StartState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_StartState_run_fc = { M11_M11_Bargirl_StartState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_RaisedMovePoolWeightState_enter_fc = { M11_M11_Bargirl_RaisedMovePoolWeightState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_RaisedMovePoolWeightState_destroy_fc = { M11_M11_Bargirl_RaisedMovePoolWeightState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_WaitForAgentAtBarState_enter_fc = { M11_M11_Bargirl_WaitForAgentAtBarState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_WaitForAgentAtBarState_destroy_fc = { M11_M11_Bargirl_WaitForAgentAtBarState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_WaitForAgentAtBarState_run_fc = { M11_M11_Bargirl_WaitForAgentAtBarState_run, sizeof(M11_M11_Bargirl_WaitForAgentAtBarState_run_Frame), SC_LOCALS_SIZE(M11_M11_Bargirl_WaitForAgentAtBarState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_GreetCiaGuyState_enter_fc = { M11_M11_Bargirl_GreetCiaGuyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_GreetCiaGuyState_destroy_fc = { M11_M11_Bargirl_GreetCiaGuyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_GreetCiaGuyState_run_fc = { M11_M11_Bargirl_GreetCiaGuyState_run, sizeof(M11_M11_Bargirl_GreetCiaGuyState_run_Frame), SC_LOCALS_SIZE(M11_M11_Bargirl_GreetCiaGuyState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_state2_enter_fc = { M11_M11_Bargirl_state2_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_IdleAtBarState_run_fc = { M11_M11_Bargirl_IdleAtBarState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_WalkToWaitBarState_run_fc = { M11_M11_Bargirl_WalkToWaitBarState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_WalkToBarState_enter_fc = { M11_M11_Bargirl_WalkToBarState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_WalkToBarState_run_fc = { M11_M11_Bargirl_WalkToBarState_run, sizeof(M11_M11_Bargirl_WalkToBarState_run_Frame), SC_LOCALS_SIZE(M11_M11_Bargirl_WalkToBarState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_root_run_fc = { M11_M11_Bargirl_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Bargirl_GreetCiaGuy_fc = { M11_M11_Bargirl_GreetCiaGuy, sizeof(M11_M11_Bargirl_GreetCiaGuy_Frame), SC_LOCALS_SIZE(M11_M11_Bargirl_GreetCiaGuy_Frame, lineResult), 0 };
const STATECONTROLLER M11_M11_Bargirl_root = { &M11_M11_Bargirl_root_run_fc, &M11_M11_Bargirl_root_enter_fc, 0, 0, M11_M11_Bargirl_functions, 1, 6, &M11_M11_Baseguest_root, 0 };
const STATECONTROLLER M11_M11_Bargirl_StartState = { &M11_M11_Bargirl_StartState_run_fc, &M11_M11_Bargirl_StartState_enter_fc, 0, 0, M11_M11_Bargirl_functions, 2, 6, &M11_M11_Bargirl_root, 0 };
const STATECONTROLLER M11_M11_Bargirl_WaitForAgentAtBarState = { &M11_M11_Bargirl_WaitForAgentAtBarState_run_fc, &M11_M11_Bargirl_WaitForAgentAtBarState_enter_fc, &M11_M11_Bargirl_WaitForAgentAtBarState_destroy_fc, 0, M11_M11_Bargirl_functions, 4, 6, &M11_M11_Bargirl_RaisedMovePoolWeightState, 0 };
const STATECONTROLLER M11_M11_Bargirl_RaisedMovePoolWeightState = { &SuspendState_run_fc, &M11_M11_Bargirl_RaisedMovePoolWeightState_enter_fc, &M11_M11_Bargirl_RaisedMovePoolWeightState_destroy_fc, 0, M11_M11_Bargirl_functions, 3, 6, &M11_M11_Bargirl_state2, 0 };
const STATECONTROLLER M11_M11_Bargirl_GreetCiaGuyState = { &M11_M11_Bargirl_GreetCiaGuyState_run_fc, &M11_M11_Bargirl_GreetCiaGuyState_enter_fc, &M11_M11_Bargirl_GreetCiaGuyState_destroy_fc, M11_M11_Bargirl_GreetCiaGuyState_messages, M11_M11_Bargirl_functions, 4, 6, &M11_M11_Bargirl_RaisedMovePoolWeightState, 0 };
const STATECONTROLLER M11_M11_Bargirl_IdleAtBarState = { &M11_M11_Bargirl_IdleAtBarState_run_fc, 0, 0, M11_M11_Bargirl_IdleAtBarState_messages, M11_M11_Bargirl_functions, 3, 6, &M11_M11_Bargirl_state2, 0 };
const STATECONTROLLER M11_M11_Bargirl_WalkToWaitBarState = { &M11_M11_Bargirl_WalkToWaitBarState_run_fc, 0, 0, 0, M11_M11_Bargirl_functions, 3, 6, &M11_M11_Bargirl_state2, 0 };
const STATECONTROLLER M11_M11_Bargirl_state2 = { &SuspendState_run_fc, &M11_M11_Bargirl_state2_enter_fc, 0, 0, M11_M11_Bargirl_functions, 2, 6, &M11_M11_Bargirl_root, 0 };
const STATECONTROLLER M11_M11_Bargirl_WalkToBarState = { &M11_M11_Bargirl_WalkToBarState_run_fc, &M11_M11_Bargirl_WalkToBarState_enter_fc, 0, 0, M11_M11_Bargirl_functions, 3, 6, &M11_M11_Bargirl_state2, 0 };
static const SCRIPTIMPORT M11_M11_Bargirl_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Bargirl_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 giveUpTime;
    u8 unknown4[56];
} M11_M11_Bargirl_WaitForAgentAtBarState_Variables;
typedef char check_m11_m11_bargirl_waitforagentatbarstate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Bargirl_WaitForAgentAtBarState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 agentDoneTalking : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 deadline;
    u8 unknown8[52];
} M11_M11_Bargirl_GreetCiaGuyState_Variables;
typedef char check_m11_m11_bargirl_greetciaguystate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Bargirl_GreetCiaGuyState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Bargirl_WaitForAgentAtBarState_Variables waitForAgentAtBarState;
    M11_M11_Bargirl_GreetCiaGuyState_Variables greetCiaGuyState;
    M11_M11_Baseguest_StateVariables inherited;
} M11_M11_Bargirl_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Bargirl = {
    "M11_M11_Bargirl",
    sizeof(M11_M11_Bargirl_Variables),
    sizeof(M11_M11_Bargirl_StateVariables),
    &M11_M11_Bargirl_root,
    &__ob_script_M11_M11_Baseguest,
    M11_M11_Bargirl_virtual_states,
    0,
    M11_M11_Bargirl_Initialize,
    M11_M11_Bargirl_statics,
    M11_M11_Bargirl_Imports,
    M11_M11_Bargirl_StaticImports,
    M11_M11_Bargirl_UnpackResources,
    M11_M11_Bargirl_UnpackStaticResources,
    M11_M11_Bargirl_properties
};



f32 M11_M11_Bargirl_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 now;
    f32 nextEventTime;
    M11_M11_Bargirl_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguest_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->walkToWaitBar = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Walk_To_Wait_Bar");
        pScriptVariables->hangOutBarAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/HangOutBar");
        pScriptVariables->waitBarToWalkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Wait_Bar_To_Walk");
        pScriptVariables->flag2A0_1 = 0;
        if (0.5f < ScriptImports.Engine__Random()) {
            pScriptVariables->flag2A0_1 = 1;
        }
        now = ScriptImports.Engine__Gettime();
        nextEventTime = now + (ScriptImports.Engine__Random() * 30.0f);
        pScriptVariables->idleState = SC_VIRTUAL_STATE(pSS, VState_StartState);
        pScriptVariables->nextEventTime = nextEventTime;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Bargirl_Imports(ScriptState *pSS) {
    u8 importedValue;
    M11_M11_Bargirl_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M11_M11_Baseguest_Imports(pSS);
    SF.Input(&pScriptVariables->barSpot, sizeof(pScriptVariables->barSpot));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag2A0_0 = importedValue;
    SF.Input(&pScriptVariables->bar, sizeof(pScriptVariables->bar));
}

f32 M11_M11_Bargirl_StartState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Bargirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        __ob_rt_call(pSS, pFrame, 2, &M11_WalkToViewingSpotWhenLevelControlAllows_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bargirl_StartState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bargirl_WalkToBarState;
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

f32 M11_M11_Bargirl_RaisedMovePoolWeightState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bargirl_RaisedMovePoolWeightState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bargirl_WaitForAgentAtBarState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    enum { AmbientPlaybackMode = 5 };
    typedef char check_ambient_arguments[(sizeof(void *) != 4 ||
                                             sizeof(AmbientArguments) == 0x1c)
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Bargirl_WaitForAgentAtBarState_Variables *state = pSS->m_pStateVariables;
    LocalVarEntry *allocated;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        state->giveUpTime = ScriptImports.Engine__Gettime() + 20.0f;
        {
            volatile AmbientArguments *ambient = (volatile AmbientArguments *)pFrame->m_pNextVariables;
            ambient->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            ambient->mode = AmbientPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bargirl_WaitForAgentAtBarState_destroy(ScriptState *pSS) {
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Bargirl_WaitForAgentAtBarState_run_Children;

f32 M11_M11_Bargirl_WaitForAgentAtBarState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    enum { AmbientPlaybackMode = 5 };
    typedef char check_ambient_arguments[(sizeof(void *) != 4 ||
                                             sizeof(AmbientArguments) == 0x1c)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 reachedBar : 1;
    } BarWaitFrame;
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } TargetArguments;
    typedef char check_bar_wait_layout[(sizeof(void *) != 4 ||
                                           (sizeof(BarWaitFrame) == 0x18 && sizeof(ApproachPointArguments) == 0x20 &&
                                               sizeof(TargetArguments) == 0x18))
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M11_M11_Bargirl_WaitForAgentAtBarState_run_Frame *vframe = (volatile M11_M11_Bargirl_WaitForAgentAtBarState_run_Frame *)pFrame;
    const M11_M11_Bargirl_Variables *bargirl = pSS->m_pScriptVariables;
    const M11_M11_Bargirl_WaitForAgentAtBarState_Variables *state = pSS->m_pStateVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Bargirl_WaitForAgentAtBarState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bargirl_WaitForAgentAtBarState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = bargirl->bar;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile BarWaitFrame *)pFrame)->reachedBar = ((const ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
        if (vframe->reachedBar) {
            ((volatile AmbientArguments *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            ((volatile AmbientArguments *)pFrame->m_pNextVariables)->mode = AmbientPlaybackMode;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 3:
        ((volatile TargetArguments *)pFrame->m_pNextVariables)->target = bargirl->bar;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, bargirl->bar) < 250.0f) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bargirl_GreetCiaGuyState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
        if (state->giveUpTime < ScriptImports.Engine__Gettime()) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bargirl_WalkToBarState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 0.1f;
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
} M11_M11_Bargirl_GreetCiaGuyState_enter_Children;

f32 M11_M11_Bargirl_GreetCiaGuyState_enter(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 now;
    M11_M11_Bargirl_GreetCiaGuyState_Variables *pStateVariables;
    M11_M11_Bargirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Bargirl_GreetCiaGuyState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bargirl_GreetCiaGuyState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        now = ScriptImports.Engine__Gettime();
        pStateVariables->agentDoneTalking = 0;
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        pStateVariables->deadline = (f32)(now + 25.0f);
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->bar;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Bargirl_GreetCiaGuyState_destroy(ScriptState *pSS) {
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

void M11_M11_Bargirl_GreetCiaGuyState_on_evm11_agentdonetalking(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Bargirl_GreetCiaGuyState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->agentDoneTalking = 1;
}

void M11_M11_Bargirl_GreetCiaGuyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_agentdonetalking:
        M11_M11_Bargirl_GreetCiaGuyState_on_evm11_agentdonetalking(pSS, msg, pData);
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M11_M11_Bargirl_GreetCiaGuy_Frame M11_M11_Bargirl_GreetCiaGuy;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Bargirl_GreetCiaGuyState_run_Children;

f32 M11_M11_Bargirl_GreetCiaGuyState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BargirlVars {
        u8 pad_000[0x2A8];
        REF guestRef;
    };
    struct BargirlState5 {
        ScriptFlagWord flags;
        f32 deadline;
    };
    struct BargirlState5Frame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
    };
    struct FaceGuestArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct StandAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_bargirl_s5_layout[(sizeof(void *) != 4 || (sizeof(struct BargirlVars) == 0x2AC && sizeof(struct BargirlState5) == 0x08 && sizeof(struct BargirlState5Frame) == 0x18 && sizeof(struct FaceGuestArgs) == 0x20 && sizeof(struct StandAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Bargirl_Variables *vars = pSS->m_pScriptVariables;
    const M11_M11_Bargirl_GreetCiaGuyState_Variables *state = pSS->m_pStateVariables;
    struct BargirlState5Frame *frame = (struct BargirlState5Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M11_M11_Bargirl_GreetCiaGuyState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bargirl_GreetCiaGuyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct FaceGuestArgs *faceArgs = (volatile struct FaceGuestArgs *)pFrame->m_pNextVariables;
        faceArgs->target = vars->bar;
        faceArgs->flags.b0 = 0;
        ((volatile struct FaceGuestArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct FaceGuestArgs *faceArgs = (struct FaceGuestArgs *)pFrame->m_pNextVariables;
        volatile struct StandAnimArgs *standArgs = (volatile struct StandAnimArgs *)faceArgs;
        frame->flags.b0 = faceArgs->result.b0;
        standArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        standArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Bargirl_GreetCiaGuy_fc);
        return SC_CONTINUE;
    case 4:
        frame->flags.b1 = ((const struct FaceGuestArgs *)pFrame->m_pNextVariables)->result.b0;
        if (frame->flags.b1) {
            SF.SendScriptCommand(vars->bar, MSG_evm11_agenttalktofemaleheaven, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            goto check_deadline;
        }
    case 6:
    case 7:
    case 11:
check_deadline:
        if (!(state->deadline <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            if (state->agentDoneTalking) {
                pFrame->m_lFunctionIndex = 9;
                return 3.0f;
            case 9:
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Bargirl_WalkToBarState;
                __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 10:
            pFrame->m_lFunctionIndex = 11;
            return 0.2f;
        } else {
        case 12:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M11_M11_Bargirl_WalkToBarState;
            __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M11_M11_Bargirl_state2_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bargirl_Variables *pScriptVariables;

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

void M11_M11_Bargirl_IdleAtBarState_on_evm11_agentapproachingfemaleheaven(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Bargirl_WaitForAgentAtBarState;
    __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Bargirl_IdleAtBarState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm11_agentapproachingfemaleheaven:
        M11_M11_Bargirl_IdleAtBarState_on_evm11_agentapproachingfemaleheaven(pSS, msg, pData);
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

f32 M11_M11_Bargirl_IdleAtBarState_run(ScriptState *pSS) {
    struct BargirlVars {
        u8 pad_000[SC_MEMBER_OFFSET(M11_M11_Bargirl_Variables, bargirlFlags)];
        ScriptFlagWord flags;
        f32 nextTalkTime;
        u8 pad_2A8[SC_MEMBER_OFFSET(M11_M11_Bargirl_Variables, hangOutBarAnim) - SC_MEMBER_OFFSET(M11_M11_Bargirl_Variables, bar)];
        anim idleAnim;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_bargirl_s6_layout[(sizeof(void *) != 4 || (sizeof(struct BargirlVars) == 0x2B0 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BargirlVars *vars = (struct BargirlVars *)pSS->m_pScriptVariables;
    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayHitOnHitmanOneLiner)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
        }
        virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayFemaleHellChatter)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
        }
        virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayFemaleHeavenChatter)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
        for (;;) {
        case 1:
        case 2:
        case 3:
            if (vars->nextTalkTime <= ScriptImports.Engine__Gettime()) {
                break;
            }
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            if (!vars->flags.bits.b1) {
                volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = vars->idleAnim;
                animArgs->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 6:;
            } else {
                volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = vars->idleAnim;
                animArgs->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            case 5:;
            }
            if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0 &&
                ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 400.0f &&
                0.5f < ScriptImports.Engine__Random()) {
                __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayHitOnHitmanOneLiner));
                return SC_CONTINUE;
            case 7:
                if (!vars->flags.bits.b1) {
                    volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = vars->idleAnim;
                    animArgs->mode = ANIMCON_StopMatching;
                    __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                case 9:;
                } else {
                    volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = vars->idleAnim;
                    animArgs->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
                    __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                case 8:;
                }
            }
        }
    case 10: {
        f32 baseTime = ScriptImports.Engine__Gettime() + 30.0f;
        vars->nextTalkTime = baseTime + ScriptImports.Engine__Random() * 20.0f;
        if (vars->flags.bits.b0) {
            if (0.7f < ScriptImports.Engine__Random()) {
                __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayFemaleHeavenChatter));
                return SC_CONTINUE;
            case 11:;
            }
        } else {
            if (0.7f < ScriptImports.Engine__Random()) {
                __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, VSlot_PlayFemaleHellChatter));
                return SC_CONTINUE;
            case 12:;
            }
        }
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
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Bargirl_WalkToWaitBarState_run_Children;

f32 M11_M11_Bargirl_WalkToWaitBarState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 landing;
        anim clip;
        uptr placement;
    } PlacedAnimationArguments;
    enum { PlacedAnimationMode = 1,
        MirroredPlacedAnimationMode = 0x8001 };
    typedef char check_placed_animation_arguments[(sizeof(void *) != 4 ||
                                                      sizeof(PlacedAnimationArguments) == 0x24)
            ? 1
            : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Bargirl_Variables *bargirl = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M11_M11_Bargirl_WalkToWaitBarState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bargirl_WalkToWaitBarState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (bargirl->bargirlFlags & 2) {
            volatile PlacedAnimationArguments *walk = (volatile PlacedAnimationArguments *)pFrame->m_pNextVariables;
            walk->clip = bargirl->walkToWaitBar;
            walk->placement = ((uptr)bargirl->barSpot);
            walk->landing = 5.0f;
            walk->mode = MirroredPlacedAnimationMode;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
            return SC_CONTINUE;
        }
        {
            volatile PlacedAnimationArguments *walk = (volatile PlacedAnimationArguments *)pFrame->m_pNextVariables;
            walk->clip = bargirl->walkToWaitBar;
            walk->placement = ((uptr)bargirl->barSpot);
            walk->landing = 5.0f;
            walk->mode = PlacedAnimationMode;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bargirl_IdleAtBarState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Bargirl_IdleAtBarState;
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

f32 M11_M11_Bargirl_WalkToBarState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bargirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Bargirl_WalkToBarState_run_Children;

f32 M11_M11_Bargirl_WalkToBarState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Bargirl_WalkToBarState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M11_M11_Bargirl_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Bargirl_WalkToBarState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Bargirl_WalkToBarState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Bargirl_WalkToBarState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->barSpot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M11_M11_Bargirl_WalkToWaitBarState;
        frame->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M11_M11_Bargirl_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Bargirl_root_enter_fc);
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

void M11_M11_Bargirl_StaticImports(ScriptState *pSS) {
}

void M11_M11_Bargirl_Initialize(void) {
}

f32 M11_M11_Bargirl_GreetCiaGuy(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 spoke;
        s32 lineResult;
    } GreetingFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    GreetingFrame *greeting = (GreetingFrame *)pFrame;
    LocalVarEntry *allocated;
    s32 lineResult;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(Alllevels_Human_PlaySpeechLine_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlaySpeechLine_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            greeting->spoke = 0;
            break;
        }
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M11/Dialogue/CIAGuyGuestFemale/M11_CGGF_01GF";
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2:
        lineResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        greeting->spoke = 1;
        greeting->lineResult = lineResult;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Bargirl_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Bargirl_UnpackStaticResources(ScriptState *pSS) {
}
