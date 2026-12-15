#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "payloads.h"
#include "module-support.h"
#include "Alllevels_Basefunc.h"

#define M08_BOATBOSS_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 bossFlags; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 itemPlaced : 1; \
            u8 flag2DC_2 : 1; \
            u8 flag2DC_3 : 1; \
            u8 vipWaiterCalled : 1; \
            u8 upperBodyHoldDisabled : 1; \
            u8 waiterToldToStay : 1; \
            u8 flag2DC_7 : 1; \
            u8 flag2DC_8 : 1; \
            u8 : 7; \
            s8 bossSubState; \
            u8 : 8; \
        }; \
    }; \
    s32 callCount; \
    f32 lastCallTime; \
    s32 unknown2E8; \
    REF target3; \
    REF importedRef2F0; \
    s32 firstTriggerArea; \
    REF lookTarget; \
    REF checkZone; \
    REF walkPoint; \
    REF hallWaiter; \
    REF importedRef308; \
    REF importedRef30C; \
    s32 secondTriggerArea; \
    REF importedRef314; \
    REF importedRef318; \
    REF importedRef31C; \
    REF vipWaiter; \
    REF importedRef324; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state10NextState; \
    REF bossWaypoint; \
    REF importedRef330; \
    REF importedRef334; \
    REF importedRef338; \
    REF importedRef33C; \
    anim eatCakeAnim; \
    anim animFollowUp; \
    anim animGrowl; \
    anim spankWaiterAnim;

