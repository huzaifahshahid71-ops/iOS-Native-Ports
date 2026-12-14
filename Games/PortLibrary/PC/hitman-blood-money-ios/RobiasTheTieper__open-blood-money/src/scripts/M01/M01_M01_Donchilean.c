#include "openblood/decompiled.h"
#include "Alllevels/Armed.h"
#include "payloads.h"

#define M01_M01_DONCHILEAN_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        s32 donFlags; \
        struct { \
            u8 hasBow : 1; \
            u8 hasCello : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF soundEmitter; \
    REF bowHome; \
    REF playSpot; \
    REF celloHome; \
    REF importedRef2B4; \
    REF list; \
    anim playLoopClip; \
    anim pickupClip; \
    anim putDownClip; \
    u8 unknown2C2[2]; \
    REF bow; \
    REF cello; \
    u32 controller;

typedef struct {
    M01_M01_DONCHILEAN_VARIABLES
} M01_M01_Donchilean_Variables;
typedef char check_m01_m01_donchilean_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Donchilean_Variables) == 0x2d0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 putDownFrame;
    s32 endFrame;
    s32 pickupFrame;
    s32 startFrame;
} M01_M01_Donchilean_PlaySeatedAnimation_Frame;
typedef char check_m01_m01_donchilean_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchilean_PlaySeatedAnimation_Frame) == 0x28) ? 1 : -1];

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
    u8 unknown18[16];
} M01_M01_Donchilean_SitAtTableState_run_Frame;
typedef char check_m01_m01_donchilean_sitattablestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Donchilean_SitAtTableState_run_Frame) == 0x28) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
extern const STATECONTROLLER Alllevels_Human_AttackTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MakeActorVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SaveInterruptedState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartEatingBites_fc;
extern const STATECONTROLLER Alllevels_Human_ConsumeItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayWaitingIdle_fc;
extern const STATECONTROLLER Alllevels_Human_DropRightHandItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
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
void Alllevels_Armed_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M01_M01_Donchilean_DropBowAndStopSound_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_DropCello_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_FollowPathState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_ResumePathState_run_fc;
const STATECONTROLLER M01_M01_Donchilean_ResumePathState;
const FUNCTIONCONTROLLER M01_M01_Donchilean_SitAtTableState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_SitAtTableState_run_fc;
const STATECONTROLLER M01_M01_Donchilean_SitAtTableState;
const FUNCTIONCONTROLLER M01_M01_Donchilean_FollowPathState_run_fc;
const STATECONTROLLER M01_M01_Donchilean_FollowPathState;
const FUNCTIONCONTROLLER M01_M01_Donchilean_SeatedState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_SeatedState_run_fc;
const STATECONTROLLER M01_M01_Donchilean_SeatedState;
const FUNCTIONCONTROLLER M01_M01_Donchilean_HandleDeath_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_OnStandUp_fc;
const FUNCTIONCONTROLLER M01_M01_Donchilean_root_run_fc;
const STATECONTROLLER M01_M01_Donchilean_root;
const FUNCTIONCONTROLLER M01_M01_Donchilean_PlaySeatedAnimation_fc;
f32 M01_M01_Donchilean_DropBowAndStopSound(ScriptState *pSS);
f32 M01_M01_Donchilean_DropCello(ScriptState *pSS);
f32 M01_M01_Donchilean_root_enter(ScriptState *pSS);
void M01_M01_Donchilean_Imports(ScriptState *pSS);
f32 M01_M01_Donchilean_FollowPathState_enter(ScriptState *pSS);
f32 M01_M01_Donchilean_ResumePathState_run(ScriptState *pSS);
f32 M01_M01_Donchilean_SitAtTableState_enter(ScriptState *pSS);
f32 M01_M01_Donchilean_SitAtTableState_run(ScriptState *pSS);
f32 M01_M01_Donchilean_FollowPathState_run(ScriptState *pSS);
f32 M01_M01_Donchilean_SeatedState_enter(ScriptState *pSS);
f32 M01_M01_Donchilean_SeatedState_run(ScriptState *pSS);
void M01_M01_Donchilean_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchilean_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchilean_on_enterzombiestate(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchilean_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Donchilean_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Donchilean_HandleDeath(ScriptState *pSS);
f32 M01_M01_Donchilean_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M01_M01_Donchilean_OnStandUp(ScriptState *pSS);
void M01_M01_Donchilean_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Donchilean_root_run(ScriptState *pSS);
void M01_M01_Donchilean_StaticImports(ScriptState *pSS);
void M01_M01_Donchilean_Initialize(void);
f32 M01_M01_Donchilean_PlaySeatedAnimation(ScriptState *pSS);
void M01_M01_Donchilean_UnpackResources(ScriptState *pSS);
void M01_M01_Donchilean_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Donchilean_functions[] = {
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
    &M01_M01_Donchilean_HandleDeath_fc,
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
    &M01_M01_Donchilean_PlaySeatedAnimation_fc,
    &M01_M01_Donchilean_DisableUpperBodyHoldAnimations_fc,
    &M01_M01_Donchilean_OnStandUp_fc,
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
    &M01_M01_Donchilean_DropBowAndStopSound_fc,
};
static const STATECONTROLLER *const M01_M01_Donchilean_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M01_M01_Donchilean_DropBowAndStopSound_fc = { M01_M01_Donchilean_DropBowAndStopSound, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_DropCello_fc = { M01_M01_Donchilean_DropCello, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_root_enter_fc = { M01_M01_Donchilean_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_FollowPathState_enter_fc = { M01_M01_Donchilean_FollowPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_ResumePathState_run_fc = { M01_M01_Donchilean_ResumePathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_SitAtTableState_enter_fc = { M01_M01_Donchilean_SitAtTableState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_SitAtTableState_run_fc = { M01_M01_Donchilean_SitAtTableState_run, sizeof(M01_M01_Donchilean_SitAtTableState_run_Frame), SC_LOCALS_SIZE(M01_M01_Donchilean_SitAtTableState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_FollowPathState_run_fc = { M01_M01_Donchilean_FollowPathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_SeatedState_enter_fc = { M01_M01_Donchilean_SeatedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_SeatedState_run_fc = { M01_M01_Donchilean_SeatedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_HandleDeath_fc = { M01_M01_Donchilean_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_DisableUpperBodyHoldAnimations_fc = { M01_M01_Donchilean_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_OnStandUp_fc = { M01_M01_Donchilean_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_root_run_fc = { M01_M01_Donchilean_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Donchilean_PlaySeatedAnimation_fc = { M01_M01_Donchilean_PlaySeatedAnimation, sizeof(M01_M01_Donchilean_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M01_M01_Donchilean_PlaySeatedAnimation_Frame, frameFlags), 0 };
const STATECONTROLLER M01_M01_Donchilean_root = { &M01_M01_Donchilean_root_run_fc, &M01_M01_Donchilean_root_enter_fc, 0, 0, M01_M01_Donchilean_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M01_M01_Donchilean_ResumePathState = { &M01_M01_Donchilean_ResumePathState_run_fc, 0, 0, 0, M01_M01_Donchilean_functions, 3, 6, &M01_M01_Donchilean_FollowPathState, 0 };
const STATECONTROLLER M01_M01_Donchilean_SitAtTableState = { &M01_M01_Donchilean_SitAtTableState_run_fc, &M01_M01_Donchilean_SitAtTableState_enter_fc, 0, 0, M01_M01_Donchilean_functions, 3, 6, &M01_M01_Donchilean_FollowPathState, 0 };
const STATECONTROLLER M01_M01_Donchilean_FollowPathState = { &M01_M01_Donchilean_FollowPathState_run_fc, &M01_M01_Donchilean_FollowPathState_enter_fc, 0, 0, M01_M01_Donchilean_functions, 2, 6, &M01_M01_Donchilean_root, 0 };
const STATECONTROLLER M01_M01_Donchilean_SeatedState = { &M01_M01_Donchilean_SeatedState_run_fc, &M01_M01_Donchilean_SeatedState_enter_fc, 0, 0, M01_M01_Donchilean_functions, 3, 6, &M01_M01_Donchilean_FollowPathState, 0 };
static const SCRIPTIMPORT M01_M01_Donchilean_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Donchilean_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Donchilean = {
    "M01_M01_Donchilean",
    sizeof(M01_M01_Donchilean_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &M01_M01_Donchilean_root,
    &__ob_script_Alllevels_Armed,
    M01_M01_Donchilean_virtual_states,
    M01_M01_Donchilean_ProcessMessage,
    M01_M01_Donchilean_Initialize,
    M01_M01_Donchilean_statics,
    M01_M01_Donchilean_Imports,
    M01_M01_Donchilean_StaticImports,
    M01_M01_Donchilean_UnpackResources,
    M01_M01_Donchilean_UnpackStaticResources,
    M01_M01_Donchilean_properties
};

f32 M01_M01_Donchilean_DropBowAndStopSound(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchilean_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
        ScriptImports.Item__Setforceunpickablebyhm(pScriptVariables->bow, 1);
        pScriptVariables->hasBow = 0;
        SF.SendCommand(pScriptVariables->soundEmitter, MSG_deactivate, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchilean_DropCello(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchilean_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
        ScriptImports.Item__Setforceunpickablebyhm(pScriptVariables->cello, 1);
        pScriptVariables->hasCello = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchilean_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Donchilean_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->hasCello = 0;
        pScriptVariables->hasBow = 0;
        pScriptVariables->pickupClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Play_Chello_Start");
        pScriptVariables->putDownClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Play_Chello_Stop");
        pScriptVariables->playLoopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Play_Chello");
        pScriptVariables->idleState = &M01_M01_Donchilean_FollowPathState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Donchilean_Imports(ScriptState *pSS) {
    M01_M01_Donchilean_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->list, sizeof(pScriptVariables->list));
    SF.Input(&pScriptVariables->cello, sizeof(pScriptVariables->cello));
    SF.Input(&pScriptVariables->bow, sizeof(pScriptVariables->bow));
    SF.Input(&pScriptVariables->celloHome, sizeof(pScriptVariables->celloHome));
    SF.Input(&pScriptVariables->bowHome, sizeof(pScriptVariables->bowHome));
    SF.Input(&pScriptVariables->playSpot, sizeof(pScriptVariables->playSpot));
    SF.Input(&pScriptVariables->importedRef2B4, sizeof(pScriptVariables->importedRef2B4));
    SF.Input(&pScriptVariables->soundEmitter, sizeof(pScriptVariables->soundEmitter));
}

f32 M01_M01_Donchilean_FollowPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 controller;
    M01_M01_Donchilean_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchilean_FollowPathState;
        controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
        pScriptVariables->controller = controller;
        ScriptImports.Pathfollower__Setexternalwaypointlist(controller, pScriptVariables->list);
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchilean_ResumePathState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchilean_FollowPathState;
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

f32 M01_M01_Donchilean_SitAtTableState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Donchilean_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Donchilean_SitAtTableState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PickUpItemWithRightHand_Frame Alllevels_Human_PickUpItemWithRightHand;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M01_M01_Donchilean_SitAtTableState_run_Children;

f32 M01_M01_Donchilean_SitAtTableState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum { DonChileanMoveNone } DonChileanMoveResult;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 actionFlags;
        u8 pad15[3];
        DonChileanMoveResult moveToSpotResult;
        DonChileanMoveResult moveToBowResult;
        DonChileanMoveResult moveToCelloResult;
        DonChileanMoveResult moveBackResult;
    } DonChileanState3Frame;
    typedef struct {
        LocalVarEntry header;
        DonChileanMoveResult moveResult;
        FlagBits8 flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF item;
    } PickUpItemArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        uptr item;
    } PickUpItemWithLeftHandArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 staySeated : 1; } options;
        u8 pad16[2];
        s32 postureArg;
        s32 duration;
    } PerformActivityArguments;
    enum { CallFrameSize = sizeof(M01_M01_Donchilean_SitAtTableState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Donchilean_Variables *vars = pSS->m_pScriptVariables;
    DonChileanState3Frame *frame = (DonChileanState3Frame *)pFrame;
    volatile DonChileanState3Frame *vframe = frame;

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
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->playSpot;
        move->callback = NULL;
        move->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveToSpotResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        if (30.0f < ScriptImports.Scene__Getdistancebetweenobjects(vars->celloHome, vars->cello)) {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->bow;
            move->callback = NULL;
            move->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            volatile PerformActivityArguments *act;
start_activity:
            act = (volatile PerformActivityArguments *)pFrame->m_pNextVariables;
            act->duration = 0;
            act->postureArg = 0;
            act->options.staySeated = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_SitDown_fc);
            return SC_CONTINUE;
        }
    case 3: {
        REF bow = vars->bow;
        vframe->moveToBowResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        ((volatile PickUpItemArguments *)pFrame->m_pNextVariables)->item = bow;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithRightHand_fc);
        return SC_CONTINUE;
    }
    case 4: {
        vframe->actionFlags.b0 = ((const PickUpItemArguments *)pFrame->m_pNextVariables)->result.b0;
        vars->hasBow = 1;
        {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->cello;
            move->callback = NULL;
            move->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    }
    case 5: {
        REF cello = vars->cello;
        vframe->moveToCelloResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        ((volatile PickUpItemWithLeftHandArgs *)pFrame->m_pNextVariables)->item = cello;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6: {
        vframe->actionFlags.b1 = ((const PickUpItemWithLeftHandArgs *)pFrame->m_pNextVariables)->result.b0;
        vars->hasCello = 1;
        {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->playSpot;
            move->callback = NULL;
            move->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    }
    case 7:
        vframe->moveBackResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        goto start_activity;
    case 8:
        vframe->actionFlags.b2 = ((const PerformActivityArguments *)pFrame->m_pNextVariables)->result.b0;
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

f32 M01_M01_Donchilean_FollowPathState_run(ScriptState *pSS) {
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

f32 M01_M01_Donchilean_SeatedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchilean_SeatedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Donchilean_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Donchilean_ResumePathState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

void M01_M01_Donchilean_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Donchilean_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hearingSuppressed = 1;
}

void M01_M01_Donchilean_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Donchilean_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hearingSuppressed = 0;
}

void M01_M01_Donchilean_on_enterzombiestate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    const SCRIPTCREATOR *parentCreator;
    void (*parentProcessMessage)(ScriptState *, u16, void *);
    M01_M01_Donchilean_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->donFlags & 1) {
        __ob_rt_call(pSS, callFrame, 5, &M01_M01_Donchilean_DropBowAndStopSound_fc);
    }
    if (pScriptVariables->donFlags & 2) {
        __ob_rt_call(pSS, callFrame, 6, &M01_M01_Donchilean_DropCello_fc);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_7:
        parentCreator = pSS->m_pMessageHandler->m_pParentCreator;
        parentProcessMessage = pSS->m_pMessageHandler->ProcessMessage;
        pSS->m_pMessageHandler = parentCreator;
        if (parentProcessMessage != NULL) {
            parentProcessMessage(pSS, msg, pData);
        } else if (parentCreator != NULL) {
            goto loop_7;
        }
    }
    SF.Free(callFrame);
}

void M01_M01_Donchilean_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        REF actor;
        REF suit;
    } VisibilityArguments;
    typedef char check_visibility_layout[(sizeof(void *) != 4 ||
                                             (sizeof(VisibilityArguments) == 0x1C &&
                                                 SC_MEMBER_OFFSET(VisibilityArguments, actor) == 0x14))
            ? 1
            : -1];
    const ScriptPerception *perception = pData;
    VisibilityArguments *arguments = SF.Alloc(sizeof(VisibilityArguments));
    if (arguments == NULL) {
        ZDebugBreak();
    }
    ePerceptionType type = perception->type;
    if (type == ePerceptionType_HitmanTrespasing && perception->level == eInterestlevel_Threatening) {
        ((Alllevels_Human_MakeActorVisible_Frame *)arguments)->actor = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, &arguments->header, 7, &Alllevels_Human_MakeActorVisible_fc);
        sc_forward_message(pSS, msg, pData);
    } else if (type != ePerceptionType_WeaponVisible) {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(arguments);
}

void M01_M01_Donchilean_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Donchilean_SitAtTableState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M01_M01_Donchilean_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Donchilean_Variables *pScriptVariables;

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
        if (pScriptVariables->donFlags & 1) {
            __ob_rt_call(pSS, pFrame, 2, &M01_M01_Donchilean_DropBowAndStopSound_fc);
            return SC_CONTINUE;
        }
    case 2:
        if (pScriptVariables->donFlags & 2) {
            __ob_rt_call(pSS, pFrame, 3, &M01_M01_Donchilean_DropCello_fc);
            return SC_CONTINUE;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchilean_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DisableUpperBodyHoldAnimations_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Donchilean_OnStandUp(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Donchilean_Variables *pScriptVariables;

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
        if (pScriptVariables->donFlags & 1) {
            __ob_rt_call(pSS, pFrame, 2, &M01_M01_Donchilean_DropBowAndStopSound_fc);
            return SC_CONTINUE;
        }
    case 2:
        if (pScriptVariables->donFlags & 2) {
            __ob_rt_call(pSS, pFrame, 3, &M01_M01_Donchilean_DropCello_fc);
            return SC_CONTINUE;
        }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Donchilean_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M01_M01_Donchilean_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M01_M01_Donchilean_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M01_M01_Donchilean_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_enterzombiestate:
        M01_M01_Donchilean_on_enterzombiestate(pSS, msg, pData);
        return;
    case MSG_perception:
        M01_M01_Donchilean_on_perception(pSS, msg, pData);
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

f32 M01_M01_Donchilean_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Donchilean_root_enter_fc);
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

void M01_M01_Donchilean_StaticImports(ScriptState *pSS) {
}

void M01_M01_Donchilean_Initialize(void) {
}

f32 M01_M01_Donchilean_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        u8 beforeActivity[SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, perception.level)];
        s32 activityState;
        u8 beforeFlags[SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, donFlags) - SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, perception.dress)];
        ScriptFlagWord celloFlags;
        REF soundEmitter;
        REF bowHome;
        u8 pad2AC[SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, celloHome) - SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, playSpot)];
        REF celloHome;
        u8 pad2B4[SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, playLoopClip) - SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, importedRef2B4)];
        anim playLoopClip;
        anim pickupClip;
        anim putDownClip;
        u8 pad2C2[SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, bow) - SC_MEMBER_OFFSET(M01_M01_Donchilean_Variables, unknown2C2)];
        REF bow;
        REF cello;
    } DonChileanVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 propFlags;
        u8 pad15[3];
        s32 putDownFrame;
        s32 endFrame;
        s32 pickupFrame;
        s32 startFrame;
    } DonChileanCelloFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } PropHandArguments;
    typedef char check_dc_f144_layout[(sizeof(void *) != 4 || (sizeof(DonChileanVariables) == 0x2CC && sizeof(DonChileanCelloFrame) == 0x28 && sizeof(PlayAnimArguments) == 0x1C && sizeof(PropHandArguments) == 0x20)) ? 1 : -1];
    enum { PlayOnce = 1,
        LoopAnimation = 5,
        DefaultStartFrame = 0x22,
        DefaultEndFrame = 0x40 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DonChileanVariables *vars = (DonChileanVariables *)pSS->m_pScriptVariables;
    DonChileanCelloFrame *frame = (DonChileanCelloFrame *)pFrame;
    volatile DonChileanCelloFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        typedef union {
            ScriptAnimationSegmentFrame view;
            ScriptStateTransitionFrame member0;
        } ScriptAnimationSegmentFrameCover;
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptAnimationSegmentFrameCover));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptAnimationSegmentFrameCover);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->activityState = 1;
        pSS->m_Flags &= (u16)~SC_DEFER_ASYNC_CALLS;
        if (!vars->celloFlags.bits.b1) {
            frame->startFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->pickupClip, eMeta_START);
            frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->pickupClip, eMeta_PICKUP);
            if (vframe->startFrame == -1) {
                frame->startFrame = DefaultStartFrame;
            }
            if (vframe->pickupFrame == -1) {
                frame->pickupFrame = DefaultEndFrame;
            }
            {
                volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
                seg->clip = vars->pickupClip;
                seg->mode = PlayOnce;
                seg->from = 0.0f;
                seg->to = (f32)vframe->startFrame;
                seg->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            }
        }
    case 6: {
        volatile PlayAnimArguments *loopArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
        loopArgs->clip = vars->playLoopClip;
        loopArgs->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile PropHandArguments *hand = (volatile PropHandArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = vars->cello;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 3: {
        vframe->propFlags.b2 = ((const PropHandArguments *)pFrame->m_pNextVariables)->result.b0;
        vars->celloFlags.bits.b1 = 1;
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->pickupClip;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->startFrame;
        seg->to = (f32)vframe->pickupFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile PropHandArguments *hand = (volatile PropHandArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = vars->bow;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 5: {
        vframe->propFlags.b3 = ((const PropHandArguments *)pFrame->m_pNextVariables)->result.b0;
        vars->celloFlags.bits.b0 = 1;
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->pickupClip;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->pickupFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 7:
        SF.SendCommand(vars->soundEmitter, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_activatesound, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 104.0f;
    case 10:
        frame->putDownFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->putDownClip, eMeta_PUT_DOWN);
        frame->endFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->putDownClip, eMeta_END);
        if (vframe->putDownFrame == -1) {
            frame->putDownFrame = DefaultStartFrame;
        }
        if (vframe->endFrame == -1) {
            frame->endFrame = DefaultEndFrame;
        }
        {
            volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
            seg->clip = vars->putDownClip;
            seg->mode = PlayOnce;
            seg->from = 0.0f;
            seg->to = (f32)vframe->putDownFrame;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
    case 11: {
        volatile PropHandArguments *hand = (volatile PropHandArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = vars->bow;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 12: {
        vframe->propFlags.b0 = ((const PropHandArguments *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Item__Setforceunpickablebyhm(vars->bow, 1);
        ScriptImports.Zgeom__Copyobjectposdir(vars->bow, vars->bowHome);
        vars->celloFlags.bits.b0 = 0;
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->putDownClip;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->putDownFrame;
        seg->to = (f32)vframe->endFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile PropHandArguments *hand = (volatile PropHandArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->item = vars->cello;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 14: {
        vframe->propFlags.b1 = ((const PropHandArguments *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Item__Setforceunpickablebyhm(vars->cello, 1);
        ScriptImports.Zgeom__Copyobjectposdir(vars->cello, vars->celloHome);
        vars->celloFlags.bits.b1 = 0;
        volatile ScriptAnimationSegmentFrame *seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->putDownClip;
        seg->mode = PlayOnce;
        seg->from = (f32)vframe->endFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 15:
        vars->activityState = 0;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M01_M01_Donchilean_SeatedState;
        __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 16:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Donchilean_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Donchilean_UnpackStaticResources(ScriptState *pSS) {
}
