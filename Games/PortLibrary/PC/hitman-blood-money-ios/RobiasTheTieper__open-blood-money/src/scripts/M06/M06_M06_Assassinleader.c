#include "openblood/decompiled.h"
#include "M06_M06_Levelcontrol.h"
#include "payloads.h"
#include "M06_M06_Armedwalkie.h"
#include "Alllevels/Armed.h"
#include "M06_M06_Assassinleader.h"

#define M06_M06_ASSASSINLEADER_VARIABLES \
    M06_M06_ARMEDWALKIE_VARIABLES \
    union { \
        u32 leaderFlags; \
        struct { \
            u8 deliveryStarted : 1; \
            u8 hitmanInside : 1; \
            u8 briefcasePickedUp : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF firstNotifiedScript; \
    REF waypoint; \
    s32 deliverySuit; \
    REF moneyReceiver; \
    REF deliveryGuy; \
    REF secondNotifiedScript; \
    REF deliveryWaypoint;

typedef struct {
    M06_M06_ASSASSINLEADER_VARIABLES
} M06_M06_Assassinleader_Variables;
typedef char check_m06_m06_assassinleader_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_Variables) == 0x2d8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 attachResultFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 attachResultFlagsPad;
    u8 unknown16;
    u8 unknown17;
} M06_M06_Assassinleader_root_enter_Frame;
typedef char check_m06_m06_assassinleader_root_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_root_enter_Frame) == 0x18) ? 1 : -1];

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
} M06_M06_Assassinleader_ReceiveMoneyState_enter_Frame;
typedef char check_m06_m06_assassinleader_receivemoneystate_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_ReceiveMoneyState_enter_Frame) == 0x18) ? 1 : -1];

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
    s32 speechResult;
    u8 unknown1C[4];
} M06_M06_Assassinleader_ReceiveMoneyState_run_Frame;
typedef char check_m06_m06_assassinleader_receivemoneystate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_ReceiveMoneyState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M06_M06_Assassinleader_BriefDeliveryGuyState_run_Frame;
typedef char check_m06_m06_assassinleader_briefdeliveryguystate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_BriefDeliveryGuyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 moneyDelivered : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 hitmanSuit;
    REF levelControl;
} M06_M06_Assassinleader_CheckDeliverySuitState_run_Frame;
typedef char check_m06_m06_assassinleader_checkdeliverysuitstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_CheckDeliverySuitState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 objective2TargetKilled : 1;
            u8 objective3TargetKilled : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF levelControl;
    u8 unknown1C[4];
} M06_M06_Assassinleader_CheckTargetKilledState_run_Frame;
typedef char check_m06_m06_assassinleader_checktargetkilledstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_CheckTargetKilledState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M06_M06_Assassinleader_PanicWalkState_run_Frame;
typedef char check_m06_m06_assassinleader_panicwalkstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_PanicWalkState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M06_M06_Assassinleader_PanicFirstLineState_run_Frame;
typedef char check_m06_m06_assassinleader_panicfirstlinestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_PanicFirstLineState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M06_M06_Assassinleader_PanicSecondLineState_run_Frame;
typedef char check_m06_m06_assassinleader_panicsecondlinestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_PanicSecondLineState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M06_M06_Assassinleader_PanicThirdLineState_run_Frame;
typedef char check_m06_m06_assassinleader_panicthirdlinestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_PanicThirdLineState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M06_M06_Assassinleader_PanicFourthLineState_run_Frame;
typedef char check_m06_m06_assassinleader_panicfourthlinestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_PanicFourthLineState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 posedForHitman : 1;
            u8 posedForDelivery : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 walkResult;
} M06_M06_Assassinleader_WaitForDeliveryState_run_Frame;
typedef char check_m06_m06_assassinleader_waitfordeliverystate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_WaitForDeliveryState_run_Frame) == 0x1c) ? 1 : -1];


extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_root_enter_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_IsPointInRoom_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_EnterIdle_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER M06_M06_Armedwalkie_PlayWalkieSpeech_fc;
extern const SCRIPTCREATOR __ob_script_M06_M06_Armedwalkie;
extern const STATECONTROLLER M06_M06_Armedwalkie_root;
extern const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsObjective3TargetKilled_fc;
extern const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsObjectiveTargetKilled_fc;
extern const FUNCTIONCONTROLLER M06_M06_Levelcontrol_IsMoneyDelivered_fc;
void M06_M06_Armedwalkie_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M06_M06_Armedwalkie_savedWalkieChannelBusy;
extern u32 M06_M06_Armedwalkie_savedWalkieSpeaker;

