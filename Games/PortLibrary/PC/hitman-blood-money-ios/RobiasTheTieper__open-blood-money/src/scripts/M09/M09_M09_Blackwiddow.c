#include "openblood/decompiled.h"
#include "M09_M09_Levelcontrol.h"
#include "M09_M09_Crapganggroom.h"
#include "M09_M09_Civilian.h"
#include "payloads.h"
#include "module-support.h"
#include "M09_M09_Blackwiddow.h"

typedef struct {
    LocalVarEntry header;
    u32 abortTarget;
    u32 levelControlScript;
} M09_M09_Blackwiddow_AbortWedding_Frame;
typedef char check_m09_m09_blackwiddow_abortwedding_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_AbortWedding_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_REACTTOBODYFOUND_ARGUMENTS
} M09_M09_Blackwiddow_ReactToBodyFound_Frame;
typedef char check_m09_m09_blackwiddow_reacttobodyfound_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_ReactToBodyFound_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF corpse;
    u32 groomRef;
    u32 levelControlScript;
    u32 groomScript;
} M09_M09_Blackwiddow_ReactToGroomDeath_Frame;
typedef char check_m09_m09_blackwiddow_reacttogroomdeath_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_ReactToGroomDeath_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 flag14_1 : 1;
            u16 flag14_2 : 1;
            u16 : 13;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M09_M09_Blackwiddow_StartFemaleGuestChat_Frame;
typedef char check_m09_m09_blackwiddow_startfemaleguestchat_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_StartFemaleGuestChat_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 flag14_1 : 1;
            u16 flag14_2 : 1;
            u16 : 13;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M09_M09_Blackwiddow_StartMaleGuestChat_Frame;
