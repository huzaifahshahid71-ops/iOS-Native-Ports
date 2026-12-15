#include "openblood/decompiled.h"
#include "M09_M09_Civilian.h"
#include "module-support.h"

#define M09_M09_LOUNGINGGUEST_VARIABLES \
    M09_M09_CIVILIAN_VARIABLES \
    union { \
        u32 loungeFlags; \
        struct { \
            u8 usingSpotA : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 loungeSpotIndex; \
    REF itemA; \
    REF spotA; \
    REF importedRef2DC; \
    REF importedRef2E0; \
    REF itemB; \
    REF spotB; \
    REF activeItem; \
    REF activeSpot; \
    REF overrideItem; \
    u8 unknown2F8[24];

typedef struct {
    M09_M09_LOUNGINGGUEST_VARIABLES
} M09_M09_Loungingguest_Variables;
typedef char check_m09_m09_loungingguest_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Loungingguest_Variables) == 0x310) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} M09_M09_Loungingguest_PutBackItemState_destroy_Frame;
typedef char check_m09_m09_loungingguest_putbackitemstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Loungingguest_PutBackItemState_destroy_Frame) == 0x18) ? 1 : -1];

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
} M09_M09_Loungingguest_TryClaimLoungeSpot_Frame;
typedef char check_m09_m09_loungingguest_tryclaimloungespot_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Loungingguest_TryClaimLoungeSpot_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Loungingguest_root_enter_Frame;
typedef char check_m09_m09_loungingguest_root_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Loungingguest_root_enter_Frame) == 0x18) ? 1 : -1];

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
} M09_M09_Loungingguest_WalkToLoungeSpotState_run_Frame;
typedef char check_m09_m09_loungingguest_walktoloungespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Loungingguest_WalkToLoungeSpotState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 flag14_4 : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 exitResultA;
    s32 exitResultB;
    SC_POINTER_TYPED_WORD(void *)approachResult;
    s32 closeResult;
    REF itemCopy;
} M09_M09_Loungingguest_SitAndEatState_run_Frame;
typedef char check_m09_m09_loungingguest_sitandeatstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Loungingguest_SitAndEatState_run_Frame) == 0x2c) ? 1 : -1];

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
    SC_POINTER_TYPED_WORD(void *)approachResult;
    s32 closeResult;
    REF itemCopy;
} M09_M09_Loungingguest_PutBackItemState_run_Frame;
typedef char check_m09_m09_loungingguest_putbackitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Loungingguest_PutBackItemState_run_Frame) == 0x24) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_InterruptConsumeObjectThread_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M09_M09_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF M09_M09_Loungingguest_savedLoungeSpotOwners[3];

