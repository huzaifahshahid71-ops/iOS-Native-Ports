#include "openblood/decompiled.h"
#include "payloads.h"
#include "M09_M09_Crapganggroom.h"
#include "module-support.h"
#include "M09_M09_Civilian.h"


typedef struct {
    LocalVarEntry header;
    u32 levelControlScript;
} M09_M09_Crapganggroom_AbortWedding_Frame;
typedef char check_m09_m09_crapganggroom_abortwedding_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_AbortWedding_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 metakeyframenr;
    u16 metakeynrframenr;
    u16 metakeynrframenr2;
    u16 metakeynrframenr3;
} M09_M09_Crapganggroom_PlayShootSequence_Frame;
typedef char check_m09_m09_crapganggroom_playshootsequence_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_PlayShootSequence_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distancetoobject;
} M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame;
typedef char check_m09_m09_crapganggroom_setspeedfromdistancetotarget_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame) == 0x18) ? 1 : -1];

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
} M09_M09_Crapganggroom_ShowOffState_run_Frame;
typedef char check_m09_m09_crapganggroom_showoffstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_ShowOffState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 moanTimer;
    u8 unknown18[4];
    REF guardScript;
} M09_M09_Crapganggroom_UnconsciousState_run_Frame;
typedef char check_m09_m09_crapganggroom_unconsciousstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_UnconsciousState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 idlesDone;
    u8 unknown15[3];
    s32 speechResult;
    f32 distancetoobject;
    s32 approachResult;
} M09_M09_Crapganggroom_WeddingCeremonyState_run_Frame;
typedef char check_m09_m09_crapganggroom_weddingceremonystate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_WeddingCeremonyState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Frame;
typedef char check_m09_m09_crapganggroom_walktoweddingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 loopIndex;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Frame;
typedef char check_m09_m09_crapganggroom_waitatweddingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distancetoobject;
} M09_M09_Crapganggroom_SendPerceptionState_F187_Frame;
typedef char check_m09_m09_crapganggroom_sendperceptionstate_f187_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_SendPerceptionState_F187_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 lookupResult;
} M09_M09_Crapganggroom_EatItemState_run_Frame;
typedef char check_m09_m09_crapganggroom_eatitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_EatItemState_run_Frame) == 0x18) ? 1 : -1];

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
    u8 unknown16[2];
} M09_M09_Crapganggroom_WatchFireworksState_run_Frame;
typedef char check_m09_m09_crapganggroom_watchfireworksstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_WatchFireworksState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 loopIndex;
    u8 unknown16[2];
} M09_M09_Crapganggroom_WaitForFireworksState_run_Frame;
typedef char check_m09_m09_crapganggroom_waitforfireworksstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_WaitForFireworksState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Frame;
typedef char check_m09_m09_crapganggroom_walktoshowoffspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    f32 distancetoobject;
} M09_M09_Crapganggroom_CatchUpWithBrideState_run_Frame;
typedef char check_m09_m09_crapganggroom_catchupwithbridestate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_CatchUpWithBrideState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    s32 followResult;
} M09_M09_Crapganggroom_FollowBrideWalkingState_run_Frame;
typedef char check_m09_m09_crapganggroom_followbridewalkingstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_FollowBrideWalkingState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_ConsumeItem_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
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
extern u32 Alllevels_Basefunc_savedDamageCloseCombat;
extern u32 Alllevels_Basefunc_savedDamageCutThroat;
extern u32 Alllevels_Basefunc_savedDamageStrangleInElevator;
extern u32 Alllevels_Basefunc_savedDamageStrangulate;
extern u32 Alllevels_Basefunc_savedDamageUnarmed;
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach;