const FUNCTIONCONTROLLER M06_M06_Assassinleader_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_BriefDeliveryGuyState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_BriefDeliveryGuyState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_CheckDeliverySuitState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_CheckDeliverySuitState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_HandleDeath_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_CheckTargetKilledState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicWalkState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_PanicWalkState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_CheckTargetKilledState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_CheckTargetKilledState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicFirstLineState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicFirstLineState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_PanicFirstLineState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicSecondLineState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicSecondLineState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_PanicSecondLineState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicThirdLineState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicThirdLineState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_PanicThirdLineState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicFourthLineState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicFourthLineState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_PanicFourthLineState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_root_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_root;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_WaitForDeliveryState_destroy_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_WaitForDeliveryState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_WaitForDeliveryState;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_ReceiveMoneyState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_ReceiveMoneyState_destroy_fc;
const FUNCTIONCONTROLLER M06_M06_Assassinleader_ReceiveMoneyState_run_fc;
const STATECONTROLLER M06_M06_Assassinleader_ReceiveMoneyState;
f32 M06_M06_Assassinleader_root_enter(ScriptState *pSS);
f32 M06_M06_Assassinleader_BriefDeliveryGuyState_run(ScriptState *pSS);
f32 M06_M06_Assassinleader_CheckDeliverySuitState_run(ScriptState *pSS);
void M06_M06_Assassinleader_Imports(ScriptState *pSS);
void M06_M06_Assassinleader_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Assassinleader_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Assassinleader_on_evm06tellmeyourlocation(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Assassinleader_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Assassinleader_on_m06_briefcasepickedup(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Assassinleader_on_m06_deliversuitcaseready(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Assassinleader_on_m06_politicianat(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Assassinleader_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Assassinleader_HandleDeath(ScriptState *pSS);
void M06_M06_Assassinleader_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Assassinleader_CheckTargetKilledState_enter(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicWalkState_run(ScriptState *pSS);
f32 M06_M06_Assassinleader_CheckTargetKilledState_run(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicFirstLineState_enter(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicFirstLineState_run(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicSecondLineState_enter(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicSecondLineState_run(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicThirdLineState_enter(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicThirdLineState_run(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicFourthLineState_enter(ScriptState *pSS);
f32 M06_M06_Assassinleader_PanicFourthLineState_run(ScriptState *pSS);
f32 M06_M06_Assassinleader_root_run(ScriptState *pSS);
void M06_M06_Assassinleader_StaticImports(ScriptState *pSS);
void M06_M06_Assassinleader_Initialize(void);
f32 M06_M06_Assassinleader_WaitForDeliveryState_destroy(ScriptState *pSS);
f32 M06_M06_Assassinleader_WaitForDeliveryState_run(ScriptState *pSS);
f32 M06_M06_Assassinleader_ReceiveMoneyState_enter(ScriptState *pSS);
f32 M06_M06_Assassinleader_ReceiveMoneyState_destroy(ScriptState *pSS);
f32 M06_M06_Assassinleader_ReceiveMoneyState_run(ScriptState *pSS);
void M06_M06_Assassinleader_UnpackResources(ScriptState *pSS);
void M06_M06_Assassinleader_UnpackStaticResources(ScriptState *pSS);
f32 M06_M06_Levelcontrol_IsObjective3TargetKilled(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Assassinleader_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M06_M06_Armedwalkie_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M06_M06_Armedwalkie_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M06_M06_Armedwalkie_AdjustFinalPerceptionLevel_fc,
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
    &M06_M06_Assassinleader_HandleDeath_fc,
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
    &M06_M06_Armedwalkie_IsPointInRoom_fc,
};
static const STATECONTROLLER *const M06_M06_Assassinleader_virtual_states[] = {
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
    &M06_M06_Assassinleader_CheckDeliverySuitState,
    &M06_M06_Assassinleader_ReceiveMoneyState,
};
const FUNCTIONCONTROLLER M06_M06_Assassinleader_root_enter_fc = { M06_M06_Assassinleader_root_enter, sizeof(M06_M06_Assassinleader_root_enter_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_BriefDeliveryGuyState_run_fc = { M06_M06_Assassinleader_BriefDeliveryGuyState_run, sizeof(M06_M06_Assassinleader_BriefDeliveryGuyState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_BriefDeliveryGuyState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_CheckDeliverySuitState_run_fc = { M06_M06_Assassinleader_CheckDeliverySuitState_run, sizeof(M06_M06_Assassinleader_CheckDeliverySuitState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_CheckDeliverySuitState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_HandleDeath_fc = { M06_M06_Assassinleader_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_CheckTargetKilledState_enter_fc = { M06_M06_Assassinleader_CheckTargetKilledState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicWalkState_run_fc = { M06_M06_Assassinleader_PanicWalkState_run, sizeof(M06_M06_Assassinleader_PanicWalkState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_PanicWalkState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_CheckTargetKilledState_run_fc = { M06_M06_Assassinleader_CheckTargetKilledState_run, sizeof(M06_M06_Assassinleader_CheckTargetKilledState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_CheckTargetKilledState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicFirstLineState_enter_fc = { M06_M06_Assassinleader_PanicFirstLineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicFirstLineState_run_fc = { M06_M06_Assassinleader_PanicFirstLineState_run, sizeof(M06_M06_Assassinleader_PanicFirstLineState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_PanicFirstLineState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicSecondLineState_enter_fc = { M06_M06_Assassinleader_PanicSecondLineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicSecondLineState_run_fc = { M06_M06_Assassinleader_PanicSecondLineState_run, sizeof(M06_M06_Assassinleader_PanicSecondLineState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_PanicSecondLineState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicThirdLineState_enter_fc = { M06_M06_Assassinleader_PanicThirdLineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicThirdLineState_run_fc = { M06_M06_Assassinleader_PanicThirdLineState_run, sizeof(M06_M06_Assassinleader_PanicThirdLineState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_PanicThirdLineState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicFourthLineState_enter_fc = { M06_M06_Assassinleader_PanicFourthLineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_PanicFourthLineState_run_fc = { M06_M06_Assassinleader_PanicFourthLineState_run, sizeof(M06_M06_Assassinleader_PanicFourthLineState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_PanicFourthLineState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_root_run_fc = { M06_M06_Assassinleader_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_WaitForDeliveryState_destroy_fc = { M06_M06_Assassinleader_WaitForDeliveryState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_WaitForDeliveryState_run_fc = { M06_M06_Assassinleader_WaitForDeliveryState_run, sizeof(M06_M06_Assassinleader_WaitForDeliveryState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_WaitForDeliveryState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_ReceiveMoneyState_enter_fc = { M06_M06_Assassinleader_ReceiveMoneyState_enter, sizeof(M06_M06_Assassinleader_ReceiveMoneyState_enter_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_ReceiveMoneyState_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_ReceiveMoneyState_destroy_fc = { M06_M06_Assassinleader_ReceiveMoneyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Assassinleader_ReceiveMoneyState_run_fc = { M06_M06_Assassinleader_ReceiveMoneyState_run, sizeof(M06_M06_Assassinleader_ReceiveMoneyState_run_Frame), SC_LOCALS_SIZE(M06_M06_Assassinleader_ReceiveMoneyState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M06_M06_Assassinleader_root = { &M06_M06_Assassinleader_root_run_fc, &M06_M06_Assassinleader_root_enter_fc, 0, 0, M06_M06_Assassinleader_functions, 1, 7, &M06_M06_Armedwalkie_root, 0 };
const STATECONTROLLER M06_M06_Assassinleader_BriefDeliveryGuyState = { &M06_M06_Assassinleader_BriefDeliveryGuyState_run_fc, 0, 0, 0, M06_M06_Assassinleader_functions, 2, 7, &M06_M06_Assassinleader_root, 0 };
const STATECONTROLLER M06_M06_Assassinleader_CheckDeliverySuitState = { &M06_M06_Assassinleader_CheckDeliverySuitState_run_fc, 0, 0, 0, M06_M06_Assassinleader_functions, 2, 7, &M06_M06_Assassinleader_root, 0 };
const STATECONTROLLER M06_M06_Assassinleader_PanicWalkState = { &M06_M06_Assassinleader_PanicWalkState_run_fc, 0, 0, 0, M06_M06_Assassinleader_functions, 3, 7, &M06_M06_Assassinleader_CheckTargetKilledState, 0 };
const STATECONTROLLER M06_M06_Assassinleader_CheckTargetKilledState = { &M06_M06_Assassinleader_CheckTargetKilledState_run_fc, &M06_M06_Assassinleader_CheckTargetKilledState_enter_fc, 0, 0, M06_M06_Assassinleader_functions, 2, 7, &M06_M06_Assassinleader_root, 0 };
const STATECONTROLLER M06_M06_Assassinleader_PanicFirstLineState = { &M06_M06_Assassinleader_PanicFirstLineState_run_fc, &M06_M06_Assassinleader_PanicFirstLineState_enter_fc, 0, 0, M06_M06_Assassinleader_functions, 3, 7, &M06_M06_Assassinleader_CheckTargetKilledState, 0 };
const STATECONTROLLER M06_M06_Assassinleader_PanicSecondLineState = { &M06_M06_Assassinleader_PanicSecondLineState_run_fc, &M06_M06_Assassinleader_PanicSecondLineState_enter_fc, 0, 0, M06_M06_Assassinleader_functions, 3, 7, &M06_M06_Assassinleader_CheckTargetKilledState, 0 };
const STATECONTROLLER M06_M06_Assassinleader_PanicThirdLineState = { &M06_M06_Assassinleader_PanicThirdLineState_run_fc, &M06_M06_Assassinleader_PanicThirdLineState_enter_fc, 0, 0, M06_M06_Assassinleader_functions, 3, 7, &M06_M06_Assassinleader_CheckTargetKilledState, 0 };
const STATECONTROLLER M06_M06_Assassinleader_PanicFourthLineState = { &M06_M06_Assassinleader_PanicFourthLineState_run_fc, &M06_M06_Assassinleader_PanicFourthLineState_enter_fc, 0, 0, M06_M06_Assassinleader_functions, 3, 7, &M06_M06_Assassinleader_CheckTargetKilledState, 0 };
const STATECONTROLLER M06_M06_Assassinleader_WaitForDeliveryState = { &M06_M06_Assassinleader_WaitForDeliveryState_run_fc, 0, &M06_M06_Assassinleader_WaitForDeliveryState_destroy_fc, 0, M06_M06_Assassinleader_functions, 2, 7, &M06_M06_Assassinleader_root, 0 };
const STATECONTROLLER M06_M06_Assassinleader_ReceiveMoneyState = { &M06_M06_Assassinleader_ReceiveMoneyState_run_fc, &M06_M06_Assassinleader_ReceiveMoneyState_enter_fc, &M06_M06_Assassinleader_ReceiveMoneyState_destroy_fc, 0, M06_M06_Assassinleader_functions, 2, 7, &M06_M06_Assassinleader_root, 0 };
static const SCRIPTIMPORT M06_M06_Assassinleader_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Assassinleader_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        s32 stateFlags;
        struct {
            u8 delivered : 1;
            u8 waitingForReply : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF levelControl;
    u8 unknown8[52];
} M06_M06_Assassinleader_ReceiveMoneyState_Variables;
typedef char check_m06_m06_assassinleader_receivemoneystate_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Assassinleader_ReceiveMoneyState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M06_M06_Assassinleader_ReceiveMoneyState_Variables receiveMoneyState;
    Alllevels_Armed_StateVariables inherited;
} M06_M06_Assassinleader_StateVariables;

const SCRIPTCREATOR __ob_script_M06_M06_Assassinleader = {
    "M06_M06_Assassinleader",
    sizeof(M06_M06_Assassinleader_Variables),
    sizeof(M06_M06_Assassinleader_StateVariables),
    &M06_M06_Assassinleader_root,
    &__ob_script_M06_M06_Armedwalkie,
    M06_M06_Assassinleader_virtual_states,
    M06_M06_Assassinleader_ProcessMessage,
    M06_M06_Assassinleader_Initialize,
    M06_M06_Assassinleader_statics,
    M06_M06_Assassinleader_Imports,
    M06_M06_Assassinleader_StaticImports,
    M06_M06_Assassinleader_UnpackResources,
    M06_M06_Assassinleader_UnpackStaticResources,
    M06_M06_Assassinleader_properties
};


typedef union {
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    M06_M06_Armedwalkie_root_enter_Frame M06_M06_Armedwalkie_root_enter;
} M06_M06_Assassinleader_root_enter_Children;

f32 M06_M06_Assassinleader_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToLeftHand_Frame *next;
    LocalVarEntry *pFrame;
    M06_M06_Assassinleader_root_enter_Frame *frame;
    LocalVarEntry *child;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Assassinleader_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Assassinleader_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Assassinleader_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->hitmanInside = 0;
        pScriptVariables->deliveryStarted = 0;
        pScriptVariables->briefcasePickedUp = 0;
        next = (Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->walkieItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->attachResultFlags = (frame->attachResultFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        pScriptVariables->ignoreNotoriety = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_BriefDeliveryGuyState_run_Children;

f32 M06_M06_Assassinleader_BriefDeliveryGuyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M06_M06_Assassinleader_BriefDeliveryGuyState_run_Frame *vframe;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    s32 *idleState;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M06_M06_Assassinleader_BriefDeliveryGuyState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Assassinleader_BriefDeliveryGuyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Assassinleader_BriefDeliveryGuyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        next->speechFlags |= 1;
        *(const char **)&next->speech = "/M06/Oneliners/LeaderBriefsDeliveryGuyOnLocation/M06_LBDGOL_01AssassinLeader";
        __ob_rt_call(pSS, pFrame, 2, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        idleState = ((s32 *)pScriptVariables->idleState);
        vframe->speechResult = ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)next2)->result;
        if (idleState != NULL) {
            *(s32 **)&((ScriptStateChangeArguments *)next2)->target = idleState;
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

typedef union {
    M06_M06_Levelcontrol_IsMoneyDelivered_Frame M06_M06_Levelcontrol_IsMoneyDelivered;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_CheckDeliverySuitState_run_Children;

f32 M06_M06_Assassinleader_CheckDeliverySuitState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 moneyDelivered : 1;
        u8 : 7;
        s32 hitmanSuit;
        REF levelControl;
    } SuitCheckFrame;
    typedef char check_suit_check_frame[sizeof(void *) != 4 || sizeof(SuitCheckFrame) == 0x20 ? 1 : -1];
    enum { ChildFrameSize = sizeof(M06_M06_Assassinleader_CheckDeliverySuitState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile SuitCheckFrame *frame = (volatile SuitCheckFrame *)pFrame;
    M06_M06_Assassinleader_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m06.m06_levelcontrol");
        frame->hitmanSuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        return __ob_rt_alien_call(pSS, frame->levelControl, pFrame, 2, &M06_M06_Levelcontrol_IsMoneyDelivered_fc);
    case 2:
        frame->moneyDelivered = ((M06_M06_Levelcontrol_IsMoneyDelivered_Frame *)pFrame->m_pNextVariables)->result;
        if (frame->hitmanSuit == variables->deliverySuit && !frame->moneyDelivered && !variables->deliveryStarted) {
            variables->deliveryStarted = 1;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Assassinleader_WaitForDeliveryState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
        } else {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:;
        }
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

void M06_M06_Assassinleader_Imports(ScriptState *pSS) {
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M06_M06_Armedwalkie_Imports(pSS);
    SF.Input(&pScriptVariables->waypoint, sizeof(pScriptVariables->waypoint));
    SF.Input(&pScriptVariables->deliveryWaypoint, sizeof(pScriptVariables->deliveryWaypoint));
    SF.Input(&pScriptVariables->moneyReceiver, sizeof(pScriptVariables->moneyReceiver));
    SF.Input(&pScriptVariables->deliverySuit, sizeof(pScriptVariables->deliverySuit));
    SF.Input(&pScriptVariables->deliveryGuy, sizeof(pScriptVariables->deliveryGuy));
    SF.Input(&pScriptVariables->secondNotifiedScript, sizeof(pScriptVariables->secondNotifiedScript));
    SF.Input(&pScriptVariables->firstNotifiedScript, sizeof(pScriptVariables->firstNotifiedScript));
}

void M06_M06_Assassinleader_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->hitmanInside = 1;
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Assassinleader_CheckDeliverySuitState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M06_M06_Assassinleader_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInside = 0;
}

void M06_M06_Assassinleader_on_evm06tellmeyourlocation(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Assassinleader_BriefDeliveryGuyState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M06_M06_Assassinleader_on_itemplaced(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Assassinleader_ReceiveMoneyState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M06_M06_Assassinleader_on_m06_briefcasepickedup(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->briefcasePickedUp = 1;
}

void M06_M06_Assassinleader_on_m06_deliversuitcaseready(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Assassinleader_WaitForDeliveryState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M06_M06_Assassinleader_on_m06_politicianat(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m06_politicianat_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->location == 0xA) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Assassinleader_CheckTargetKilledState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M06_M06_Assassinleader_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { BriefcasePickedUp = 1 << 2 };
    enum { ChildFrameSize = sizeof(Alllevels_Human_MakeActorVisible_Frame),
        LookAtZone = 0x10 };
    const M06_M06_Assassinleader_Variables *variables = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    Alllevels_Human_MakeActorVisible_Frame *frame = SF.Alloc(ChildFrameSize);

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_HitmanVisible && (variables->leaderFlags & BriefcasePickedUp)) {
        frame->actor = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, &frame->header, 8, &Alllevels_Human_MakeActorVisible_fc);
    } else if (perception->type == ePerceptionType_HitmanTrespasing) {
        if (ScriptImports.Silevelcontrol__Getcurrentzone() == LookAtZone) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
                const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
                void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
                pSS->m_pMessageHandler = pParent;
                if (pProcess != NULL) {
                    pProcess(pSS, msg, pData);
                    break;
                }
            }
        }
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
            void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
            pSS->m_pMessageHandler = pParent;
            if (pProcess != NULL) {
                pProcess(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

f32 M06_M06_Assassinleader_HandleDeath(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageData = 0;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_assassininmeeting, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

void M06_M06_Assassinleader_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M06_M06_Assassinleader_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_itemplaced:
        M06_M06_Assassinleader_on_itemplaced(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M06_M06_Assassinleader_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_perception:
        M06_M06_Assassinleader_on_perception(pSS, msg, pData);
        return;
    case MSG_m06_politicianat:
        M06_M06_Assassinleader_on_m06_politicianat(pSS, msg, pData);
        return;
    case MSG_evm06tellmeyourlocation:
        M06_M06_Assassinleader_on_evm06tellmeyourlocation(pSS, msg, pData);
        return;
    case MSG_m06_deliversuitcaseready:
        M06_M06_Assassinleader_on_m06_deliversuitcaseready(pSS, msg, pData);
        return;
    case MSG_m06_briefcasepickedup:
        M06_M06_Assassinleader_on_m06_briefcasepickedup(pSS, msg, pData);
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

f32 M06_M06_Assassinleader_CheckTargetKilledState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Assassinleader_CheckTargetKilledState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M06_M06_Assassinleader_PanicWalkState_run_Children;

f32 M06_M06_Assassinleader_PanicWalkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Assassinleader_PanicWalkState_run_Frame *frame;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    LocalVarEntry *child;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Assassinleader_PanicWalkState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Assassinleader_PanicWalkState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Assassinleader_PanicWalkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->waypoint);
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
        next2 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next2->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        next2->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M06_M06_Levelcontrol_IsObjectiveTargetKilled_Frame M06_M06_Levelcontrol_IsObjectiveTargetKilled;
    M06_M06_Levelcontrol_IsObjective3TargetKilled_Frame M06_M06_Levelcontrol_IsObjective3TargetKilled;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_CheckTargetKilledState_run_Children;

f32 M06_M06_Assassinleader_CheckTargetKilledState_run(ScriptState *pSS) {
    typedef enum { PathCouldNotStart = 1,
        PathComplete = 2 } PathResult;
    typedef struct {
        LocalVarEntry header;
        u8 objective2TargetKilled : 1;
        u8 objective3TargetKilled : 1;
        u8 : 6;
        REF levelControl;
        PathResult pathResult;
    } TargetCheckFrame;
    typedef struct {
        LocalVarEntry header;
        PathResult result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    typedef struct {
        LocalVarEntry header;
        u8 killed : 1;
        u8 : 7;
    } TargetKilledResult;
    typedef char check_target_check_frame[sizeof(void *) != 4 || sizeof(TargetCheckFrame) == 0x20 ? 1 : -1];
    typedef char check_path_arguments[sizeof(void *) != 4 || sizeof(PathArguments) == 0x24 ? 1 : -1];
    enum { ChildFrameSize = sizeof(M06_M06_Assassinleader_CheckTargetKilledState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile TargetCheckFrame *frame = (volatile TargetCheckFrame *)pFrame;
    M06_M06_Assassinleader_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile PathArguments *path = (volatile PathArguments *)pFrame->m_pNextVariables;
        path->waypoint = variables->waypoint;
        path->followUp = NULL;
        path->faceWaypoint = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->pathResult = ((PathArguments *)pFrame->m_pNextVariables)->result;
        frame->levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m06.m06_levelcontrol");
        return __ob_rt_alien_call(pSS, frame->levelControl, pFrame, 3, &M06_M06_Levelcontrol_IsObjectiveTargetKilled_fc);
    case 3:
        frame->objective2TargetKilled = ((TargetKilledResult *)pFrame->m_pNextVariables)->killed;
        return __ob_rt_alien_call(pSS, frame->levelControl, pFrame, 4, &M06_M06_Levelcontrol_IsObjective3TargetKilled_fc);
    case 4:
        frame->objective3TargetKilled = ((M06_M06_Levelcontrol_IsObjective3TargetKilled_Frame *)pFrame->m_pNextVariables)->visualFlag;
        if (frame->objective2TargetKilled && frame->objective3TargetKilled) {
            variables->idleState = &M06_M06_Assassinleader_PanicFirstLineState;
        } else {
            variables->idleState = &Alllevels_Basefunc_FollowPathState;
        }
        if (variables->idleState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M06_M06_Assassinleader_PanicFirstLineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Assassinleader_PanicSecondLineState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_PanicFirstLineState_run_Children;

f32 M06_M06_Assassinleader_PanicFirstLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M06_M06_Assassinleader_PanicFirstLineState_run_Frame *vframe;
    LocalVarEntry *next;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *next2;
    LocalVarEntry *child;
    s32 *idleState;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M06_M06_Assassinleader_PanicFirstLineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Assassinleader_PanicFirstLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Assassinleader_PanicFirstLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        next2 = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        next2->speechFlags |= 1;
        *(const char **)&next2->speech = "/M06/Oneliners/AssassinLeaderBeginsToPanic/M06_ALBTP_01AssassinLeader";
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        idleState = ((s32 *)pScriptVariables->idleState);
        vframe->speechResult = ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)next)->result;
        if (idleState != NULL) {
            *(s32 **)&((ScriptStateChangeArguments *)next)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Assassinleader_PanicSecondLineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Assassinleader_PanicThirdLineState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_PanicSecondLineState_run_Children;

f32 M06_M06_Assassinleader_PanicSecondLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M06_M06_Assassinleader_PanicSecondLineState_run_Frame *vframe;
    LocalVarEntry *next;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *next2;
    LocalVarEntry *child;
    s32 *idleState;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M06_M06_Assassinleader_PanicSecondLineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Assassinleader_PanicSecondLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Assassinleader_PanicSecondLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        next2 = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        next2->speechFlags |= 1;
        *(const char **)&next2->speech = "/M06/Oneliners/AssassinLeaderBeginsToPanic/M06_ALBTP_02AssassinLeader";
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        idleState = ((s32 *)pScriptVariables->idleState);
        vframe->speechResult = ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)next)->result;
        if (idleState != NULL) {
            *(s32 **)&((ScriptStateChangeArguments *)next)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Assassinleader_PanicThirdLineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Assassinleader_PanicFourthLineState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_PanicThirdLineState_run_Children;

f32 M06_M06_Assassinleader_PanicThirdLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M06_M06_Assassinleader_PanicThirdLineState_run_Frame *vframe;
    LocalVarEntry *next;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *next2;
    LocalVarEntry *child;
    s32 *idleState;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M06_M06_Assassinleader_PanicThirdLineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Assassinleader_PanicThirdLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Assassinleader_PanicThirdLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        next2 = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        next2->speechFlags |= 1;
        *(const char **)&next2->speech = "/M06/Oneliners/AssassinLeaderBeginsToPanic/M06_ALBTP_03AssassinLeader";
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        idleState = ((s32 *)pScriptVariables->idleState);
        vframe->speechResult = ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)next)->result;
        if (idleState != NULL) {
            *(s32 **)&((ScriptStateChangeArguments *)next)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Assassinleader_PanicFourthLineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Assassinleader_PanicWalkState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame M06_M06_Armedwalkie_PlayWalkieSpeech;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_PanicFourthLineState_run_Children;

f32 M06_M06_Assassinleader_PanicFourthLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M06_M06_Assassinleader_PanicFourthLineState_run_Frame *vframe;
    LocalVarEntry *next;
    M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *next2;
    LocalVarEntry *child;
    s32 *idleState;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M06_M06_Assassinleader_PanicFourthLineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Assassinleader_PanicFourthLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Assassinleader_PanicFourthLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        next2 = (M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)pFrame->m_pNextVariables;
        next2->speechFlags |= 1;
        *(const char **)&next2->speech = "/M06/Oneliners/AssassinLeaderBeginsToPanic/M06_ALBTP_04AssassinLeader";
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Armedwalkie_PlayWalkieSpeech_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        idleState = ((s32 *)pScriptVariables->idleState);
        vframe->speechResult = ((M06_M06_Armedwalkie_PlayWalkieSpeech_Frame *)next)->result;
        if (idleState != NULL) {
            *(s32 **)&((ScriptStateChangeArguments *)next)->target = idleState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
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
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Assassinleader_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M06_M06_Assassinleader_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Assassinleader_root_enter_fc);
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

void M06_M06_Assassinleader_StaticImports(ScriptState *pSS) {
}

void M06_M06_Assassinleader_Initialize(void) {
}

f32 M06_M06_Assassinleader_WaitForDeliveryState_destroy(ScriptState *pSS) {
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_WaitForDeliveryState_run_Children;

f32 M06_M06_Assassinleader_WaitForDeliveryState_run(ScriptState *pSS) {
    typedef enum { PathCouldNotStart = 1,
        PathComplete = 2 } PathResult;
    typedef struct {
        LocalVarEntry header;
        u8 posedForHitman : 1;
        u8 posedForDelivery : 1;
        u8 : 6;
        s32 walkResult;
    } DeliveryFrame;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        PathResult result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    typedef struct {
        LocalVarEntry header;
        u8 succeeded : 1;
        u8 : 7;
        u8 staySeated : 1;
        u8 : 7;
        u8 padding[2];
        s32 bodyPosition;
        s32 durationSeconds;
    } BodyPositionArguments;
    typedef char check_delivery_frame[sizeof(void *) != 4 || sizeof(DeliveryFrame) == 0x1C ? 1 : -1];
    typedef char check_path_arguments[sizeof(void *) != 4 || sizeof(PathArguments) == 0x24 ? 1 : -1];
    typedef char check_body_position_arguments[sizeof(void *) != 4 || sizeof(BodyPositionArguments) == 0x20 ? 1 : -1];
    enum { HitmanClose = 1 << 1 };
    enum { ChildFrameSize = sizeof(M06_M06_Assassinleader_WaitForDeliveryState_run_Children),
        DeliveryBodyPosition = 2,
        DeliveryPoseSeconds = 10 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile DeliveryFrame *frame = (volatile DeliveryFrame *)pFrame;
    M06_M06_Assassinleader_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(variables->deliveryGuy, MSG_telldeliveryguytoputdownsuitcase, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        if (variables->leaderFlags & HitmanClose) {
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
    case 3: {
        volatile PathArguments *path = (volatile PathArguments *)pFrame->m_pNextVariables;
        path->waypoint = variables->deliveryWaypoint;
        path->followUp = NULL;
        path->faceWaypoint = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile BodyPositionArguments *pose = (volatile BodyPositionArguments *)pFrame->m_pNextVariables;
        frame->walkResult = ((PathArguments *)pose)->result;
        if (variables->leaderFlags & HitmanClose) {
            pose->durationSeconds = 0;
            pose->bodyPosition = DeliveryBodyPosition;
            pose->staySeated = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_SitDown_fc);
            return SC_CONTINUE;
        }
        pose->durationSeconds = DeliveryPoseSeconds;
        variables->idleState = &M06_M06_Assassinleader_ReceiveMoneyState;
        pose->bodyPosition = DeliveryBodyPosition;
        pose->staySeated = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->posedForHitman = ((BodyPositionArguments *)pFrame->m_pNextVariables)->succeeded;
    case 7:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 6:
        frame->posedForDelivery = ((BodyPositionArguments *)pFrame->m_pNextVariables)->succeeded;
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Assassinleader_ReceiveMoneyState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M06_M06_Assassinleader_ReceiveMoneyState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 delivered : 1;
            u8 : 7;
        } check;
    } DeliveryCheckFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Assassinleader_Variables *variables = ((volatile ScriptState *)pSS)->m_pScriptVariables;
    M06_M06_Assassinleader_ReceiveMoneyState_Variables *state = pSS->m_pStateVariables;
    REF levelControl;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M06_M06_Levelcontrol_IsMoneyDelivered_Frame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Levelcontrol_IsMoneyDelivered_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        state->waitingForReply = 0;
        levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m06.m06_levelcontrol");
        state->levelControl = levelControl;
        return __ob_rt_alien_call(pSS, levelControl, pFrame, 2, &M06_M06_Levelcontrol_IsMoneyDelivered_fc);
    case 2:
        ((volatile DeliveryCheckFrame *)pFrame)->check.delivered =
            ((DeliveryCheckFrame *)pFrame->m_pNextVariables)->check.delivered;
        state->delivered = ((DeliveryCheckFrame *)pFrame)->check.delivered;
        if (state->delivered) {
            break;
        }
        SF.SendScriptCommand(variables->moneyReceiver, MSG_m06_moneydelivered, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            ScriptImports.Silevelcontrol__Incimpersonations();
            break;
        }
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Assassinleader_ReceiveMoneyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;
    M06_M06_Assassinleader_Variables *pScriptVariables;
    M06_M06_Assassinleader_ReceiveMoneyState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        self = pSS->m_rThis;
        if (M06_M06_Armedwalkie_savedWalkieSpeaker == self) {
            M06_M06_Armedwalkie_savedWalkieChannelBusy = 0;
            M06_M06_Armedwalkie_savedWalkieSpeaker = 0;
        }
        if (!(pStateVariables->stateFlags & 2)) {
            break;
        }
        SF.SendScriptCommand(pScriptVariables->secondNotifiedScript, MSG_m06_moneydelivered, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 3)) {
        case 3:
            SF.SendScriptCommand(pScriptVariables->firstNotifiedScript, MSG_m06_moneydelivered, NULL, pSS->m_rThis);
            if (!__ob_rt_check_timeout(pSS, 4)) {
                break;
            }
        }
        return 0.0f;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M06_M06_Levelcontrol_IsMoneyDelivered_Frame M06_M06_Levelcontrol_IsMoneyDelivered;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Assassinleader_ReceiveMoneyState_run_Children;

f32 M06_M06_Assassinleader_ReceiveMoneyState_run(ScriptState *pSS) {
    typedef enum { PathCouldNotStart = 1,
        PathComplete = 2 } PathResult;
    typedef struct {
        u8 beforeNextState[SC_MEMBER_OFFSET(M06_M06_Assassinleader_Variables, idleState)];
        const STATECONTROLLER *nextState;
        u8 beforeHumanFlags[SC_MEMBER_OFFSET(M06_M06_Assassinleader_Variables, actorFlags) - SC_MEMBER_OFFSET(M06_M06_Assassinleader_Variables, approachSource)];
        u32 humanFlags;
        u8 beforeWalkieFlags[SC_MEMBER_OFFSET(M06_M06_Assassinleader_Variables, walkieFlags) - SC_MEMBER_OFFSET(M06_M06_Assassinleader_Variables, seatIndex)];
        s32 walkieFlags;
        REF walkie;
        anim talkClip;
        u8 beforeMeetingPoint[SC_MEMBER_OFFSET(M06_M06_Assassinleader_Variables, waypoint) - SC_MEMBER_OFFSET(M06_M06_Assassinleader_Variables, unknown2AA)];
        REF meetingPoint;
        u8 afterMeetingPoint[sizeof(M06_M06_Assassinleader_Variables) - SC_MEMBER_OFFSET(M06_M06_Assassinleader_Variables, deliverySuit)];
    } AssassinleaderVariables;
    typedef struct {
        LocalVarEntry header;
        u8 delivered : 1;
        u8 : 7;
        s32 speechResult;
        PathResult pathResult;
    } DeliveryReportFrame;
    typedef struct {
        LocalVarEntry header;
        PathResult result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        u8 : 8;
        anim clip;
    } WalkieTalkArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } OnelinerArguments;
    enum { ChildFrameSize = sizeof(M06_M06_Assassinleader_ReceiveMoneyState_run_Children),
        AmbientPlayback = 5,
        SpeechFinished = 0x400000,
        MirrorTalk = 1 << 2 };
    const f32 waitForEvent = SC_YIELD;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    AssassinleaderVariables *variables = pSS->m_pScriptVariables;
    M06_M06_Assassinleader_ReceiveMoneyState_Variables *state = pSS->m_pStateVariables;
    DeliveryReportFrame *report = (DeliveryReportFrame *)pFrame;
    volatile DeliveryReportFrame *liveReport = (volatile DeliveryReportFrame *)pFrame;
    LocalVarEntry *allocated;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        return __ob_rt_alien_call(pSS, state->levelControl, pFrame, 2, &M06_M06_Levelcontrol_IsMoneyDelivered_fc);
    case 2:
        liveReport->delivered = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        state->delivered = report->delivered;
        if (state->delivered && ScriptImports.Item__Getowner(variables->walkie) == pSS->m_rThis) {
            volatile PathArguments *path = (volatile PathArguments *)pFrame->m_pNextVariables;
            path->waypoint = variables->meetingPoint;
            path->followUp = NULL;
            path->faceWaypoint = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
leave:
        variables->nextState = &Alllevels_Basefunc_FollowPathState;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3: {
        volatile PlaybackArguments *playback;
        liveReport->pathResult = ((PathArguments *)pFrame->m_pNextVariables)->result;
        playback = (volatile PlaybackArguments *)pFrame->m_pNextVariables;
        playback->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        playback->mode = AmbientPlayback;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
    case 5: {
        volatile WalkieTalkArguments *talk;
        if (((M06_M06_Armedwalkie_savedWalkieChannelBusy & 0xFF) || !(variables->humanFlags & SpeechFinished)) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 5;
            return waitForEvent;
        }
        M06_M06_Armedwalkie_savedWalkieChannelBusy = 1;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        M06_M06_Armedwalkie_savedWalkieSpeaker = pSS->m_rThis;
        state->waitingForReply = 1;
        talk = (volatile WalkieTalkArguments *)pFrame->m_pNextVariables;
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        talk->clip = variables->talkClip;
        talk->mirror = (((volatile AssassinleaderVariables *)variables)->walkieFlags & MirrorTalk) != 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 6:
        ((volatile OnelinerArguments *)pFrame->m_pNextVariables)->line = "/M06/Oneliners/AssassinLeaderTalksToBigLeader/M06_ALTTBL_01AssassinLeader";
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 7:
        report->speechResult = ((volatile OnelinerArguments *)pFrame->m_pNextVariables)->result;
        goto leave;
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

void M06_M06_Assassinleader_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Assassinleader_UnpackStaticResources(ScriptState *pSS) {
}

f32 M06_M06_Levelcontrol_IsObjective3TargetKilled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Levelcontrol_IsObjective3TargetKilled_Frame *frame;
    M06_M06_Assassinleader_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Levelcontrol_IsObjective3TargetKilled_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->visualFlag = pScriptVariables->lastVisualFlags & 1;
    }
    return __ob_rt_return(pSS);
}