const FUNCTIONCONTROLLER M09_M09_Loungingguest_ChooseLoungeSpotAndWalkThere_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_TryClaimLoungeSpot_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_SlipLeftHandItemIfHolding_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_LoungingState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_WalkToLoungeSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_WalkToLoungeSpotState_run_fc;
const STATECONTROLLER M09_M09_Loungingguest_WalkToLoungeSpotState;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_SitAndEatState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_SitAndEatState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_SitAndEatState_run_fc;
const STATECONTROLLER M09_M09_Loungingguest_SitAndEatState;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_PutBackItemState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_PutBackItemState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_PutBackItemState_run_fc;
const STATECONTROLLER M09_M09_Loungingguest_PutBackItemState;
const STATECONTROLLER M09_M09_Loungingguest_LoungingState;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ReactToDangerousPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_OnStandUp_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_root_run_fc;
const STATECONTROLLER M09_M09_Loungingguest_root;
const FUNCTIONCONTROLLER M09_M09_Loungingguest_LookAtWhileStandingRelaxed_fc;
f32 M09_M09_Loungingguest_ChooseLoungeSpotAndWalkThere(ScriptState *pSS);
f32 M09_M09_Loungingguest_root_enter(ScriptState *pSS);
f32 M09_M09_Loungingguest_TryClaimLoungeSpot(ScriptState *pSS);
void M09_M09_Loungingguest_Imports(ScriptState *pSS);
f32 M09_M09_Loungingguest_SlipLeftHandItemIfHolding(ScriptState *pSS);
void M09_M09_Loungingguest_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Loungingguest_LoungingState_enter(ScriptState *pSS);
f32 M09_M09_Loungingguest_WalkToLoungeSpotState_enter(ScriptState *pSS);
f32 M09_M09_Loungingguest_WalkToLoungeSpotState_run(ScriptState *pSS);
f32 M09_M09_Loungingguest_SitAndEatState_enter(ScriptState *pSS);
f32 M09_M09_Loungingguest_SitAndEatState_destroy(ScriptState *pSS);
f32 M09_M09_Loungingguest_SitAndEatState_run(ScriptState *pSS);
f32 M09_M09_Loungingguest_PutBackItemState_enter(ScriptState *pSS);
f32 M09_M09_Loungingguest_PutBackItemState_destroy(ScriptState *pSS);
f32 M09_M09_Loungingguest_PutBackItemState_run(ScriptState *pSS);
f32 M09_M09_Loungingguest_ReactToDangerousPerception(ScriptState *pSS);
f32 M09_M09_Loungingguest_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M09_M09_Loungingguest_OnStandUp(ScriptState *pSS);
f32 M09_M09_Loungingguest_ReactToStrangePerception(ScriptState *pSS);
f32 M09_M09_Loungingguest_ReactToSuspiciousPerception(ScriptState *pSS);
f32 M09_M09_Loungingguest_ReactToThreateningPerception(ScriptState *pSS);
void M09_M09_Loungingguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Loungingguest_root_run(ScriptState *pSS);
void M09_M09_Loungingguest_StaticImports(ScriptState *pSS);
void M09_M09_Loungingguest_Initialize(void);
void M09_M09_Loungingguest_UnpackResources(ScriptState *pSS);
void M09_M09_Loungingguest_UnpackStaticResources(ScriptState *pSS);
f32 M09_M09_Loungingguest_LookAtWhileStandingRelaxed(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Loungingguest_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &M09_M09_Loungingguest_ReactToStrangePerception_fc,
    &M09_M09_Loungingguest_ReactToSuspiciousPerception_fc,
    &M09_M09_Loungingguest_ReactToThreateningPerception_fc,
    &M09_M09_Loungingguest_ReactToDangerousPerception_fc,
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
    &M09_M09_Loungingguest_DisableUpperBodyHoldAnimations_fc,
    &M09_M09_Loungingguest_OnStandUp_fc,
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
    &M09_M09_Loungingguest_TryClaimLoungeSpot_fc,
    &M09_M09_Loungingguest_SlipLeftHandItemIfHolding_fc,
};
enum {
    VSlot_CopyActorToReference = 50
};
static const STATECONTROLLER *const M09_M09_Loungingguest_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ChooseLoungeSpotAndWalkThere_fc = { M09_M09_Loungingguest_ChooseLoungeSpotAndWalkThere, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_root_enter_fc = { M09_M09_Loungingguest_root_enter, sizeof(M09_M09_Loungingguest_root_enter_Frame), SC_LOCALS_SIZE(M09_M09_Loungingguest_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_TryClaimLoungeSpot_fc = { M09_M09_Loungingguest_TryClaimLoungeSpot, sizeof(M09_M09_Loungingguest_TryClaimLoungeSpot_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_SlipLeftHandItemIfHolding_fc = { M09_M09_Loungingguest_SlipLeftHandItemIfHolding, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_LoungingState_enter_fc = { M09_M09_Loungingguest_LoungingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_WalkToLoungeSpotState_enter_fc = { M09_M09_Loungingguest_WalkToLoungeSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_WalkToLoungeSpotState_run_fc = { M09_M09_Loungingguest_WalkToLoungeSpotState_run, sizeof(M09_M09_Loungingguest_WalkToLoungeSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Loungingguest_WalkToLoungeSpotState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_SitAndEatState_enter_fc = { M09_M09_Loungingguest_SitAndEatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_SitAndEatState_destroy_fc = { M09_M09_Loungingguest_SitAndEatState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_SitAndEatState_run_fc = { M09_M09_Loungingguest_SitAndEatState_run, sizeof(M09_M09_Loungingguest_SitAndEatState_run_Frame), SC_LOCALS_SIZE(M09_M09_Loungingguest_SitAndEatState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_PutBackItemState_enter_fc = { M09_M09_Loungingguest_PutBackItemState_enter, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M09_M09_Loungingguest_PutBackItemState_destroy_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M09_M09_Loungingguest_PutBackItemState_destroy_Frame, nextState), SC_MEMBER_END(M09_M09_Loungingguest_PutBackItemState_destroy_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_PutBackItemState_destroy_fc = { M09_M09_Loungingguest_PutBackItemState_destroy, sizeof(M09_M09_Loungingguest_PutBackItemState_destroy_Frame), SC_LOCALS_SIZE(M09_M09_Loungingguest_PutBackItemState_destroy_Frame, nextState), M09_M09_Loungingguest_PutBackItemState_destroy_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_PutBackItemState_run_fc = { M09_M09_Loungingguest_PutBackItemState_run, sizeof(M09_M09_Loungingguest_PutBackItemState_run_Frame), SC_LOCALS_SIZE(M09_M09_Loungingguest_PutBackItemState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ReactToDangerousPerception_fc = { M09_M09_Loungingguest_ReactToDangerousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_DisableUpperBodyHoldAnimations_fc = { M09_M09_Loungingguest_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_OnStandUp_fc = { M09_M09_Loungingguest_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ReactToStrangePerception_fc = { M09_M09_Loungingguest_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ReactToSuspiciousPerception_fc = { M09_M09_Loungingguest_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_ReactToThreateningPerception_fc = { M09_M09_Loungingguest_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_root_run_fc = { M09_M09_Loungingguest_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Loungingguest_LookAtWhileStandingRelaxed_fc = { M09_M09_Loungingguest_LookAtWhileStandingRelaxed, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M09_M09_Loungingguest_root = { &M09_M09_Loungingguest_root_run_fc, &M09_M09_Loungingguest_root_enter_fc, 0, 0, M09_M09_Loungingguest_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Loungingguest_WalkToLoungeSpotState = { &M09_M09_Loungingguest_WalkToLoungeSpotState_run_fc, &M09_M09_Loungingguest_WalkToLoungeSpotState_enter_fc, 0, 0, M09_M09_Loungingguest_functions, 3, 7, &M09_M09_Loungingguest_LoungingState, 0 };
const STATECONTROLLER M09_M09_Loungingguest_SitAndEatState = { &M09_M09_Loungingguest_SitAndEatState_run_fc, &M09_M09_Loungingguest_SitAndEatState_enter_fc, &M09_M09_Loungingguest_SitAndEatState_destroy_fc, 0, M09_M09_Loungingguest_functions, 3, 7, &M09_M09_Loungingguest_LoungingState, 0 };
const STATECONTROLLER M09_M09_Loungingguest_PutBackItemState = { &M09_M09_Loungingguest_PutBackItemState_run_fc, &M09_M09_Loungingguest_PutBackItemState_enter_fc, &M09_M09_Loungingguest_PutBackItemState_destroy_fc, 0, M09_M09_Loungingguest_functions, 3, 7, &M09_M09_Loungingguest_LoungingState, 0 };
const STATECONTROLLER M09_M09_Loungingguest_LoungingState = { &SuspendState_run_fc, &M09_M09_Loungingguest_LoungingState_enter_fc, 0, 0, M09_M09_Loungingguest_functions, 2, 7, &M09_M09_Loungingguest_root, 0 };
static const SCRIPTIMPORT M09_M09_Loungingguest_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern REF M09_M09_Loungingguest_savedLoungeSpotOwners[3];
static const SAVEGAMESTATICS M09_M09_Loungingguest_statics[] = { { SGST_RAW, sizeof(M09_M09_Loungingguest_savedLoungeSpotOwners), M09_M09_Loungingguest_savedLoungeSpotOwners }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Loungingguest = {
    "M09_M09_Loungingguest",
    sizeof(M09_M09_Loungingguest_Variables),
    sizeof(M09_M09_Civilian_StateVariables),
    &M09_M09_Loungingguest_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Loungingguest_virtual_states,
    M09_M09_Loungingguest_ProcessMessage,
    M09_M09_Loungingguest_Initialize,
    M09_M09_Loungingguest_statics,
    M09_M09_Loungingguest_Imports,
    M09_M09_Loungingguest_StaticImports,
    M09_M09_Loungingguest_UnpackResources,
    M09_M09_Loungingguest_UnpackStaticResources,
    M09_M09_Loungingguest_properties
};

f32 M09_M09_Loungingguest_ChooseLoungeSpotAndWalkThere(ScriptState *pSS) {
    struct LoungingGuestVars {
        u8 pad_000[0x2CC];
        ScriptFlagWord loungeFlags;
        u8 pad_2D0[4];
        REF itemA;
        REF spotA;
        u8 pad_2DC[8];
        REF itemB;
        REF spotB;
        REF activeItem;
        REF activeSpot;
        REF overrideItem;
    };
    typedef char check_lg_dba8_layout[(sizeof(void *) != 4 ||
                                          sizeof(struct LoungingGuestVars) == 0x2F8)
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Loungingguest_Variables *vars = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->overrideItem != 0) {
            vars->activeItem = vars->overrideItem;
            if (vars->overrideItem == vars->itemA) {
                vars->usingSpotA = 1;
            } else {
                vars->usingSpotA = 0;
            }
            vars->overrideItem = 0;
        }
        if (!vars->usingSpotA) {
            vars->activeSpot = vars->spotA;
            vars->usingSpotA = 1;
            vars->activeItem = vars->itemA;
        } else {
            vars->activeSpot = vars->spotB;
            vars->usingSpotA = 0;
            vars->activeItem = vars->itemB;
        }
        if (vars->activeItem == 0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M09_M09_Loungingguest_WalkToLoungeSpotState;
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

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Loungingguest_root_enter_Children;

f32 M09_M09_Loungingguest_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Loungingguest_root_enter_Frame *frame;
    const volatile M09_M09_Loungingguest_root_enter_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Loungingguest_root_enter_Frame *)pFrame;
    vframe = (const volatile M09_M09_Loungingguest_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Loungingguest_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Loungingguest_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->overrideItem = 0;
        pScriptVariables->usingSpotA = 0;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Loungingguest_SitAndEatState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        frame->loopIndex = 0;
    case 4:
    case 6:
check_activity_index:
        if ((s8)vframe->loopIndex >= 3) {
            break;
        }
        M09_M09_Loungingguest_savedLoungeSpotOwners[(s8)vframe->loopIndex] = 0;
    case 5:
        frame->loopIndex = vframe->loopIndex + 1;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto check_activity_index;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Loungingguest_TryClaimLoungeSpot(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptBool claimed;
    } ClaimFrame;
    REF *const loungeSpotOwners = M09_M09_Loungingguest_savedLoungeSpotOwners;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Loungingguest_Variables *variables = pSS->m_pScriptVariables;
    ClaimFrame *frame = (ClaimFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        REF *owner = &loungeSpotOwners[variables->loungeSpotIndex];

        pSS->m_Flags |= SC_KEEP_RUNNING;
        if (*owner == pSS->m_rThis) {
            frame->claimed = 1;
        } else if (*owner == 0) {
            *owner = pSS->m_rThis;
            frame->claimed = 1;
        } else {
            frame->claimed = 0;
        }
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Loungingguest_Imports(ScriptState *pSS) {
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->loungeSpotIndex, sizeof(pScriptVariables->loungeSpotIndex));
    SF.Input(&pScriptVariables->itemA, sizeof(pScriptVariables->itemA));
    SF.Input(&pScriptVariables->itemB, sizeof(pScriptVariables->itemB));
    SF.Input(&pScriptVariables->importedRef2DC, sizeof(pScriptVariables->importedRef2DC));
    SF.Input(&pScriptVariables->importedRef2E0, sizeof(pScriptVariables->importedRef2E0));
    SF.Input(&pScriptVariables->spotA, sizeof(pScriptVariables->spotA));
    SF.Input(&pScriptVariables->spotB, sizeof(pScriptVariables->spotB));
}

f32 M09_M09_Loungingguest_SlipLeftHandItemIfHolding(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 lhanditem;
    M09_M09_Loungingguest_Variables *pScriptVariables;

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
        lhanditem = ScriptImports.Item__Getlhanditem(pSS->m_rThis);
        pScriptVariables->overrideItem = lhanditem;
        if (lhanditem != 0) {
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_InterruptConsumeObjectThread_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Loungingguest_on_consumeobjectthreadinterrupted(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Loungingguest_PutBackItemState;
        __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M09_M09_Loungingguest_LoungingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Loungingguest_Variables *pScriptVariables;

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
        if (pScriptVariables->overrideItem != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Loungingguest_SitAndEatState;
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

f32 M09_M09_Loungingguest_WalkToLoungeSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Loungingguest_WalkToLoungeSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Loungingguest_WalkToLoungeSpotState_run_Children;

f32 M09_M09_Loungingguest_WalkToLoungeSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        s8 waitsDone;
        s8 waitCount;
        u8 padding;
        s32 approachResult;
    } LoungeArrivalFrame;
    typedef struct {
        LocalVarEntry header;
        s32 movementResult;
        u8 useFollowupApproach : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *approachOverride;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        REF waypoint;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        sptr timeLimit;
    } IdleArguments;
    typedef char check_lounge_arrival_frames[(sizeof(void *) != 4 || (sizeof(LoungeArrivalFrame) == 0x1C && sizeof(ApproachArguments) == 0x24 && sizeof(TurnArguments) == 0x20 && sizeof(IdleArguments) == 0x18)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Loungingguest_WalkToLoungeSpotState_run_Children),
        TurnToWaypointSlot = 50,
        NoTimeLimit = 0,
        MostExtraWaits = 3 };
    const f32 turnTolerance = 10.0f;
    u16 frameSize = CallFrameSize;
    LocalVarEntry *pFrame;
    volatile LoungeArrivalFrame *frame;
    const M09_M09_Loungingguest_Variables *variables;
    u16 turnFrameSize;
    LocalVarEntry *allocated;
    LocalVarEntry *child;
    volatile ApproachArguments *approach;
    volatile TurnArguments *turn;
    REF loungeSpot;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile LoungeArrivalFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        turnFrameSize = SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot)->m_lInputSize;
        if (frameSize < turnFrameSize) {
            frameSize = turnFrameSize;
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
        approach->target = variables->loungeSpot;
        approach->approachOverride = NULL;
        approach->useFollowupApproach = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        child = pFrame->m_pNextVariables;
        loungeSpot = variables->loungeSpot;
        frame->approachResult = ((ApproachArguments *)child)->movementResult;
        turn = (volatile TurnArguments *)child;
        turn->waypoint = loungeSpot;
        turn->quickTurn = 0;
        ((TurnArguments *)pFrame->m_pNextVariables)->tolerance = turnTolerance;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, TurnToWaypointSlot));
        return SC_CONTINUE;
    case 3:
        frame->turned = ((TurnArguments *)pFrame->m_pNextVariables)->turned;
        frame->waitCount = (s8)(ScriptImports.Engine__Random() * MostExtraWaits + 1.0f);
        frame->waitsDone = 0;
        for (;;) {
        case 4:
        case 7:
            if (frame->waitsDone >= frame->waitCount) {
                break;
            }
            ((volatile IdleArguments *)pFrame->m_pNextVariables)->timeLimit = NoTimeLimit;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 5:
        case 6:
            ++frame->waitsDone;
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        }
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Loungingguest_SitAndEatState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 9:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Loungingguest_SitAndEatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Loungingguest_SitAndEatState;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Loungingguest_SitAndEatState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        M09_M09_Loungingguest_savedLoungeSpotOwners[pScriptVariables->loungeSpotIndex] = 0;
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    Alllevels_Human_StartEatingBites_Frame Alllevels_Human_StartEatingBites;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M09_M09_Loungingguest_TryClaimLoungeSpot_Frame M09_M09_Loungingguest_TryClaimLoungeSpot;
} M09_M09_Loungingguest_SitAndEatState_run_Children;

f32 M09_M09_Loungingguest_SitAndEatState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct LoungingGuestVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, eatDrinkAnim)];
        anim eatWingsAnim;
        u8 pad_20A[SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, loungeFlags) - SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, getUpAnim)];
        ScriptFlagWord loungeFlags;
        s32 seatSlotIndex;
        u8 pad_2D4[SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, importedRef2DC) - SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, itemA)];
        REF exitSpotA;
        REF exitSpotB;
        u8 pad_2E4[SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, activeItem) - SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, itemB)];
        REF activeItem;
        REF activeSpot;
        u8 pad_2F4[SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, unknown2F8) - SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, overrideItem)];
        v3 savedDir;
        v3 savedPos;
    };
    struct LoungeLoopFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[SC_MEMBER_OFFSET(M09_M09_Loungingguest_SitAndEatState_run_Frame, exitResultA) - (SC_MEMBER_OFFSET(M09_M09_Loungingguest_SitAndEatState_run_Frame, frameFlags) + 1)];
        volatile s32 exitResultA;
        volatile s32 exitResultB;
        SC_POINTER_TYPED_WORD(void *volatile) approachResult;
        volatile s32 closeResult;
        volatile REF itemCopy;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FaceSpotArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct CopyActorToReferenceArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        REF target;
    };
    struct PickupItemArgs {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad_15[3];
        uptr item;
    };
    struct EatItemArgs {
        LocalVarEntry header;
        s32 mode;
        s32 bites;
        REF item;
    };
    struct IdleWaitArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        s32 mode;
        s32 duration;
    };
    typedef char check_lg_s3_layout[(sizeof(void *) != 4 || (sizeof(struct LoungingGuestVars) == 0x310 && sizeof(struct LoungeLoopFrame) == 0x2C && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct FaceSpotArgs) == 0x20 && sizeof(struct PickupItemArgs) == 0x1C && sizeof(struct EatItemArgs) == 0x20 && sizeof(struct IdleWaitArgs) == 0x20)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Loungingguest_SitAndEatState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct LoungingGuestVars *vars = (struct LoungingGuestVars *)pSS->m_pScriptVariables;
    struct LoungeLoopFrame *frame = (struct LoungeLoopFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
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
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Loungingguest_ChooseLoungeSpotAndWalkThere_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Loungingguest_TryClaimLoungeSpot_fc);
        return SC_CONTINUE;
    case 3:
        frame->flags.b1 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
        if (!frame->flags.b1) {
            volatile struct MoveToSpotArgs *moveArgs;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -300.0f);
            moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->activeSpot;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 4: {
            volatile struct FaceSpotArgs *faceArgs;
            frame->approachResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
            faceArgs = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
            faceArgs->target = vars->activeSpot;
            faceArgs->flags.b0 = 0;
            ((volatile struct FaceSpotArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 5:
            frame->flags.b2 = ((const struct FaceSpotArgs *)pFrame->m_pNextVariables)->result.b0;
            __ob_rt_call(pSS, pFrame, 6, &M09_M09_Loungingguest_LookAtWhileStandingRelaxed_fc);
            return SC_CONTINUE;
        }
    case 6: {
        volatile struct MoveToSpotArgs *moveArgs;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->activeSpot;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct FaceSpotArgs *faceArgs = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
        REF spot = vars->activeSpot;
        frame->closeResult = (sptr)((const struct MoveToSpotArgs *)faceArgs)->result;
        ((volatile struct CopyActorToReferenceArgs *)faceArgs)->target = spot;
        ((volatile struct CopyActorToReferenceArgs *)faceArgs)->flags.b0 = 0;
        ((volatile struct CopyActorToReferenceArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 8:
        frame->flags.b3 = ((const struct CopyActorToReferenceArgs *)pFrame->m_pNextVariables)->result.b0;
        frame->itemCopy = vars->activeItem;
        ScriptImports.Zgeom__Getposdir(frame->itemCopy, &vars->savedPos, &vars->savedDir);
        ((volatile struct PickupItemArgs *)pFrame->m_pNextVariables)->item = vars->activeItem;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 9:
        frame->flags.b4 = ((const struct PickupItemArgs *)pFrame->m_pNextVariables)->result.b0;
        if (frame->flags.b4) {
            volatile struct EatItemArgs *eatArgs;
            if (!vars->loungeFlags.bits.b0) {
                vars->eatWingsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Eat_Drink/UB_Sit_Eat_Chickenwings");
            }
            eatArgs = (volatile struct EatItemArgs *)pFrame->m_pNextVariables;
            eatArgs->item = vars->activeItem;
            eatArgs->mode = 0;
            eatArgs->bites = (s32)((ScriptImports.Engine__Random() * 5.0f) + 5.0f);
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_StartEatingBites_fc);
            return SC_CONTINUE;
        }
    case 10:
        M09_M09_Loungingguest_savedLoungeSpotOwners[vars->seatSlotIndex] = 0;
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        if (0.5f < ScriptImports.Engine__Random()) {
            volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->exitSpotA;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 11:
            frame->exitResultA = (sptr)((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        } else {
            volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->exitSpotB;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 12:
            frame->exitResultB = (sptr)((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        }
        {
            volatile struct IdleWaitArgs *waitArgs = (volatile struct IdleWaitArgs *)pFrame->m_pNextVariables;
            waitArgs->duration = 0;
            waitArgs->mode = 0;
            waitArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_SitDown_fc);
            return SC_CONTINUE;
        }
    case 13:
        frame->flags.b0 = ((const struct IdleWaitArgs *)pFrame->m_pNextVariables)->result.b0;
        if (!frame->flags.b0) {
            pFrame->m_lFunctionIndex = 14;
            return 100.0f;
        }
    case 14:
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

f32 M09_M09_Loungingguest_PutBackItemState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Loungingguest_PutBackItemState;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Loungingguest_PutBackItemState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Loungingguest_PutBackItemState_destroy_Frame *frame;
    const volatile M09_M09_Loungingguest_PutBackItemState_destroy_Frame *vframe;
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Loungingguest_PutBackItemState_destroy_Frame *)pFrame;
    vframe = (const volatile M09_M09_Loungingguest_PutBackItemState_destroy_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nextState = (const STATECONTROLLER *)pSS->m_pNextStateController;
        if (vframe->nextState != &M09_M09_Loungingguest_SitAndEatState) {
            M09_M09_Loungingguest_savedLoungeSpotOwners[pScriptVariables->loungeSpotIndex] = 0;
        }
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaceLeftHandItem75Animation_Frame Alllevels_Human_PlaceLeftHandItem75Animation;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    LocalVarEntry header;
    M09_M09_Loungingguest_TryClaimLoungeSpot_Frame M09_M09_Loungingguest_TryClaimLoungeSpot;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Loungingguest_PutBackItemState_run_Children;

f32 M09_M09_Loungingguest_PutBackItemState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct LoungingGuestVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, loungeFlags)];
        ScriptFlagWord loungeFlags;
        u8 pad_2D0[SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, activeItem) - SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, loungeSpotIndex)];
        REF activeItem;
        REF activeSpot;
        u8 pad_2F4[SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, unknown2F8) - SC_MEMBER_OFFSET(M09_M09_Loungingguest_Variables, overrideItem)];
        v3 savedDir;
        v3 savedPos;
    };
    struct PutBackFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[SC_MEMBER_OFFSET(M09_M09_Loungingguest_PutBackItemState_run_Frame, approachResult) - (SC_MEMBER_OFFSET(M09_M09_Loungingguest_PutBackItemState_run_Frame, frameFlags) + 1)];
        SC_POINTER_TYPED_WORD(void *volatile) approachResult;
        volatile s32 closeResult;
        volatile REF itemCopy;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FaceSpotArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct CopyActorToReferenceArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        REF target;
    };
    struct DropItemArgs {
        LocalVarEntry header;
        REF item;
    };
    typedef char check_lg_s4_layout[(sizeof(void *) != 4 || (sizeof(struct LoungingGuestVars) == 0x310 && sizeof(struct PutBackFrame) == 0x24 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct FaceSpotArgs) == 0x20 && sizeof(struct DropItemArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Loungingguest_PutBackItemState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct LoungingGuestVars *vars = (struct LoungingGuestVars *)pSS->m_pScriptVariables;
    struct PutBackFrame *frame = (struct PutBackFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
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
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Loungingguest_TryClaimLoungeSpot_fc);
        return SC_CONTINUE;
    case 2:
        frame->flags.b0 = ((const struct FaceSpotArgs *)pFrame->m_pNextVariables)->result.b0;
        if (!frame->flags.b0) {
            volatile struct MoveToSpotArgs *moveArgs;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -300.0f);
            moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->activeSpot;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 3: {
            volatile struct FaceSpotArgs *faceArgs;
            frame->approachResult = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
            faceArgs = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
            faceArgs->target = vars->activeSpot;
            faceArgs->flags.b0 = 0;
            ((volatile struct FaceSpotArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        case 4:
            frame->flags.b1 = ((const struct FaceSpotArgs *)pFrame->m_pNextVariables)->result.b0;
            __ob_rt_call(pSS, pFrame, 5, &M09_M09_Loungingguest_LookAtWhileStandingRelaxed_fc);
            return SC_CONTINUE;
        }
    case 5:
        if (vars->loungeFlags.bits.b0) {
            volatile struct MoveToSpotArgs *moveArgs;
            ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
            moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->activeSpot;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 6: {
            volatile struct FaceSpotArgs *faceArgs = (volatile struct FaceSpotArgs *)pFrame->m_pNextVariables;
            REF spot = vars->activeSpot;
            frame->closeResult = (sptr)((const struct MoveToSpotArgs *)faceArgs)->result;
            ((volatile struct CopyActorToReferenceArgs *)faceArgs)->target = spot;
            ((volatile struct CopyActorToReferenceArgs *)faceArgs)->flags.b0 = 0;
            ((volatile struct CopyActorToReferenceArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
            return SC_CONTINUE;
        }
        case 7: {
            volatile struct DropItemArgs *dropArgs = (volatile struct DropItemArgs *)pFrame->m_pNextVariables;
            frame->flags.b2 = ((const struct FaceSpotArgs *)dropArgs)->result.b0;
            dropArgs->item = vars->activeItem;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaceLeftHandItem75Animation_fc);
            return SC_CONTINUE;
        }
        } else {
            ScriptImports.Zhm3Actor__Restoreitembites(pSS->m_rThis, vars->activeItem, 0);
            ScriptImports.Item__Resetedibleitem(vars->activeItem, &vars->savedPos);
            frame->itemCopy = vars->activeItem;
            ScriptImports.Zgeom__Setposdir(frame->itemCopy, &vars->savedPos, &vars->savedDir);
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M09_M09_Loungingguest_SitAndEatState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
        ScriptImports.Zhm3Actor__Restoreitembites(pSS->m_rThis, vars->activeItem, 0);
        ScriptImports.Item__Resetedibleitem(vars->activeItem, &vars->savedPos);
        frame->itemCopy = vars->activeItem;
        ScriptImports.Zgeom__Setposdir(frame->itemCopy, &vars->savedPos, &vars->savedDir);
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M09_M09_Loungingguest_SitAndEatState;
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

f32 M09_M09_Loungingguest_ReactToDangerousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Loungingguest_SlipLeftHandItemIfHolding_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToDangerousPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Loungingguest_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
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
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Loungingguest_OnStandUp(ScriptState *pSS) {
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

f32 M09_M09_Loungingguest_ReactToStrangePerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Loungingguest_SlipLeftHandItemIfHolding_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToStrangePerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Loungingguest_ReactToSuspiciousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Loungingguest_SlipLeftHandItemIfHolding_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToSuspiciousPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Loungingguest_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Loungingguest_SlipLeftHandItemIfHolding_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Loungingguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_consumeobjectthreadinterrupted:
        M09_M09_Loungingguest_on_consumeobjectthreadinterrupted(pSS, msg, pData);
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

f32 M09_M09_Loungingguest_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M09_M09_Loungingguest_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Loungingguest_root_enter_fc);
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

void M09_M09_Loungingguest_StaticImports(ScriptState *pSS) {
}

void M09_M09_Loungingguest_Initialize(void) {
}

void M09_M09_Loungingguest_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Loungingguest_UnpackStaticResources(ScriptState *pSS) {
}

f32 M09_M09_Loungingguest_LookAtWhileStandingRelaxed(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 scriptFlags;
    u32 *spotOccupant;
    M09_M09_Loungingguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = (u16)Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, M09_M09_Loungingguest_savedLoungeSpotOwners[pScriptVariables->loungeSpotIndex]);
        pScriptVariables->lookAtEnabled = 0;
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        spotOccupant = &M09_M09_Loungingguest_savedLoungeSpotOwners[pScriptVariables->loungeSpotIndex];
        scriptFlags = pSS->m_Flags | SC_KEEP_RUNNING;
        pSS->m_Flags = scriptFlags;
        if (*spotOccupant == 0) {
            *spotOccupant = pSS->m_rThis;
            ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
            pScriptVariables->lookAtEnabled = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING;
            break;
        }
        pSS->m_Flags = scriptFlags & ~SC_KEEP_RUNNING;
        pFrame->m_lFunctionIndex = 6;
        return 1.0f;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
