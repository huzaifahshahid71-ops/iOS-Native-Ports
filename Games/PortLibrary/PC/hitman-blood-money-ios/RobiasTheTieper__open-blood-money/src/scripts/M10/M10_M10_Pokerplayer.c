#include "openblood/decompiled.h"
#include "M10_M10_Civilian_Room.h"
#include "Alllevels/Civilian.h"

#define M10_M10_POKERPLAYER_VARIABLES \
    M10_M10_CIVILIAN_ROOM_VARIABLES \
    union { \
        u32 pokerFlags; \
        struct { \
            u8 flag2B0_0 : 1; \
            u8 flag2B0_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF seat; \
    REF table; \
    anim cardsBetAnim; \
    anim loseClip; \
    anim getCardClip; \
    u8 unknown2C2[2]; \
    REF otherPlayer;

typedef struct {
    M10_M10_POKERPLAYER_VARIABLES
} M10_M10_Pokerplayer_Variables;
typedef char check_m10_m10_pokerplayer_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_Variables) == 0x2c8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Pokerplayer_IsObjectInsideBox_Frame;
typedef char check_m10_m10_pokerplayer_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 randomChoice;
    u32 otherPlayerState;
} M10_M10_Pokerplayer_PlaySeatedAnimation_Frame;
typedef char check_m10_m10_pokerplayer_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_PlaySeatedAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Pokerplayer_RandomIntInRange_Frame;
typedef char check_m10_m10_pokerplayer_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M10_M10_Pokerplayer_ReactToLosingHand_Frame;
typedef char check_m10_m10_pokerplayer_reacttolosinghand_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_ReactToLosingHand_Frame) == 0x18) ? 1 : -1];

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
    s32 pickupFrame;
} M10_M10_Pokerplayer_TakeCardFromDealer_Frame;
typedef char check_m10_m10_pokerplayer_takecardfromdealer_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_TakeCardFromDealer_Frame) == 0x1c) ? 1 : -1];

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
    u8 unknown18[4];
} M10_M10_Pokerplayer_PlayPokerState_run_Frame;
typedef char check_m10_m10_pokerplayer_playpokerstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_PlayPokerState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER M10_M10_Civilian_Room_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Civilian_Room;
extern const STATECONTROLLER M10_M10_Civilian_Room_root;
void M10_M10_Civilian_Room_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Pokerplayer_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_ReactToLosingHand_fc;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_AskForHelp_fc;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_TakeCardFromDealer_fc;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_root_run_fc;
const STATECONTROLLER M10_M10_Pokerplayer_root;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_PlayPokerState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_PlayPokerState_run_fc;
const STATECONTROLLER M10_M10_Pokerplayer_PlayPokerState;
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_PlaySeatedAnimation_fc;
f32 M10_M10_Pokerplayer_root_enter(ScriptState *pSS);
void M10_M10_Pokerplayer_Imports(ScriptState *pSS);
f32 M10_M10_Pokerplayer_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Pokerplayer_IsObjectInsideBox(ScriptState *pSS);
f32 M10_M10_Pokerplayer_ReactToLosingHand(ScriptState *pSS);
f32 M10_M10_Pokerplayer_AskForHelp(ScriptState *pSS);
f32 M10_M10_Pokerplayer_TakeCardFromDealer(ScriptState *pSS);
f32 M10_M10_Pokerplayer_root_run(ScriptState *pSS);
void M10_M10_Pokerplayer_StaticImports(ScriptState *pSS);
void M10_M10_Pokerplayer_Initialize(void);
f32 M10_M10_Pokerplayer_SetIdleState(ScriptState *pSS);
f32 M10_M10_Pokerplayer_PlayPokerState_enter(ScriptState *pSS);
f32 M10_M10_Pokerplayer_PlayPokerState_run(ScriptState *pSS);
f32 M10_M10_Pokerplayer_PlaySeatedAnimation(ScriptState *pSS);
void M10_M10_Pokerplayer_UnpackResources(ScriptState *pSS);
void M10_M10_Pokerplayer_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Pokerplayer_functions[] = {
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
    &M10_M10_Pokerplayer_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &Alllevels_Human_OnStandUp_fc,
    &Alllevels_Human_SaveInterruptedState_fc,
    &Alllevels_Human_PressButton_fc,
    &M10_M10_Pokerplayer_AskForHelp_fc,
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
    &M10_M10_Pokerplayer_IsObjectInsideBox_fc,
    &M10_M10_Pokerplayer_TakeCardFromDealer_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Pokerplayer_virtual_states[] = {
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
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_root_enter_fc = { M10_M10_Pokerplayer_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_RandomIntInRange_fc = { M10_M10_Pokerplayer_RandomIntInRange, sizeof(M10_M10_Pokerplayer_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Pokerplayer_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_IsObjectInsideBox_fc = { M10_M10_Pokerplayer_IsObjectInsideBox, sizeof(M10_M10_Pokerplayer_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Pokerplayer_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_ReactToLosingHand_fc = { M10_M10_Pokerplayer_ReactToLosingHand, sizeof(M10_M10_Pokerplayer_ReactToLosingHand_Frame), SC_LOCALS_SIZE(M10_M10_Pokerplayer_ReactToLosingHand_Frame, roll), 0 };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_AskForHelp_fc = { M10_M10_Pokerplayer_AskForHelp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_TakeCardFromDealer_fc = { M10_M10_Pokerplayer_TakeCardFromDealer, sizeof(M10_M10_Pokerplayer_TakeCardFromDealer_Frame), SC_LOCALS_SIZE(M10_M10_Pokerplayer_TakeCardFromDealer_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_root_run_fc = { M10_M10_Pokerplayer_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *idleState;
} M10_M10_Pokerplayer_SetIdleState_Frame;
typedef char check_m10_m10_pokerplayer_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_SetIdleState_Frame) == 0x18) ? 1 : -1];
static unsigned short M10_M10_Pokerplayer_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Pokerplayer_SetIdleState_Frame, idleState), SC_MEMBER_END(M10_M10_Pokerplayer_SetIdleState_Frame, idleState), FIXUP_END };

const FUNCTIONCONTROLLER M10_M10_Pokerplayer_SetIdleState_fc = { M10_M10_Pokerplayer_SetIdleState, sizeof(M10_M10_Pokerplayer_SetIdleState_Frame), 0, M10_M10_Pokerplayer_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_PlayPokerState_enter_fc = { M10_M10_Pokerplayer_PlayPokerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_PlayPokerState_run_fc = { M10_M10_Pokerplayer_PlayPokerState_run, sizeof(M10_M10_Pokerplayer_PlayPokerState_run_Frame), SC_LOCALS_SIZE(M10_M10_Pokerplayer_PlayPokerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Pokerplayer_PlaySeatedAnimation_fc = { M10_M10_Pokerplayer_PlaySeatedAnimation, sizeof(M10_M10_Pokerplayer_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M10_M10_Pokerplayer_PlaySeatedAnimation_Frame, randomChoice), 0 };
const STATECONTROLLER M10_M10_Pokerplayer_root = { &M10_M10_Pokerplayer_root_run_fc, &M10_M10_Pokerplayer_root_enter_fc, 0, 0, M10_M10_Pokerplayer_functions, 1, 7, &M10_M10_Civilian_Room_root, 0 };
const STATECONTROLLER M10_M10_Pokerplayer_PlayPokerState = { &M10_M10_Pokerplayer_PlayPokerState_run_fc, &M10_M10_Pokerplayer_PlayPokerState_enter_fc, 0, 0, M10_M10_Pokerplayer_functions, 2, 7, &M10_M10_Pokerplayer_root, 0 };
static const SCRIPTIMPORT M10_M10_Pokerplayer_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Pokerplayer_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    REF useable;
    u8 unknown4[56];
} M10_M10_Pokerplayer_PlayPokerState_Variables;
typedef char check_m10_m10_pokerplayer_playpokerstate_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Pokerplayer_PlayPokerState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M10_M10_Pokerplayer_PlayPokerState_Variables playPokerState;
    Alllevels_Civilian_StateVariables inherited;
} M10_M10_Pokerplayer_StateVariables;

const SCRIPTCREATOR __ob_script_M10_M10_Pokerplayer = {
    "M10_M10_Pokerplayer",
    sizeof(M10_M10_Pokerplayer_Variables),
    sizeof(M10_M10_Pokerplayer_StateVariables),
    &M10_M10_Pokerplayer_root,
    &__ob_script_M10_M10_Civilian_Room,
    M10_M10_Pokerplayer_virtual_states,
    0,
    M10_M10_Pokerplayer_Initialize,
    M10_M10_Pokerplayer_statics,
    M10_M10_Pokerplayer_Imports,
    M10_M10_Pokerplayer_StaticImports,
    M10_M10_Pokerplayer_UnpackResources,
    M10_M10_Pokerplayer_UnpackStaticResources,
    M10_M10_Pokerplayer_properties
};



typedef union {
    LocalVarEntry header;
    M10_M10_Pokerplayer_SetIdleState_Frame M10_M10_Pokerplayer_SetIdleState;
} M10_M10_Pokerplayer_root_enter_Children;

f32 M10_M10_Pokerplayer_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Pokerplayer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Pokerplayer_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Pokerplayer_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_Room_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag2B0_0 = 1;
        pScriptVariables->getCardClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_GetCard");
        pScriptVariables->cardsBetAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_Bet");
        pScriptVariables->loseClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Cards_Lose");
        ((M10_M10_Pokerplayer_SetIdleState_Frame *)pFrame->m_pNextVariables)->idleState = &M10_M10_Pokerplayer_PlayPokerState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Pokerplayer_SetIdleState_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Pokerplayer_Imports(ScriptState *pSS) {
    u8 importedValue;
    M10_M10_Pokerplayer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Room_Imports(pSS);
    SF.Input(&pScriptVariables->table, sizeof(pScriptVariables->table));
    SF.Input(&pScriptVariables->seat, sizeof(pScriptVariables->seat));
    SF.Input(&pScriptVariables->otherPlayer, sizeof(pScriptVariables->otherPlayer));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag2B0_1 = importedValue;
}

f32 M10_M10_Pokerplayer_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Pokerplayer_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Pokerplayer_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Pokerplayer_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Pokerplayer_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minSec2 = vframe->minSec;
        frame->randomValue = (s32)((f32)minSec2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxSec - vframe->minSec) + 1)));
        if (vframe->randomValue > vframe->maxSec) {
            frame->randomValue = vframe->maxSec;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Pokerplayer_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Pokerplayer_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Pokerplayer_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Pokerplayer_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Pokerplayer_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->result = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Pokerplayer_ReactToLosingHand(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 roll;
    } LoseFrame;
    typedef char check_lose_frame[(sizeof(void *) != 4 || sizeof(LoseFrame) == 0x18) ? 1 : -1];
    typedef volatile ScriptAnimationSegmentFrame SegmentArguments;
    enum { ChildFrameSize = sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame),
        PlayAnimation = 1 };
    LocalVarEntry *pFrame;
    const M10_M10_Pokerplayer_Variables *variables;
    LoseFrame *frame;
    volatile LoseFrame *vframe;
    LocalVarEntry *allocated;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (LoseFrame *)pFrame;
    vframe = (volatile LoseFrame *)pFrame;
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
        SegmentArguments *segment = (SegmentArguments *)pFrame->m_pNextVariables;
        segment->clip = variables->loseClip;
        segment->mode = PlayAnimation;
        segment->from = 0.0f;
        segment->to = 15.0f;
        segment->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
        {
            SegmentArguments *segment = (SegmentArguments *)pFrame->m_pNextVariables;
            segment->clip = variables->loseClip;
            segment->mode = PlayAnimation;
            segment->from = 16.0f;
            segment->to = -1.0f;
            segment->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.4f) {
            if (vframe->roll < 0.2f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/CivilianGamblerPlayingIdles/M10_CGPI_01CFM");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/CivilianGamblerPlayingIdles/M10_CGPI_02CFM");
            }
        } else {
            if (vframe->roll < 0.6f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/CivilianGamblerPlayingIdles/M10_CGPI_03CFM");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "M10/Oneliners/CivilianGamblerPlayingIdles/M10_CGPI_04CFM");
            }
        }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Pokerplayer_AskForHelp(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M10_M10_Pokerplayer_TakeCardFromDealer_Children;

f32 M10_M10_Pokerplayer_TakeCardFromDealer(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 seated : 1;
        u8 : 7;
        u8 padding[3];
        s32 pickupFrame;
    } GetCardFrame;
    typedef struct {
        LocalVarEntry header;
        u8 placed : 1;
        u8 : 7;
        u8 padding[3];
        REF actor;
        REF waypoint;
    } PlaceArguments;
    typedef char check_get_card_frames[(sizeof(void *) != 4 ||
                                           (sizeof(GetCardFrame) == 0x1C && sizeof(PlaceArguments) == 0x20))
            ? 1
            : -1];
    typedef volatile ScriptAnimationSegmentFrame SegmentArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Pokerplayer_TakeCardFromDealer_Children),
        PlayAnimation = 1 };
    LocalVarEntry *pFrame;
    const M10_M10_Pokerplayer_Variables *variables;
    volatile GetCardFrame *frame;
    LocalVarEntry *allocated;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (volatile GetCardFrame *)pFrame;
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
        frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->getCardClip, eMeta_PICKUP);
        (void)frame->pickupFrame;
        {
            SegmentArguments *args = (SegmentArguments *)pFrame->m_pNextVariables;
            args->clip = variables->getCardClip;
            args->mode = PlayAnimation;
            args->from = 0.0f;
            args->to = frame->pickupFrame;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2: {
        volatile PlaceArguments *args = (volatile PlaceArguments *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->waypoint = variables->seat;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->seated = ((PlaceArguments *)pFrame->m_pNextVariables)->placed;
        {
            SegmentArguments *args = (SegmentArguments *)pFrame->m_pNextVariables;
            args->clip = variables->getCardClip;
            args->mode = PlayAnimation;
            args->from = frame->pickupFrame + 1;
            args->to = -1.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Pokerplayer_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Pokerplayer_root_enter_fc);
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

void M10_M10_Pokerplayer_StaticImports(ScriptState *pSS) {
}

void M10_M10_Pokerplayer_Initialize(void) {
}

f32 M10_M10_Pokerplayer_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Pokerplayer_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Pokerplayer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Pokerplayer_SetIdleState_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->idleState;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Pokerplayer_PlayPokerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Pokerplayer_PlayPokerState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->useable = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Pokerplayer_PlayPokerState_run(ScriptState *pSS) {
    typedef enum { MoveInProgress = 0,
        MoveFailed = 1,
        MoveFinished = 2 } MoveResult;
    typedef struct {
        LocalVarEntry header;
        u8 used : 1;
        u8 : 7;
        u8 padding[3];
        MoveResult approachResult;
    } PlayFrame;
    typedef struct {
        LocalVarEntry header;
        MoveResult movementResult;
        u8 useFollowupApproach : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *approachOverride;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result : 1;
        u8 : 7;
        u8 padding[3];
        REF user;
    } StartUseArguments;
    typedef struct {
        LocalVarEntry header;
        REF root;
    } StopUseArguments;
    typedef char check_play_frames[(sizeof(void *) != 4 ||
                                       (sizeof(PlayFrame) == 0x1C && sizeof(ApproachArguments) == 0x24 &&
                                           sizeof(StartUseArguments) == 0x1C && sizeof(StopUseArguments) == 0x18))
            ? 1
            : -1];
    enum { CallFrameSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame),
        StartUseOffset = 0,
        StopUseOffset = 0x18 };
    u16 frameSize = CallFrameSize;
    LocalVarEntry *pFrame;
    const M10_M10_Pokerplayer_Variables *variables;
    M10_M10_Pokerplayer_PlayPokerState_Variables *state;
    PlayFrame *frame;
    volatile PlayFrame *vframe;
    LocalVarEntry *allocated;
    const FUNCTIONCONTROLLER *controller;
    volatile ApproachArguments *approach;

    pFrame = __ob_rt_frame(pSS);
    frame = (PlayFrame *)pFrame;
    vframe = (volatile PlayFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (state->useable != 0) {
            u16 inputSize = SF.GetAlienVirtualTableEntry(state->useable, StartUseOffset)->m_lInputSize;
            if (frameSize < inputSize) {
                frameSize = inputSize;
            }
        }
        if (state->useable != 0) {
            u16 inputSize = SF.GetAlienVirtualTableEntry(state->useable, StopUseOffset)->m_lInputSize;
            if (frameSize < inputSize) {
                frameSize = inputSize;
            }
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
        approach->target = variables->table;
        approach->approachOverride = NULL;
        approach->useFollowupApproach = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->approachResult = ((ApproachArguments *)pFrame->m_pNextVariables)->movementResult;
        state->useable = SF.FindScriptStateByRef(variables->table, "alllevels.useable.useable_object");
        controller = SF.GetAlienVirtualTableEntry(state->useable, StartUseOffset);
        if (state->useable != 0) {
            u16 inputSize = controller->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
            }
        }
        ((volatile StartUseArguments *)pFrame->m_pNextVariables)->user = SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
        return __ob_rt_alien_call(pSS, state->useable, pFrame, 3, controller);
    case 3:
        vframe->used = ((const StartUseArguments *)pFrame->m_pNextVariables)->result;
        controller = SF.GetAlienVirtualTableEntry(state->useable, StopUseOffset);
        if (state->useable != 0) {
            u16 inputSize = controller->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
            }
        }
        ((volatile StopUseArguments *)pFrame->m_pNextVariables)->root = SF.GetRootScriptStateRef();
        return __ob_rt_alien_call(pSS, state->useable, pFrame, 4, controller);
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    M10_M10_Pokerplayer_RandomIntInRange_Frame M10_M10_Pokerplayer_RandomIntInRange;
    M10_M10_Pokerplayer_ReactToLosingHand_Frame M10_M10_Pokerplayer_ReactToLosingHand;
    M10_M10_Pokerplayer_TakeCardFromDealer_Frame M10_M10_Pokerplayer_TakeCardFromDealer;
} M10_M10_Pokerplayer_PlaySeatedAnimation_Children;

f32 M10_M10_Pokerplayer_PlaySeatedAnimation(ScriptState *pSS) {
    volatile M10_M10_Pokerplayer_RandomIntInRange_Frame *next;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    LocalVarEntry *pFrame;
    M10_M10_Pokerplayer_PlaySeatedAnimation_Frame *frame;
    const volatile M10_M10_Pokerplayer_PlaySeatedAnimation_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    f32 result2;
    u32 resumeIndex;
    M10_M10_Pokerplayer_Variables *pScriptVariables;
    M10_M10_Pokerplayer_Variables *alienVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Pokerplayer_PlaySeatedAnimation_Frame *)pFrame;
    vframe = (const volatile M10_M10_Pokerplayer_PlaySeatedAnimation_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Pokerplayer_PlaySeatedAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Pokerplayer_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Pokerplayer_TakeCardFromDealer_fc);
        return SC_CONTINUE;
    case 2:
        frame->otherPlayerState = SF.FindScriptStateByRef(pScriptVariables->otherPlayer, "m10.m10_pokerplayer");
    case 3:
    case 4:
    case 13:
        result2 = 0.0f;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return result2;
        }
    case 5:
    case 6:
        if (!((*(ScriptFlagWord *)&pScriptVariables->pokerFlags).word & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
            pFrame->m_lFunctionIndex = 6;
            return SC_YIELD;
        }
        (*(ScriptFlagWord *)&pScriptVariables->pokerFlags).word &= ~2;
        next = (volatile M10_M10_Pokerplayer_RandomIntInRange_Frame *)pFrame->m_pNextVariables;
        next->minSec = 0;
        next->maxSec = 3;
        __ob_rt_call(pSS, pFrame, 7, &M10_M10_Pokerplayer_RandomIntInRange_fc);
        return SC_CONTINUE;
    case 7:
        frame->randomChoice = ((volatile M10_M10_Pokerplayer_RandomIntInRange_Frame *)pFrame->m_pNextVariables)->result;
        resumeIndex = 8;
        if (vframe->randomChoice == 0) {
            __ob_rt_call(pSS, pFrame, resumeIndex, &M10_M10_Pokerplayer_ReactToLosingHand_fc);
            return SC_CONTINUE;
        }
        pFrame->m_lFunctionIndex = 11;
        return 1.0f;
    case 8:
        pFrame->m_lFunctionIndex = 9;
        return 1.0f;
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M10_M10_Pokerplayer_TakeCardFromDealer_fc);
        return SC_CONTINUE;
    case 10:
    case 12:
        alien = SF.GetAlienScriptState(vframe->otherPlayerState);
        result2 = SC_TERMINATE;
        if (alien == NULL) {
            return result2;
        }
        alienVariables = alien->m_pScriptVariables;
        alienVariables->flag2B0_1 = 1;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 11:
        next2 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next2->clip = pScriptVariables->cardsBetAnim;
        next2->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 14:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Pokerplayer_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Pokerplayer_UnpackStaticResources(ScriptState *pSS) {
}