typedef char check_m09_m09_blackwiddow_startmaleguestchat_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_StartMaleGuestChat_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 greetFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 greetFlagsPad[3];
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 flag18_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF levelControlScript;
} M09_M09_Blackwiddow_ToggleGreetAction_Frame;
typedef char check_m09_m09_blackwiddow_togglegreetaction_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_ToggleGreetAction_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 controller;
} M09_M09_Blackwiddow_WeddingCeremonyState_enter_Frame;
typedef char check_m09_m09_blackwiddow_weddingceremonystate_enter_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_WeddingCeremonyState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 waitCount;
    u8 unknown15[3];
    s32 speech1Result;
    s32 speech2Result;
    f32 altarDist;
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M09_M09_Blackwiddow_WeddingCeremonyState_run_Frame;
typedef char check_m09_m09_blackwiddow_weddingceremonystate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_WeddingCeremonyState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Frame;
typedef char check_m09_m09_blackwiddow_walktoweddingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Frame;
typedef char check_m09_m09_blackwiddow_waitatweddingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Frame) == 0x18) ? 1 : -1];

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
    REF groomRef;
    REF levelControlScript;
    REF groomCheckRef;
} M09_M09_Blackwiddow_WatchFireworksState_run_Frame;
typedef char check_m09_m09_blackwiddow_watchfireworksstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_WatchFireworksState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 loopIndex;
    u8 unknown16[2];
} M09_M09_Blackwiddow_WaitForFireworksState_run_Frame;
typedef char check_m09_m09_blackwiddow_waitforfireworksstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_WaitForFireworksState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    REF groomRef;
    REF levelControlScript;
} M09_M09_Blackwiddow_MournGroomDeathState_run_Frame;
typedef char check_m09_m09_blackwiddow_mourngroomdeathstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_MournGroomDeathState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    REF groomRef;
    REF levelControlScript;
    s32 moveResult;
} M09_M09_Blackwiddow_RunToDeadGroomState_run_Frame;
typedef char check_m09_m09_blackwiddow_runtodeadgroomstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_RunToDeadGroomState_run_Frame) == 0x24) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER M09_M09_Levelcontrol_AbortWeddingViaBell_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M09_M09_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M09_M09_Blackwiddow_AbortWedding_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_SyncCoupleChat_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_StartFemaleGuestChat_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_StartMaleGuestChat_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ChatWithCoupleState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ChatWithCoupleState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ChatWithCoupleState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_ChatWithCoupleState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_GreetHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_GreetHitmanState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_GreetHitmanState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_SpectatorState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_SpectatorState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WatchFireworksState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WatchFireworksState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_WatchFireworksState;
const STATECONTROLLER M09_M09_Blackwiddow_SpectatorState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitForFireworksState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitForFireworksState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_WaitForFireworksState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToDangerousPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToInterestingPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_EnterIdle_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_root_run_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_state6_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_state6_destroy_fc;
const STATECONTROLLER M09_M09_Blackwiddow_state6;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_MournGroomDeathState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_MournGroomDeathState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_RunToDeadGroomState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_RunToDeadGroomState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToGroomDeath_fc;
const STATECONTROLLER M09_M09_Blackwiddow_root;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ToggleGreetAction_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToBodyFound_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingCeremonyState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingCeremonyState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingCeremonyState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_WeddingCeremonyState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingByHitmanState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_WeddingByHitmanState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WalkToWeddingSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WalkToWeddingSpotState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WalkToWeddingSpotState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_WalkToWeddingSpotState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_KissGroomState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_KissGroomState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_KissGroomState;
const STATECONTROLLER M09_M09_Blackwiddow_WeddingState;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitAtWeddingSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitAtWeddingSpotState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_fc;
const STATECONTROLLER M09_M09_Blackwiddow_WaitAtWeddingSpotState;
f32 M09_M09_Blackwiddow_AbortWedding(ScriptState *pSS);
f32 M09_M09_Blackwiddow_SyncCoupleChat(ScriptState *pSS);
f32 M09_M09_Blackwiddow_StartFemaleGuestChat(ScriptState *pSS);
f32 M09_M09_Blackwiddow_StartMaleGuestChat(ScriptState *pSS);
f32 M09_M09_Blackwiddow_ChatWithCoupleState_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_ChatWithCoupleState_destroy(ScriptState *pSS);
void M09_M09_Blackwiddow_ChatWithCoupleState_on_m09_chatcouple(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_ChatWithCoupleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Blackwiddow_ChatWithCoupleState_run(ScriptState *pSS);
f32 M09_M09_Blackwiddow_GreetHitmanState_destroy(ScriptState *pSS);
f32 M09_M09_Blackwiddow_GreetHitmanState_run(ScriptState *pSS);
f32 M09_M09_Blackwiddow_root_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_SpectatorState_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_SpectatorState_destroy(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WatchFireworksState_enter(ScriptState *pSS);
void M09_M09_Blackwiddow_WatchFireworksState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_WatchFireworksState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Blackwiddow_WatchFireworksState_run(ScriptState *pSS);
void M09_M09_Blackwiddow_SpectatorState_on_m09_fireworksbegin(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_SpectatorState_on_m09_fireworksend(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_SpectatorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Blackwiddow_WaitForFireworksState_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WaitForFireworksState_run(ScriptState *pSS);
void M09_M09_Blackwiddow_Imports(ScriptState *pSS);
void M09_M09_Blackwiddow_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_on_m09_abortwedding(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_on_m09_chatblackwiddow(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_on_m09_groomdead(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Blackwiddow_ReactToDangerousPerception(ScriptState *pSS);
f32 M09_M09_Blackwiddow_ReactToInterestingPerception(ScriptState *pSS);
f32 M09_M09_Blackwiddow_EnterIdle(ScriptState *pSS);
f32 M09_M09_Blackwiddow_ReactToStrangePerception(ScriptState *pSS);
f32 M09_M09_Blackwiddow_ReactToSuspiciousPerception(ScriptState *pSS);
f32 M09_M09_Blackwiddow_ReactToThreateningPerception(ScriptState *pSS);
f32 M09_M09_Blackwiddow_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M09_M09_Blackwiddow_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Blackwiddow_root_run(ScriptState *pSS);
f32 M09_M09_Blackwiddow_state6_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_state6_destroy(ScriptState *pSS);
f32 M09_M09_Blackwiddow_MournGroomDeathState_run(ScriptState *pSS);
f32 M09_M09_Blackwiddow_RunToDeadGroomState_run(ScriptState *pSS);
f32 M09_M09_Blackwiddow_ReactToGroomDeath(ScriptState *pSS);
void M09_M09_Blackwiddow_StaticImports(ScriptState *pSS);
void M09_M09_Blackwiddow_Initialize(void);
f32 M09_M09_Blackwiddow_ToggleGreetAction(ScriptState *pSS);
void M09_M09_Blackwiddow_UnpackResources(ScriptState *pSS);
void M09_M09_Blackwiddow_UnpackStaticResources(ScriptState *pSS);
f32 M09_M09_Blackwiddow_ReactToBodyFound(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WeddingCeremonyState_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WeddingCeremonyState_destroy(ScriptState *pSS);
void M09_M09_Blackwiddow_WeddingCeremonyState_on_m09_ceremonyspeech(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_WeddingCeremonyState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_WeddingCeremonyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Blackwiddow_WeddingCeremonyState_run(ScriptState *pSS);
void M09_M09_Blackwiddow_WeddingByHitmanState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_WeddingByHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Blackwiddow_WeddingByHitmanState_run(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WeddingState_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WeddingState_destroy(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WalkToWeddingSpotState_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WalkToWeddingSpotState_destroy(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WalkToWeddingSpotState_run(ScriptState *pSS);
f32 M09_M09_Blackwiddow_KissGroomState_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_KissGroomState_run(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WaitAtWeddingSpotState_enter(ScriptState *pSS);
f32 M09_M09_Blackwiddow_WaitAtWeddingSpotState_destroy(ScriptState *pSS);
void M09_M09_Blackwiddow_WaitAtWeddingSpotState_on_m09_weddingbegin(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_WaitAtWeddingSpotState_on_m09_weddingbeginbyhm(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Blackwiddow_WaitAtWeddingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Blackwiddow_WaitAtWeddingSpotState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Blackwiddow_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M09_M09_Blackwiddow_EnterIdle_fc,
    &M09_M09_Blackwiddow_ReactToInterestingPerception_fc,
    &M09_M09_Blackwiddow_ReactToStrangePerception_fc,
    &M09_M09_Blackwiddow_ReactToSuspiciousPerception_fc,
    &M09_M09_Blackwiddow_ReactToThreateningPerception_fc,
    &M09_M09_Blackwiddow_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_fc,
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
    &M09_M09_Blackwiddow_ReactToBodyFound_fc,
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
    &M09_M09_Blackwiddow_ToggleGreetAction_fc,
    &M09_M09_Blackwiddow_StartMaleGuestChat_fc,
    &M09_M09_Blackwiddow_SyncCoupleChat_fc,
};
enum {
    VSlot_EnterIdle = 3,
    VSlot_ReactToSuspiciousPerception = 6
};
static const STATECONTROLLER *const M09_M09_Blackwiddow_virtual_states[] = {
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
    &M09_M09_Blackwiddow_WeddingState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
    &M09_M09_Blackwiddow_SpectatorState,
    &M09_M09_Blackwiddow_GreetHitmanState,
};
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_AbortWedding_fc = { M09_M09_Blackwiddow_AbortWedding, sizeof(M09_M09_Blackwiddow_AbortWedding_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_AbortWedding_Frame, abortTarget), 0 };
typedef struct {
    LocalVarEntry header;
    ZMSG msgId;
    u8 unknown16[2];
    void *msgData;
    s32 phase;
    s32 chatIndex;
    s32 phase2;
    s32 chatIndex2;
} M09_M09_Blackwiddow_SyncCoupleChat_Frame;
typedef char check_m09_m09_blackwiddow_synccouplechat_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_SyncCoupleChat_Frame) == 0x2c) ? 1 : -1];
static unsigned short M09_M09_Blackwiddow_SyncCoupleChat_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Blackwiddow_SyncCoupleChat_Frame, msgId), SC_MEMBER_END(M09_M09_Blackwiddow_SyncCoupleChat_Frame, msgData), FIXUP_END };
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
    u32 inheritedResponse;
} M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_Frame;
typedef char check_m09_m09_blackwiddow_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_Frame) == 0x50) ? 1 : -1];


const FUNCTIONCONTROLLER M09_M09_Blackwiddow_SyncCoupleChat_fc = { M09_M09_Blackwiddow_SyncCoupleChat, sizeof(M09_M09_Blackwiddow_SyncCoupleChat_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_SyncCoupleChat_Frame, msgId), M09_M09_Blackwiddow_SyncCoupleChat_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_StartFemaleGuestChat_fc = { M09_M09_Blackwiddow_StartFemaleGuestChat, sizeof(M09_M09_Blackwiddow_StartFemaleGuestChat_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_StartFemaleGuestChat_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_StartMaleGuestChat_fc = { M09_M09_Blackwiddow_StartMaleGuestChat, sizeof(M09_M09_Blackwiddow_StartMaleGuestChat_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_StartMaleGuestChat_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ChatWithCoupleState_enter_fc = { M09_M09_Blackwiddow_ChatWithCoupleState_enter, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    ZMSG zmsg;
    u8 unknown16[2];
    void *pData;
    s32 cue;
    s32 topic;
} M09_M09_Blackwiddow_ChatWithCoupleState_destroy_Frame;
typedef char check_m09_m09_blackwiddow_chatwithcouplestate_destroy_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_ChatWithCoupleState_destroy_Frame) == 0x24) ? 1 : -1];
static unsigned short M09_M09_Blackwiddow_ChatWithCoupleState_destroy_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Blackwiddow_ChatWithCoupleState_destroy_Frame, zmsg), SC_MEMBER_END(M09_M09_Blackwiddow_ChatWithCoupleState_destroy_Frame, pData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ChatWithCoupleState_destroy_fc = { M09_M09_Blackwiddow_ChatWithCoupleState_destroy, sizeof(M09_M09_Blackwiddow_ChatWithCoupleState_destroy_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_ChatWithCoupleState_destroy_Frame, zmsg), M09_M09_Blackwiddow_ChatWithCoupleState_destroy_fc_strings };
typedef struct {
    LocalVarEntry header;
    u8 tickCount;
    u8 unknown15[3];
    s32 speechResult0;
    s32 speechResult1;
    s32 speechResult2;
    ZMSG msgId;
    u8 unknown26[2];
    void *msgData;
    s32 phase;
    s32 chatIndex;
} M09_M09_Blackwiddow_ChatWithCoupleState_run_Frame;
typedef char check_m09_m09_blackwiddow_chatwithcouplestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_ChatWithCoupleState_run_Frame) == 0x34) ? 1 : -1];
static unsigned short M09_M09_Blackwiddow_ChatWithCoupleState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Blackwiddow_ChatWithCoupleState_run_Frame, msgId), SC_MEMBER_END(M09_M09_Blackwiddow_ChatWithCoupleState_run_Frame, msgData), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ChatWithCoupleState_run_fc = { M09_M09_Blackwiddow_ChatWithCoupleState_run, sizeof(M09_M09_Blackwiddow_ChatWithCoupleState_run_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_ChatWithCoupleState_run_Frame, tickCount), M09_M09_Blackwiddow_ChatWithCoupleState_run_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_GreetHitmanState_destroy_fc = { M09_M09_Blackwiddow_GreetHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_GreetHitmanState_run_fc = { M09_M09_Blackwiddow_GreetHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_root_enter_fc = { M09_M09_Blackwiddow_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_SpectatorState_enter_fc = { M09_M09_Blackwiddow_SpectatorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_SpectatorState_destroy_fc = { M09_M09_Blackwiddow_SpectatorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WatchFireworksState_enter_fc = { M09_M09_Blackwiddow_WatchFireworksState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WatchFireworksState_run_fc = { M09_M09_Blackwiddow_WatchFireworksState_run, sizeof(M09_M09_Blackwiddow_WatchFireworksState_run_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_WatchFireworksState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitForFireworksState_enter_fc = { M09_M09_Blackwiddow_WaitForFireworksState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitForFireworksState_run_fc = { M09_M09_Blackwiddow_WaitForFireworksState_run, sizeof(M09_M09_Blackwiddow_WaitForFireworksState_run_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_WaitForFireworksState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToDangerousPerception_fc = { M09_M09_Blackwiddow_ReactToDangerousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToInterestingPerception_fc = { M09_M09_Blackwiddow_ReactToInterestingPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_EnterIdle_fc = { M09_M09_Blackwiddow_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToStrangePerception_fc = { M09_M09_Blackwiddow_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToSuspiciousPerception_fc = { M09_M09_Blackwiddow_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToThreateningPerception_fc = { M09_M09_Blackwiddow_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_fc = { M09_M09_Blackwiddow_AdjustFinalPerceptionLevel, sizeof(M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_Frame, inheritedResponse), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_root_run_fc = { M09_M09_Blackwiddow_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_state6_enter_fc = { M09_M09_Blackwiddow_state6_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_state6_destroy_fc = { M09_M09_Blackwiddow_state6_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_MournGroomDeathState_run_fc = { M09_M09_Blackwiddow_MournGroomDeathState_run, sizeof(M09_M09_Blackwiddow_MournGroomDeathState_run_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_MournGroomDeathState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_RunToDeadGroomState_run_fc = { M09_M09_Blackwiddow_RunToDeadGroomState_run, sizeof(M09_M09_Blackwiddow_RunToDeadGroomState_run_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_RunToDeadGroomState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToGroomDeath_fc = { M09_M09_Blackwiddow_ReactToGroomDeath, sizeof(M09_M09_Blackwiddow_ReactToGroomDeath_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_ReactToGroomDeath_Frame, groomRef), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ToggleGreetAction_fc = { M09_M09_Blackwiddow_ToggleGreetAction, sizeof(M09_M09_Blackwiddow_ToggleGreetAction_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_ToggleGreetAction_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_ReactToBodyFound_fc = { M09_M09_Blackwiddow_ReactToBodyFound, sizeof(M09_M09_Blackwiddow_ReactToBodyFound_Frame), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingCeremonyState_enter_fc = { M09_M09_Blackwiddow_WeddingCeremonyState_enter, sizeof(M09_M09_Blackwiddow_WeddingCeremonyState_enter_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_WeddingCeremonyState_enter_Frame, controller), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingCeremonyState_destroy_fc = { M09_M09_Blackwiddow_WeddingCeremonyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingCeremonyState_run_fc = { M09_M09_Blackwiddow_WeddingCeremonyState_run, sizeof(M09_M09_Blackwiddow_WeddingCeremonyState_run_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_WeddingCeremonyState_run_Frame, waitCount), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingByHitmanState_run_fc = { M09_M09_Blackwiddow_WeddingByHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingState_enter_fc = { M09_M09_Blackwiddow_WeddingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WeddingState_destroy_fc = { M09_M09_Blackwiddow_WeddingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WalkToWeddingSpotState_enter_fc = { M09_M09_Blackwiddow_WalkToWeddingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WalkToWeddingSpotState_destroy_fc = { M09_M09_Blackwiddow_WalkToWeddingSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WalkToWeddingSpotState_run_fc = { M09_M09_Blackwiddow_WalkToWeddingSpotState_run, sizeof(M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_KissGroomState_enter_fc = { M09_M09_Blackwiddow_KissGroomState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_KissGroomState_run_fc = { M09_M09_Blackwiddow_KissGroomState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitAtWeddingSpotState_enter_fc = { M09_M09_Blackwiddow_WaitAtWeddingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitAtWeddingSpotState_destroy_fc = { M09_M09_Blackwiddow_WaitAtWeddingSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_fc = { M09_M09_Blackwiddow_WaitAtWeddingSpotState_run, sizeof(M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Frame, unknown17), 0 };
const STATECONTROLLER M09_M09_Blackwiddow_root = { &M09_M09_Blackwiddow_root_run_fc, &M09_M09_Blackwiddow_root_enter_fc, 0, 0, M09_M09_Blackwiddow_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_ChatWithCoupleState = { &M09_M09_Blackwiddow_ChatWithCoupleState_run_fc, &M09_M09_Blackwiddow_ChatWithCoupleState_enter_fc, &M09_M09_Blackwiddow_ChatWithCoupleState_destroy_fc, M09_M09_Blackwiddow_ChatWithCoupleState_messages, M09_M09_Blackwiddow_functions, 2, 7, &M09_M09_Blackwiddow_root, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_GreetHitmanState = { &M09_M09_Blackwiddow_GreetHitmanState_run_fc, 0, &M09_M09_Blackwiddow_GreetHitmanState_destroy_fc, 0, M09_M09_Blackwiddow_functions, 2, 7, &M09_M09_Blackwiddow_root, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_WatchFireworksState = { &M09_M09_Blackwiddow_WatchFireworksState_run_fc, &M09_M09_Blackwiddow_WatchFireworksState_enter_fc, 0, M09_M09_Blackwiddow_WatchFireworksState_messages, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_SpectatorState, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_SpectatorState = { &SuspendState_run_fc, &M09_M09_Blackwiddow_SpectatorState_enter_fc, &M09_M09_Blackwiddow_SpectatorState_destroy_fc, M09_M09_Blackwiddow_SpectatorState_messages, M09_M09_Blackwiddow_functions, 2, 7, &M09_M09_Blackwiddow_root, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_WaitForFireworksState = { &M09_M09_Blackwiddow_WaitForFireworksState_run_fc, &M09_M09_Blackwiddow_WaitForFireworksState_enter_fc, 0, M09_M09_Blackwiddow_SpectatorState_messages, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_SpectatorState, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_state6 = { &SuspendState_run_fc, &M09_M09_Blackwiddow_state6_enter_fc, &M09_M09_Blackwiddow_state6_destroy_fc, 0, M09_M09_Blackwiddow_functions, 2, 7, &M09_M09_Blackwiddow_root, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_MournGroomDeathState = { &M09_M09_Blackwiddow_MournGroomDeathState_run_fc, 0, 0, 0, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_state6, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_RunToDeadGroomState = { &M09_M09_Blackwiddow_RunToDeadGroomState_run_fc, 0, 0, 0, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_state6, 0 };
typedef struct {
    s32 speechPhase;
    ZSC_EVENT unknown4;
    u8 unknownC[48];
} M09_M09_Blackwiddow_WeddingCeremonyState_Variables;
typedef char check_m09_m09_blackwiddow_weddingceremonystate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_WeddingCeremonyState_Variables) == 0x3c) ? 1 : -1];
static unsigned short M09_M09_Blackwiddow_WeddingCeremonyState_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Blackwiddow_WeddingCeremonyState_Variables, unknown4), SC_MEMBER_END(M09_M09_Blackwiddow_WeddingCeremonyState_Variables, unknown4.pData), FIXUP_END };
const STATECONTROLLER M09_M09_Blackwiddow_WeddingCeremonyState = { &M09_M09_Blackwiddow_WeddingCeremonyState_run_fc, &M09_M09_Blackwiddow_WeddingCeremonyState_enter_fc, &M09_M09_Blackwiddow_WeddingCeremonyState_destroy_fc, M09_M09_Blackwiddow_WeddingCeremonyState_messages, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_WeddingState, M09_M09_Blackwiddow_WeddingCeremonyState_strings };
const STATECONTROLLER M09_M09_Blackwiddow_WeddingByHitmanState = { &M09_M09_Blackwiddow_WeddingByHitmanState_run_fc, 0, 0, M09_M09_Blackwiddow_WeddingByHitmanState_messages, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_WeddingState, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_WalkToWeddingSpotState = { &M09_M09_Blackwiddow_WalkToWeddingSpotState_run_fc, &M09_M09_Blackwiddow_WalkToWeddingSpotState_enter_fc, &M09_M09_Blackwiddow_WalkToWeddingSpotState_destroy_fc, 0, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_WeddingState, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_KissGroomState = { &M09_M09_Blackwiddow_KissGroomState_run_fc, &M09_M09_Blackwiddow_KissGroomState_enter_fc, 0, 0, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_WeddingState, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_WeddingState = { &SuspendState_run_fc, &M09_M09_Blackwiddow_WeddingState_enter_fc, &M09_M09_Blackwiddow_WeddingState_destroy_fc, 0, M09_M09_Blackwiddow_functions, 2, 7, &M09_M09_Blackwiddow_root, 0 };
const STATECONTROLLER M09_M09_Blackwiddow_WaitAtWeddingSpotState = { &M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_fc, &M09_M09_Blackwiddow_WaitAtWeddingSpotState_enter_fc, &M09_M09_Blackwiddow_WaitAtWeddingSpotState_destroy_fc, M09_M09_Blackwiddow_WaitAtWeddingSpotState_messages, M09_M09_Blackwiddow_functions, 3, 7, &M09_M09_Blackwiddow_WeddingState, 0 };
static const SCRIPTIMPORT M09_M09_Blackwiddow_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Blackwiddow_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} M09_M09_Blackwiddow_ChatWithCoupleState_Variables;
typedef char check_m09_m09_blackwiddow_chatwithcouplestate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_ChatWithCoupleState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s32 speechPhase;
    u8 unknown4[56];
} M09_M09_Blackwiddow_WeddingState_Variables;
typedef char check_m09_m09_blackwiddow_weddingstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Blackwiddow_WeddingState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Blackwiddow_ChatWithCoupleState_Variables chatWithCoupleState;
    M09_M09_Blackwiddow_WeddingCeremonyState_Variables weddingCeremonyState;
    M09_M09_Blackwiddow_WeddingState_Variables weddingState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Blackwiddow_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Blackwiddow = {
    "M09_M09_Blackwiddow",
    sizeof(M09_M09_Blackwiddow_Variables),
    sizeof(M09_M09_Blackwiddow_StateVariables),
    &M09_M09_Blackwiddow_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Blackwiddow_virtual_states,
    M09_M09_Blackwiddow_ProcessMessage,
    M09_M09_Blackwiddow_Initialize,
    M09_M09_Blackwiddow_statics,
    M09_M09_Blackwiddow_Imports,
    M09_M09_Blackwiddow_StaticImports,
    M09_M09_Blackwiddow_UnpackResources,
    M09_M09_Blackwiddow_UnpackStaticResources,
    M09_M09_Blackwiddow_properties
};



f32 M09_M09_Blackwiddow_AbortWedding(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M09_M09_Blackwiddow_AbortWedding_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    u16 frameSize = sizeof(LocalVarEntry);
    u16 inputSize;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M09_M09_Blackwiddow_AbortWedding_Frame *)pFrame;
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
        SF.SendCommand(pScriptVariables->refObject, MSG_m09_abortwedding, NULL, pSS->m_rThis);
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

f32 M09_M09_Blackwiddow_SyncCoupleChat(ScriptState *pSS) {
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 1];
        s8 coupleChatIndex;
        u8 pad_2CE[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, couplePartnerA) - (SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 2)];
        REF couplePartnerA;
        REF couplePartnerB;
    };
    struct CoupleChatPayload {
        volatile s32 phase;
        volatile s32 chatIndex;
    };
    struct CoupleChatFrame {
        LocalVarEntry header;
        volatile ZMSG msgId;
        u8 pad_16[2];
        void *volatile msgData;
        struct CoupleChatPayload startPayload;
        struct CoupleChatPayload stopPayload;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char check_bw_f188_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2DC && sizeof(struct CoupleChatPayload) == 0x8 && sizeof(struct CoupleChatFrame) == 0x2C && sizeof(struct StateChangeArgs) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(ScriptStateTransitionFrame),
        MSG_CoupleChatSync = MSG_m09_chatcouple };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BlackWidowVars *vars = (const struct BlackWidowVars *)pSS->m_pScriptVariables;
    struct CoupleChatFrame *frame = (struct CoupleChatFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (400.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->couplePartnerA) ||
            400.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->couplePartnerB)) {
            break;
        }
        frame->startPayload.phase = 0;
        frame->startPayload.chatIndex = vars->coupleChatIndex;
        frame->msgData = &frame->startPayload;
        frame->msgId = MSG_CoupleChatSync;
        if (vars->coupleChatIndex == 1) {
            SF.SendScriptCommand(vars->couplePartnerB, frame->msgId, frame->msgData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:;
        } else {
            SF.SendScriptCommand(vars->couplePartnerA, frame->msgId, frame->msgData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:;
        }
        frame->stopPayload.phase = -1;
        frame->stopPayload.chatIndex = vars->coupleChatIndex;
        frame->msgData = &frame->stopPayload;
        frame->msgId = MSG_CoupleChatSync;
        if (vars->coupleChatIndex == 1) {
            SF.SendScriptCommand(vars->couplePartnerA, frame->msgId, frame->msgData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:;
        } else {
            SF.SendScriptCommand(vars->couplePartnerB, frame->msgId, frame->msgData, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:;
        }
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = &M09_M09_Blackwiddow_ChatWithCoupleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_StartFemaleGuestChat(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 2];
        s8 femaleChatIndex;
        u8 pad_2CF[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, importedRef2E0) - (SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 3)];
        REF femaleGuest;
    };
    struct GuestChatFrame {
        LocalVarEntry header;
        volatile FlagBits8 chatFlags;
    };
    struct TwoPersonDialogArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        const char *dialogPath;
        const char *guestTag;
        const char *selfTag;
        REF selfScript;
        REF guestScript;
    };
    typedef char check_bw_fchat_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2E4 && sizeof(struct GuestChatFrame) == 0x18 && sizeof(struct TwoPersonDialogArgs) == 0x2C)) ? 1 : -1];
    enum { CallFrameSize = sizeof(Alllevels_Human_RunDialogueExchange_Frame) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BlackWidowVars *vars = (struct BlackWidowVars *)pSS->m_pScriptVariables;
    struct GuestChatFrame *frame = (struct GuestChatFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (300.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->femaleGuest)) {
            break;
        }
        switch (vars->femaleChatIndex) {
        case 0: {
            struct TwoPersonDialogArgs *args = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            struct TwoPersonDialogArgs *tail;
            args->dialogPath = "/M09/Dialogue/BlackWidowFemaleGuestChat1/M09_BWFGC1_";
            args->guestScript = SF.FindScriptStateByRef(vars->femaleGuest, "alllevels.human");
            ((struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->selfScript =
                SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.human");
            tail = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            tail->guestTag = "CRGF";
            tail->selfTag = "BlackWidow";
            tail->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_RunDialogueExchange_fc);
            return SC_CONTINUE;
        }
        case 1: {
            struct TwoPersonDialogArgs *args = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            struct TwoPersonDialogArgs *tail;
            args->dialogPath = "/M09/Dialogue/BlackWidowFemaleGuestChat2/M09_BWFGC2_";
            args->guestScript = SF.FindScriptStateByRef(vars->femaleGuest, "alllevels.human");
            ((struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->selfScript =
                SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.human");
            tail = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            tail->guestTag = "CRGF";
            tail->selfTag = "BlackWidow";
            tail->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_RunDialogueExchange_fc);
            return SC_CONTINUE;
        }
        case 2: {
            struct TwoPersonDialogArgs *args = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            struct TwoPersonDialogArgs *tail;
            args->dialogPath = "/M09/Dialogue/BlackWidowFemaleGuestChat3/M09_BWFGC3_";
            args->guestScript = SF.FindScriptStateByRef(vars->femaleGuest, "alllevels.human");
            ((struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->selfScript =
                SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.human");
            tail = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            tail->guestTag = "CRGF";
            tail->selfTag = "BlackWidow";
            tail->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_RunDialogueExchange_fc);
            return SC_CONTINUE;
        }
        }
advance_index:
        vars->femaleChatIndex++;
        if (vars->femaleChatIndex >= 3) {
            vars->femaleChatIndex = 0;
        }
        break;
    case 2:
        frame->chatFlags.b0 = ((const struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->result.b0;
        goto advance_index;
    case 3:
        frame->chatFlags.b1 = ((const struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->result.b0;
        goto advance_index;
    case 4:
        frame->chatFlags.b2 = ((const struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->result.b0;
        goto advance_index;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_StartMaleGuestChat(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 3];
        s8 maleChatIndex;
        u8 pad_2D0[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, importedRef2DC) - SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, lastGroomDeathReaction)];
        REF maleGuest;
    };
    struct GuestChatFrame {
        LocalVarEntry header;
        volatile FlagBits8 chatFlags;
    };
    struct TwoPersonDialogArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        const char *dialogPath;
        const char *guestTag;
        const char *selfTag;
        REF selfScript;
        REF guestScript;
    };
    typedef char check_bw_f187_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2E0 && sizeof(struct GuestChatFrame) == 0x18 && sizeof(struct TwoPersonDialogArgs) == 0x2C)) ? 1 : -1];
    enum { CallFrameSize = sizeof(Alllevels_Human_RunDialogueExchange_Frame) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BlackWidowVars *vars = (struct BlackWidowVars *)pSS->m_pScriptVariables;
    struct GuestChatFrame *frame = (struct GuestChatFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (300.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->maleGuest)) {
            break;
        }
        switch (vars->maleChatIndex) {
        case 0: {
            struct TwoPersonDialogArgs *args = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            struct TwoPersonDialogArgs *tail;
            args->dialogPath = "/M09/Dialogue/BlackWidowMaleGuestChat1/M09_BWMGC1_";
            args->guestScript = SF.FindScriptStateByRef(vars->maleGuest, "alllevels.human");
            ((struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->selfScript =
                SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.human");
            tail = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            tail->guestTag = "CRGM";
            tail->selfTag = "BlackWidow";
            tail->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_RunDialogueExchange_fc);
            return SC_CONTINUE;
        }
        case 1: {
            struct TwoPersonDialogArgs *args = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            struct TwoPersonDialogArgs *tail;
            args->dialogPath = "/M09/Dialogue/BlackWidowMaleGuestChat2/M09_BWMGC2_";
            args->guestScript = SF.FindScriptStateByRef(vars->maleGuest, "alllevels.human");
            ((struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->selfScript =
                SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.human");
            tail = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            tail->guestTag = "CRGM";
            tail->selfTag = "BlackWidow";
            tail->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_RunDialogueExchange_fc);
            return SC_CONTINUE;
        }
        case 2: {
            struct TwoPersonDialogArgs *args = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            struct TwoPersonDialogArgs *tail;
            args->dialogPath = "/M09/Dialogue/BlackWidowMaleGuestChat3/M09_BWMGC3_";
            args->guestScript = SF.FindScriptStateByRef(vars->maleGuest, "alllevels.human");
            ((struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->selfScript =
                SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.human");
            tail = (struct TwoPersonDialogArgs *)pFrame->m_pNextVariables;
            tail->guestTag = "CRGM";
            tail->selfTag = "BlackWidow";
            tail->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_RunDialogueExchange_fc);
            return SC_CONTINUE;
        }
        }
advance_index:
        vars->maleChatIndex++;
        if (vars->maleChatIndex >= 3) {
            vars->maleChatIndex = 0;
        }
        break;
    case 2:
        frame->chatFlags.b0 = ((const struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->result.b0;
        goto advance_index;
    case 3:
        frame->chatFlags.b1 = ((const struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->result.b0;
        goto advance_index;
    case 4:
        frame->chatFlags.b2 = ((const struct TwoPersonDialogArgs *)pFrame->m_pNextVariables)->result.b0;
        goto advance_index;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_ChatWithCoupleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_ChatWithCoupleState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(u8 *)&pStateVariables->stateFlags = *(u8 *)&pStateVariables->stateFlags & 0xFE;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_ChatWithCoupleState_destroy(ScriptState *pSS) {
    typedef struct {
        u8 beforeTopic[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 1];
        s8 topic;
        u8 beforePartners[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, couplePartnerA) - (SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 2)];
        REF firstPartner;
        REF secondPartner;
    } ChatVariables;
    typedef char check_chat_variables[(sizeof(void *) != 4 || sizeof(ChatVariables) == 0x2DC) ? 1 : -1];
    typedef struct {
        s32 cue;
        s32 topic;
    } ChatCoupleMessage;
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT chatEvent;
        volatile ChatCoupleMessage chat;
    } ChatFrame;
    typedef char check_chat_frame[(sizeof(void *) != 4 || sizeof(ChatFrame) == 0x24) ? 1 : -1];
    enum { TopicCount = 3,
        StopChatting = 99 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ChatFrame *frame = (ChatFrame *)pFrame;
    ChatVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->chat.cue = StopChatting;
        frame->chat.topic = variables->topic;
        frame->chatEvent.pData = (void *)&frame->chat;
        frame->chatEvent.zmsg = MSG_m09_chatcouple;
        SF.SendScriptCommand(variables->firstPartner, frame->chatEvent.zmsg, frame->chatEvent.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        SF.SendScriptCommand(variables->secondPartner, frame->chatEvent.zmsg, frame->chatEvent.pData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        variables->topic++;
        if (variables->topic >= TopicCount) {
            variables->topic = 0;
        }
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Blackwiddow_ChatWithCoupleState_on_m09_chatcouple(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 1];
        s8 coupleChatIndex;
        u8 pad_2CE[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, couplePartnerB) - (SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 2)];
        volatile REF couplePartnerB;
    };
    struct CoupleChatStateVars {
        FlagBits8 flags;
    };
    struct SyncMessageLocals {
        ZMSG msgId;
        u8 pad_02[2];
        void *msgData;
        u8 pad_08[8];
        s32 phase;
        s32 chatIndex;
    };
    typedef char check_bw_sync_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2DC && sizeof(struct CoupleChatStateVars) == 0x1 && sizeof(struct SyncMessageLocals) == 0x18)) ? 1 : -1];
    enum { MSG_CoupleChatSync = MSG_m09_chatcouple };

    const struct BlackWidowVars *vars = (const struct BlackWidowVars *)pSS->m_pScriptVariables;
    u16 callSize = 0;
    u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    struct CoupleChatStateVars *state;
    LocalVarEntry *frame;
    s32 phase;

    if (callSize < slotSize) {
        callSize = slotSize;
    }
    state = (struct CoupleChatStateVars *)pSS->m_pStateVariables;

    if (callSize != 0) {
        frame = SF.Alloc(callSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    phase = *(const s32 *)pData;
    if (phase == 1) {
        state->flags.b0 = 1;
    } else {
        if (phase == 3 && vars->coupleChatIndex == 2) {
            struct SyncMessageLocals locals;
            locals.phase = 4;
            locals.chatIndex = vars->coupleChatIndex;
            locals.msgData = &locals.phase;
            locals.msgId = MSG_CoupleChatSync;
            SF.SendScriptCommand(vars->couplePartnerB, locals.msgId, locals.msgData, pSS->m_rThis);
        }
        __ob_rt_call(pSS, frame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (callSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Blackwiddow_ChatWithCoupleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_chatcouple:
        M09_M09_Blackwiddow_ChatWithCoupleState_on_m09_chatcouple(pSS, msg, pData);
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
} M09_M09_Blackwiddow_ChatWithCoupleState_run_Children;

f32 M09_M09_Blackwiddow_ChatWithCoupleState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 1];
        s8 coupleChatIndex;
        u8 pad_2CE[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, couplePartnerA) - (SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags) + 2)];
        REF couplePartnerA;
        REF couplePartnerB;
    };
    struct CoupleChatStateVars {
        FlagBits8 flags;
    };
    struct CoupleChatPayload {
        volatile s32 phase;
        volatile s32 chatIndex;
    };
    struct CoupleChatRunFrame {
        LocalVarEntry header;
        volatile u8 tickCount;
        u8 pad_15[3];
        volatile s32 speechResult0;
        volatile s32 speechResult1;
        volatile s32 speechResult2;
        volatile ZMSG msgId;
        u8 pad_26[2];
        void *volatile msgData;
        struct CoupleChatPayload payload;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    typedef char check_bw_s1_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2DC && sizeof(struct CoupleChatStateVars) == 0x1 && sizeof(struct CoupleChatRunFrame) == 0x34 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct PlaySpeechArgs) == 0x1C)) ? 1 : -1];
    enum { MSG_CoupleChatSync = MSG_m09_chatcouple };

    u16 frameSize = sizeof(M09_M09_Blackwiddow_ChatWithCoupleState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BlackWidowVars *vars = (const struct BlackWidowVars *)pSS->m_pScriptVariables;
    struct CoupleChatStateVars *state = (struct CoupleChatStateVars *)pSS->m_pStateVariables;
    struct CoupleChatRunFrame *frame = (struct CoupleChatRunFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->tickCount = 0;
    case 3:
    case 11:
wait_loop:
        if ((s8)frame->tickCount < 10) {
            pFrame->m_lFunctionIndex = 4;
            return 0.2f;
        }
    case 12:
        __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 4:
        if (state->flags.b0) {
            state->flags.b0 = 0;
            switch (vars->coupleChatIndex) {
            case 0:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat1/M09_BWGCC1_02BlackWidow";
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 1:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat2/M09_BWGCC2_02BlackWidow";
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 2:
                ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M09/Dialogue/BlackWidowGuestCoupleChat3/M09_BWGCC3_02BlackWidow";
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
send_reply:
            frame->payload.phase = 2;
            frame->payload.chatIndex = vars->coupleChatIndex;
            frame->msgData = &frame->payload;
            frame->msgId = MSG_CoupleChatSync;
            if (vars->coupleChatIndex == 2) {
                SF.SendScriptCommand(vars->couplePartnerA, frame->msgId, frame->msgData, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 8)) {
                    return 0.0f;
                }
            case 8:;
            } else {
                SF.SendScriptCommand(vars->couplePartnerB, frame->msgId, frame->msgData, pSS->m_rThis);
                if (__ob_rt_check_timeout(pSS, 9)) {
                    return 0.0f;
                }
            case 9:;
            }
        }
    case 10:
        frame->tickCount++;
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
        goto wait_loop;
    case 5:
        frame->speechResult0 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto send_reply;
    case 6:
        frame->speechResult1 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto send_reply;
    case 7:
        frame->speechResult2 = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        goto send_reply;
    case 13:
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

f32 M09_M09_Blackwiddow_GreetHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!ScriptImports.Dialog__Isplaying()) {
            break;
        }
        ScriptImports.Dialog__Stopdialog();
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_GreetHitmanState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags)];
        ScriptFlagWord flags;
    };
    struct ToggleGreetActionArgs {
        LocalVarEntry header;
        FlagBits8 flags;
    };
    typedef char check_bw_s2_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2D0 && sizeof(struct ToggleGreetActionArgs) == 0x18)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Blackwiddow_ToggleGreetAction_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BlackWidowVars *vars = (struct BlackWidowVars *)pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        ((volatile M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables)->flag14_0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Dialog__Startdialog(
            Alllevels_Perceptionconverter_savedHitman,
            pSS->m_rThis,
            "M09/Dialogue/HMGreetBlackWidow/M09_HMGBW_",
            "HM",
            "BlackWidow");
    case 3:
    case 4:
    case 6:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.2f;
        }
    case 7:
        vars->flags.bits.b1 = 1;
        __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

typedef union {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
    LocalVarEntry header;
} M09_M09_Blackwiddow_root_enter_Children;

f32 M09_M09_Blackwiddow_root_enter(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->lastGroomDeathReaction = -99.0f;
        pScriptVariables->flag2CC_4 = 0;
        pScriptVariables->weddingStarted = 0;
        pScriptVariables->bodyFound = 0;
        pScriptVariables->standRelaxedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        pScriptVariables->kissGroomAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_Groom");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Tense");
        pScriptVariables->levelControl = 0;
        pScriptVariables->animation = anim;
        pScriptVariables->flag2CC_0 = 1;
        pScriptVariables->flag2CC_3 = 0;
        pScriptVariables->maleChatIndex = 0;
        pScriptVariables->femaleChatIndex = 0;
        pScriptVariables->coupleChatIndex = 0;
        ScriptImports.Silevelcontrol__Subscribehitmanchangeclothes(pSS->m_rThis);
        pScriptVariables->levelControl = ScriptImports.Silevelcontrol__Getlevelcontrol();
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags |= 1;
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_SpectatorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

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
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->lookAtEnabled = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_SpectatorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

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
        pScriptVariables->lookAtEnabled = 1;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_WatchFireworksState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Blackwiddow_WatchFireworksState;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Blackwiddow_WatchFireworksState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    if (payload->type != ePerceptionType_Sound_Shot) {
        M09_M09_Blackwiddow_SpectatorState_messages(pSS, msg, pData);
    }
}

void M09_M09_Blackwiddow_WatchFireworksState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M09_M09_Blackwiddow_WatchFireworksState_on_perception(pSS, msg, pData);
        return;
    }
    M09_M09_Blackwiddow_SpectatorState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Blackwiddow_WatchFireworksState_run_Children;

f32 M09_M09_Blackwiddow_WatchFireworksState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags)];
        ScriptFlagWord flags;
        u8 pad_2D0[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, refObject2) - SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, lastGroomDeathReaction)];
        REF fireworkTarget;
        u8 pad_2E8[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, levelControl) - SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, refObject)];
        REF levelControl;
    };
    struct LevelControlVars {
        u8 pad_000[0x18];
        REF groomRef;
    };
    struct WatchFireworksFrame {
        LocalVarEntry header;
        volatile FlagBits8 lookFlags;
        volatile u8 watchCount;
        u8 pad_16[2];
        volatile REF groomRef;
        volatile REF levelControlScript;
        volatile REF groomCheckRef;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct WaitIdleArgs {
        LocalVarEntry header;
        s32 mode;
    };
    typedef char check_bw_s4_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2F4 && sizeof(struct LevelControlVars) == 0x1C && sizeof(struct WatchFireworksFrame) == 0x24 && sizeof(struct LookAtArgs) == 0x20 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct WaitIdleArgs) == 0x18)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Blackwiddow_WatchFireworksState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BlackWidowVars *vars = (struct BlackWidowVars *)pSS->m_pScriptVariables;
    struct WatchFireworksFrame *frame = (struct WatchFireworksFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct LookAtArgs *lookArgs = (volatile struct LookAtArgs *)pFrame->m_pNextVariables;
        lookArgs->target = vars->fireworkTarget;
        lookArgs->flags.b0 = 1;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct LookAtArgs *lookArgs = (struct LookAtArgs *)pFrame->m_pNextVariables;
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animArgs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)lookArgs;
        frame->lookFlags.b0 = lookArgs->result.b0;
        if (!vars->flags.bits.b3) {
            animArgs->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
            ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    }
start_watch:
        frame->watchCount = 0;
    case 4:
    case 8:
watch_loop:
        if ((s8)frame->watchCount < 10) {
            volatile struct LookAtArgs *lookArgs = (volatile struct LookAtArgs *)pFrame->m_pNextVariables;
            lookArgs->target = vars->fireworkTarget;
            lookArgs->flags.b0 = 0;
            ((struct LookAtArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 9: {
        REF self = pSS->m_rThis;
        SF.SendCommand(self, MSG_m09_fireworksend, NULL, self);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    }
    case 10:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        vars->flags.bits.b3 = 1;
        goto start_watch;
    case 5: {
        ScriptState *levelControl;
        frame->lookFlags.b1 = ((const struct LookAtArgs *)pFrame->m_pNextVariables)->result.b0;
        frame->levelControlScript =
            SF.FindScriptStateByRef(vars->levelControl, "m09.m09_levelcontrol");
        levelControl = SF.GetAlienScriptState(frame->levelControlScript);
        if (levelControl == NULL) {
            return SC_TERMINATE;
        }
        frame->groomRef = ((const struct LevelControlVars *)levelControl->m_pScriptVariables)->groomRef;
        frame->groomCheckRef = frame->groomRef;
        if (!ScriptImports.Zactor__Isdead(frame->groomCheckRef)) {
            ScriptImports.Zactor__Lookat(pSS->m_rThis, frame->groomRef);
        } else {
            ScriptImports.Zactor__Lookat(pSS->m_rThis, vars->fireworkTarget);
        }
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 6:
    case 7:
        frame->watchCount++;
        if (!__ob_rt_check_timeout(pSS, 8)) {
            goto watch_loop;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M09_M09_Blackwiddow_SpectatorState_on_m09_fireworksbegin(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Blackwiddow_WatchFireworksState;
    __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Blackwiddow_SpectatorState_on_m09_fireworksend(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Blackwiddow_Variables *pScriptVariables;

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
    __ob_rt_call(pSS, frame, 0xB, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Blackwiddow_SpectatorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_fireworksend:
        M09_M09_Blackwiddow_SpectatorState_on_m09_fireworksend(pSS, msg, pData);
        return;
    case MSG_m09_fireworksbegin:
        M09_M09_Blackwiddow_SpectatorState_on_m09_fireworksbegin(pSS, msg, pData);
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

f32 M09_M09_Blackwiddow_WaitForFireworksState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Blackwiddow_WaitForFireworksState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Blackwiddow_WaitForFireworksState_run_Children;

f32 M09_M09_Blackwiddow_WaitForFireworksState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_WaitForFireworksState_run_Frame *frame;
    volatile M09_M09_Blackwiddow_WaitForFireworksState_run_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Blackwiddow_WaitForFireworksState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Blackwiddow_WaitForFireworksState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_WaitForFireworksState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_WaitForFireworksState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->loopIndex = 0;
    case 2:
    case 6:
loop_check:
        if ((s8)vframe->loopIndex < 0xA) {
            ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->refObject2);
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->refObject2;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 7:
        SF.SendCommand(pSS->m_rThis, MSG_m09_fireworksend, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        frame->turnFlags = (vframe->turnFlags & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        frame->loopIndex = vframe->loopIndex + 1;
        if (!__ob_rt_check_timeout(pSS, 6)) {
            goto loop_check;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M09_M09_Blackwiddow_Imports(ScriptState *pSS) {
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->refObject, sizeof(pScriptVariables->refObject));
    SF.Input(&pScriptVariables->continueWalkingTarget, sizeof(pScriptVariables->continueWalkingTarget));
    SF.Input(&pScriptVariables->importedRef2DC, sizeof(pScriptVariables->importedRef2DC));
    SF.Input(&pScriptVariables->importedRef2E0, sizeof(pScriptVariables->importedRef2E0));
    SF.Input(&pScriptVariables->couplePartnerA, sizeof(pScriptVariables->couplePartnerA));
    SF.Input(&pScriptVariables->couplePartnerB, sizeof(pScriptVariables->couplePartnerB));
    SF.Input(&pScriptVariables->refObject2, sizeof(pScriptVariables->refObject2));
}

void M09_M09_Blackwiddow_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
}

void M09_M09_Blackwiddow_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
}

void M09_M09_Blackwiddow_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *callFrame;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M09_M09_Blackwiddow_ToggleGreetAction_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    callFrame->greetFlags = (callFrame->greetFlags & 0xFE) | (pScriptVariables->widowFlags & 1);
    __ob_rt_call(pSS, &callFrame->header, 0xB, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
    SF.Free(callFrame);
}

void M09_M09_Blackwiddow_on_m09_abortwedding(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Blackwiddow_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, frame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Blackwiddow_on_m09_chatblackwiddow(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Blackwiddow_GreetHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Blackwiddow_on_m09_groomdead(ScriptState *pSS, ZMSG msg, void *pData) {
    const M09_M09_Blackwiddow_Variables *variables = pSS->m_pScriptVariables;
    const u8 *groomDeathSeen = pData;
    ScriptStateTransitionFrame *frame = SF.Alloc(sizeof(*frame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (30.0f < ScriptImports.Engine__Gettime() - variables->lastGroomDeathReaction) {
        if (*groomDeathSeen) {
            frame->target = &M09_M09_Blackwiddow_RunToDeadGroomState;
            __ob_rt_call_state(pSS, &frame->header, 9, &__ob_rt_change_state);
        } else if (variables->lastGroomDeathReaction != -1.0f) {
            frame->target = &M09_M09_Blackwiddow_MournGroomDeathState;
            __ob_rt_call_state(pSS, &frame->header, 10, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M09_M09_Blackwiddow_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { HeardWeddingBell = 0x10 };
    typedef union {
        u32 value;
        struct {
            u32 : 4;
            u32 heardWeddingBell : 1;
        } bits;
    } WidowFlags;
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags)];
        WidowFlags flags;
    } WidowVariables;
    typedef char check_widow_layout[(sizeof(void *) != 4 || sizeof(WidowVariables) == 0x2D0) ? 1 : -1];
    WidowVariables *widow = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    if (!(widow->flags.value & HeardWeddingBell)) {
        widow->flags.bits.heardWeddingBell = 1;
        ((ScriptStateChangeArguments *)pFrame)->target = &M09_M09_Blackwiddow_WalkToWeddingSpotState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(pFrame);
}

void M09_M09_Blackwiddow_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeFirstTarget[SC_MEMBER_OFFSET(M09_M09_Levelcontrol_Variables, firstTarget)];
        ScriptReference firstTarget;
    } M09LevelControlVariables;
    const M09_M09_Blackwiddow_Variables *variables = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    M09_M09_Blackwiddow_ReactToGroomDeath_Frame *frame = SF.Alloc(sizeof(M09_M09_Blackwiddow_ReactToGroomDeath_Frame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_TargetVisible) {
        ScriptState *levelControl = SF.GetAlienScriptState(
            SF.FindScriptStateByRef(variables->levelControl, "m09.m09_levelcontrol"));
        ScriptReference firstTarget;
        if (levelControl == NULL) {
            SF.Sleep(-2.0f);
            return;
        }
        firstTarget = ((const M09LevelControlVariables *)levelControl->m_pScriptVariables)->firstTarget;
        if (ScriptImports.Silevelcontrol__Getcurrentvictim() != firstTarget) {
            while (pSS->m_pMessageHandler != NULL) {
                const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
                void (*process)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
                pSS->m_pMessageHandler = creator->m_pParentCreator;
                if (process != NULL) {
                    process(pSS, msg, pData);
                    break;
                }
            }
        }
    } else if (perception->type == ePerceptionType_CorpseVisible) {
        frame->corpse = perception->source;
        __ob_rt_call(pSS, &frame->header, 12, &M09_M09_Blackwiddow_ReactToGroomDeath_fc);
    } else if (perception->type != ePerceptionType_SourceNotVisible) {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = creator->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

typedef union {
    M09_M09_Blackwiddow_StartFemaleGuestChat_Frame M09_M09_Blackwiddow_StartFemaleGuestChat;
    M09_M09_Blackwiddow_StartMaleGuestChat_Frame M09_M09_Blackwiddow_StartMaleGuestChat;
    M09_M09_Blackwiddow_SyncCoupleChat_Frame M09_M09_Blackwiddow_SyncCoupleChat;
} M09_M09_Blackwiddow_on_waypointnotify_Children;

void M09_M09_Blackwiddow_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *callFrame;
    s32 event;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M09_M09_Blackwiddow_on_waypointnotify_Children));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    event = payload->event;
    if (event == 1) {
        if (pScriptVariables->widowFlags & 0x10) {
            SF.SendCommand(pScriptVariables->continueWalkingTarget, MSG_m09_continuewalking, NULL, pSS->m_rThis);
        }
        __ob_rt_call(pSS, callFrame, 4, &M09_M09_Blackwiddow_SyncCoupleChat_fc);
    } else {
        if (event == 2) {
            __ob_rt_call(pSS, callFrame, 5, &M09_M09_Blackwiddow_StartMaleGuestChat_fc);
free_call_frame:
            SF.Free(callFrame);
            return;
        }
        if (event == 3) {
            __ob_rt_call(pSS, callFrame, 6, &M09_M09_Blackwiddow_StartFemaleGuestChat_fc);
        }
    }
    goto free_call_frame;
}

typedef union {
    LocalVarEntry header;
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
} M09_M09_Blackwiddow_ReactToDangerousPerception_Children;

f32 M09_M09_Blackwiddow_ReactToDangerousPerception(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_ReactToDangerousPerception_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_ReactToDangerousPerception_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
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

typedef union {
    LocalVarEntry header;
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
} M09_M09_Blackwiddow_ReactToInterestingPerception_Children;

f32 M09_M09_Blackwiddow_ReactToInterestingPerception(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_ReactToInterestingPerception_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_ReactToInterestingPerception_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags |= 1;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToInterestingPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
} M09_M09_Blackwiddow_EnterIdle_Children;

f32 M09_M09_Blackwiddow_EnterIdle(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_EnterIdle_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_EnterIdle_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags |= 1;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Armed_EnterIdle_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
} M09_M09_Blackwiddow_ReactToStrangePerception_Children;

f32 M09_M09_Blackwiddow_ReactToStrangePerception(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_ReactToStrangePerception_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_ReactToStrangePerception_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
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

typedef union {
    LocalVarEntry header;
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
} M09_M09_Blackwiddow_ReactToSuspiciousPerception_Children;

f32 M09_M09_Blackwiddow_ReactToSuspiciousPerception(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_ReactToSuspiciousPerception_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_ReactToSuspiciousPerception_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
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

typedef union {
    LocalVarEntry header;
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
} M09_M09_Blackwiddow_ReactToThreateningPerception_Children;

f32 M09_M09_Blackwiddow_ReactToThreateningPerception(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_ReactToThreateningPerception_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_ReactToThreateningPerception_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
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

f32 M09_M09_Blackwiddow_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u32 response;
        u32 perceptionFlags;
        u32 responseFlags;
        u32 proposedResponse;
        ScriptPerception perception;
        u32 inheritedResponse;
    } PerceptionFilterFrame;
    typedef char check_perception_filter_frame[(sizeof(void *) != 4 || sizeof(PerceptionFilterFrame) == 0x50) ? 1 : -1];
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_Frame *frame;
    volatile M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_Frame *arguments;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Blackwiddow_AdjustFinalPerceptionLevel_Frame *)pFrame;
    arguments = frame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(PerceptionFilterFrame));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(PerceptionFilterFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->perception.type == ePerceptionType_CorpseVisible) {
            ((M09_M09_Blackwiddow_ReactToGroomDeath_Frame *)pFrame->m_pNextVariables)->corpse = frame->perception.source;
            __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ReactToGroomDeath_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *parent = (volatile M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *)pFrame->m_pNextVariables;
        parent->perception = frame->perception;
        parent->flagsLo = arguments->flagsLo;
        parent->flagsHi = arguments->flagsHi;
        parent->level = arguments->level;
    }
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Civilian_AdjustFinalPerceptionLevel_fc);
        return SC_CONTINUE;
    case 3:
        arguments->inheritedResponse = ((u32)((M09_M09_Civilian_AdjustFinalPerceptionLevel_Frame *)pFrame->m_pNextVariables)->result);
        frame->result = arguments->inheritedResponse;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Blackwiddow_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hitmanchangeclothes:
        M09_M09_Blackwiddow_on_hitmanchangeclothes(pSS, msg, pData);
        return;
    case MSG_m09_weddingbell:
        M09_M09_Blackwiddow_on_m09_weddingbell(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M09_M09_Blackwiddow_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M09_M09_Blackwiddow_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M09_M09_Blackwiddow_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_m09_abortwedding:
        M09_M09_Blackwiddow_on_m09_abortwedding(pSS, msg, pData);
        return;
    case MSG_m09_groomdead:
        M09_M09_Blackwiddow_on_m09_groomdead(pSS, msg, pData);
        return;
    case MSG_m09_chatblackwiddow:
        M09_M09_Blackwiddow_on_m09_chatblackwiddow(pSS, msg, pData);
        return;
    case MSG_perception:
        M09_M09_Blackwiddow_on_perception(pSS, msg, pData);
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

f32 M09_M09_Blackwiddow_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Blackwiddow_root_enter_fc);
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

f32 M09_M09_Blackwiddow_state6_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Suspicious;
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_state6_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_MournGroomDeathState_run(ScriptState *pSS) {
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, lastGroomDeathReaction)];
        f32 deathReactTime;
        u8 pad_2D4[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, levelControl) - SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, couplePartnerA)];
        REF levelControl;
    };
    struct LevelControlVars {
        u8 pad_000[0x18];
        REF groomRef;
    };
    struct ReactPrivateFrame {
        LocalVarEntry header;
        volatile s32 speechResult;
        volatile REF groomRef;
        volatile REF levelControlScript;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    typedef char check_bw_s7_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2F4 && sizeof(struct LevelControlVars) == 0x1C && sizeof(struct ReactPrivateFrame) == 0x20 && sizeof(struct PlaySpeechArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Human_PlaySpeechLine_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BlackWidowVars *vars = (struct BlackWidowVars *)pSS->m_pScriptVariables;
    struct ReactPrivateFrame *frame = (struct ReactPrivateFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        ScriptState *levelControl;
        frame->levelControlScript =
            SF.FindScriptStateByRef(vars->levelControl, "m09.m09_levelcontrol");
        levelControl = SF.GetAlienScriptState(frame->levelControlScript);
        if (levelControl == NULL) {
            return SC_TERMINATE;
        }
        frame->groomRef = ((const struct LevelControlVars *)levelControl->m_pScriptVariables)->groomRef;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, frame->groomRef);
        ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M09/Oneliners/BlackWidowReactsGroomDeathPrivate/M09_BWRGDPri_01BlackWidow";
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    }
    case 2:
        vars->deathReactTime = -1.0f;
        frame->speechResult = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
} M09_M09_Blackwiddow_RunToDeadGroomState_run_Children;

f32 M09_M09_Blackwiddow_RunToDeadGroomState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, lastGroomDeathReaction)];
        f32 deathReactTime;
        u8 pad_2D4[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, levelControl) - SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, couplePartnerA)];
        REF levelControl;
        anim griefClip;
    };
    struct LevelControlVars {
        u8 pad_000[0x18];
        REF groomRef;
    };
    struct ReactPublicFrame {
        LocalVarEntry header;
        volatile s32 speechResult;
        volatile REF groomRef;
        volatile REF levelControlScript;
        volatile s32 moveResult;
    };
    struct MoveToGroomArgs {
        LocalVarEntry header;
        s32 result;
        FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    typedef char check_bw_s8_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2F8 && sizeof(struct LevelControlVars) == 0x1C && sizeof(struct ReactPublicFrame) == 0x24 && sizeof(struct MoveToGroomArgs) == 0x24 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct PlaySpeechArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Blackwiddow_RunToDeadGroomState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BlackWidowVars *vars = (struct BlackWidowVars *)pSS->m_pScriptVariables;
    struct ReactPublicFrame *frame = (struct ReactPublicFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtualSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToSuspiciousPerception)->m_lInputSize;
        if (frameSize < virtualSize) {
            frameSize = virtualSize;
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
        ScriptState *levelControl;
        volatile struct MoveToGroomArgs *moveArgs;
        frame->levelControlScript =
            SF.FindScriptStateByRef(vars->levelControl, "m09.m09_levelcontrol");
        levelControl = SF.GetAlienScriptState(frame->levelControlScript);
        if (levelControl == NULL) {
            return SC_TERMINATE;
        }
        frame->groomRef = ((const struct LevelControlVars *)levelControl->m_pScriptVariables)->groomRef;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
        ScriptImports.Zactor__Lookat(pSS->m_rThis, frame->groomRef);
        moveArgs = (volatile struct MoveToGroomArgs *)pFrame->m_pNextVariables;
        moveArgs->target = frame->groomRef;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        struct MoveToGroomArgs *moveArgs = (struct MoveToGroomArgs *)pFrame->m_pNextVariables;
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)moveArgs;
        frame->moveResult = moveArgs->result;
        animArgs->clip = vars->griefClip;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
            "/M09/Oneliners/BlackWidowReactsGroomDeathPublic/M09_BWRGDPub_01BlackWidow";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 4:
        frame->speechResult = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        vars->deathReactTime = ScriptImports.Engine__Gettime();
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_ReactToSuspiciousPerception));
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

f32 M09_M09_Blackwiddow_ReactToGroomDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M09_M09_Blackwiddow_ReactToGroomDeath_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    ScriptState *alien2;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M09_M09_Blackwiddow_ReactToGroomDeath_Frame *)pFrame;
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
        if (!(30.0f < (ScriptImports.Engine__Gettime() - pScriptVariables->lastGroomDeathReaction))) {
            break;
        }
        vframe->levelControlScript = SF.FindScriptStateByRef(pScriptVariables->levelControl, "m09.m09_levelcontrol");
        alien = SF.GetAlienScriptState(vframe->levelControlScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        vframe->groomRef = ((M09_M09_Levelcontrol_Variables *)alien->m_pScriptVariables)->firstTarget;
        vframe->groomScript = SF.FindScriptStateByRef(vframe->groomRef, "m09.m09_crapganggroom");
        if (vframe->corpse != vframe->groomRef) {
            break;
        }
        alien2 = SF.GetAlienScriptState(vframe->groomScript);
        if (alien2 == NULL) {
            return SC_TERMINATE;
        }
        if (((M09_M09_Crapganggroom_Variables *)alien2->m_pScriptVariables)->groomFlags & 1) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Blackwiddow_RunToDeadGroomState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (!(pScriptVariables->lastGroomDeathReaction == -1.0f)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Blackwiddow_MournGroomDeathState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Blackwiddow_StaticImports(ScriptState *pSS) {
}

void M09_M09_Blackwiddow_Initialize(void) {
}

f32 M09_M09_Blackwiddow_ToggleGreetAction(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, widowFlags)];
        ScriptFlagWord flags;
        u8 pad_2D0[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, levelControl) - SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, lastGroomDeathReaction)];
        REF levelControl;
    };
    struct LevelControlVars {
        u8 pad_000[4];
        ScriptFlagWord flags;
    };
    struct ToggleGreetActionFrame {
        LocalVarEntry header;
        FlagBits8 inputFlags;
        u8 pad_15[3];
        volatile FlagBits8 checkFlags;
        u8 pad_19[3];
        volatile REF levelControlScript;
    };
    typedef char check_bw_f186_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2F4 && sizeof(struct LevelControlVars) == 0x8 && sizeof(struct ToggleGreetActionFrame) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BlackWidowVars *vars = (struct BlackWidowVars *)pSS->m_pScriptVariables;
    struct ToggleGreetActionFrame *frame = (struct ToggleGreetActionFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!vars->flags.bits.b1) {
            ScriptState *levelControl;
            frame->levelControlScript =
                SF.FindScriptStateByRef(vars->levelControl, "m09.m09_levelcontrol");
            levelControl = SF.GetAlienScriptState(frame->levelControlScript);
            if (levelControl == NULL) {
                return SC_TERMINATE;
            }
            if (!((const struct LevelControlVars *)levelControl->m_pScriptVariables)->flags.bits.b14) {
                vars->flags.bits.b0 = frame->inputFlags.b0;
                if (vars->flags.bits.b0) {
                    levelControl = SF.GetAlienScriptState(frame->levelControlScript);
                    if (levelControl == NULL) {
                        return SC_TERMINATE;
                    }
                    frame->checkFlags.b0 =
                        ((const struct LevelControlVars *)levelControl->m_pScriptVariables)->flags.bits.b9;
                    frame->checkFlags.b1 =
                        ((const struct LevelControlVars *)levelControl->m_pScriptVariables)->flags.bits.b11;
                    if (frame->checkFlags.b0 || frame->checkFlags.b1) {
                        REF self = pSS->m_rThis;
                        SF.SendCommand(self, MSG_actionshow, NULL, self);
                        if (__ob_rt_check_timeout(pSS, 2)) {
                            return 0.0f;
                        }
                    case 2:
                        break;
                    }
                }
            }
        }
        {
            REF self = pSS->m_rThis;
            SF.SendCommand(self, MSG_actionhide, NULL, self);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Blackwiddow_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Blackwiddow_UnpackStaticResources(ScriptState *pSS) {
}

f32 M09_M09_Blackwiddow_ReactToBodyFound(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M09_M09_Blackwiddow_ReactToBodyFound_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M09_M09_Blackwiddow_ReactToBodyFound_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Civilian_ReactToBodyFound_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Civilian_ReactToBodyFound_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (SF.GetAlienScriptState(vframe->finder) == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zactor__Isdead(pSS->m_rThis)) {
            pScriptVariables->bodyFound = 1;
        }
        ((Alllevels_Civilian_ReactToBodyFound_Frame *)pFrame->m_pNextVariables)->finder = vframe->finder;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToBodyFound_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_WeddingCeremonyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_WeddingCeremonyState_enter_Frame *frame;
    const volatile M09_M09_Blackwiddow_WeddingCeremonyState_enter_Frame *vframe;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Blackwiddow_WeddingCeremonyState_enter_Frame *)pFrame;
    vframe = (const volatile M09_M09_Blackwiddow_WeddingCeremonyState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        ScriptImports.Pathfollower__Setwaypointlist(vframe->controller, 1);
        pScriptVariables->idleState = &M09_M09_Blackwiddow_WeddingCeremonyState;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->refObject);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_WeddingCeremonyState_destroy(ScriptState *pSS) {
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

void M09_M09_Blackwiddow_WeddingCeremonyState_on_m09_ceremonyspeech(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m09_ceremonyspeech_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M09_M09_Blackwiddow_WeddingCeremonyState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->speechPhase = (s32) * (s32 *)&payload->step;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Blackwiddow_WeddingCeremonyState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Blackwiddow_WeddingCeremonyState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Blackwiddow_KissGroomState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Blackwiddow_WeddingCeremonyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_ceremonyspeech:
        M09_M09_Blackwiddow_WeddingCeremonyState_on_m09_ceremonyspeech(pSS, msg, pData);
        return;
    case MSG_m09_weddingover:
        M09_M09_Blackwiddow_WeddingCeremonyState_on_m09_weddingover(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M09_M09_Blackwiddow_AbortWedding_Frame M09_M09_Blackwiddow_AbortWedding;
} M09_M09_Blackwiddow_WeddingCeremonyState_run_Children;

f32 M09_M09_Blackwiddow_WeddingCeremonyState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BlackWidowVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, spot)];
        REF altarSpot;
        u8 pad_2C8[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, levelControl) - SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, savedResult)];
        REF levelControl;
        u8 pad_2F4[SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, standRelaxedAnim) - SC_MEMBER_OFFSET(M09_M09_Blackwiddow_Variables, animation)];
        anim weddingClip;
    };
    struct WeddingStateVars {
        s32 speechPhase;
    };
    struct WeddingRunFrame {
        LocalVarEntry header;
        volatile u8 waitCount;
        u8 pad_15[3];
        volatile s32 speech1Result;
        volatile s32 speech2Result;
        volatile f32 altarDist;
        SC_POINTER_TYPED_WORD(void *volatile) moveResult;
    };
    struct MoveToAltarArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct PlayAtArgs {
        LocalVarEntry header;
        s32 mode;
        f32 duration;
        anim clip;
        u8 pad_1E[2];
        uptr target;
    };
    struct PlaySpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    struct WaitIdleArgs {
        LocalVarEntry header;
        sptr mode;
    };
    typedef char check_bw_s10_layout[(sizeof(void *) != 4 || (sizeof(struct BlackWidowVars) == 0x2FC && sizeof(struct WeddingStateVars) == 0x4 && sizeof(struct WeddingRunFrame) == 0x28 && sizeof(struct MoveToAltarArgs) == 0x24 && sizeof(struct PlayAtArgs) == 0x24 && sizeof(struct PlaySpeechArgs) == 0x1C && sizeof(struct WaitIdleArgs) == 0x18)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Blackwiddow_WeddingCeremonyState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BlackWidowVars *vars = (const struct BlackWidowVars *)pSS->m_pScriptVariables;
    const M09_M09_Blackwiddow_WeddingCeremonyState_Variables *state = pSS->m_pStateVariables;
    struct WeddingRunFrame *frame = (struct WeddingRunFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->altarDist = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->altarSpot);
        if (100.0f < frame->altarDist) {
            volatile struct MoveToAltarArgs *moveArgs;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
            moveArgs = (volatile struct MoveToAltarArgs *)pFrame->m_pNextVariables;
            moveArgs->target = vars->altarSpot;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 3:
        switch (state->speechPhase) {
        case 2:
            ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M09/Dialogue/WeddingByPriest/M09_WBP_02BlackWidow";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            ((struct PlaySpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M09/Dialogue/WeddingByPriest/M09_WBP_04BlackWidow";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 5:
    case 7:
start_wait:
        frame->waitCount = 0;
    case 8:
    case 11:
wait_loop:
        if ((s8)frame->waitCount < 15) {
            ((struct WaitIdleArgs *)pFrame->m_pNextVariables)->mode = 0;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 12:
        __ob_rt_call(pSS, pFrame, 13, &M09_M09_Blackwiddow_AbortWedding_fc);
        return SC_CONTINUE;
    case 2: {
        struct MoveToAltarArgs *moveArgs = (struct MoveToAltarArgs *)pFrame->m_pNextVariables;
        volatile struct PlayAtArgs *playArgs = (volatile struct PlayAtArgs *)moveArgs;
        frame->moveResult = moveArgs->result;
        playArgs->clip = vars->weddingClip;
        playArgs->target = vars->altarSpot;
        playArgs->duration = -1.0f;
        playArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->speech1Result = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(vars->levelControl, MSG_m09_speechdone, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto start_wait;
    case 6:
        frame->speech2Result = ((const struct PlaySpeechArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(vars->levelControl, MSG_m09_speechdone, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto start_wait;
    case 9:
    case 10:
        frame->waitCount++;
        if (__ob_rt_check_timeout(pSS, 11)) {
            return 0.0f;
        }
        goto wait_loop;
    case 13:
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

void M09_M09_Blackwiddow_WeddingByHitmanState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Blackwiddow_WaitForFireworksState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Blackwiddow_WeddingByHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingover:
        M09_M09_Blackwiddow_WeddingByHitmanState_on_m09_weddingover(pSS, msg, pData);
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

f32 M09_M09_Blackwiddow_WeddingByHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return SC_SUSPEND;
    case 2:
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

typedef union {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
    M09_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M09_M09_Blackwiddow_WeddingState_enter_Children;

f32 M09_M09_Blackwiddow_WeddingState_enter(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_WeddingState_Variables *pStateVariables;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_WeddingState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_WeddingState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->speechPhase = 0;
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->weddingStarted = 1;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->lookAtEnabled = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame M09_M09_Blackwiddow_ToggleGreetAction;
    M09_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M09_M09_Blackwiddow_WeddingState_destroy_Children;

f32 M09_M09_Blackwiddow_WeddingState_destroy(ScriptState *pSS) {
    M09_M09_Blackwiddow_ToggleGreetAction_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_WeddingState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_WeddingState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M09_M09_Blackwiddow_ToggleGreetAction_Frame *)pFrame->m_pNextVariables;
        next->greetFlags = (u8)next->greetFlags | 1;
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Blackwiddow_ToggleGreetAction_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_WalkToWeddingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Blackwiddow_WalkToWeddingSpotState;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_WalkToWeddingSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Children;

f32 M09_M09_Blackwiddow_WalkToWeddingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_WalkToWeddingSpotState_run_Children);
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
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Blackwiddow_WaitAtWeddingSpotState;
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

f32 M09_M09_Blackwiddow_KissGroomState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Blackwiddow_KissGroomState_run_Children;

f32 M09_M09_Blackwiddow_KissGroomState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *next;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_KissGroomState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_KissGroomState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)next;
            vargs->clip = pScriptVariables->kissGroomAnim;
            vargs->spot = (sptr)pScriptVariables->spot;
        }
        *(volatile s32 *)&next->landing = 0;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)next)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Blackwiddow_WaitForFireworksState;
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

f32 M09_M09_Blackwiddow_WaitAtWeddingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Blackwiddow_WaitAtWeddingSpotState;
        SF.SendCommand(pScriptVariables->levelControl, MSG_m09_blackwiddowarrived, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Blackwiddow_WaitAtWeddingSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Blackwiddow_WaitAtWeddingSpotState_on_m09_weddingbegin(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Blackwiddow_WeddingCeremonyState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Blackwiddow_WaitAtWeddingSpotState_on_m09_weddingbeginbyhm(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Blackwiddow_WeddingByHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Blackwiddow_WaitAtWeddingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingbegin:
        M09_M09_Blackwiddow_WaitAtWeddingSpotState_on_m09_weddingbegin(pSS, MSG_m09_weddingbegin, pData);
        return;
    case MSG_m09_weddingbeginbyhm:
        M09_M09_Blackwiddow_WaitAtWeddingSpotState_on_m09_weddingbeginbyhm(pSS, MSG_m09_weddingbeginbyhm, pData);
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
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    M09_M09_Blackwiddow_AbortWedding_Frame M09_M09_Blackwiddow_AbortWedding;
} M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Children;

f32 M09_M09_Blackwiddow_WaitAtWeddingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Frame *frame;
    const volatile M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Frame *vframe;
    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *next;
    LocalVarEntry *child;
    M09_M09_Blackwiddow_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Blackwiddow_WaitAtWeddingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->loopIndex = 0;
    case 2:
    case 5:
loop_check:
        if ((s8)vframe->loopIndex < 0xF) {
            next = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
            next->clip = pScriptVariables->standRelaxedAnim;
            next->spot = (sptr)pScriptVariables->spot;
            next->landing = -1.0f;
            next->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
            return SC_CONTINUE;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M09_M09_Blackwiddow_AbortWedding_fc);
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