const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SetIdleStateAndChangeState_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_AbortWedding_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SendPerceptionState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_SendPerceptionState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_EatItemState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_EatItemState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SpectatorState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SpectatorState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WatchFireworksState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WatchFireworksState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_WatchFireworksState;
const STATECONTROLLER M09_M09_Crapganggroom_SpectatorState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitForFireworksState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitForFireworksState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_WaitForFireworksState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SendPerceptionState_F187_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_FollowBrideState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WalkToShowOffSpotState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_WalkToShowOffSpotState;
const STATECONTROLLER M09_M09_Crapganggroom_FollowBrideState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_CatchUpWithBrideState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_CatchUpWithBrideState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_FollowBrideWalkingState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_FollowBrideWalkingState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_FollowBrideWalkingState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_HolsterWeaponState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_HolsterWeaponState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShootState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShootState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShootState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_ShootState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShowOffState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShowOffState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShowOffState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_ShowOffState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_PlayShootSequence_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_root_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_root;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_UnconsciousState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_UnconsciousState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_UnconsciousState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_UnconsciousState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ReactToBodyFound_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingCeremonyState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingCeremonyState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingCeremonyState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_WeddingCeremonyState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingByHitmanState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_WeddingByHitmanState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WalkToWeddingSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WalkToWeddingSpotState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WalkToWeddingSpotState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_WalkToWeddingSpotState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_KissBrideState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_KissBrideState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_KissBrideState;
const STATECONTROLLER M09_M09_Crapganggroom_WeddingState;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitAtWeddingSpotState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitAtWeddingSpotState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_fc;
const STATECONTROLLER M09_M09_Crapganggroom_WaitAtWeddingSpotState;
f32 M09_M09_Crapganggroom_SetIdleStateAndChangeState(ScriptState *pSS);
f32 M09_M09_Crapganggroom_AbortWedding(ScriptState *pSS);
f32 M09_M09_Crapganggroom_SendPerceptionState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_root_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_EatItemState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_SpectatorState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_SpectatorState_destroy(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WatchFireworksState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WatchFireworksState_run(ScriptState *pSS);
void M09_M09_Crapganggroom_WatchFireworksState_on_m09_fireworksend(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_WatchFireworksState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Crapganggroom_WaitForFireworksState_enter(ScriptState *pSS);
void M09_M09_Crapganggroom_WaitForFireworksState_on_m09_fireworksbegin(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_WaitForFireworksState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Crapganggroom_WaitForFireworksState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_SendPerceptionState_F187(ScriptState *pSS);
f32 M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget(ScriptState *pSS);
f32 M09_M09_Crapganggroom_FollowBrideState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WalkToShowOffSpotState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_CatchUpWithBrideState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_FollowBrideWalkingState_destroy(ScriptState *pSS);
f32 M09_M09_Crapganggroom_FollowBrideWalkingState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_HolsterWeaponState_run(ScriptState *pSS);
void M09_M09_Crapganggroom_Imports(ScriptState *pSS);
void M09_M09_Crapganggroom_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_on_m09_abortwedding(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Crapganggroom_ShootState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_ShootState_destroy(ScriptState *pSS);
f32 M09_M09_Crapganggroom_ShootState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_ShowOffState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_ShowOffState_destroy(ScriptState *pSS);
f32 M09_M09_Crapganggroom_ShowOffState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_PlayShootSequence(ScriptState *pSS);
f32 M09_M09_Crapganggroom_root_run(ScriptState *pSS);
void M09_M09_Crapganggroom_StaticImports(ScriptState *pSS);
void M09_M09_Crapganggroom_Initialize(void);
void M09_M09_Crapganggroom_UnpackResources(ScriptState *pSS);
void M09_M09_Crapganggroom_UnpackStaticResources(ScriptState *pSS);
f32 M09_M09_Crapganggroom_UnconsciousState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_UnconsciousState_destroy(ScriptState *pSS);
void M09_M09_Crapganggroom_UnconsciousState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_on_revive(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_UnconsciousState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Crapganggroom_UnconsciousState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_ReactToBodyFound(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WeddingCeremonyState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WeddingCeremonyState_destroy(ScriptState *pSS);
void M09_M09_Crapganggroom_WeddingCeremonyState_on_m09_ceremonyspeech(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_WeddingCeremonyState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_WeddingCeremonyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Crapganggroom_WeddingCeremonyState_run(ScriptState *pSS);
void M09_M09_Crapganggroom_WeddingByHitmanState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_WeddingByHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Crapganggroom_WeddingByHitmanState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WeddingState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WeddingState_destroy(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WalkToWeddingSpotState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WalkToWeddingSpotState_destroy(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WalkToWeddingSpotState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_KissBrideState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_KissBrideState_run(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WaitAtWeddingSpotState_enter(ScriptState *pSS);
f32 M09_M09_Crapganggroom_WaitAtWeddingSpotState_destroy(ScriptState *pSS);
void M09_M09_Crapganggroom_WaitAtWeddingSpotState_on_m09_weddingbegin(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_WaitAtWeddingSpotState_on_m09_weddingbeginbyhm(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Crapganggroom_WaitAtWeddingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Crapganggroom_WaitAtWeddingSpotState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Crapganggroom_functions[] = {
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
    &M09_M09_Crapganggroom_ReactToBodyFound_fc,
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
    &M09_M09_Crapganggroom_AbortWedding_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3,
    VSlot_CopyActorToReference = 50,
    VSlot_RecoverFromUnconsciousness = 64,
    VSlot_OnKnockedUnconscious = 65
};
static const FUNCTIONCONTROLLER *const M09_M09_Crapganggroom_SendPerceptionState_functions[] = {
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
    &M09_M09_Crapganggroom_ReactToBodyFound_fc,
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
    &M09_M09_Crapganggroom_AbortWedding_fc,
    &M09_M09_Crapganggroom_SendPerceptionState_F187_fc,
};
static const STATECONTROLLER *const M09_M09_Crapganggroom_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &M09_M09_Crapganggroom_UnconsciousState,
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
    &M09_M09_Crapganggroom_WeddingState,
    &M09_M09_Civilian_DrinkState,
    &M09_M09_Civilian_DeclineDrinkState,
    &M09_M09_Civilian_WarnHitmanState,
    &M09_M09_Civilian_CoupleChatState,
    &M09_M09_Civilian_WalkToToiletState,
    &M09_M09_Crapganggroom_ShowOffState,
    &M09_M09_Crapganggroom_HolsterWeaponState,
    &M09_M09_Crapganggroom_FollowBrideState,
};
enum {
    VState_DeadState = 3
};
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *target;
} M09_M09_Crapganggroom_SetIdleStateAndChangeState_Frame;
typedef char check_m09_m09_crapganggroom_setidlestateandchangestate_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_SetIdleStateAndChangeState_Frame) == 0x18) ? 1 : -1];
static unsigned short M09_M09_Crapganggroom_SetIdleStateAndChangeState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M09_M09_Crapganggroom_SetIdleStateAndChangeState_Frame, target), SC_MEMBER_END(M09_M09_Crapganggroom_SetIdleStateAndChangeState_Frame, target), FIXUP_END };

const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SetIdleStateAndChangeState_fc = { M09_M09_Crapganggroom_SetIdleStateAndChangeState, sizeof(M09_M09_Crapganggroom_SetIdleStateAndChangeState_Frame), 0, M09_M09_Crapganggroom_SetIdleStateAndChangeState_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_AbortWedding_fc = { M09_M09_Crapganggroom_AbortWedding, sizeof(M09_M09_Crapganggroom_AbortWedding_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_AbortWedding_Frame, levelControlScript), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SendPerceptionState_run_fc = { M09_M09_Crapganggroom_SendPerceptionState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_root_enter_fc = { M09_M09_Crapganggroom_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_EatItemState_run_fc = { M09_M09_Crapganggroom_EatItemState_run, sizeof(M09_M09_Crapganggroom_EatItemState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_EatItemState_run_Frame, lookupResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SpectatorState_enter_fc = { M09_M09_Crapganggroom_SpectatorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SpectatorState_destroy_fc = { M09_M09_Crapganggroom_SpectatorState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WatchFireworksState_enter_fc = { M09_M09_Crapganggroom_WatchFireworksState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WatchFireworksState_run_fc = { M09_M09_Crapganggroom_WatchFireworksState_run, sizeof(M09_M09_Crapganggroom_WatchFireworksState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_WatchFireworksState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitForFireworksState_enter_fc = { M09_M09_Crapganggroom_WaitForFireworksState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitForFireworksState_run_fc = { M09_M09_Crapganggroom_WaitForFireworksState_run, sizeof(M09_M09_Crapganggroom_WaitForFireworksState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_WaitForFireworksState_run_Frame, unknown16), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SendPerceptionState_F187_fc = { M09_M09_Crapganggroom_SendPerceptionState_F187, sizeof(M09_M09_Crapganggroom_SendPerceptionState_F187_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_SendPerceptionState_F187_Frame, distancetoobject), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_fc = { M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget, sizeof(M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame, distancetoobject), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_FollowBrideState_enter_fc = { M09_M09_Crapganggroom_FollowBrideState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WalkToShowOffSpotState_run_fc = { M09_M09_Crapganggroom_WalkToShowOffSpotState_run, sizeof(M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_CatchUpWithBrideState_run_fc = { M09_M09_Crapganggroom_CatchUpWithBrideState_run, sizeof(M09_M09_Crapganggroom_CatchUpWithBrideState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_CatchUpWithBrideState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_FollowBrideWalkingState_destroy_fc = { M09_M09_Crapganggroom_FollowBrideWalkingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_FollowBrideWalkingState_run_fc = { M09_M09_Crapganggroom_FollowBrideWalkingState_run, sizeof(M09_M09_Crapganggroom_FollowBrideWalkingState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_FollowBrideWalkingState_run_Frame, turnFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_HolsterWeaponState_run_fc = { M09_M09_Crapganggroom_HolsterWeaponState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShootState_enter_fc = { M09_M09_Crapganggroom_ShootState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShootState_destroy_fc = { M09_M09_Crapganggroom_ShootState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShootState_run_fc = { M09_M09_Crapganggroom_ShootState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShowOffState_enter_fc = { M09_M09_Crapganggroom_ShowOffState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShowOffState_destroy_fc = { M09_M09_Crapganggroom_ShowOffState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ShowOffState_run_fc = { M09_M09_Crapganggroom_ShowOffState_run, sizeof(M09_M09_Crapganggroom_ShowOffState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_ShowOffState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_PlayShootSequence_fc = { M09_M09_Crapganggroom_PlayShootSequence, sizeof(M09_M09_Crapganggroom_PlayShootSequence_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_PlayShootSequence_Frame, metakeyframenr), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_root_run_fc = { M09_M09_Crapganggroom_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_UnconsciousState_enter_fc = { M09_M09_Crapganggroom_UnconsciousState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_UnconsciousState_destroy_fc = { M09_M09_Crapganggroom_UnconsciousState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_UnconsciousState_run_fc = { M09_M09_Crapganggroom_UnconsciousState_run, sizeof(M09_M09_Crapganggroom_UnconsciousState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_UnconsciousState_run_Frame, moanTimer), 0 };
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_REACTTOBODYFOUND_ARGUMENTS
    ZMSG message;
    u8 unknown1A[2];
    void *unknown1C;
    u8 sourceNotBride;
    u8 unknown21[3];
} M09_M09_Crapganggroom_ReactToBodyFound_Frame;
typedef char check_m09_m09_crapganggroom_reacttobodyfound_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_ReactToBodyFound_Frame) == 0x24) ? 1 : -1];
static unsigned short M09_M09_Crapganggroom_ReactToBodyFound_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Crapganggroom_ReactToBodyFound_Frame, message), SC_MEMBER_END(M09_M09_Crapganggroom_ReactToBodyFound_Frame, unknown1C), FIXUP_END };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_ReactToBodyFound_fc = { M09_M09_Crapganggroom_ReactToBodyFound, sizeof(M09_M09_Crapganggroom_ReactToBodyFound_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_ReactToBodyFound_Frame, message), M09_M09_Crapganggroom_ReactToBodyFound_fc_strings };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingCeremonyState_enter_fc = { M09_M09_Crapganggroom_WeddingCeremonyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingCeremonyState_destroy_fc = { M09_M09_Crapganggroom_WeddingCeremonyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingCeremonyState_run_fc = { M09_M09_Crapganggroom_WeddingCeremonyState_run, sizeof(M09_M09_Crapganggroom_WeddingCeremonyState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_WeddingCeremonyState_run_Frame, idlesDone), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingByHitmanState_run_fc = { M09_M09_Crapganggroom_WeddingByHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingState_enter_fc = { M09_M09_Crapganggroom_WeddingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WeddingState_destroy_fc = { M09_M09_Crapganggroom_WeddingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WalkToWeddingSpotState_enter_fc = { M09_M09_Crapganggroom_WalkToWeddingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WalkToWeddingSpotState_destroy_fc = { M09_M09_Crapganggroom_WalkToWeddingSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WalkToWeddingSpotState_run_fc = { M09_M09_Crapganggroom_WalkToWeddingSpotState_run, sizeof(M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_KissBrideState_enter_fc = { M09_M09_Crapganggroom_KissBrideState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_KissBrideState_run_fc = { M09_M09_Crapganggroom_KissBrideState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitAtWeddingSpotState_enter_fc = { M09_M09_Crapganggroom_WaitAtWeddingSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitAtWeddingSpotState_destroy_fc = { M09_M09_Crapganggroom_WaitAtWeddingSpotState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_fc = { M09_M09_Crapganggroom_WaitAtWeddingSpotState_run, sizeof(M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Frame), SC_LOCALS_SIZE(M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Frame, unknown17), 0 };
const STATECONTROLLER M09_M09_Crapganggroom_root = { &M09_M09_Crapganggroom_root_run_fc, &M09_M09_Crapganggroom_root_enter_fc, 0, 0, M09_M09_Crapganggroom_functions, 1, 7, &M09_M09_Civilian_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_SendPerceptionState = { &M09_M09_Crapganggroom_SendPerceptionState_run_fc, 0, 0, 0, M09_M09_Crapganggroom_SendPerceptionState_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_EatItemState = { &M09_M09_Crapganggroom_EatItemState_run_fc, 0, 0, 0, M09_M09_Crapganggroom_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_WatchFireworksState = { &M09_M09_Crapganggroom_WatchFireworksState_run_fc, &M09_M09_Crapganggroom_WatchFireworksState_enter_fc, 0, M09_M09_Crapganggroom_WatchFireworksState_messages, M09_M09_Crapganggroom_functions, 3, 7, &M09_M09_Crapganggroom_SpectatorState, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_SpectatorState = { &SuspendState_run_fc, &M09_M09_Crapganggroom_SpectatorState_enter_fc, &M09_M09_Crapganggroom_SpectatorState_destroy_fc, M09_M09_Crapganggroom_WatchFireworksState_messages, M09_M09_Crapganggroom_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_WaitForFireworksState = { &M09_M09_Crapganggroom_WaitForFireworksState_run_fc, &M09_M09_Crapganggroom_WaitForFireworksState_enter_fc, 0, M09_M09_Crapganggroom_WaitForFireworksState_messages, M09_M09_Crapganggroom_functions, 3, 7, &M09_M09_Crapganggroom_SpectatorState, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_WalkToShowOffSpotState = { &M09_M09_Crapganggroom_WalkToShowOffSpotState_run_fc, 0, 0, 0, M09_M09_Crapganggroom_SendPerceptionState_functions, 3, 7, &M09_M09_Crapganggroom_FollowBrideState, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_FollowBrideState = { &SuspendState_run_fc, &M09_M09_Crapganggroom_FollowBrideState_enter_fc, 0, 0, M09_M09_Crapganggroom_SendPerceptionState_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_CatchUpWithBrideState = { &M09_M09_Crapganggroom_CatchUpWithBrideState_run_fc, 0, 0, 0, M09_M09_Crapganggroom_SendPerceptionState_functions, 3, 7, &M09_M09_Crapganggroom_FollowBrideState, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_FollowBrideWalkingState = { &M09_M09_Crapganggroom_FollowBrideWalkingState_run_fc, 0, &M09_M09_Crapganggroom_FollowBrideWalkingState_destroy_fc, 0, M09_M09_Crapganggroom_SendPerceptionState_functions, 3, 7, &M09_M09_Crapganggroom_FollowBrideState, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_HolsterWeaponState = { &M09_M09_Crapganggroom_HolsterWeaponState_run_fc, 0, 0, 0, M09_M09_Crapganggroom_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_ShootState = { &M09_M09_Crapganggroom_ShootState_run_fc, &M09_M09_Crapganggroom_ShootState_enter_fc, &M09_M09_Crapganggroom_ShootState_destroy_fc, 0, M09_M09_Crapganggroom_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_ShowOffState = { &M09_M09_Crapganggroom_ShowOffState_run_fc, &M09_M09_Crapganggroom_ShowOffState_enter_fc, &M09_M09_Crapganggroom_ShowOffState_destroy_fc, 0, M09_M09_Crapganggroom_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_UnconsciousState = { &M09_M09_Crapganggroom_UnconsciousState_run_fc, &M09_M09_Crapganggroom_UnconsciousState_enter_fc, &M09_M09_Crapganggroom_UnconsciousState_destroy_fc, M09_M09_Crapganggroom_UnconsciousState_messages, M09_M09_Crapganggroom_SendPerceptionState_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
typedef struct {
    u8 speechLine;
    u8 unknown1[3];
    ZSC_EVENT unknown4;
    u8 unknownC[48];
} M09_M09_Crapganggroom_WeddingCeremonyState_Variables;
typedef char check_m09_m09_crapganggroom_weddingceremonystate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_WeddingCeremonyState_Variables) == 0x3c) ? 1 : -1];
static unsigned short M09_M09_Crapganggroom_WeddingCeremonyState_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M09_M09_Crapganggroom_WeddingCeremonyState_Variables, unknown4), SC_MEMBER_END(M09_M09_Crapganggroom_WeddingCeremonyState_Variables, unknown4.pData), FIXUP_END };
const STATECONTROLLER M09_M09_Crapganggroom_WeddingCeremonyState = { &M09_M09_Crapganggroom_WeddingCeremonyState_run_fc, &M09_M09_Crapganggroom_WeddingCeremonyState_enter_fc, &M09_M09_Crapganggroom_WeddingCeremonyState_destroy_fc, M09_M09_Crapganggroom_WeddingCeremonyState_messages, M09_M09_Crapganggroom_functions, 3, 7, &M09_M09_Crapganggroom_WeddingState, M09_M09_Crapganggroom_WeddingCeremonyState_strings };
const STATECONTROLLER M09_M09_Crapganggroom_WeddingByHitmanState = { &M09_M09_Crapganggroom_WeddingByHitmanState_run_fc, 0, 0, M09_M09_Crapganggroom_WeddingByHitmanState_messages, M09_M09_Crapganggroom_functions, 3, 7, &M09_M09_Crapganggroom_WeddingState, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_WalkToWeddingSpotState = { &M09_M09_Crapganggroom_WalkToWeddingSpotState_run_fc, &M09_M09_Crapganggroom_WalkToWeddingSpotState_enter_fc, &M09_M09_Crapganggroom_WalkToWeddingSpotState_destroy_fc, 0, M09_M09_Crapganggroom_functions, 3, 7, &M09_M09_Crapganggroom_WeddingState, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_KissBrideState = { &M09_M09_Crapganggroom_KissBrideState_run_fc, &M09_M09_Crapganggroom_KissBrideState_enter_fc, 0, 0, M09_M09_Crapganggroom_functions, 3, 7, &M09_M09_Crapganggroom_WeddingState, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_WeddingState = { &SuspendState_run_fc, &M09_M09_Crapganggroom_WeddingState_enter_fc, &M09_M09_Crapganggroom_WeddingState_destroy_fc, 0, M09_M09_Crapganggroom_functions, 2, 7, &M09_M09_Crapganggroom_root, 0 };
const STATECONTROLLER M09_M09_Crapganggroom_WaitAtWeddingSpotState = { &M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_fc, &M09_M09_Crapganggroom_WaitAtWeddingSpotState_enter_fc, &M09_M09_Crapganggroom_WaitAtWeddingSpotState_destroy_fc, M09_M09_Crapganggroom_WaitAtWeddingSpotState_messages, M09_M09_Crapganggroom_functions, 3, 7, &M09_M09_Crapganggroom_WeddingState, 0 };
static const SCRIPTIMPORT M09_M09_Crapganggroom_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M09_M09_Crapganggroom_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 shotInterval;
    u8 unknown4[56];
} M09_M09_Crapganggroom_ShootState_Variables;
typedef char check_m09_m09_crapganggroom_shootstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_ShootState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 revived : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF guardRef;
    u8 unknown8[52];
} M09_M09_Crapganggroom_UnconsciousState_Variables;
typedef char check_m09_m09_crapganggroom_unconsciousstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_UnconsciousState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    s8 speechLine;
    u8 unknown1[59];
} M09_M09_Crapganggroom_WeddingState_Variables;
typedef char check_m09_m09_crapganggroom_weddingstate_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Crapganggroom_WeddingState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M09_M09_Crapganggroom_ShootState_Variables shootState;
    M09_M09_Crapganggroom_UnconsciousState_Variables unconsciousState;
    M09_M09_Crapganggroom_WeddingCeremonyState_Variables weddingCeremonyState;
    M09_M09_Crapganggroom_WeddingState_Variables weddingState;
    M09_M09_Civilian_StateVariables inherited;
} M09_M09_Crapganggroom_StateVariables;

const SCRIPTCREATOR __ob_script_M09_M09_Crapganggroom = {
    "M09_M09_Crapganggroom",
    sizeof(M09_M09_Crapganggroom_Variables),
    sizeof(M09_M09_Crapganggroom_StateVariables),
    &M09_M09_Crapganggroom_root,
    &__ob_script_M09_M09_Civilian,
    M09_M09_Crapganggroom_virtual_states,
    M09_M09_Crapganggroom_ProcessMessage,
    M09_M09_Crapganggroom_Initialize,
    M09_M09_Crapganggroom_statics,
    M09_M09_Crapganggroom_Imports,
    M09_M09_Crapganggroom_StaticImports,
    M09_M09_Crapganggroom_UnpackResources,
    M09_M09_Crapganggroom_UnpackStaticResources,
    M09_M09_Crapganggroom_properties
};



f32 M09_M09_Crapganggroom_SetIdleStateAndChangeState(ScriptState *pSS) {
    enum { ChangeStateSlot = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Crapganggroom_SetIdleStateAndChangeState_Frame *frame = (M09_M09_Crapganggroom_SetIdleStateAndChangeState_Frame *)pFrame;
    M09_M09_Crapganggroom_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u32 size = SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot)->m_lInputSize;
        if (size != 0) {
            LocalVarEntry *nextFrame = SF.Alloc(size);
            pFrame->m_pNextVariables = nextFrame;
            if (nextFrame == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = size;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        variables->idleState = frame->target;
        if ((variables->perception.level) < 4U) {
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot));
            return SC_CONTINUE;
        }
    case 2:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_AbortWedding(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_AbortWedding_Frame *frame;
    const volatile M09_M09_Crapganggroom_AbortWedding_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(LocalVarEntry);
    u32 inputSize;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_AbortWedding_Frame *)pFrame;
    vframe = (const volatile M09_M09_Crapganggroom_AbortWedding_Frame *)pFrame;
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
        frame->levelControlScript = SF.FindScriptStateByRef(pScriptVariables->levelControl, "m09.m09_levelcontrol");
        SF.SendCommand(pScriptVariables->bride, MSG_m09_abortwedding, NULL, pSS->m_rThis);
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
        return 0.0f;
    case 4:
        pScriptVariables->idleState = &M09_M09_Crapganggroom_FollowBrideWalkingState;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_SendPerceptionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    ScriptSendPerceptionFrame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptSendPerceptionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptSendPerceptionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
    case 2:
        next = (ScriptSendPerceptionFrame *)pFrame->m_pNextVariables;
        *(volatile s32 *)&next->type = ePerceptionType_Sound_Explosion;
        *(volatile s32 *)&next->level = eInterestlevel_Suspicious;
        *(volatile s32 *)&next->obj = 0;
        *(volatile s32 *)&next->info = ePerceptionInfo_NONE;
        __ob_rt_call(pSS, pFrame, 3, &SendPerception_fc);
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

f32 M09_M09_Crapganggroom_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->weddingBellHandled = 0;
        pScriptVariables->sourceNotBride = 0;
        pScriptVariables->lickFingerAnimation = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/LickFinger");
        pScriptVariables->playPianoAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PlayPiano");
        pScriptVariables->relaxedClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/Stand_Relaxed");
        pScriptVariables->kissBrideAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_Bride");
        pScriptVariables->startAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Start");
        pScriptVariables->stopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Piss/Stop");
        pScriptVariables->shootIntoAirAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shoot_Into_Air");
        pScriptVariables->levelControl = 0;
        pScriptVariables->shootStarted = 0;
        pScriptVariables->unknown2D0 = 0;
        pScriptVariables->levelControl = ScriptImports.Silevelcontrol__Getlevelcontrol();
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
} M09_M09_Crapganggroom_EatItemState_run_Children;

f32 M09_M09_Crapganggroom_EatItemState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 lookupResult;
        u8 useImportArgument : 1;
        uptr importArgument;
        const FUNCTIONCONTROLLER *fallback;
    } GroomLookupArguments;
    typedef char CheckLookupArgumentsLayout[(sizeof(void *) != 4 ||
                                                ((SC_MEMBER_OFFSET(GroomLookupArguments, lookupResult)) == 0x14 &&
                                                    (SC_MEMBER_OFFSET(GroomLookupArguments, importArgument)) == 0x1C &&
                                                    (SC_MEMBER_OFFSET(GroomLookupArguments, fallback)) == 0x20))
            ? 1
            : -1];
    typedef struct {
        u8 unknownBeforeEatingAnimation[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, eatDrinkAnim)];
        u16 eatingAnimation;
        u8 unknownBeforeLookupInput[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, importedRef2DC) - SC_MEMBER_END(M09_M09_Crapganggroom_Variables, eatDrinkAnim)];
        ScriptArgumentWord lookupInput;
        u8 unknownBeforeItem[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, item2) - SC_MEMBER_END(M09_M09_Crapganggroom_Variables, importedRef2DC)];
        REF item;
        u8 unknownBeforeLickFingerAnimation[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, lickFingerAnimation) - SC_MEMBER_END(M09_M09_Crapganggroom_Variables, item2)];
        u16 lickFingerAnimation;
    } GroomEatingVariables;
    typedef char CheckEatingVariablesLayout[(sizeof(void *) != 4 || ((SC_MEMBER_OFFSET(GroomEatingVariables, eatingAnimation)) == 0x208 && (SC_MEMBER_OFFSET(GroomEatingVariables, lookupInput)) == 0x2DC && (SC_MEMBER_OFFSET(GroomEatingVariables, item)) == 0x2EC && (SC_MEMBER_OFFSET(GroomEatingVariables, lickFingerAnimation)) == 0x2FA)) ? 1 : -1];
    enum { ChangeStateSlot = 3,
        EatingCallFrameSize = sizeof(M09_M09_Crapganggroom_EatItemState_run_Children) };
    LocalVarEntry *pFrame;
    GroomEatingVariables *variables;
    u16 frameSize = EatingCallFrameSize;
    u16 stateChangeSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextFrame;

        stateChangeSize = SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot)->m_lInputSize;
        if (frameSize < stateChangeSize) {
            frameSize = stateChangeSize;
        }
        nextFrame = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile GroomLookupArguments *lookup = (volatile GroomLookupArguments *)pFrame->m_pNextVariables;
        lookup->importArgument = *(const u32 *)&variables->lookupInput;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)lookup;
            vargs->followUp = NULL;
            vargs->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        M09_M09_Crapganggroom_EatItemState_run_Frame *caller = (M09_M09_Crapganggroom_EatItemState_run_Frame *)pFrame;
        GroomLookupArguments *lookup = (GroomLookupArguments *)pFrame->m_pNextVariables;
        volatile Alllevels_Human_ConsumeItem_Frame *eating = (volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables;
        REF item = variables->item;
        s32 lookupResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)lookup)->result;
        u16 clip = variables->lickFingerAnimation;

        caller->lookupResult = lookupResult;
        variables->eatingAnimation = clip;
        eating->itemArg = item;
        eating->biteLimit = 1;
        eating->biteDelay = 0;
        eating->checkInfection = 1;
        ((volatile Alllevels_Human_ConsumeItem_Frame *)pFrame->m_pNextVariables)->clearAnim = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_ConsumeItem_fc);
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot));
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

f32 M09_M09_Crapganggroom_SpectatorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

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

f32 M09_M09_Crapganggroom_SpectatorState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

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

f32 M09_M09_Crapganggroom_WatchFireworksState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Crapganggroom_WatchFireworksState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Crapganggroom_WatchFireworksState_run_Children;

f32 M09_M09_Crapganggroom_WatchFireworksState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GroomVars {
        u8 pad_000[0x2E0];
        REF fireworkTarget;
    };
    struct WatchFireworksFrame {
        LocalVarEntry header;
        volatile FlagBits8 lookFlags;
        volatile u8 watchCount;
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
    typedef char check_cgg_s4_layout[(sizeof(void *) != 4 || (sizeof(struct GroomVars) == 0x2E4 && sizeof(struct WatchFireworksFrame) == 0x18 && sizeof(struct LookAtArgs) == 0x20 && sizeof(struct PlayAnimArgs) == 0x1C && sizeof(struct WaitIdleArgs) == 0x18)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Crapganggroom_WatchFireworksState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M09_M09_Crapganggroom_Variables *vars = pSS->m_pScriptVariables;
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
        animArgs->clip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        ((volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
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
    case 5:
        frame->lookFlags.b1 = ((const struct LookAtArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, vars->fireworkTarget);
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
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

void M09_M09_Crapganggroom_WatchFireworksState_on_m09_fireworksend(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    pScriptVariables->idleState = &M09_M09_Crapganggroom_FollowBrideWalkingState;
    __ob_rt_call(pSS, frame, 0xB, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Crapganggroom_WatchFireworksState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_fireworksend:
        M09_M09_Crapganggroom_WatchFireworksState_on_m09_fireworksend(pSS, msg, pData);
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

f32 M09_M09_Crapganggroom_WaitForFireworksState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Crapganggroom_WaitForFireworksState;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Crapganggroom_WaitForFireworksState_on_m09_fireworksbegin(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Crapganggroom_WatchFireworksState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Crapganggroom_WaitForFireworksState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_fireworksbegin:
        M09_M09_Crapganggroom_WaitForFireworksState_on_m09_fireworksbegin(pSS, msg, pData);
        return;
    }
    M09_M09_Crapganggroom_WatchFireworksState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M09_M09_Crapganggroom_WaitForFireworksState_run_Children;

f32 M09_M09_Crapganggroom_WaitForFireworksState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_WaitForFireworksState_run_Frame *frame;
    volatile M09_M09_Crapganggroom_WaitForFireworksState_run_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_WaitForFireworksState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Crapganggroom_WaitForFireworksState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Crapganggroom_WaitForFireworksState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Crapganggroom_WaitForFireworksState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->loopIndex = 0;
    case 2:
    case 6:
loop_check:
        if ((s8)vframe->loopIndex < 0xA) {
            ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->fireworkTarget);
            ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->fireworkTarget;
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

f32 M09_M09_Crapganggroom_SendPerceptionState_F187(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_SendPerceptionState_F187_Frame *frame;
    const volatile M09_M09_Crapganggroom_SendPerceptionState_F187_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_SendPerceptionState_F187_Frame *)pFrame;
    vframe = (const volatile M09_M09_Crapganggroom_SendPerceptionState_F187_Frame *)pFrame;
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
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, (REF)pScriptVariables->state7NextState);
        if (vframe->distancetoobject < 500.0f) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Crapganggroom_WalkToShowOffSpotState;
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

f32 M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame *frame;
    const volatile M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame *)pFrame;
    vframe = (const volatile M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame *)pFrame;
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
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->bride);
        if (vframe->distancetoobject < 200.0f) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Crapganggroom_CatchUpWithBrideState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (vframe->distancetoobject < 400.0f) {
            ScriptImports.Zactor__Setmovespeedmultiplier(pSS->m_rThis, 0.75f);
        case 2:
wait_retry:
            pFrame->m_lFunctionIndex = 3;
            return 1.0f;
        }
        ScriptImports.Zactor__Setmovespeedmultiplier(pSS->m_rThis, 1.0f);
        goto wait_retry;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_FollowBrideState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Crapganggroom_FollowBrideWalkingState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Children;

f32 M09_M09_Crapganggroom_WalkToShowOffSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Crapganggroom_WalkToShowOffSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state7NextState;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Crapganggroom_ShowOffState;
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M09_M09_Crapganggroom_SendPerceptionState_F187_Frame M09_M09_Crapganggroom_SendPerceptionState_F187;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Crapganggroom_CatchUpWithBrideState_run_Children;

f32 M09_M09_Crapganggroom_CatchUpWithBrideState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_CatchUpWithBrideState_run_Frame *frame;
    volatile M09_M09_Crapganggroom_CatchUpWithBrideState_run_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_CatchUpWithBrideState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Crapganggroom_CatchUpWithBrideState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Crapganggroom_CatchUpWithBrideState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Crapganggroom_CatchUpWithBrideState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Crapganggroom_SendPerceptionState_F187_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->bride;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnFlags = (vframe->turnFlags & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 9:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, pScriptVariables->bride);
        if (200.0f <= vframe->distancetoobject) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Crapganggroom_FollowBrideWalkingState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 0.2f;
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

f32 M09_M09_Crapganggroom_FollowBrideWalkingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setmovespeedmultiplier(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_Frame M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget;
} M09_M09_Crapganggroom_FollowBrideWalkingState_run_Children;

f32 M09_M09_Crapganggroom_FollowBrideWalkingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_FollowBrideWalkingState_run_Frame *frame;
    volatile M09_M09_Crapganggroom_FollowBrideWalkingState_run_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_FollowBrideWalkingState_run_Frame *)pFrame;
    vframe = (volatile M09_M09_Crapganggroom_FollowBrideWalkingState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Crapganggroom_FollowBrideWalkingState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Crapganggroom_FollowBrideWalkingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->target = pScriptVariables->bride;
        ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->stopDistance = -50.0f;
        ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->followUp = &M09_M09_Crapganggroom_SetSpeedFromDistanceToTarget_fc;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
        return SC_CONTINUE;
    case 2:
        frame->followResult = ((Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->bride;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        vframe->turnFlags = (frame->turnFlags & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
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

f32 M09_M09_Crapganggroom_HolsterWeaponState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 waitForHolster : 1;
    } HolsterArguments;
    typedef char CheckHolsterArgumentsLayout[(sizeof(void *) != 4 ||
                                                 sizeof(HolsterArguments) == 0x18)
            ? 1
            : -1];
    enum { ChangeStateSlot = 3 };
    u16 frameSize = sizeof(HolsterArguments);
    u16 stateChangeSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Crapganggroom_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextFrame;

        stateChangeSize = SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot)->m_lInputSize;
        if (frameSize < stateChangeSize) {
            frameSize = stateChangeSize;
        }
        nextFrame = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Human_HolsterWeapon_Frame *holster = (volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
        holster->flag = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    }
    case 2:
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, ChangeStateSlot));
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

void M09_M09_Crapganggroom_Imports(ScriptState *pSS) {
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->refObject, sizeof(pScriptVariables->refObject));
    SF.Input(&pScriptVariables->importedRef2F0, sizeof(pScriptVariables->importedRef2F0));
    SF.Input(&pScriptVariables->standSpot, sizeof(pScriptVariables->standSpot));
    SF.Input(&pScriptVariables->bride, sizeof(pScriptVariables->bride));
    SF.Input(&pScriptVariables->item2, sizeof(pScriptVariables->item2));
    SF.Input(&pScriptVariables->state7NextState, sizeof(pScriptVariables->state7NextState));
    SF.Input(&pScriptVariables->importedRef2DC, sizeof(pScriptVariables->importedRef2DC));
    SF.Input(&pScriptVariables->fireworkTarget, sizeof(pScriptVariables->fireworkTarget));
}

void M09_M09_Crapganggroom_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
    SF.SendCommand(pScriptVariables->levelControl, MSG_m09_weddingbegin, NULL, pSS->m_rThis);
}

void M09_M09_Crapganggroom_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    SF.SendCommand(pScriptVariables->levelControl, MSG_m09_weddingover, NULL, pSS->m_rThis);
}

void M09_M09_Crapganggroom_on_m09_abortwedding(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    pScriptVariables->idleState = &M09_M09_Crapganggroom_FollowBrideWalkingState;
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        __ob_rt_call(pSS, frame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    }
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M09_M09_Crapganggroom_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *target;
    } GroomStateRequest;
    typedef char CheckStateRequestLayout[(sizeof(void *) != 4 ||
                                             sizeof(GroomStateRequest) == 0x18)
            ? 1
            : -1];
    typedef struct {
        u8 unknownBeforeWeddingFlags[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, groomFlags)];
        struct {
            u8 : 2;
            u8 weddingBellHandled : 1;
        } __attribute__((aligned(4))) weddingFlags;
    } GroomWeddingVariables;
    typedef char CheckWeddingFlagsLayout[(sizeof(void *) != 4 || ((SC_MEMBER_OFFSET(GroomWeddingVariables, weddingFlags)) == 0x2CC && sizeof(GroomWeddingVariables) == 0x2D0)) ? 1 : -1];
    GroomWeddingVariables *variables = pSS->m_pScriptVariables;
    GroomStateRequest *request = SF.Alloc(sizeof(*request));

    if (request == NULL) {
        ZDebugBreak();
    }
    if (!variables->weddingFlags.weddingBellHandled) {
        variables->weddingFlags.weddingBellHandled = 1;
        ((M09_M09_Crapganggroom_SetIdleStateAndChangeState_Frame *)request)->target = &M09_M09_Crapganggroom_WalkToWeddingSpotState;
        __ob_rt_call(pSS, &request->header, 8, &M09_M09_Crapganggroom_SetIdleStateAndChangeState_fc);
    }
    SF.Free(request);
}

void M09_M09_Crapganggroom_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->type == ePerceptionType_Sound_Explosion) {
        typedef struct {
            LocalVarEntry header;
            const STATECONTROLLER **enterStates;
            u16 enterCount;
            u16 exitCount;
            const STATECONTROLLER *nextState;
        } StateArguments;
        StateArguments *arguments = (StateArguments *)frame;
        arguments->nextState = &M09_M09_Crapganggroom_SendPerceptionState;
        __ob_rt_call_state(pSS, frame, 9, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            void (*process)(ScriptState *, u16, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = creator->m_pParentCreator;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M09_M09_Crapganggroom_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        s32 waypoint;
        s32 status;
    } WaypointNotice;
    const WaypointNotice *notice = pData;
    ScriptStateTransitionFrame *frame = SF.Alloc(sizeof(*frame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (notice->status == 0) {
        frame->target = &M09_M09_Crapganggroom_EatItemState;
        __ob_rt_call_state(pSS, &frame->header, 5, &__ob_rt_change_state);
    } else if (notice->status == 1) {
        frame->target = &M09_M09_Crapganggroom_ShowOffState;
        __ob_rt_call_state(pSS, &frame->header, 6, &__ob_rt_change_state);
    } else if (notice->status == 2) {
        frame->target = &M09_M09_Crapganggroom_ShootState;
        __ob_rt_call_state(pSS, &frame->header, 7, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M09_M09_Crapganggroom_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M09_M09_Crapganggroom_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M09_M09_Crapganggroom_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_perception:
        M09_M09_Crapganggroom_on_perception(pSS, msg, pData);
        return;
    case MSG_m09_abortwedding:
        M09_M09_Crapganggroom_on_m09_abortwedding(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M09_M09_Crapganggroom_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_m09_weddingbell:
        M09_M09_Crapganggroom_on_m09_weddingbell(pSS, msg, pData);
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

f32 M09_M09_Crapganggroom_ShootState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_ShootState_Variables *pStateVariables;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        M09_M09_Crapganggroom_Variables *shooter = pScriptVariables;
        M09_M09_Crapganggroom_ShootState_Variables *state = pStateVariables;
        state->shotInterval = 0.0f;
        pScriptVariables->shootStarted = 1;
        state->shotInterval = shooter->fireInterval;
        shooter->fireInterval = 0.0f;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_ShootState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;
    M09_M09_Crapganggroom_ShootState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->shootStarted = 0;
        pScriptVariables->fireInterval = pStateVariables->shotInterval;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    M09_M09_Crapganggroom_PlayShootSequence_Frame M09_M09_Crapganggroom_PlayShootSequence;
} M09_M09_Crapganggroom_ShootState_run_Children;

f32 M09_M09_Crapganggroom_ShootState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    volatile Alllevels_Human_DrawWeapon_Frame *next;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Crapganggroom_ShootState_run_Children);
    u16 inputSize;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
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
        next = (volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables;
        next->waitForLinkAction = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M09_M09_Crapganggroom_HolsterWeaponState;
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Crapganggroom_PlayShootSequence_fc);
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

f32 M09_M09_Crapganggroom_ShowOffState_enter(ScriptState *pSS) {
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

f32 M09_M09_Crapganggroom_ShowOffState_destroy(ScriptState *pSS) {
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
} M09_M09_Crapganggroom_ShowOffState_run_Children;

f32 M09_M09_Crapganggroom_ShowOffState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GroomVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, unknown2D0)];
        s32 speechIndex;
        u8 pad_2D4[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, state7NextState) - SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, standSpot)];
        REF showOffTarget;
        u8 pad_2E8[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, playPianoAnim) - SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, refObject)];
        anim showOffClip;
    };
    struct ShowOffFrame {
        LocalVarEntry header;
        volatile FlagBits8 lookFlags;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        FlagBits8 result;
        FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        REF target;
    };
    struct PlayAtArgs {
        LocalVarEntry header;
        s32 mode;
        f32 duration;
        anim clip;
        u8 pad_1E[2];
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_cgg_s12_layout[(sizeof(void *) != 4 || (sizeof(struct GroomVars) == 0x304 && sizeof(struct ShowOffFrame) == 0x18 && sizeof(struct LookAtArgs) == 0x20 && sizeof(struct PlayAtArgs) == 0x24 && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Crapganggroom_ShowOffState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct GroomVars *vars = (struct GroomVars *)pSS->m_pScriptVariables;
    struct ShowOffFrame *frame = (struct ShowOffFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 fnSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < fnSize) {
            frameSize = fnSize;
        }
        fnSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        if (frameSize < fnSize) {
            frameSize = fnSize;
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
        volatile struct LookAtArgs *lookArgs = (volatile struct LookAtArgs *)pFrame->m_pNextVariables;
        lookArgs->target = vars->showOffTarget;
        lookArgs->flags.b0 = 0;
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct PlayAtArgs *playArgs;
        frame->lookFlags.b0 = ((const struct LookAtArgs *)pFrame->m_pNextVariables)->result.b0;
        switch (vars->speechIndex) {
        case 0:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/GroomShowingOff/M09_GSO_01CrabGangGroom");
            break;
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/GroomShowingOff/M09_GSO_02CrabGangGroom");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/GroomShowingOff/M09_GSO_03CrabGangGroom");
            break;
        }
        vars->speechIndex++;
        if (vars->speechIndex == 3) {
            vars->speechIndex = 0;
        }
        playArgs = (volatile struct PlayAtArgs *)pFrame->m_pNextVariables;
        playArgs->clip = vars->showOffClip;
        playArgs->target = vars->showOffTarget;
        playArgs->duration = 10.0f;
        playArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->showOffClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_FireWeaponWithPrecision_Frame Alllevels_Human_FireWeaponWithPrecision;
} M09_M09_Crapganggroom_PlayShootSequence_Children;

f32 M09_M09_Crapganggroom_PlayShootSequence(ScriptState *pSS) {
    struct GroomVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, shootIntoAirAnim)];
        anim shootClip;
    };
    struct ShootSequenceFrame {
        LocalVarEntry header;
        volatile u16 shotFrames[4];
    };
    struct PlaySegmentArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    struct FireShotArgs {
        LocalVarEntry header;
        s32 shotCount;
        f32 spread;
    };
    typedef char check_cgg_shoot_layout[(sizeof(void *) != 4 || (sizeof(struct GroomVars) == 0x304 && sizeof(struct ShootSequenceFrame) == 0x1C && sizeof(struct PlaySegmentArgs) == 0x28 && sizeof(struct FireShotArgs) == 0x1C)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M09_M09_Crapganggroom_PlayShootSequence_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct GroomVars *vars = (const struct GroomVars *)pSS->m_pScriptVariables;
    struct ShootSequenceFrame *frame = (struct ShootSequenceFrame *)pFrame;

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
        volatile struct PlaySegmentArgs *seg;
        frame->shotFrames[0] = (u16)ScriptImports.Zlink__Getmetakeyframenr(
            pSS->m_rThis, vars->shootClip, eMeta_SHOOT_START);
        frame->shotFrames[1] = (u16)ScriptImports.Zlink__Getmetakeynrframenr(
            pSS->m_rThis, vars->shootClip, eMeta_SHOOT_START, 1);
        frame->shotFrames[2] = (u16)ScriptImports.Zlink__Getmetakeynrframenr(
            pSS->m_rThis, vars->shootClip, eMeta_SHOOT_START, 2);
        frame->shotFrames[3] = (u16)ScriptImports.Zlink__Getmetakeynrframenr(
            pSS->m_rThis, vars->shootClip, eMeta_SHOOT_START, 3);
        seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = 0.0f;
        seg->endFrame = (f32)(s16)frame->shotFrames[0];
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct FireShotArgs *fire = (volatile struct FireShotArgs *)pFrame->m_pNextVariables;
        fire->shotCount = 1;
        fire->spread = 5.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_FireWeaponWithPrecision_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile struct PlaySegmentArgs *seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = (f32)(s16)frame->shotFrames[0];
        seg->endFrame = (f32)(s16)frame->shotFrames[1];
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile struct FireShotArgs *fire = (volatile struct FireShotArgs *)pFrame->m_pNextVariables;
        fire->shotCount = 1;
        fire->spread = 5.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_FireWeaponWithPrecision_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile struct PlaySegmentArgs *seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = (f32)(s16)frame->shotFrames[1];
        seg->endFrame = (f32)(s16)frame->shotFrames[2];
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile struct FireShotArgs *fire = (volatile struct FireShotArgs *)pFrame->m_pNextVariables;
        fire->shotCount = 1;
        fire->spread = 5.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_FireWeaponWithPrecision_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile struct PlaySegmentArgs *seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = (f32)(s16)frame->shotFrames[2];
        seg->endFrame = (f32)(s16)frame->shotFrames[3];
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct FireShotArgs *fire = (volatile struct FireShotArgs *)pFrame->m_pNextVariables;
        fire->shotCount = 1;
        fire->spread = 5.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_FireWeaponWithPrecision_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile struct PlaySegmentArgs *seg = (volatile struct PlaySegmentArgs *)pFrame->m_pNextVariables;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = (f32)(s16)frame->shotFrames[3];
        seg->endFrame = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Crapganggroom_root_enter_fc);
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

void M09_M09_Crapganggroom_StaticImports(ScriptState *pSS) {
}

void M09_M09_Crapganggroom_Initialize(void) {
}

void M09_M09_Crapganggroom_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Crapganggroom_UnpackStaticResources(ScriptState *pSS) {
}

f32 M09_M09_Crapganggroom_UnconsciousState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;
    M09_M09_Crapganggroom_Variables *pScriptVariables;
    M09_M09_Crapganggroom_UnconsciousState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        pStateVariables->revived = 0;
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zactor__Setunconscious(pSS->m_rThis);
        if (pScriptVariables->actorFlags & 0x10000000) {
            pScriptVariables->isArmed = 0;
        }
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_UnconsciousState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->isRagdollWaiting = 0;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Crapganggroom_UnconsciousState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    LocalVarEntry *stateFrame;
    s32 damageType;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    damageType = payload->idamagetype;
    if ((damageType == Alllevels_Basefunc_savedDamageCloseCombat) || (damageType == Alllevels_Basefunc_savedDamageCutThroat) || (damageType == Alllevels_Basefunc_savedDamageStrangulate) || (damageType == Alllevels_Basefunc_savedDamageStrangleInElevator) || (damageType == Alllevels_Basefunc_savedDamageUnarmed)) {
        ScriptImports.Silevelcontrol__Incclosecombatkill();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Crapganggroom_UnconsciousState_on_actordead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeadState);
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Crapganggroom_UnconsciousState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {

    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            return;
        }
    }
}

void M09_M09_Crapganggroom_UnconsciousState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {

    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            return;
        }
    }
}

void M09_M09_Crapganggroom_UnconsciousState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M09_M09_Crapganggroom_UnconsciousState_on_lnkanimend(ScriptState *pSS, ZMSG msg, void *pData) {

    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            return;
        }
    }
}

void M09_M09_Crapganggroom_UnconsciousState_on_m09_weddingbell(ScriptState *pSS, ZMSG msg, void *pData) {
    s32 groomFlags2;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    groomFlags2 = pScriptVariables->groomFlags;
    if (!(groomFlags2 & 4)) {
        pScriptVariables->groomFlags = groomFlags2 | 4;
        pScriptVariables->idleState = &M09_M09_Crapganggroom_WalkToWeddingSpotState;
    }
}

void M09_M09_Crapganggroom_UnconsciousState_on_revive(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_revive_Payload *payload = pData;
    M09_M09_Crapganggroom_UnconsciousState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    pStateVariables->revived = 1;
    pStateVariables->guardRef = payload->revivingActor;
}

void M09_M09_Crapganggroom_UnconsciousState_on_scriptlnkubanimend(ScriptState *pSS, ZMSG msg, void *pData) {

    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
        const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
        void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
        pSS->m_pMessageHandler = pParent;
        if (pProcess != NULL) {
            pProcess(pSS, msg, pData);
            return;
        }
    }
}

void M09_M09_Crapganggroom_UnconsciousState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_lnkanimend:
        M09_M09_Crapganggroom_UnconsciousState_on_lnkanimend(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M09_M09_Crapganggroom_UnconsciousState_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M09_M09_Crapganggroom_UnconsciousState_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m09_weddingbell:
        M09_M09_Crapganggroom_UnconsciousState_on_m09_weddingbell(pSS, msg, pData);
        return;
    case MSG_revive:
        M09_M09_Crapganggroom_UnconsciousState_on_revive(pSS, msg, pData);
        return;
    case MSG_actordead:
        M09_M09_Crapganggroom_UnconsciousState_on_actordead(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M09_M09_Crapganggroom_UnconsciousState_on_actordamage(pSS, msg, pData);
        return;
    case MSG_scriptlnkubanimend:
        M09_M09_Crapganggroom_UnconsciousState_on_scriptlnkubanimend(pSS, msg, pData);
        return;
    }
    M09_M09_Crapganggroom_UnconsciousState_on_other(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
} M09_M09_Crapganggroom_UnconsciousState_run_Children;

f32 M09_M09_Crapganggroom_UnconsciousState_run(ScriptState *pSS) {
    struct GroomVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, alertTarget)];
        REF attackerRef;
        REF alertParam;
    };
    struct UnconsciousStateVars {
        ScriptFlagWord flags;
        REF guardRef;
    };
    struct UnconsciousRunFrame {
        LocalVarEntry header;
        volatile f32 moanTimer;
        u8 pad_18[4];
        volatile REF guardScript;
    };
    struct NotifyGuardArgs {
        LocalVarEntry header;
        volatile REF alertParam;
        REF attackerRef;
    };
    struct RiseAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_cgg_s13_layout[(sizeof(void *) != 4 || (sizeof(struct GroomVars) == 0x12C && sizeof(struct UnconsciousStateVars) == 0x8 && sizeof(struct UnconsciousRunFrame) == 0x20 && sizeof(struct NotifyGuardArgs) == 0x1C && sizeof(struct RiseAnimArgs) == 0x1C)) ? 1 : -1];

    u16 frameSize = sizeof(M09_M09_Crapganggroom_UnconsciousState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct GroomVars *vars = (const struct GroomVars *)pSS->m_pScriptVariables;
    const M09_M09_Crapganggroom_UnconsciousState_Variables *state = pSS->m_pStateVariables;
    struct UnconsciousRunFrame *frame = (struct UnconsciousRunFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 fnSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < fnSize) {
            frameSize = fnSize;
        }
        fnSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_OnKnockedUnconscious)->m_lInputSize;
        if (frameSize < fnSize) {
            frameSize = fnSize;
        }
        fnSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_RecoverFromUnconsciousness)->m_lInputSize;
        if (frameSize < fnSize) {
            frameSize = fnSize;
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
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_OnKnockedUnconscious));
        return SC_CONTINUE;
    case 2:
        frame->moanTimer = 0.0f;
    case 3:
    case 4:
wait_wakeup:
        if (!state->revived) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.5f;
        }
    case 7:
        if (vars->attackerRef != 0) {
            frame->guardScript = SF.FindScriptStateByRef(state->guardRef, "alllevels.guard");
            if (frame->guardScript != 0) {
                struct NotifyGuardArgs *args =
                    (struct NotifyGuardArgs *)pFrame->m_pNextVariables;
                args->attackerRef = vars->attackerRef;
                args->alertParam = vars->alertParam;
                return __ob_rt_alien_call(pSS, frame->guardScript, pFrame, 8U, &Alllevels_Perceptionconverter_SetFightTarget_fc);
            }
        }
    case 9: {
        ScriptImports.Zactor__Setawake(pSS->m_rThis);
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
        if (ScriptImports.Zhm3Actor__Isonback(pSS->m_rThis)) {
            volatile struct RiseAnimArgs *riseArgs =
                (volatile struct RiseAnimArgs *)pFrame->m_pNextVariables;
            riseArgs->clip = Alllevels_Human_savedAnim_Crouch_Rise_From_Back;
            riseArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 10:;
        } else {
            volatile struct RiseAnimArgs *riseArgs =
                (volatile struct RiseAnimArgs *)pFrame->m_pNextVariables;
            riseArgs->clip = Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach;
            riseArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 11:;
        }
        __ob_rt_call(pSS, pFrame, 12, SC_VIRTUAL_FUNCTION(pSS, VSlot_RecoverFromUnconsciousness));
        return SC_CONTINUE;
    }
    case 6:
        frame->moanTimer += ScriptImports.Engine__Random();
        if (20.0f < frame->moanTimer) {
            frame->moanTimer = 0.0f;
            ScriptImports.Zhm3Actor__Playactorspeech(
                pSS->m_rThis, eAudioType_MOANING, eAudioEvent_MOANING);
        }
        goto wait_wakeup;
    case 8: {
        volatile struct NotifyGuardArgs *args =
            (volatile struct NotifyGuardArgs *)pFrame->m_pNextVariables;
        args->attackerRef = vars->attackerRef;
        args->alertParam = vars->alertParam;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_SetFightTarget_fc);
        return SC_CONTINUE;
    }
    case 12:
        __ob_rt_call(pSS, pFrame, 13, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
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

f32 M09_M09_Crapganggroom_ReactToBodyFound(ScriptState *pSS) {
    typedef struct {
        u8 beforeDeathFlags[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, groomFlags)];
        u8 sourceNotBride : 1;
        u8 : 7;
        u8 padding[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, unknown2D0) - (SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, groomFlags) + 0x1)];
        u8 beforeBride[SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, bride) - SC_MEMBER_OFFSET(M09_M09_Crapganggroom_Variables, unknown2D0)];
        REF bride;
    } GroomVariables;
    typedef char check_groom_layout[(sizeof(void *) != 4 || sizeof(GroomVariables) == 0x2dc) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        volatile REF source;
        volatile ZMSG message;
        void *volatile payload;
        volatile u8 sourceNotBride;
    } GroomDeathFrame;
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    GroomVariables *variables;
    GroomDeathFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (GroomDeathFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(Alllevels_Civilian_ReactToBodyFound_Frame));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Civilian_ReactToBodyFound_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (SF.GetAlienScriptState(frame->source) == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zactor__Isdead(pSS->m_rThis)) {
            if (frame->source != SF.FindScriptStateByRef(variables->bride, "alllevels.civilian")) {
                variables->sourceNotBride = 1;
                ((volatile Alllevels_Civilian_ReactToBodyFound_Frame *)pFrame->m_pNextVariables)->finder = frame->source;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToBodyFound_fc);
                return SC_CONTINUE;
            }
            frame->sourceNotBride = variables->sourceNotBride;
            frame->payload = (void *)&frame->sourceNotBride;
            frame->message = MSG_m09_groomdead;
            SF.SendCommand(variables->bride, frame->message, frame->payload, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 2:
    case 3:
        ((volatile Alllevels_Civilian_ReactToBodyFound_Frame *)pFrame->m_pNextVariables)->finder = frame->source;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Civilian_ReactToBodyFound_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_WeddingCeremonyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Crapganggroom_WeddingCeremonyState;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, pScriptVariables->refObject);
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_WeddingCeremonyState_destroy(ScriptState *pSS) {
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

void M09_M09_Crapganggroom_WeddingCeremonyState_on_m09_ceremonyspeech(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m09_ceremonyspeech_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M09_M09_Crapganggroom_WeddingCeremonyState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pStateVariables->speechLine = payload->step;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Crapganggroom_WeddingCeremonyState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Crapganggroom_WeddingCeremonyState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->idleState = &M09_M09_Crapganggroom_WaitForFireworksState;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Crapganggroom_KissBrideState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Crapganggroom_WeddingCeremonyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_ceremonyspeech:
        M09_M09_Crapganggroom_WeddingCeremonyState_on_m09_ceremonyspeech(pSS, msg, pData);
        return;
    case MSG_m09_weddingover:
        M09_M09_Crapganggroom_WeddingCeremonyState_on_m09_weddingover(pSS, msg, pData);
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
    M09_M09_Crapganggroom_AbortWedding_Frame M09_M09_Crapganggroom_AbortWedding;
} M09_M09_Crapganggroom_WeddingCeremonyState_run_Children;

f32 M09_M09_Crapganggroom_WeddingCeremonyState_run(ScriptState *pSS) {
    enum { CallFrameSize = sizeof(M09_M09_Crapganggroom_WeddingCeremonyState_run_Children),
        GroomSpeechLine = 6,
        PlayOnce = 1,
        NoTimeLimit = 0,
        IdleRounds = 15 };
    const f32 walkDistance = 100.0f;
    LocalVarEntry *pFrame;
    volatile M09_M09_Crapganggroom_WeddingCeremonyState_run_Frame *frame;
    const M09_M09_Crapganggroom_Variables *variables;
    const M09_M09_Crapganggroom_WeddingCeremonyState_Variables *state;
    LocalVarEntry *allocated;
    Alllevels_Basefunc_RunToWaypoint_Frame *child;
    volatile Alllevels_Basefunc_RunToWaypoint_Frame *approach;
    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *play;

    pFrame = __ob_rt_frame(pSS);
    frame = (volatile M09_M09_Crapganggroom_WeddingCeremonyState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->distancetoobject = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->standSpot);
        if (walkDistance < frame->distancetoobject) {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, 0.0f);
            approach = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            approach->target = variables->standSpot;
            approach->followUp = NULL;
            approach->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            child = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            frame->approachResult = (child->result);
            play = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)child;
            play->clip = variables->relaxedClip;
            play->spot = variables->standSpot;
            play->landing = -1.0f;
            play->playbackMode = PlayOnce;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
            return SC_CONTINUE;
        case 3:;
        }
        if (((s8)state->speechLine) == GroomSpeechLine) {
            ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line =
                "/M09/Dialogue/WeddingByPriest/M09_WBP_06CrabGangGroom";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            frame->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
            SF.SendCommand(variables->levelControl, MSG_m09_speechdone, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 5:
        frame->idlesDone = 0;
        for (;;) {
        case 6:
        case 9:
            if (frame->idlesDone >= IdleRounds) {
                break;
            }
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = NoTimeLimit;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 7:
        case 8:
            ++frame->idlesDone;
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, &M09_M09_Crapganggroom_AbortWedding_fc);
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

void M09_M09_Crapganggroom_WeddingByHitmanState_on_m09_weddingover(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Crapganggroom_WaitForFireworksState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Crapganggroom_WeddingByHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingover:
        M09_M09_Crapganggroom_WeddingByHitmanState_on_m09_weddingover(pSS, msg, pData);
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

f32 M09_M09_Crapganggroom_WeddingByHitmanState_run(ScriptState *pSS) {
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

f32 M09_M09_Crapganggroom_WeddingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_WeddingState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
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
        pStateVariables->speechLine = 0;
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

f32 M09_M09_Crapganggroom_WeddingState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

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
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 1;
        ((M09_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_WalkToWeddingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Crapganggroom_WalkToWeddingSpotState;
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_WalkToWeddingSpotState_destroy(ScriptState *pSS) {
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
} M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Children;

f32 M09_M09_Crapganggroom_WalkToWeddingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Crapganggroom_WalkToWeddingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->standSpot;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M09_M09_Crapganggroom_WaitAtWeddingSpotState;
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

f32 M09_M09_Crapganggroom_KissBrideState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Crapganggroom_KissBrideState_run_Children;

f32 M09_M09_Crapganggroom_KissBrideState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *next;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Crapganggroom_KissBrideState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Crapganggroom_KissBrideState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)next;
            vargs->clip = pScriptVariables->kissBrideAnim;
            vargs->spot = (s32)pScriptVariables->standSpot;
        }
        *(volatile s32 *)&next->landing = 0;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)next)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Crapganggroom_WaitForFireworksState;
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

f32 M09_M09_Crapganggroom_WaitAtWeddingSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Crapganggroom_WaitAtWeddingSpotState;
        SF.SendCommand(pScriptVariables->levelControl, MSG_m09_crapganggroomarrived, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Crapganggroom_WaitAtWeddingSpotState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Crapganggroom_WaitAtWeddingSpotState_on_m09_weddingbegin(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Crapganggroom_WeddingCeremonyState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Crapganggroom_WaitAtWeddingSpotState_on_m09_weddingbeginbyhm(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Crapganggroom_WeddingByHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M09_M09_Crapganggroom_WaitAtWeddingSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_weddingbegin:
        M09_M09_Crapganggroom_WaitAtWeddingSpotState_on_m09_weddingbegin(pSS, MSG_m09_weddingbegin, pData);
        return;
    case MSG_m09_weddingbeginbyhm:
        M09_M09_Crapganggroom_WaitAtWeddingSpotState_on_m09_weddingbeginbyhm(pSS, MSG_m09_weddingbeginbyhm, pData);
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
    M09_M09_Crapganggroom_AbortWedding_Frame M09_M09_Crapganggroom_AbortWedding;
} M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Children;

f32 M09_M09_Crapganggroom_WaitAtWeddingSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Frame *frame;
    const volatile M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Frame *vframe;
    volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *next;
    LocalVarEntry *child;
    M09_M09_Crapganggroom_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Frame *)pFrame;
    vframe = (const volatile M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Crapganggroom_WaitAtWeddingSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->loopIndex = 0;
    case 2:
    case 5:
loop_check:
        if ((s8)vframe->loopIndex < 0xF) {
            next = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame *)pFrame->m_pNextVariables;
            next->clip = pScriptVariables->relaxedClip;
            next->spot = (s32)pScriptVariables->standSpot;
            next->landing = -1.0f;
            next->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_fc);
            return SC_CONTINUE;
        }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M09_M09_Crapganggroom_AbortWedding_fc);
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
