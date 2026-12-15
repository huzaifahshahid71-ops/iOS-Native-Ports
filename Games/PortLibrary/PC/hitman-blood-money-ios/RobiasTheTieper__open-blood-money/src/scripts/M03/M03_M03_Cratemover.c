#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"
#include "M03_M03_Cratemover.h"

#define M03_M03_CRATEMOVER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 crateMoverFlags; \
        struct { \
            u8 forward : 1; \
            u8 : 7; \
            s8 crateIndex; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF pendingCrate; \
    anim carryBox; \
    anim pickUpBox; \
    anim putDownBox; \
    u8 unknown29E[2]; \
    s32 carryMode; \
    REF crates; \
    REF firstRoute; \
    REF secondRoute;

typedef struct {
    M03_M03_CRATEMOVER_VARIABLES
} M03_M03_Cratemover_Variables;
typedef char check_m03_m03_cratemover_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_Variables) == 0x2b0) ? 1 : -1];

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
    s32 moveResult;
} M03_M03_Cratemover_FetchCrate_Frame;
typedef char check_m03_m03_cratemover_fetchcrate_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_FetchCrate_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 resultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF crate;
    union {
        u32 extraFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 flag1C_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} M03_M03_Cratemover_PickUpBox_Frame;
typedef char check_m03_m03_cratemover_pickupbox_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_PickUpBox_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF crateTarget;
    f32 clearDistance;
    f32 clampedDistance;
    u8 unknown20[12];
} M03_M03_Cratemover_PickUpCrateByClearance_Frame;
typedef char check_m03_m03_cratemover_pickupcratebyclearance_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_PickUpCrateByClearance_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF crateTarget;
    s32 metakeyframenr;
    v3 itemPosition;
} M03_M03_Cratemover_PickUpCrateLeft100_Frame;
typedef char check_m03_m03_cratemover_pickupcrateleft100_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_PickUpCrateLeft100_Frame) == 0x28) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    REF crateTarget;
    s32 metakeyframenr;
    v3 itemPosition;
} M03_M03_Cratemover_PickUpCrateLeft75_Frame;
typedef char check_m03_m03_cratemover_pickupcrateleft75_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_PickUpCrateLeft75_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF crate;
    s32 metakeyframenr;
    v3 itemPosition;
} M03_M03_Cratemover_PutDownBox_Frame;
typedef char check_m03_m03_cratemover_putdownbox_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_PutDownBox_Frame) == 0x28) ? 1 : -1];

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
} M03_M03_Cratemover_PickUpCrateState_run_Frame;
typedef char check_m03_m03_cratemover_pickupcratestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_PickUpCrateState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 forwardResult;
    s32 backwardResult;
} M03_M03_Cratemover_WalkToCrateState_run_Frame;
typedef char check_m03_m03_cratemover_walktocratestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_WalkToCrateState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 forwardResult;
    s32 backwardResult;
} M03_M03_Cratemover_CarryCrateState_run_Frame;
typedef char check_m03_m03_cratemover_carrycratestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Cratemover_CarryCrateState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationRangeAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationWithHandTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PickUpItemWithRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItem120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemAtObject120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItem75Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject75Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemDefaultAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemDefaultAnimation_fc;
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

