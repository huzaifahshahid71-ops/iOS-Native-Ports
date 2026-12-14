#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M03_M03_CHOREOGRAPHERASSISTANT_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    s8 moveEnabled; \
    u8 unknown291[3]; \
    REF importedRef294; \
    REF choreographer; \
    s32 moveTarget; \
    REF stageController; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    postWaypoint; \
    REF dialogWaitWaypoint; \
    anim standRelaxedAnim; \
    anim standAlertAnim;

typedef struct {
    M03_M03_CHOREOGRAPHERASSISTANT_VARIABLES
} M03_M03_Choreographerassistant_Variables;
typedef char check_m03_m03_choreographerassistant_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_Variables) == 0x2b0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkResult;
    s32 secondWalkResult;
    s32 thirdWalkResult;
    s32 fourthWalkResult;
    s32 fifthWalkResult;
} M03_M03_Choreographerassistant_MoveToTargetIfEnabled_Frame;
typedef char check_m03_m03_choreographerassistant_movetotargetifenabled_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_MoveToTargetIfEnabled_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Choreographerassistant_ReturnToPostState_run_Frame;
typedef char check_m03_m03_choreographerassistant_returntopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_ReturnToPostState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Choreographerassistant_WaitForDialogState_run_Frame;
typedef char check_m03_m03_choreographerassistant_waitfordialogstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_WaitForDialogState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Choreographerassistant_WaitAtPostState_run_Frame;
typedef char check_m03_m03_choreographerassistant_waitatpoststate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_WaitAtPostState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingChoreographer : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[16];
} M03_M03_Choreographerassistant_ChatWithChoreographerState_run_Frame;
typedef char check_m03_m03_choreographerassistant_chatwithchoreographerstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_ChatWithChoreographerState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M03_M03_Choreographerassistant_ComeToStageState_run_Frame;
typedef char check_m03_m03_choreographerassistant_cometostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_ComeToStageState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Choreographerassistant_LeaveStageState_run_Frame;
typedef char check_m03_m03_choreographerassistant_leavestagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_LeaveStageState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ReturnToPostState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ReturnToPostState_run_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_ReturnToPostState;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_WaitForDialogState_run_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_WaitForDialogState;
const STATECONTROLLER M03_M03_Choreographerassistant_state2;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_WaitAtPostState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_WaitAtPostState_run_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_WaitAtPostState;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ChatWithChoreographerState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ChatWithChoreographerState_run_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_ChatWithChoreographerState;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_LeaveStagePerceptionState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_LeaveStagePerceptionState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ComeToStageState_run_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_ComeToStageState;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_LeaveStageState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_LeaveStageState_run_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_LeaveStageState;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_RehearsalIdleState_run_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_RehearsalIdleState;
const STATECONTROLLER M03_M03_Choreographerassistant_LeaveStagePerceptionState;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_OnStageIdleState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_OnStageIdleState_run_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_OnStageIdleState;
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_MoveToTargetIfEnabled_fc;
const STATECONTROLLER M03_M03_Choreographerassistant_root;
f32 M03_M03_Choreographerassistant_root_enter(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_ReturnToPostState_enter(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_ReturnToPostState_run(ScriptState *pSS);
void M03_M03_Choreographerassistant_Imports(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_WaitForDialogState_run(ScriptState *pSS);
void M03_M03_Choreographerassistant_WaitForDialogState_on_evm03_dialogchoreassis(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographerassistant_WaitForDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Choreographerassistant_WaitAtPostState_enter(ScriptState *pSS);
void M03_M03_Choreographerassistant_WaitAtPostState_on_evm03_choreographerassistantgototalk(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographerassistant_WaitAtPostState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Choreographerassistant_WaitAtPostState_run(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_ChatWithChoreographerState_destroy(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_ChatWithChoreographerState_run(ScriptState *pSS);
void M03_M03_Choreographerassistant_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographerassistant_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographerassistant_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographerassistant_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographerassistant_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Choreographerassistant_root_run(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_LeaveStagePerceptionState_enter(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_LeaveStagePerceptionState_destroy(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_ComeToStageState_run(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_LeaveStageState_enter(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_LeaveStageState_run(ScriptState *pSS);
void M03_M03_Choreographerassistant_ComeToStageState_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographerassistant_ComeToStageState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Choreographerassistant_ComeToStageState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Choreographerassistant_RehearsalIdleState_run(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_OnStageIdleState_enter(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_OnStageIdleState_run(ScriptState *pSS);
f32 M03_M03_Choreographerassistant_MoveToTargetIfEnabled(ScriptState *pSS);
void M03_M03_Choreographerassistant_StaticImports(ScriptState *pSS);
void M03_M03_Choreographerassistant_Initialize(void);
void M03_M03_Choreographerassistant_UnpackResources(ScriptState *pSS);
void M03_M03_Choreographerassistant_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Choreographerassistant_functions[] = {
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
static const STATECONTROLLER *const M03_M03_Choreographerassistant_virtual_states[] = {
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
    &M03_M03_Choreographerassistant_ReturnToPostState,
};
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_root_enter_fc = { M03_M03_Choreographerassistant_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ReturnToPostState_enter_fc = { M03_M03_Choreographerassistant_ReturnToPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ReturnToPostState_run_fc = { M03_M03_Choreographerassistant_ReturnToPostState_run, sizeof(M03_M03_Choreographerassistant_ReturnToPostState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographerassistant_ReturnToPostState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_WaitForDialogState_run_fc = { M03_M03_Choreographerassistant_WaitForDialogState_run, sizeof(M03_M03_Choreographerassistant_WaitForDialogState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographerassistant_WaitForDialogState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_WaitAtPostState_enter_fc = { M03_M03_Choreographerassistant_WaitAtPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_WaitAtPostState_run_fc = { M03_M03_Choreographerassistant_WaitAtPostState_run, sizeof(M03_M03_Choreographerassistant_WaitAtPostState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographerassistant_WaitAtPostState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ChatWithChoreographerState_destroy_fc = { M03_M03_Choreographerassistant_ChatWithChoreographerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ChatWithChoreographerState_run_fc = { M03_M03_Choreographerassistant_ChatWithChoreographerState_run, sizeof(M03_M03_Choreographerassistant_ChatWithChoreographerState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographerassistant_ChatWithChoreographerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_root_run_fc = { M03_M03_Choreographerassistant_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_LeaveStagePerceptionState_enter_fc = { M03_M03_Choreographerassistant_LeaveStagePerceptionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_LeaveStagePerceptionState_destroy_fc = { M03_M03_Choreographerassistant_LeaveStagePerceptionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_ComeToStageState_run_fc = { M03_M03_Choreographerassistant_ComeToStageState_run, sizeof(M03_M03_Choreographerassistant_ComeToStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographerassistant_ComeToStageState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_LeaveStageState_enter_fc = { M03_M03_Choreographerassistant_LeaveStageState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_LeaveStageState_run_fc = { M03_M03_Choreographerassistant_LeaveStageState_run, sizeof(M03_M03_Choreographerassistant_LeaveStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Choreographerassistant_LeaveStageState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_RehearsalIdleState_run_fc = { M03_M03_Choreographerassistant_RehearsalIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_OnStageIdleState_enter_fc = { M03_M03_Choreographerassistant_OnStageIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_OnStageIdleState_run_fc = { M03_M03_Choreographerassistant_OnStageIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Choreographerassistant_MoveToTargetIfEnabled_fc = { M03_M03_Choreographerassistant_MoveToTargetIfEnabled, sizeof(M03_M03_Choreographerassistant_MoveToTargetIfEnabled_Frame), SC_LOCALS_SIZE(M03_M03_Choreographerassistant_MoveToTargetIfEnabled_Frame, firstWalkResult), 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_root = { &M03_M03_Choreographerassistant_root_run_fc, &M03_M03_Choreographerassistant_root_enter_fc, 0, 0, M03_M03_Choreographerassistant_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_ReturnToPostState = { &M03_M03_Choreographerassistant_ReturnToPostState_run_fc, &M03_M03_Choreographerassistant_ReturnToPostState_enter_fc, 0, 0, M03_M03_Choreographerassistant_functions, 2, 5, &M03_M03_Choreographerassistant_root, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_WaitForDialogState = { &M03_M03_Choreographerassistant_WaitForDialogState_run_fc, 0, 0, M03_M03_Choreographerassistant_WaitForDialogState_messages, M03_M03_Choreographerassistant_functions, 3, 5, &M03_M03_Choreographerassistant_state2, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_state2 = { &SuspendState_run_fc, 0, 0, M03_M03_Choreographerassistant_WaitForDialogState_messages, M03_M03_Choreographerassistant_functions, 2, 5, &M03_M03_Choreographerassistant_root, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_WaitAtPostState = { &M03_M03_Choreographerassistant_WaitAtPostState_run_fc, &M03_M03_Choreographerassistant_WaitAtPostState_enter_fc, 0, M03_M03_Choreographerassistant_WaitAtPostState_messages, M03_M03_Choreographerassistant_functions, 3, 5, &M03_M03_Choreographerassistant_state2, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_ChatWithChoreographerState = { &M03_M03_Choreographerassistant_ChatWithChoreographerState_run_fc, 0, &M03_M03_Choreographerassistant_ChatWithChoreographerState_destroy_fc, M03_M03_Choreographerassistant_WaitForDialogState_messages, M03_M03_Choreographerassistant_functions, 3, 5, &M03_M03_Choreographerassistant_state2, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_ComeToStageState = { &M03_M03_Choreographerassistant_ComeToStageState_run_fc, 0, 0, M03_M03_Choreographerassistant_ComeToStageState_messages, M03_M03_Choreographerassistant_functions, 3, 5, &M03_M03_Choreographerassistant_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_LeaveStageState = { &M03_M03_Choreographerassistant_LeaveStageState_run_fc, &M03_M03_Choreographerassistant_LeaveStageState_enter_fc, 0, M03_M03_Choreographerassistant_ComeToStageState_messages, M03_M03_Choreographerassistant_functions, 3, 5, &M03_M03_Choreographerassistant_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_RehearsalIdleState = { &M03_M03_Choreographerassistant_RehearsalIdleState_run_fc, 0, 0, M03_M03_Choreographerassistant_ComeToStageState_messages, M03_M03_Choreographerassistant_functions, 3, 5, &M03_M03_Choreographerassistant_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_LeaveStagePerceptionState = { &SuspendState_run_fc, &M03_M03_Choreographerassistant_LeaveStagePerceptionState_enter_fc, &M03_M03_Choreographerassistant_LeaveStagePerceptionState_destroy_fc, M03_M03_Choreographerassistant_ComeToStageState_messages, M03_M03_Choreographerassistant_functions, 2, 5, &M03_M03_Choreographerassistant_root, 0 };
const STATECONTROLLER M03_M03_Choreographerassistant_OnStageIdleState = { &M03_M03_Choreographerassistant_OnStageIdleState_run_fc, &M03_M03_Choreographerassistant_OnStageIdleState_enter_fc, 0, M03_M03_Choreographerassistant_ComeToStageState_messages, M03_M03_Choreographerassistant_functions, 3, 5, &M03_M03_Choreographerassistant_LeaveStagePerceptionState, 0 };
static const SCRIPTIMPORT M03_M03_Choreographerassistant_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Choreographerassistant_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    u8 dialogId;
    u8 lineIndex;
    u8 maxLines;
    u8 unknown3[57];
} M03_M03_Choreographerassistant_WaitForDialogState_Variables;
typedef char check_m03_m03_choreographerassistant_waitfordialogstate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_WaitForDialogState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s8 dialogue;
    s8 line;
    s8 lastLine;
    u8 unknown3[57];
} M03_M03_Choreographerassistant_ChatWithChoreographerState_Variables;
typedef char check_m03_m03_choreographerassistant_chatwithchoreographerstate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Choreographerassistant_ChatWithChoreographerState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M03_M03_Choreographerassistant_WaitForDialogState_Variables waitForDialogState;
    M03_M03_Choreographerassistant_ChatWithChoreographerState_Variables chatWithChoreographerState;
    Alllevels_Civilian_StateVariables inherited;
} M03_M03_Choreographerassistant_StateVariables;

const SCRIPTCREATOR __ob_script_M03_M03_Choreographerassistant = {
    "M03_M03_Choreographerassistant",
    sizeof(M03_M03_Choreographerassistant_Variables),
    sizeof(M03_M03_Choreographerassistant_StateVariables),
    &M03_M03_Choreographerassistant_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Choreographerassistant_virtual_states,
    M03_M03_Choreographerassistant_ProcessMessage,
    M03_M03_Choreographerassistant_Initialize,
    M03_M03_Choreographerassistant_statics,
    M03_M03_Choreographerassistant_Imports,
    M03_M03_Choreographerassistant_StaticImports,
    M03_M03_Choreographerassistant_UnpackResources,
    M03_M03_Choreographerassistant_UnpackStaticResources,
    M03_M03_Choreographerassistant_properties
};



f32 M03_M03_Choreographerassistant_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->standRelaxedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        pScriptVariables->standAlertAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Alert");
        pScriptVariables->moveEnabled = 1;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 0;
        pScriptVariables->idleState = &M03_M03_Choreographerassistant_WaitAtPostState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Choreographerassistant_ReturnToPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Choreographerassistant_ReturnToPostState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M03_M03_Choreographerassistant_ReturnToPostState_run_Children;

f32 M03_M03_Choreographerassistant_ReturnToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_ReturnToPostState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographerassistant_ReturnToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographerassistant_ReturnToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographerassistant_ReturnToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->postWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M03_M03_Choreographerassistant_Imports(ScriptState *pSS) {
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef294, sizeof(pScriptVariables->importedRef294));
    SF.Input(&pScriptVariables->moveTarget, sizeof(pScriptVariables->moveTarget));
    SF.Input(&pScriptVariables->postWaypoint, sizeof(pScriptVariables->postWaypoint));
    SF.Input(&pScriptVariables->stageController, sizeof(pScriptVariables->stageController));
    SF.Input(&pScriptVariables->choreographer, sizeof(pScriptVariables->choreographer));
    SF.Input(&pScriptVariables->dialogWaitWaypoint, sizeof(pScriptVariables->dialogWaitWaypoint));
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M03_M03_Choreographerassistant_WaitForDialogState_run_Children;

f32 M03_M03_Choreographerassistant_WaitForDialogState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_WaitForDialogState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographerassistant_WaitForDialogState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographerassistant_WaitForDialogState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographerassistant_WaitForDialogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->dialogWaitWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

void M03_M03_Choreographerassistant_WaitForDialogState_on_evm03_dialogchoreassis(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_dialogchoreassis_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Choreographerassistant_WaitForDialogState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->dialogId = payload->dialogId;
    pStateVariables->lineIndex = payload->lineIndex;
    pStateVariables->maxLines = payload->maxLines;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographerassistant_ChatWithChoreographerState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Choreographerassistant_WaitForDialogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_dialogchoreassis:
        M03_M03_Choreographerassistant_WaitForDialogState_on_evm03_dialogchoreassis(pSS, msg, pData);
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

f32 M03_M03_Choreographerassistant_WaitAtPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Choreographerassistant_WaitAtPostState;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Choreographerassistant_WaitAtPostState_on_evm03_choreographerassistantgototalk(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographerassistant_WaitForDialogState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Choreographerassistant_WaitAtPostState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_choreographerassistantgototalk:
        M03_M03_Choreographerassistant_WaitAtPostState_on_evm03_choreographerassistantgototalk(pSS, msg, pData);
        return;
    }
    M03_M03_Choreographerassistant_WaitForDialogState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M03_M03_Choreographerassistant_WaitAtPostState_run_Children;

f32 M03_M03_Choreographerassistant_WaitAtPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_WaitAtPostState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographerassistant_WaitAtPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographerassistant_WaitAtPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographerassistant_WaitAtPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->postWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M03_M03_Choreographerassistant_ChatWithChoreographerState_destroy(ScriptState *pSS) {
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
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Choreographerassistant_ChatWithChoreographerState_run_Children;

f32 M03_M03_Choreographerassistant_ChatWithChoreographerState_run(ScriptState *pSS) {
    typedef struct {
        u8 dialogue;
        u8 line;
        u8 lastLine;
    } DialogueMessage;
    typedef struct {
        LocalVarEntry header;
        u8 facingChoreographer : 1;
        u8 : 7;
        s8 idleCount;
        u8 padding[2];
        ScriptArgumentWord lineResults[4];
    } DialogueFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 instant : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnToObjectArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        const char *line;
    } OneLinerArguments;
    enum { RelaxedIdleMode = 5,
        IdleRounds = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile DialogueFrame *dialogueFrame = (volatile DialogueFrame *)pFrame;
    const M03_M03_Choreographerassistant_Variables *variables = pSS->m_pScriptVariables;
    M03_M03_Choreographerassistant_ChatWithChoreographerState_Variables *dialogue = pSS->m_pStateVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M03_M03_Choreographerassistant_ChatWithChoreographerState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographerassistant_ChatWithChoreographerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile TurnToObjectArguments *turn = (volatile TurnToObjectArguments *)pFrame->m_pNextVariables;
        turn->target = variables->choreographer;
        turn->instant = 0;
        ((volatile TurnToObjectArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        dialogueFrame->facingChoreographer = ((TurnToObjectArguments *)child)->turned;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)child;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = RelaxedIdleMode;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = variables->choreographer;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        if (dialogue->dialogue == 1) {
            if (dialogue->line == 2) {
                ((volatile OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Dialogue/ChoreographerToAssistant1/M03_CTA1_02OpAct";
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            if (dialogue->line == 4) {
                ((volatile OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Dialogue/ChoreographerToAssistant1/M03_CTA1_04OpAct";
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else if (dialogue->dialogue == 2) {
            if (dialogue->line == 2) {
                ((volatile OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Dialogue/ChoreographerToAssistant2/M03_CTA2_02OpAct";
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else if (dialogue->dialogue == 3 && dialogue->line == 2) {
            ((volatile OneLinerArguments *)pFrame->m_pNextVariables)->line = "/M03/Dialogue/ChoreographerToAssistant3/M03_CTA3_02OpAct";
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
next_line:
        dialogue->line++;
        if (dialogue->line <= dialogue->lastLine) {
            DialogueMessage message;
            REF choreographer;
            message.dialogue = 0;
            choreographer = variables->choreographer;
            message.line = dialogue->line;
            message.lastLine = dialogue->lastLine;
            SF.SendScriptCommand(choreographer, MSG_evm03_dialogchoreassis, &message, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        }
    case 9:
        dialogueFrame->idleCount = 0;
    case 10:
    case 13:
idle:
        if (dialogueFrame->idleCount < IdleRounds) {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 14:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Choreographerassistant_WaitAtPostState;
        __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        dialogueFrame->lineResults[0] = ((const volatile OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto next_line;
    case 6:
        dialogueFrame->lineResults[1] = ((const volatile OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto next_line;
    case 7:
        dialogueFrame->lineResults[2] = ((const volatile OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto next_line;
    case 8:
        dialogueFrame->lineResults[3] = ((const volatile OneLinerArguments *)pFrame->m_pNextVariables)->result;
        goto next_line;
    case 11:
    case 12:
        dialogueFrame->idleCount++;
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
        goto idle;
    case 15:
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

void M03_M03_Choreographerassistant_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographerassistant_ReturnToPostState;
        __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographerassistant_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographerassistant_LeaveStageState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographerassistant_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographerassistant_ComeToStageState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographerassistant_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographerassistant_ComeToStageState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Choreographerassistant_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_cometostage:
        M03_M03_Choreographerassistant_on_evm03_cometostage(pSS, msg, pData);
        return;
    case MSG_evm03_actorgobackyouarelate:
        M03_M03_Choreographerassistant_on_evm03_actorgobackyouarelate(pSS, msg, pData);
        return;
    case MSG_evm03_actorleavestage:
        M03_M03_Choreographerassistant_on_evm03_actorleavestage(pSS, msg, pData);
        return;
    case MSG_evm03_cometostageagain:
        M03_M03_Choreographerassistant_on_evm03_cometostageagain(pSS, msg, pData);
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

f32 M03_M03_Choreographerassistant_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Choreographerassistant_root_enter_fc);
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

f32 M03_M03_Choreographerassistant_LeaveStagePerceptionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Choreographerassistant_LeaveStageState;
        pScriptVariables->perception.type = ePerceptionType_Sound_FootStep;
        pScriptVariables->perception.level = eInterestlevel_Interesting;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Choreographerassistant_LeaveStagePerceptionState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
            pScriptVariables->perception.level = eInterestlevel_Neutral;
            pScriptVariables->perception.type = ePerceptionType_InterestPoint;
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Choreographerassistant_ComeToStageState_run_Children;

f32 M03_M03_Choreographerassistant_ComeToStageState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_ComeToStageState_run_Frame *frame;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographerassistant_ComeToStageState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographerassistant_ComeToStageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographerassistant_ComeToStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->moveTarget;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        self = pSS->m_rThis;
        messageData = self;
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(*(u32 *)&pScriptVariables->stageController, MSG_evm03_actorarrived, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.0f;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Choreographerassistant_OnStageIdleState;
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

f32 M03_M03_Choreographerassistant_LeaveStageState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Choreographerassistant_LeaveStageState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Choreographerassistant_LeaveStageState_run_Children;

f32 M03_M03_Choreographerassistant_LeaveStageState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_LeaveStageState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Choreographerassistant_LeaveStageState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Choreographerassistant_LeaveStageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Choreographerassistant_LeaveStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->postWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M03_M03_Choreographerassistant_WaitAtPostState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

void M03_M03_Choreographerassistant_ComeToStageState_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_rehearsal_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->moveEnabled = payload->moveEnabled;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Choreographerassistant_RehearsalIdleState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Choreographerassistant_ComeToStageState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M03_M03_Choreographerassistant_Variables *pScriptVariables = pSS->m_pScriptVariables;
    u32 messageData;
    u32 self;

    if ((u32)payload->level >= eInterestlevel_Strange) {
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
    }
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

void M03_M03_Choreographerassistant_ComeToStageState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_rehearsal:
        M03_M03_Choreographerassistant_ComeToStageState_on_evm03_rehearsal(pSS, msg, pData);
        return;
    case MSG_perception:
        M03_M03_Choreographerassistant_ComeToStageState_on_perception(pSS, msg, pData);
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

f32 M03_M03_Choreographerassistant_RehearsalIdleState_run(ScriptState *pSS) {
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

f32 M03_M03_Choreographerassistant_OnStageIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Choreographerassistant_LeaveStageState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Choreographerassistant_OnStageIdleState_run(ScriptState *pSS) {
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

f32 M03_M03_Choreographerassistant_MoveToTargetIfEnabled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Choreographerassistant_MoveToTargetIfEnabled_Frame *vframe;
    LocalVarEntry *child;
    s8 moveEnabled;
    M03_M03_Choreographerassistant_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Choreographerassistant_MoveToTargetIfEnabled_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        moveEnabled = pScriptVariables->moveEnabled;
        if (moveEnabled == 1) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 2) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 3) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        if (moveEnabled == 4) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
            *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->moveTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->firstWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        vframe->secondWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        vframe->thirdWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 5:
        vframe->fourthWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        break;
    case 6:
        vframe->fifthWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Choreographerassistant_StaticImports(ScriptState *pSS) {
}

void M03_M03_Choreographerassistant_Initialize(void) {
}

void M03_M03_Choreographerassistant_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Choreographerassistant_UnpackStaticResources(ScriptState *pSS) {
}
