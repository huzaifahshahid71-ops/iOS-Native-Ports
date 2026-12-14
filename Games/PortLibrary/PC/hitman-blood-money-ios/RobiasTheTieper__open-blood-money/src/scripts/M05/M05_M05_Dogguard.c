#include "openblood/decompiled.h"
#include "M05_M05_Guard.h"
#include "module-support.h"

#define M05_M05_DOGGUARD_VARIABLES \
    M05_M05_GUARD_VARIABLES \
    union { \
        u32 dogGuardFlags; \
        struct { \
            u8 lookingForDog : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF inspectPoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    attackDog; \
    REF firstWaypoint; \
    REF secondWaypoint; \
    anim coughAnim; \
    anim lookLeftRightAnim; \
    anim smokingAnim; \
    anim yawnAnim;

typedef struct {
    M05_M05_DOGGUARD_VARIABLES
} M05_M05_Dogguard_Variables;
typedef char check_m05_m05_dogguard_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Dogguard_Variables) == 0x318) ? 1 : -1];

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
    s32 relaxSpeechResult;
    s32 callSpeech1Result;
    s32 callSpeech2Result;
    s32 inspectMoveResult;
    f32 speechRoll;
    s32 initialApproachResult;
    s32 dogApproachResult;
} M05_M05_Dogguard_LookForDogState_run_Frame;
typedef char check_m05_m05_dogguard_lookfordogstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dogguard_LookForDogState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstWalkResult;
    s32 secondWalkResult;
} M05_M05_Dogguard_PatrolBetweenWaypointsState_run_Frame;
typedef char check_m05_m05_dogguard_patrolbetweenwaypointsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dogguard_PatrolBetweenWaypointsState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 speechResult;
    s32 runResult;
} M05_M05_Dogguard_RunToDogState_run_Frame;
typedef char check_m05_m05_dogguard_runtodogstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dogguard_RunToDogState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
} M05_M05_Dogguard_OrderDogToAttackState_run_Frame;
typedef char check_m05_m05_dogguard_orderdogtoattackstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Dogguard_OrderDogToAttackState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Guard_StartFrisk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleFriskFailure_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_AfterFriskTurn_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskOk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ShouldDenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpProjectileWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskConfiscate_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWontStandStillWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StoreConfiscatedWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportCorpseVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToDroppedWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_RegisterActor_fc;
extern const STATECONTROLLER M05_M05_Guard_WatchClownState;
extern const FUNCTIONCONTROLLER M05_M05_Guard_root_enter_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_HandleDeath_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_EnterIdle_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_ReactToThreateningPerception_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_SpeakAttackingPain_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_SpeakTrespassWarning_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_SpeakFriskStart_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_ReportDeadBody_fc;
extern const SCRIPTCREATOR __ob_script_M05_M05_Guard;
extern const STATECONTROLLER M05_M05_Guard_root;
void M05_M05_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Dogguard_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dogguard_LookForDogState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dogguard_LookForDogState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Dogguard_LookForDogState_run_fc;
const STATECONTROLLER M05_M05_Dogguard_LookForDogState;
const FUNCTIONCONTROLLER M05_M05_Dogguard_PatrolBetweenWaypointsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dogguard_PatrolBetweenWaypointsState_run_fc;
const STATECONTROLLER M05_M05_Dogguard_PatrolBetweenWaypointsState;
const FUNCTIONCONTROLLER M05_M05_Dogguard_root_run_fc;
const STATECONTROLLER M05_M05_Dogguard_root;
const FUNCTIONCONTROLLER M05_M05_Dogguard_RunToDogState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dogguard_RunToDogState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Dogguard_RunToDogState_run_fc;
const STATECONTROLLER M05_M05_Dogguard_RunToDogState;
const FUNCTIONCONTROLLER M05_M05_Dogguard_OrderDogToAttackState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Dogguard_OrderDogToAttackState_run_fc;
const STATECONTROLLER M05_M05_Dogguard_OrderDogToAttackState;
f32 M05_M05_Dogguard_root_enter(ScriptState *pSS);
f32 M05_M05_Dogguard_LookForDogState_enter(ScriptState *pSS);
f32 M05_M05_Dogguard_LookForDogState_destroy(ScriptState *pSS);
void M05_M05_Dogguard_LookForDogState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Dogguard_LookForDogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Dogguard_LookForDogState_run(ScriptState *pSS);
f32 M05_M05_Dogguard_PatrolBetweenWaypointsState_enter(ScriptState *pSS);
f32 M05_M05_Dogguard_PatrolBetweenWaypointsState_run(ScriptState *pSS);
void M05_M05_Dogguard_Imports(ScriptState *pSS);
void M05_M05_Dogguard_on_m05_lookfordog(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Dogguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Dogguard_root_run(ScriptState *pSS);
void M05_M05_Dogguard_StaticImports(ScriptState *pSS);
void M05_M05_Dogguard_Initialize(void);
f32 M05_M05_Dogguard_RunToDogState_enter(ScriptState *pSS);
f32 M05_M05_Dogguard_RunToDogState_destroy(ScriptState *pSS);
f32 M05_M05_Dogguard_RunToDogState_run(ScriptState *pSS);
f32 M05_M05_Dogguard_OrderDogToAttackState_enter(ScriptState *pSS);
f32 M05_M05_Dogguard_OrderDogToAttackState_run(ScriptState *pSS);
void M05_M05_Dogguard_UnpackResources(ScriptState *pSS);
void M05_M05_Dogguard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Dogguard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M05_M05_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &M05_M05_Guard_ReactToSuspiciousPerception_fc,
    &M05_M05_Guard_ReactToThreateningPerception_fc,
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
    &M05_M05_Guard_HandleDeath_fc,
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
    &M05_M05_Guard_ReportDeadBody_fc,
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
    &M05_M05_Guard_ReactToIntrusion_fc,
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
    &M05_M05_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &M05_M05_Guard_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &M05_M05_Guard_SpeakTrespassWarning_fc,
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
    &M05_M05_Guard_RegisterActor_fc,
};
static const STATECONTROLLER *const M05_M05_Dogguard_virtual_states[] = {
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
    &M05_M05_Guard_WatchClownState,
    &M05_M05_Dogguard_LookForDogState,
    &M05_M05_Dogguard_RunToDogState,
};
const FUNCTIONCONTROLLER M05_M05_Dogguard_root_enter_fc = { M05_M05_Dogguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_LookForDogState_enter_fc = { M05_M05_Dogguard_LookForDogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_LookForDogState_destroy_fc = { M05_M05_Dogguard_LookForDogState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_LookForDogState_run_fc = { M05_M05_Dogguard_LookForDogState_run, sizeof(M05_M05_Dogguard_LookForDogState_run_Frame), SC_LOCALS_SIZE(M05_M05_Dogguard_LookForDogState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_PatrolBetweenWaypointsState_enter_fc = { M05_M05_Dogguard_PatrolBetweenWaypointsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_PatrolBetweenWaypointsState_run_fc = { M05_M05_Dogguard_PatrolBetweenWaypointsState_run, sizeof(M05_M05_Dogguard_PatrolBetweenWaypointsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Dogguard_PatrolBetweenWaypointsState_run_Frame, firstWalkResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_root_run_fc = { M05_M05_Dogguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_RunToDogState_enter_fc = { M05_M05_Dogguard_RunToDogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_RunToDogState_destroy_fc = { M05_M05_Dogguard_RunToDogState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_RunToDogState_run_fc = { M05_M05_Dogguard_RunToDogState_run, sizeof(M05_M05_Dogguard_RunToDogState_run_Frame), SC_LOCALS_SIZE(M05_M05_Dogguard_RunToDogState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_OrderDogToAttackState_enter_fc = { M05_M05_Dogguard_OrderDogToAttackState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Dogguard_OrderDogToAttackState_run_fc = { M05_M05_Dogguard_OrderDogToAttackState_run, sizeof(M05_M05_Dogguard_OrderDogToAttackState_run_Frame), SC_LOCALS_SIZE(M05_M05_Dogguard_OrderDogToAttackState_run_Frame, speechRoll), 0 };
const STATECONTROLLER M05_M05_Dogguard_root = { &M05_M05_Dogguard_root_run_fc, &M05_M05_Dogguard_root_enter_fc, 0, 0, M05_M05_Dogguard_functions, 1, 7, &M05_M05_Guard_root, 0 };
const STATECONTROLLER M05_M05_Dogguard_LookForDogState = { &M05_M05_Dogguard_LookForDogState_run_fc, &M05_M05_Dogguard_LookForDogState_enter_fc, &M05_M05_Dogguard_LookForDogState_destroy_fc, M05_M05_Dogguard_LookForDogState_messages, M05_M05_Dogguard_functions, 2, 7, &M05_M05_Dogguard_root, 0 };
const STATECONTROLLER M05_M05_Dogguard_PatrolBetweenWaypointsState = { &M05_M05_Dogguard_PatrolBetweenWaypointsState_run_fc, &M05_M05_Dogguard_PatrolBetweenWaypointsState_enter_fc, 0, 0, M05_M05_Dogguard_functions, 2, 7, &M05_M05_Dogguard_root, 0 };
const STATECONTROLLER M05_M05_Dogguard_RunToDogState = { &M05_M05_Dogguard_RunToDogState_run_fc, &M05_M05_Dogguard_RunToDogState_enter_fc, &M05_M05_Dogguard_RunToDogState_destroy_fc, 0, M05_M05_Dogguard_functions, 2, 7, &M05_M05_Dogguard_root, 0 };
const STATECONTROLLER M05_M05_Dogguard_OrderDogToAttackState = { &M05_M05_Dogguard_OrderDogToAttackState_run_fc, &M05_M05_Dogguard_OrderDogToAttackState_enter_fc, 0, 0, M05_M05_Dogguard_functions, 2, 7, &M05_M05_Dogguard_root, 0 };
static const SCRIPTIMPORT M05_M05_Dogguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Dogguard_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Dogguard = {
    "M05_M05_Dogguard",
    sizeof(M05_M05_Dogguard_Variables),
    sizeof(M05_M05_Guard_StateVariables),
    &M05_M05_Dogguard_root,
    &__ob_script_M05_M05_Guard,
    M05_M05_Dogguard_virtual_states,
    M05_M05_Dogguard_ProcessMessage,
    M05_M05_Dogguard_Initialize,
    M05_M05_Dogguard_statics,
    M05_M05_Dogguard_Imports,
    M05_M05_Dogguard_StaticImports,
    M05_M05_Dogguard_UnpackResources,
    M05_M05_Dogguard_UnpackStaticResources,
    M05_M05_Dogguard_properties
};

f32 M05_M05_Dogguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Dogguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Guard_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Guard_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->lookingForDog = 0;
        pScriptVariables->smokingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/Smoking");
        pScriptVariables->coughAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Cough");
        pScriptVariables->yawnAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Yawn");
        pScriptVariables->lookLeftRightAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookLeftRight");
        pScriptVariables->idleState = &M05_M05_Dogguard_PatrolBetweenWaypointsState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dogguard_LookForDogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Dogguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookingForDog = 0;
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M05_M05_Dogguard_PatrolBetweenWaypointsState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dogguard_LookForDogState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Dogguard_LookForDogState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    enum { VISIBLE_InUnallowedZone = 0x8000000 };
    const ObjectVisibleMessage *visibility = pData;
    ScriptStateTransitionFrame *change = SF.Alloc(sizeof(*change));

    if (change == NULL) {
        ZDebugBreak();
    }
    if (visibility->visible == Alllevels_Perceptionconverter_savedHitman) {
        if (visibility->flags & VISIBLE_InUnallowedZone) {
            change->target = &M05_M05_Dogguard_OrderDogToAttackState;
            __ob_rt_call_state(pSS, &change->header, 3, &__ob_rt_change_state);
        } else {
            change->target = &M05_M05_Dogguard_RunToDogState;
            __ob_rt_call_state(pSS, &change->header, 4, &__ob_rt_change_state);
        }
    }
    SF.Free(change);
}

void M05_M05_Dogguard_LookForDogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M05_M05_Dogguard_LookForDogState_on_objectvisible(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame Alllevels_Basefunc_PlayScriptUbAnimation;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Dogguard_LookForDogState_run_Children;

f32 M05_M05_Dogguard_LookForDogState_run(ScriptState *pSS) {
    typedef enum { ScriptReferenceNone = 0 } ScriptReference;
    typedef struct {
        u8 beforeInspectPoint[SC_MEMBER_OFFSET(M05_M05_Dogguard_Variables, inspectPoint)];
        REF inspectPoint;
        ScriptReference dogRef;
    } DogGuardVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 faceResult;
        u8 pad15[3];
        volatile s32 relaxSpeechResult;
        s32 callSpeech1Result;
        volatile s32 callSpeech2Result;
        volatile s32 inspectMoveResult;
        volatile f32 speechRoll;
        volatile s32 initialApproachResult;
        s32 dogApproachResult;
    } DogGuardState1Frame;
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
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 pad15;
        anim clip;
    } UpperBodyArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef char check_dogguard_state1_layout[(sizeof(void *) != 4 || (sizeof(DogGuardVariables) == 0x308 && sizeof(DogGuardState1Frame) == 0x34 && sizeof(ApproachArguments) == 0x24 && sizeof(SpeechArguments) == 0x1C && sizeof(UpperBodyArguments) == 0x18 && sizeof(TurnToArguments) == 0x20)) ? 1 : -1];

    enum { CallFrameSize = sizeof(M05_M05_Dogguard_LookForDogState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const DogGuardVariables *vars = pSS->m_pScriptVariables;
    DogGuardState1Frame *frame = (DogGuardState1Frame *)pFrame;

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
    case 1: {
        volatile ApproachArguments *args;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
        args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->dogRef;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->initialApproachResult =
            ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        frame->speechRoll = 2.0f * ScriptImports.Engine__Random();
        if (frame->speechRoll < 1.0f) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/GuardToDog/M05_GTD_02FBIOut";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        } else {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/GuardToDog/M05_GTD_05FBIOut";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 3:
        frame->callSpeech1Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
look_around:
        {
            volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
            args->mirror = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
            return SC_CONTINUE;
        }
    case 4:
        frame->callSpeech2Result = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        goto look_around;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 2.0f;
    case 6: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->inspectPoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile ApproachArguments *args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        frame->inspectMoveResult = args->moveResult;
        args->target = ((const volatile DogGuardVariables *)vars)->dogRef;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 8:
        frame->dogApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->dogRef;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 9:
        frame->faceResult.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/GuardToDog/M05_GTD_03FBIOut";
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 10:
        frame->relaxSpeechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand((REF)((const volatile DogGuardVariables *)vars)->dogRef,
            MSG_m05_guardorderdogrelax, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
    case 11:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Dogguard_PatrolBetweenWaypointsState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M05_M05_Dogguard_PatrolBetweenWaypointsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Dogguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Dogguard_PatrolBetweenWaypointsState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dogguard_PatrolBetweenWaypointsState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 firstWalkResult;
        s32 secondWalkResult;
    } PatrolFrame;
    typedef char check_patrol_frame[(sizeof(void *) != 4 || sizeof(PatrolFrame) == 0x1C) ? 1 : -1];
    LocalVarEntry *pFrame;
    const M05_M05_Dogguard_Variables *pScriptVariables;
    M05_M05_Dogguard_PatrolBetweenWaypointsState_run_Frame *frame;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    frame = (M05_M05_Dogguard_PatrolBetweenWaypointsState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        REF waypoint = pScriptVariables->firstWaypoint;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
            args->waypoint = waypoint;
            args->followUp = NULL;
            args->faceWaypoint = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF waypoint;

        frame->firstWalkResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        waypoint = pScriptVariables->secondWaypoint;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
            args->waypoint = waypoint;
            args->followUp = NULL;
            args->faceWaypoint = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((volatile PatrolFrame *)pFrame)->secondWalkResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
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

void M05_M05_Dogguard_Imports(ScriptState *pSS) {
    M05_M05_Dogguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M05_M05_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->firstWaypoint, sizeof(pScriptVariables->firstWaypoint));
    SF.Input(&pScriptVariables->secondWaypoint, sizeof(pScriptVariables->secondWaypoint));
    SF.Input(&pScriptVariables->inspectPoint, sizeof(pScriptVariables->inspectPoint));
    SF.Input(&pScriptVariables->attackDog, sizeof(pScriptVariables->attackDog));
}

void M05_M05_Dogguard_on_m05_lookfordog(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Dogguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->lookingForDog = 1;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Dogguard_LookForDogState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Dogguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m05_lookfordog:
        M05_M05_Dogguard_on_m05_lookfordog(pSS, msg, pData);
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

f32 M05_M05_Dogguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Dogguard_root_enter_fc);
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

void M05_M05_Dogguard_StaticImports(ScriptState *pSS) {
}

void M05_M05_Dogguard_Initialize(void) {
}

f32 M05_M05_Dogguard_RunToDogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Dogguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Dogguard_PatrolBetweenWaypointsState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dogguard_RunToDogState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Dogguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand((REF)pScriptVariables->attackDog, MSG_m05_guardorderdogrelax, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Dogguard_RunToDogState_run_Children;

f32 M05_M05_Dogguard_RunToDogState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Dogguard_RunToDogState_run_Frame *frame;
    volatile M05_M05_Dogguard_RunToDogState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    M05_M05_Dogguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Dogguard_RunToDogState_run_Frame *)pFrame;
    vframe = (volatile M05_M05_Dogguard_RunToDogState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Dogguard_RunToDogState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Dogguard_RunToDogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -150.0f);
        {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)pScriptVariables->attackDog;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))pScriptVariables->attackDog;
        ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte = ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte & 0xFE;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)next->frameFlags & 1);
        ((Alllevels_Human_PlaySpeechLine_Frame *)next)->line = "/M05/Oneliners/GuardToDog/M05_GTD_03FBIOut";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 4:
        next3 = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next3)->target = &M05_M05_Dogguard_PatrolBetweenWaypointsState;
        frame->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next3)->result;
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

f32 M05_M05_Dogguard_OrderDogToAttackState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Dogguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Dogguard_OrderDogToAttackState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Dogguard_OrderDogToAttackState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 speechRoll;
    } DogGuardState4Frame;
    typedef struct {
        LocalVarEntry header;
        REF source;
        ePerceptionInfo info;
        eInterestlevel level;
        ePerceptionType type;
    } AlertArguments;

    enum { CallFrameSize = sizeof(ScriptSendPerceptionFrame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Dogguard_Variables *vars = pSS->m_pScriptVariables;
    DogGuardState4Frame *frame = (DogGuardState4Frame *)pFrame;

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
        SF.SendScriptCommand((REF)vars->attackDog, MSG_m05_guardorderdogattack, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        volatile AlertArguments *args;
        frame->speechRoll = ScriptImports.Engine__Random() * 3.0f;
        if (frame->speechRoll < 2.0f) {
            if (frame->speechRoll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M05/Oneliners/GuardToDog/M05_GTD_01FBIOut");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M05/Oneliners/GuardToDog/M05_GTD_04FBIOut");
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M05/Oneliners/GuardToDog/M05_GTD_06FBIOut");
        }
        args = (volatile AlertArguments *)pFrame->m_pNextVariables;
        args->type = ePerceptionType_HitmanVisible;
        args->level = eInterestlevel_Threatening;
        args->source = Alllevels_Perceptionconverter_savedHitman;
        args->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 3, &SendPerception_fc);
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

void M05_M05_Dogguard_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Dogguard_UnpackStaticResources(ScriptState *pSS) {
}