const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateLeft100_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateLeft75_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateByClearance_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_FetchCrateState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_FetchCrateState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_FetchCrate_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateState_run_fc;
const STATECONTROLLER M03_M03_Cratemover_PickUpCrateState;
const FUNCTIONCONTROLLER M03_M03_Cratemover_PutDownCrateState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_PutDownCrateState_run_fc;
const STATECONTROLLER M03_M03_Cratemover_PutDownCrateState;
const STATECONTROLLER M03_M03_Cratemover_FetchCrateState;
const FUNCTIONCONTROLLER M03_M03_Cratemover_WalkToCrateState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_WalkToCrateState_run_fc;
const STATECONTROLLER M03_M03_Cratemover_WalkToCrateState;
const FUNCTIONCONTROLLER M03_M03_Cratemover_CarryCrateState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_CarryCrateState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_CarryCrateState_run_fc;
const STATECONTROLLER M03_M03_Cratemover_CarryCrateState;
const FUNCTIONCONTROLLER M03_M03_Cratemover_FollowPathIdleState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_FollowPathIdleState_run_fc;
const STATECONTROLLER M03_M03_Cratemover_FollowPathIdleState;
const STATECONTROLLER M03_M03_Cratemover_state1;
const FUNCTIONCONTROLLER M03_M03_Cratemover_IdleState_run_fc;
const STATECONTROLLER M03_M03_Cratemover_IdleState;
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpBox_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_PutDownBox_fc;
const FUNCTIONCONTROLLER M03_M03_Cratemover_root_run_fc;
const STATECONTROLLER M03_M03_Cratemover_root;
f32 M03_M03_Cratemover_PickUpCrateLeft100(ScriptState *pSS);
f32 Alllevels_Human_PlaceRightHandItem120Animation(ScriptState *pSS);
f32 M03_M03_Cratemover_PickUpCrateLeft75(ScriptState *pSS);
f32 M03_M03_Cratemover_PickUpCrateByClearance(ScriptState *pSS);
f32 M03_M03_Cratemover_root_enter(ScriptState *pSS);
void M03_M03_Cratemover_Imports(ScriptState *pSS);
void M03_M03_Cratemover_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Cratemover_FetchCrateState_enter(ScriptState *pSS);
f32 M03_M03_Cratemover_FetchCrateState_destroy(ScriptState *pSS);
f32 M03_M03_Cratemover_FetchCrate(ScriptState *pSS);
f32 M03_M03_Cratemover_PickUpCrateState_enter(ScriptState *pSS);
f32 M03_M03_Cratemover_PickUpCrateState_run(ScriptState *pSS);
f32 M03_M03_Cratemover_PutDownCrateState_enter(ScriptState *pSS);
f32 M03_M03_Cratemover_PutDownCrateState_run(ScriptState *pSS);
f32 M03_M03_Cratemover_WalkToCrateState_enter(ScriptState *pSS);
f32 M03_M03_Cratemover_WalkToCrateState_run(ScriptState *pSS);
f32 M03_M03_Cratemover_CarryCrateState_enter(ScriptState *pSS);
f32 M03_M03_Cratemover_CarryCrateState_destroy(ScriptState *pSS);
f32 M03_M03_Cratemover_CarryCrateState_run(ScriptState *pSS);
f32 M03_M03_Cratemover_FollowPathIdleState_enter(ScriptState *pSS);
f32 M03_M03_Cratemover_FollowPathIdleState_run(ScriptState *pSS);
f32 M03_M03_Cratemover_IdleState_run(ScriptState *pSS);
void M03_M03_Cratemover_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Cratemover_PickUpBox(ScriptState *pSS);
f32 M03_M03_Cratemover_PutDownBox(ScriptState *pSS);
f32 M03_M03_Cratemover_root_run(ScriptState *pSS);
void M03_M03_Cratemover_StaticImports(ScriptState *pSS);
void M03_M03_Cratemover_Initialize(void);
void M03_M03_Cratemover_UnpackResources(ScriptState *pSS);
void M03_M03_Cratemover_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Cratemover_functions[] = {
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
    &M03_M03_Cratemover_PickUpBox_fc,
};
static const STATECONTROLLER *const M03_M03_Cratemover_virtual_states[] = {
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
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateLeft100_fc = { M03_M03_Cratemover_PickUpCrateLeft100, sizeof(M03_M03_Cratemover_PickUpCrateLeft100_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_PickUpCrateLeft100_Frame, metakeyframenr), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateLeft75_fc = { M03_M03_Cratemover_PickUpCrateLeft75, sizeof(M03_M03_Cratemover_PickUpCrateLeft75_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_PickUpCrateLeft75_Frame, metakeyframenr), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateByClearance_fc = { M03_M03_Cratemover_PickUpCrateByClearance, sizeof(M03_M03_Cratemover_PickUpCrateByClearance_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_PickUpCrateByClearance_Frame, clearDistance), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_root_enter_fc = { M03_M03_Cratemover_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_FetchCrateState_enter_fc = { M03_M03_Cratemover_FetchCrateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_FetchCrateState_destroy_fc = { M03_M03_Cratemover_FetchCrateState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_FetchCrate_fc = { M03_M03_Cratemover_FetchCrate, sizeof(M03_M03_Cratemover_FetchCrate_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_FetchCrate_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateState_enter_fc = { M03_M03_Cratemover_PickUpCrateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpCrateState_run_fc = { M03_M03_Cratemover_PickUpCrateState_run, sizeof(M03_M03_Cratemover_PickUpCrateState_run_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_PickUpCrateState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_PutDownCrateState_enter_fc = { M03_M03_Cratemover_PutDownCrateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_PutDownCrateState_run_fc = { M03_M03_Cratemover_PutDownCrateState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_WalkToCrateState_enter_fc = { M03_M03_Cratemover_WalkToCrateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_WalkToCrateState_run_fc = { M03_M03_Cratemover_WalkToCrateState_run, sizeof(M03_M03_Cratemover_WalkToCrateState_run_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_WalkToCrateState_run_Frame, forwardResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_CarryCrateState_enter_fc = { M03_M03_Cratemover_CarryCrateState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_CarryCrateState_destroy_fc = { M03_M03_Cratemover_CarryCrateState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_CarryCrateState_run_fc = { M03_M03_Cratemover_CarryCrateState_run, sizeof(M03_M03_Cratemover_CarryCrateState_run_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_CarryCrateState_run_Frame, forwardResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_FollowPathIdleState_enter_fc = { M03_M03_Cratemover_FollowPathIdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_FollowPathIdleState_run_fc = { M03_M03_Cratemover_FollowPathIdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_IdleState_run_fc = { M03_M03_Cratemover_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_PickUpBox_fc = { M03_M03_Cratemover_PickUpBox, sizeof(M03_M03_Cratemover_PickUpBox_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_PickUpBox_Frame, extraFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_PutDownBox_fc = { M03_M03_Cratemover_PutDownBox, sizeof(M03_M03_Cratemover_PutDownBox_Frame), SC_LOCALS_SIZE(M03_M03_Cratemover_PutDownBox_Frame, metakeyframenr), 0 };
const FUNCTIONCONTROLLER M03_M03_Cratemover_root_run_fc = { M03_M03_Cratemover_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Cratemover_root = { &M03_M03_Cratemover_root_run_fc, &M03_M03_Cratemover_root_enter_fc, 0, 0, M03_M03_Cratemover_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Cratemover_PickUpCrateState = { &M03_M03_Cratemover_PickUpCrateState_run_fc, &M03_M03_Cratemover_PickUpCrateState_enter_fc, 0, 0, M03_M03_Cratemover_functions, 4, 5, &M03_M03_Cratemover_FetchCrateState, 0 };
const STATECONTROLLER M03_M03_Cratemover_PutDownCrateState = { &M03_M03_Cratemover_PutDownCrateState_run_fc, &M03_M03_Cratemover_PutDownCrateState_enter_fc, 0, 0, M03_M03_Cratemover_functions, 4, 5, &M03_M03_Cratemover_FetchCrateState, 0 };
const STATECONTROLLER M03_M03_Cratemover_FetchCrateState = { &SuspendState_run_fc, &M03_M03_Cratemover_FetchCrateState_enter_fc, &M03_M03_Cratemover_FetchCrateState_destroy_fc, 0, M03_M03_Cratemover_functions, 3, 5, &M03_M03_Cratemover_state1, 0 };
const STATECONTROLLER M03_M03_Cratemover_WalkToCrateState = { &M03_M03_Cratemover_WalkToCrateState_run_fc, &M03_M03_Cratemover_WalkToCrateState_enter_fc, 0, 0, M03_M03_Cratemover_functions, 4, 5, &M03_M03_Cratemover_FetchCrateState, 0 };
const STATECONTROLLER M03_M03_Cratemover_CarryCrateState = { &M03_M03_Cratemover_CarryCrateState_run_fc, &M03_M03_Cratemover_CarryCrateState_enter_fc, &M03_M03_Cratemover_CarryCrateState_destroy_fc, 0, M03_M03_Cratemover_functions, 4, 5, &M03_M03_Cratemover_FetchCrateState, 0 };
const STATECONTROLLER M03_M03_Cratemover_FollowPathIdleState = { &M03_M03_Cratemover_FollowPathIdleState_run_fc, &M03_M03_Cratemover_FollowPathIdleState_enter_fc, 0, 0, M03_M03_Cratemover_functions, 3, 5, &M03_M03_Cratemover_state1, 0 };
const STATECONTROLLER M03_M03_Cratemover_state1 = { &SuspendState_run_fc, 0, 0, 0, M03_M03_Cratemover_functions, 2, 5, &M03_M03_Cratemover_root, 0 };
const STATECONTROLLER M03_M03_Cratemover_IdleState = { &M03_M03_Cratemover_IdleState_run_fc, 0, 0, 0, M03_M03_Cratemover_functions, 3, 5, &M03_M03_Cratemover_state1, 0 };
static const SCRIPTIMPORT M03_M03_Cratemover_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Cratemover_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Cratemover = {
    "M03_M03_Cratemover",
    sizeof(M03_M03_Cratemover_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Cratemover_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Cratemover_virtual_states,
    M03_M03_Cratemover_ProcessMessage,
    M03_M03_Cratemover_Initialize,
    M03_M03_Cratemover_statics,
    M03_M03_Cratemover_Imports,
    M03_M03_Cratemover_StaticImports,
    M03_M03_Cratemover_UnpackResources,
    M03_M03_Cratemover_UnpackStaticResources,
    M03_M03_Cratemover_properties
};

f32 M03_M03_Cratemover_PickUpCrateLeft100(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_PickUpCrateLeft100_Frame *frame;
    const volatile M03_M03_Cratemover_PickUpCrateLeft100_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Cratemover_PickUpCrateLeft100_Frame *)pFrame;
    vframe = (const volatile M03_M03_Cratemover_PickUpCrateLeft100_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Actor__Chkcolibeforeactor(pSS->m_rThis, 50.0f, 130.0f, &frame->itemPosition);
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickUpLeft100, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            frame->metakeyframenr = 0x11;
        }
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pickUpLeft100;
            playback->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Item__Putrhitemtopos(pSS->m_rThis, &frame->itemPosition);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pickUpLeft100;
            playback->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = 33.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Human_PlaceRightHandItem120Animation(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_PickUpCrateLeft120_Frame *frame;
    const volatile M03_M03_Cratemover_PickUpCrateLeft120_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Cratemover_PickUpCrateLeft120_Frame *)pFrame;
    vframe = (const volatile M03_M03_Cratemover_PickUpCrateLeft120_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Actor__Chkcolibeforeactor(pSS->m_rThis, 50.0f, 130.0f, &frame->itemPosition);
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickUpLeft120, eMeta_PICKUP);
        if (vframe->metakeyframenr < 0) {
            frame->metakeyframenr = 0x13;
        }
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pickUpLeft120;
            playback->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Item__Putrhitemtopos(pSS->m_rThis, &frame->itemPosition);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pickUpLeft120;
            playback->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = 39.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_PickUpCrateLeft75(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_PickUpCrateLeft75_Frame *frame;
    const volatile M03_M03_Cratemover_PickUpCrateLeft75_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Cratemover_PickUpCrateLeft75_Frame *)pFrame;
    vframe = (const volatile M03_M03_Cratemover_PickUpCrateLeft75_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Actor__Chkcolibeforeactor(pSS->m_rThis, 50.0f, 130.0f, &frame->itemPosition);
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickUpLeft75, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            frame->metakeyframenr = 0x15;
        }
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pickUpLeft75;
            playback->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Item__Putrhitemtopos(pSS->m_rThis, &frame->itemPosition);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pickUpLeft75;
            playback->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = 38.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_PickUpCrateByClearance(ScriptState *pSS) {
    struct DropCheckFrame {
        LocalVarEntry header;
        REF crateTarget;
        volatile f32 clearDistance;
        volatile f32 clampedDistance;
        v3 hitPosition;
    };
    struct DropCrateArgs {
        LocalVarEntry header;
        REF crateTarget;
        u8 tail[0x10];
    };
    typedef char CheckDropCheckFrame[sizeof(void *) != 4 || sizeof(struct DropCheckFrame) == 0x2C ? 1 : -1];
    typedef char CheckDropCrateArgs[sizeof(void *) != 4 || sizeof(struct DropCrateArgs) == 0x28 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct DropCheckFrame *frame = (struct DropCheckFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(struct DropCrateArgs));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct DropCrateArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->clearDistance = ScriptImports.Zhm3Actor__Chkcolibeforeactor(
            pSS->m_rThis, 50.0f, 130.0f, &frame->hitPosition);
        if (130.0f < frame->clearDistance) {
            frame->clearDistance = 130.0f;
        }
        frame->clampedDistance = frame->clearDistance;
        if (frame->clampedDistance < 85.0f) {
            if (frame->clampedDistance < 10.0f) {
                ((Alllevels_Human_PlaceRightHandItemDefaultAnimation_Frame *)pFrame->m_pNextVariables)->crateTarget = frame->crateTarget;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaceRightHandItemDefaultAnimation_fc);
                return SC_CONTINUE;
            case 2:;
            } else {
                ((M03_M03_Cratemover_PickUpCrateLeft75_Frame *)pFrame->m_pNextVariables)->crateTarget = frame->crateTarget;
                __ob_rt_call(pSS, pFrame, 3, &M03_M03_Cratemover_PickUpCrateLeft75_fc);
                return SC_CONTINUE;
            case 3:;
            }
        } else {
            if (frame->clampedDistance < 110.0f) {
                ((M03_M03_Cratemover_PickUpCrateLeft100_Frame *)pFrame->m_pNextVariables)->crateTarget = frame->crateTarget;
                __ob_rt_call(pSS, pFrame, 4, &M03_M03_Cratemover_PickUpCrateLeft100_fc);
                return SC_CONTINUE;
            case 4:;
            } else {
                ((M03_M03_Cratemover_PickUpCrateLeft120_Frame *)pFrame->m_pNextVariables)->crateTarget = frame->crateTarget;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceRightHandItem120Animation_fc);
                return SC_CONTINUE;
            case 5:;
            }
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    M03_M03_Cratemover_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->pickUpBox = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PickUp_Box");
        variables->putDownBox = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/PickPut/PutDown_Box");
        variables->pendingCrate = 0;
        variables->forward = 1;
        variables->crateIndex = 0;
        variables->carryBox = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/CarryBox");
        variables->civilianPerception = 0;
        variables->armedResponse = 1;
        variables->idleState = &M03_M03_Cratemover_FollowPathIdleState;
        variables->perception.level = eInterestlevel_Neutral;
        if (ScriptImports.Zlist__Getcount(variables->crates) == 0 || ScriptImports.Zlist__Getcount(variables->firstRoute) == 0 || ScriptImports.Zlist__Getcount(variables->secondRoute) == 0) {
            variables->idleState = &M03_M03_Cratemover_IdleState;
        }
        if (ScriptImports.Zlist__Getcount(variables->crates) != ScriptImports.Zlist__Getcount(variables->firstRoute) || ScriptImports.Zlist__Getcount(variables->crates) != ScriptImports.Zlist__Getcount(variables->secondRoute)) {
            variables->idleState = &M03_M03_Cratemover_IdleState;
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Cratemover_Imports(ScriptState *pSS) {
    M03_M03_Cratemover_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->crates, sizeof(pScriptVariables->crates));
    SF.Input(&pScriptVariables->firstRoute, sizeof(pScriptVariables->firstRoute));
    SF.Input(&pScriptVariables->secondRoute, sizeof(pScriptVariables->secondRoute));
    SF.Input(&pScriptVariables->carryMode, sizeof(pScriptVariables->carryMode));
}

void M03_M03_Cratemover_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (payload->event == 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Cratemover_WalkToCrateState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M03_M03_Cratemover_FetchCrateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Cratemover_FetchCrate_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Cratemover_FetchCrate_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Cratemover_FetchCrate_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_FetchCrateState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)(pScriptVariables->perception.level - 4) < 2U && ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
            pSS->m_Flags |= SC_KEEP_RUNNING;
            pScriptVariables->pendingCrate = ScriptImports.Zlist__Getref(pScriptVariables->crates, pScriptVariables->crateIndex);
            ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    M03_M03_Cratemover_PickUpBox_Frame M03_M03_Cratemover_PickUpBox;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Cratemover_FetchCrate_Children;

f32 M03_M03_Cratemover_FetchCrate(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CrateMoverVars {
        u8 pad_000[0x294];
        REF pendingCrate;
        u8 pad_298[8];
        s32 carryMode;
    };
    struct FetchCrateFrame {
        LocalVarEntry header;
        volatile FlagBits8 pickupFlags;
        u8 pad_15[3];
        volatile s32 moveResult;
    };
    struct MoveToArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 moveFlags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PickupCrateArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF crate;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCrateMoverVars[sizeof(void *) != 4 || sizeof(struct CrateMoverVars) == 0x2A4 ? 1 : -1];
    typedef char CheckFetchCrateFrame[sizeof(void *) != 4 || sizeof(struct FetchCrateFrame) == 0x1C ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Cratemover_FetchCrate_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Cratemover_Variables *vars = pSS->m_pScriptVariables;
    struct FetchCrateFrame *frame = (struct FetchCrateFrame *)pFrame;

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
        REF crate = vars->pendingCrate;
        if (crate != 0) {
            volatile struct MoveToArgs *args = (volatile struct MoveToArgs *)pFrame->m_pNextVariables;
            args->target = crate;
            args->callback = NULL;
            args->moveFlags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        break;
    }
    case 2: {
        struct MoveToArgs *moveArgs = (struct MoveToArgs *)pFrame->m_pNextVariables;
        s32 carryMode = vars->carryMode;
        frame->moveResult = moveArgs->result;
        if (carryMode == 0) {
            ((struct PickupCrateArgs *)moveArgs)->crate = vars->pendingCrate;
            __ob_rt_call(pSS, pFrame, 3, &M03_M03_Cratemover_PickUpBox_fc);
            return SC_CONTINUE;
        case 3:
            frame->pickupFlags.b0 = ((const struct PickupCrateArgs *)pFrame->m_pNextVariables)->result.b0;
        } else {
            ((struct PickupCrateArgs *)moveArgs)->crate = vars->pendingCrate;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithRightHand_fc);
            return SC_CONTINUE;
        case 4:
            frame->pickupFlags.b1 = ((const struct PickupCrateArgs *)pFrame->m_pNextVariables)->result.b0;
        }
        vars->pendingCrate = 0;
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Cratemover_CarryCrateState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_PickUpCrateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Cratemover_PickUpCrateState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    M03_M03_Cratemover_PickUpBox_Frame M03_M03_Cratemover_PickUpBox;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Cratemover_PickUpCrateState_run_Children;

f32 M03_M03_Cratemover_PickUpCrateState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CrateMoverVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, crateMoverFlags) + 1];
        s8 crateIndex;
        u8 pad_292[SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, carryMode) - (SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, crateMoverFlags) + 2)];
        s32 carryMode;
        REF crateList;
    };
    struct PickupStateFrame {
        LocalVarEntry header;
        volatile FlagBits8 pickupFlags;
    };
    struct PickupCrateArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        REF crate;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCrateMoverVars[sizeof(void *) != 4 || sizeof(struct CrateMoverVars) == 0x2A8 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Cratemover_PickUpCrateState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct CrateMoverVars *vars = (const struct CrateMoverVars *)pSS->m_pScriptVariables;
    struct PickupStateFrame *frame = (struct PickupStateFrame *)pFrame;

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
        if (vars->carryMode == 0) {
            ((struct PickupCrateArgs *)pFrame->m_pNextVariables)->crate =
                ScriptImports.Zlist__Getref(vars->crateList, vars->crateIndex);
            __ob_rt_call(pSS, pFrame, 2, &M03_M03_Cratemover_PickUpBox_fc);
            return SC_CONTINUE;
        case 2:
            frame->pickupFlags.b0 = ((const struct PickupCrateArgs *)pFrame->m_pNextVariables)->result.b0;
        } else {
            ((struct PickupCrateArgs *)pFrame->m_pNextVariables)->crate =
                ScriptImports.Zlist__Getref(vars->crateList, vars->crateIndex);
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithRightHand_fc);
            return SC_CONTINUE;
        case 3:
            frame->pickupFlags.b1 = ((const struct PickupCrateArgs *)pFrame->m_pNextVariables)->result.b0;
        }
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Cratemover_CarryCrateState;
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

f32 M03_M03_Cratemover_PutDownCrateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Cratemover_PutDownCrateState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M03_M03_Cratemover_PickUpCrateByClearance_Frame M03_M03_Cratemover_PickUpCrateByClearance;
    M03_M03_Cratemover_PutDownBox_Frame M03_M03_Cratemover_PutDownBox;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Cratemover_PutDownCrateState_run_Children;

f32 M03_M03_Cratemover_PutDownCrateState_run(ScriptState *pSS) {
    struct CrateMoverVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, crateMoverFlags)];
        union {
            ScriptFlagWord flags;
            struct {
                u8 flagsByte;
                s8 crateIndex;
            } fields;
        } state;
        u8 pad_294[SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, carryMode) - SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, pendingCrate)];
        s32 carryMode;
        REF crateList;
    };
    struct PlaceCrateArgs {
        LocalVarEntry header;
        REF crate;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckCrateMoverVars[sizeof(void *) != 4 || sizeof(struct CrateMoverVars) == 0x2A8 ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Cratemover_PutDownCrateState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct CrateMoverVars *vars = (struct CrateMoverVars *)pSS->m_pScriptVariables;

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
        if (vars->carryMode == 0) {
            ((M03_M03_Cratemover_PutDownBox_Frame *)pFrame->m_pNextVariables)->crate =
                ScriptImports.Zlist__Getref(vars->crateList, vars->state.fields.crateIndex);
            __ob_rt_call(pSS, pFrame, 2, &M03_M03_Cratemover_PutDownBox_fc);
            return SC_CONTINUE;
        case 2:;
        } else {
            ((M03_M03_Cratemover_PickUpCrateByClearance_Frame *)pFrame->m_pNextVariables)->crateTarget =
                ScriptImports.Zlist__Getref(vars->crateList, vars->state.fields.crateIndex);
            __ob_rt_call(pSS, pFrame, 3, &M03_M03_Cratemover_PickUpCrateByClearance_fc);
            return SC_CONTINUE;
        case 3:;
        }
        pSS->m_Flags |= SC_KEEP_RUNNING;
        vars->state.fields.crateIndex++;
        if (vars->state.fields.crateIndex >= ScriptImports.Zlist__Getcount(vars->crateList)) {
            vars->state.fields.crateIndex = 0;
            vars->state.flags.bits.b0 = !vars->state.flags.bits.b0;
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Cratemover_FollowPathIdleState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:;
        } else {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M03_M03_Cratemover_WalkToCrateState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 5:;
        }
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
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

f32 M03_M03_Cratemover_WalkToCrateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Cratemover_WalkToCrateState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_WalkToCrateState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeDirection[SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, crateMoverFlags)];
        u32 forward : 1;
        u32 : 7;
        s32 waypoint : 8;
        u32 : 16;
        u8 beforeRoutes[SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, firstRoute) - SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, pendingCrate)];
        REF firstRoute;
        REF secondRoute;
    } CratemoverVariables;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 playFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    typedef char check_cratemover_variables[(sizeof(void *) != 4 || sizeof(CratemoverVariables) == 0x2B0) ? 1 : -1];
    typedef char check_interaction_frame[(sizeof(void *) != 4 || sizeof(InteractionFrame) == 0x34) ? 1 : -1];
    LocalVarEntry *pFrame;
    volatile M03_M03_Cratemover_WalkToCrateState_run_Frame *vframe;
    LocalVarEntry *child;
    CratemoverVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Cratemover_WalkToCrateState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(InteractionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InteractionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->forward) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = ScriptImports.Zlist__Getref(variables->firstRoute, variables->waypoint);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = ScriptImports.Zlist__Getref(variables->secondRoute, variables->waypoint);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->forwardResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        goto change_state;
    case 3:
        vframe->backwardResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
change_state:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Cratemover_PickUpCrateState;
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

f32 M03_M03_Cratemover_CarryCrateState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Cratemover_CarryCrateState;
        if (pScriptVariables->carryMode == 0) {
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
            {
                volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables;
                args->clip = pScriptVariables->carryBox;
                args->mirror = 0;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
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

f32 M03_M03_Cratemover_CarryCrateState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Cratemover_Variables *pScriptVariables;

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
        if (pScriptVariables->carryMode == 0) {
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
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

f32 M03_M03_Cratemover_CarryCrateState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeDirection[SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, crateMoverFlags)];
        u32 forward : 1;
        u32 : 7;
        s32 waypoint : 8;
        u32 : 16;
        u8 beforeRoutes[SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, firstRoute) - SC_MEMBER_OFFSET(M03_M03_Cratemover_Variables, pendingCrate)];
        REF firstRoute;
        REF secondRoute;
    } CratemoverVariables;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 playFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    typedef char check_cratemover_variables[(sizeof(void *) != 4 || sizeof(CratemoverVariables) == 0x2B0) ? 1 : -1];
    typedef char check_interaction_frame[(sizeof(void *) != 4 || sizeof(InteractionFrame) == 0x34) ? 1 : -1];
    LocalVarEntry *pFrame;
    volatile M03_M03_Cratemover_CarryCrateState_run_Frame *vframe;
    LocalVarEntry *child;
    CratemoverVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Cratemover_CarryCrateState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(InteractionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InteractionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->forward) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = ScriptImports.Zlist__Getref(variables->secondRoute, variables->waypoint);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = ScriptImports.Zlist__Getref(variables->firstRoute, variables->waypoint);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->forwardResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        goto change_state;
    case 3:
        vframe->backwardResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
change_state:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Cratemover_PutDownCrateState;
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

f32 M03_M03_Cratemover_FollowPathIdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_FollowPathIdleState_run(ScriptState *pSS) {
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

f32 M03_M03_Cratemover_IdleState_run(ScriptState *pSS) {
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

void M03_M03_Cratemover_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M03_M03_Cratemover_on_waypointnotify(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M03_M03_Cratemover_PickUpBox_Children;

f32 M03_M03_Cratemover_PickUpBox(ScriptState *pSS) {
    Alllevels_Human_AttachItemToRightHand_Frame *next;
    LocalVarEntry *next2;
    Alllevels_Human_AttachItemToRightHand_Frame *next3;
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_PickUpBox_Frame *frame;
    volatile M03_M03_Cratemover_PickUpBox_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Cratemover_PickUpBox_Frame *)pFrame;
    vframe = (volatile M03_M03_Cratemover_PickUpBox_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(M03_M03_Cratemover_PickUpBox_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Cratemover_PickUpBox_Children);
        pFrame->m_lExitFunctionIndex = 5;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        vframe->flag1C_1 = 0;
        if (ScriptImports.Item__Getowner(vframe->crate) != 0) {
            goto copy_pickup_result;
        }
        if (ScriptImports.Item__Isitemhidden(vframe->crate)) {
            goto copy_pickup_result;
        }
        *(volatile s32 *)&frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->pickUpBox, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            *(volatile s32 *)&frame->metakeyframenr = 0x22;
        }
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->pickUpBox;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
copy_pickup_result:
        *(volatile s8 *)&frame->resultFlags = ((u32)(*(volatile u8 *)&frame->extraFlags & 0xFF) >> 1) & 1;
        break;
    case 2:
        next3 = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        next3->actor = pSS->m_rThis;
        next3->item = vframe->crate;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        vframe->flag1C_0 = next->frameFlags;
        vframe->flag1C_1 = *(volatile u8 *)&frame->extraFlags;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->pickUpBox;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = 45.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
        goto copy_pickup_result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_PutDownBox(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    M03_M03_Cratemover_PutDownBox_Frame *frame;
    const volatile M03_M03_Cratemover_PutDownBox_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Cratemover_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Cratemover_PutDownBox_Frame *)pFrame;
    vframe = (const volatile M03_M03_Cratemover_PutDownBox_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame);
        pFrame->m_lExitFunctionIndex = 4;
    case 1:
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zhm3Actor__Chkcolibeforeactor(pSS->m_rThis, 75.0f, 130.0f, &frame->itemPosition);
        frame->metakeyframenr = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, pScriptVariables->putDownBox, eMeta_PICKUP);
        if (vframe->metakeyframenr == -1) {
            frame->metakeyframenr = 0x1D;
        }
        next = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next;
            playback->clip = pScriptVariables->putDownBox;
            playback->mode = ANIMCON_StopMatching;
            playback->from = 0.0f;
            playback->to = (f32)vframe->metakeyframenr;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Item__Putrhitemtopos(pSS->m_rThis, &frame->itemPosition);
        next2 = pFrame->m_pNextVariables;
        {
            volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)next2;
            playback->clip = pScriptVariables->putDownBox;
            playback->mode = ANIMCON_StopMatching;
            playback->from = (f32)vframe->metakeyframenr;
            playback->to = 45.0f;
            playback->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Cratemover_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Cratemover_root_enter_fc);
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

void M03_M03_Cratemover_StaticImports(ScriptState *pSS) {
}

void M03_M03_Cratemover_Initialize(void) {
}

void M03_M03_Cratemover_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Cratemover_UnpackStaticResources(ScriptState *pSS) {
}
