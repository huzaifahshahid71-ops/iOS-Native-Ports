#include "openblood/decompiled.h"
#include "Alllevels/Armed.h"
#include "module-support.h"

enum {
    AlienTurnActorByAngleOffset = 0x11C
};

#define M13_WHEELCHAIRGUY_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        u32 lockFlags; \
        struct { \
            u8 flag2A0_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 unlockDelay; \
    REF carWaypoint; \
    REF waypointListener; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    approachTarget; \
    REF walkTarget; \
    REF importedRef2B8; \
    REF chairGeom; \
    REF movingGroup; \
    REF wheelchairScript;

typedef struct {
    M13_WHEELCHAIRGUY_VARIABLES
} M13_Wheelchairguy_Variables;
typedef char check_m13_wheelchairguy_variables[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_Variables) == 0x2c8) ? 1 : -1];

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
} M13_Wheelchairguy_AimAndFireAtTarget_Frame;
typedef char check_m13_wheelchairguy_aimandfireattarget_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_AimAndFireAtTarget_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 chaseResult;
} M13_Wheelchairguy_ChaseTargetRunningAndShoot_Frame;
typedef char check_m13_wheelchairguy_chasetargetrunningandshoot_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_ChaseTargetRunningAndShoot_Frame) == 0x18) ? 1 : -1];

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
    ZSC_EVENT radioMessage;
    REF suspect;
    u32 suitId;
    REF suspect2;
    u32 suitId2;
    s32 moveResult;
} M13_Wheelchairguy_RunToCarState_run_Frame;
typedef char check_m13_wheelchairguy_runtocarstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_RunToCarState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_USEATWAYPOINT_ARGUMENTS
} M13_Wheelchairguy_UseAtWaypoint_Frame;
typedef char check_m13_wheelchairguy_useatwaypoint_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_UseAtWaypoint_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_APPLYDAMAGE_ARGUMENTS
    f32 remainingHealth;
} M13_Wheelchairguy_ApplyDamage_Frame;
typedef char check_m13_wheelchairguy_applydamage_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_ApplyDamage_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF pathFollower;
} M13_Wheelchairguy_ChooseIdleStateFromPathFollower_Frame;
typedef char check_m13_wheelchairguy_chooseidlestatefrompathfollower_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_ChooseIdleStateFromPathFollower_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pathInProgress;
    u8 unknown15[3];
} M13_Wheelchairguy_IsPathInProgress_Frame;
typedef char check_m13_wheelchairguy_ispathinprogress_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_IsPathInProgress_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 multiplier;
} M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame;
typedef char check_m13_wheelchairguy_setmovespeedmultiplier_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 unknown14;
} M13_Wheelchairguy_SetSpeedUnlessLocked_Frame;
typedef char check_m13_wheelchairguy_setspeedunlesslocked_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_SetSpeedUnlessLocked_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_TURNBYANGLE_ARGUMENTS
} M13_Wheelchairguy_TurnByAngle_Frame;
typedef char check_m13_wheelchairguy_turnbyangle_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_TurnByAngle_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 parent;
} M13_Wheelchairguy_root_enter_Frame;
typedef char check_m13_wheelchairguy_root_enter_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M13_Wheelchairguy_WalkToApproachTargetState_run_Frame;
typedef char check_m13_wheelchairguy_walktoapproachtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_WalkToApproachTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M13_Wheelchairguy_ApproachTargetState_run_Frame;
typedef char check_m13_wheelchairguy_approachtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_ApproachTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 parent;
} M13_Wheelchairguy_DieWithChairState_enter_Frame;
typedef char check_m13_wheelchairguy_diewithchairstate_enter_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_DieWithChairState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    u32 chairGeom;
    v3 position;
} M13_Wheelchairguy_DieWithChairState_run_Frame;
typedef char check_m13_wheelchairguy_diewithchairstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_DieWithChairState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distanceToTarget;
} M13_Wheelchairguy_AttackHitmanState_run_Frame;
typedef char check_m13_wheelchairguy_attackhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_AttackHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M13_Wheelchairguy_WalkToCarState_run_Frame;
typedef char check_m13_wheelchairguy_walktocarstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_WalkToCarState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF movingGroup;
} M13_Wheelchairguy_ChairPushedState_run_Frame;
typedef char check_m13_wheelchairguy_chairpushedstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Wheelchairguy_ChairPushedState_run_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const STATECONTROLLER Alllevels_Armed_root;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitOneSecond_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DragAmbientState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FindBestCoverFromPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResolveAnimationId_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitUntilDizzyState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_F22_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_MoveToLocationWaitingForElevator_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsObjectInFront_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PerformWaypointAction_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_HandleDeath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PrepareForDeath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_InitializeFollowPath_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ArriveAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToHit_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetPathStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypointAndUseObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ShouldReactToVisibleWeapon_fc;
extern const STATECONTROLLER Alllevels_Civilian_RunToDisturbanceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Civilian_KeyholeReactionState;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayScaredStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayTenseStandAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartHuntingTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterCarSeat_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_ReserveCarSeatAndEnter_fc;
extern const STATECONTROLLER Alllevels_Human_ReactToBrokenLightState;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceDirection_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_TurnToFaceObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_CopyActorToReference_fc;
extern const STATECONTROLLER Alllevels_Human_UnconsciousState;
extern const STATECONTROLLER Alllevels_Human_ZombieState;
extern const STATECONTROLLER Alllevels_Human_RagdollWaitState;
extern const FUNCTIONCONTROLLER SendDamagePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsVisualPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern u32 Alllevels_Basefunc_savedDamageCloseCombat;
extern u32 Alllevels_Basefunc_savedDamageCutThroat;
extern u32 Alllevels_Basefunc_savedDamageStrangleInElevator;
extern u32 Alllevels_Basefunc_savedDamageStrangulate;
extern u32 Alllevels_Basefunc_savedDamageUnarmed;
extern anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M13_Wheelchairguy_SetMoveSpeedMultiplier_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_SetSpeedUnlessLocked_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_StartRunToCarState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_StartRunToCarState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_DieWithChairState_enter_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_DieWithChairState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_DieWithChairState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_ChaseTargetRunningAndShoot_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_AttackHitmanState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_AttackHitmanState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_root_enter_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarState_enter_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarState_destroy_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_RunToCarState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToCarState_enter_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToCarState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_WalkToCarState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_state6_run_fc;
const STATECONTROLLER M13_Wheelchairguy_state6;
const FUNCTIONCONTROLLER M13_Wheelchairguy_IsPathInProgress_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_state7_run_fc;
const STATECONTROLLER M13_Wheelchairguy_state7;
const FUNCTIONCONTROLLER M13_Wheelchairguy_UseAtWaypoint_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_ChairPushedState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_ChairPushedState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_root_run_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToPosition_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToLocation_fc;
const STATECONTROLLER M13_Wheelchairguy_root;
const FUNCTIONCONTROLLER M13_Wheelchairguy_IdleTurnState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_IdleTurnState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_ChooseIdleStateFromPathFollower_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_AimAndFireAtTarget_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToWheelchairState_enter_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToWheelchairState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_WalkToWheelchairState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_StopMovement_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarSlot27State_run_fc;
const STATECONTROLLER M13_Wheelchairguy_RunToCarSlot27State;
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarDirectState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_RunToCarDirectState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_ApplyDamage_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarSlot28State_run_fc;
const STATECONTROLLER M13_Wheelchairguy_RunToCarSlot28State;
const FUNCTIONCONTROLLER M13_Wheelchairguy_TurnByAngle_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToApproachTargetState_enter_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToApproachTargetState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_WalkToApproachTargetState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_ApproachTargetState_enter_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_ApproachTargetState_run_fc;
const STATECONTROLLER M13_Wheelchairguy_ApproachTargetState;
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToPosition_fc;
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToLocation_fc;
f32 M13_Wheelchairguy_SetMoveSpeedMultiplier(ScriptState *pSS);
f32 M13_Wheelchairguy_SetSpeedUnlessLocked(ScriptState *pSS);
f32 M13_Wheelchairguy_StartRunToCarState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_DieWithChairState_enter(ScriptState *pSS);
void M13_Wheelchairguy_DieWithChairState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchairguy_DieWithChairState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Wheelchairguy_DieWithChairState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_ChaseTargetRunningAndShoot(ScriptState *pSS);
f32 M13_Wheelchairguy_AttackHitmanState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_root_enter(ScriptState *pSS);
f32 M13_Wheelchairguy_RunToCarState_enter(ScriptState *pSS);
f32 M13_Wheelchairguy_RunToCarState_destroy(ScriptState *pSS);
f32 M13_Wheelchairguy_RunToCarState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_WalkToCarState_enter(ScriptState *pSS);
f32 M13_Wheelchairguy_WalkToCarState_run(ScriptState *pSS);
void M13_Wheelchairguy_Imports(ScriptState *pSS);
f32 M13_Wheelchairguy_state6_run(ScriptState *pSS);
f32 M13_Wheelchairguy_IsPathInProgress(ScriptState *pSS);
void M13_Wheelchairguy_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchairguy_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchairguy_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchairguy_on_wcgotocar(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Wheelchairguy_state7_run(ScriptState *pSS);
f32 M13_Wheelchairguy_UseAtWaypoint(ScriptState *pSS);
void M13_Wheelchairguy_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchairguy_ChairPushedState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Wheelchairguy_ChairPushedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Wheelchairguy_ChairPushedState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_root_run(ScriptState *pSS);
f32 M13_Wheelchairguy_RunToPosition(ScriptState *pSS);
f32 M13_Wheelchairguy_RunToLocation(ScriptState *pSS);
void M13_Wheelchairguy_StaticImports(ScriptState *pSS);
void M13_Wheelchairguy_Initialize(void);
f32 M13_Wheelchairguy_IdleTurnState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_ChooseIdleStateFromPathFollower(ScriptState *pSS);
f32 M13_Wheelchairguy_AimAndFireAtTarget(ScriptState *pSS);
f32 M13_Wheelchairguy_WalkToWheelchairState_enter(ScriptState *pSS);
f32 M13_Wheelchairguy_WalkToWheelchairState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_StopMovement(ScriptState *pSS);
f32 M13_Wheelchairguy_RunToCarSlot27State_run(ScriptState *pSS);
f32 M13_Wheelchairguy_RunToCarDirectState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_ApplyDamage(ScriptState *pSS);
f32 M13_Wheelchairguy_RunToCarSlot28State_run(ScriptState *pSS);
f32 M13_Wheelchairguy_TurnByAngle(ScriptState *pSS);
void M13_Wheelchairguy_UnpackResources(ScriptState *pSS);
void M13_Wheelchairguy_UnpackStaticResources(ScriptState *pSS);
f32 M13_Wheelchairguy_WalkToApproachTargetState_enter(ScriptState *pSS);
f32 M13_Wheelchairguy_WalkToApproachTargetState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_ApproachTargetState_enter(ScriptState *pSS);
f32 M13_Wheelchairguy_ApproachTargetState_run(ScriptState *pSS);
f32 M13_Wheelchairguy_WalkToPosition(ScriptState *pSS);
f32 M13_Wheelchairguy_WalkToLocation(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M13_Wheelchairguy_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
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
    &M13_Wheelchairguy_StopMovement_fc,
    &Alllevels_Basefunc_SetPathFollowerWaypointList_fc,
    &Alllevels_Human_PlayWaitingIdle_fc,
    &M13_Wheelchairguy_WalkToLocation_fc,
    &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc,
    &Alllevels_Basefunc_F22_fc,
    &M13_Wheelchairguy_WalkToPosition_fc,
    &Alllevels_Basefunc_FollowObjectWalking_fc,
    &Alllevels_Basefunc_WalkToOffsetFromObject_fc,
    &M13_Wheelchairguy_RunToLocation_fc,
    &Alllevels_Basefunc_FollowObjectRunning_fc,
    &M13_Wheelchairguy_RunToPosition_fc,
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
    &M13_Wheelchairguy_UseAtWaypoint_fc,
    &Alllevels_Basefunc_StartInfectionCountdown_fc,
    &Alllevels_Human_ReactToDamageStatus_fc,
    &Alllevels_Basefunc_ReactToHit_fc,
    &Alllevels_Human_EnterNearDeathState_fc,
    &Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc,
    &Alllevels_Human_PlayHitReaction_fc,
    &M13_Wheelchairguy_ApplyDamage_fc,
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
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
    &M13_Wheelchairguy_TurnByAngle_fc,
    &Alllevels_Human_StartEatingBites_fc,
    &Alllevels_Human_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &Alllevels_Human_OnStandUp_fc,
    &Alllevels_Human_SaveInterruptedState_fc,
    &Alllevels_Human_PressButton_fc,
    &Alllevels_Human_AskForHelp_fc,
    &Alllevels_Human_OnFleeStarted_fc,
    &Alllevels_Human_OnFleeEnded_fc,
    &Alllevels_Armed_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc,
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
    &Alllevels_Armed_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Armed_SetThreatAndObjectResponseStates_fc,
    &Alllevels_Armed_AfterInterestResponse_fc,
    &M13_Wheelchairguy_SetSpeedUnlessLocked_fc,
    &M13_Wheelchairguy_AimAndFireAtTarget_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3,
    VSlot_ReactToHit = 59,
    VSlot_HandleDeath = 67,
    VSlot_TurnByAngle = 142
};
static const STATECONTROLLER *const M13_Wheelchairguy_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Human_UnconsciousState,
    &M13_Wheelchairguy_DieWithChairState,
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
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
    &M13_Wheelchairguy_state7,
    &M13_Wheelchairguy_RunToCarSlot27State,
    &M13_Wheelchairguy_RunToCarSlot28State,
    &M13_Wheelchairguy_RunToCarState,
    &M13_Wheelchairguy_AttackHitmanState,
    &M13_Wheelchairguy_ChairPushedState,
    &M13_Wheelchairguy_ApproachTargetState,
};
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_RUNTOPOSITION_ARGUMENTS
} M13_Wheelchairguy_RunToPosition_Frame;
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_RUNTOLOCATION_ARGUMENTS
} M13_Wheelchairguy_RunToLocation_Frame;
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_WALKTOPOSITION_ARGUMENTS
} M13_Wheelchairguy_WalkToPosition_Frame;
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_WALKTOLOCATION_ARGUMENTS
} M13_Wheelchairguy_WalkToLocation_Frame;
const FUNCTIONCONTROLLER M13_Wheelchairguy_SetMoveSpeedMultiplier_fc = { M13_Wheelchairguy_SetMoveSpeedMultiplier, sizeof(M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_SetSpeedUnlessLocked_fc = { M13_Wheelchairguy_SetSpeedUnlessLocked, sizeof(M13_Wheelchairguy_SetSpeedUnlessLocked_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_StartRunToCarState_run_fc = { M13_Wheelchairguy_StartRunToCarState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_DieWithChairState_enter_fc = { M13_Wheelchairguy_DieWithChairState_enter, sizeof(M13_Wheelchairguy_DieWithChairState_enter_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_DieWithChairState_enter_Frame, parent), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_DieWithChairState_run_fc = { M13_Wheelchairguy_DieWithChairState_run, sizeof(M13_Wheelchairguy_DieWithChairState_run_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_DieWithChairState_run_Frame, direction), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_ChaseTargetRunningAndShoot_fc = { M13_Wheelchairguy_ChaseTargetRunningAndShoot, sizeof(M13_Wheelchairguy_ChaseTargetRunningAndShoot_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_ChaseTargetRunningAndShoot_Frame, chaseResult), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_AttackHitmanState_run_fc = { M13_Wheelchairguy_AttackHitmanState_run, sizeof(M13_Wheelchairguy_AttackHitmanState_run_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_AttackHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_root_enter_fc = { M13_Wheelchairguy_root_enter, sizeof(M13_Wheelchairguy_root_enter_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_root_enter_Frame, parent), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarState_enter_fc = { M13_Wheelchairguy_RunToCarState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarState_destroy_fc = { M13_Wheelchairguy_RunToCarState_destroy, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M13_Wheelchairguy_RunToCarState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M13_Wheelchairguy_RunToCarState_run_Frame, radioMessage.zmsg), SC_MEMBER_END(M13_Wheelchairguy_RunToCarState_run_Frame, radioMessage.pData), FIXUP_END };
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarState_run_fc = { M13_Wheelchairguy_RunToCarState_run, sizeof(M13_Wheelchairguy_RunToCarState_run_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_RunToCarState_run_Frame, frameFlags), M13_Wheelchairguy_RunToCarState_run_fc_strings };
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToCarState_enter_fc = { M13_Wheelchairguy_WalkToCarState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToCarState_run_fc = { M13_Wheelchairguy_WalkToCarState_run, sizeof(M13_Wheelchairguy_WalkToCarState_run_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_WalkToCarState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_state6_run_fc = { M13_Wheelchairguy_state6_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_IsPathInProgress_fc = { M13_Wheelchairguy_IsPathInProgress, sizeof(M13_Wheelchairguy_IsPathInProgress_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_state7_run_fc = { M13_Wheelchairguy_state7_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_UseAtWaypoint_fc = { M13_Wheelchairguy_UseAtWaypoint, sizeof(M13_Wheelchairguy_UseAtWaypoint_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_ChairPushedState_run_fc = { M13_Wheelchairguy_ChairPushedState_run, sizeof(M13_Wheelchairguy_ChairPushedState_run_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_ChairPushedState_run_Frame, movingGroup), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_root_run_fc = { M13_Wheelchairguy_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToPosition_fc = { M13_Wheelchairguy_RunToPosition, sizeof(M13_Wheelchairguy_RunToPosition_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToLocation_fc = { M13_Wheelchairguy_RunToLocation, sizeof(M13_Wheelchairguy_RunToLocation_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_IdleTurnState_run_fc = { M13_Wheelchairguy_IdleTurnState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_ChooseIdleStateFromPathFollower_fc = { M13_Wheelchairguy_ChooseIdleStateFromPathFollower, sizeof(M13_Wheelchairguy_ChooseIdleStateFromPathFollower_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_ChooseIdleStateFromPathFollower_Frame, pathFollower), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_AimAndFireAtTarget_fc = { M13_Wheelchairguy_AimAndFireAtTarget, sizeof(M13_Wheelchairguy_AimAndFireAtTarget_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_AimAndFireAtTarget_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToWheelchairState_enter_fc = { M13_Wheelchairguy_WalkToWheelchairState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToWheelchairState_run_fc = { M13_Wheelchairguy_WalkToWheelchairState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_StopMovement_fc = { M13_Wheelchairguy_StopMovement, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarSlot27State_run_fc = { M13_Wheelchairguy_RunToCarSlot27State_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarDirectState_run_fc = { M13_Wheelchairguy_RunToCarDirectState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_ApplyDamage_fc = { M13_Wheelchairguy_ApplyDamage, sizeof(M13_Wheelchairguy_ApplyDamage_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_ApplyDamage_Frame, remainingHealth), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_RunToCarSlot28State_run_fc = { M13_Wheelchairguy_RunToCarSlot28State_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_TurnByAngle_fc = { M13_Wheelchairguy_TurnByAngle, sizeof(M13_Wheelchairguy_TurnByAngle_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToApproachTargetState_enter_fc = { M13_Wheelchairguy_WalkToApproachTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToApproachTargetState_run_fc = { M13_Wheelchairguy_WalkToApproachTargetState_run, sizeof(M13_Wheelchairguy_WalkToApproachTargetState_run_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_WalkToApproachTargetState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_ApproachTargetState_enter_fc = { M13_Wheelchairguy_ApproachTargetState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_ApproachTargetState_run_fc = { M13_Wheelchairguy_ApproachTargetState_run, sizeof(M13_Wheelchairguy_ApproachTargetState_run_Frame), SC_LOCALS_SIZE(M13_Wheelchairguy_ApproachTargetState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToPosition_fc = { M13_Wheelchairguy_WalkToPosition, sizeof(M13_Wheelchairguy_WalkToPosition_Frame), 0, 0 };
const FUNCTIONCONTROLLER M13_Wheelchairguy_WalkToLocation_fc = { M13_Wheelchairguy_WalkToLocation, sizeof(M13_Wheelchairguy_WalkToLocation_Frame), 0, 0 };
const STATECONTROLLER M13_Wheelchairguy_root = { &M13_Wheelchairguy_root_run_fc, &M13_Wheelchairguy_root_enter_fc, 0, 0, M13_Wheelchairguy_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_StartRunToCarState = { &M13_Wheelchairguy_StartRunToCarState_run_fc, 0, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_DieWithChairState = { &M13_Wheelchairguy_DieWithChairState_run_fc, &M13_Wheelchairguy_DieWithChairState_enter_fc, 0, M13_Wheelchairguy_DieWithChairState_messages, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_AttackHitmanState = { &M13_Wheelchairguy_AttackHitmanState_run_fc, 0, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_RunToCarState = { &M13_Wheelchairguy_RunToCarState_run_fc, &M13_Wheelchairguy_RunToCarState_enter_fc, &M13_Wheelchairguy_RunToCarState_destroy_fc, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_WalkToCarState = { &M13_Wheelchairguy_WalkToCarState_run_fc, &M13_Wheelchairguy_WalkToCarState_enter_fc, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_state6 = { &M13_Wheelchairguy_state6_run_fc, 0, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_state7 = { &M13_Wheelchairguy_state7_run_fc, 0, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_ChairPushedState = { &M13_Wheelchairguy_ChairPushedState_run_fc, 0, 0, M13_Wheelchairguy_ChairPushedState_messages, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_IdleTurnState = { &M13_Wheelchairguy_IdleTurnState_run_fc, 0, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_WalkToWheelchairState = { &M13_Wheelchairguy_WalkToWheelchairState_run_fc, &M13_Wheelchairguy_WalkToWheelchairState_enter_fc, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_RunToCarSlot27State = { &M13_Wheelchairguy_RunToCarSlot27State_run_fc, 0, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_RunToCarDirectState = { &M13_Wheelchairguy_RunToCarDirectState_run_fc, 0, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_RunToCarSlot28State = { &M13_Wheelchairguy_RunToCarSlot28State_run_fc, 0, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_WalkToApproachTargetState = { &M13_Wheelchairguy_WalkToApproachTargetState_run_fc, &M13_Wheelchairguy_WalkToApproachTargetState_enter_fc, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
const STATECONTROLLER M13_Wheelchairguy_ApproachTargetState = { &M13_Wheelchairguy_ApproachTargetState_run_fc, &M13_Wheelchairguy_ApproachTargetState_enter_fc, 0, 0, M13_Wheelchairguy_functions, 2, 6, &M13_Wheelchairguy_root, 0 };
static const SCRIPTIMPORT M13_Wheelchairguy_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M13_Wheelchairguy_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M13_Wheelchairguy = {
    "M13_Wheelchairguy",
    sizeof(M13_Wheelchairguy_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &M13_Wheelchairguy_root,
    &__ob_script_Alllevels_Armed,
    M13_Wheelchairguy_virtual_states,
    M13_Wheelchairguy_ProcessMessage,
    M13_Wheelchairguy_Initialize,
    M13_Wheelchairguy_statics,
    M13_Wheelchairguy_Imports,
    M13_Wheelchairguy_StaticImports,
    M13_Wheelchairguy_UnpackResources,
    M13_Wheelchairguy_UnpackStaticResources,
    M13_Wheelchairguy_properties
};

enum { VState_DieWithChairState = 3 };

f32 M13_Wheelchairguy_SetMoveSpeedMultiplier(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame *vframe;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->moveSpeedMultiplier = vframe->multiplier;
        ScriptImports.Zactor__Setmovespeedmultiplier(pSS->m_rThis, vframe->multiplier);
    }
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_SetSpeedUnlessLocked(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 speed;
    } WheelchairSpeedFrame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    WheelchairSpeedFrame *frame = (WheelchairSpeedFrame *)pFrame;
    volatile WheelchairSpeedFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if ((variables->lockFlags & 1U) == 0U) {
            ((WheelchairSpeedFrame *)pFrame->m_pNextVariables)->speed = vframe->speed;
            return __ob_rt_alien_call(pSS, variables->wheelchairScript, pFrame, 2U, &M13_Wheelchairguy_SetMoveSpeedMultiplier_fc);
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_StartRunToCarState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Wheelchairguy_RunToCarState;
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

f32 M13_Wheelchairguy_DieWithChairState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_DieWithChairState_enter_Frame *frame;
    const volatile M13_Wheelchairguy_DieWithChairState_enter_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(LocalVarEntry);
    u32 inputSize;
    u32 self;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Wheelchairguy_DieWithChairState_enter_Frame *)pFrame;
    vframe = (const volatile M13_Wheelchairguy_DieWithChairState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_disablewheelchairlock, NULL, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        frame->parent = ScriptImports.Scene__Getparent(pScriptVariables->chairGeom);
        ScriptImports.Zactor__Removeactorfrommovinggroup(pSS->m_rThis, vframe->parent);
        ScriptImports.Zhm3Actor__Die(pSS->m_rThis);
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M13_Wheelchairguy_StopMovement_fc);
        return SC_CONTINUE;
    case 4:
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Wheelchairguy_DieWithChairState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M13_Wheelchairguy_DieWithChairState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    M13_Wheelchairguy_DieWithChairState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M13_Wheelchairguy_DieWithChairState_run(ScriptState *pSS) {
    v3 *direction;
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_DieWithChairState_run_Frame *frame;
    const volatile M13_Wheelchairguy_DieWithChairState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 inputSize;
    v3 *position;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Wheelchairguy_DieWithChairState_run_Frame *)pFrame;
    vframe = (const volatile M13_Wheelchairguy_DieWithChairState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_HandleDeath)->m_lInputSize;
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
        direction = &frame->direction;
        position = &frame->position;
        frame->chairGeom = pScriptVariables->chairGeom;
        ScriptImports.Zgeom__Getposdir(vframe->chairGeom, position, direction);
        frame->position.y = (f32)(vframe->position.y + 120.0f);
        ScriptImports.Math__Vneg(direction);
        frame->direction.y = (f32)(vframe->direction.y + 0.1f);
        ScriptImports.Zhm3Actor__Hitragdoll(pSS->m_rThis, position, direction, 1.5f);
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_HandleDeath));
        return SC_CONTINUE;
    case 2:
        pSS->m_Flags |= SC_NO_MESSAGES;
        pFrame->m_lFunctionIndex = 3;
        return SC_SUSPEND;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    M13_Wheelchairguy_AimAndFireAtTarget_Frame M13_Wheelchairguy_AimAndFireAtTarget;
} M13_Wheelchairguy_ChaseTargetRunningAndShoot_Children;

f32 M13_Wheelchairguy_ChaseTargetRunningAndShoot(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_ChaseTargetRunningAndShoot_Frame *frame;
    LocalVarEntry *child;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Wheelchairguy_ChaseTargetRunningAndShoot_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Wheelchairguy_ChaseTargetRunningAndShoot_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_ChaseTargetRunningAndShoot_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_FollowObjectRunning_Frame *args = (volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables;
        args->target = pScriptVariables->target;
        args->stopDistance = (f32)(-pScriptVariables->attackRange * 0.8f);
        args->followUp = &M13_Wheelchairguy_AimAndFireAtTarget_fc;
        args->angleTol = 20.0f;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    case 2:
        frame->chaseResult = ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M13_Wheelchairguy_ChaseTargetRunningAndShoot_Frame M13_Wheelchairguy_ChaseTargetRunningAndShoot;
} M13_Wheelchairguy_AttackHitmanState_run_Children;

f32 M13_Wheelchairguy_AttackHitmanState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15[3];
        f32 distanceToTarget;
    } WheelchairCombatFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
    } ToggleWeaponArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad16[2];
        f32 timeout;
        uptr target;
    } FaceTargetArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad16[2];
        f32 duration;
        uptr target;
    } ShootTargetArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    WheelchairCombatFrame *frame = (WheelchairCombatFrame *)pFrame;
    volatile WheelchairCombatFrame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_Wheelchairguy_AttackHitmanState_run_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_AttackHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((volatile ToggleWeaponArguments *)pFrame->m_pNextVariables)->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
combat_loop:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5: {
        volatile FaceTargetArguments *faceArgs = (volatile FaceTargetArguments *)pFrame->m_pNextVariables;
        faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
        faceArgs->flags.b0 = 1;
        ((volatile FaceTargetArguments *)vframe->header.m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 6:
        vframe->flags.b0 = ((const FaceTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            frame->distanceToTarget = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->target);
            if (variables->attackRange < vframe->distanceToTarget) {
                __ob_rt_call(pSS, pFrame, 7, &M13_Wheelchairguy_ChaseTargetRunningAndShoot_fc);
                return SC_CONTINUE;
            }
        case 7: {
            volatile LookAtArguments *lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
            lookArgs->target = Alllevels_Perceptionconverter_savedHitman;
            lookArgs->mode = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_AimWeaponAtObject_fc);
            return SC_CONTINUE;
        }
        }
        goto combat_loop;
    case 8: {
        volatile ShootTargetArguments *shootArgs = (volatile ShootTargetArguments *)pFrame->m_pNextVariables;
        shootArgs->target = variables->target;
        shootArgs->duration = 5.0f;
        shootArgs->flags.b0 = 1;
        ((volatile ShootTargetArguments *)vframe->header.m_pNextVariables)->flags.b1 = 1;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    }
    case 9:
        vframe->flags.b1 = ((const ShootTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        goto combat_loop;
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

typedef union {
    LocalVarEntry header;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_RegisterRadioChannel_Frame Alllevels_Human_RegisterRadioChannel;
    M13_Wheelchairguy_ChooseIdleStateFromPathFollower_Frame M13_Wheelchairguy_ChooseIdleStateFromPathFollower;
} M13_Wheelchairguy_root_enter_Children;

f32 M13_Wheelchairguy_root_enter(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_root_enter_Frame *frame;
    const volatile M13_Wheelchairguy_root_enter_Frame *vframe;
    LocalVarEntry *child;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Wheelchairguy_root_enter_Frame *)pFrame;
    vframe = (const volatile M13_Wheelchairguy_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Wheelchairguy_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->wheelchairScript = 0;
        pScriptVariables->flag2A0_0 = 0;
        pScriptVariables->unlockDelay = 0.1f;
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&next->clip = (u16)Alllevels_Human_savedAnim_Sit_SitRelaxed;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zactor__Inactivateboid(pSS->m_rThis);
        frame->parent = ScriptImports.Scene__Getparent(pScriptVariables->chairGeom);
        ScriptImports.Zactor__Placeactorinmovinggroup(pSS->m_rThis, vframe->parent, pScriptVariables->movingGroup);
        ((Alllevels_Human_RegisterRadioChannel_Frame *)pFrame->m_pNextVariables)->channel = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_RegisterRadioChannel_fc);
        return SC_CONTINUE;
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M13_Wheelchairguy_ChooseIdleStateFromPathFollower_fc);
        return SC_CONTINUE;
    case 5:
        pScriptVariables->attackRange = 1000.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_RunToCarState_enter(ScriptState *pSS) {
    enum { SuppressRouteWait = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->idleState = &M13_Wheelchairguy_IdleTurnState;
        variables->protectDoor = &M13_Wheelchairguy_AttackHitmanState;
        variables->respondToThreat = &M13_Wheelchairguy_AttackHitmanState;
        variables->objectInteraction = &M13_Wheelchairguy_AttackHitmanState;
        variables->approachSource = &M13_Wheelchairguy_IdleTurnState;
        variables->lockFlags |= SuppressRouteWait;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_RunToCarState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag2A0_0 = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Perceptionconverter_IsVisualPerception_Frame Alllevels_Perceptionconverter_IsVisualPerception;
} M13_Wheelchairguy_RunToCarState_run_Children;

f32 M13_Wheelchairguy_RunToCarState_run(ScriptState *pSS) {
    typedef struct {
        s32 eventType;
        f32 eventDistance;
        v3 eventPos;
        REF eventTarget;
        s32 eventSeverity;
        REF eventSender;
        u32 extra[2];
    } PerceptionEvent;
    typedef struct {
        u8 beforeEvent[SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, perception)];
        PerceptionEvent pendingEvent;
        u8 beforeChannel[SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, combatChannel) - SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, lastPerception)];
        s16 radioChannel;
        u8 beforeCarWaypoint[SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, carWaypoint) - SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, wakeTime)];
        REF carWaypoint;
    } WheelchairFleeVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        s16 messageId;
        u16 pad;
        void *payload;
    } RadioMessagePacket;
    typedef struct {
        REF suspect;
        u32 suitId;
    } SuspectReport;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 verifyResult;
        u8 pad15[SC_MEMBER_OFFSET(M13_Wheelchairguy_RunToCarState_run_Frame, radioMessage) - (SC_MEMBER_OFFSET(M13_Wheelchairguy_RunToCarState_run_Frame, frameFlags) + 1)];
        RadioMessagePacket packet;
        SuspectReport knownSuspect;
        SuspectReport unknownSuspect;
        s32 moveResult;
    } WheelchairFleeFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        PerceptionEvent event;
    } VerifyEventArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        struct { u8 runFollowUp : 1; } flags;
        u8 pad19[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveWaypointArguments;
    typedef void (*SendRadioMessageFn)(REF, s32, RadioMessagePacket);
    typedef char check_wc_s4[(sizeof(void *) != 4 ||
                                 (sizeof(PerceptionEvent) == 0x28 && sizeof(WheelchairFleeVariables) == 0x2AC &&
                                     sizeof(WheelchairFleeFrame) == 0x34 && sizeof(VerifyEventArguments) == 0x40))
            ? 1
            : -1];

    u16 frameSize = sizeof(M13_Wheelchairguy_RunToCarState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const WheelchairFleeVariables *variables = pSS->m_pScriptVariables;
    WheelchairFleeFrame *frame = (WheelchairFleeFrame *)pFrame;
    volatile WheelchairFleeFrame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 vSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < vSize) {
            frameSize = vSize;
        }
        LocalVarEntry *next = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((VerifyEventArguments *)pFrame->m_pNextVariables)->event = variables->pendingEvent;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_IsVisualPerception_fc);
        return SC_CONTINUE;
    case 2:
        vframe->verifyResult.b0 = ((const VerifyEventArguments *)pFrame->m_pNextVariables)->result.b0;
        if (vframe->verifyResult.b0 && variables->pendingEvent.eventTarget == Alllevels_Perceptionconverter_savedHitman) {
            SendRadioMessageFn sendRadio;
            REF self;
            frame->knownSuspect.suspect = variables->pendingEvent.eventTarget;
            vframe->knownSuspect.suitId = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            sendRadio = *(SendRadioMessageFn volatile *)&ScriptImports.Actorcommunication__Sendradiomessage;
            vframe->packet.payload = &frame->knownSuspect;
            self = *(const volatile REF *)&pSS->m_rThis;
            vframe->packet.messageId = MSG_wcgpanic;
            sendRadio(self, variables->radioChannel, *(const volatile RadioMessagePacket *)&frame->packet);
        } else {
            SendRadioMessageFn sendRadio;
            vframe->unknownSuspect.suspect = 0;
            sendRadio = *(SendRadioMessageFn volatile *)&ScriptImports.Actorcommunication__Sendradiomessage;
            vframe->unknownSuspect.suitId = 0;
            vframe->packet.payload = &frame->unknownSuspect;
            vframe->packet.messageId = MSG_wcgpanic;
            sendRadio(pSS->m_rThis, variables->radioChannel, *(const volatile RadioMessagePacket *)&frame->packet);
        }
        {
            volatile MoveWaypointArguments *moveArgs = (volatile MoveWaypointArguments *)pFrame->m_pNextVariables;
            moveArgs->waypoint = variables->carWaypoint;
            moveArgs->followUp = NULL;
            moveArgs->flags.runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3: {
        REF carWaypoint = variables->carWaypoint;
        frame->moveResult = ((const MoveWaypointArguments *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, carWaypoint) < 300.0f) {
            SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_wcreachedcar, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M13_Wheelchairguy_WalkToCarState_enter(ScriptState *pSS) {
    typedef struct {
        s32 waypoint;
        s32 status;
    } WaypointNotice;
    typedef union {
        WaypointNotice notice;
        s64 bits;
    } WaypointPayload;
    typedef char check_waypoint_payload[(sizeof(void *) != 4 || sizeof(WaypointPayload) == 8) ? 1 : -1];
    WaypointPayload message;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    s32 resumeIndex = pFrame->m_lFunctionIndex & SC_EXIT;

    switch (resumeIndex) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        message.bits = 0;
        SF.SendScriptCommand(variables->waypointListener, MSG_waypointnotify, &message.notice, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_WalkToCarState_run(ScriptState *pSS) {

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    M13_Wheelchairguy_WalkToCarState_run_Frame *frame = (M13_Wheelchairguy_WalkToCarState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *moveArgs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        moveArgs->target = variables->carWaypoint;
        moveArgs->followUp = NULL;
        moveArgs->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF carWaypoint = variables->carWaypoint;
        frame->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, carWaypoint) < 300.0f) {
            SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_wcreachedcar, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
        goto wait_loop;
    }
    case 3:
        goto wait_loop;
    case 4:
    case 5:
    case 7:
wait_loop:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1000.0f;
    case 8:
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

void M13_Wheelchairguy_Imports(ScriptState *pSS) {
    M13_Wheelchairguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->chairGeom, sizeof(pScriptVariables->chairGeom));
    SF.Input(&pScriptVariables->movingGroup, sizeof(pScriptVariables->movingGroup));
    SF.Input(&pScriptVariables->waypointListener, sizeof(pScriptVariables->waypointListener));
    SF.Input(&pScriptVariables->walkTarget, sizeof(pScriptVariables->walkTarget));
    SF.Input(&pScriptVariables->approachTarget, sizeof(pScriptVariables->approachTarget));
    SF.Input(&pScriptVariables->importedRef2B8, sizeof(pScriptVariables->importedRef2B8));
    SF.Input(&pScriptVariables->carWaypoint, sizeof(pScriptVariables->carWaypoint));
}

f32 M13_Wheelchairguy_state6_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M13_Wheelchairguy_IsPathInProgress(ScriptState *pSS) {
    enum { PathInProgress = 0 };
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_IsPathInProgress_Frame *frame;
    const M13_Wheelchairguy_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Wheelchairguy_IsPathInProgress_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->pathStatus == PathInProgress) {
            frame->pathInProgress = 1;
        } else {
            frame->pathInProgress = 0;
        }
    }
    return __ob_rt_return(pSS);
}

void M13_Wheelchairguy_on_actorpushed(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Wheelchairguy_ChairPushedState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Wheelchairguy_on_actorpushedfalling(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Wheelchairguy_ChairPushedState;
    pScriptVariables->unlockDelay = 1.0f;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M13_Wheelchairguy_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        s32 waypoint;
        s32 triggerState;
    } WheelchairMessagePayload;

    const M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    const WheelchairMessagePayload *incoming = (const WheelchairMessagePayload *)pData;
    LocalVarEntry *stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    (void)msg;

    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    {
        WheelchairMessagePayload forwarded = { incoming->waypoint, incoming->triggerState };
        SF.SendScriptCommand(variables->waypointListener, MSG_waypointnotify, &forwarded, pSS->m_rThis);
    }
    if (incoming->triggerState == 1) {
        ((ScriptStateTransitionFrame *)stateFrame)->target = &M13_Wheelchairguy_WalkToApproachTargetState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M13_Wheelchairguy_on_wcgotocar(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Wheelchairguy_WalkToCarState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M13_Wheelchairguy_state7_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M13_Wheelchairguy_UseAtWaypoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->waypointListener, MSG_talkpointreached, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M13_Wheelchairguy_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_wcgotocar:
        M13_Wheelchairguy_on_wcgotocar(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M13_Wheelchairguy_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_actorpushedfalling:
        M13_Wheelchairguy_on_actorpushedfalling(pSS, msg, pData);
        return;
    case MSG_actorpushed:
        M13_Wheelchairguy_on_actorpushed(pSS, msg, pData);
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

void M13_Wheelchairguy_ChairPushedState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M13_Wheelchairguy_ChairPushedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    M13_Wheelchairguy_ChairPushedState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M13_Wheelchairguy_ChairPushedState_run(ScriptState *pSS) {

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    M13_Wheelchairguy_ChairPushedState_run_Frame *frame = (M13_Wheelchairguy_ChairPushedState_run_Frame *)pFrame;
    volatile M13_Wheelchairguy_ChairPushedState_run_Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return variables->unlockDelay;
    case 2: {
        REF self;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        frame->movingGroup = ScriptImports.Scene__Getparent(variables->chairGeom);
        ScriptImports.Zactor__Removeactorfrommovinggroup(pSS->m_rThis, vframe->movingGroup);
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_disablewheelchairlock, NULL, self);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            ((STATECONTROLLER *const *)pSS->m_pCreator->m_pStatesVirtualTable)[VState_DieWithChairState];
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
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

f32 M13_Wheelchairguy_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M13_Wheelchairguy_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M13_Wheelchairguy_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Wheelchairguy_WalkToWheelchairState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

typedef union {
    LocalVarEntry header;
    M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame M13_Wheelchairguy_SetMoveSpeedMultiplier;
} M13_Wheelchairguy_RunToPosition_Children;

f32 M13_Wheelchairguy_RunToPosition(ScriptState *pSS) {
    struct {
        f32 word0;
        f32 word1;
        f32 word2;
    } messageData;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_RunToPosition_Frame *frame;
    const volatile Alllevels_Basefunc_RunToPosition_Frame *vframe;
    LocalVarEntry *child;
    f32 callResult;
    u32 resume;
    M13_Wheelchairguy_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_RunToPosition_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_RunToPosition_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M13_Wheelchairguy_RunToPosition_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_RunToPosition_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame *)pFrame->m_pNextVariables)->multiplier = 2.0f;
        callResult = __ob_rt_alien_call(pSS, pScriptVariables->wheelchairScript, pFrame, 2U, &M13_Wheelchairguy_SetMoveSpeedMultiplier_fc);
        return callResult;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 3:
        messageData.word0 = vframe->destination.x;
        messageData.word1 = vframe->destination.y;
        messageData.word2 = vframe->destination.z;
        SF.SendCommand(pScriptVariables->chairGeom, MSG_walktoposcommand, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        messageData.word0 = vframe->destination.x;
        messageData.word1 = vframe->destination.y;
        messageData.word2 = vframe->destination.z;
        SF.SendCommand(pScriptVariables->waypointListener, MSG_walktoposcommand, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        *(s8 *)&frame->frameFlags = 1;
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    callResult = __ob_rt_return(pSS);
    return callResult;
}

typedef union {
    LocalVarEntry header;
    M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame M13_Wheelchairguy_SetMoveSpeedMultiplier;
} M13_Wheelchairguy_RunToLocation_Children;

f32 M13_Wheelchairguy_RunToLocation(ScriptState *pSS) {
    s32 messageData;
    s32 messageData2;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_RunToLocation_Frame *frame;
    const volatile Alllevels_Basefunc_RunToLocation_Frame *vframe;
    LocalVarEntry *child;
    f32 callResult;
    u32 resume;
    M13_Wheelchairguy_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_RunToLocation_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_RunToLocation_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M13_Wheelchairguy_RunToLocation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_RunToLocation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame *)pFrame->m_pNextVariables)->multiplier = 2.0f;
        callResult = __ob_rt_alien_call(pSS, *(u32 *)&pScriptVariables->wheelchairScript, pFrame, 2U, &M13_Wheelchairguy_SetMoveSpeedMultiplier_fc);
        return callResult;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 3:
        messageData = vframe->target;
        SF.SendCommand(*(u32 *)&pScriptVariables->chairGeom, MSG_walktorefcommand, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        messageData2 = vframe->target;
        SF.SendCommand(*(u32 *)&pScriptVariables->waypointListener, MSG_walktorefcommand, &messageData2, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        *(s8 *)&frame->resultWord = 1;
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    callResult = __ob_rt_return(pSS);
    return callResult;
}

void M13_Wheelchairguy_StaticImports(ScriptState *pSS) {
}

void M13_Wheelchairguy_Initialize(void) {
}

f32 M13_Wheelchairguy_IdleTurnState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 timeoutSeconds;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_TurnByAngle)->m_lInputSize;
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
    case 2:
    case 3:
    case 6:
        timeoutSeconds = 0.0f;
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile Alllevels_Human_TurnByAngle_Frame *)pFrame->m_pNextVariables)->angleArg = (f32)ScriptImports.Engine__Randomrange(-0x5A, 0x5A);
        ((volatile Alllevels_Human_TurnByAngle_Frame *)pFrame->m_pNextVariables)->quick = 0;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_TurnByAngle));
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        timeoutSeconds = (ScriptImports.Engine__Random() * 5.0f) + 3.0f;
        return timeoutSeconds;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        timeoutSeconds = 0.0f;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M13_Wheelchairguy_ChooseIdleStateFromPathFollower(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile REF pathFollower;
    } PathFollowerFrame;
    LocalVarEntry *pFrame;
    const char *controllerName;
    M13_Wheelchairguy_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        controllerName = "PathFollower";
        if (ScriptImports.Scene__Objecthascontroller(pSS->m_rThis, controllerName)) {
            PathFollowerFrame *path = (PathFollowerFrame *)pFrame;
            path->pathFollower = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, controllerName);
            if (ScriptImports.Pathfollower__Ispathfollowervalid(path->pathFollower)) {
                variables->idleState = &Alllevels_Basefunc_FollowPathState;
            } else {
                variables->idleState = &M13_Wheelchairguy_state7;
            }
        } else {
            variables->idleState = &M13_Wheelchairguy_state7;
        }
        variables->turnTowardSource = &M13_Wheelchairguy_state6;
        variables->approachSource = &M13_Wheelchairguy_RunToCarSlot27State;
        variables->protectDoor = &M13_Wheelchairguy_RunToCarDirectState;
        variables->respondToThreat = &M13_Wheelchairguy_RunToCarSlot28State;
        variables->objectInteraction = &M13_Wheelchairguy_StartRunToCarState;
    }
    return __ob_rt_return(pSS);
}
typedef union {
    Alllevels_Basefunc_IsObjectInFront_Frame Alllevels_Human_IsObjectInFront;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_FireWeaponWithPrecision_Frame Alllevels_Human_FireWeaponWithPrecision;
} M13_Wheelchairguy_AimAndFireAtTarget_Children;

f32 M13_Wheelchairguy_AimAndFireAtTarget(ScriptState *pSS) {
    typedef struct TargetHandle *TargetRef;
    typedef struct {
        u32 baseFlags;
        u8 beforeTarget[SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, target) - SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, lastVisualFlags)];
        SC_POINTER_TYPED_WORD(TargetRef) target;
        u8 beforeHumanFlags[SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, actorFlags) - SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, perception)];
        u32 humanFlags;
        u8 beforeAimTimer[SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, aimCooldown) - SC_MEMBER_OFFSET(M13_Wheelchairguy_Variables, seatIndex)];
        f32 aimTimer;
    } WheelchairShootVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 losResult;
    } WheelchairShootFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        SC_POINTER_TYPED_WORD(TargetRef) target;
    } LineOfSightArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        SC_POINTER_SLOT(TargetRef) target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 burstCount;
        f32 duration;
    } FireBurstArguments;
    typedef char check_wc_f184[(sizeof(void *) != 4 ||
                                   (sizeof(WheelchairShootVariables) == 0x1A4 && sizeof(LineOfSightArguments) == 0x1C &&
                                       sizeof(FireBurstArguments) == 0x1C))
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    WheelchairShootVariables *variables = pSS->m_pScriptVariables;
    WheelchairShootFrame *frame = (WheelchairShootFrame *)pFrame;
    volatile WheelchairShootFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_Wheelchairguy_AimAndFireAtTarget_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_AimAndFireAtTarget_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((LineOfSightArguments *)pFrame->m_pNextVariables)->target = variables->target;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_IsObjectInFront_fc);
        return SC_CONTINUE;
    case 2:
        vframe->losResult.b0 = ((const LineOfSightArguments *)pFrame->m_pNextVariables)->result.b0;
        if ((variables->baseFlags & 0x4000U) != 0U && vframe->losResult.b0) {
            if (0.8f < ScriptImports.Engine__Random()) {
                if ((variables->humanFlags & 0x8000U) == 0U) {
                    volatile LookAtArguments *lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
                    lookArgs->target = variables->target;
                    lookArgs->mode = 0;
                    __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
                    return SC_CONTINUE;
                }
            case 3:
                variables->aimTimer = 2.0f;
                if ((variables->humanFlags & 0x8000U) != 0U && ScriptImports.Zhm3Actor__Isaiminposition(pSS->m_rThis) != 0) {
                    volatile FireBurstArguments *fireArgs = (volatile FireBurstArguments *)pFrame->m_pNextVariables;
                    fireArgs->burstCount = 1;
                    fireArgs->duration = 5.0f;
                    __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_FireWeaponWithPrecision_fc);
                    return SC_CONTINUE;
                }
            }
        case 4:
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        } else {
            if ((variables->humanFlags & 0x8000U) != 0U) {
                volatile LookAtArguments *lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
                lookArgs->target = 0;
                lookArgs->mode = 0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AimWeaponAtObject_fc);
                return SC_CONTINUE;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.0f;
        }
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_WalkToWheelchairState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->wheelchairScript = SF.FindScriptStateByRef(pScriptVariables->chairGeom, "m13.wheelchair");
    }
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_WalkToWheelchairState_run(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    u16 inputSize;
    M13_Wheelchairguy_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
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
        pFrame->m_lFunctionIndex = 2;
        return 20.0f;
    case 2:
        messageData = 0;
        SF.SendCommand(pScriptVariables->walkTarget, MSG_walktorefcommand, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        if (pFrame->m_lNextVariablesSize != 0) {
            SF.Free(pFrame->m_pNextVariables);
            pFrame->m_pNextVariables = NULL;
        }
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M13_Wheelchairguy_StopMovement(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->runToPositionActive = 0;
        SF.SendCommand(pScriptVariables->chairGeom, MSG_pathcanceled, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_RunToCarSlot27State_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Wheelchairguy_RunToCarState;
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

f32 M13_Wheelchairguy_RunToCarDirectState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Wheelchairguy_RunToCarState;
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

typedef union {
    LocalVarEntry header;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    SendDamagePerception_Frame SendDamagePerception;
    ScriptStateTransitionFrame stateChange;
} M13_Wheelchairguy_ApplyDamage_Children;

f32 M13_Wheelchairguy_ApplyDamage(ScriptState *pSS) {
    typedef enum {
        DeathSeverity_High = 2
    } DeathSeverity;
    typedef enum {
        DeathEvent_Killed = 11
    } DeathEventId;
    typedef struct {
        LocalVarEntry header;
        REF attacker;
    } HarmReactArguments;

    u16 frameSize = sizeof(M13_Wheelchairguy_ApplyDamage_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    M13_Wheelchairguy_ApplyDamage_Frame *frame = (M13_Wheelchairguy_ApplyDamage_Frame *)pFrame;
    volatile M13_Wheelchairguy_ApplyDamage_Frame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 vSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToHit)->m_lInputSize;
        if (frameSize < vSize) {
            frameSize = vSize;
        }
        LocalVarEntry *next = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->idleState = &M13_Wheelchairguy_IdleTurnState;
        variables->approachSource = &M13_Wheelchairguy_IdleTurnState;
        variables->protectDoor = &M13_Wheelchairguy_AttackHitmanState;
        variables->perception.level = eInterestlevel_Suspicious;
        variables->respondToThreat = &M13_Wheelchairguy_AttackHitmanState;
        variables->objectInteraction = &M13_Wheelchairguy_AttackHitmanState;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (frame->damage == 0) {
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            break;
        }
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToHit));
        return SC_CONTINUE;
    case 2:
        frame->remainingHealth = ScriptImports.Zhm3Actor__Takedamage(pSS->m_rThis, vframe->damage);
        if (vframe->remainingHealth <= 0.0f) {
            variables->killer = vframe->attacker;
            pSS->m_Flags |= SC_NO_MESSAGES;
            ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
            if (vframe->damageType == Alllevels_Basefunc_savedDamageCloseCombat ||
                vframe->damageType == Alllevels_Basefunc_savedDamageCutThroat ||
                vframe->damageType == Alllevels_Basefunc_savedDamageStrangulate ||
                vframe->damageType == Alllevels_Basefunc_savedDamageStrangleInElevator ||
                vframe->damageType == Alllevels_Basefunc_savedDamageUnarmed) {
                ScriptImports.Silevelcontrol__Incclosecombatkill();
            } else if (vframe->damage != 1000) {
                ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_DIE, eAudioEvent_DIE);
            }
            if (variables->characterType == 3 && ScriptImports.Hm3Weapon__Issniper(vframe->weapon) != 0) {
                ScriptImports.Silevelcontrol__Inctargetssniped();
            }
            ScriptImports.Silevelcontrol__Weaponused(vframe->weapon, pSS->m_rThis);
            {
                REF self = pSS->m_rThis;
                volatile Alllevels_Perceptionconverter_StorePerception_Frame *deathArgs = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
                deathArgs->type = DeathEvent_Killed;
                deathArgs->level = DeathSeverity_High;
                deathArgs->target = self;
                deathArgs->info = ePerceptionInfo_NONE;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_StorePerception_fc);
            return SC_CONTINUE;
        } else {
            if (vframe->reaction != 2) {
                ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAINSEVERE, eAudioEvent_PAIN);
            } else {
                ScriptImports.Zhm3Actor__Playactorspeech(pSS->m_rThis, eAudioType_PAIN, eAudioEvent_PAIN);
            }
            ScriptImports.Silevelcontrol__Characterharmed(pSS->m_rThis);
            ((HarmReactArguments *)pFrame->m_pNextVariables)->attacker = vframe->attacker;
            __ob_rt_call(pSS, pFrame, 5, &SendDamagePerception_fc);
            return SC_CONTINUE;
        }
    case 3:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
            ((STATECONTROLLER *const *)pSS->m_pCreator->m_pStatesVirtualTable)[VState_DieWithChairState];
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    case 5:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_RunToCarSlot28State_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Wheelchairguy_RunToCarState;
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

f32 M13_Wheelchairguy_TurnByAngle(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15[3];
        f32 value;
    } WheelchairForwardFrame;

    u16 nextSize = 0;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    WheelchairForwardFrame *frame = (WheelchairForwardFrame *)pFrame;
    volatile WheelchairForwardFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        REF alien = variables->wheelchairScript;
        if (alien != 0) {
            nextSize = SF.GetAlienVirtualTableEntry(alien, AlienTurnActorByAngleOffset)->m_lInputSize;
        }
        if (nextSize != 0) {
            LocalVarEntry *next = SF.Alloc(nextSize);
            pFrame->m_pNextVariables = next;
            if (next == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = nextSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        const FUNCTIONCONTROLLER *alienFn = SF.GetAlienVirtualTableEntry(variables->wheelchairScript, AlienTurnActorByAngleOffset);
        if (variables->wheelchairScript != 0) {
            u16 neededSize = alienFn->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < neededSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, neededSize);
            }
        }
        {
            f32 val = vframe->value;
            volatile WheelchairForwardFrame *args = (volatile WheelchairForwardFrame *)pFrame->m_pNextVariables;
            args->value = val;
            args->flags.b0 = vframe->flags.b0;
        }
        return __ob_rt_alien_call(pSS, variables->wheelchairScript, pFrame, 2U, alienFn);
    }
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

void M13_Wheelchairguy_UnpackResources(ScriptState *pSS) {
}

void M13_Wheelchairguy_UnpackStaticResources(ScriptState *pSS) {
}

f32 M13_Wheelchairguy_WalkToApproachTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Wheelchairguy_WalkToApproachTargetState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M13_Wheelchairguy_WalkToApproachTargetState_run_Children;

f32 M13_Wheelchairguy_WalkToApproachTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M13_Wheelchairguy_WalkToApproachTargetState_run_Frame *vframe;
    LocalVarEntry *child;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M13_Wheelchairguy_WalkToApproachTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Wheelchairguy_WalkToApproachTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_WalkToApproachTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->approachTarget;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        vframe->walkResult = *(volatile s32 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        return 5.0f;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M13_Wheelchairguy_ApproachTargetState;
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

f32 M13_Wheelchairguy_ApproachTargetState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Wheelchairguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Wheelchairguy_ApproachTargetState;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Wheelchairguy_ApproachTargetState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    enum { BehaviorSlot = 3,
        MinimumFrameSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M13_Wheelchairguy_ApproachTargetState_run_Frame *vframe = (volatile M13_Wheelchairguy_ApproachTargetState_run_Frame *)pFrame;
    M13_Wheelchairguy_Variables *variables = pSS->m_pScriptVariables;
    u16 frameSize = MinimumFrameSize;
    u16 behaviorInputSize;
    LocalVarEntry *allocated;
    volatile ApproachArguments *approach;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        behaviorInputSize = SC_VIRTUAL_FUNCTION(pSS, BehaviorSlot)->m_lInputSize;
        if (frameSize < behaviorInputSize) {
            frameSize = behaviorInputSize;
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
        approach->target = ((uptr)variables->approachTarget);
        approach->callback = NULL;
        approach->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        vframe->approachResult =
            ((const volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
        return 5.0f;
    case 3:
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, BehaviorSlot));
        return SC_CONTINUE;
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
    LocalVarEntry header;
    M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame M13_Wheelchairguy_SetMoveSpeedMultiplier;
} M13_Wheelchairguy_WalkToPosition_Children;

f32 M13_Wheelchairguy_WalkToPosition(ScriptState *pSS) {
    struct {
        f32 word0;
        f32 word1;
        f32 word2;
    } messageData;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_WalkToPosition_Frame *frame;
    const volatile Alllevels_Basefunc_WalkToPosition_Frame *vframe;
    LocalVarEntry *child;
    f32 callResult;
    u32 resume;
    M13_Wheelchairguy_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_WalkToPosition_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_WalkToPosition_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M13_Wheelchairguy_WalkToPosition_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_WalkToPosition_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame *)pFrame->m_pNextVariables)->multiplier = 0.8f;
        callResult = __ob_rt_alien_call(pSS, pScriptVariables->wheelchairScript, pFrame, 2U, &M13_Wheelchairguy_SetMoveSpeedMultiplier_fc);
        return callResult;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 3:
        messageData.word0 = vframe->destination.x;
        messageData.word1 = vframe->destination.y;
        messageData.word2 = vframe->destination.z;
        SF.SendCommand(pScriptVariables->chairGeom, MSG_walktoposcommand, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        messageData.word0 = vframe->destination.x;
        messageData.word1 = vframe->destination.y;
        messageData.word2 = vframe->destination.z;
        SF.SendCommand(pScriptVariables->waypointListener, MSG_walktoposcommand, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        *(s8 *)&frame->frameFlags = 1;
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    callResult = __ob_rt_return(pSS);
    return callResult;
}

typedef union {
    LocalVarEntry header;
    M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame M13_Wheelchairguy_SetMoveSpeedMultiplier;
} M13_Wheelchairguy_WalkToLocation_Children;

f32 M13_Wheelchairguy_WalkToLocation(ScriptState *pSS) {
    s32 messageData;
    s32 messageData2;
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_WalkToLocation_Frame *frame;
    const volatile Alllevels_Basefunc_WalkToLocation_Frame *vframe;
    LocalVarEntry *child;
    f32 callResult;
    u32 resume;
    M13_Wheelchairguy_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Basefunc_WalkToLocation_Frame *)pFrame;
    vframe = (const volatile Alllevels_Basefunc_WalkToLocation_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    pScriptVariables = pSS->m_pScriptVariables;
    switch (resume) {
    case 0:
        child = SF.Alloc(sizeof(M13_Wheelchairguy_WalkToLocation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Wheelchairguy_WalkToLocation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M13_Wheelchairguy_SetMoveSpeedMultiplier_Frame *)pFrame->m_pNextVariables)->multiplier = 0.8f;
        callResult = __ob_rt_alien_call(pSS, *(u32 *)&pScriptVariables->wheelchairScript, pFrame, 2U, &M13_Wheelchairguy_SetMoveSpeedMultiplier_fc);
        return callResult;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResetPathStatus_fc);
        return SC_CONTINUE;
    case 3:
        messageData = vframe->target;
        SF.SendCommand(*(u32 *)&pScriptVariables->chairGeom, MSG_walktorefcommand, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        messageData2 = vframe->target;
        SF.SendCommand(*(u32 *)&pScriptVariables->waypointListener, MSG_walktorefcommand, &messageData2, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        *(s8 *)&frame->frameFlags = 1;
        break;
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    callResult = __ob_rt_return(pSS);
    return callResult;
}