typedef struct {
    M08_BOATBOSS_VARIABLES
} M08_Boatboss_Variables;
typedef char check_m08_boatboss_variables[(sizeof(void *) != 4 || sizeof(M08_Boatboss_Variables) == 0x348) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
} M08_Boatboss_CancelWaiterSpank_Frame;
typedef char check_m08_boatboss_cancelwaiterspank_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_CancelWaiterSpank_Frame) == 0x18) ? 1 : -1];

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
    REF zone;
} M08_Boatboss_CheckItemInfected_Frame;
typedef char check_m08_boatboss_checkiteminfected_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_CheckItemInfected_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKTRESPASSWARNING_ARGUMENTS
} M08_Boatboss_SpeakTrespassWarning_Frame;
typedef char check_m08_boatboss_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M08_Boatboss_CallVipWaiterState_run_Frame;
typedef char check_m08_boatboss_callvipwaiterstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_CallVipWaiterState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M08_Boatboss_GrowlIdleState_run_Frame;
typedef char check_m08_boatboss_growlidlestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_GrowlIdleState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 speechResult;
} M08_Boatboss_CallHitmanToBossState_run_Frame;
typedef char check_m08_boatboss_callhitmantobossstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_CallHitmanToBossState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 walkResult;
} M08_Boatboss_ApproachHitmanState_run_Frame;
typedef char check_m08_boatboss_approachhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_ApproachHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 outcome;
    u8 unknown15[3];
    s32 speechHandle;
    s32 pathResult;
} M08_Boatboss_WaitForHitmanToComeState_run_Frame;
typedef char check_m08_boatboss_waitforhitmantocomestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_WaitForHitmanToComeState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 followResult;
    s32 speechResult;
} M08_Boatboss_FollowHitmanState_run_Frame;
typedef char check_m08_boatboss_followhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_FollowHitmanState_run_Frame) == 0x20) ? 1 : -1];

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
    u8 unknown18[4];
} M08_Boatboss_CloseDoorState_run_Frame;
typedef char check_m08_boatboss_closedoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_CloseDoorState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[12];
} M08_Boatboss_RunAndCloseDoorState_run_Frame;
typedef char check_m08_boatboss_runandclosedoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_RunAndCloseDoorState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waiterScript;
} M08_Boatboss_SpankWaiterState_destroy_Frame;
typedef char check_m08_boatboss_spankwaiterstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_SpankWaiterState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 hallWaiterScript;
    s32 walkResult;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    u32 target3;
} M08_Boatboss_SpankWaiterState_run_Frame;
typedef char check_m08_boatboss_spankwaiterstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Boatboss_SpankWaiterState_run_Frame) == 0x38) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ArriveAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ReactToHit_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_UseAtWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_CheckWaypointUsable_fc;
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForIdleAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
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
extern const FUNCTIONCONTROLLER M08_Bosshallwaiter_PlayGetSpankedAnimation_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_Grumble;
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M08_Boatboss_CheckItemInfected_fc;
const FUNCTIONCONTROLLER M08_Boatboss_root_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_GrowlIdleState_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_GrowlIdleState_destroy_fc;
const FUNCTIONCONTROLLER M08_Boatboss_GrowlIdleState_run_fc;
const STATECONTROLLER M08_Boatboss_GrowlIdleState;
const FUNCTIONCONTROLLER M08_Boatboss_CallHitmanToBossState_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_CallHitmanToBossState_destroy_fc;
const FUNCTIONCONTROLLER M08_Boatboss_ApproachHitmanState_run_fc;
const STATECONTROLLER M08_Boatboss_ApproachHitmanState;
const FUNCTIONCONTROLLER M08_Boatboss_CallHitmanToBossState_run_fc;
const STATECONTROLLER M08_Boatboss_CallHitmanToBossState;
const FUNCTIONCONTROLLER M08_Boatboss_WaitForHitmanToComeState_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_WaitForHitmanToComeState_destroy_fc;
const FUNCTIONCONTROLLER M08_Boatboss_WaitForHitmanToComeState_run_fc;
const STATECONTROLLER M08_Boatboss_WaitForHitmanToComeState;
const FUNCTIONCONTROLLER M08_Boatboss_FollowHitmanState_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_FollowHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M08_Boatboss_FollowHitmanState_run_fc;
const STATECONTROLLER M08_Boatboss_FollowHitmanState;
const FUNCTIONCONTROLLER M08_Boatboss_CloseDoorState_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_CloseDoorState_run_fc;
const STATECONTROLLER M08_Boatboss_CloseDoorState;
const FUNCTIONCONTROLLER M08_Boatboss_TellWaiterToStayState_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_TellWaiterToStayState_destroy_fc;
const FUNCTIONCONTROLLER M08_Boatboss_TellWaiterToStayState_run_fc;
const STATECONTROLLER M08_Boatboss_TellWaiterToStayState;
const FUNCTIONCONTROLLER M08_Boatboss_RunAndCloseDoorState_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_RunAndCloseDoorState_run_fc;
const STATECONTROLLER M08_Boatboss_RunAndCloseDoorState;
const FUNCTIONCONTROLLER M08_Boatboss_InitializeFollowPath_fc;
const FUNCTIONCONTROLLER M08_Boatboss_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M08_Boatboss_OnStandUp_fc;
const FUNCTIONCONTROLLER M08_Boatboss_SpeakTrespassWarning_fc;
const FUNCTIONCONTROLLER M08_Boatboss_root_run_fc;
const STATECONTROLLER M08_Boatboss_root;
const FUNCTIONCONTROLLER M08_Boatboss_CancelWaiterSpank_fc;
const FUNCTIONCONTROLLER M08_Boatboss_SpankWaiterState_destroy_fc;
const FUNCTIONCONTROLLER M08_Boatboss_SpankWaiterState_run_fc;
const STATECONTROLLER M08_Boatboss_SpankWaiterState;
const FUNCTIONCONTROLLER M08_Boatboss_CallVipWaiterState_enter_fc;
const FUNCTIONCONTROLLER M08_Boatboss_CallVipWaiterState_destroy_fc;
const FUNCTIONCONTROLLER M08_Boatboss_CallVipWaiterState_run_fc;
const STATECONTROLLER M08_Boatboss_CallVipWaiterState;
const FUNCTIONCONTROLLER M08_Boatboss_SendWaiterSpankCanceled_fc;
f32 M08_Boatboss_CheckItemInfected(ScriptState *pSS);
f32 M08_Boatboss_root_enter(ScriptState *pSS);
f32 M08_Boatboss_GrowlIdleState_enter(ScriptState *pSS);
f32 M08_Boatboss_GrowlIdleState_destroy(ScriptState *pSS);
f32 M08_Boatboss_GrowlIdleState_run(ScriptState *pSS);
f32 M08_Boatboss_CallHitmanToBossState_enter(ScriptState *pSS);
f32 M08_Boatboss_CallHitmanToBossState_destroy(ScriptState *pSS);
f32 M08_Boatboss_ApproachHitmanState_run(ScriptState *pSS);
void M08_Boatboss_ApproachHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_ApproachHitmanState_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_ApproachHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Boatboss_CallHitmanToBossState_run(ScriptState *pSS);
f32 M08_Boatboss_WaitForHitmanToComeState_enter(ScriptState *pSS);
f32 M08_Boatboss_WaitForHitmanToComeState_destroy(ScriptState *pSS);
f32 M08_Boatboss_WaitForHitmanToComeState_run(ScriptState *pSS);
f32 M08_Boatboss_FollowHitmanState_enter(ScriptState *pSS);
f32 M08_Boatboss_FollowHitmanState_destroy(ScriptState *pSS);
f32 M08_Boatboss_FollowHitmanState_run(ScriptState *pSS);
void M08_Boatboss_Imports(ScriptState *pSS);
f32 M08_Boatboss_CloseDoorState_enter(ScriptState *pSS);
f32 M08_Boatboss_CloseDoorState_run(ScriptState *pSS);
f32 M08_Boatboss_TellWaiterToStayState_enter(ScriptState *pSS);
f32 M08_Boatboss_TellWaiterToStayState_destroy(ScriptState *pSS);
f32 M08_Boatboss_TellWaiterToStayState_run(ScriptState *pSS);
f32 M08_Boatboss_RunAndCloseDoorState_enter(ScriptState *pSS);
f32 M08_Boatboss_RunAndCloseDoorState_run(ScriptState *pSS);
void M08_Boatboss_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_on_m08_comeandsaluteme(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_on_m08_illwaitforyoutospankme(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Boatboss_InitializeFollowPath(ScriptState *pSS);
f32 M08_Boatboss_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M08_Boatboss_OnStandUp(ScriptState *pSS);
void M08_Boatboss_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Boatboss_SpeakTrespassWarning(ScriptState *pSS);
f32 M08_Boatboss_root_run(ScriptState *pSS);
void M08_Boatboss_StaticImports(ScriptState *pSS);
void M08_Boatboss_Initialize(void);
f32 M08_Boatboss_CancelWaiterSpank(ScriptState *pSS);
f32 M08_Boatboss_SpankWaiterState_destroy(ScriptState *pSS);
void M08_Boatboss_SpankWaiterState_on_m08_waiterspankcanceled(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_SpankWaiterState_on_pathcanceled(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_SpankWaiterState_on_patherror(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_SpankWaiterState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Boatboss_SpankWaiterState_run(ScriptState *pSS);
f32 M08_Boatboss_CallVipWaiterState_enter(ScriptState *pSS);
f32 M08_Boatboss_CallVipWaiterState_destroy(ScriptState *pSS);
void M08_Boatboss_CallVipWaiterState_on_m08_impissingcomeandsee(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Boatboss_CallVipWaiterState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Boatboss_CallVipWaiterState_run(ScriptState *pSS);
void M08_Boatboss_UnpackResources(ScriptState *pSS);
void M08_Boatboss_UnpackStaticResources(ScriptState *pSS);
f32 M08_Boatboss_SendWaiterSpankCanceled(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_Boatboss_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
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
    &M08_Boatboss_InitializeFollowPath_fc,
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
    &Alllevels_Human_PlaySeatedAnimation_fc,
    &M08_Boatboss_DisableUpperBodyHoldAnimations_fc,
    &M08_Boatboss_OnStandUp_fc,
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
    &M08_Boatboss_SpeakTrespassWarning_fc,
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
};
static const STATECONTROLLER *const M08_Boatboss_virtual_states[] = {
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
    &M08_Boatboss_TellWaiterToStayState,
    &M08_Boatboss_RunAndCloseDoorState,
    &M08_Boatboss_GrowlIdleState,
    &M08_Boatboss_FollowHitmanState,
};
const FUNCTIONCONTROLLER M08_Boatboss_CheckItemInfected_fc = { M08_Boatboss_CheckItemInfected, sizeof(M08_Boatboss_CheckItemInfected_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_root_enter_fc = { M08_Boatboss_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_GrowlIdleState_enter_fc = { M08_Boatboss_GrowlIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_GrowlIdleState_destroy_fc = { M08_Boatboss_GrowlIdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_GrowlIdleState_run_fc = { M08_Boatboss_GrowlIdleState_run, sizeof(M08_Boatboss_GrowlIdleState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_GrowlIdleState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CallHitmanToBossState_enter_fc = { M08_Boatboss_CallHitmanToBossState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CallHitmanToBossState_destroy_fc = { M08_Boatboss_CallHitmanToBossState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_ApproachHitmanState_run_fc = { M08_Boatboss_ApproachHitmanState_run, sizeof(M08_Boatboss_ApproachHitmanState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_ApproachHitmanState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CallHitmanToBossState_run_fc = { M08_Boatboss_CallHitmanToBossState_run, sizeof(M08_Boatboss_CallHitmanToBossState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_CallHitmanToBossState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_WaitForHitmanToComeState_enter_fc = { M08_Boatboss_WaitForHitmanToComeState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_WaitForHitmanToComeState_destroy_fc = { M08_Boatboss_WaitForHitmanToComeState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_WaitForHitmanToComeState_run_fc = { M08_Boatboss_WaitForHitmanToComeState_run, sizeof(M08_Boatboss_WaitForHitmanToComeState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_WaitForHitmanToComeState_run_Frame, outcome), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_FollowHitmanState_enter_fc = { M08_Boatboss_FollowHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_FollowHitmanState_destroy_fc = { M08_Boatboss_FollowHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_FollowHitmanState_run_fc = { M08_Boatboss_FollowHitmanState_run, sizeof(M08_Boatboss_FollowHitmanState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_FollowHitmanState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CloseDoorState_enter_fc = { M08_Boatboss_CloseDoorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CloseDoorState_run_fc = { M08_Boatboss_CloseDoorState_run, sizeof(M08_Boatboss_CloseDoorState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_CloseDoorState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_TellWaiterToStayState_enter_fc = { M08_Boatboss_TellWaiterToStayState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_TellWaiterToStayState_destroy_fc = { M08_Boatboss_TellWaiterToStayState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_TellWaiterToStayState_run_fc = { M08_Boatboss_TellWaiterToStayState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_RunAndCloseDoorState_enter_fc = { M08_Boatboss_RunAndCloseDoorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_RunAndCloseDoorState_run_fc = { M08_Boatboss_RunAndCloseDoorState_run, sizeof(M08_Boatboss_RunAndCloseDoorState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_RunAndCloseDoorState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_InitializeFollowPath_fc = { M08_Boatboss_InitializeFollowPath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_DisableUpperBodyHoldAnimations_fc = { M08_Boatboss_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_OnStandUp_fc = { M08_Boatboss_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_SpeakTrespassWarning_fc = { M08_Boatboss_SpeakTrespassWarning, sizeof(M08_Boatboss_SpeakTrespassWarning_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_root_run_fc = { M08_Boatboss_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CancelWaiterSpank_fc = { M08_Boatboss_CancelWaiterSpank, sizeof(M08_Boatboss_CancelWaiterSpank_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_SpankWaiterState_destroy_fc = { M08_Boatboss_SpankWaiterState_destroy, sizeof(M08_Boatboss_SpankWaiterState_destroy_Frame), SC_LOCALS_SIZE(M08_Boatboss_SpankWaiterState_destroy_Frame, waiterScript), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_SpankWaiterState_run_fc = { M08_Boatboss_SpankWaiterState_run, sizeof(M08_Boatboss_SpankWaiterState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_SpankWaiterState_run_Frame, hallWaiterScript), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CallVipWaiterState_enter_fc = { M08_Boatboss_CallVipWaiterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CallVipWaiterState_destroy_fc = { M08_Boatboss_CallVipWaiterState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Boatboss_CallVipWaiterState_run_fc = { M08_Boatboss_CallVipWaiterState_run, sizeof(M08_Boatboss_CallVipWaiterState_run_Frame), SC_LOCALS_SIZE(M08_Boatboss_CallVipWaiterState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M08_Boatboss_SendWaiterSpankCanceled_fc = { M08_Boatboss_SendWaiterSpankCanceled, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M08_Boatboss_root = { &M08_Boatboss_root_run_fc, &M08_Boatboss_root_enter_fc, 0, 0, M08_Boatboss_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M08_Boatboss_GrowlIdleState = { &M08_Boatboss_GrowlIdleState_run_fc, &M08_Boatboss_GrowlIdleState_enter_fc, &M08_Boatboss_GrowlIdleState_destroy_fc, 0, M08_Boatboss_functions, 2, 6, &M08_Boatboss_root, 0 };
const STATECONTROLLER M08_Boatboss_ApproachHitmanState = { &M08_Boatboss_ApproachHitmanState_run_fc, 0, 0, M08_Boatboss_ApproachHitmanState_messages, M08_Boatboss_functions, 3, 6, &M08_Boatboss_CallHitmanToBossState, 0 };
const STATECONTROLLER M08_Boatboss_CallHitmanToBossState = { &M08_Boatboss_CallHitmanToBossState_run_fc, &M08_Boatboss_CallHitmanToBossState_enter_fc, &M08_Boatboss_CallHitmanToBossState_destroy_fc, M08_Boatboss_ApproachHitmanState_messages, M08_Boatboss_functions, 2, 6, &M08_Boatboss_root, 0 };
const STATECONTROLLER M08_Boatboss_WaitForHitmanToComeState = { &M08_Boatboss_WaitForHitmanToComeState_run_fc, &M08_Boatboss_WaitForHitmanToComeState_enter_fc, &M08_Boatboss_WaitForHitmanToComeState_destroy_fc, M08_Boatboss_ApproachHitmanState_messages, M08_Boatboss_functions, 3, 6, &M08_Boatboss_CallHitmanToBossState, 0 };
const STATECONTROLLER M08_Boatboss_FollowHitmanState = { &M08_Boatboss_FollowHitmanState_run_fc, &M08_Boatboss_FollowHitmanState_enter_fc, &M08_Boatboss_FollowHitmanState_destroy_fc, 0, M08_Boatboss_functions, 2, 6, &M08_Boatboss_root, 0 };
const STATECONTROLLER M08_Boatboss_CloseDoorState = { &M08_Boatboss_CloseDoorState_run_fc, &M08_Boatboss_CloseDoorState_enter_fc, 0, 0, M08_Boatboss_functions, 2, 6, &M08_Boatboss_root, 0 };
const STATECONTROLLER M08_Boatboss_TellWaiterToStayState = { &M08_Boatboss_TellWaiterToStayState_run_fc, &M08_Boatboss_TellWaiterToStayState_enter_fc, &M08_Boatboss_TellWaiterToStayState_destroy_fc, 0, M08_Boatboss_functions, 2, 6, &M08_Boatboss_root, 0 };
const STATECONTROLLER M08_Boatboss_RunAndCloseDoorState = { &M08_Boatboss_RunAndCloseDoorState_run_fc, &M08_Boatboss_RunAndCloseDoorState_enter_fc, 0, 0, M08_Boatboss_functions, 2, 6, &M08_Boatboss_root, 0 };
const STATECONTROLLER M08_Boatboss_SpankWaiterState = { &M08_Boatboss_SpankWaiterState_run_fc, 0, &M08_Boatboss_SpankWaiterState_destroy_fc, M08_Boatboss_SpankWaiterState_messages, M08_Boatboss_functions, 2, 6, &M08_Boatboss_root, 0 };
const STATECONTROLLER M08_Boatboss_CallVipWaiterState = { &M08_Boatboss_CallVipWaiterState_run_fc, &M08_Boatboss_CallVipWaiterState_enter_fc, &M08_Boatboss_CallVipWaiterState_destroy_fc, M08_Boatboss_CallVipWaiterState_messages, M08_Boatboss_functions, 2, 6, &M08_Boatboss_root, 0 };
static const SCRIPTIMPORT M08_Boatboss_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_Boatboss_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 callsMade;
    u8 unknown4[56];
} M08_Boatboss_WaitForHitmanToComeState_Variables;
typedef char check_m08_boatboss_waitforhitmantocomestate_variables[(sizeof(void *) != 4 || sizeof(M08_Boatboss_WaitForHitmanToComeState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M08_Boatboss_WaitForHitmanToComeState_Variables waitForHitmanToComeState;
    Alllevels_Guard_StateVariables inherited;
} M08_Boatboss_StateVariables;

const SCRIPTCREATOR __ob_script_M08_Boatboss = {
    "M08_Boatboss",
    sizeof(M08_Boatboss_Variables),
    sizeof(M08_Boatboss_StateVariables),
    &M08_Boatboss_root,
    &__ob_script_Alllevels_Guard,
    M08_Boatboss_virtual_states,
    M08_Boatboss_ProcessMessage,
    M08_Boatboss_Initialize,
    M08_Boatboss_statics,
    M08_Boatboss_Imports,
    M08_Boatboss_StaticImports,
    M08_Boatboss_UnpackResources,
    M08_Boatboss_UnpackStaticResources,
    M08_Boatboss_properties
};


f32 M08_Boatboss_CheckItemInfected(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        typedef struct {
            LocalVarEntry header;
            s8 infected;
            u8 padding[3];
            volatile REF item;
        } ItemCheckFrame;
        ItemCheckFrame *check = (ItemCheckFrame *)pFrame;
        s32 infectionType = ScriptImports.Zhm3Actor__Getiteminfectiontype(pSS->m_rThis, check->item);
        pScriptVariables->infectionType = (s8)infectionType;
        if ((s8)infectionType != 0) {
            check->infected = 1;
        } else {
            check->infected = 0;
        }
    }
    }
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M08_Boatboss_Variables *pScriptVariables;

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
        pScriptVariables->spankWaiterAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Spank_Waiter");
        pScriptVariables->eatCakeAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Eat_Cake");
        pScriptVariables->animFollowUp = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/LickFinger");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Rub_Hands");
        pScriptVariables->bossSubState = 0;
        pScriptVariables->animGrowl = anim;
        pScriptVariables->unknown2E8 = 0;
        pScriptVariables->lastCallTime = 0.0f;
        pScriptVariables->callCount = 0;
        pScriptVariables->flag2DC_0 = 0;
        pScriptVariables->upperBodyHoldDisabled = 0;
        pScriptVariables->waiterToldToStay = 0;
        pScriptVariables->vipWaiterCalled = 0;
        pScriptVariables->flag2DC_3 = 0;
        pScriptVariables->itemPlaced = 0;
        pScriptVariables->flag2DC_2 = 0;
        pScriptVariables->flag2DC_8 = 0;
        pScriptVariables->flag2DC_7 = 0;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_GrowlIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Boatboss_GrowlIdleState;
        ((M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_GrowlIdleState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M08_Boatboss_CheckItemInfected_Frame M08_Boatboss_CheckItemInfected;
    Alllevels_Basefunc_BeginInfectionCountdown_Frame Alllevels_Basefunc_BeginInfectionCountdown;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_GrowlIdleState_run_Children;

f32 M08_Boatboss_GrowlIdleState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef struct { s32 value; } BoatBossMoveResult;
    struct BoatBossVars {
        ScriptFlagWord baseFlags;
        u8 pad_04[SC_MEMBER_OFFSET(M08_Boatboss_Variables, idleState) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, lastVisualFlags)];
        const STATECONTROLLER *returnState;
        u8 pad_2C[SC_MEMBER_OFFSET(M08_Boatboss_Variables, bossFlags) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, approachSource)];
        ScriptFlagWord bossFlags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M08_Boatboss_Variables, lookTarget) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, callCount)];
        REF lookTarget;
        REF checkZone;
        REF walkPoint;
        u8 pad_304[SC_MEMBER_OFFSET(M08_Boatboss_Variables, animFollowUp) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, hallWaiter)];
        anim animFollowUp;
        anim animGrowl;
    };
    struct BoatBossState1Frame {
        LocalVarEntry header;
        u8 callResults;
        u8 pad_15[3];
        BoatBossMoveResult moveResult;
    };
    struct SetIdleAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct MoveArgs {
        LocalVarEntry header;
        BoatBossMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct ZoneCheckArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF zone;
    };
    struct NotifyArgs {
        LocalVarEntry header;
        s32 mode;
        f32 duration;
        SC_POINTER_TYPED_WORD(const void *)extra;
        REF actor;
        s32 priority;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtIfNotAlreadyArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct FocusArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct SetMoodAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 loopCount;
        anim clip;
    };
    struct AlertLevelArgs {
        LocalVarEntry header;
        s32 level;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BoatBossVars) == 0x348 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BoatBossState1Frame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BoatBossVars *vars = (struct BoatBossVars *)pSS->m_pScriptVariables;
    struct BoatBossState1Frame *frame = (struct BoatBossState1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Boatboss_GrowlIdleState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_GrowlIdleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct SetIdleAnimArgs *args = (volatile struct SetIdleAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 2.0f;
    case 3: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->walkPoint;
        move->followUp = NULL;
        ((volatile FlagBits8 *)&move->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->moveResult = ((struct MoveArgs *)pFrame->m_pNextVariables)->result;
        if (vars->bossFlags.bits.b7 && !vars->baseFlags.bits.b15) {
            ((struct ZoneCheckArgs *)pFrame->m_pNextVariables)->zone = vars->checkZone;
            __ob_rt_call(pSS, pFrame, 5, &M08_Boatboss_CheckItemInfected_fc);
            return SC_CONTINUE;
        }
        goto turn_to_target;
    case 5: {
        struct NotifyArgs *notify = (struct NotifyArgs *)pFrame->m_pNextVariables;
        ((FlagBits8 *)&frame->callResults)->b1 = ((FlagBits8 *)&((struct ZoneCheckArgs *)notify)->result)->b0;
        if (((volatile FlagBits8 *)&frame->callResults)->b1) {
            volatile struct NotifyArgs *vnotify = (volatile struct NotifyArgs *)notify;
            vnotify->actor = pSS->m_rThis;
            vnotify->priority = 4;
            vnotify->mode = 1;
            vnotify->duration = 20.0f;
            vnotify->extra = 0;
            __ob_rt_call_any(pSS, pFrame, 6, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        case 6:
            goto turn_to_target_6;
        } else {
            volatile struct NotifyArgs *vnotify = (volatile struct NotifyArgs *)notify;
            vnotify->actor = pSS->m_rThis;
            vnotify->priority = 4;
            vnotify->mode = 1;
            vnotify->duration = 6.0f;
            vnotify->extra = 0;
            __ob_rt_call_any(pSS, pFrame, 7, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        case 7:
            goto turn_to_target_7;
        }
    }
turn_to_target:
turn_to_target_6:
turn_to_target_7:
        {
            volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = vars->lookTarget;
            ((volatile FlagBits8 *)&turn->options)->b0 = 0;
            ((struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((FlagBits8 *)&frame->callResults)->b2 = ((FlagBits8 *)&((struct LookAtIfNotAlreadyArgs *)pFrame->m_pNextVariables)->result)->b0;
        ((struct FocusArgs *)pFrame->m_pNextVariables)->target = vars->lookTarget;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 9: {
        volatile struct SetMoodAnimArgs *args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile struct PlayAnimArgs *args;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/ActorSounds/BoatGangBossGrowling");
        args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->animGrowl;
        args->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 11:
        ((struct FocusArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 12: {
        volatile struct PlayAnimArgs *args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->animFollowUp;
        args->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 13:
        ((struct ZoneCheckArgs *)pFrame->m_pNextVariables)->zone = vars->checkZone;
        __ob_rt_call(pSS, pFrame, 14, &M08_Boatboss_CheckItemInfected_fc);
        return SC_CONTINUE;
    case 14:
        ((FlagBits8 *)&frame->callResults)->b0 = ((FlagBits8 *)&((struct ZoneCheckArgs *)pFrame->m_pNextVariables)->result)->b0;
        if (((volatile FlagBits8 *)&frame->callResults)->b0) {
            ((struct AlertLevelArgs *)pFrame->m_pNextVariables)->level = 3;
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
            return SC_CONTINUE;
        }
    case 15:
        vars->returnState = &Alllevels_Basefunc_FollowPathState;
        vars->bossFlags.bits.b2 = 1;
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 16:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M08_Boatboss_CallHitmanToBossState_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Boatboss_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *child;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->idleState = &M08_Boatboss_CallHitmanToBossState;
        if (ScriptImports.Item__Getowner(variables->lookTarget) == 0
                ? Alllevels_Perceptionconverter_savedHitman == 1
                : Alllevels_Perceptionconverter_savedHitman == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Boatboss_FollowHitmanState;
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

f32 M08_Boatboss_CallHitmanToBossState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_ApproachHitmanState_run_Children;

f32 M08_Boatboss_ApproachHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_ApproachHitmanState_run_Frame *frame;
    volatile M08_Boatboss_ApproachHitmanState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Boatboss_ApproachHitmanState_run_Frame *)pFrame;
    vframe = (volatile M08_Boatboss_ApproachHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Boatboss_ApproachHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_ApproachHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/HMComeToBoss/M08_HMCTB_03Boss");
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)Alllevels_Perceptionconverter_savedHitman;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))Alllevels_Perceptionconverter_savedHitman;
        ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte = ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte & 0xFE;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnFlags = (vframe->turnFlags & 0xFE) | ((u8)next->frameFlags & 1);
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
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

void M08_Boatboss_ApproachHitmanState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->area == pScriptVariables->secondTriggerArea) && (ScriptImports.Item__Getowner(pScriptVariables->lookTarget) == Alllevels_Perceptionconverter_savedHitman)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M08_Boatboss_ApproachHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M08_Boatboss_ApproachHitmanState_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->itemPlaced = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M08_Boatboss_GrowlIdleState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M08_Boatboss_ApproachHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_itemplaced:
        M08_Boatboss_ApproachHitmanState_on_itemplaced(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M08_Boatboss_ApproachHitmanState_on_checkinsideleave(pSS, msg, pData);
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
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_CallHitmanToBossState_run_Children;

f32 M08_Boatboss_CallHitmanToBossState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BoatBossVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Boatboss_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_2C[SC_MEMBER_OFFSET(M08_Boatboss_Variables, bossFlags) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, approachSource)];
        ScriptFlagWord bossFlags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M08_Boatboss_Variables, lastCallTime) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, callCount)];
        f32 lastSpeechTime;
    };
    struct BoatBossState2Frame {
        LocalVarEntry header;
        u8 turnResults;
        u8 pad_15[3];
        s32 speechResult;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct SetMoodAnimArgs {
        LocalVarEntry header;
        u32 mode;
        anim clip;
    };
    struct SpeakArgs {
        LocalVarEntry header;
        s32 result;
        const char *audio;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BoatBossVars) == 0x2E8 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BoatBossState2Frame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BoatBossVars *vars = (struct BoatBossVars *)pSS->m_pScriptVariables;
    struct BoatBossState2Frame *frame = (struct BoatBossState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Boatboss_CallHitmanToBossState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_CallHitmanToBossState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->bossFlags.bits.b3) {
            if (25.0f < ScriptImports.Engine__Gettime() - vars->lastSpeechTime) {
                volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
                turn->target = Alllevels_Perceptionconverter_savedHitman;
                ((volatile FlagBits8 *)&turn->options)->b0 = 0;
                ((struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            case 2:
                ((FlagBits8 *)&frame->turnResults)->b0 = ((FlagBits8 *)&((struct StateChangeArgs *)pFrame->m_pNextVariables)->result)->b0;
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/HMComeToBoss/M08_HMCTB_02Boss");
                vars->lastSpeechTime = ScriptImports.Engine__Gettime();
            }
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Boatboss_WaitForHitmanToComeState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:
            goto loop_continue_3;
        } else {
            volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile FlagBits8 *)&turn->options)->b0 = 0;
            ((struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 4: {
            volatile struct SetMoodAnimArgs *args;
            ((FlagBits8 *)&frame->turnResults)->b1 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
            ScriptImports.Zlink__Lockfacing(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
            args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        case 5:
            ((struct SpeakArgs *)pFrame->m_pNextVariables)->audio = "/M08/Oneliners/HMComeToBoss/M08_HMCTB_03Boss";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 6:
            frame->speechResult = ((struct SpeakArgs *)pFrame->m_pNextVariables)->result;
            vars->returnState = &Alllevels_Basefunc_FollowPathState;
            ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 7:
            goto loop_continue_7;
        }
loop_continue_3:
loop_continue_7:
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

f32 M08_Boatboss_WaitForHitmanToComeState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Boatboss_WaitForHitmanToComeState_Variables *pStateVariables;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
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
        pStateVariables->callsMade = 0;
        if (ScriptImports.Item__Getowner(pScriptVariables->lookTarget) != Alllevels_Perceptionconverter_savedHitman) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Boatboss_FollowHitmanState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M08_Boatboss_WaitForHitmanToComeState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_WaitForHitmanToComeState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_WaitForHitmanToComeState_run_Children;

f32 M08_Boatboss_WaitForHitmanToComeState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        u8 : 7;
        f32 radius;
        REF target;
    } ApproachArguments;
    enum { ChildFrameSize = sizeof(M08_Boatboss_WaitForHitmanToComeState_run_Children),
        MaximumCalls = 4,
        ApproachSucceeded = 1,
        HitmanInBossArea = 8 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Boatboss_Variables *variables = pSS->m_pScriptVariables;
    M08_Boatboss_WaitForHitmanToComeState_Variables *state = pSS->m_pStateVariables;
    M08_Boatboss_WaitForHitmanToComeState_run_Frame *frame = (M08_Boatboss_WaitForHitmanToComeState_run_Frame *)pFrame;
    LocalVarEntry *child;
    volatile Alllevels_Basefunc_WalkToWaypoint_Frame *path;
    ApproachArguments *approach;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        path = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        path->target = variables->bossWaypoint;
        path->followUp = NULL;
        path->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        approach = (ApproachArguments *)pFrame->m_pNextVariables;
        frame->pathResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)approach)->result;
        {
            volatile Alllevels_Human_TurnToFaceObject_Frame *vargs = (volatile Alllevels_Human_TurnToFaceObject_Frame *)approach;
            vargs->target = Alllevels_Perceptionconverter_savedHitman;
            vargs->quickTurn = 0;
        }
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->outcome = (frame->outcome & ~ApproachSucceeded) |
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        if (25.0f < ScriptImports.Engine__Gettime() - variables->lastCallTime) {
            variables->lastCallTime = ScriptImports.Engine__Gettime();
            ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M08/Oneliners/HMComeToBoss/M08_HMCTB_02Boss";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        if (!(variables->bossFlags & HitmanInBossArea)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Boatboss_ApproachHitmanState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6:
countCall:
        state->callsMade++;
        if (state->callsMade >= MaximumCalls) {
            variables->idleState = &Alllevels_Basefunc_FollowPathState;
            state->callsMade = 0;
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 5:
        frame->speechHandle = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto countCall;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M08_Boatboss_FollowHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Boatboss_FollowHitmanState;
        ((M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_FollowHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_FollowHitmanState_run_Children;

f32 M08_Boatboss_FollowHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_FollowHitmanState_run_Frame *frame;
    volatile M08_Boatboss_FollowHitmanState_run_Frame *vframe;
    LocalVarEntry *next;
    Alllevels_Basefunc_FollowObjectWalking_Frame *next2;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Boatboss_FollowHitmanState_run_Frame *)pFrame;
    vframe = (volatile M08_Boatboss_FollowHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Boatboss_FollowHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_FollowHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (25.0f < (ScriptImports.Engine__Gettime() - pScriptVariables->lastCallTime) && (pScriptVariables->bossFlags & 8)) {
            if (pScriptVariables->callCount < 4) {
                next2 = (Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables;
                next2->stopDistance = -250.0f;
                ((Alllevels_Basefunc_FollowObjectWalking_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))Alllevels_Perceptionconverter_savedHitman;
                *(SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
                return SC_CONTINUE;
            }
        }
resume_following_path:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        frame->followResult = ((Alllevels_Basefunc_FollowObjectWalking_Frame *)next)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))Alllevels_Perceptionconverter_savedHitman;
        ((Alllevels_Human_TurnToFaceObject_Frame *)next)->quickTurnByte = ((Alllevels_Human_TurnToFaceObject_Frame *)next)->quickTurnByte & 0xFE;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        vframe->turnFlags = (frame->turnFlags & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M08/Oneliners/HMComeToBoss/M08_HMCTB_04Boss";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 4:
        frame->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        pScriptVariables->lastCallTime = ScriptImports.Engine__Gettime();
        pScriptVariables->callCount++;
        goto resume_following_path;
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

void M08_Boatboss_Imports(ScriptState *pSS) {
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->vipWaiter, sizeof(pScriptVariables->vipWaiter));
    SF.Input(&pScriptVariables->hallWaiter, sizeof(pScriptVariables->hallWaiter));
    SF.Input(&pScriptVariables->secondTriggerArea, sizeof(pScriptVariables->secondTriggerArea));
    SF.Input(&pScriptVariables->firstTriggerArea, sizeof(pScriptVariables->firstTriggerArea));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->importedRef338, sizeof(pScriptVariables->importedRef338));
    SF.Input(&pScriptVariables->importedRef33C, sizeof(pScriptVariables->importedRef33C));
    SF.Input(&pScriptVariables->importedRef330, sizeof(pScriptVariables->importedRef330));
    SF.Input(&pScriptVariables->importedRef334, sizeof(pScriptVariables->importedRef334));
    SF.Input(&pScriptVariables->importedRef318, sizeof(pScriptVariables->importedRef318));
    SF.Input(&pScriptVariables->importedRef31C, sizeof(pScriptVariables->importedRef31C));
    SF.Input(&pScriptVariables->importedRef314, sizeof(pScriptVariables->importedRef314));
    SF.Input(&pScriptVariables->lookTarget, sizeof(pScriptVariables->lookTarget));
    SF.Input(&pScriptVariables->checkZone, sizeof(pScriptVariables->checkZone));
    SF.Input(&pScriptVariables->walkPoint, sizeof(pScriptVariables->walkPoint));
    SF.Input(&pScriptVariables->bossWaypoint, sizeof(pScriptVariables->bossWaypoint));
    SF.Input(&pScriptVariables->state10NextState, sizeof(pScriptVariables->state10NextState));
    SF.Input(&pScriptVariables->importedRef324, sizeof(pScriptVariables->importedRef324));
    SF.Input(&pScriptVariables->importedRef2F0, sizeof(pScriptVariables->importedRef2F0));
    SF.Input(&pScriptVariables->importedRef308, sizeof(pScriptVariables->importedRef308));
    SF.Input(&pScriptVariables->importedRef30C, sizeof(pScriptVariables->importedRef30C));
}

f32 M08_Boatboss_CloseDoorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Boatboss_CloseDoorState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_CloseDoorState_run_Children;

f32 M08_Boatboss_CloseDoorState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BoatBossVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Boatboss_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_2C[SC_MEMBER_OFFSET(M08_Boatboss_Variables, importedRef2F0) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, approachSource)];
        REF deskTarget;
        u8 pad_2F4[SC_MEMBER_OFFSET(M08_Boatboss_Variables, importedRef314) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, firstTriggerArea)];
        REF safeItem;
        REF safeDoor;
        REF safePoint;
        u8 pad_320[SC_MEMBER_OFFSET(M08_Boatboss_Variables, animGrowl) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, vipWaiter)];
        anim animGrowl;
    };
    struct BoatBossState6Frame {
        LocalVarEntry header;
        u32 turnResults;
        ScriptArgumentWord moveResult;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct MoveArgs {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u32 flags;
        uptr target;
        const void *followUp;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 loopCount;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BoatBossVars) == 0x348 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BoatBossState6Frame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BoatBossVars *vars = (struct BoatBossVars *)pSS->m_pScriptVariables;
    struct BoatBossState6Frame *frame = (struct BoatBossState6Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Boatboss_CloseDoorState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_CloseDoorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = vars->safeDoor;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((FlagBits8 *)&frame->turnResults)->b0 = ((FlagBits8 *)&((struct StateChangeArgs *)pFrame->m_pNextVariables)->result)->b0;
        if (ScriptImports.Silevelcontrol__Isdooropen(vars->safeDoor)) {
            if (110.0f < ScriptImports.Scene__Getdistancebetweenobjects(vars->safeDoor, vars->safeItem) || ScriptImports.Item__Getowner(vars->safeItem) != 0) {
                ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Boatboss_RunAndCloseDoorState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
            {
                volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
                move->target = vars->safePoint;
                move->followUp = NULL;
                ((volatile FlagBits8 *)&move->flags)->b0 = 1;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
                return SC_CONTINUE;
            }
        case 4: {
            struct DoorCloseMsg {
                REF sender;
            } messageData;
            REF self = pSS->m_rThis;
            messageData.sender = self;
            *(ScriptArgumentWord *)&frame->moveResult =
                *(const volatile ScriptArgumentWord *)&((const struct MoveArgs *)pFrame->m_pNextVariables)->result;
            SF.SendCommand(vars->safeDoor, MSG_doorclose, &messageData, self);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
        }
    case 3:
    case 5: {
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = vars->deskTarget;
        ((volatile FlagBits8 *)&turn->options)->b0 = 0;
        ((struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile struct PlayAnimArgs *args;
        ((FlagBits8 *)&frame->turnResults)->b1 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
        args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct PlayAnimArgs *args;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/ActorSounds/BoatGangBossGrowling");
        args = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->animGrowl;
        args->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        vars->returnState = &Alllevels_Basefunc_FollowPathState;
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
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

f32 M08_Boatboss_TellWaiterToStayState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Boatboss_TellWaiterToStayState;
        pScriptVariables->waiterToldToStay = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_TellWaiterToStayState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->waiterToldToStay = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_TellWaiterToStayState_run_Children;

f32 M08_Boatboss_TellWaiterToStayState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Boatboss_TellWaiterToStayState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_TellWaiterToStayState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->bossFlags & 0x100) {
            SF.SendCommand(pScriptVariables->hallWaiter, MSG_m08_staythereillspankyou, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
    case 2:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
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

f32 M08_Boatboss_RunAndCloseDoorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Boatboss_RunAndCloseDoorState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_RunAndCloseDoorState_run_Children;

f32 M08_Boatboss_RunAndCloseDoorState_run(ScriptState *pSS) {
    typedef struct { s32 value; } BoatBossMoveResult;
    struct BoatBossVars {
        ScriptFlagWord baseFlags;
        u8 pad_04[SC_MEMBER_OFFSET(M08_Boatboss_Variables, idleState) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, lastVisualFlags)];
        const STATECONTROLLER *returnState;
        u8 pad_2C[SC_MEMBER_OFFSET(M08_Boatboss_Variables, bossFlags) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, approachSource)];
        ScriptFlagWord bossFlags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M08_Boatboss_Variables, importedRef318) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, callCount)];
        REF safeDoor;
        REF patrolPoint1;
        u8 pad_320[SC_MEMBER_OFFSET(M08_Boatboss_Variables, importedRef324) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, vipWaiter)];
        REF patrolPoint2;
    };
    struct BoatBossState8Frame {
        LocalVarEntry header;
        BoatBossMoveResult moveResult3;
        BoatBossMoveResult moveResult1;
        BoatBossMoveResult moveResult2;
    };
    struct NotifyArgs {
        LocalVarEntry header;
        s32 mode;
        f32 duration;
        SC_POINTER_TYPED_WORD(const void *)extra;
        REF actor;
        s32 priority;
    };
    struct MoveArgs {
        LocalVarEntry header;
        BoatBossMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct SetMoodAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct UpperAnimArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BoatBossVars) == 0x328 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BoatBossState8Frame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BoatBossVars *vars = (struct BoatBossVars *)pSS->m_pScriptVariables;
    volatile struct BoatBossState8Frame *vframe = (volatile struct BoatBossState8Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Boatboss_RunAndCloseDoorState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_RunAndCloseDoorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->bossFlags.bits.b7 && !vars->baseFlags.bits.b15) {
            volatile struct NotifyArgs *notify = (volatile struct NotifyArgs *)pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_StartEventCamera_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)notify;
                vargs->subject = pSS->m_rThis;
                vargs->type = eEventCameraType_FrontView;
                vargs->priority = 1;
                vargs->duration = 8.0f;
            }
            notify->extra = 0;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)move)->target = vars->patrolPoint1;
        move->followUp = NULL;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)move)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct SetMoodAnimArgs *args;
        vframe->moveResult1 = ((volatile struct MoveArgs *)pFrame->m_pNextVariables)->result;
        args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_Grumble;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)move)->target = vars->patrolPoint2;
        move->followUp = NULL;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)move)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct SetMoodAnimArgs *args;
        vframe->moveResult2 = ((volatile struct MoveArgs *)pFrame->m_pNextVariables)->result;
        args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_Grumble;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile struct MoveArgs *move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)move)->target = vars->patrolPoint1;
        move->followUp = NULL;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)move)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile struct SetMoodAnimArgs *args;
        vframe->moveResult3 = ((volatile struct MoveArgs *)pFrame->m_pNextVariables)->result;
        args = (volatile struct SetMoodAnimArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)args;
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 12: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_Grumble;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile struct UpperAnimArgs *args = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)args)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 14: {
        REF messageData = pSS->m_rThis;
        SF.SendCommand(vars->safeDoor, MSG_doorclose, &messageData, messageData);
        if (__ob_rt_check_timeout(pSS, 15)) {
            return 0.0f;
        }
    }
    case 15:
        vars->returnState = &Alllevels_Basefunc_FollowPathState;
        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 16:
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

void M08_Boatboss_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    s32 triggerArea;
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    triggerArea = payload->area;
    if (triggerArea == pScriptVariables->firstTriggerArea) {
        pScriptVariables->flag2DC_8 = 1;
        return;
    }
    if (triggerArea == pScriptVariables->secondTriggerArea) {
        pScriptVariables->flag2DC_3 = 1;
    }
}

void M08_Boatboss_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    s32 triggerArea;
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    triggerArea = payload->area;
    if (triggerArea == pScriptVariables->secondTriggerArea) {
        pScriptVariables->flag2DC_3 = 0;
        return;
    }
    if (triggerArea == pScriptVariables->firstTriggerArea) {
        pScriptVariables->flag2DC_8 = 0;
    }
}

void M08_Boatboss_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->itemPlaced = 1;
}

typedef union {
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_on_itemwatch_Children;

void M08_Boatboss_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    struct BoatBossVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Boatboss_Variables, bossFlags)];
        ScriptFlagWord bossFlags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M08_Boatboss_Variables, lookTarget) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, callCount)];
        REF targetItem;
        u8 pad_2FC[SC_MEMBER_OFFSET(M08_Boatboss_Variables, importedRef314) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, checkZone)];
        REF safeItem;
    };
    struct ItemEventData {
        REF item;
        s32 state;
    };
    struct AlertArgs {
        LocalVarEntry header;
        REF target;
        s32 info;
        u32 level;
        s32 extra;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BoatBossVars) == 0x318 ? 1 : -1];

    const struct BoatBossVars *vars = (const struct BoatBossVars *)pSS->m_pScriptVariables;
    const struct ItemEventData *event = (const struct ItemEventData *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(M08_Boatboss_on_itemwatch_Children));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->item == vars->targetItem && event->state == 1) {
        if (vars->bossFlags.bits.b0 && ScriptImports.Item__Getowner(event->item) == Alllevels_Perceptionconverter_savedHitman) {
            ((struct ChangeStateArgs *)frame)->state = &M08_Boatboss_GrowlIdleState;
            __ob_rt_call_state(pSS, frame, 4, &__ob_rt_change_state);
        }
    } else if (event->item == vars->safeItem && ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) {
        volatile struct AlertArgs *alert = (volatile struct AlertArgs *)frame;
        alert->extra = 2;
        alert->level = 4;
        alert->target = Alllevels_Perceptionconverter_savedHitman;
        alert->info = 0;
        __ob_rt_call(pSS, frame, 5, &SendPerception_fc);
    }
    SF.Free(frame);
}

void M08_Boatboss_on_m08_comeandsaluteme(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->bossFlags & 0x20) {
        SF.SendScriptCommand(pScriptVariables->vipWaiter, MSG_m08_comeandsaluteme, NULL, pSS->m_rThis);
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/BossCallsVIPWaiter/M08_BCVW_01PB");
    }
}

void M08_Boatboss_on_m08_illwaitforyoutospankme(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M08_Boatboss_SpankWaiterState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_on_objectvisible_Children;

void M08_Boatboss_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    struct BoatBossVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Boatboss_Variables, perception.level)];
        s32 alertState;
        u8 pad_6C[SC_MEMBER_OFFSET(M08_Boatboss_Variables, bossFlags) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, perception.dress)];
        ScriptFlagWord bossFlags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M08_Boatboss_Variables, lookTarget) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, callCount)];
        REF targetItem;
        u8 pad_2FC[SC_MEMBER_OFFSET(M08_Boatboss_Variables, importedRef314) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, checkZone)];
        REF safeItem;
        u8 pad_318[SC_MEMBER_OFFSET(M08_Boatboss_Variables, importedRef330) - SC_MEMBER_OFFSET(M08_Boatboss_Variables, importedRef318)];
        REF allowedSuit1;
        REF allowedSuit2;
    };
    struct AlertArgs {
        LocalVarEntry header;
        REF target;
        s32 info;
        u32 level;
        s32 extra;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BoatBossVars) == 0x338 ? 1 : -1];

    struct BoatBossVars *vars = (struct BoatBossVars *)pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(M08_Boatboss_on_objectvisible_Children));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (*(const REF *)pData == Alllevels_Perceptionconverter_savedHitman && vars->alertState == 0 && vars->bossFlags.bits.b3) {
        if (ScriptImports.Item__Getowner(vars->safeItem) != 0 && ScriptImports.Item__Getlhanditem(Alllevels_Perceptionconverter_savedHitman) == vars->safeItem) {
            volatile struct AlertArgs *alert = (volatile struct AlertArgs *)frame;
            alert->extra = 2;
            alert->level = 4;
            alert->target = Alllevels_Perceptionconverter_savedHitman;
            alert->info = 0;
            __ob_rt_call(pSS, frame, 6, &SendPerception_fc);
        } else {
            REF suit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            if (suit == vars->allowedSuit1 || suit == vars->allowedSuit2) {
                vars->bossFlags.bits.b0 = 1;
                if (ScriptImports.Item__Getowner(vars->targetItem) == Alllevels_Perceptionconverter_savedHitman) {
                    ((struct ChangeStateArgs *)frame)->state = &M08_Boatboss_CallHitmanToBossState;
                    __ob_rt_call_state(pSS, frame, 7, &__ob_rt_change_state);
                } else if (!vars->bossFlags.bits.b1) {
                    ((struct ChangeStateArgs *)frame)->state = &M08_Boatboss_FollowHitmanState;
                    __ob_rt_call_state(pSS, frame, 8, &__ob_rt_change_state);
                }
            } else {
                vars->bossFlags.bits.b0 = 0;
                while (pSS->m_pMessageHandler != NULL) {
                    const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
                    pSS->m_pMessageHandler = handler->m_pParentCreator;
                    if (handler->ProcessMessage != NULL) {
                        handler->ProcessMessage(pSS, msg, pData);
                        break;
                    }
                }
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *handler = pSS->m_pMessageHandler;
            pSS->m_pMessageHandler = handler->m_pParentCreator;
            if (handler->ProcessMessage != NULL) {
                handler->ProcessMessage(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M08_Boatboss_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF waypoint;
        s32 notifyId;
    } WaypointNotifyMessage;
    enum { BossPatrolStarted = 0x2 };
    enum {
        CallVipWaiterWaypoint = 1,
        State7Waypoint = 2,
        State10Waypoint = 3,
        State6Waypoint = 4,
        State1Waypoint = 5
    };
    const M08_Boatboss_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    const WaypointNotifyMessage *notice = pData;
    ScriptStateChangeArguments *transition;

    if (pFrame == NULL) {
        ZDebugBreak();
    }

    transition = (ScriptStateChangeArguments *)pFrame;
    switch (notice->notifyId) {
    case CallVipWaiterWaypoint:
        SF.SendScriptCommand(variables->vipWaiter, MSG_m08_comeandsaluteme, NULL, pSS->m_rThis);
        break;
    case State7Waypoint:
        transition->target = &M08_Boatboss_TellWaiterToStayState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        break;
    case State10Waypoint:
        transition->target = &M08_Boatboss_CallVipWaiterState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        break;
    case State6Waypoint:
        transition->target = &M08_Boatboss_CloseDoorState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        break;
    case State1Waypoint:
        if (variables->bossFlags & BossPatrolStarted) {
            transition->target = &M08_Boatboss_GrowlIdleState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        }
        break;
    }
    SF.Free(pFrame);
}

f32 M08_Boatboss_InitializeFollowPath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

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
        if ((pScriptVariables->bossFlags & 6) == 2) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Boatboss_GrowlIdleState;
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

f32 M08_Boatboss_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->upperBodyHoldDisabled = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M08_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->upperBodyHoldDisabled = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_Boatboss_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M08_Boatboss_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M08_Boatboss_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_itemwatch:
        M08_Boatboss_on_itemwatch(pSS, msg, pData);
        return;
    case MSG_itemplaced:
        M08_Boatboss_on_itemplaced(pSS, msg, pData);
        return;
    case MSG_m08_illwaitforyoutospankme:
        M08_Boatboss_on_m08_illwaitforyoutospankme(pSS, msg, pData);
        return;
    case MSG_m08_comeandsaluteme:
        M08_Boatboss_on_m08_comeandsaluteme(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M08_Boatboss_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M08_Boatboss_on_checkinsideleave(pSS, msg, pData);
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

f32 M08_Boatboss_SpeakTrespassWarning(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/HMComeToBoss/M08_HMCTB_01Boss");
    }
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_Boatboss_root_enter_fc);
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

void M08_Boatboss_StaticImports(ScriptState *pSS) {
}

void M08_Boatboss_Initialize(void) {
}

f32 M08_Boatboss_CancelWaiterSpank(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M08_Boatboss_CancelWaiterSpank_Frame *frame = (volatile M08_Boatboss_CancelWaiterSpank_Frame *)pFrame;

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
        return __ob_rt_alien_call(pSS, frame->target, pFrame, 2, &M08_Boatboss_SendWaiterSpankCanceled_fc);
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_SpankWaiterState_destroy(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(LocalVarEntry) };
    LocalVarEntry *pFrame;
    volatile M08_Boatboss_SpankWaiterState_destroy_Frame *vframe;
    const M08_Boatboss_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M08_Boatboss_SpankWaiterState_destroy_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        vframe->waiterScript = SF.FindScriptStateByRef(variables->hallWaiter, "m08.bosshallwaiter");
        return __ob_rt_alien_call(pSS, vframe->waiterScript, pFrame, 2, &M08_Boatboss_SendWaiterSpankCanceled_fc);
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_Boatboss_SpankWaiterState_on_m08_waiterspankcanceled(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_FollowPathState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M08_Boatboss_SpankWaiterState_on_pathcanceled(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Boatboss_CancelWaiterSpank_Frame *callFrame;
    const SCRIPTCREATOR *parentCreator;
    void (*parentProcessMessage)(ScriptState *, u16, void *);
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M08_Boatboss_CancelWaiterSpank_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->target = SF.FindScriptStateByRef(pScriptVariables->hallWaiter, "m08.bosshallwaiter");
    __ob_rt_call_any(pSS, &callFrame->header, 5, &M08_Boatboss_CancelWaiterSpank_fc);
    if (pSS->m_pMessageHandler != NULL) {
loop_3:
        parentCreator = pSS->m_pMessageHandler->m_pParentCreator;
        parentProcessMessage = pSS->m_pMessageHandler->ProcessMessage;
        pSS->m_pMessageHandler = parentCreator;
        if (parentProcessMessage != NULL) {
            parentProcessMessage(pSS, msg, pData);
        } else if (parentCreator != NULL) {
            goto loop_3;
        }
    }
    SF.Free(callFrame);
}

void M08_Boatboss_SpankWaiterState_on_patherror(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Boatboss_CancelWaiterSpank_Frame *callFrame;
    const SCRIPTCREATOR *parentCreator;
    void (*parentProcessMessage)(ScriptState *, u16, void *);
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M08_Boatboss_CancelWaiterSpank_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->target = SF.FindScriptStateByRef(pScriptVariables->hallWaiter, "m08.bosshallwaiter");
    __ob_rt_call_any(pSS, &callFrame->header, 4, &M08_Boatboss_CancelWaiterSpank_fc);
    if (pSS->m_pMessageHandler != NULL) {
loop_3:
        parentCreator = pSS->m_pMessageHandler->m_pParentCreator;
        parentProcessMessage = pSS->m_pMessageHandler->ProcessMessage;
        pSS->m_pMessageHandler = parentCreator;
        if (parentProcessMessage != NULL) {
            parentProcessMessage(pSS, msg, pData);
        } else if (parentCreator != NULL) {
            goto loop_3;
        }
    }
    SF.Free(callFrame);
}

void M08_Boatboss_SpankWaiterState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_patherror:
        M08_Boatboss_SpankWaiterState_on_patherror(pSS, msg, pData);
        return;
    case MSG_m08_waiterspankcanceled:
        M08_Boatboss_SpankWaiterState_on_m08_waiterspankcanceled(pSS, msg, pData);
        return;
    case MSG_pathcanceled:
        M08_Boatboss_SpankWaiterState_on_pathcanceled(pSS, msg, pData);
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
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WaitForIdleAnimation_Frame Alllevels_Basefunc_WaitForIdleAnimation;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    M08_PlayInterpolatedAnimation_Frame Alllevels_Basefunc_PlayIdleInterpolatedAnimation;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_SpankWaiterState_run_Children;

f32 M08_Boatboss_SpankWaiterState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_SpankWaiterState_run_Frame *frame;
    volatile M08_Boatboss_SpankWaiterState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Boatboss_SpankWaiterState_run_Frame *)pFrame;
    vframe = (volatile M08_Boatboss_SpankWaiterState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Boatboss_SpankWaiterState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_SpankWaiterState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M08_Boatboss_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->target3;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        if ((pScriptVariables->bossFlags & 0x80) && !(pScriptVariables->flags & 0x8000)) {
            {
                volatile Alllevels_Basefunc_StartEventCamera_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)next;
                vargs->subject = pSS->m_rThis;
                vargs->type = eEventCameraType_FrontView;
                vargs->priority = 1;
                vargs->duration = 8.0f;
                vargs->lookAt = 0;
            }
            __ob_rt_call_any(pSS, pFrame, 3, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->animGrowl;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        vframe->target3 = pScriptVariables->target3;
        ScriptImports.Zgeom__Getposdir(vframe->target3, (v3 *)&frame->positionX, (v3 *)&frame->directionX);
        vframe->hallWaiterScript = SF.FindScriptStateByRef(pScriptVariables->hallWaiter, "m08.bosshallwaiter");
        ((volatile M08_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->clip = (u16)pScriptVariables->spankWaiterAnim;
        *(volatile s32 *)&((M08_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->position.x = vframe->positionX;
        *(volatile s32 *)&((M08_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->position.y = vframe->positionY;
        *(volatile s32 *)&((M08_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->position.z = vframe->positionZ;
        *(volatile s32 *)&((M08_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->direction.x = vframe->directionX;
        *(volatile s32 *)&((M08_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->direction.y = vframe->directionY;
        *(volatile s32 *)&((M08_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables)->direction.z = vframe->directionZ;
        {
            volatile M08_PlayInterpolatedAnimation_Frame *args = (volatile M08_PlayInterpolatedAnimation_Frame *)pFrame->m_pNextVariables;
            args->land = -1.0f;
            args->start = 0.0f;
            args->end = -1.0f;
            args->speed = 1.0f;
            args->mode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayIdleInterpolatedAnimation_fc);
        return SC_CONTINUE;
    case 5:
        return __ob_rt_alien_call(pSS, vframe->hallWaiterScript, pFrame, 6U, &M08_Bosshallwaiter_PlayGetSpankedAnimation_fc);
    case 6:
        ((volatile Alllevels_Basefunc_WaitForIdleAnimation_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M08_Boatboss_CallVipWaiterState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->vipWaiterCalled = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Boatboss_CallVipWaiterState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->vipWaiterCalled = 0;
    }
    return __ob_rt_return(pSS);
}

void M08_Boatboss_CallVipWaiterState_on_m08_impissingcomeandsee(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartEventCamera_Frame *callFrame;
    M08_Boatboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartEventCamera_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->bossFlags & 0x80) && !(pScriptVariables->flags & 0x8000)) {
        {
            volatile Alllevels_Basefunc_StartEventCamera_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)callFrame;
            vargs->subject = pSS->m_rThis;
            vargs->type = eEventCameraType_FrontView;
            vargs->priority = 1;
            vargs->duration = 6.0f;
            vargs->lookAt = 0;
        }
        __ob_rt_call_any(pSS, &callFrame->header, 2, &Alllevels_Basefunc_StartEventCamera_fc);
    }
    SF.SendScriptCommand(pScriptVariables->vipWaiter, MSG_m08_impissingcomeandsee, NULL, pSS->m_rThis);
    SF.Free(callFrame);
}

void M08_Boatboss_CallVipWaiterState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m08_impissingcomeandsee:
        M08_Boatboss_CallVipWaiterState_on_m08_impissingcomeandsee(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M08_Boatboss_CallVipWaiterState_run_Children;

f32 M08_Boatboss_CallVipWaiterState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Boatboss_CallVipWaiterState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M08_Boatboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Boatboss_CallVipWaiterState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Boatboss_CallVipWaiterState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Boatboss_CallVipWaiterState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->vipWaiter, MSG_m08_impissingcomeandsee, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        args->waypoint = (uptr)pScriptVariables->state10NextState;
        args->followUp = NULL;
        args->faceWaypoint = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        ((ScriptStateChangeArguments *)next)->target = &Alllevels_Basefunc_FollowPathState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next)->result;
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

void M08_Boatboss_UnpackResources(ScriptState *pSS) {
}

void M08_Boatboss_UnpackStaticResources(ScriptState *pSS) {
}

f32 M08_Boatboss_SendWaiterSpankCanceled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_m08_waiterspankcanceled, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}
