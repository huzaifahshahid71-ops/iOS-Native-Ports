#include "openblood/decompiled.h"
#include "payloads.h"
#include "M09_M09_Civilian.h"

#define M09_M09_WEDDINGGANGBOSS_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        s32 weddingFlags; \
        struct { \
            u8 partnerSignalled : 1; \
            u8 holdingBucket : 1; \
            u8 waypointNotified : 1; \
            u8 waitForPartner : 1; \
            u8 followingPath : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state1NextState; \
    REF bucket; \
    REF importedRef2D8; \
    REF utilityBox; \
    REF repairWaitWaypoint; \
    s32 grave; \
    REF boxOperator; \
    REF sitDownWaypoint; \
    const FUNCTIONCONTROLLER *idleCallback; \
    const FUNCTIONCONTROLLER *startWalkingCallback; \
    anim chickenBucketAnimation; \
    anim lookLeftRightAnimation; \
    anim mourningAnimation; \
    anim bucketPickUpAnimation; \
    anim bucketPutDownAnimation; \
    anim shrugAnimation;

typedef struct {
    M09_M09_WEDDINGGANGBOSS_VARIABLES
} M09_M09_Weddinggangboss_Variables;
typedef char check_m09_m09_weddinggangboss_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    ZMSG command;
    u8 unknown1A[2];
    void *commandData;
    REF brokenBox;
    u8 unknown24[4];
} M09_M09_Weddinggangboss_BreakUtilityBoxState_run_Frame;
typedef char check_m09_m09_weddinggangboss_breakutilityboxstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_BreakUtilityBoxState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sptr waitResult;
    ZSC_EVENT unknown18;
} M09_M09_Weddinggangboss_WaitForEventState_run_Frame;
typedef char check_m09_m09_weddinggangboss_waitforeventstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_WaitForEventState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 owner : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distancebetweenobjects;
    s32 moveResult;
} M09_M09_Weddinggangboss_InvestigateItem_Frame;
typedef char check_m09_m09_weddinggangboss_investigateitem_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_InvestigateItem_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 turnResultFlagsPad;
    u8 unknown16;
    u8 unknown17;
} M09_M09_Weddinggangboss_MournAtGrave_Frame;
typedef char check_m09_m09_weddinggangboss_mournatgrave_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_MournAtGrave_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 pickedUp : 1;
            u16 : 14;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M09_M09_Weddinggangboss_PickUpBucket_Frame;
