#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M05_M05_POOLCLEANER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 cleanerFlags; \
        struct { \
            u8 cleaningInterrupted : 1; \
            u8 : 7; \
            s8 cleaningRepetitions; \
            s8 cleaningPasses; \
            u8 : 8; \
        }; \
    }; \
    REF firstCleaningPath; \
    REF secondCleaningPath; \
    REF currentCleaningPath; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    walkToSweeperWaypoint; \
    REF sweeper; \
    REF sweeperRestPosition; \
    REF dropSweeperPath; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    yawnWaypoint; \
    anim cleanPoolFirst; \
    anim cleanPoolSecond; \
    anim checkPumpAnim; \
    anim pickupAnim; \
    anim dropSweeper; \
    anim yawnAnim;

typedef struct {
    M05_M05_POOLCLEANER_VARIABLES
} M05_M05_Poolcleaner_Variables;
typedef char check_m05_m05_poolcleaner_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Poolcleaner_Variables) == 0x2c0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pathResult;
} M05_M05_Poolcleaner_CleanPoolState_run_Frame;
typedef char check_m05_m05_poolcleaner_cleanpoolstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Poolcleaner_CleanPoolState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 itemFlags;
    s8 putDownFrame;
    u8 unknown16[6];
    REF placedSweeper;
} M05_M05_Poolcleaner_PutDownSweeperState_run_Frame;
typedef char check_m05_m05_poolcleaner_putdownsweeperstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Poolcleaner_PutDownSweeperState_run_Frame) == 0x20) ? 1 : -1];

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
    s32 farApproachResult;
    s32 nearApproachResult;
} M05_M05_Poolcleaner_PickUpSweeperState_run_Frame;
typedef char check_m05_m05_poolcleaner_pickupsweeperstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Poolcleaner_PickUpSweeperState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M05_M05_Poolcleaner_WalkToSweeperState_run_Frame;
typedef char check_m05_m05_poolcleaner_walktosweeperstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Poolcleaner_WalkToSweeperState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M05_M05_Poolcleaner_YawnState_run_Frame;
typedef char check_m05_m05_poolcleaner_yawnstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Poolcleaner_YawnState_run_Frame) == 0x18) ? 1 : -1];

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
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Poolcleaner_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_CleanPoolState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_CleanPoolState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_CleanPoolState_run_fc;
const STATECONTROLLER M05_M05_Poolcleaner_CleanPoolState;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_state1_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_state1_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_PutDownSweeperState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_PutDownSweeperState_run_fc;
const STATECONTROLLER M05_M05_Poolcleaner_PutDownSweeperState;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_PickUpSweeperState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_PickUpSweeperState_run_fc;
const STATECONTROLLER M05_M05_Poolcleaner_PickUpSweeperState;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_WalkToSweeperState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_WalkToSweeperState_run_fc;
const STATECONTROLLER M05_M05_Poolcleaner_WalkToSweeperState;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_LookAtHitmanState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_LookAtHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_LookAtHitmanState_run_fc;
const STATECONTROLLER M05_M05_Poolcleaner_LookAtHitmanState;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_YawnState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_YawnState_run_fc;
const STATECONTROLLER M05_M05_Poolcleaner_YawnState;
const STATECONTROLLER M05_M05_Poolcleaner_state1;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_root_run_fc;
const STATECONTROLLER M05_M05_Poolcleaner_root;
f32 M05_M05_Poolcleaner_root_enter(ScriptState *pSS);
void M05_M05_Poolcleaner_Imports(ScriptState *pSS);
void M05_M05_Poolcleaner_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Poolcleaner_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Poolcleaner_CleanPoolState_enter(ScriptState *pSS);
f32 M05_M05_Poolcleaner_CleanPoolState_destroy(ScriptState *pSS);
void M05_M05_Poolcleaner_CleanPoolState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Poolcleaner_CleanPoolState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Poolcleaner_CleanPoolState_run(ScriptState *pSS);
f32 M05_M05_Poolcleaner_state1_enter(ScriptState *pSS);
f32 M05_M05_Poolcleaner_state1_destroy(ScriptState *pSS);
f32 M05_M05_Poolcleaner_PutDownSweeperState_enter(ScriptState *pSS);
f32 M05_M05_Poolcleaner_PutDownSweeperState_run(ScriptState *pSS);
f32 M05_M05_Poolcleaner_PickUpSweeperState_enter(ScriptState *pSS);
f32 M05_M05_Poolcleaner_PickUpSweeperState_run(ScriptState *pSS);
f32 M05_M05_Poolcleaner_WalkToSweeperState_enter(ScriptState *pSS);
f32 M05_M05_Poolcleaner_WalkToSweeperState_run(ScriptState *pSS);
f32 M05_M05_Poolcleaner_LookAtHitmanState_enter(ScriptState *pSS);
f32 M05_M05_Poolcleaner_LookAtHitmanState_destroy(ScriptState *pSS);
void M05_M05_Poolcleaner_LookAtHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Poolcleaner_LookAtHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Poolcleaner_LookAtHitmanState_run(ScriptState *pSS);
f32 M05_M05_Poolcleaner_YawnState_enter(ScriptState *pSS);
f32 M05_M05_Poolcleaner_YawnState_run(ScriptState *pSS);
f32 M05_M05_Poolcleaner_OnFleeStarted(ScriptState *pSS);
f32 M05_M05_Poolcleaner_ReactToStrangePerception(ScriptState *pSS);
f32 M05_M05_Poolcleaner_ReactToThreateningPerception(ScriptState *pSS);
void M05_M05_Poolcleaner_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Poolcleaner_root_run(ScriptState *pSS);
void M05_M05_Poolcleaner_StaticImports(ScriptState *pSS);
void M05_M05_Poolcleaner_Initialize(void);
void M05_M05_Poolcleaner_UnpackResources(ScriptState *pSS);
void M05_M05_Poolcleaner_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Poolcleaner_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &M05_M05_Poolcleaner_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M05_M05_Poolcleaner_ReactToThreateningPerception_fc,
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
    &M05_M05_Poolcleaner_OnFleeStarted_fc,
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
static const STATECONTROLLER *const M05_M05_Poolcleaner_virtual_states[] = {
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
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_root_enter_fc = { M05_M05_Poolcleaner_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_CleanPoolState_enter_fc = { M05_M05_Poolcleaner_CleanPoolState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_CleanPoolState_destroy_fc = { M05_M05_Poolcleaner_CleanPoolState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_CleanPoolState_run_fc = { M05_M05_Poolcleaner_CleanPoolState_run, sizeof(M05_M05_Poolcleaner_CleanPoolState_run_Frame), SC_LOCALS_SIZE(M05_M05_Poolcleaner_CleanPoolState_run_Frame, pathResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_state1_enter_fc = { M05_M05_Poolcleaner_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_state1_destroy_fc = { M05_M05_Poolcleaner_state1_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_PutDownSweeperState_enter_fc = { M05_M05_Poolcleaner_PutDownSweeperState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_PutDownSweeperState_run_fc = { M05_M05_Poolcleaner_PutDownSweeperState_run, sizeof(M05_M05_Poolcleaner_PutDownSweeperState_run_Frame), SC_LOCALS_SIZE(M05_M05_Poolcleaner_PutDownSweeperState_run_Frame, itemFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_PickUpSweeperState_enter_fc = { M05_M05_Poolcleaner_PickUpSweeperState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_PickUpSweeperState_run_fc = { M05_M05_Poolcleaner_PickUpSweeperState_run, sizeof(M05_M05_Poolcleaner_PickUpSweeperState_run_Frame), SC_LOCALS_SIZE(M05_M05_Poolcleaner_PickUpSweeperState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_WalkToSweeperState_enter_fc = { M05_M05_Poolcleaner_WalkToSweeperState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_WalkToSweeperState_run_fc = { M05_M05_Poolcleaner_WalkToSweeperState_run, sizeof(M05_M05_Poolcleaner_WalkToSweeperState_run_Frame), SC_LOCALS_SIZE(M05_M05_Poolcleaner_WalkToSweeperState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_LookAtHitmanState_enter_fc = { M05_M05_Poolcleaner_LookAtHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_LookAtHitmanState_destroy_fc = { M05_M05_Poolcleaner_LookAtHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_LookAtHitmanState_run_fc = { M05_M05_Poolcleaner_LookAtHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_YawnState_enter_fc = { M05_M05_Poolcleaner_YawnState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_YawnState_run_fc = { M05_M05_Poolcleaner_YawnState_run, sizeof(M05_M05_Poolcleaner_YawnState_run_Frame), SC_LOCALS_SIZE(M05_M05_Poolcleaner_YawnState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_OnFleeStarted_fc = { M05_M05_Poolcleaner_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_ReactToStrangePerception_fc = { M05_M05_Poolcleaner_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_ReactToThreateningPerception_fc = { M05_M05_Poolcleaner_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Poolcleaner_root_run_fc = { M05_M05_Poolcleaner_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Poolcleaner_root = { &M05_M05_Poolcleaner_root_run_fc, &M05_M05_Poolcleaner_root_enter_fc, 0, 0, M05_M05_Poolcleaner_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M05_M05_Poolcleaner_CleanPoolState = { &M05_M05_Poolcleaner_CleanPoolState_run_fc, &M05_M05_Poolcleaner_CleanPoolState_enter_fc, &M05_M05_Poolcleaner_CleanPoolState_destroy_fc, M05_M05_Poolcleaner_CleanPoolState_messages, M05_M05_Poolcleaner_functions, 3, 5, &M05_M05_Poolcleaner_state1, 0 };
const STATECONTROLLER M05_M05_Poolcleaner_PutDownSweeperState = { &M05_M05_Poolcleaner_PutDownSweeperState_run_fc, &M05_M05_Poolcleaner_PutDownSweeperState_enter_fc, 0, 0, M05_M05_Poolcleaner_functions, 3, 5, &M05_M05_Poolcleaner_state1, 0 };
const STATECONTROLLER M05_M05_Poolcleaner_PickUpSweeperState = { &M05_M05_Poolcleaner_PickUpSweeperState_run_fc, &M05_M05_Poolcleaner_PickUpSweeperState_enter_fc, 0, 0, M05_M05_Poolcleaner_functions, 3, 5, &M05_M05_Poolcleaner_state1, 0 };
const STATECONTROLLER M05_M05_Poolcleaner_WalkToSweeperState = { &M05_M05_Poolcleaner_WalkToSweeperState_run_fc, &M05_M05_Poolcleaner_WalkToSweeperState_enter_fc, 0, 0, M05_M05_Poolcleaner_functions, 3, 5, &M05_M05_Poolcleaner_state1, 0 };
const STATECONTROLLER M05_M05_Poolcleaner_LookAtHitmanState = { &M05_M05_Poolcleaner_LookAtHitmanState_run_fc, &M05_M05_Poolcleaner_LookAtHitmanState_enter_fc, &M05_M05_Poolcleaner_LookAtHitmanState_destroy_fc, M05_M05_Poolcleaner_LookAtHitmanState_messages, M05_M05_Poolcleaner_functions, 3, 5, &M05_M05_Poolcleaner_state1, 0 };
const STATECONTROLLER M05_M05_Poolcleaner_YawnState = { &M05_M05_Poolcleaner_YawnState_run_fc, &M05_M05_Poolcleaner_YawnState_enter_fc, 0, 0, M05_M05_Poolcleaner_functions, 3, 5, &M05_M05_Poolcleaner_state1, 0 };
const STATECONTROLLER M05_M05_Poolcleaner_state1 = { &SuspendState_run_fc, &M05_M05_Poolcleaner_state1_enter_fc, &M05_M05_Poolcleaner_state1_destroy_fc, 0, M05_M05_Poolcleaner_functions, 2, 5, &M05_M05_Poolcleaner_root, 0 };
static const SCRIPTIMPORT M05_M05_Poolcleaner_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Poolcleaner_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 playingCleaningAnimation : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M05_M05_Poolcleaner_CleanPoolState_Variables;
typedef char check_m05_m05_poolcleaner_cleanpoolstate_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Poolcleaner_CleanPoolState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    f32 waitUntil;
    u8 unknown4[56];
} M05_M05_Poolcleaner_LookAtHitmanState_Variables;
typedef char check_m05_m05_poolcleaner_lookathitmanstate_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Poolcleaner_LookAtHitmanState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M05_M05_Poolcleaner_CleanPoolState_Variables cleanPoolState;
    M05_M05_Poolcleaner_LookAtHitmanState_Variables lookAtHitmanState;
    Alllevels_Civilian_StateVariables inherited;
} M05_M05_Poolcleaner_StateVariables;

const SCRIPTCREATOR __ob_script_M05_M05_Poolcleaner = {
    "M05_M05_Poolcleaner",
    sizeof(M05_M05_Poolcleaner_Variables),
    sizeof(M05_M05_Poolcleaner_StateVariables),
    &M05_M05_Poolcleaner_root,
    &__ob_script_Alllevels_Civilian,
    M05_M05_Poolcleaner_virtual_states,
    M05_M05_Poolcleaner_ProcessMessage,
    M05_M05_Poolcleaner_Initialize,
    M05_M05_Poolcleaner_statics,
    M05_M05_Poolcleaner_Imports,
    M05_M05_Poolcleaner_StaticImports,
    M05_M05_Poolcleaner_UnpackResources,
    M05_M05_Poolcleaner_UnpackStaticResources,
    M05_M05_Poolcleaner_properties
};



f32 M05_M05_Poolcleaner_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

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
        pScriptVariables->cleanPoolFirst = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CleanPool_01");
        pScriptVariables->cleanPoolSecond = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CleanPool_02");
        pScriptVariables->checkPumpAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CheckPump");
        pScriptVariables->pickupAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TakeSweeper");
        pScriptVariables->dropSweeper = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/DropSweeper");
        pScriptVariables->yawnAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Yawn");
        pScriptVariables->cleaningInterrupted = 0;
        pScriptVariables->currentCleaningPath = 0;
        pScriptVariables->cleaningRepetitions = 0;
        pScriptVariables->cleaningPasses = 0;
        pScriptVariables->idleState = &M05_M05_Poolcleaner_PickUpSweeperState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Poolcleaner_Imports(ScriptState *pSS) {
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->sweeper, sizeof(pScriptVariables->sweeper));
    SF.Input(&pScriptVariables->sweeperRestPosition, sizeof(pScriptVariables->sweeperRestPosition));
    SF.Input(&pScriptVariables->firstCleaningPath, sizeof(pScriptVariables->firstCleaningPath));
    SF.Input(&pScriptVariables->secondCleaningPath, sizeof(pScriptVariables->secondCleaningPath));
    SF.Input(&pScriptVariables->walkToSweeperWaypoint, sizeof(pScriptVariables->walkToSweeperWaypoint));
    SF.Input(&pScriptVariables->yawnWaypoint, sizeof(pScriptVariables->yawnWaypoint));
    SF.Input(&pScriptVariables->dropSweeperPath, sizeof(pScriptVariables->dropSweeperPath));
}

void M05_M05_Poolcleaner_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->cleaningInterrupted = 1;
}

void M05_M05_Poolcleaner_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->cleaningInterrupted = 0;
}

f32 M05_M05_Poolcleaner_CleanPoolState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_CleanPoolState_Variables *pStateVariables;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(u8 *)&pStateVariables->stateFlags = *(u8 *)&pStateVariables->stateFlags & 0xFE;
        pScriptVariables->idleState = &M05_M05_Poolcleaner_CleanPoolState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Poolcleaner_CleanPoolState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_CleanPoolState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(u8 *)&pStateVariables->stateFlags = *(u8 *)&pStateVariables->stateFlags & 0xFE;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

void M05_M05_Poolcleaner_CleanPoolState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Poolcleaner_Variables *pScriptVariables;
    M05_M05_Poolcleaner_CleanPoolState_Variables *pStateVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->cleaningInterrupted = 1;
    if (*(u8 *)&pStateVariables->stateFlags & 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Poolcleaner_LookAtHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Poolcleaner_CleanPoolState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M05_M05_Poolcleaner_CleanPoolState_on_checkinsideenter(pSS, msg, pData);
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
    ScriptStateTransitionFrame stateChange;
} M05_M05_Poolcleaner_CleanPoolState_run_Children;

f32 M05_M05_Poolcleaner_CleanPoolState_run(ScriptState *pSS) {
    typedef struct {
        u8 inheritedVariables[SC_MEMBER_OFFSET(M05_M05_Poolcleaner_Variables, cleanerFlags)];
        u8 cleaningInterrupted : 1;
        s8 cleaningRepetitions;
        s8 cleaningPasses;
        REF firstCleaningPath;
        REF secondCleaningPath;
        REF currentCleaningPath;
        REF alternatePath;
        REF sweeper;
        REF sweeperRestPosition;
        REF dropSweeperPath;
        REF idlePath;
        anim cleanPoolFirst;
        anim cleanPoolSecond;
        anim checkPump;
        anim takeSweeper;
        anim dropSweeper;
        anim yawn;
    } PoolcleanerVariables;
    typedef char CheckPoolcleanerVariableOffsets[(sizeof(void *) != 4 || (SC_MEMBER_OFFSET(PoolcleanerVariables, cleaningRepetitions)) == 0x291 && (SC_MEMBER_OFFSET(PoolcleanerVariables, firstCleaningPath)) == 0x294 && (SC_MEMBER_OFFSET(PoolcleanerVariables, currentCleaningPath)) == 0x29c && (SC_MEMBER_OFFSET(PoolcleanerVariables, sweeper)) == 0x2a4 && (SC_MEMBER_OFFSET(PoolcleanerVariables, dropSweeperPath)) == 0x2ac && (SC_MEMBER_OFFSET(PoolcleanerVariables, cleanPoolFirst)) == 0x2b4 && (SC_MEMBER_OFFSET(PoolcleanerVariables, dropSweeper)) == 0x2bc && sizeof(PoolcleanerVariables) == 0x2c0) ? 1 : -1];
    typedef struct {
        u8 playingCleaningAnimation : 1;
    } PoolcleaningStateVariables;
    enum { LoopAnimation = 1 };
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_CleanPoolState_run_Frame *frame;
    PoolcleanerVariables *pScriptVariables;
    PoolcleaningStateVariables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Poolcleaner_CleanPoolState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee = SF.Alloc(sizeof(M05_M05_Poolcleaner_CleanPoolState_run_Children));
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Poolcleaner_CleanPoolState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->sweeper) != pSS->m_rThis) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Poolcleaner_PickUpSweeperState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        if (pScriptVariables->currentCleaningPath == 0) {
            pScriptVariables->currentCleaningPath = pScriptVariables->firstCleaningPath;
        }
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = pScriptVariables->currentCleaningPath;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *pPathFrame = pFrame->m_pNextVariables;
        frame->pathResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pPathFrame)->result;
        if (pScriptVariables->cleaningInterrupted) {
            ((ScriptStateChangeArguments *)pPathFrame)->target = &M05_M05_Poolcleaner_LookAtHitmanState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        pStateVariables->playingCleaningAnimation = 1;
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
    }
    case 4:
        if (0.5f < ScriptImports.Engine__Random()) {
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip =
                pScriptVariables->cleanPoolFirst;
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 5:;
        } else {
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip =
                pScriptVariables->cleanPoolSecond;
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = LoopAnimation;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 6:;
        }
        pStateVariables->playingCleaningAnimation = 0;
        ++pScriptVariables->cleaningRepetitions;
        if (pScriptVariables->cleaningRepetitions >= 3) {
            ++pScriptVariables->cleaningPasses;
            pScriptVariables->cleaningRepetitions = 0;
            if (pScriptVariables->cleaningPasses >= 3) {
                pScriptVariables->currentCleaningPath = 0;
                pScriptVariables->cleaningPasses = 0;
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Poolcleaner_PutDownSweeperState;
                __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            if (pScriptVariables->currentCleaningPath == pScriptVariables->firstCleaningPath) {
                pScriptVariables->currentCleaningPath = pScriptVariables->secondCleaningPath;
            } else if (pScriptVariables->currentCleaningPath == pScriptVariables->secondCleaningPath) {
                pScriptVariables->currentCleaningPath = pScriptVariables->firstCleaningPath;
            }
        }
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

f32 M05_M05_Poolcleaner_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Poolcleaner_state1_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Poolcleaner_PutDownSweeperState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Poolcleaner_PutDownSweeperState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Poolcleaner_PutDownSweeperState_run_Children;

f32 M05_M05_Poolcleaner_PutDownSweeperState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 itemFlags;
        s8 putDownFrame;
        ScriptArgumentWord pathResult;
        REF placedSweeper;
    } PutDownSweeperFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 followPath : 1, reservedFollowPathFlags : 7;
        uptr path;
        const FUNCTIONCONTROLLER *arrivalCallback;
    } FollowPathArguments;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 reserved[3];
        REF actor;
        REF item;
    } RemoveItemArguments;
    enum { SweeperRemoved = 1,
        LoopAnimation = 1,
        DefaultPutDownFrame = 15 };
    volatile Alllevels_Human_DetachItemFromLeftHand_Frame *pRemoveItem;
    volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *pAnimation;
    LocalVarEntry *pFrame;
    PutDownSweeperFrame *pPutDown;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pPutDown = (PutDownSweeperFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee = SF.Alloc(sizeof(M05_M05_Poolcleaner_PutDownSweeperState_run_Children));
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Poolcleaner_PutDownSweeperState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *pFollowPath = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        pFollowPath->target = pScriptVariables->dropSweeperPath;
        pFollowPath->followUp = NULL;
        pFollowPath->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF owner;

        pPutDown->pathResult = ((volatile FollowPathArguments *)pFrame->m_pNextVariables)->result;
        owner = ScriptImports.Item__Getowner(pScriptVariables->sweeper);
        if (owner == pSS->m_rThis) {
            pPutDown->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(
                owner, pScriptVariables->dropSweeper, eMeta_PUT_DOWN);
            if (((volatile PutDownSweeperFrame *)pPutDown)->putDownFrame == 0) {
                pPutDown->putDownFrame = DefaultPutDownFrame;
            }
            pAnimation = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            pAnimation->clip = pScriptVariables->dropSweeper;
            pAnimation->playbackMode = LoopAnimation;
            pAnimation->from = 0.0f;
            pAnimation->to = ((volatile PutDownSweeperFrame *)pPutDown)->putDownFrame;
            pAnimation->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        case 3:
            pRemoveItem = (volatile Alllevels_Human_DetachItemFromLeftHand_Frame *)pFrame->m_pNextVariables;
            pRemoveItem->actor = pSS->m_rThis;
            pRemoveItem->item = pScriptVariables->sweeper;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_DetachItemFromLeftHand_fc);
            return SC_CONTINUE;
        case 4:
            pPutDown->itemFlags = (pPutDown->itemFlags & ~SweeperRemoved) |
                (((volatile RemoveItemArguments *)pFrame->m_pNextVariables)->resultFlags & SweeperRemoved);
            pPutDown->placedSweeper = pScriptVariables->sweeper;
            ScriptImports.Zgeom__Copyobjectposdir(
                ((volatile PutDownSweeperFrame *)pPutDown)->placedSweeper, pScriptVariables->sweeperRestPosition);
            pAnimation = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            pAnimation->clip = pScriptVariables->dropSweeper;
            pAnimation->playbackMode = LoopAnimation;
            pAnimation->from = ((volatile PutDownSweeperFrame *)pPutDown)->putDownFrame;
            pAnimation->to = -1.0f;
            pAnimation->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    }
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Poolcleaner_YawnState;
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

f32 M05_M05_Poolcleaner_PickUpSweeperState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Poolcleaner_PickUpSweeperState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Poolcleaner_PickUpSweeperState_run_Children;

f32 M05_M05_Poolcleaner_PickUpSweeperState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 pickupResult;
        u8 pad15;
        volatile s16 pickupFrame;
        s32 farApproachResult;
        s32 nearApproachResult;
    } PoolCleanerState4Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } AttachItemArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } AttachItemToLeftHandArgs;

    enum { CallFrameSize = sizeof(M05_M05_Poolcleaner_PickUpSweeperState_run_Children),
        DefaultPickupFrame = 15 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Poolcleaner_Variables *vars = pSS->m_pScriptVariables;
    PoolCleanerState4Frame *frame = (PoolCleanerState4Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Scene__Getdistancebetweenobjects(vars->sweeper, vars->sweeperRestPosition) > 200.0f) {
            volatile ApproachArguments *args;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -40.0f);
            args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->sweeper;
            args->callback = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->dropSweeperPath;
            args->callback = NULL;
            args->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->farApproachResult =
            ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
check_owner:
        if (ScriptImports.Item__Getowner(vars->sweeper) == 0) {
            volatile ScriptAnimationSegmentFrame *seg;
            frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(
                pSS->m_rThis, vars->pickupAnim, eMeta_PICKUP);
            if (frame->pickupFrame == 0) {
                frame->pickupFrame = DefaultPickupFrame;
            }
            seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            seg->clip = vars->pickupAnim;
            seg->mode = ANIMCON_StopMatching;
            seg->from = 0.0f;
            seg->to = frame->pickupFrame;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        } else {
            ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
                &M05_M05_Poolcleaner_YawnState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 8:
            goto loop_continue;
        }
    case 3:
        frame->nearApproachResult =
            ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        goto check_owner;
    case 4: {
        volatile AttachItemArguments *args = (volatile AttachItemArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = vars->sweeper;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        frame->pickupResult.b0 = ((const AttachItemToLeftHandArgs *)pFrame->m_pNextVariables)->result.b0;
        seg->clip = vars->pickupAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->pickupFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        ((volatile ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            &M05_M05_Poolcleaner_CleanPoolState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
loop_continue:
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

f32 M05_M05_Poolcleaner_WalkToSweeperState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Poolcleaner_WalkToSweeperState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Poolcleaner_WalkToSweeperState_run_Children;

f32 M05_M05_Poolcleaner_WalkToSweeperState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_WalkToSweeperState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Poolcleaner_WalkToSweeperState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Poolcleaner_WalkToSweeperState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Poolcleaner_WalkToSweeperState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        args->waypoint = (uptr)pScriptVariables->walkToSweeperWaypoint;
        args->followUp = NULL;
        args->faceWaypoint = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M05_M05_Poolcleaner_PickUpSweeperState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next)->result;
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

f32 M05_M05_Poolcleaner_LookAtHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_LookAtHitmanState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->waitUntil = (f32)(ScriptImports.Engine__Gettime() + 10.0f);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Poolcleaner_LookAtHitmanState_destroy(ScriptState *pSS) {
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

void M05_M05_Poolcleaner_LookAtHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->cleaningInterrupted = 0;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Poolcleaner_CleanPoolState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M05_M05_Poolcleaner_LookAtHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M05_M05_Poolcleaner_LookAtHitmanState_on_checkinsideleave(pSS, msg, pData);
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
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Poolcleaner_LookAtHitmanState_run_Children;

f32 M05_M05_Poolcleaner_LookAtHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 inheritedVariables[SC_MEMBER_OFFSET(M05_M05_Poolcleaner_Variables, cleanerFlags)];
        u8 cleaningInterrupted : 1;
        s8 cleaningRepetitions;
        s8 cleaningPasses;
        REF firstCleaningPath;
        REF secondCleaningPath;
        REF currentCleaningPath;
        REF alternatePath;
        REF sweeper;
        REF sweeperRestPosition;
        REF dropSweeperPath;
        REF idlePath;
        anim cleanPoolFirst;
        anim cleanPoolSecond;
        anim checkPump;
        anim takeSweeper;
        anim dropSweeper;
        anim yawn;
    } PoolcleanerVariables;
    typedef char CheckPoolcleanerVariableOffsets[(sizeof(void *) != 4 || (SC_MEMBER_OFFSET(PoolcleanerVariables, cleaningRepetitions)) == 0x291 && (SC_MEMBER_OFFSET(PoolcleanerVariables, firstCleaningPath)) == 0x294 && (SC_MEMBER_OFFSET(PoolcleanerVariables, currentCleaningPath)) == 0x29c && (SC_MEMBER_OFFSET(PoolcleanerVariables, sweeper)) == 0x2a4 && (SC_MEMBER_OFFSET(PoolcleanerVariables, dropSweeperPath)) == 0x2ac && (SC_MEMBER_OFFSET(PoolcleanerVariables, cleanPoolFirst)) == 0x2b4 && (SC_MEMBER_OFFSET(PoolcleanerVariables, dropSweeper)) == 0x2bc && sizeof(PoolcleanerVariables) == 0x2c0) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimationArguments;
    LocalVarEntry *pFrame;
    PoolcleanerVariables *pScriptVariables;
    M05_M05_Poolcleaner_LookAtHitmanState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee = SF.Alloc(sizeof(M05_M05_Poolcleaner_LookAtHitmanState_run_Children));
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Poolcleaner_LookAtHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile PlayAnimationArguments *)pFrame->m_pNextVariables)->clip =
            Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile PlayAnimationArguments *)pFrame->m_pNextVariables)->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (!(pStateVariables->waitUntil <= ScriptImports.Engine__Gettime())) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 1.0f;
        } else {
        case 8:
            if (pScriptVariables->currentCleaningPath == pScriptVariables->firstCleaningPath) {
                pScriptVariables->currentCleaningPath = pScriptVariables->secondCleaningPath;
            } else if (pScriptVariables->currentCleaningPath == pScriptVariables->secondCleaningPath) {
                pScriptVariables->currentCleaningPath = pScriptVariables->firstCleaningPath;
            }
            pScriptVariables->cleaningPasses++;
            pScriptVariables->cleaningRepetitions = 0;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Poolcleaner_CleanPoolState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M05_M05_Poolcleaner_YawnState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Poolcleaner_YawnState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Poolcleaner_YawnState_run_Children;

f32 M05_M05_Poolcleaner_YawnState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Poolcleaner_YawnState_run_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Poolcleaner_YawnState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Poolcleaner_YawnState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Poolcleaner_YawnState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->yawnWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 5.0f;
    case 4: {
        volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->yawnAnim;
        args->rightHand = 0;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 3.0f;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Poolcleaner_WalkToSweeperState;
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

f32 M05_M05_Poolcleaner_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 owner;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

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
        owner = ScriptImports.Item__Getowner(pScriptVariables->sweeper);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Poolcleaner_ReactToStrangePerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 owner;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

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
        owner = ScriptImports.Item__Getowner(pScriptVariables->sweeper);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToStrangePerception_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToStrangePerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Poolcleaner_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 owner;
    M05_M05_Poolcleaner_Variables *pScriptVariables;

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
        owner = ScriptImports.Item__Getowner(pScriptVariables->sweeper);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Poolcleaner_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M05_M05_Poolcleaner_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M05_M05_Poolcleaner_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M05_M05_Poolcleaner_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Poolcleaner_root_enter_fc);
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

void M05_M05_Poolcleaner_StaticImports(ScriptState *pSS) {
}

void M05_M05_Poolcleaner_Initialize(void) {
}

void M05_M05_Poolcleaner_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Poolcleaner_UnpackStaticResources(ScriptState *pSS) {
}
