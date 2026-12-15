#include "openblood/decompiled.h"
#include "M09_M09_Levelcontrol.h"
#include "payloads.h"
#include "M09_M09_Civilian.h"
#include "module-support.h"
#include "Alllevels/Civilian.h"
#include "M09_M09_Blackwiddow.h"

#define M09_M09_PRIESTREDNECK_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        s32 priestFlags; \
        struct { \
            u8 flag2CC_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 insideAreaCount; \
    REF arrivalObject; \
    REF guestC; \
    REF guestD; \
    REF carriedItem; \
    REF abortTarget; \
    REF arrivalProp; \
    REF importedRef2EC; \
    REF importedRef2F0; \
    REF guestA; \
    REF activeGuest; \
    REF importedRef2FC; \
    REF activationTarget; \
    REF activationTarget2; \
    REF itemContainer; \
    REF bellRinger; \
    REF importedRef310; \
    REF ceremonySpot; \
    REF levelControl; \
    anim arriveClip; \
    anim declineClip; \
    anim drinkAnim; \
    anim giveBlessingAnim; \
    anim headLookAnim; \
    anim uBCarryBibleAnim;

typedef struct {
    M09_M09_PRIESTREDNECK_VARIABLES
} M09_M09_Priestredneck_Variables;
typedef char check_m09_m09_priestredneck_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_Variables) == 0x328) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 abortTarget;
    u32 levelControlScript;
} M09_M09_Priestredneck_AbortWedding_Frame;
typedef char check_m09_m09_priestredneck_abortwedding_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_AbortWedding_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Priestredneck_root_enter_Frame;
typedef char check_m09_m09_priestredneck_root_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 idleLoops;
    u8 unknown15[3];
    s32 speechResult1;
    s32 speechResult3;
    s32 speechResult5;
    s32 speechResult7;
} M09_M09_Priestredneck_WeddingCeremonyState_run_Frame;
typedef char check_m09_m09_priestredneck_weddingceremonystate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_WeddingCeremonyState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Priestredneck_WalkToWeddingSpotState_run_Frame;
typedef char check_m09_m09_priestredneck_walktoweddingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_WalkToWeddingSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Frame;
typedef char check_m09_m09_priestredneck_waitatweddingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M09_M09_Priestredneck_DeclineDrinkState_run_Frame;
typedef char check_m09_m09_priestredneck_declinedrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_DeclineDrinkState_run_Frame) == 0x18) ? 1 : -1];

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
    REF guestScript;
    s32 moveResult;
} M09_M09_Priestredneck_ChatWithGuestState_run_Frame;
typedef char check_m09_m09_priestredneck_chatwithgueststate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_ChatWithGuestState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15;
    s16 anim;
} M09_M09_Priestredneck_DrinkState_run_Frame;
typedef char check_m09_m09_priestredneck_drinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_DrinkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnFlags;
        struct {
            u8 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 turnFlagsPad[3];
    ScriptArgumentWord moveResult;
} M09_M09_Priestredneck_PickUpDrinkState_run_Frame;
typedef char check_m09_m09_priestredneck_pickupdrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_PickUpDrinkState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 controller;
} M09_M09_Priestredneck_RequestBellRingState_enter_Frame;
typedef char check_m09_m09_priestredneck_requestbellringstate_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_RequestBellRingState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 facingFlags;
    u8 unknown15[3];
    s32 speechResult;
    u8 unknown1C[4];
} M09_M09_Priestredneck_RequestBellRingState_run_Frame;
typedef char check_m09_m09_priestredneck_requestbellringstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_RequestBellRingState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_RunDialogueExchange_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const STATECONTROLLER M09_M09_Civilian_CoupleChatState;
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
extern const FUNCTIONCONTROLLER M09_M09_Levelcontrol_AbortWeddingViaBell_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M09_M09_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M09_M09_Priestredneck_AbortWedding_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DeclineDrinkState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DeclineDrinkState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DeclineDrinkState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_DeclineDrinkState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_ArriveState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_ArriveState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_ChatWithGuestState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_ChatWithGuestState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DrinkState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DrinkState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DrinkState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_DrinkState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_HoldItemState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_HoldItemState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_PickUpDrinkState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_PickUpDrinkState;
const STATECONTROLLER M09_M09_Priestredneck_HoldItemState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_RequestBellRingState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_RequestBellRingState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_RequestBellRingState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_RequestBellRingState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WaitForAreaClearState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_WaitForAreaClearState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WeddingCeremonyState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WeddingCeremonyState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WeddingCeremonyState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_WeddingCeremonyState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WeddingState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WalkToWeddingSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WalkToWeddingSpotState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_WalkToWeddingSpotState;
const STATECONTROLLER M09_M09_Priestredneck_WeddingState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WaitAtWeddingSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WaitAtWeddingSpotState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WaitAtWeddingSpotState_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_WaitAtWeddingSpotState;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_EnterIdle_fc;
const FUNCTIONCONTROLLER M09_M09_Priestredneck_root_run_fc;
const STATECONTROLLER M09_M09_Priestredneck_root;
f32 M09_M09_Priestredneck_AbortWedding(ScriptState *pSS);
f32 M09_M09_Priestredneck_DeclineDrinkState_enter(ScriptState *pSS);
f32 M09_M09_Priestredneck_DeclineDrinkState_destroy(ScriptState *pSS);
f32 M09_M09_Priestredneck_DeclineDrinkState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_root_enter(ScriptState *pSS);
void M09_M09_Priestredneck_Imports(ScriptState *pSS);
void M09_M09_Priestredneck_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Priestredneck_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Priestredneck_on_m09_abortwedding(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Priestredneck_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Priestredneck_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Priestredneck_ArriveState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_ChatWithGuestState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_DrinkState_enter(ScriptState *pSS);
f32 M09_M09_Priestredneck_DrinkState_destroy(ScriptState *pSS);
f32 M09_M09_Priestredneck_DrinkState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_HoldItemState_enter(ScriptState *pSS);
f32 M09_M09_Priestredneck_HoldItemState_destroy(ScriptState *pSS);
f32 M09_M09_Priestredneck_PickUpDrinkState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_RequestBellRingState_enter(ScriptState *pSS);
f32 M09_M09_Priestredneck_RequestBellRingState_destroy(ScriptState *pSS);
f32 M09_M09_Priestredneck_RequestBellRingState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_WaitForAreaClearState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_WeddingCeremonyState_enter(ScriptState *pSS);
f32 M09_M09_Priestredneck_WeddingCeremonyState_destroy(ScriptState *pSS);
void M09_M09_Priestredneck_WeddingCeremonyState_on_m09_ceremonyspeech(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Priestredneck_WeddingCeremonyState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Priestredneck_WeddingCeremonyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Priestredneck_WeddingCeremonyState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_WeddingState_enter(ScriptState *pSS);
f32 M09_M09_Priestredneck_WalkToWeddingSpotState_enter(ScriptState *pSS);
f32 M09_M09_Priestredneck_WalkToWeddingSpotState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_WaitAtWeddingSpotState_enter(ScriptState *pSS);
f32 M09_M09_Priestredneck_WaitAtWeddingSpotState_destroy(ScriptState *pSS);
void M09_M09_Priestredneck_WaitAtWeddingSpotState_on_m09_weddingbegin(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Priestredneck_WaitAtWeddingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Priestredneck_WaitAtWeddingSpotState_run(ScriptState *pSS);
f32 M09_M09_Priestredneck_EnterIdle(ScriptState *pSS);
void M09_M09_Priestredneck_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Priestredneck_root_run(ScriptState *pSS);
void M09_M09_Priestredneck_StaticImports(ScriptState *pSS);
void M09_M09_Priestredneck_Initialize(void);
void M09_M09_Priestredneck_UnpackResources(ScriptState *pSS);
void M09_M09_Priestredneck_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Priestredneck_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M09_M09_Priestredneck_EnterIdle_fc,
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
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Priestredneck_virtual_states[] = {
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
    &M09_M09_Priestredneck_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
};
const FUNCTIONCONTROLLER M09_M09_Priestredneck_AbortWedding_fc = { M09_M09_Priestredneck_AbortWedding, sizeof(M09_M09_Priestredneck_AbortWedding_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_AbortWedding_Frame, abortTarget), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DeclineDrinkState_enter_fc = { M09_M09_Priestredneck_DeclineDrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DeclineDrinkState_destroy_fc = { M09_M09_Priestredneck_DeclineDrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DeclineDrinkState_run_fc = { M09_M09_Priestredneck_DeclineDrinkState_run, sizeof(M09_M09_Priestredneck_DeclineDrinkState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_DeclineDrinkState_run_Frame, roll), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_root_enter_fc = { M09_M09_Priestredneck_root_enter, sizeof(M09_M09_Priestredneck_root_enter_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_root_enter_Frame, unknown17), 0 };
typedef struct {
    LocalVarEntry header;
    ScriptState *activationThread;
    ZSC_EVENT activation;
    anim propClip;
    u8 unknown22[2];
    REF prop;
} M09_M09_Priestredneck_ArriveState_run_Frame;
typedef char check_m09_m09_priestredneck_arrivestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_ArriveState_run_Frame) == 0x28) ? 1 : -1];
static unsigned short M09_M09_Priestredneck_ArriveState_run_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M09_M09_Priestredneck_ArriveState_run_Frame, activationThread), SC_MEMBER_END(M09_M09_Priestredneck_ArriveState_run_Frame, activationThread), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Priestredneck_ArriveState_run_Frame, activation), SC_MEMBER_END(M09_M09_Priestredneck_ArriveState_run_Frame, activation.pData), FIXUP_END };

const FUNCTIONCONTROLLER M09_M09_Priestredneck_ArriveState_run_fc = { M09_M09_Priestredneck_ArriveState_run, sizeof(M09_M09_Priestredneck_ArriveState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_ArriveState_run_Frame, activationThread), M09_M09_Priestredneck_ArriveState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_ChatWithGuestState_run_fc = { M09_M09_Priestredneck_ChatWithGuestState_run, sizeof(M09_M09_Priestredneck_ChatWithGuestState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_ChatWithGuestState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DrinkState_enter_fc = { M09_M09_Priestredneck_DrinkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DrinkState_destroy_fc = { M09_M09_Priestredneck_DrinkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_DrinkState_run_fc = { M09_M09_Priestredneck_DrinkState_run, sizeof(M09_M09_Priestredneck_DrinkState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_DrinkState_run_Frame, actionFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_HoldItemState_enter_fc = { M09_M09_Priestredneck_HoldItemState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_HoldItemState_destroy_fc = { M09_M09_Priestredneck_HoldItemState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_PickUpDrinkState_run_fc = { M09_M09_Priestredneck_PickUpDrinkState_run, sizeof(M09_M09_Priestredneck_PickUpDrinkState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_PickUpDrinkState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_RequestBellRingState_enter_fc = { M09_M09_Priestredneck_RequestBellRingState_enter, sizeof(M09_M09_Priestredneck_RequestBellRingState_enter_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_RequestBellRingState_enter_Frame, controller), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_RequestBellRingState_destroy_fc = { M09_M09_Priestredneck_RequestBellRingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_RequestBellRingState_run_fc = { M09_M09_Priestredneck_RequestBellRingState_run, sizeof(M09_M09_Priestredneck_RequestBellRingState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_RequestBellRingState_run_Frame, facingFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WaitForAreaClearState_run_fc = { M09_M09_Priestredneck_WaitForAreaClearState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WeddingCeremonyState_enter_fc = { M09_M09_Priestredneck_WeddingCeremonyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WeddingCeremonyState_destroy_fc = { M09_M09_Priestredneck_WeddingCeremonyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WeddingCeremonyState_run_fc = { M09_M09_Priestredneck_WeddingCeremonyState_run, sizeof(M09_M09_Priestredneck_WeddingCeremonyState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_WeddingCeremonyState_run_Frame, idleLoops), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WeddingState_enter_fc = { M09_M09_Priestredneck_WeddingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WalkToWeddingSpotState_enter_fc = { M09_M09_Priestredneck_WalkToWeddingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WalkToWeddingSpotState_run_fc = { M09_M09_Priestredneck_WalkToWeddingSpotState_run, sizeof(M09_M09_Priestredneck_WalkToWeddingSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_WalkToWeddingSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WaitAtWeddingSpotState_enter_fc = { M09_M09_Priestredneck_WaitAtWeddingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WaitAtWeddingSpotState_destroy_fc = { M09_M09_Priestredneck_WaitAtWeddingSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_WaitAtWeddingSpotState_run_fc = { M09_M09_Priestredneck_WaitAtWeddingSpotState_run, sizeof(M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_EnterIdle_fc = { M09_M09_Priestredneck_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Priestredneck_root_run_fc = { M09_M09_Priestredneck_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Priestredneck_root = { &M09_M09_Priestredneck_root_run_fc, &M09_M09_Priestredneck_root_enter_fc, 0, 0, M09_M09_Priestredneck_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Priestredneck_DeclineDrinkState = { &M09_M09_Priestredneck_DeclineDrinkState_run_fc, &M09_M09_Priestredneck_DeclineDrinkState_enter_fc, &M09_M09_Priestredneck_DeclineDrinkState_destroy_fc, 0, M09_M09_Priestredneck_functions, 2, 7, &M09_M09_Priestredneck_root, 0 };
const STATECONTROLLER M09_M09_Priestredneck_ArriveState = { &M09_M09_Priestredneck_ArriveState_run_fc, 0, 0, 0, M09_M09_Priestredneck_functions, 3, 7, &M09_M09_Priestredneck_HoldItemState, 0 };
const STATECONTROLLER M09_M09_Priestredneck_ChatWithGuestState = { &M09_M09_Priestredneck_ChatWithGuestState_run_fc, 0, 0, 0, M09_M09_Priestredneck_functions, 3, 7, &M09_M09_Priestredneck_HoldItemState, 0 };
const STATECONTROLLER M09_M09_Priestredneck_DrinkState = { &M09_M09_Priestredneck_DrinkState_run_fc, &M09_M09_Priestredneck_DrinkState_enter_fc, &M09_M09_Priestredneck_DrinkState_destroy_fc, 0, M09_M09_Priestredneck_functions, 3, 7, &M09_M09_Priestredneck_HoldItemState, 0 };
const STATECONTROLLER M09_M09_Priestredneck_PickUpDrinkState = { &M09_M09_Priestredneck_PickUpDrinkState_run_fc, 0, 0, 0, M09_M09_Priestredneck_functions, 3, 7, &M09_M09_Priestredneck_HoldItemState, 0 };
const STATECONTROLLER M09_M09_Priestredneck_HoldItemState = { &SuspendState_run_fc, &M09_M09_Priestredneck_HoldItemState_enter_fc, &M09_M09_Priestredneck_HoldItemState_destroy_fc, 0, M09_M09_Priestredneck_functions, 2, 7, &M09_M09_Priestredneck_root, 0 };
const STATECONTROLLER M09_M09_Priestredneck_RequestBellRingState = { &M09_M09_Priestredneck_RequestBellRingState_run_fc, &M09_M09_Priestredneck_RequestBellRingState_enter_fc, &M09_M09_Priestredneck_RequestBellRingState_destroy_fc, 0, M09_M09_Priestredneck_functions, 3, 7, &M09_M09_Priestredneck_HoldItemState, 0 };
const STATECONTROLLER M09_M09_Priestredneck_WaitForAreaClearState = { &M09_M09_Priestredneck_WaitForAreaClearState_run_fc, 0, 0, 0, M09_M09_Priestredneck_functions, 3, 7, &M09_M09_Priestredneck_HoldItemState, 0 };
typedef struct {
    u8 speechStage;
    u8 unknown1[3];
    ZSC_EVENT unknown4;
    u8 unknownC[48];
} M09_M09_Priestredneck_WeddingCeremonyState_Variables;
typedef char check_m09_m09_priestredneck_weddingceremonystate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_WeddingCeremonyState_Variables) == 0x3c) ? 1 : -1];
static unsigned short M09_M09_Priestredneck_WeddingCeremonyState_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Priestredneck_WeddingCeremonyState_Variables, unknown4), SC_MEMBER_END(M09_M09_Priestredneck_WeddingCeremonyState_Variables, unknown4.pData), FIXUP_END };
const STATECONTROLLER M09_M09_Priestredneck_WeddingCeremonyState = { &M09_M09_Priestredneck_WeddingCeremonyState_run_fc, &M09_M09_Priestredneck_WeddingCeremonyState_enter_fc, &M09_M09_Priestredneck_WeddingCeremonyState_destroy_fc, M09_M09_Priestredneck_WeddingCeremonyState_messages, M09_M09_Priestredneck_functions, 4, 7, &M09_M09_Priestredneck_WeddingState, M09_M09_Priestredneck_WeddingCeremonyState_strings };
const STATECONTROLLER M09_M09_Priestredneck_WalkToWeddingSpotState = { &M09_M09_Priestredneck_WalkToWeddingSpotState_run_fc, &M09_M09_Priestredneck_WalkToWeddingSpotState_enter_fc, 0, 0, M09_M09_Priestredneck_functions, 4, 7, &M09_M09_Priestredneck_WeddingState, 0 };
const STATECONTROLLER M09_M09_Priestredneck_WeddingState = { &SuspendState_run_fc, &M09_M09_Priestredneck_WeddingState_enter_fc, 0, 0, M09_M09_Priestredneck_functions, 3, 7, &M09_M09_Priestredneck_HoldItemState, 0 };
const STATECONTROLLER M09_M09_Priestredneck_WaitAtWeddingSpotState = { &M09_M09_Priestredneck_WaitAtWeddingSpotState_run_fc, &M09_M09_Priestredneck_WaitAtWeddingSpotState_enter_fc, &M09_M09_Priestredneck_WaitAtWeddingSpotState_destroy_fc, M09_M09_Priestredneck_WaitAtWeddingSpotState_messages, M09_M09_Priestredneck_functions, 4, 7, &M09_M09_Priestredneck_WeddingState, 0 };
static const SCRIPTIMPORT M09_M09_Priestredneck_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Priestredneck_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s8 speechStage;
    u8 unknown1[59];
} M09_M09_Priestredneck_WeddingState_Variables;
typedef char check_m09_m09_priestredneck_weddingstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Priestredneck_WeddingState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Priestredneck_WeddingCeremonyState_Variables weddingCeremonyState;
    M09_M09_Priestredneck_WeddingState_Variables weddingState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Priestredneck_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Priestredneck = {
    "M09_M09_Priestredneck",
    sizeof(M09_M09_Priestredneck_Variables),
    sizeof(M09_M09_Priestredneck_StateVariables),
    &M09_M09_Priestredneck_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Priestredneck_virtual_states,
    M09_M09_Priestredneck_ProcessMessage,
    M09_M09_Priestredneck_Initialize,
    M09_M09_Priestredneck_statics,
    M09_M09_Priestredneck_Imports,
    M09_M09_Priestredneck_StaticImports,
    M09_M09_Priestredneck_UnpackResources,
    M09_M09_Priestredneck_UnpackStaticResources,
    M09_M09_Priestredneck_properties
};



f32 M09_M09_Priestredneck_AbortWedding(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M09_M09_Priestredneck_AbortWedding_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    u16 frameSize = sizeof(LocalVarEntry);
    u16 inputSize;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M09_M09_Priestredneck_AbortWedding_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        vframe->levelControlScript = SF.FindScriptStateByRef(pScriptVariables->levelControl, "m09.m09_levelcontrol");
        alien = SF.GetAlienScriptState(vframe->levelControlScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        vframe->abortTarget = ((M09_M09_Levelcontrol_Variables *)alien->m_pScriptVariables)->firstTarget;
        SF.SendCommand(vframe->abortTarget, MSG_m09_abortwedding, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        SF.SendCommand(pScriptVariables->abortTarget, MSG_m09_abortwedding, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        return __ob_rt_alien_call(pSS, vframe->levelControlScript, pFrame, 4U, &M09_M09_Levelcontrol_AbortWeddingViaBell_fc);
    case 4:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_DeclineDrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->drinkWaiter);
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_DeclineDrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_DeclineDrinkState_run(ScriptState *pSS) {
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_DeclineDrinkState_run_Frame *frame;
    const volatile M09_M09_Priestredneck_DeclineDrinkState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
    u16 virtualSize;
    const M09_M09_Priestredneck_Variables *variables;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *playback;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Priestredneck_DeclineDrinkState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Priestredneck_DeclineDrinkState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.6f) {
            if (vframe->roll < 0.3f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis,
                    "/M09/Oneliners/PriestDeclinesDrinks/M09_PDD_01PriestRedneck");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis,
                    "/M09/Oneliners/PriestDeclinesDrinks/M09_PDD_02PriestRedneck");
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis,
                "/M09/Oneliners/PriestDeclinesDrinks/M09_PDD_03PriestRedneck");
        }
        playback = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        playback->clip = variables->declineClip;
        playback->playbackMode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendCommand(variables->drinkWaiter, MSG_m09_nothanks, NULL, pSS->m_rThis);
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
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
    return 0.0f;
}

typedef union {
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Priestredneck_root_enter_Children;

f32 M09_M09_Priestredneck_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    Alllevels_Human_AttachItemToLeftHand_Frame *next2;
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_root_enter_Frame *frame;
    const volatile M09_M09_Priestredneck_root_enter_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Priestredneck_root_enter_Frame *)pFrame;
    vframe = (const volatile M09_M09_Priestredneck_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Priestredneck_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Priestredneck_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag2CC_0 = 0;
        pScriptVariables->arriveClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Arrive");
        pScriptVariables->headLookAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/HeadLook");
        pScriptVariables->giveBlessingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/GiveBlessing");
        pScriptVariables->drinkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Drink");
        pScriptVariables->uBCarryBibleAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Carry_Bible");
        pScriptVariables->declineClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/RefuseDrink");
        pScriptVariables->levelControl = 0;
        pScriptVariables->activeGuest = 0;
        pScriptVariables->insideAreaCount = 0;
        pScriptVariables->reactionChance = 0;
        pScriptVariables->levelControl = ScriptImports.Silevelcontrol__Getlevelcontrol();
        next2 = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next2->actor = pSS->m_rThis;
        next2->item = pScriptVariables->carriedItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        frame->actionFlags = (vframe->actionFlags & 0xFE) | (next->frameFlags & 1);
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Priestredneck_ArriveState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Priestredneck_Imports(ScriptState *pSS) {
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2FC, sizeof(pScriptVariables->importedRef2FC));
    SF.Input(&pScriptVariables->abortTarget, sizeof(pScriptVariables->abortTarget));
    SF.Input(&pScriptVariables->guestA, sizeof(pScriptVariables->guestA));
    SF.Input(&pScriptVariables->guestC, sizeof(pScriptVariables->guestC));
    SF.Input(&pScriptVariables->guestD, sizeof(pScriptVariables->guestD));
    SF.Input(&pScriptVariables->itemContainer, sizeof(pScriptVariables->itemContainer));
    SF.Input(&pScriptVariables->carriedItem, sizeof(pScriptVariables->carriedItem));
    SF.Input(&pScriptVariables->importedRef310, sizeof(pScriptVariables->importedRef310));
    SF.Input(&pScriptVariables->bellRinger, sizeof(pScriptVariables->bellRinger));
    SF.Input(&pScriptVariables->arrivalObject, sizeof(pScriptVariables->arrivalObject));
    SF.Input(&pScriptVariables->activationTarget, sizeof(pScriptVariables->activationTarget));
    SF.Input(&pScriptVariables->activationTarget2, sizeof(pScriptVariables->activationTarget2));
    SF.Input(&pScriptVariables->arrivalProp, sizeof(pScriptVariables->arrivalProp));
    SF.Input(&pScriptVariables->importedRef2EC, sizeof(pScriptVariables->importedRef2EC));
    SF.Input(&pScriptVariables->importedRef2F0, sizeof(pScriptVariables->importedRef2F0));
    SF.Input(&pScriptVariables->ceremonySpot, sizeof(pScriptVariables->ceremonySpot));
}

void M09_M09_Priestredneck_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideAreaCount++;
}

void M09_M09_Priestredneck_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideAreaCount--;
}

void M09_M09_Priestredneck_on_m09_abortwedding(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        __ob_rt_call(pSS, frame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Priestredneck_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    s32 priestFlags2;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    priestFlags2 = pScriptVariables->priestFlags;
    if (!(priestFlags2 & 1) && ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious)) {
        pScriptVariables->priestFlags = priestFlags2 | 1;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Priestredneck_WalkToWeddingSpotState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M09_M09_Priestredneck_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    struct PriestVars {
        u8 pad_000[0x2CC];
        ScriptFlagWord priestFlags;
        u8 pad_2D0[8];
        REF guestC;
        REF guestD;
        u8 pad_2E0[0x14];
        REF guestA;
        REF activeGuest;
        u8 pad_2FC[0x1C];
        REF levelControl;
    };
    struct LevelControlVars {
        u8 pad_00[4];
        ScriptFlagWord flags;
        u8 pad_08[4];
        REF bride;
        u8 pad_10[8];
        REF groom;
    };
    struct ActorFlagVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags)];
        ScriptFlagWord flags;
    };
    struct AlienStateSlots {
        ScriptState *levelCtrl;
        ScriptState *groom;
        ScriptState *bride;
    };
    struct WaypointEventData {
        s32 unknown;
        s32 waypointIndex;
    };
    typedef char check_priest_0b4ca0_layout[(sizeof(void *) != 4 || (sizeof(struct PriestVars) == 0x31C && sizeof(struct LevelControlVars) == 0x1C && sizeof(struct ActorFlagVars) == 0x2D0 && sizeof(struct AlienStateSlots) == 0xC && sizeof(struct WaypointEventData) == 0x8)) ? 1 : -1];

    M09_M09_Priestredneck_Variables *vars = pSS->m_pScriptVariables;
    const struct WaypointEventData *eventData = (const struct WaypointEventData *)pData;
    struct AlienStateSlots savedStates;
    struct AlienStateSlots *slots = &savedStates;
    LocalVarEntry *callFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    s32 startedCeremony;

    (void)slots;
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    startedCeremony = 0;

    if (eventData->waypointIndex != 3) {
        REF levelCtrlRef = SF.FindScriptStateByRef(vars->levelControl, "m09.m09_levelcontrol");
        ScriptState *levelCtrlState = SF.GetAlienScriptState(levelCtrlRef);
        savedStates.levelCtrl = levelCtrlState;
        if (levelCtrlState == NULL) {
            SF.Sleep(-2.0f);
            return;
        }
        {
            u8 ceremonyReady =
                (u8)(((const struct LevelControlVars *)levelCtrlState->m_pScriptVariables)->flags.word >> 13 & 1U);
            if (!vars->flag2CC_0 && ceremonyReady) {
                const struct LevelControlVars *lcVars;
                REF brideActor;
                REF groomRef;
                REF brideRef;
                ScriptState *groomState;
                ScriptState *brideState;
                u8 groomBusy;
                levelCtrlState = SF.GetAlienScriptState(levelCtrlRef);
                savedStates.levelCtrl = levelCtrlState;
                if (levelCtrlState == NULL) {
                    SF.Sleep(-2.0f);
                    return;
                }
                lcVars = (const struct LevelControlVars *)levelCtrlState->m_pScriptVariables;
                brideActor = lcVars->bride;
                groomRef = SF.FindScriptStateByRef(lcVars->groom, "m09.m09_crapganggroom");
                brideRef = SF.FindScriptStateByRef(brideActor, "m09.m09_blackwiddow");
                groomState = SF.GetAlienScriptState(groomRef);
                savedStates.groom = groomState;
                if (groomState == NULL) {
                    SF.Sleep(-2.0f);
                    return;
                }
                groomBusy = ((const struct ActorFlagVars *)groomState->m_pScriptVariables)->flags.bits.b0;
                brideState = SF.GetAlienScriptState(brideRef);
                savedStates.bride = brideState;
                if (brideState == NULL) {
                    SF.Sleep(-2.0f);
                    return;
                }
                {
                    u8 brideBusy =
                        (u8)(((const struct ActorFlagVars *)brideState->m_pScriptVariables)->flags.word >> 2 & 1U);
                    if (!groomBusy && !brideBusy) {
                        ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Priestredneck_RequestBellRingState;
                        __ob_rt_call_state(pSS, callFrame, 3, &__ob_rt_change_state);
                        startedCeremony = 1;
                    }
                }
            }
        }
    }

    if (startedCeremony == 0) {
        s32 waypointIndex = eventData->waypointIndex;
        if (waypointIndex == 0) {
            ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Priestredneck_ChatWithGuestState;
            vars->activeGuest = vars->guestA;
            __ob_rt_call_state(pSS, callFrame, 4, &__ob_rt_change_state);
        } else if (waypointIndex == 1) {
            ScriptImports.Pathfollower__Setwaypointlist(
                ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower"), 1);
            ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Priestredneck_WaitForAreaClearState;
            __ob_rt_call_state(pSS, callFrame, 5, &__ob_rt_change_state);
        } else if (waypointIndex == 2) {
            ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Priestredneck_ChatWithGuestState;
            vars->activeGuest = vars->guestC;
            __ob_rt_call_state(pSS, callFrame, 6, &__ob_rt_change_state);
        } else if (waypointIndex == 3) {
            ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Priestredneck_DrinkState;
            __ob_rt_call_state(pSS, callFrame, 7, &__ob_rt_change_state);
        } else if (waypointIndex == 4) {
            ((ScriptStateTransitionFrame *)callFrame)->target = &M09_M09_Priestredneck_ChatWithGuestState;
            vars->activeGuest = vars->guestD;
            __ob_rt_call_state(pSS, callFrame, 8, &__ob_rt_change_state);
        }
    }

    SF.Free(callFrame);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame Alllevels_Basefunc_SendDelayedMessageInFork;
} M09_M09_Priestredneck_ArriveState_run_Children;

f32 M09_M09_Priestredneck_ArriveState_run(ScriptState *pSS) {
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Priestredneck_ArriveState_run_Children);
    u16 virtualSize;
    const M09_M09_Priestredneck_Variables *variables;
    volatile M09_M09_Priestredneck_ArriveState_run_Frame *frame;
    volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *command;
    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *animation;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (volatile M09_M09_Priestredneck_ArriveState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        ScriptImports.Zactor__Copytoref(pSS->m_rThis, variables->guestC);
        pFrame->m_lFunctionIndex = 2;
        return 12.0f;
    case 2:
        frame->prop = variables->arrivalProp;
        frame->propClip = ScriptImports.Zlink__Getanim(frame->prop, "/Movement/Priest_Arrive");
        ScriptImports.Zlink__Playanimsegment(frame->prop, frame->propClip, PlayOnce, 0.0f, 240.0f, 1.0f);
        frame->activation.pData = NULL;
        frame->activation.zmsg = MSG_activate;
        command = (volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables;
        command->target = variables->activationTarget;
        command->event = frame->activation;
        command->delay = 0.5f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    case 3:
        frame->activationThread = ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        animation = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
        animation->clip = variables->arriveClip;
        animation->spot = variables->arrivalObject;
        animation->landing = 0.0f;
        animation->playbackMode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    case 4:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
        ScriptImports.Hm3Gui__Displaypipinfo("/M09/Info/PriestArrives");
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 5:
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_RunDialogueExchange_Frame Alllevels_Human_RunDialogueExchange;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Priestredneck_ChatWithGuestState_run_Children;

f32 M09_M09_Priestredneck_ChatWithGuestState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct PriestVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Priestredneck_Variables, activeGuest)];
        REF guestActor;
    };
    struct CivilianVars {
        u8 pad_000[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, gender)];
        s32 isFemale;
    };
    struct PriestChatFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile REF guestScript;
        s32 moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FaceGuestArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct GuestChatArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        const char *prefix;
        const char *speakerA;
        const char *speakerB;
        REF selfScript;
        REF partnerScript;
    };
    struct IdleAnimArgs {
        LocalVarEntry header;
        sptr mode;
    };
    typedef char check_priest_s4_layout[(sizeof(void *) != 4 || (sizeof(struct PriestVars) == 0x2FC && sizeof(struct CivilianVars) == 0x290 && sizeof(struct PriestChatFrame) == 0x20 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct FaceGuestArgs) == 0x20 && sizeof(struct GuestChatArgs) == 0x2C && sizeof(struct IdleAnimArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Priestredneck_ChatWithGuestState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct PriestVars *vars = (const struct PriestVars *)pSS->m_pScriptVariables;
    struct PriestChatFrame *frame = (struct PriestChatFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->guestActor;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct FaceGuestArgs *faceArgs = (volatile struct FaceGuestArgs *)pFrame->m_pNextVariables;
        REF guest = vars->guestActor;
        frame->moveResult = ((const struct MoveToSpotArgs *)faceArgs)->result;
        faceArgs->target = guest;
        faceArgs->flags.b0 = 0;
        ((volatile struct FaceGuestArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        ScriptState *guestState;
        frame->flags.b0 = ((const struct FaceGuestArgs *)pFrame->m_pNextVariables)->result.b0;
        frame->guestScript = SF.FindScriptStateByRef(vars->guestActor, "alllevels.civilian");
        guestState = SF.GetAlienScriptState(frame->guestScript);
        if (guestState == NULL) {
            return SC_TERMINATE;
        }
        if (((const struct CivilianVars *)guestState->m_pScriptVariables)->isFemale == 1) {
            const char *humanClass = "alllevels.human";
            struct GuestChatArgs *chatArgs = (struct GuestChatArgs *)pFrame->m_pNextVariables;
            struct GuestChatArgs *tail;
            chatArgs->prefix = "/M09/Dialogue/PriestGuestChat2/M09_PGC2_";
            chatArgs->partnerScript = SF.FindScriptStateByRef(vars->guestActor, humanClass);
            ((struct GuestChatArgs *)pFrame->m_pNextVariables)->selfScript =
                SF.FindScriptStateByRef(pSS->m_rThis, humanClass);
            tail = (struct GuestChatArgs *)pFrame->m_pNextVariables;
            tail->speakerA = "CRGF";
            tail->speakerB = "PriestRedneck";
            tail->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_RunDialogueExchange_fc);
            return SC_CONTINUE;
        } else {
            const char *humanClass = "alllevels.human";
            struct GuestChatArgs *chatArgs = (struct GuestChatArgs *)pFrame->m_pNextVariables;
            struct GuestChatArgs *tail;
            chatArgs->prefix = "/M09/Dialogue/PriestGuestChat1/M09_PGC1_";
            chatArgs->partnerScript = SF.FindScriptStateByRef(vars->guestActor, humanClass);
            ((struct GuestChatArgs *)pFrame->m_pNextVariables)->selfScript =
                SF.FindScriptStateByRef(pSS->m_rThis, humanClass);
            tail = (struct GuestChatArgs *)pFrame->m_pNextVariables;
            tail->speakerA = "CRGM";
            tail->speakerB = "PriestRedneck";
            tail->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_RunDialogueExchange_fc);
            return SC_CONTINUE;
        }
    }
    case 4:
        frame->flags.b1 = ((const struct GuestChatArgs *)pFrame->m_pNextVariables)->result.b0;
        goto post_chat;
    case 5:
        frame->flags.b2 = ((const struct GuestChatArgs *)pFrame->m_pNextVariables)->result.b0;
post_chat:
        ((struct IdleAnimArgs *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M09_M09_Priestredneck_DrinkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Item__Removeitemfromcontainer(pScriptVariables->itemContainer, pScriptVariables->carriedItem);
        pScriptVariables->lookAtEnabled = 0;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        ScriptImports.Zhm3Actor__Disableubholdanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_DrinkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Item__Insertitemincontainer(pScriptVariables->itemContainer, pScriptVariables->carriedItem);
        pScriptVariables->lookAtEnabled = 1;
        ScriptImports.Zhm3Actor__Enableubholdanims(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M09_M09_Priestredneck_DrinkState_run_Children;

f32 M09_M09_Priestredneck_DrinkState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_DrinkState_run_Frame *frame;
    const volatile M09_M09_Priestredneck_DrinkState_run_Frame *vframe;
    Alllevels_Human_AttachItemToRightHand_Frame *next;
    volatile Alllevels_Human_AttachItemToRightHand_Frame *next2;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Priestredneck_DrinkState_run_Children);
    u16 inputSize;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Priestredneck_DrinkState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Priestredneck_DrinkState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        frame->anim = ScriptImports.Item__Getanim(pScriptVariables->carriedItem, "/Movement/Drink");
        ScriptImports.Item__Playanimsegment(pScriptVariables->carriedItem, (s16)(u16)vframe->anim, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
        next2 = (volatile Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        next2->actor = pSS->m_rThis;
        next2->item = pScriptVariables->itemContainer;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 2:
        next = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        frame->actionFlags = (vframe->actionFlags & 0xFE) | (next->frameFlags & 1);
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = pScriptVariables->drinkAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 4, virtualFunction);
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
    M09_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Priestredneck_HoldItemState_enter_Children;

f32 M09_M09_Priestredneck_HoldItemState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 speechContext;
    } SpeechContextArguments;
    enum { ChildFrameSize = sizeof(M09_M09_Priestredneck_HoldItemState_enter_Children),
        PriestSpeechContext = 2 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M09_M09_Priestredneck_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        ((SpeechContextArguments *)pFrame->m_pNextVariables)->speechContext = PriestSpeechContext;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != variables->carriedItem &&
            ScriptImports.Item__Getowner(variables->carriedItem) == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Priestredneck_PickUpDrinkState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_HoldItemState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        if ((u32)pScriptVariables->perception.level >= eInterestlevel_Suspicious) {
            ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Priestredneck_PickUpDrinkState_run_Children;

f32 M09_M09_Priestredneck_PickUpDrinkState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_PickUpDrinkState_run_Frame *frame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Priestredneck_PickUpDrinkState_run_Children);
    u16 inputSize;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Priestredneck_PickUpDrinkState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
        {
            typedef volatile struct {
                LocalVarEntry header;
                u8 unknown[4];
                u8 runFollowUp : 1;
                u8 unknown2[3];
                uptr target;
                const FUNCTIONCONTROLLER *callback;
            } FollowArguments;
            const M09_M09_Priestredneck_Variables *variables = pScriptVariables;
            FollowArguments *arguments = (FollowArguments *)pFrame->m_pNextVariables;
            arguments->target = variables->carriedItem;
            arguments->callback = NULL;
            arguments->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->carriedItem;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnFlags = (*(volatile u8 *)&frame->turnFlags & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = (s32)pScriptVariables->carriedItem;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        frame->turnFlags = (frame->turnFlags & ~2) | ((*(volatile u8 *)&((Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) << 1);
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 5, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Priestredneck_RequestBellRingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_RequestBellRingState_enter_Frame *frame;
    const volatile M09_M09_Priestredneck_RequestBellRingState_enter_Frame *vframe;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Priestredneck_RequestBellRingState_enter_Frame *)pFrame;
    vframe = (const volatile M09_M09_Priestredneck_RequestBellRingState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        ScriptImports.Pathfollower__Setwaypointlist(vframe->controller, 1);
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_RequestBellRingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Priestredneck_RequestBellRingState_run_Children;

f32 M09_M09_Priestredneck_RequestBellRingState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 facingFlags;
        u8 beforeSpeechResult[3];
        s32 speechResult;
        ScriptArgumentWord approachResult;
    } CeremonyFrame;
    typedef char check_ceremony_frame[(sizeof(void *) != 4 || sizeof(CeremonyFrame) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 beforeTarget[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 turnOption : 1;
        u8 : 7;
        u8 beforeTolerance[2];
        f32 angleTolerance;
        uptr target;
    } FaceArguments;
    enum { FacingSucceeded = 1 };
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_RequestBellRingState_run_Frame *frame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Priestredneck_RequestBellRingState_run_Children);
    u16 virtualSize;
    REF self;
    const M09_M09_Priestredneck_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Priestredneck_RequestBellRingState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = variables->ceremonySpot;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile CeremonyFrame *)pFrame)->approachResult =
            ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, variables->bellRinger);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = variables->bellRinger;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->facingFlags = (frame->facingFlags & ~FacingSucceeded) |
            (((const FaceArguments *)pFrame->m_pNextVariables)->resultFlags & FacingSucceeded);
        SF.SendCommand(variables->activationTarget2, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ScriptImports.Hm3Gui__Displaypipinfo("/M09/Info/RingTheBell");
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line =
            "/M09/Oneliners/PriestReadyToBeginCeremony/M09_PRTBC_01PriestRedneck";
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 5:
        frame->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(variables->bellRinger, MSG_m09_ringthebell, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 6)) {
        case 6:
            self = pSS->m_rThis;
            SF.SendCommand(self, MSG_m09_weddingbell, NULL, self);
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 8:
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

f32 M09_M09_Priestredneck_WaitForAreaClearState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 frameSize = sizeof(ScriptStateTransitionFrame);
    u16 virtualSize;
    const M09_M09_Priestredneck_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        if (variables->insideAreaCount == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Priestredneck_DrinkState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 2:;
        } else {
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    }
    return 0.0f;
}

f32 M09_M09_Priestredneck_WeddingCeremonyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Priestredneck_WeddingCeremonyState;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_WeddingCeremonyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Priestredneck_WeddingCeremonyState_on_m09_ceremonyspeech(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m09_ceremonyspeech_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M09_M09_Priestredneck_WeddingCeremonyState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->speechStage = payload->step;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Priestredneck_WeddingCeremonyState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Priestredneck_WeddingCeremonyState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    __ob_rt_call(pSS, frame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Priestredneck_WeddingCeremonyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_ceremonyspeech:
        M09_M09_Priestredneck_WeddingCeremonyState_on_m09_ceremonyspeech(pSS, msg, pData);
        return;
    case MSG_m09_weddingover:
        M09_M09_Priestredneck_WeddingCeremonyState_on_m09_weddingover(pSS, msg, pData);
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
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M09_M09_Priestredneck_AbortWedding_Frame M09_M09_Priestredneck_AbortWedding;
} M09_M09_Priestredneck_WeddingCeremonyState_run_Children;

f32 M09_M09_Priestredneck_WeddingCeremonyState_run(ScriptState *pSS) {
    struct PriestVars {
        u8 pad_000[0x318];
        REF levelControl;
    };
    struct PriestSpeechStateVars {
        s8 speechStage;
    };
    struct PriestSpeechFrame {
        LocalVarEntry header;
        volatile u8 idleLoops;
        u8 pad_15[3];
        s32 speechResult1;
        s32 speechResult3;
        s32 speechResult5;
        s32 speechResult7;
    };
    struct SpeakResourceArgs {
        LocalVarEntry header;
        volatile s32 result;
        const char *resource;
    };
    struct IdleAnimArgs {
        LocalVarEntry header;
        sptr mode;
    };
    typedef char check_priest_s10_layout[(sizeof(void *) != 4 || (sizeof(struct PriestVars) == 0x31C && sizeof(struct PriestSpeechFrame) == 0x28 && sizeof(struct SpeakResourceArgs) == 0x1C && sizeof(struct IdleAnimArgs) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Priestredneck_Variables *vars = pSS->m_pScriptVariables;
    const M09_M09_Priestredneck_WeddingCeremonyState_Variables *stateVars = pSS->m_pStateVariables;
    struct PriestSpeechFrame *frame = (struct PriestSpeechFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Priestredneck_WeddingCeremonyState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Priestredneck_WeddingCeremonyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (((s8)stateVars->speechStage)) {
        case 1:
            ((struct SpeakResourceArgs *)pFrame->m_pNextVariables)->resource =
                "/M09/Dialogue/WeddingByPriest/M09_WBP_01PriestRedneck";
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3:
            ((struct SpeakResourceArgs *)pFrame->m_pNextVariables)->resource =
                "/M09/Dialogue/WeddingByPriest/M09_WBP_03PriestRedneck";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 5:
            ((struct SpeakResourceArgs *)pFrame->m_pNextVariables)->resource =
                "/M09/Dialogue/WeddingByPriest/M09_WBP_05PriestRedneck";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 7:
            ((struct SpeakResourceArgs *)pFrame->m_pNextVariables)->resource =
                "/M09/Dialogue/WeddingByPriest/M09_WBP_07PriestRedneck";
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 3:
    case 5:
    case 7:
    case 9:
start_idle:
        frame->idleLoops = 0;
    case 10:
    case 13:
idle_loop:
        if ((s8)frame->idleLoops < 15) {
            ((struct IdleAnimArgs *)pFrame->m_pNextVariables)->mode = 0;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 14:
        __ob_rt_call(pSS, pFrame, 15, &M09_M09_Priestredneck_AbortWedding_fc);
        return SC_CONTINUE;
    case 2:
        frame->speechResult1 = ((struct SpeakResourceArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(vars->levelControl, MSG_m09_speechdone, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
        goto start_idle;
    case 4:
        frame->speechResult3 = ((struct SpeakResourceArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(vars->levelControl, MSG_m09_speechdone, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto start_idle;
    case 6:
        frame->speechResult5 = ((struct SpeakResourceArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(vars->levelControl, MSG_m09_speechdone, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto start_idle;
    case 8:
        frame->speechResult7 = ((struct SpeakResourceArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(vars->levelControl, MSG_m09_speechdone, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto start_idle;
    case 11:
    case 12:
        frame->idleLoops = frame->idleLoops + 1;
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
        goto idle_loop;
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

f32 M09_M09_Priestredneck_WeddingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_WeddingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->speechStage = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_WalkToWeddingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Priestredneck_WalkToWeddingSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Priestredneck_WalkToWeddingSpotState_run_Children;

f32 M09_M09_Priestredneck_WalkToWeddingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_WalkToWeddingSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Priestredneck_WalkToWeddingSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Priestredneck_WalkToWeddingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Priestredneck_WalkToWeddingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->spot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Priestredneck_WaitAtWeddingSpotState;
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

f32 M09_M09_Priestredneck_WaitAtWeddingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Priestredneck_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Priestredneck_WaitAtWeddingSpotState;
        SF.SendCommand(pScriptVariables->levelControl, MSG_m09_priestarrived, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Priestredneck_WaitAtWeddingSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Priestredneck_WaitAtWeddingSpotState_on_m09_weddingbegin(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Priestredneck_WeddingCeremonyState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Priestredneck_WaitAtWeddingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingbegin:
        M09_M09_Priestredneck_WaitAtWeddingSpotState_on_m09_weddingbegin(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M09_M09_Priestredneck_AbortWedding_Frame M09_M09_Priestredneck_AbortWedding;
} M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Children;

f32 M09_M09_Priestredneck_WaitAtWeddingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Frame *frame;
    const volatile M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Priestredneck_WaitAtWeddingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->loopIndex = 0;
    case 2:
    case 5:
loop_check:
        if ((s8)vframe->loopIndex < 0xF) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M09_M09_Priestredneck_AbortWedding_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
        frame->loopIndex = vframe->loopIndex + 1;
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
    ScriptStateTransitionFrame stateChange;
} M09_M09_Priestredneck_EnterIdle_Children;

f32 M09_M09_Priestredneck_EnterIdle(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M09_M09_Priestredneck_EnterIdle_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M09_M09_Priestredneck_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == variables->carriedItem) {
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armed_EnterIdle_fc);
            return SC_CONTINUE;
        }
        if (ScriptImports.Item__Getowner(variables->carriedItem) == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Priestredneck_PickUpDrinkState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armed_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Priestredneck_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M09_M09_Priestredneck_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M09_M09_Priestredneck_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m09_abortwedding:
        M09_M09_Priestredneck_on_m09_abortwedding(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M09_M09_Priestredneck_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_m09_weddingbell:
        M09_M09_Priestredneck_on_m09_weddingbell(pSS, msg, pData);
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

f32 M09_M09_Priestredneck_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M09_M09_Priestredneck_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Priestredneck_root_enter_fc);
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

void M09_M09_Priestredneck_StaticImports(ScriptState *pSS) {
}

void M09_M09_Priestredneck_Initialize(void) {
}

void M09_M09_Priestredneck_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Priestredneck_UnpackStaticResources(ScriptState *pSS) {
}