typedef char check_m09_m09_weddinggangboss_pickupbucket_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_PickUpBucket_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Frame;
typedef char check_m09_m09_weddinggangboss_startchickenbucketwalkstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitFlags;
    u8 unknown15[3];
    s32 walkResult;
} M09_M09_Weddinggangboss_SitDownState_run_Frame;
typedef char check_m09_m09_weddinggangboss_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_SitDownState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Frame;
typedef char check_m09_m09_weddinggangboss_waitforutilityboxrepairedstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Frame) == 0x18) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_CheckWaypointUsable_fc;
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_CoupleChatState;
extern const STATECONTROLLER M09_M09_Civilian_DeclineDrinkState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_LookAtTargetUnlessFighting_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayStandAnimation_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_root_enter_fc;
extern const STATECONTROLLER M09_M09_Civilian_WalkToToiletState;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_PlayGestureAnimations_fc;
extern const FUNCTIONCONTROLLER M09_M09_Civilian_AdjustFinalPerceptionLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_WarnHitmanState;
extern const SCRIPTCREATOR __ob_script_M09_M09_Civilian;
extern const STATECONTROLLER M09_M09_Civilian_root;
extern const STATECONTROLLER M09_M09_Civilian_DrinkState;
extern const STATECONTROLLER M09_M09_Civilian_WeddingGuestState;
void M09_M09_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_PlayChickenBucketAnimation_fc;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_MournAtGrave_fc;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_PickUpBucket_fc;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_StartChickenBucketWalkState;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_SitDownState_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_SitDownState;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_MournAtGraveState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_MournAtGraveState_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_MournAtGraveState;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_InvestigateItemState_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_InvestigateItemState;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_state5_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_state5;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_root_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_root;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_WaitForEventState_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_WaitForEventState;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_WalkingState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_WalkingState_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_WalkingState;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_BreakUtilityBoxState_run_fc;
const STATECONTROLLER M09_M09_Weddinggangboss_BreakUtilityBoxState;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_InvestigateItem_fc;
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_PutDownBucket_fc;
f32 M09_M09_Weddinggangboss_PlayChickenBucketAnimation(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_MournAtGrave(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_PickUpBucket(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_root_enter(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_StartChickenBucketWalkState_run(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_SitDownState_run(ScriptState *pSS);
void M09_M09_Weddinggangboss_Imports(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_MournAtGraveState_destroy(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_MournAtGraveState_run(ScriptState *pSS);
void M09_M09_Weddinggangboss_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_on_m09_continuewalking(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_on_m09_stopwatchingtv(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Weddinggangboss_InvestigateItemState_run(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_state5_run(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_root_run(ScriptState *pSS);
void M09_M09_Weddinggangboss_StaticImports(ScriptState *pSS);
void M09_M09_Weddinggangboss_Initialize(void);
f32 M09_M09_Weddinggangboss_WaitForEventState_run(ScriptState *pSS);
void M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_WalkingState_enter(ScriptState *pSS);
void M09_M09_Weddinggangboss_WalkingState_on_m09_continuewalking(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Weddinggangboss_WalkingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Weddinggangboss_WalkingState_run(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_BreakUtilityBoxState_run(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_InvestigateItem(ScriptState *pSS);
f32 M09_M09_Weddinggangboss_PutDownBucket(ScriptState *pSS);
void M09_M09_Weddinggangboss_UnpackResources(ScriptState *pSS);
void M09_M09_Weddinggangboss_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Weddinggangboss_functions[] = {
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
    &M09_M09_Civilian_AdjustFinalPerceptionLevel_fc,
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
    &M09_M09_Civilian_PlayGestureAnimations_fc,
    &M09_M09_Civilian_PlayStandAnimation_fc,
    &M09_M09_Civilian_LookAtTargetUnlessFighting_fc,
    &M09_M09_Weddinggangboss_InvestigateItem_fc,
    &M09_M09_Weddinggangboss_MournAtGrave_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Weddinggangboss_virtual_states[] = {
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
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
    &M09_M09_Civilian_WeddingGuestState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
    &M09_M09_Weddinggangboss_InvestigateItemState,
    &M09_M09_Weddinggangboss_StartChickenBucketWalkState,
    &M09_M09_Weddinggangboss_BreakUtilityBoxState,
    &M09_M09_Weddinggangboss_SitDownState,
};
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_PlayChickenBucketAnimation_fc = { M09_M09_Weddinggangboss_PlayChickenBucketAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_MournAtGrave_fc = { M09_M09_Weddinggangboss_MournAtGrave, sizeof(M09_M09_Weddinggangboss_MournAtGrave_Frame), SC_LOCALS_SIZE(M09_M09_Weddinggangboss_MournAtGrave_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_PickUpBucket_fc = { M09_M09_Weddinggangboss_PickUpBucket, sizeof(M09_M09_Weddinggangboss_PickUpBucket_Frame), SC_LOCALS_SIZE(M09_M09_Weddinggangboss_PickUpBucket_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_root_enter_fc = { M09_M09_Weddinggangboss_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_fc = { M09_M09_Weddinggangboss_StartChickenBucketWalkState_run, sizeof(M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Frame), SC_LOCALS_SIZE(M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_SitDownState_run_fc = { M09_M09_Weddinggangboss_SitDownState_run, sizeof(M09_M09_Weddinggangboss_SitDownState_run_Frame), SC_LOCALS_SIZE(M09_M09_Weddinggangboss_SitDownState_run_Frame, sitFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_MournAtGraveState_destroy_fc = { M09_M09_Weddinggangboss_MournAtGraveState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_MournAtGraveState_run_fc = { M09_M09_Weddinggangboss_MournAtGraveState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_InvestigateItemState_run_fc = { M09_M09_Weddinggangboss_InvestigateItemState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_state5_run_fc = { M09_M09_Weddinggangboss_state5_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_root_run_fc = { M09_M09_Weddinggangboss_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Weddinggangboss_WaitForEventState_run_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_WaitForEventState_run_Frame, waitResult), SC_MEMBER_END(M09_M09_Weddinggangboss_WaitForEventState_run_Frame, waitResult), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_WaitForEventState_run_Frame, unknown18), SC_MEMBER_END(M09_M09_Weddinggangboss_WaitForEventState_run_Frame, unknown18.pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_WaitForEventState_run_fc = { M09_M09_Weddinggangboss_WaitForEventState_run, sizeof(M09_M09_Weddinggangboss_WaitForEventState_run_Frame), SC_LOCALS_SIZE(M09_M09_Weddinggangboss_WaitForEventState_run_Frame, waitResult), M09_M09_Weddinggangboss_WaitForEventState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_fc = { M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run, sizeof(M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Frame), SC_LOCALS_SIZE(M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_WalkingState_enter_fc = { M09_M09_Weddinggangboss_WalkingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_WalkingState_run_fc = { M09_M09_Weddinggangboss_WalkingState_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Weddinggangboss_BreakUtilityBoxState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_BreakUtilityBoxState_run_Frame, command), SC_MEMBER_END(M09_M09_Weddinggangboss_BreakUtilityBoxState_run_Frame, commandData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_BreakUtilityBoxState_run_fc = { M09_M09_Weddinggangboss_BreakUtilityBoxState_run, sizeof(M09_M09_Weddinggangboss_BreakUtilityBoxState_run_Frame), SC_LOCALS_SIZE(M09_M09_Weddinggangboss_BreakUtilityBoxState_run_Frame, turnFlags), M09_M09_Weddinggangboss_BreakUtilityBoxState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_InvestigateItem_fc = { M09_M09_Weddinggangboss_InvestigateItem, sizeof(M09_M09_Weddinggangboss_InvestigateItem_Frame), SC_LOCALS_SIZE(M09_M09_Weddinggangboss_InvestigateItem_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Weddinggangboss_PutDownBucket_fc = { M09_M09_Weddinggangboss_PutDownBucket, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Weddinggangboss_root_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, idleCallback), SC_MEMBER_END(M09_M09_Weddinggangboss_Variables, startWalkingCallback), FIXUP_END };
const STATECONTROLLER M09_M09_Weddinggangboss_root = { &M09_M09_Weddinggangboss_root_run_fc, &M09_M09_Weddinggangboss_root_enter_fc, 0, 0, M09_M09_Weddinggangboss_functions, 1, 7, &M09_M09_Civilian_root, M09_M09_Weddinggangboss_root_strings };
const STATECONTROLLER M09_M09_Weddinggangboss_StartChickenBucketWalkState = { &M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_fc, 0, 0, 0, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
const STATECONTROLLER M09_M09_Weddinggangboss_SitDownState = { &M09_M09_Weddinggangboss_SitDownState_run_fc, 0, 0, 0, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
const STATECONTROLLER M09_M09_Weddinggangboss_MournAtGraveState = { &M09_M09_Weddinggangboss_MournAtGraveState_run_fc, 0, &M09_M09_Weddinggangboss_MournAtGraveState_destroy_fc, 0, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
const STATECONTROLLER M09_M09_Weddinggangboss_InvestigateItemState = { &M09_M09_Weddinggangboss_InvestigateItemState_run_fc, 0, 0, 0, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
const STATECONTROLLER M09_M09_Weddinggangboss_state5 = { &M09_M09_Weddinggangboss_state5_run_fc, 0, 0, 0, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
const STATECONTROLLER M09_M09_Weddinggangboss_WaitForEventState = { &M09_M09_Weddinggangboss_WaitForEventState_run_fc, 0, 0, 0, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
const STATECONTROLLER M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState = { &M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_fc, 0, 0, M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_messages, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
const STATECONTROLLER M09_M09_Weddinggangboss_WalkingState = { &M09_M09_Weddinggangboss_WalkingState_run_fc, &M09_M09_Weddinggangboss_WalkingState_enter_fc, 0, M09_M09_Weddinggangboss_WalkingState_messages, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
const STATECONTROLLER M09_M09_Weddinggangboss_BreakUtilityBoxState = { &M09_M09_Weddinggangboss_BreakUtilityBoxState_run_fc, 0, 0, 0, M09_M09_Weddinggangboss_functions, 2, 7, &M09_M09_Weddinggangboss_root, 0 };
static const SCRIPTIMPORT M09_M09_Weddinggangboss_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Weddinggangboss_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u8 walkFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 walkFlagsPad[3];
    u8 unknown4[56];
} M09_M09_Weddinggangboss_WalkingState_Variables;
typedef char check_m09_m09_weddinggangboss_walkingstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Weddinggangboss_WalkingState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Weddinggangboss_WalkingState_Variables walkingState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Weddinggangboss_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Weddinggangboss = {
    "M09_M09_Weddinggangboss",
    sizeof(M09_M09_Weddinggangboss_Variables),
    sizeof(M09_M09_Weddinggangboss_StateVariables),
    &M09_M09_Weddinggangboss_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Weddinggangboss_virtual_states,
    M09_M09_Weddinggangboss_ProcessMessage,
    M09_M09_Weddinggangboss_Initialize,
    M09_M09_Weddinggangboss_statics,
    M09_M09_Weddinggangboss_Imports,
    M09_M09_Weddinggangboss_StaticImports,
    M09_M09_Weddinggangboss_UnpackResources,
    M09_M09_Weddinggangboss_UnpackStaticResources,
    M09_M09_Weddinggangboss_properties
};


typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M09_M09_Weddinggangboss_PlayChickenBucketAnimation_Children;

f32 M09_M09_Weddinggangboss_PlayChickenBucketAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Weddinggangboss_PlayChickenBucketAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Weddinggangboss_PlayChickenBucketAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->weddingFlags & 2) {
            next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            *(volatile u16 *)&next->clip = pScriptVariables->chickenBucketAnimation;
            *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->chickenBucketAnimation;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 4:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->chickenBucketAnimation;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = pScriptVariables->chickenBucketAnimation;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Weddinggangboss_MournAtGrave_Children;

f32 M09_M09_Weddinggangboss_MournAtGrave(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Weddinggangboss_MournAtGrave_Frame *frame;
    LocalVarEntry *child;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Weddinggangboss_MournAtGrave_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Weddinggangboss_MournAtGrave_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Weddinggangboss_MournAtGrave_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->grave;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnResultFlags = (frame->turnResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M09/Oneliners/WeddingGangBossAtGrave/M09_WGBAG_01WGB");
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->mourningAnimation;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->mourningAnimation;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->mourningAnimation;
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Weddinggangboss_PickUpBucket_Children;

f32 M09_M09_Weddinggangboss_PickUpBucket(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned;
        u8 animate : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr item;
    } PickUpArguments;
    typedef char check_pick_up_arguments[(sizeof(void *) != 4 || sizeof(PickUpArguments) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile u8 turned : 1;
        volatile u8 pickedUp : 1;
        u8 : 6;
        u8 padding[3];
    } PickUpFrame;
    typedef char check_pick_up_frame[(sizeof(void *) != 4 || sizeof(PickUpFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PickUpFrame *frame = (PickUpFrame *)pFrame;
    M09_M09_Weddinggangboss_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M09_M09_Weddinggangboss_PickUpBucket_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Weddinggangboss_PickUpBucket_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile TurnArguments *turn = (volatile TurnArguments *)pFrame->m_pNextVariables;
        variables->pickUpLeft = variables->bucketPickUpAnimation;
        turn->target = variables->bucket;
        turn->animate = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        PickUpArguments *pickUp = (PickUpArguments *)pFrame->m_pNextVariables;
        frame->turned = ((const TurnArguments *)pickUp)->turned;
        pickUp->item = variables->bucket;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->pickedUp = ((const PickUpArguments *)pFrame->m_pNextVariables)->pickedUp;
        variables->holdingBucket = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Weddinggangboss_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Weddinggangboss_Variables *variables = pSS->m_pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->bucketPickUpAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Bucket_PickUp");
        variables->bucketPutDownAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Bucket_PutDown");
        variables->chickenBucketAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Chicken_Bucket");
        variables->lookLeftRightAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookLeftRight");
        variables->shrugAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Shrug_Shoulder");
        variables->mourningAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Mourning");
        variables->humanFlag25 = 0;
        variables->holdingBucket = 0;
        variables->followingPath = 0;
        variables->waitForPartner = 0;
        variables->partnerSignalled = 1;
        variables->civilianPerception = 0;
        variables->armedResponse = 1;
        variables->startWalkingCallback = NULL;
        variables->idleCallback = NULL;
        variables->fallDeathHeight = 50.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Children;

f32 M09_M09_Weddinggangboss_StartChickenBucketWalkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Frame *frame;
    volatile M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *child;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Weddinggangboss_StartChickenBucketWalkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)pScriptVariables->state1NextState;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnFlags = (vframe->turnFlags & 0xFE) | (next->frameFlags & 1);
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Weddinggangboss_WalkingState;
        pScriptVariables->idleCallback = 0;
        pScriptVariables->startWalkingCallback = &M09_M09_Weddinggangboss_PlayChickenBucketAnimation_fc;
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M09_M09_Weddinggangboss_SitDownState_run_Children;

f32 M09_M09_Weddinggangboss_SitDownState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Weddinggangboss_SitDownState_run_Frame *frame;
    volatile M09_M09_Weddinggangboss_SitDownState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    Alllevels_Human_SitDown_Frame *next2;
    LocalVarEntry *child;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Weddinggangboss_SitDownState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Weddinggangboss_SitDownState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Weddinggangboss_SitDownState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Weddinggangboss_SitDownState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->sitDownWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Human_SitDown_Frame *vargs = (volatile Alllevels_Human_SitDown_Frame *)next2;
            vargs->duration = 0;
            vargs->postureArg = 0;
            vargs->staySeatedByte &= 0xFE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 3:
        vframe->sitFlags = (frame->sitFlags & 0xFE) | (((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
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

void M09_M09_Weddinggangboss_Imports(ScriptState *pSS) {
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2D8, sizeof(pScriptVariables->importedRef2D8));
    SF.Input(&pScriptVariables->bucket, sizeof(pScriptVariables->bucket));
    SF.Input(&pScriptVariables->state1NextState, sizeof(pScriptVariables->state1NextState));
    SF.Input(&pScriptVariables->repairWaitWaypoint, sizeof(pScriptVariables->repairWaitWaypoint));
    SF.Input(&pScriptVariables->utilityBox, sizeof(pScriptVariables->utilityBox));
    SF.Input(&pScriptVariables->boxOperator, sizeof(pScriptVariables->boxOperator));
    SF.Input(&pScriptVariables->sitDownWaypoint, sizeof(pScriptVariables->sitDownWaypoint));
    SF.Input(&pScriptVariables->grave, sizeof(pScriptVariables->grave));
}

f32 M09_M09_Weddinggangboss_MournAtGraveState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Weddinggangboss_MournAtGraveState_run(ScriptState *pSS) {
    typedef union {
        LocalVarEntry header;
        ScriptStateChangeArguments transition;
        ScriptStateTransitionFrame stateChange;
    } WalkingFrame;
    LocalVarEntry *frame = __ob_rt_frame(pSS);
    M09_M09_Weddinggangboss_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(frame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        frame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (frame->m_pNextVariables == NULL) {
            frame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        frame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        frame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, frame, 2, &M09_M09_Weddinggangboss_PutDownBucket_fc);
        return SC_CONTINUE;
    case 2:
        vars->idleCallback = &M09_M09_Weddinggangboss_InvestigateItem_fc;
        ((WalkingFrame *)frame->m_pNextVariables)->transition.target = &M09_M09_Weddinggangboss_WalkingState;
        vars->startWalkingCallback = &M09_M09_Weddinggangboss_MournAtGrave_fc;
        __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        frame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(frame->m_pNextVariables);
        frame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}
void M09_M09_Weddinggangboss_on_breakutilbox(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_breakutilbox_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 weddingFlags2;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->utilityBox == payload->utilityBox) {
        weddingFlags2 = pScriptVariables->weddingFlags;
        pScriptVariables->weddingFlags = weddingFlags2 & ~1;
        if (weddingFlags2 & 4) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddinggangboss_BreakUtilityBoxState;
            __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

void M09_M09_Weddinggangboss_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Zhm3Actor__Die(pSS->m_rThis);
}

void M09_M09_Weddinggangboss_on_m09_continuewalking(ScriptState *pSS, ZMSG msg, void *pData) {
    struct GangBossVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, idleState)];
        const STATECONTROLLER *resumeState;
        u8 pad_02C[SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, weddingFlags) - SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, approachSource)];
        ScriptFlagWord bossFlags;
    };
    typedef char check_wgb_0bd31c_layout[(sizeof(void *) != 4 ||
                                             sizeof(struct GangBossVars) == 0x2D0)
            ? 1
            : -1];

    struct GangBossVars *vars = (struct GangBossVars *)pSS->m_pScriptVariables;
    u16 frameSize = 0;
    LocalVarEntry *frame;

    if (frameSize < SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize) {
        frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    }
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    if (vars->bossFlags.bits.b4) {
        vars->bossFlags.bits.b2 = 0;
        vars->resumeState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, frame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Weddinggangboss_on_m09_stopwatchingtv(ScriptState *pSS, ZMSG msg, void *pData) {
    struct GangBossVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *resumeState;
        u8 pad_02C[0x2A0];
        ScriptFlagWord bossFlags;
    };
    typedef char check_wgb_0bd3e4_layout[(sizeof(void *) != 4 ||
                                             sizeof(struct GangBossVars) == 0x2D0)
            ? 1
            : -1];

    M09_M09_Weddinggangboss_Variables *vars = pSS->m_pScriptVariables;
    u16 frameSize = 0;
    LocalVarEntry *frame;

    if (frameSize < SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize) {
        frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    }
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    if (vars->waypointNotified && !vars->followingPath) {
        vars->waypointNotified = 0;
        vars->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, frame, 13, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Weddinggangboss_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
    enum {
        WatchingTelevision = 1 << 2,
        WeddingBellRang = 1 << 4,
    };
    M09_M09_Weddinggangboss_Variables *vars = pSS->m_pScriptVariables;
    u16 size = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (size != 0) {
        frame = SF.Alloc(size);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    if (!(vars->weddingFlags & WeddingBellRang)) {
        vars->weddingFlags |= WeddingBellRang;
        if (!(vars->weddingFlags & WatchingTelevision)) {
            ScriptImports.Pathfollower__Setwaypointlist(
                ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower"), 1);
            vars->idleState = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call(pSS, frame, 11, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        }
    }
    if (size != 0) {
        SF.Free(frame);
    }
}
void M09_M09_Weddinggangboss_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_utilboxrepaired_Payload *payload = pData;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->utilityBox == payload->utilityBox) {
        pScriptVariables->partnerSignalled = 1;
    }
}

void M09_M09_Weddinggangboss_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 waypointEvent;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    waypointEvent = payload->event;
    if (waypointEvent == 0) {
        if (pScriptVariables->weddingFlags & 0x10) {
            ScriptImports.Pathfollower__Setwaypointlist(ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower"), 0);
        }
        pScriptVariables->waypointNotified = 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddinggangboss_WaitForEventState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    } else {
        if (waypointEvent == 1) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddinggangboss_InvestigateItemState;
            __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
free_state_frame:
            SF.Free(stateFrame);
            return;
        }
        if (waypointEvent == 2) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddinggangboss_MournAtGraveState;
            __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
            goto free_state_frame;
        }
        if (waypointEvent == 3) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddinggangboss_StartChickenBucketWalkState;
            __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
            goto free_state_frame;
        }
        if (waypointEvent == 4) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddinggangboss_state5;
            __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
        }
    }
    goto free_state_frame;
}

void M09_M09_Weddinggangboss_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M09_M09_Weddinggangboss_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_utilboxrepaired:
        M09_M09_Weddinggangboss_on_utilboxrepaired(pSS, msg, pData);
        return;
    case MSG_breakutilbox:
        M09_M09_Weddinggangboss_on_breakutilbox(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M09_M09_Weddinggangboss_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_m09_stopwatchingtv:
        M09_M09_Weddinggangboss_on_m09_stopwatchingtv(pSS, msg, pData);
        return;
    case MSG_m09_continuewalking:
        M09_M09_Weddinggangboss_on_m09_continuewalking(pSS, msg, pData);
        return;
    case MSG_m09_weddingbell:
        M09_M09_Weddinggangboss_on_m09_weddingbell(pSS, msg, pData);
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

f32 M09_M09_Weddinggangboss_InvestigateItemState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Weddinggangboss_InvestigateItem_Frame);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Weddinggangboss_InvestigateItem_fc);
        return SC_CONTINUE;
    case 2:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 3, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Weddinggangboss_state5_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(LocalVarEntry);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Weddinggangboss_PutDownBucket_fc);
        return SC_CONTINUE;
    case 2:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 3, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Weddinggangboss_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Weddinggangboss_root_enter_fc);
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

void M09_M09_Weddinggangboss_StaticImports(ScriptState *pSS) {
}

void M09_M09_Weddinggangboss_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame Alllevels_Basefunc_SendDelayedMessageInFork;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Weddinggangboss_WaitForEventState_run_Children;

f32 M09_M09_Weddinggangboss_WaitForEventState_run(ScriptState *pSS) {
    struct GangBossVars {
        u8 pad_000[0x2CC];
        ScriptFlagWord bossFlags;
    };
    struct WaitEventFrame {
        LocalVarEntry header;
        sptr waitResult;
        ZSC_EVENT waitEvent;
    };
    struct WaitForEventArgs {
        LocalVarEntry header;
        sptr result;
        f32 timeout;
        REF target;
        ZSC_EVENT event;
    };
    typedef char check_wgb_s6_layout[(sizeof(void *) != 4 || (sizeof(struct GangBossVars) == 0x2D0 && sizeof(struct WaitEventFrame) == 0x20 && sizeof(struct WaitForEventArgs) == 0x28)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Weddinggangboss_Variables *vars = pSS->m_pScriptVariables;
    struct WaitEventFrame *frame = (struct WaitEventFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Weddinggangboss_WaitForEventState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Weddinggangboss_WaitForEventState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct WaitEventFrame *vframe = frame;
        volatile struct WaitForEventArgs *waitArgs = (volatile struct WaitForEventArgs *)pFrame->m_pNextVariables;
        vframe->waitEvent.pData = NULL;
        vframe->waitEvent.zmsg = MSG_m09_stopwatchingtv;
        waitArgs->target = pSS->m_rThis;
        waitArgs->event = *(const volatile ZSC_EVENT *)&frame->waitEvent;
        waitArgs->timeout = 60.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct WaitForEventArgs *waitArgs = (struct WaitForEventArgs *)pFrame->m_pNextVariables;
        frame->waitResult = waitArgs->result;
        if (vars->partnerSignalled) {
            ((ScriptStateTransitionFrame *)waitArgs)->target = &M09_M09_Weddinggangboss_SitDownState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:
            goto state_loop_3;
        } else {
            ((ScriptStateTransitionFrame *)waitArgs)->target = &M09_M09_Weddinggangboss_BreakUtilityBoxState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:
            goto state_loop_4;
        }
    }
    default:
state_loop_3:
state_loop_4:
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

void M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_on_utilboxrepaired(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_utilboxrepaired_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->utilityBox == payload->utilityBox) {
        pScriptVariables->partnerSignalled = 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Weddinggangboss_SitDownState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_utilboxrepaired:
        M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_on_utilboxrepaired(pSS, msg, pData);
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
} M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Children;

f32 M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->repairWaitWaypoint);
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

f32 M09_M09_Weddinggangboss_WalkingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Weddinggangboss_WalkingState_Variables *pStateVariables;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->walkFlags &= 0xFE;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Weddinggangboss_WalkingState_on_m09_continuewalking(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Weddinggangboss_WalkingState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->walkFlags |= 1;
}

void M09_M09_Weddinggangboss_WalkingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_continuewalking:
        M09_M09_Weddinggangboss_WalkingState_on_m09_continuewalking(pSS, msg, pData);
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

f32 M09_M09_Weddinggangboss_WalkingState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GangBossVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, weddingFlags)];
        ScriptFlagWord bossFlags;
        u8 pad_2D0[SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, idleCallback) - SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, state1NextState)];
        const FUNCTIONCONTROLLER *postCallback;
        const FUNCTIONCONTROLLER *preCallback;
    };
    struct GangBossStateVars {
        FlagBits8 stateFlags;
    };
    typedef char check_wgb_s8_layout[(sizeof(void *) != 4 || (sizeof(struct GangBossVars) == 0x2F8 && sizeof(struct GangBossStateVars) == 0x1)) ? 1 : -1];

    u16 frameSize = 0;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct GangBossVars *vars = (const struct GangBossVars *)pSS->m_pScriptVariables;
    const struct GangBossStateVars *state = (const struct GangBossStateVars *)pSS->m_pStateVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        const FUNCTIONCONTROLLER *pre = vars->preCallback;
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        if (pre != NULL) {
            u16 preSize = pre->m_lInputSize;
            if (frameSize < preSize) {
                frameSize = preSize;
            }
        }
        if (vars->postCallback != NULL) {
            u16 postSize = vars->postCallback->m_lInputSize;
            if (frameSize < postSize) {
                frameSize = postSize;
            }
        }
        if (frameSize != 0) {
            pFrame->m_pNextVariables = SF.Alloc(frameSize);
            if (pFrame->m_pNextVariables == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->preCallback != NULL) {
            __ob_rt_call(pSS, pFrame, 2, vars->preCallback);
            return SC_CONTINUE;
        }
    case 2:
        if (state->stateFlags.b0 || !vars->bossFlags.bits.b3) {
            if (vars->postCallback != NULL) {
                __ob_rt_call(pSS, pFrame, 3, vars->postCallback);
                return SC_CONTINUE;
            }
        case 3:
            __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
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

f32 M09_M09_Weddinggangboss_BreakUtilityBoxState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turnFlags;
        u8 beforeCommand[3];
        volatile ZMSG command;
        void *volatile commandData;
        volatile REF brokenBox;
        volatile ScriptArgumentWord moveResult;
    } BreakBoxFrame;
    typedef struct {
        LocalVarEntry header;
        volatile u8 turnFlags;
    } FaceResult;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord resultWord;
        u8 faceTarget : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        volatile u8 turned : 1;
        u8 : 7;
        u8 quick : 1;
        u8 : 7;
        f32 tolerance;
        REF target;
    } FaceArguments;
    enum { Turned = 1 << 0 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Weddinggangboss_Variables *vars = pSS->m_pScriptVariables;
    BreakBoxFrame *frame = (BreakBoxFrame *)pFrame;
    volatile BreakBoxFrame *vframe = (volatile BreakBoxFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveArguments *arguments = (volatile MoveArguments *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)arguments;
            vargs->target = vars->boxOperator;
            vargs->followUp = NULL;
            vargs->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        volatile FaceArguments *arguments = (volatile FaceArguments *)child;
        frame->moveResult = ((const MoveArguments *)child)->resultWord;
        {
            volatile Alllevels_Human_TurnToFaceObject_Frame *vargs = (volatile Alllevels_Human_TurnToFaceObject_Frame *)arguments;
            vargs->target = vars->boxOperator;
            vargs->quickTurn = 0;
        }
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        vframe->turnFlags = (frame->turnFlags & ~Turned) |
            (((const FaceResult *)pFrame->m_pNextVariables)->turnFlags & Turned);
        frame->brokenBox = vars->utilityBox;
        frame->commandData = (void *)&frame->brokenBox;
        frame->command = MSG_breakutilbox;
        SF.SendCommand(vars->boxOperator, frame->command, frame->commandData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Weddinggangboss_WaitForUtilityBoxRepairedState;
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
typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M09_M09_Weddinggangboss_PickUpBucket_Frame M09_M09_Weddinggangboss_PickUpBucket;
} M09_M09_Weddinggangboss_InvestigateItem_Children;

f32 M09_M09_Weddinggangboss_InvestigateItem(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GangBossVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, bucket)];
        REF targetItem;
        u8 pad_2D8[SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, lookLeftRightAnimation) - SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, importedRef2D8)];
        anim noticeAnim;
        u8 pad_2FC[SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, shrugAnimation) - SC_MEMBER_OFFSET(M09_M09_Weddinggangboss_Variables, mourningAnimation)];
        anim fallbackAnim;
    };
    struct CheckItemFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 distance;
        volatile s32 moveResult;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct MoveToTargetArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    typedef char check_wgb_f186_layout[(sizeof(void *) != 4 || (sizeof(struct GangBossVars) == 0x304 && sizeof(struct CheckItemFrame) == 0x20 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct MoveToTargetArgs) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct GangBossVars *vars = (const struct GangBossVars *)pSS->m_pScriptVariables;
    struct CheckItemFrame *frame = (struct CheckItemFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Weddinggangboss_InvestigateItem_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Weddinggangboss_InvestigateItem_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->distance = ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->targetItem);
        frame->flags.b1 = ScriptImports.Item__Getowner(vars->targetItem);
        if (!frame->flags.b1 && frame->distance < 100.0f) {
            __ob_rt_call(pSS, pFrame, 2, &M09_M09_Weddinggangboss_PickUpBucket_fc);
            return SC_CONTINUE;
        case 2:
            break;
        }
        if (!frame->flags.b1 && frame->distance < 500.0f) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->noticeAnim;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 3: {
            volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
            faceArgs->target = vars->targetItem;
            faceArgs->flags.b0 = 0;
            ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 4: {
            volatile struct MoveToTargetArgs *moveArgs = (volatile struct MoveToTargetArgs *)pFrame->m_pNextVariables;
            frame->flags.b0 = ((const struct FaceTargetArgs *)moveArgs)->result.b0;
            moveArgs->target = vars->targetItem;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        case 5:
            frame->moveResult = ((const struct MoveToTargetArgs *)pFrame->m_pNextVariables)->result;
            __ob_rt_call(pSS, pFrame, 6, &M09_M09_Weddinggangboss_PickUpBucket_fc);
            return SC_CONTINUE;
        case 6:
            break;
        } else {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->noticeAnim;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 7: {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->fallbackAnim;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        case 8:
            break;
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Weddinggangboss_PutDownBucket(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Weddinggangboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlaceLeftHandItem_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlaceLeftHandItem_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->weddingFlags & 2) {
            ((Alllevels_Human_PlaceLeftHandItem_Frame *)pFrame->m_pNextVariables)->glass = pScriptVariables->bucket;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaceLeftHandItem_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        pScriptVariables->holdingBucket = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Weddinggangboss_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Weddinggangboss_UnpackStaticResources(ScriptState *pSS) {
}
