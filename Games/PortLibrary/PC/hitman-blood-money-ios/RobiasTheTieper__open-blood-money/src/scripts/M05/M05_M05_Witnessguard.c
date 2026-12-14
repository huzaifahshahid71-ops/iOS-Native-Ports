#include "openblood/decompiled.h"
#include "M05_M05_Guard.h"
#include "module-support.h"

#define M05_M05_WITNESSGUARD_VARIABLES \
    M05_M05_GUARD_VARIABLES \
    union { \
        s32 witnessGuardFlags; \
        struct { \
            u8 relaxPending : 1; \
            u8 followingWitness : 1; \
            u8 upperBodyHoldDisabled : 1; \
            u8 utilityBoxBreakSeen : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 lookAt; \
    REF post; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state9Waypoint; \
    REF importedRef30C; \
    REF utilityBox; \
    REF watchTarget; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    returnToPostWaypoint; \
    ScriptReference patrolStart; \
    REF repairReceiver; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state1Waypoint; \
    REF repairPosition; \
    REF externalWaypointList; \
    anim sitDownFrontAnim; \
    u8 unknown332[2];

typedef struct {
    M05_M05_WITNESSGUARD_VARIABLES
} M05_M05_Witnessguard_Variables;
typedef char check_m05_m05_witnessguard_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_Variables) == 0x334) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M05_M05_Witnessguard_WalkAndScratchHeadState_run_Frame;
typedef char check_m05_m05_witnessguard_walkandscratchheadstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_WalkAndScratchHeadState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
} M05_M05_Witnessguard_FollowWitnessState_run_Frame;
typedef char check_m05_m05_witnessguard_followwitnessstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_FollowWitnessState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 followResult;
    v3 selfPosition;
    s32 directionX;
    u32 directionY;
    s32 directionZ;
    u32 repairReceiver;
    v3 repairReceiverPosition;
} M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Frame;
typedef char check_m05_m05_witnessguard_runafterwitnessarmedstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M05_M05_Witnessguard_GuardPostState_run_Frame;
typedef char check_m05_m05_witnessguard_guardpoststate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_GuardPostState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 controller;
} M05_M05_Witnessguard_FollowWaypointListState_enter_Frame;
typedef char check_m05_m05_witnessguard_followwaypointliststate_enter_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_FollowWaypointListState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 result2;
} M05_M05_Witnessguard_WalkAndLookAroundState_run_Frame;
typedef char check_m05_m05_witnessguard_walkandlookaroundstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_WalkAndLookAroundState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M05_M05_Witnessguard_ReturnToPostState_run_Frame;
typedef char check_m05_m05_witnessguard_returntopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_ReturnToPostState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 patrolEndResult;
    s32 patrolStartResult;
} M05_M05_Witnessguard_RepairUtilityBoxState_run_Frame;
typedef char check_m05_m05_witnessguard_repairutilityboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_RepairUtilityBoxState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M05_M05_Witnessguard_WalkToUseObjectState_run_Frame;
typedef char check_m05_m05_witnessguard_walktouseobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Witnessguard_WalkToUseObjectState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_DrawWeapon_fc;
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
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkAndScratchHeadState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkAndScratchHeadState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_WalkAndScratchHeadState;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_FollowWitnessState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_FollowWitnessState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_FollowWitnessState;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_RunAfterWitnessArmedState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_RunAfterWitnessArmedState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_RunAfterWitnessArmedState;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_GuardPostState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_GuardPostState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_GuardPostState;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_FollowWaypointListState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_FollowWaypointListState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_FollowWaypointListState;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkAndLookAroundState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkAndLookAroundState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_WalkAndLookAroundState;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_OnStandUp_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_ReturnToPostState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_ReturnToPostState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_ReturnToPostState;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_root_run_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_RepairUtilityBoxState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_RepairUtilityBoxState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_RepairUtilityBoxState;
const STATECONTROLLER M05_M05_Witnessguard_root;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkToUseObjectState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkToUseObjectState_run_fc;
const STATECONTROLLER M05_M05_Witnessguard_WalkToUseObjectState;
const FUNCTIONCONTROLLER M05_M05_Witnessguard_StartHuntingTarget_fc;
f32 M05_M05_Witnessguard_WalkAndScratchHeadState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_WalkAndScratchHeadState_run(ScriptState *pSS);
f32 M05_M05_Witnessguard_root_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_FollowWitnessState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_FollowWitnessState_run(ScriptState *pSS);
f32 M05_M05_Witnessguard_RunAfterWitnessArmedState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_RunAfterWitnessArmedState_run(ScriptState *pSS);
f32 M05_M05_Witnessguard_GuardPostState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_GuardPostState_run(ScriptState *pSS);
void M05_M05_Witnessguard_Imports(ScriptState *pSS);
f32 M05_M05_Witnessguard_FollowWaypointListState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_FollowWaypointListState_run(ScriptState *pSS);
f32 M05_M05_Witnessguard_WalkAndLookAroundState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_WalkAndLookAroundState_run(ScriptState *pSS);
void M05_M05_Witnessguard_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witnessguard_on_m05_followwitness(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witnessguard_on_m05_stopfollowdownstairs(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witnessguard_on_m05_stopfollowupstairs(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Witnessguard_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Witnessguard_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M05_M05_Witnessguard_OnStandUp(ScriptState *pSS);
void M05_M05_Witnessguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Witnessguard_ReturnToPostState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_ReturnToPostState_run(ScriptState *pSS);
f32 M05_M05_Witnessguard_root_run(ScriptState *pSS);
f32 M05_M05_Witnessguard_RepairUtilityBoxState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_RepairUtilityBoxState_run(ScriptState *pSS);
void M05_M05_Witnessguard_StaticImports(ScriptState *pSS);
void M05_M05_Witnessguard_Initialize(void);
f32 M05_M05_Witnessguard_PlaySeatedAnimation(ScriptState *pSS);
f32 M05_M05_Witnessguard_WalkToUseObjectState_enter(ScriptState *pSS);
f32 M05_M05_Witnessguard_WalkToUseObjectState_run(ScriptState *pSS);
f32 M05_M05_Witnessguard_StartHuntingTarget(ScriptState *pSS);
void M05_M05_Witnessguard_UnpackResources(ScriptState *pSS);
void M05_M05_Witnessguard_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Witnessguard_functions[] = {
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
    &M05_M05_Witnessguard_StartHuntingTarget_fc,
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
    &M05_M05_Witnessguard_PlaySeatedAnimation_fc,
    &M05_M05_Witnessguard_DisableUpperBodyHoldAnimations_fc,
    &M05_M05_Witnessguard_OnStandUp_fc,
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
static const STATECONTROLLER *const M05_M05_Witnessguard_virtual_states[] = {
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
    &M05_M05_Witnessguard_ReturnToPostState,
    &M05_M05_Witnessguard_RunAfterWitnessArmedState,
    &M05_M05_Witnessguard_WalkAndScratchHeadState,
    &M05_M05_Witnessguard_FollowWaypointListState,
};
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkAndScratchHeadState_enter_fc = { M05_M05_Witnessguard_WalkAndScratchHeadState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkAndScratchHeadState_run_fc = { M05_M05_Witnessguard_WalkAndScratchHeadState_run, sizeof(M05_M05_Witnessguard_WalkAndScratchHeadState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_WalkAndScratchHeadState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_root_enter_fc = { M05_M05_Witnessguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_FollowWitnessState_enter_fc = { M05_M05_Witnessguard_FollowWitnessState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_FollowWitnessState_run_fc = { M05_M05_Witnessguard_FollowWitnessState_run, sizeof(M05_M05_Witnessguard_FollowWitnessState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_FollowWitnessState_run_Frame, followResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_RunAfterWitnessArmedState_enter_fc = { M05_M05_Witnessguard_RunAfterWitnessArmedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_RunAfterWitnessArmedState_run_fc = { M05_M05_Witnessguard_RunAfterWitnessArmedState_run, sizeof(M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_GuardPostState_enter_fc = { M05_M05_Witnessguard_GuardPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_GuardPostState_run_fc = { M05_M05_Witnessguard_GuardPostState_run, sizeof(M05_M05_Witnessguard_GuardPostState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_GuardPostState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_FollowWaypointListState_enter_fc = { M05_M05_Witnessguard_FollowWaypointListState_enter, sizeof(M05_M05_Witnessguard_FollowWaypointListState_enter_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_FollowWaypointListState_enter_Frame, controller), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_FollowWaypointListState_run_fc = { M05_M05_Witnessguard_FollowWaypointListState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkAndLookAroundState_enter_fc = { M05_M05_Witnessguard_WalkAndLookAroundState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkAndLookAroundState_run_fc = { M05_M05_Witnessguard_WalkAndLookAroundState_run, sizeof(M05_M05_Witnessguard_WalkAndLookAroundState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_WalkAndLookAroundState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_DisableUpperBodyHoldAnimations_fc = { M05_M05_Witnessguard_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_OnStandUp_fc = { M05_M05_Witnessguard_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_ReturnToPostState_enter_fc = { M05_M05_Witnessguard_ReturnToPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_ReturnToPostState_run_fc = { M05_M05_Witnessguard_ReturnToPostState_run, sizeof(M05_M05_Witnessguard_ReturnToPostState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_ReturnToPostState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_root_run_fc = { M05_M05_Witnessguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_RepairUtilityBoxState_enter_fc = { M05_M05_Witnessguard_RepairUtilityBoxState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_RepairUtilityBoxState_run_fc = { M05_M05_Witnessguard_RepairUtilityBoxState_run, sizeof(M05_M05_Witnessguard_RepairUtilityBoxState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_RepairUtilityBoxState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_PlaySeatedAnimation_fc = { M05_M05_Witnessguard_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkToUseObjectState_enter_fc = { M05_M05_Witnessguard_WalkToUseObjectState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_WalkToUseObjectState_run_fc = { M05_M05_Witnessguard_WalkToUseObjectState_run, sizeof(M05_M05_Witnessguard_WalkToUseObjectState_run_Frame), SC_LOCALS_SIZE(M05_M05_Witnessguard_WalkToUseObjectState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M05_M05_Witnessguard_StartHuntingTarget_fc = { M05_M05_Witnessguard_StartHuntingTarget, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Witnessguard_root = { &M05_M05_Witnessguard_root_run_fc, &M05_M05_Witnessguard_root_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 1, 7, &M05_M05_Guard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_WalkAndScratchHeadState = { &M05_M05_Witnessguard_WalkAndScratchHeadState_run_fc, &M05_M05_Witnessguard_WalkAndScratchHeadState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_FollowWitnessState = { &M05_M05_Witnessguard_FollowWitnessState_run_fc, &M05_M05_Witnessguard_FollowWitnessState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_RunAfterWitnessArmedState = { &M05_M05_Witnessguard_RunAfterWitnessArmedState_run_fc, &M05_M05_Witnessguard_RunAfterWitnessArmedState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_GuardPostState = { &M05_M05_Witnessguard_GuardPostState_run_fc, &M05_M05_Witnessguard_GuardPostState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_FollowWaypointListState = { &M05_M05_Witnessguard_FollowWaypointListState_run_fc, &M05_M05_Witnessguard_FollowWaypointListState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_WalkAndLookAroundState = { &M05_M05_Witnessguard_WalkAndLookAroundState_run_fc, &M05_M05_Witnessguard_WalkAndLookAroundState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_ReturnToPostState = { &M05_M05_Witnessguard_ReturnToPostState_run_fc, &M05_M05_Witnessguard_ReturnToPostState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_RepairUtilityBoxState = { &M05_M05_Witnessguard_RepairUtilityBoxState_run_fc, &M05_M05_Witnessguard_RepairUtilityBoxState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
const STATECONTROLLER M05_M05_Witnessguard_WalkToUseObjectState = { &M05_M05_Witnessguard_WalkToUseObjectState_run_fc, &M05_M05_Witnessguard_WalkToUseObjectState_enter_fc, 0, 0, M05_M05_Witnessguard_functions, 2, 7, &M05_M05_Witnessguard_root, 0 };
static const SCRIPTIMPORT M05_M05_Witnessguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Witnessguard_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Witnessguard = {
    "M05_M05_Witnessguard",
    sizeof(M05_M05_Witnessguard_Variables),
    sizeof(M05_M05_Guard_StateVariables),
    &M05_M05_Witnessguard_root,
    &__ob_script_M05_M05_Guard,
    M05_M05_Witnessguard_virtual_states,
    M05_M05_Witnessguard_ProcessMessage,
    M05_M05_Witnessguard_Initialize,
    M05_M05_Witnessguard_statics,
    M05_M05_Witnessguard_Imports,
    M05_M05_Witnessguard_StaticImports,
    M05_M05_Witnessguard_UnpackResources,
    M05_M05_Witnessguard_UnpackStaticResources,
    M05_M05_Witnessguard_properties
};

f32 M05_M05_Witnessguard_WalkAndScratchHeadState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnessguard_WalkAndScratchHeadState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_WalkAndScratchHeadState_run_Children;

f32 M05_M05_Witnessguard_WalkAndScratchHeadState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Witnessguard_WalkAndScratchHeadState_run_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Witnessguard_WalkAndScratchHeadState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnessguard_WalkAndScratchHeadState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_WalkAndScratchHeadState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state1Waypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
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
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        args->rightHand = 0;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 5: {
        volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
        args->rightHand = 0;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnessguard_WalkAndLookAroundState;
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

f32 M05_M05_Witnessguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witnessguard_Variables *pScriptVariables;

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
        pScriptVariables->followingWitness = 0;
        pScriptVariables->upperBodyHoldDisabled = 0;
        pScriptVariables->utilityBoxBreakSeen = 0;
        pScriptVariables->relaxPending = 1;
        pScriptVariables->sitDownFrontAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitDownFront");
        pScriptVariables->idleState = &M05_M05_Witnessguard_GuardPostState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnessguard_FollowWitnessState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnessguard_FollowWitnessState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_FollowWitnessState_run_Children;

f32 M05_M05_Witnessguard_FollowWitnessState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Witnessguard_FollowWitnessState_run_Frame *vframe;
    Alllevels_Basefunc_FollowObjectWalking_Frame *next;
    LocalVarEntry *child;
    sptr idleState;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Witnessguard_FollowWitnessState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnessguard_FollowWitnessState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_FollowWitnessState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 6:
        if (pScriptVariables->witnessGuardFlags & 2) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            next = (Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables;
            {
                Alllevels_Basefunc_FollowObjectWalking_Frame *args = (Alllevels_Basefunc_FollowObjectWalking_Frame *)next;
                args->stopDistance = -150.0f;
                args->target = pScriptVariables->repairReceiver;
            }
            *(SC_POINTER_SLOT(s32) *)&next->followUp = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        } else {
        case 7:
            idleState = ((sptr)pScriptVariables->idleState);
            if (idleState != 0) {
                *(volatile sptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState;
                __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 8:
        default:
            pFrame->m_lFunctionIndex = 1;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
        }
        return 0.0f;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        vframe->followResult = ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
        return 1.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M05_M05_Witnessguard_RunAfterWitnessArmedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Strange;
        pScriptVariables->idleState = &M05_M05_Witnessguard_RunAfterWitnessArmedState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Children;

f32 M05_M05_Witnessguard_RunAfterWitnessArmedState_run(ScriptState *pSS) {
    LocalVarEntry *directionToReceiver;
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Frame *frame;
    volatile M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Frame *vframe;
    LocalVarEntry *next;
    volatile Alllevels_Human_DrawWeapon_Frame *next2;
    Alllevels_Human_TurnToFaceDirection_Frame *next3;
    Alllevels_Basefunc_FollowObjectRunning_Frame *next4;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    v3 *repairReceiverPosition;
    v3 *selfPosition;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Frame *)pFrame;
    vframe = (volatile M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_RunAfterWitnessArmedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables;
        next2->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 13:
check_witness_response:
        if (pScriptVariables->witnessGuardFlags & 2) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            next4 = (Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables;
            *(volatile u32 *)&next4->target = pScriptVariables->repairReceiver;
            *(volatile f32 *)&next4->stopDistance = -250.0f;
            *(volatile SC_POINTER_SLOT(s32) *)&next4->followUp = 0;
            ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->angleTol = 20.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        } else {
        case 14:
            nextState = pScriptVariables->idleState;
            if (nextState != NULL) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
                __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 15:
        default:
            pFrame->m_lFunctionIndex = 1;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
        }
        return 0.0f;
    case 6:
        selfPosition = &frame->selfPosition;
        repairReceiverPosition = &frame->repairReceiverPosition;
        directionToReceiver = (LocalVarEntry *)&frame->directionX;
        frame->followResult = ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zgeom__Getposition(selfPosition, pSS->m_rThis);
        frame->repairReceiver = pScriptVariables->repairReceiver;
        ScriptImports.Zgeom__Getposition(repairReceiverPosition, vframe->repairReceiver);
        ScriptImports.Math__Vsub((v3 *)directionToReceiver, selfPosition, repairReceiverPosition);
        ScriptImports.Math__Vnorm((v3 *)directionToReceiver);
        ScriptImports.Math__Vneg((v3 *)directionToReceiver);
        next3 = (Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next3->direction.x = vframe->directionX;
        *(volatile u32 *)&next3->direction.y = vframe->directionY;
        *(volatile s32 *)&next3->direction.z = vframe->directionZ;
        ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next3)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next3)->quickTurnByte & 0xFE;
        ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 7:
        next = pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | (((Alllevels_Human_TurnToFaceDirection_Frame *)next)->frameFlags & 1);
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 8:
    case 9:
    case 10:
    case 12:
        if (!(300.0f <= ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->repairReceiver))) {
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        case 11:
            pFrame->m_lFunctionIndex = 12;
            return 1.0f;
        } else {
            goto check_witness_response;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M05_M05_Witnessguard_GuardPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnessguard_GuardPostState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_GuardPostState_run_Children;

f32 M05_M05_Witnessguard_GuardPostState_run(ScriptState *pSS) {
    enum { InPosition = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M05_M05_Witnessguard_GuardPostState_run_Frame *vframe = (volatile M05_M05_Witnessguard_GuardPostState_run_Frame *)pFrame;
    const M05_M05_Witnessguard_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M05_M05_Witnessguard_GuardPostState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_GuardPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!(variables->witnessGuardFlags & InPosition)) {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;

            arguments->waypoint = variables->post;
            arguments->followUp = NULL;
            arguments->faceWaypoint = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        case 2:
            vframe->approachResult =
                ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        }
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnessguard_ReturnToPostState;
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

void M05_M05_Witnessguard_Imports(ScriptState *pSS) {
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M05_M05_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef30C, sizeof(pScriptVariables->importedRef30C));
    SF.Input(&pScriptVariables->post, sizeof(pScriptVariables->post));
    SF.Input(&pScriptVariables->externalWaypointList, sizeof(pScriptVariables->externalWaypointList));
    SF.Input(&pScriptVariables->repairPosition, sizeof(pScriptVariables->repairPosition));
    SF.Input(&pScriptVariables->state9Waypoint, sizeof(pScriptVariables->state9Waypoint));
    SF.Input(&pScriptVariables->state1Waypoint, sizeof(pScriptVariables->state1Waypoint));
    SF.Input(&pScriptVariables->utilityBox, sizeof(pScriptVariables->utilityBox));
    SF.Input(&pScriptVariables->repairReceiver, sizeof(pScriptVariables->repairReceiver));
    SF.Input(&pScriptVariables->watchTarget, sizeof(pScriptVariables->watchTarget));
    SF.Input(&pScriptVariables->returnToPostWaypoint, sizeof(pScriptVariables->returnToPostWaypoint));
    SF.Input(&pScriptVariables->patrolStart, sizeof(pScriptVariables->patrolStart));
    SF.Input(&pScriptVariables->lookAt, sizeof(pScriptVariables->lookAt));
}

f32 M05_M05_Witnessguard_FollowWaypointListState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_FollowWaypointListState_enter_Frame *frame;
    const volatile M05_M05_Witnessguard_FollowWaypointListState_enter_Frame *vframe;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Witnessguard_FollowWaypointListState_enter_Frame *)pFrame;
    vframe = (const volatile M05_M05_Witnessguard_FollowWaypointListState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        ScriptImports.Pathfollower__Setexternalwaypointlist(vframe->controller, pScriptVariables->externalWaypointList);
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnessguard_FollowWaypointListState_run(ScriptState *pSS) {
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

f32 M05_M05_Witnessguard_WalkAndLookAroundState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnessguard_WalkAndLookAroundState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M05_M05_Witnessguard_WalkAndLookAroundState_run_Children;

f32 M05_M05_Witnessguard_WalkAndLookAroundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_WalkAndLookAroundState_run_Frame *frame;
    LocalVarEntry *child;
    sptr waypointTarget;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Witnessguard_WalkAndLookAroundState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnessguard_WalkAndLookAroundState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_WalkAndLookAroundState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = ((sptr)pScriptVariables->state9Waypoint);
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->result = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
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
    case 4:
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror = *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 5:
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror = *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 6:
        waypointTarget = pScriptVariables->post;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile SC_POINTER_SLOT(s32) *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = 0;
        *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user = *(volatile u8 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 7:
        frame->result2 = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 5.0f;
    case 9:
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror = *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 10:
        *(volatile u16 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
        *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror = *(volatile u8 *)&((Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables)->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 11:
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

void M05_M05_Witnessguard_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame *callFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartEventCameraWithPosition_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->utilityBoxBreakSeen = 1;
    {
        volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)callFrame;
        vargs->subject = pScriptVariables->watchTarget;
        vargs->lookAt = pScriptVariables->lookAt;
        vargs->priority = 2;
        vargs->duration = 10.0f;
        vargs->position = eEventCameraPosition_DefaultPosition;
    }
    __ob_rt_call_any(pSS, &callFrame->header, 0xC, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
    SF.Free(callFrame);
}

void M05_M05_Witnessguard_on_m05_followwitness(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Witnessguard_Variables *variables = pSS->m_pScriptVariables;
    const u8 *followClosely = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    variables->followingWitness = 1;
    if (*followClosely) {
        if (variables->perception.level < eInterestlevel_Dangerous) {
            transition->target = &M05_M05_Witnessguard_RunAfterWitnessArmedState;
            __ob_rt_call_state(pSS, &transition->header, 0xD, &__ob_rt_change_state);
        }
    } else if (variables->perception.level == eInterestlevel_Neutral) {
        transition->target = &M05_M05_Witnessguard_FollowWitnessState;
        __ob_rt_call_state(pSS, &transition->header, 0xE, &__ob_rt_change_state);
    }
    SF.Free(transition);
}

void M05_M05_Witnessguard_on_m05_stopfollowdownstairs(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->idleState = &M05_M05_Witnessguard_GuardPostState;
    pScriptVariables->followingWitness = 0;
}

void M05_M05_Witnessguard_on_m05_stopfollowupstairs(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->idleState = &M05_M05_Witnessguard_WalkToUseObjectState;
    pScriptVariables->followingWitness = 0;
}

void M05_M05_Witnessguard_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->utilityBoxBreakSeen = 0;
}

f32 M05_M05_Witnessguard_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->upperBodyHoldDisabled = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnessguard_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witnessguard_Variables *pScriptVariables;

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
        pScriptVariables->relaxPending = 1;
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->upperBodyHoldDisabled = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Witnessguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_utilboxrepaired:
        M05_M05_Witnessguard_on_utilboxrepaired(pSS, msg, pData);
        return;
    case MSG_breakutilbox:
        M05_M05_Witnessguard_on_breakutilbox(pSS, msg, pData);
        return;
    case MSG_m05_followwitness:
        M05_M05_Witnessguard_on_m05_followwitness(pSS, msg, pData);
        return;
    case MSG_m05_stopfollowupstairs:
        M05_M05_Witnessguard_on_m05_stopfollowupstairs(pSS, msg, pData);
        return;
    case MSG_m05_stopfollowdownstairs:
        M05_M05_Witnessguard_on_m05_stopfollowdownstairs(pSS, msg, pData);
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

f32 M05_M05_Witnessguard_ReturnToPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnessguard_ReturnToPostState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_ReturnToPostState_run_Children;

f32 M05_M05_Witnessguard_ReturnToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_ReturnToPostState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Witnessguard_ReturnToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnessguard_ReturnToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_ReturnToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->returnToPostWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M05_M05_Witnessguard_GuardPostState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M05_M05_Witnessguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Witnessguard_root_enter_fc);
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

f32 M05_M05_Witnessguard_RepairUtilityBoxState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnessguard_RepairUtilityBoxState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_RepairUtilityBoxState_run_Children;

f32 M05_M05_Witnessguard_RepairUtilityBoxState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 waitForHolster : 1;
    } HolsterArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } WalkArguments;
    typedef char check_walk_arguments[(sizeof(void *) != 4 || sizeof(WalkArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimationArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 padding[3];
        s32 approachResult;
        s32 patrolEndResult;
        s32 patrolStartResult;
    } RepairFrame;
    enum { TurnToWaypointSlot = 50,
        UtilityBoxBroken = 1 << 3,
        LoopAnimation = 1 };
    u16 frameSize = sizeof(M05_M05_Witnessguard_RepairUtilityBoxState_run_Children);
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    volatile RepairFrame *vframe = (volatile RepairFrame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *pCallee;
        u16 turnSize = SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot)->m_lInputSize;
        if (frameSize < turnSize) {
            frameSize = turnSize;
        }
        pCallee = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = pCallee;
        if (pCallee == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((volatile HolsterArguments *)pFrame->m_pNextVariables)->waitForHolster = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 2: {
        REF repairPosition = pScriptVariables->repairPosition;
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->target = repairPosition;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *pCallee = pFrame->m_pNextVariables;
        vframe->approachResult = ((WalkArguments *)pCallee)->result;
        {
            volatile TurnArguments *vargs = (volatile TurnArguments *)pCallee;
            vargs->waypoint = pScriptVariables->repairPosition;
            vargs->quickTurn = 0;
        }
        ((TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot));
        return SC_CONTINUE;
    }
    case 4:
        vframe->turned = ((TurnArguments *)pFrame->m_pNextVariables)->turned;
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 150.0f) {
            {
                volatile ScriptPerceptionArguments *args = (volatile ScriptPerceptionArguments *)pFrame->m_pNextVariables;
                args->type = ePerceptionType_DenyHitmanAccess;
                args->level = eInterestlevel_Suspicious;
                args->source = Alllevels_Perceptionconverter_savedHitman;
                args->info = ePerceptionInfo_NONE;
            }
            __ob_rt_call(pSS, pFrame, 5, &SendPerception_fc);
            return SC_CONTINUE;
        }
    case 5:
        ((volatile PlayAnimationArguments *)pFrame->m_pNextVariables)->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        ((volatile PlayAnimationArguments *)pFrame->m_pNextVariables)->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        pScriptVariables->perception.level = eInterestlevel_Threatening;
        ScriptImports.Zhm3Actor__Repairutilbox(pSS->m_rThis, pScriptVariables->utilityBox);
    case 7:
        if (pScriptVariables->witnessGuardFlags & UtilityBoxBroken) {
            if (!(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 7;
                return SC_YIELD;
            }
        }
        {
            REF guard = pSS->m_rThis;
            pScriptVariables->idleState = &M05_M05_Witnessguard_GuardPostState;
            pScriptVariables->perception.level = eInterestlevel_Neutral;
            SF.SendCommand(pScriptVariables->repairReceiver, MSG_utilboxrepaired, NULL, guard);
        }
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8: {
        ScriptReference patrolStart = pScriptVariables->patrolStart;
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->target = patrolStart;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9:
        vframe->patrolStartResult = ((WalkArguments *)pFrame->m_pNextVariables)->result;
        {
            volatile WalkArguments *args = (volatile WalkArguments *)pFrame->m_pNextVariables;
            args->target = ((ScriptReference)pScriptVariables->returnToPostWaypoint);
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 10: {
        LocalVarEntry *pCallee = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)pCallee)->target = &M05_M05_Witnessguard_GuardPostState;
        vframe->patrolEndResult = ((WalkArguments *)pCallee)->result;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 11:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        } else {
            goto resume;
        }
    }
    return 0.0f;
}

void M05_M05_Witnessguard_StaticImports(ScriptState *pSS) {
}

void M05_M05_Witnessguard_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_PlaySeatedAnimation_Children;

f32 M05_M05_Witnessguard_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        u8 relaxPending : 1, : 2, alerted : 1, : 4;
        u8 unused[3];
    } __attribute__((aligned(4))) WitnessguardFlags;
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M05_M05_Witnessguard_Variables, witnessGuardFlags)];
        WitnessguardFlags flags;
        u8 beforeWatchTarget[SC_MEMBER_OFFSET(M05_M05_Witnessguard_Variables, watchTarget) - SC_MEMBER_OFFSET(M05_M05_Witnessguard_Variables, lookAt)];
        REF watchTarget;
    } WitnessguardVariables;
    typedef char check_witnessguard_variables[(sizeof(void *) != 4 || sizeof(WitnessguardVariables) == 0x318) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimationArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WitnessguardVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M05_M05_Witnessguard_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (variables->flags.relaxPending) {
            PlayAnimationArguments *playback;

            variables->flags.relaxPending = 0;
            playback = (PlayAnimationArguments *)pFrame->m_pNextVariables;
            playback->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            playback->clip = Alllevels_Human_savedAnim_Sit_SitRelaxed;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 3:
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = variables->watchTarget;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 2.0f;
    case 5:
        if (variables->flags.alerted) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnessguard_RepairUtilityBoxState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Witnessguard_WalkToUseObjectState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Witnessguard_WalkToUseObjectState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_WalkToUseObjectState_run_Children;

f32 M05_M05_Witnessguard_WalkToUseObjectState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Witnessguard_WalkToUseObjectState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Witnessguard_WalkToUseObjectState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnessguard_WalkToUseObjectState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_WalkToUseObjectState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        args->waypoint = (uptr)pScriptVariables->state9Waypoint;
        args->followUp = NULL;
        args->faceWaypoint = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M05_M05_Witnessguard_WalkAndScratchHeadState;
        frame->result = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next)->result;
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

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Witnessguard_StartHuntingTarget_Children;

f32 M05_M05_Witnessguard_StartHuntingTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Witnessguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Witnessguard_StartHuntingTarget_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Witnessguard_StartHuntingTarget_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->witnessGuardFlags & 2) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Witnessguard_RunAfterWitnessArmedState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartHuntingTarget_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Witnessguard_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Witnessguard_UnpackStaticResources(ScriptState *pSS) {
}
