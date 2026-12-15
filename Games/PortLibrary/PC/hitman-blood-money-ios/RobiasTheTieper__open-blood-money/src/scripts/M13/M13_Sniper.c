#include "openblood/decompiled.h"
#include "Alllevels/Armed.h"
#include "module-support.h"

#define M13_SNIPER_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    s32 targetIndex; \
    s32 initialPosture; \
    f32 nextCheckTime; \
    REF movedObject; \
    REF targetList; \
    REF actorList; \
    REF pathNodes;

typedef struct {
    M13_SNIPER_VARIABLES
} M13_Sniper_Variables;
typedef char check_m13_sniper_variables[(sizeof(void *) != 4 || sizeof(M13_Sniper_Variables) == 0x2bc) ? 1 : -1];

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
    REF currentTarget;
} M13_Sniper_AimAndShootListedTarget_Frame;
typedef char check_m13_sniper_aimandshootlistedtarget_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_AimAndShootListedTarget_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 flag14_8 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 aimResultByte;
            u8 skipAimCheckByte;
            u8 frameFlagsPad2;
            u8 frameFlagsPad3;
        };
    };
    f32 duration;
    REF target;
    union {
        u8 checkFlags;
        struct {
            u8 flag20_0 : 1;
            u8 : 7;
        };
    };
    u8 flags20Pad;
    u8 unknown22;
    u8 unknown23;
} M13_Sniper_AimAtTargetWithoutSoundEvents_Frame;
typedef char check_m13_sniper_aimattargetwithoutsoundevents_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_AimAtTargetWithoutSoundEvents_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 eventType;
    u8 unknown18[16];
    REF eventTarget;
    u8 unknown2C[4];
    REF eventSender;
    u8 unknown34[4];
    s32 eventCategory;
    u8 unknown3C[4];
    REF queriedTarget;
} M13_Sniper_HandlePerceptionEvent_Frame;
typedef char check_m13_sniper_handleperceptionevent_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_HandlePerceptionEvent_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[20];
    REF eventTarget;
    u8 unknown2C[16];
    union {
        u32 trespassFlags;
        struct {
            u8 flag3C_0 : 1;
            u8 flag3C_1 : 1;
            u8 flag3C_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 startleDuration;
    REF queriedTarget;
} M13_Sniper_InvestigatePerceptionEvent_Frame;
typedef char check_m13_sniper_investigateperceptionevent_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_InvestigatePerceptionEvent_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s16 messageId;
    u8 unknown16[2];
    void *unknown18;
    s32 eventType;
    s32 flags;
    v3 eventPos;
    u8 unknown30[4];
    s32 priority;
    u8 unknown38[4];
    f32 timestamp;
    s32 extra;
} M13_Sniper_ReactToEventState_run_Frame;
typedef char check_m13_sniper_reacttoeventstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_ReactToEventState_run_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ISSAMETARGETANDDRESS_ARGUMENTS
    s32 index;
} M13_Sniper_IsSameTargetAndDress_Frame;
typedef char check_m13_sniper_issametargetanddress_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_IsSameTargetAndDress_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 count;
    f32 blend;
    REF fromNode;
    REF toNode;
    REF object;
    f32 x;
    f32 y;
    f32 z;
    u8 unknown34[24];
} M13_Sniper_MoveObjectAlongPathNodes_Frame;
typedef char check_m13_sniper_moveobjectalongpathnodes_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_MoveObjectAlongPathNodes_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    u32 ref;
} M13_Sniper_KneelWatchState_run_Frame;
typedef char check_m13_sniper_kneelwatchstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_KneelWatchState_run_Frame) == 0x1c) ? 1 : -1];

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
} M13_Sniper_ShootTargetState_run_Frame;
typedef char check_m13_sniper_shoottargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M13_Sniper_ShootTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 eventType;
    u8 unknown18[16];
    REF eventTarget;
    u8 unknown2C[4];
    REF eventSender;
    u8 unknown34[4];
    s32 eventCategory;
    union {
        u32 trespassFlags;
        struct {
            u8 faceTargetResult : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF queriedTarget;
} M13_Sniper_HandlePerceptionEvent_LocalFrame;
typedef char check_m13_sniper_handleperceptionevent_localframe[(sizeof(void *) != 4 || sizeof(M13_Sniper_HandlePerceptionEvent_LocalFrame) == 0x44) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSoundPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetFightTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_UpperBody_Headset;
extern anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle_Kneel;
extern anim Alllevels_Human_savedAnim_Ambient_02_Startle;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M13_Sniper_AimAtTargetWithoutSoundEvents_fc;
const FUNCTIONCONTROLLER M13_Sniper_AimAndShootListedTarget_fc;
const FUNCTIONCONTROLLER M13_Sniper_root_enter_fc;
const FUNCTIONCONTROLLER M13_Sniper_MoveObjectAlongPathNodes_fc;
const FUNCTIONCONTROLLER M13_Sniper_IsSameTargetAndDress_fc;
const FUNCTIONCONTROLLER M13_Sniper_KneelWatchState_run_fc;
const STATECONTROLLER M13_Sniper_KneelWatchState;
const FUNCTIONCONTROLLER M13_Sniper_root_run_fc;
const STATECONTROLLER M13_Sniper_root;
const FUNCTIONCONTROLLER M13_Sniper_InitializeResponseStates_fc;
const FUNCTIONCONTROLLER M13_Sniper_HandlePerceptionEventState_run_fc;
const STATECONTROLLER M13_Sniper_HandlePerceptionEventState;
const FUNCTIONCONTROLLER M13_Sniper_HandlePerceptionEvent_fc;
const FUNCTIONCONTROLLER M13_Sniper_InvestigateEventState_run_fc;
const STATECONTROLLER M13_Sniper_InvestigateEventState;
const FUNCTIONCONTROLLER M13_Sniper_ShootTargetState_run_fc;
const STATECONTROLLER M13_Sniper_ShootTargetState;
const FUNCTIONCONTROLLER M13_Sniper_ReactToEventState_run_fc;
const STATECONTROLLER M13_Sniper_ReactToEventState;
const FUNCTIONCONTROLLER M13_Sniper_InvestigatePerceptionEvent_fc;
f32 M13_Sniper_AimAtTargetWithoutSoundEvents(ScriptState *pSS);
f32 M13_Sniper_AimAndShootListedTarget(ScriptState *pSS);
f32 M13_Sniper_root_enter(ScriptState *pSS);
void M13_Sniper_Imports(ScriptState *pSS);
f32 M13_Sniper_MoveObjectAlongPathNodes(ScriptState *pSS);
f32 M13_Sniper_IsSameTargetAndDress(ScriptState *pSS);
f32 M13_Sniper_KneelWatchState_run(ScriptState *pSS);
f32 M13_Sniper_root_run(ScriptState *pSS);
void M13_Sniper_StaticImports(ScriptState *pSS);
void M13_Sniper_Initialize(void);
f32 M13_Sniper_InitializeResponseStates(ScriptState *pSS);
f32 M13_Sniper_HandlePerceptionEventState_run(ScriptState *pSS);
f32 M13_Sniper_HandlePerceptionEvent(ScriptState *pSS);
f32 M13_Sniper_InvestigateEventState_run(ScriptState *pSS);
void M13_Sniper_ShootTargetState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M13_Sniper_ShootTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M13_Sniper_ShootTargetState_run(ScriptState *pSS);
f32 M13_Sniper_ReactToEventState_run(ScriptState *pSS);
f32 M13_Sniper_InvestigatePerceptionEvent(ScriptState *pSS);
void M13_Sniper_UnpackResources(ScriptState *pSS);
void M13_Sniper_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M13_Sniper_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &M13_Sniper_IsSameTargetAndDress_fc,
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
    &M13_Sniper_AimAndShootListedTarget_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M13_Sniper_virtual_states[] = {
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
    &M13_Sniper_HandlePerceptionEventState,
};
const FUNCTIONCONTROLLER M13_Sniper_AimAtTargetWithoutSoundEvents_fc = { M13_Sniper_AimAtTargetWithoutSoundEvents, sizeof(M13_Sniper_AimAtTargetWithoutSoundEvents_Frame), SC_LOCALS_SIZE(M13_Sniper_AimAtTargetWithoutSoundEvents_Frame, unknown23), 0 };
const FUNCTIONCONTROLLER M13_Sniper_AimAndShootListedTarget_fc = { M13_Sniper_AimAndShootListedTarget, sizeof(M13_Sniper_AimAndShootListedTarget_Frame), SC_LOCALS_SIZE(M13_Sniper_AimAndShootListedTarget_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M13_Sniper_root_enter_fc = { M13_Sniper_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Sniper_MoveObjectAlongPathNodes_fc = { M13_Sniper_MoveObjectAlongPathNodes, sizeof(M13_Sniper_MoveObjectAlongPathNodes_Frame), SC_LOCALS_SIZE(M13_Sniper_MoveObjectAlongPathNodes_Frame, count), 0 };
const FUNCTIONCONTROLLER M13_Sniper_IsSameTargetAndDress_fc = { M13_Sniper_IsSameTargetAndDress, sizeof(M13_Sniper_IsSameTargetAndDress_Frame), SC_LOCALS_SIZE(M13_Sniper_IsSameTargetAndDress_Frame, index), 0 };
const FUNCTIONCONTROLLER M13_Sniper_KneelWatchState_run_fc = { M13_Sniper_KneelWatchState_run, sizeof(M13_Sniper_KneelWatchState_run_Frame), SC_LOCALS_SIZE(M13_Sniper_KneelWatchState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M13_Sniper_root_run_fc = { M13_Sniper_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Sniper_InitializeResponseStates_fc = { M13_Sniper_InitializeResponseStates, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Sniper_HandlePerceptionEventState_run_fc = { M13_Sniper_HandlePerceptionEventState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Sniper_HandlePerceptionEvent_fc = { M13_Sniper_HandlePerceptionEvent, sizeof(M13_Sniper_HandlePerceptionEvent_Frame), SC_LOCALS_SIZE(M13_Sniper_HandlePerceptionEvent_Frame, unknown3C), 0 };
const FUNCTIONCONTROLLER M13_Sniper_InvestigateEventState_run_fc = { M13_Sniper_InvestigateEventState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M13_Sniper_ShootTargetState_run_fc = { M13_Sniper_ShootTargetState_run, sizeof(M13_Sniper_ShootTargetState_run_Frame), SC_LOCALS_SIZE(M13_Sniper_ShootTargetState_run_Frame, unknown17), 0 };
static unsigned short M13_Sniper_ReactToEventState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M13_Sniper_ReactToEventState_run_Frame, messageId), SC_MEMBER_END(M13_Sniper_ReactToEventState_run_Frame, unknown18), FIXUP_END };
const FUNCTIONCONTROLLER M13_Sniper_ReactToEventState_run_fc = { M13_Sniper_ReactToEventState_run, sizeof(M13_Sniper_ReactToEventState_run_Frame), SC_LOCALS_SIZE(M13_Sniper_ReactToEventState_run_Frame, messageId), M13_Sniper_ReactToEventState_run_fc_strings };
const FUNCTIONCONTROLLER M13_Sniper_InvestigatePerceptionEvent_fc = { M13_Sniper_InvestigatePerceptionEvent, sizeof(M13_Sniper_InvestigatePerceptionEvent_Frame), SC_LOCALS_SIZE(M13_Sniper_InvestigatePerceptionEvent_Frame, trespassFlags), 0 };
const STATECONTROLLER M13_Sniper_root = { &M13_Sniper_root_run_fc, &M13_Sniper_root_enter_fc, 0, 0, M13_Sniper_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M13_Sniper_KneelWatchState = { &M13_Sniper_KneelWatchState_run_fc, 0, 0, 0, M13_Sniper_functions, 2, 6, &M13_Sniper_root, 0 };
const STATECONTROLLER M13_Sniper_HandlePerceptionEventState = { &M13_Sniper_HandlePerceptionEventState_run_fc, 0, 0, 0, M13_Sniper_functions, 2, 6, &M13_Sniper_root, 0 };
const STATECONTROLLER M13_Sniper_InvestigateEventState = { &M13_Sniper_InvestigateEventState_run_fc, 0, 0, 0, M13_Sniper_functions, 2, 6, &M13_Sniper_root, 0 };
const STATECONTROLLER M13_Sniper_ShootTargetState = { &M13_Sniper_ShootTargetState_run_fc, 0, 0, M13_Sniper_ShootTargetState_messages, M13_Sniper_functions, 3, 6, &M13_Sniper_InvestigateEventState, 0 };
const STATECONTROLLER M13_Sniper_ReactToEventState = { &M13_Sniper_ReactToEventState_run_fc, 0, 0, 0, M13_Sniper_functions, 3, 6, &M13_Sniper_InvestigateEventState, 0 };
static const SCRIPTIMPORT M13_Sniper_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M13_Sniper_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M13_Sniper = {
    "M13_Sniper",
    sizeof(M13_Sniper_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &M13_Sniper_root,
    &__ob_script_Alllevels_Armed,
    M13_Sniper_virtual_states,
    0,
    M13_Sniper_Initialize,
    M13_Sniper_statics,
    M13_Sniper_Imports,
    M13_Sniper_StaticImports,
    M13_Sniper_UnpackResources,
    M13_Sniper_UnpackStaticResources,
    M13_Sniper_properties
};

enum { VState_AttackTargetState = 8 };

f32 M13_Sniper_AimAtTargetWithoutSoundEvents(ScriptState *pSS) {
    Alllevels_Human_AimAtTargetOrPosition_Frame *next;
    volatile Alllevels_Human_AimAtTargetOrPosition_Frame *next2;
    LocalVarEntry *pFrame;
    M13_Sniper_AimAtTargetWithoutSoundEvents_Frame *frame;
    const volatile M13_Sniper_AimAtTargetWithoutSoundEvents_Frame *vframe;
    LocalVarEntry *child;
    M13_Sniper_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M13_Sniper_AimAtTargetWithoutSoundEvents_Frame *)pFrame;
    vframe = (const volatile M13_Sniper_AimAtTargetWithoutSoundEvents_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        child = SF.Alloc(sizeof(Alllevels_Human_AimAtTargetOrPosition_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_AimAtTargetOrPosition_Frame);
        pFrame->m_lExitFunctionIndex = 3;
    case 1:
        pScriptVariables->wantSoundEvents = 0;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        next = (Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables;
        *(volatile sptr *)&next->target = (sptr)vframe->target;
        next->aimTolerance = vframe->duration;
        ((volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)next)->skipAimCheck = vframe->skipAimCheckByte;
        next2 = (volatile Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables;
        next2->turnToTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    case 2:
        frame->checkFlags = (frame->checkFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AimAtTargetOrPosition_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        *(s8 *)&frame->frameFlags = *(volatile u8 *)&frame->checkFlags & 1;
        break;
    case 3:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pScriptVariables->wantSoundEvents = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    M13_Sniper_AimAtTargetWithoutSoundEvents_Frame M13_Sniper_AimAtTargetWithoutSoundEvents;
} M13_Sniper_AimAndShootListedTarget_Children;

f32 M13_Sniper_AimAndShootListedTarget(ScriptState *pSS) {
    typedef struct {
        u8 beforeIndex[SC_MEMBER_OFFSET(M13_Sniper_Variables, targetIndex)];
        s32 targetIndex;
        u8 beforeNextCheck[SC_MEMBER_OFFSET(M13_Sniper_Variables, nextCheckTime) - SC_MEMBER_OFFSET(M13_Sniper_Variables, initialPosture)];
        f32 nextCheckTime;
        u8 beforeTargetList[SC_MEMBER_OFFSET(M13_Sniper_Variables, targetList) - SC_MEMBER_OFFSET(M13_Sniper_Variables, movedObject)];
        REF targetList;
    } SniperTargetVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 shootResult;
        u8 pad15[3];
        REF currentTarget;
    } SniperTargetFrame;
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
        REF target;
    } ShootTargetArguments;
    typedef char check_sniper_f183[(sizeof(void *) != 4 ||
                                       (sizeof(SniperTargetVariables) == 0x2B4 && sizeof(SniperTargetFrame) == 0x1C &&
                                           sizeof(ShootTargetArguments) == 0x20))
            ? 1
            : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SniperTargetVariables *variables = pSS->m_pScriptVariables;
    SniperTargetFrame *frame = (SniperTargetFrame *)pFrame;
    volatile SniperTargetFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_Sniper_AimAndShootListedTarget_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Sniper_AimAndShootListedTarget_Children);
        pFrame->m_lExitFunctionIndex = 6;
    }
    case 1:
        if (variables->targetIndex < ScriptImports.Zlist__Getcount(variables->targetList)) {
            volatile LookAtArguments *lookArgs;
            frame->currentTarget = ScriptImports.Zlist__Getref(variables->targetList, variables->targetIndex);
            lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
            lookArgs->target = vframe->currentTarget;
            lookArgs->mode = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 5.0f;
    case 3:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, frame->currentTarget) < 30000.0f) {
            volatile ShootTargetArguments *shootArgs = (volatile ShootTargetArguments *)pFrame->m_pNextVariables;
            shootArgs->target = frame->currentTarget;
            shootArgs->duration = 999.0f;
            shootArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &M13_Sniper_AimAtTargetWithoutSoundEvents_fc);
            return SC_CONTINUE;
        }
finish_check:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6: {
        f32 nextCheck;
        volatile LookAtArguments *lookArgs;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        nextCheck = ScriptImports.Engine__Gettime() + 180.0f;
        lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
        lookArgs->target = 0;
        *(volatile f32 *)&variables->nextCheckTime = nextCheck;
        lookArgs->mode = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 4:
        vframe->shootResult.b0 = ((const ShootTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        SF.SendScriptCommand(vframe->currentTarget, MSG_actordead, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        variables->targetIndex++;
        goto finish_check;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_RegisterRadioChannel_Frame Alllevels_Human_RegisterRadioChannel;
} M13_Sniper_root_enter_Children;

f32 M13_Sniper_root_enter(ScriptState *pSS) {
    typedef struct {
        u8 pad00[0x48];
        f32 visionFov;
    } SniperDifficultySettings;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M13_Sniper_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_Sniper_root_enter_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Sniper_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->targetIndex = 0;
        variables->nextCheckTime = ScriptImports.Engine__Gettime() + 60.0f;
        ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 3:
        if (variables->initialPosture != -1) {
            ((Alllevels_Human_RegisterRadioChannel_Frame *)pFrame->m_pNextVariables)->channel = variables->initialPosture;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_RegisterRadioChannel_fc);
            return SC_CONTINUE;
        }
    case 4: {
        const f32 *fovPtr = &((const SniperDifficultySettings *)&Alllevels_Perceptionconverter_savedDifficultySettings)->visionFov;
        f32 fov = *fovPtr;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 10000.0f, fov, 20000.0f, fov);
        __ob_rt_call(pSS, pFrame, 5, &M13_Sniper_InitializeResponseStates_fc);
        return SC_CONTINUE;
    }
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Sniper_Imports(ScriptState *pSS) {
    M13_Sniper_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->initialPosture, sizeof(pScriptVariables->initialPosture));
    SF.Input(&pScriptVariables->pathNodes, sizeof(pScriptVariables->pathNodes));
    SF.Input(&pScriptVariables->actorList, sizeof(pScriptVariables->actorList));
    SF.Input(&pScriptVariables->movedObject, sizeof(pScriptVariables->movedObject));
    SF.Input(&pScriptVariables->targetList, sizeof(pScriptVariables->targetList));
}

f32 M13_Sniper_MoveObjectAlongPathNodes(ScriptState *pSS) {
#if defined(__GNUC__) && __GNUC__ == 3
#define SNIPER_OFFSET(type, member) (SC_MEMBER_OFFSET(type, member))
#else
#define SNIPER_OFFSET(type, member) __builtin_offsetof(type, member)
#endif
    typedef struct {
        LocalVarEntry header;
        s32 node;
        f32 blend;
        REF fromNode;
        REF toNode;
        REF object;
        v3 position;
        v3 from;
        v3 to;
    } SniperPathFrame;
#undef SNIPER_OFFSET
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    Alllevels_Human_AimWeaponAtObject_Frame *wait;
    SniperPathFrame *path;
    const volatile M13_Sniper_MoveObjectAlongPathNodes_Frame *current;
    M13_Sniper_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    path = (SniperPathFrame *)pFrame;
    current = (const volatile M13_Sniper_MoveObjectAlongPathNodes_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        nextFrame = SF.Alloc(sizeof(Alllevels_Human_AimWeaponAtObject_Frame));
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_AimWeaponAtObject_Frame);
        pFrame->m_lExitFunctionIndex = 21;
    case 1:
        wait = (Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        wait->duration = 0.3f;
        wait->target = pScriptVariables->movedObject;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 2:
        path->object = pScriptVariables->movedObject;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        path->fromNode = ScriptImports.Zlist__Getref(pScriptVariables->pathNodes, 0);
        ScriptImports.Scene__Getobjectposition(&path->from, current->fromNode);
        path->node = 1;
    case 3:
    case 10:
forward:
        if (current->count < ScriptImports.Zlist__Getcount(pScriptVariables->pathNodes)) {
            path->toNode = ScriptImports.Zlist__Getref(pScriptVariables->pathNodes, current->count);
            ScriptImports.Scene__Getobjectposition(&path->to, current->toNode);
            path->blend = 0.01f;
        case 4:
        case 7:
forward_step:
            if (!(1.0f <= current->blend)) {
                ScriptImports.Math__Vpul(&path->position, &path->from, &path->to, current->blend);
                ScriptImports.Zgeom__Setposition(current->object, current->x, current->y, current->z);
                pFrame->m_lFunctionIndex = 5;
                return 0.1f;
            }
        case 8:
            path->fromNode = current->toNode;
            ScriptImports.Math__Vcpy(&path->from, &path->to);
        case 9:
            path->node = current->count + 1;
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
            goto forward;
        } else {
        case 11:
            path->node = ScriptImports.Zlist__Getcount(pScriptVariables->pathNodes) - 2;
        case 12:
        case 19:
backward:
            if (current->count >= 0) {
                path->toNode = ScriptImports.Zlist__Getref(pScriptVariables->pathNodes, current->count);
                ScriptImports.Scene__Getobjectposition(&path->to, current->toNode);
                path->blend = 0.01f;
            case 13:
            case 16:
backward_step:
                if (!(1.0f <= current->blend)) {
                    ScriptImports.Math__Vpul(&path->position, &path->from, &path->to, current->blend);
                    ScriptImports.Zgeom__Setposition(current->object, current->x, current->y, current->z);
                    pFrame->m_lFunctionIndex = 14;
                    return 0.1f;
                }
            case 17:
                path->fromNode = current->toNode;
                ScriptImports.Math__Vcpy(&path->from, &path->to);
            case 18:
                path->node = current->count - 1;
                if (__ob_rt_check_timeout(pSS, 19)) {
                    return 0.0f;
                }
                goto backward;
            } else {
            case 20:
                if (__ob_rt_check_timeout(pSS, 21)) {
                    return 0.0f;
                }
            case 21:
                ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = 0;
                pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
                ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0.0f;
                __ob_rt_call(pSS, pFrame, 22, &Alllevels_Human_AimWeaponAtObject_fc);
                return SC_CONTINUE;
            }
        }
        return 0.0f;
    case 5:
    case 6:
        path->blend = current->blend + 0.03f;
        if (!__ob_rt_check_timeout(pSS, 7)) {
            goto forward_step;
        }
        return 0.0f;
    case 14:
    case 15:
        path->blend = current->blend + 0.03f;
        if (!__ob_rt_check_timeout(pSS, 16)) {
            goto backward_step;
        }
        return 0.0f;
    case 22:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M13_Sniper_IsSameTargetAndDress(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s8 result;
        u8 pad15[3];
        REF queryActor;
        s32 queryType;
        s32 index;
    } SniperMatchFrame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Sniper_Variables *variables = pSS->m_pScriptVariables;
    SniperMatchFrame *frame = (SniperMatchFrame *)pFrame;
    volatile SniperMatchFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->queryType == variables->target && variables->dress == vframe->queryActor) {
            goto found_match;
        }
        if (vframe->queryType != variables->target) {
            frame->result = 0;
            break;
        }
        frame->index = 0;
        for (;;) {
        case 2:
        case 4:
            if (vframe->index >= ScriptImports.Zlist__Getcount(variables->actorList)) {
                frame->result = 0;
                break;
            }
            if (vframe->queryActor == ScriptImports.Zlist__Getref(variables->actorList, vframe->index)) {
found_match:
                frame->result = 1;
                break;
            }
        case 3:
            frame->index = vframe->index + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
        break;
    case 5:
        frame->result = 0;
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M13_Sniper_AimAndShootListedTarget_Frame M13_Sniper_AimAndShootListedTarget;
    M13_Sniper_MoveObjectAlongPathNodes_Frame M13_Sniper_MoveObjectAlongPathNodes;
} M13_Sniper_KneelWatchState_run_Children;

f32 M13_Sniper_KneelWatchState_run(ScriptState *pSS) {
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *pFrame;
    volatile M13_Sniper_KneelWatchState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next2;
    Alllevels_Human_TurnToFaceObject_Frame *next3;
    LocalVarEntry *child;
    f32 count;
    M13_Sniper_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M13_Sniper_KneelWatchState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M13_Sniper_KneelWatchState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Sniper_KneelWatchState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        next->target = ScriptImports.Zlist__Getref((pScriptVariables->pathNodes), 0);
        *(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte = *(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte & 0xFE;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        vframe->turnResult = (vframe->turnResult & 0xFE) | (*(u8 *)&next2->frameFlags & 1);
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next2;
            vargs->clip = Alllevels_Human_savedAnim_Weapon_ShootPoseRifle_Kneel;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M13_Sniper_MoveObjectAlongPathNodes_fc);
        return SC_CONTINUE;
    case 4:
        if (pScriptVariables->nextCheckTime < ScriptImports.Engine__Gettime()) {
            __ob_rt_call(pSS, pFrame, 5, &M13_Sniper_AimAndShootListedTarget_fc);
            return SC_CONTINUE;
        }
    case 5:
        count = (f32)ScriptImports.Zlist__Getcount((pScriptVariables->pathNodes));
        vframe->ref = ScriptImports.Zlist__Getref((pScriptVariables->pathNodes), (s32)(count * ScriptImports.Engine__Random()));
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = vframe->ref;
        *(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte = *(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurnByte & 0xFE;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        next3 = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        vframe->turnResult = (vframe->turnResult & 0xFD) | ((*(u8 *)&next3->frameFlags & 1) * 2);
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)next3)->target = vframe->ref;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 8:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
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

f32 M13_Sniper_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M13_Sniper_root_enter_fc);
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

void M13_Sniper_StaticImports(ScriptState *pSS) {
}

void M13_Sniper_Initialize(void) {
}

f32 M13_Sniper_InitializeResponseStates(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M13_Sniper_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M13_Sniper_KneelWatchState;
        pScriptVariables->turnTowardSource = &M13_Sniper_HandlePerceptionEventState;
        pScriptVariables->approachSource = &M13_Sniper_HandlePerceptionEventState;
        pScriptVariables->protectDoor = &M13_Sniper_HandlePerceptionEventState;
        pScriptVariables->respondToThreat = &M13_Sniper_InvestigateEventState;
    }
    return __ob_rt_return(pSS);
}

f32 M13_Sniper_HandlePerceptionEventState_run(ScriptState *pSS) {
    typedef struct {
        u32 words[10];
    } PerceptionEvent;
    typedef struct {
        u8 beforeEvent[SC_MEMBER_OFFSET(M13_Sniper_Variables, perception)];
        PerceptionEvent pendingEvent;
    } SniperState2Variables;
    typedef struct {
        LocalVarEntry header;
        PerceptionEvent event;
    } HandleEventArguments;
    typedef char check_sniper_s2[(sizeof(void *) != 4 ||
                                     (sizeof(PerceptionEvent) == 0x28 && sizeof(SniperState2Variables) == 0x78 &&
                                         sizeof(HandleEventArguments) == 0x3C))
            ? 1
            : -1];

    u16 frameSize = sizeof(M13_Sniper_HandlePerceptionEvent_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const SniperState2Variables *variables = pSS->m_pScriptVariables;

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
        ((HandleEventArguments *)pFrame->m_pNextVariables)->event = variables->pendingEvent;
        __ob_rt_call(pSS, pFrame, 2, &M13_Sniper_HandlePerceptionEvent_fc);
        return SC_CONTINUE;
    case 2:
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
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    ScriptSendPerceptionFrame SendPerception;
} M13_Sniper_HandlePerceptionEvent_Children;

f32 M13_Sniper_HandlePerceptionEvent(ScriptState *pSS) {
    typedef enum {
        AlertState_Combat = 4
    } SniperAlertLevel;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        REF sender;
        REF target;
    } AlertTargetArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
        s32 info;
        s32 alertLevel;
        s32 priority;
    } EscalateArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } flags;
        u8 pad16[2];
        f32 timeout;
        uptr target;
    } FaceTargetArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
    } EngageTargetArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M13_Sniper_Variables *variables = pSS->m_pScriptVariables;
    M13_Sniper_HandlePerceptionEvent_LocalFrame *frame = (M13_Sniper_HandlePerceptionEvent_LocalFrame *)pFrame;
    volatile M13_Sniper_HandlePerceptionEvent_LocalFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(M13_Sniper_HandlePerceptionEvent_Children));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M13_Sniper_HandlePerceptionEvent_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vframe->eventCategory == 3) {
            volatile AlertTargetArguments *alertArgs = (volatile AlertTargetArguments *)pFrame->m_pNextVariables;
            alertArgs->target = vframe->eventTarget;
            alertArgs->sender = vframe->eventSender;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetFightTarget_fc);
            return SC_CONTINUE;
        }
        if (vframe->eventType == 0x13 && vframe->eventTarget != Alllevels_Perceptionconverter_savedHitman) {
            REF hitman;
            frame->queriedTarget = ScriptImports.Fightcontroller__Querytarget(vframe->eventTarget, variables->combatChannel);
            hitman = Alllevels_Perceptionconverter_savedHitman;
            if (vframe->queriedTarget == hitman) {
                volatile EscalateArguments *escArgs = (volatile EscalateArguments *)pFrame->m_pNextVariables;
                escArgs->priority = 2;
                escArgs->alertLevel = eInterestlevel_Threatening;
                escArgs->target = vframe->queriedTarget;
                escArgs->info = 0;
                __ob_rt_call(pSS, pFrame, 4, &SendPerception_fc);
                return SC_CONTINUE;
            }
            break;
        }
        if (vframe->eventType == 0x25) {
            ScriptImports.Zhm3Actor__Registerdeadbody(pSS->m_rThis, vframe->eventTarget);
            if (vframe->eventSender != 0) {
                volatile AlertTargetArguments *alertArgs = (volatile AlertTargetArguments *)pFrame->m_pNextVariables;
                alertArgs->target = Alllevels_Perceptionconverter_savedHitman;
                alertArgs->sender = vframe->eventSender;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                return SC_CONTINUE;
            }
            break;
        }
        if (vframe->eventType == 0x24) {
            if (vframe->eventSender != 0) {
                volatile AlertTargetArguments *alertArgs = (volatile AlertTargetArguments *)pFrame->m_pNextVariables;
                alertArgs->target = vframe->eventTarget;
                alertArgs->sender = vframe->eventSender;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_SetFightTarget_fc);
                return SC_CONTINUE;
            }
            break;
        }
        {
            REF target = variables->perception.source;
            volatile FaceTargetArguments *faceArgs = (volatile FaceTargetArguments *)pFrame->m_pNextVariables;
            faceArgs->target = target;
            faceArgs->flags.quickTurn = 1;
            ((volatile FaceTargetArguments *)vframe->header.m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 2:
        variables->perception.level = AlertState_Combat;
        ((EngageTargetArguments *)pFrame->m_pNextVariables)->target = vframe->eventTarget;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_MakeActorVisible_fc);
        return SC_CONTINUE;
    case 7:
        vframe->faceTargetResult = ((const FaceTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_SetFightTarget_Frame Alllevels_Perceptionconverter_SetFightTarget;
    M13_Sniper_InvestigatePerceptionEvent_Frame M13_Sniper_InvestigatePerceptionEvent;
    ScriptStateTransitionFrame stateChange;
} M13_Sniper_InvestigateEventState_run_Children;

f32 M13_Sniper_InvestigateEventState_run(ScriptState *pSS) {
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
        u8 beforeEvent[SC_MEMBER_OFFSET(M13_Sniper_Variables, perception)];
        PerceptionEvent pendingEvent;
    } SniperState3Variables;
    typedef struct {
        LocalVarEntry header;
        PerceptionEvent event;
    } InvestigateEventArguments;

    u16 frameSize = sizeof(M13_Sniper_InvestigateEventState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const SniperState3Variables *variables = pSS->m_pScriptVariables;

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
        ((InvestigateEventArguments *)pFrame->m_pNextVariables)->event = variables->pendingEvent;
        __ob_rt_call(pSS, pFrame, 2, &M13_Sniper_InvestigatePerceptionEvent_fc);
        return SC_CONTINUE;
    case 2:
        if (variables->pendingEvent.eventTarget != 0) {
            volatile Alllevels_Perceptionconverter_SetFightTarget_Frame *alertArgs = (volatile Alllevels_Perceptionconverter_SetFightTarget_Frame *)pFrame->m_pNextVariables;
            alertArgs->target = variables->pendingEvent.eventTarget;
            alertArgs->dress = variables->pendingEvent.eventSender;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetFightTarget_fc);
            return SC_CONTINUE;
        case 3:
            if (variables->pendingEvent.eventDistance < 2000.0f) {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target =
                    ((STATECONTROLLER *const *)pSS->m_pCreator->m_pStatesVirtualTable)[VState_AttackTargetState];
                __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 4:
                goto done_4;
            } else {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M13_Sniper_ShootTargetState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 5:
                goto done_5;
            }
        } else {
            __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        case 6:
            goto done_6;
        }
    default:
done_4:
done_5:
done_6:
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
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    ScriptStateTransitionFrame stateChange;
} M13_Sniper_ShootTargetState_on_perception_Children;

void M13_Sniper_ShootTargetState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    Alllevels_Human_AimWeaponAtObject_Frame *stateFrame;

    stateFrame = SF.Alloc(sizeof(M13_Sniper_ShootTargetState_on_perception_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->type == ePerceptionType_SourceNotVisible) {
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)stateFrame)->target = 0;
        *(volatile s32 *)&stateFrame->duration = 0;
        __ob_rt_call(pSS, &stateFrame->header, 0xD, &Alllevels_Human_AimWeaponAtObject_fc);
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M13_Sniper_ReactToEventState;
        __ob_rt_call_state(pSS, &stateFrame->header, 0xE, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M13_Sniper_ShootTargetState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M13_Sniper_ShootTargetState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
} M13_Sniper_ShootTargetState_run_Children;

f32 M13_Sniper_ShootTargetState_run(ScriptState *pSS) {
    typedef struct TargetHandle *TargetRef;
    typedef struct {
        u8 beforeTarget[SC_MEMBER_OFFSET(M13_Sniper_Variables, target)];
        SC_POINTER_TYPED_WORD(TargetRef) target;
        u8 beforeRadioChannel[SC_MEMBER_OFFSET(M13_Sniper_Variables, combatChannel) - SC_MEMBER_OFFSET(M13_Sniper_Variables, perception)];
        s16 radioChannel;
    } SniperState4Variables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 shootResult;
    } SniperState4Frame;
    typedef struct {
        LocalVarEntry header;
        s32 priority;
        f32 duration;
        REF lookAt;
        SC_POINTER_TYPED_WORD(TargetRef) target;
        s32 cameraType;
    } SetupAttackArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        SC_POINTER_SLOT(TargetRef) target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 value;
    } SetStanceArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 skipAimCheck : 1, turnToTarget : 1; } flags;
        u8 pad16[2];
        f32 duration;
        SC_POINTER_SLOT(TargetRef) target;
    } ShootTargetArguments;
    typedef char check_sniper_s4[(sizeof(void *) != 4 ||
                                     (sizeof(SniperState4Variables) == 0x18C && sizeof(SetupAttackArguments) == 0x28 &&
                                         sizeof(ShootTargetArguments) == 0x20))
            ? 1
            : -1];

    u16 frameSize = sizeof(M13_Sniper_ShootTargetState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const SniperState4Variables *variables = pSS->m_pScriptVariables;
    SniperState4Frame *frame = (SniperState4Frame *)pFrame;
    volatile SniperState4Frame *vframe = frame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 vSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
    case 1: {
        volatile SetupAttackArguments *args = (volatile SetupAttackArguments *)pFrame->m_pNextVariables;
        args->target = variables->target;
        args->cameraType = eEventCameraType_Sniper;
        args->priority = 10;
        args->duration = 4.0f;
        args->lookAt = 0;
        __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile LookAtArguments *lookArgs = (volatile LookAtArguments *)pFrame->m_pNextVariables;
        lookArgs->target = variables->target;
        lookArgs->mode = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 3.0f;
    case 4:
        ((SetStanceArguments *)pFrame->m_pNextVariables)->value = 4;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1.0f;
    case 6:
        ScriptImports.Fightcontroller__Attackingtarget(pSS->m_rThis, variables->radioChannel, (REF)variables->target);
    case 7:
    case 8:
    case 11:
        if (ScriptImports.Zactor__Isdead((REF)variables->target)) {
            goto loop_done;
        }
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9: {
        volatile ShootTargetArguments *shootArgs = (volatile ShootTargetArguments *)pFrame->m_pNextVariables;
        shootArgs->target = variables->target;
        shootArgs->duration = 999.0f;
        shootArgs->flags.skipAimCheck = 0;
        ((volatile ShootTargetArguments *)vframe->header.m_pNextVariables)->flags.turnToTarget = 1;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    }
    case 10:
        vframe->shootResult.b0 = ((const ShootTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        pFrame->m_lFunctionIndex = 11;
        return 2.0f;
    case 12:
    default:
loop_done:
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

f32 M13_Sniper_ReactToEventState_run(ScriptState *pSS) {
    typedef struct TargetHandle *TargetRef;
    typedef struct SenderHandle *SenderRef;
    typedef struct {
        u8 beforeTarget[SC_MEMBER_OFFSET(M13_Sniper_Variables, target)];
        SC_POINTER_TYPED_WORD(TargetRef) target;
        u8 beforeEventPos[SC_MEMBER_OFFSET(M13_Sniper_Variables, perception.pos) - SC_MEMBER_OFFSET(M13_Sniper_Variables, perception)];
        v3 eventPos;
        u8 beforeSender[SC_MEMBER_OFFSET(M13_Sniper_Variables, perception.dress) - SC_MEMBER_OFFSET(M13_Sniper_Variables, perception.source)];
        SC_POINTER_TYPED_WORD(SenderRef) eventSender;
        u8 beforeChannel[SC_MEMBER_OFFSET(M13_Sniper_Variables, combatChannel) - SC_MEMBER_OFFSET(M13_Sniper_Variables, perception.time)];
        s16 radioChannel;
    } SniperState5Variables;
    typedef struct {
        s16 messageId;
        u16 pad;
        void *payload;
    } RadioMessagePacket;
    typedef struct {
        s32 eventType;
        s32 flags;
        v3 eventPos;
        SC_POINTER_TYPED_WORD(TargetRef) target;
        s32 priority;
        SC_POINTER_TYPED_WORD(SenderRef) sender;
        f32 timestamp;
        s32 extra;
    } SniperRadioPayload;
    typedef struct {
        LocalVarEntry header;
        RadioMessagePacket packet;
        SniperRadioPayload payload;
    } SniperState5Frame;
    typedef void (*SendRadioMessageFn)(REF, s32, RadioMessagePacket);
    typedef char check_sniper_s5[(sizeof(void *) != 4 ||
                                     (sizeof(SniperState5Variables) == 0x18C && sizeof(RadioMessagePacket) == 0x8 &&
                                         sizeof(SniperRadioPayload) == 0x28 && sizeof(SniperState5Frame) == 0x44))
            ? 1
            : -1];

    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const SniperState5Variables *variables = pSS->m_pScriptVariables;
    SniperState5Frame *frame = (SniperState5Frame *)pFrame;
    volatile SniperState5Frame *vframe = frame;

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
        if (variables->radioChannel == -1) {
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animArgs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Human_savedAnim_UpperBody_Headset;
            animArgs->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 2: {
        SendRadioMessageFn sendRadio;
        vframe->payload.eventType = 0x24;
        vframe->payload.flags = 0;
        vframe->payload.eventPos = variables->eventPos;
        vframe->payload.target = variables->target;
        vframe->payload.priority = 2;
        vframe->payload.sender = variables->eventSender;
        vframe->payload.timestamp = ScriptImports.Engine__Gettime();
        sendRadio = (SendRadioMessageFn)ScriptImports.Actorcommunication__Sendradiomessage;
        vframe->payload.extra = 0;
        {
            REF self = ((volatile ScriptState *)pSS)->m_rThis;
            vframe->packet.payload = &frame->payload;
            vframe->packet.messageId = MSG_perception;
            sendRadio(self, variables->radioChannel, *(const volatile RadioMessagePacket *)&frame->packet);
        }
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_IsSoundPerception_Frame Alllevels_Perceptionconverter_IsSoundPerception;
    ScriptSendPerceptionFrame SendPerception;
} M13_Sniper_InvestigatePerceptionEvent_Children;

f32 M13_Sniper_InvestigatePerceptionEvent(ScriptState *pSS) {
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
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        PerceptionEvent event;
        FlagBits8 flags;
        u8 pad3D[3];
        f32 startleDuration;
        REF queriedTarget;
    } SniperInvestigateFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        PerceptionEvent event;
    } VerifyEventArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
        s32 info;
        s32 alertLevel;
        s32 priority;
    } EscalateArguments;
    typedef struct {
        LocalVarEntry header;
        u32 mode;
        f32 fadeIn;
        f32 speed;
        f32 duration;
        anim clip;
    } PlayStartleArguments;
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
        uptr idleMode;
    } IdleArguments;

    u16 frameSize = sizeof(M13_Sniper_InvestigatePerceptionEvent_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M13_Sniper_Variables *variables = pSS->m_pScriptVariables;
    SniperInvestigateFrame *frame = (SniperInvestigateFrame *)pFrame;
    volatile SniperInvestigateFrame *vframe = frame;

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
        ((VerifyEventArguments *)pFrame->m_pNextVariables)->event = frame->event;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_IsSoundPerception_fc);
        return SC_CONTINUE;
    case 2:
        vframe->flags.b0 = ((const VerifyEventArguments *)pFrame->m_pNextVariables)->result.b0;
        if (vframe->flags.b0) {
            if ((ScriptImports.Engine__Gettime() - 2.0f) < variables->lastPerception.time) {
                REF lastTarget = variables->lastPerception.source;
                if (lastTarget != Alllevels_Perceptionconverter_savedHitman) {
                    REF hitman;
                    frame->queriedTarget = ScriptImports.Fightcontroller__Querytarget(lastTarget, variables->combatChannel);
                    hitman = Alllevels_Perceptionconverter_savedHitman;
                    if (vframe->queriedTarget == hitman &&
                        ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) {
                        volatile EscalateArguments *escArgs = (volatile EscalateArguments *)pFrame->m_pNextVariables;
                        escArgs->priority = 2;
                        escArgs->alertLevel = eInterestlevel_Threatening;
                        escArgs->target = vframe->queriedTarget;
                        escArgs->info = 0;
                        __ob_rt_call(pSS, pFrame, 3, &SendPerception_fc);
                        return SC_CONTINUE;
                    }
                    break;
                }
            }
            {
                volatile PlayStartleArguments *animArgs;
                vframe->startleDuration = (ScriptImports.Engine__Random() * 10.0f) + 2.0f;
                animArgs = (volatile PlayStartleArguments *)pFrame->m_pNextVariables;
                animArgs->clip = Alllevels_Human_savedAnim_Ambient_02_Startle;
                animArgs->mode = 1;
                animArgs->fadeIn = 0.0f;
                animArgs->duration = vframe->startleDuration;
                animArgs->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            }
        } else {
            volatile FaceTargetArguments *faceArgs = (volatile FaceTargetArguments *)pFrame->m_pNextVariables;
            faceArgs->target = vframe->event.eventTarget;
            faceArgs->flags.b0 = 1;
            ((volatile FaceTargetArguments *)vframe->header.m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 4: {
        REF target = vframe->event.eventTarget;
        volatile FaceTargetArguments *faceArgs = (volatile FaceTargetArguments *)pFrame->m_pNextVariables;
        faceArgs->target = target;
        faceArgs->flags.b0 = 1;
        ((FaceTargetArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5:
        vframe->flags.b1 = ((const FaceTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        ((IdleArguments *)pFrame->m_pNextVariables)->idleMode = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        __ob_rt_call(pSS, pFrame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 8:
        vframe->flags.b2 = ((const FaceTargetArguments *)pFrame->m_pNextVariables)->result.b0;
        break;
    case 3:
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M13_Sniper_UnpackResources(ScriptState *pSS) {
}

void M13_Sniper_UnpackStaticResources(ScriptState *pSS) {
}
