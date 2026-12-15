#include "openblood/decompiled.h"
#include "Alllevels/Armedbartender.h"
#include "Alllevels/Armed.h"
#include "module-support.h"
#include "Alllevels/Civilian.h"

#define M11_M11_TOPFLOORBARTENDER_VARIABLES \
    ALLLEVELS_ARMEDBARTENDER_VARIABLES \
    union { \
        u32 bartenderFlags2; \
        struct { \
            u8 flag2D8_0 : 1; \
            u8 : 7; \
            s8 talkVariant; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    u8 unknown2DC[4]; \
    REF importedRef2E0;

typedef struct {
    M11_M11_TOPFLOORBARTENDER_VARIABLES
} M11_M11_Topfloorbartender_Variables;
typedef char check_m11_m11_topfloorbartender_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Topfloorbartender_Variables) == 0x2e4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_ARMEDBARTENDER_SERVEDRINK_ARGUMENTS
} M11_M11_Topfloorbartender_ServeDrink_Frame;
typedef char check_m11_m11_topfloorbartender_servedrink_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Topfloorbartender_ServeDrink_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 line1Result;
    s32 line2Result;
    s32 line3Result;
    s32 line4Result;
    f32 randomRoll;
} M11_M11_Topfloorbartender_PlayPoliteBartenderLine_Frame;
typedef char check_m11_m11_topfloorbartender_playpolitebartenderline_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Topfloorbartender_PlayPoliteBartenderLine_Frame) == 0x28) ? 1 : -1];

extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_RunBartenderRoutine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_CheckReadyToServeGuest_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_CleanGlassWithCloth_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_RequestGlass_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armedbartender;
extern const STATECONTROLLER Alllevels_Armedbartender_root;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Armedbartender_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_WaitForHitmanTalkState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_WaitForHitmanTalkState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_WaitForHitmanTalkState_run_fc;
const STATECONTROLLER M11_M11_Topfloorbartender_WaitForHitmanTalkState;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_IdleState_enter_fc;
const STATECONTROLLER M11_M11_Topfloorbartender_IdleState;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_TalkToHitmanState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_TalkToHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_TalkToHitmanState_run_fc;
const STATECONTROLLER M11_M11_Topfloorbartender_TalkToHitmanState;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_F186_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_HandleDeath_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_PlayPoliteBartenderLine_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_FinishServing_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_GreetGuest_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_ServeDrink_fc;
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_root_run_fc;
const STATECONTROLLER M11_M11_Topfloorbartender_root;
f32 M11_M11_Topfloorbartender_root_enter(ScriptState *pSS);
void M11_M11_Topfloorbartender_Imports(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_WaitForHitmanTalkState_enter(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_WaitForHitmanTalkState_destroy(ScriptState *pSS);
void M11_M11_Topfloorbartender_WaitForHitmanTalkState_on_m11_talkbartenderheaven(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Topfloorbartender_WaitForHitmanTalkState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Topfloorbartender_WaitForHitmanTalkState_run(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_IdleState_enter(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_TalkToHitmanState_enter(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_TalkToHitmanState_destroy(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_TalkToHitmanState_run(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_F186(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_HandleDeath(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_PlayPoliteBartenderLine(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_FinishServing(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_GreetGuest(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_ServeDrink(ScriptState *pSS);
f32 M11_M11_Topfloorbartender_root_run(ScriptState *pSS);
void M11_M11_Topfloorbartender_StaticImports(ScriptState *pSS);
void M11_M11_Topfloorbartender_Initialize(void);
void M11_M11_Topfloorbartender_UnpackResources(ScriptState *pSS);
void M11_M11_Topfloorbartender_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Topfloorbartender_functions[] = {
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
    &M11_M11_Topfloorbartender_HandleDeath_fc,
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
    &M11_M11_Topfloorbartender_GreetGuest_fc,
    &M11_M11_Topfloorbartender_FinishServing_fc,
    &M11_M11_Topfloorbartender_ServeDrink_fc,
    &M11_M11_Topfloorbartender_F186_fc,
    &Alllevels_Armedbartender_RequestGlass_fc,
    &Alllevels_Armedbartender_CleanGlassWithCloth_fc,
    &Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc,
    &Alllevels_Armedbartender_CheckReadyToServeGuest_fc,
};
static const STATECONTROLLER *const M11_M11_Topfloorbartender_virtual_states[] = {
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
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_root_enter_fc = { M11_M11_Topfloorbartender_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_WaitForHitmanTalkState_enter_fc = { M11_M11_Topfloorbartender_WaitForHitmanTalkState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_WaitForHitmanTalkState_destroy_fc = { M11_M11_Topfloorbartender_WaitForHitmanTalkState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_WaitForHitmanTalkState_run_fc = { M11_M11_Topfloorbartender_WaitForHitmanTalkState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_IdleState_enter_fc = { M11_M11_Topfloorbartender_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_TalkToHitmanState_enter_fc = { M11_M11_Topfloorbartender_TalkToHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_TalkToHitmanState_destroy_fc = { M11_M11_Topfloorbartender_TalkToHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_TalkToHitmanState_run_fc = { M11_M11_Topfloorbartender_TalkToHitmanState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_F186_fc = { M11_M11_Topfloorbartender_F186, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_HandleDeath_fc = { M11_M11_Topfloorbartender_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_PlayPoliteBartenderLine_fc = { M11_M11_Topfloorbartender_PlayPoliteBartenderLine, sizeof(M11_M11_Topfloorbartender_PlayPoliteBartenderLine_Frame), SC_LOCALS_SIZE(M11_M11_Topfloorbartender_PlayPoliteBartenderLine_Frame, line1Result), 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_FinishServing_fc = { M11_M11_Topfloorbartender_FinishServing, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_GreetGuest_fc = { M11_M11_Topfloorbartender_GreetGuest, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_ServeDrink_fc = { M11_M11_Topfloorbartender_ServeDrink, sizeof(M11_M11_Topfloorbartender_ServeDrink_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Topfloorbartender_root_run_fc = { M11_M11_Topfloorbartender_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M11_M11_Topfloorbartender_root = { &M11_M11_Topfloorbartender_root_run_fc, &M11_M11_Topfloorbartender_root_enter_fc, 0, 0, M11_M11_Topfloorbartender_functions, 1, 7, &Alllevels_Armedbartender_root, 0 };
const STATECONTROLLER M11_M11_Topfloorbartender_WaitForHitmanTalkState = { &M11_M11_Topfloorbartender_WaitForHitmanTalkState_run_fc, &M11_M11_Topfloorbartender_WaitForHitmanTalkState_enter_fc, &M11_M11_Topfloorbartender_WaitForHitmanTalkState_destroy_fc, M11_M11_Topfloorbartender_WaitForHitmanTalkState_messages, M11_M11_Topfloorbartender_functions, 3, 7, &M11_M11_Topfloorbartender_IdleState, 0 };
const STATECONTROLLER M11_M11_Topfloorbartender_IdleState = { &SuspendState_run_fc, &M11_M11_Topfloorbartender_IdleState_enter_fc, 0, 0, M11_M11_Topfloorbartender_functions, 2, 7, &M11_M11_Topfloorbartender_root, 0 };
const STATECONTROLLER M11_M11_Topfloorbartender_TalkToHitmanState = { &M11_M11_Topfloorbartender_TalkToHitmanState_run_fc, &M11_M11_Topfloorbartender_TalkToHitmanState_enter_fc, &M11_M11_Topfloorbartender_TalkToHitmanState_destroy_fc, 0, M11_M11_Topfloorbartender_functions, 3, 7, &M11_M11_Topfloorbartender_IdleState, 0 };
static const SCRIPTIMPORT M11_M11_Topfloorbartender_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Topfloorbartender_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Topfloorbartender = {
    "M11_M11_Topfloorbartender",
    sizeof(M11_M11_Topfloorbartender_Variables),
    sizeof(Alllevels_Armed_StateVariables),
    &M11_M11_Topfloorbartender_root,
    &__ob_script_Alllevels_Armedbartender,
    M11_M11_Topfloorbartender_virtual_states,
    0,
    M11_M11_Topfloorbartender_Initialize,
    M11_M11_Topfloorbartender_statics,
    M11_M11_Topfloorbartender_Imports,
    M11_M11_Topfloorbartender_StaticImports,
    M11_M11_Topfloorbartender_UnpackResources,
    M11_M11_Topfloorbartender_UnpackStaticResources,
    M11_M11_Topfloorbartender_properties
};

f32 M11_M11_Topfloorbartender_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Topfloorbartender_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armedbartender_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag2D8_0 = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->ignoreNotoriety = 1;
        pScriptVariables->idleState = &M11_M11_Topfloorbartender_WaitForHitmanTalkState;
        pScriptVariables->talkVariant = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Topfloorbartender_Imports(ScriptState *pSS) {
    M11_M11_Topfloorbartender_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armedbartender_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2E0, sizeof(pScriptVariables->importedRef2E0));
}

f32 M11_M11_Topfloorbartender_WaitForHitmanTalkState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;
    M11_M11_Topfloorbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        SF.SendCommand(self, MSG_actionshow, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_WaitForHitmanTalkState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionhide, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M11_M11_Topfloorbartender_WaitForHitmanTalkState_on_m11_talkbartenderheaven(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Topfloorbartender_TalkToHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Topfloorbartender_WaitForHitmanTalkState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m11_talkbartenderheaven:
        M11_M11_Topfloorbartender_WaitForHitmanTalkState_on_m11_talkbartenderheaven(pSS, msg, pData);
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

f32 M11_M11_Topfloorbartender_WaitForHitmanTalkState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_RunBartenderRoutine_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_RunBartenderRoutine_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armedbartender_RunBartenderRoutine_fc);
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

f32 M11_M11_Topfloorbartender_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Topfloorbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_TalkToHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Topfloorbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->readyToServe = 0;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_TalkToHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Topfloorbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->talkVariant == 0) {
            pScriptVariables->talkVariant = 1;
        }
        pScriptVariables->readyToServe = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Topfloorbartender_TalkToHitmanState_run_Children;

f32 M11_M11_Topfloorbartender_TalkToHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s8 talkVariant;
    u32 self;
    M11_M11_Topfloorbartender_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Topfloorbartender_TalkToHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Topfloorbartender_TalkToHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        talkVariant = pScriptVariables->talkVariant;
        if (talkVariant == 0) {
            {
                volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        if (talkVariant == 1) {
            {
                volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
                args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
                args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
            }
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 7:
    case 14:
change_state:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Topfloorbartender_WaitForHitmanTalkState;
        __ob_rt_call_state(pSS, pFrame, 15, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Dialog__Startdialog(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman, "/M11/Dialogue/HeavenBartenderTalk1/M11_HBT1_", "ChefAsBar", "HM");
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
        } else {
            goto change_state;
        }
    case 8:
        ScriptImports.Dialog__Startdialog(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman, "/M11/Dialogue/HeavenBartenderTalk2/M11_HBT2_", "ChefAsBar", "HM");
    case 9:
    case 10:
    case 12:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 11)) {
                return 0.0f;
            }
        case 11:
            pFrame->m_lFunctionIndex = 12;
            return 0.2f;
        } else {
        case 13:
            self = pSS->m_rThis;
            SF.SendCommand(self, MSG_actionhide, NULL, self);
            if (__ob_rt_check_timeout(pSS, 14)) {
                return 0.0f;
            }
            goto change_state;
        }
        return 0.0f;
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

f32 M11_M11_Topfloorbartender_F186(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Topfloorbartender_PlayPoliteBartenderLine_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Topfloorbartender_PlayPoliteBartenderLine_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Topfloorbartender_PlayPoliteBartenderLine_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_HandleDeath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;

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
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionhide, NULL, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_PlayPoliteBartenderLine(ScriptState *pSS) {
    struct TopfloorBartenderVars {
        u8 pad_000[0x2B0];
        REF barPartner;
    };
    struct PartnerVars {
        u8 pad_000[SC_MEMBER_OFFSET(Alllevels_Civilian_Variables, gender)];
        s32 politeMode;
    };
    struct PoliteOnelinerFrame {
        LocalVarEntry header;
        s32 line1Result;
        s32 line2Result;
        s32 line3Result;
        s32 line4Result;
        volatile f32 randomRoll;
    };
    struct PlayOnelinerArgs {
        LocalVarEntry header;
        s32 result;
        const char *speechPath;
    };
    typedef char check_tfb_polite_layout[(sizeof(void *) != 4 || (sizeof(struct TopfloorBartenderVars) == 0x2B4 && sizeof(struct PartnerVars) == 0x290 && sizeof(struct PoliteOnelinerFrame) == 0x28 && sizeof(struct PlayOnelinerArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Topfloorbartender_Variables *vars = pSS->m_pScriptVariables;
    struct PoliteOnelinerFrame *frame = (struct PoliteOnelinerFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(struct PlayOnelinerArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct PlayOnelinerArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            break;
        }
        frame->randomRoll = ScriptImports.Engine__Random() * 3.0f;
        if (frame->randomRoll < 2.0f) {
            if (frame->randomRoll < 1.0f) {
                REF partnerRef = vars->guestScript;
                if (partnerRef != 0) {
                    ScriptState *partner = SF.GetAlienScriptState(partnerRef);
                    if (partner == NULL) {
                        return SC_TERMINATE;
                    }
                    if (((const struct PartnerVars *)partner->m_pScriptVariables)->politeMode == 1) {
                        ((struct PlayOnelinerArgs *)pFrame->m_pNextVariables)->speechPath =
                            "/M11/Oneliners/HeavenBartenderBeingPolite/M11_HBBP_01Bar";
                        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
                        return SC_CONTINUE;
                    } else {
                        ((struct PlayOnelinerArgs *)pFrame->m_pNextVariables)->speechPath =
                            "/M11/Oneliners/HeavenBartenderBeingPolite/M11_HBBP_02Bar";
                        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
                        return SC_CONTINUE;
                    }
                }
            } else {
                ((struct PlayOnelinerArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M11/Oneliners/HeavenBartenderBeingPolite/M11_HBBP_03Bar";
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else {
            ((struct PlayOnelinerArgs *)pFrame->m_pNextVariables)->speechPath =
                "/M11/Oneliners/HeavenBartenderBeingPolite/M11_HBBP_04Bar";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        frame->line1Result = ((const struct PlayOnelinerArgs *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        frame->line2Result = ((const struct PlayOnelinerArgs *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        frame->line3Result = ((const struct PlayOnelinerArgs *)pFrame->m_pNextVariables)->result;
        break;
    case 5:
        frame->line4Result = ((const struct PlayOnelinerArgs *)pFrame->m_pNextVariables)->result;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_FinishServing(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionshow, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_GreetGuest(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionhide, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_ServeDrink(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const volatile M11_M11_Topfloorbartender_ServeDrink_Frame *vframe = (const volatile M11_M11_Topfloorbartender_ServeDrink_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (((s8)vframe->option)) {
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/HeavenBartenderWithGuests1/M11_HBWG1_02Bar");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/HeavenBartenderWithGuests2/M11_HBWG2_02Bar");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/HeavenBartenderWithGuests3/M11_HBWG3_02Bar");
            break;
        case 4:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/HeavenBartenderWithGuests4/M11_HBWG4_02Bar");
            break;
        case 5:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/HeavenBartenderWithGuests5/M11_HBWG5_02Bar");
            break;
        case 6:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M11/Dialogue/HeavenBartenderWithGuests6/M11_HBWG6_02Bar");
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Topfloorbartender_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Topfloorbartender_root_enter_fc);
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

void M11_M11_Topfloorbartender_StaticImports(ScriptState *pSS) {
}

void M11_M11_Topfloorbartender_Initialize(void) {
}

void M11_M11_Topfloorbartender_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Topfloorbartender_UnpackStaticResources(ScriptState *pSS) {
}
