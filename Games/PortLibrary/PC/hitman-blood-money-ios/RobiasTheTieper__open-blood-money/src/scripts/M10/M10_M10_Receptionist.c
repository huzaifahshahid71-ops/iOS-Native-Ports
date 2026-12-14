#include "openblood/decompiled.h"
#include "M10_M10_Civilian.h"
#include "Alllevels/Civilian.h"

#define M10_M10_RECEPTIONIST_VARIABLES \
    M10_M10_CIVILIAN_VARIABLES \
    union { \
        s32 checkInFlags; \
        struct { \
            u8 flag294_0 : 1; \
            u8 checkInConversationStarted : 1; \
            u8 flag294_2 : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF importedRef298; \
    REF importedRef29C; \
    REF keycardItem; \
    REF keycardPlacePos; \
    REF deskWaypoint; \
    REF activeItem; \
    REF dialogObj; \
    REF triggerObj; \
    anim giveAnim; \
    anim takeAnim; \
    REF hmStandPos; \
    anim talkAnim; \
    u8 unknown2C2[2];

typedef struct {
    M10_M10_RECEPTIONIST_VARIABLES
} M10_M10_Receptionist_Variables;
typedef char check_m10_m10_receptionist_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Receptionist_Variables) == 0x2c4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *state;
} M10_M10_Receptionist_SetIdleState_Frame;
typedef char check_m10_m10_receptionist_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Receptionist_SetIdleState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Receptionist_IsObjectInsideBox_Frame;
typedef char check_m10_m10_receptionist_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Receptionist_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seat;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_Frame;
typedef char check_m10_m10_receptionist_playidleanimationunlessindialog_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minSec;
    s32 maxSec;
    s32 randomValue;
} M10_M10_Receptionist_RandomIntInRange_Frame;
typedef char check_m10_m10_receptionist_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Receptionist_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF levelControl;
} M10_M10_Receptionist_UpdateCheckInAction_Frame;
typedef char check_m10_m10_receptionist_updatecheckinaction_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Receptionist_UpdateCheckInAction_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 equipRes : 1;
            u8 unequipRes : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 dialogStart;
    u8 unknown1C[12];
} M10_M10_Receptionist_CheckInConversationState_run_Frame;
typedef char check_m10_m10_receptionist_checkinconversationstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Receptionist_CheckInConversationState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 currenthitmansuit;
    s32 callResult;
} M10_M10_Receptionist_WaitAtDeskState_run_Frame;
typedef char check_m10_m10_receptionist_waitatdeskstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Receptionist_WaitAtDeskState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayIdleAnimationRange_fc;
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
extern const FUNCTIONCONTROLLER M10_M10_Civilian_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M10_M10_Civilian;
extern const STATECONTROLLER M10_M10_Civilian_root;
void M10_M10_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M10_M10_Receptionist_UpdateCheckInAction_fc;
const FUNCTIONCONTROLLER M10_M10_Receptionist_CheckInConversationState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Receptionist_CheckInConversationState_run_fc;
const STATECONTROLLER M10_M10_Receptionist_CheckInConversationState;
const FUNCTIONCONTROLLER M10_M10_Receptionist_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Receptionist_WaitAtDeskState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Receptionist_WaitAtDeskState_destroy_fc;
const FUNCTIONCONTROLLER M10_M10_Receptionist_WaitAtDeskState_run_fc;
const STATECONTROLLER M10_M10_Receptionist_WaitAtDeskState;
const FUNCTIONCONTROLLER M10_M10_Receptionist_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Receptionist_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_fc;
const FUNCTIONCONTROLLER M10_M10_Receptionist_root_run_fc;
const STATECONTROLLER M10_M10_Receptionist_root;
const FUNCTIONCONTROLLER M10_M10_Receptionist_SetIdleState_fc;
f32 M10_M10_Receptionist_UpdateCheckInAction(ScriptState *pSS);
f32 M10_M10_Receptionist_CheckInConversationState_destroy(ScriptState *pSS);
f32 M10_M10_Receptionist_CheckInConversationState_run(ScriptState *pSS);
f32 M10_M10_Receptionist_root_enter(ScriptState *pSS);
void M10_M10_Receptionist_Imports(ScriptState *pSS);
f32 M10_M10_Receptionist_WaitAtDeskState_enter(ScriptState *pSS);
f32 M10_M10_Receptionist_WaitAtDeskState_destroy(ScriptState *pSS);
void M10_M10_Receptionist_WaitAtDeskState_on_m10_talk(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Receptionist_WaitAtDeskState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Receptionist_WaitAtDeskState_run(ScriptState *pSS);
f32 M10_M10_Receptionist_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Receptionist_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Receptionist_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Receptionist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog(ScriptState *pSS);
f32 M10_M10_Receptionist_root_run(ScriptState *pSS);
void M10_M10_Receptionist_StaticImports(ScriptState *pSS);
void M10_M10_Receptionist_Initialize(void);
f32 M10_M10_Receptionist_SetIdleState(ScriptState *pSS);
void M10_M10_Receptionist_UnpackResources(ScriptState *pSS);
void M10_M10_Receptionist_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Receptionist_functions[] = {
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
    &Alllevels_Human_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &Alllevels_Human_OnStandUp_fc,
    &Alllevels_Human_SaveInterruptedState_fc,
    &Alllevels_Human_PressButton_fc,
    &Alllevels_Human_AskForHelp_fc,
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
    &M10_M10_Receptionist_IsObjectInsideBox_fc,
    &M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Receptionist_virtual_states[] = {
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
    &M10_M10_Receptionist_CheckInConversationState,
};
const FUNCTIONCONTROLLER M10_M10_Receptionist_UpdateCheckInAction_fc = { M10_M10_Receptionist_UpdateCheckInAction, sizeof(M10_M10_Receptionist_UpdateCheckInAction_Frame), SC_LOCALS_SIZE(M10_M10_Receptionist_UpdateCheckInAction_Frame, levelControl), 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_CheckInConversationState_destroy_fc = { M10_M10_Receptionist_CheckInConversationState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_CheckInConversationState_run_fc = { M10_M10_Receptionist_CheckInConversationState_run, sizeof(M10_M10_Receptionist_CheckInConversationState_run_Frame), SC_LOCALS_SIZE(M10_M10_Receptionist_CheckInConversationState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_root_enter_fc = { M10_M10_Receptionist_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_WaitAtDeskState_enter_fc = { M10_M10_Receptionist_WaitAtDeskState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_WaitAtDeskState_destroy_fc = { M10_M10_Receptionist_WaitAtDeskState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_WaitAtDeskState_run_fc = { M10_M10_Receptionist_WaitAtDeskState_run, sizeof(M10_M10_Receptionist_WaitAtDeskState_run_Frame), SC_LOCALS_SIZE(M10_M10_Receptionist_WaitAtDeskState_run_Frame, currenthitmansuit), 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_RandomIntInRange_fc = { M10_M10_Receptionist_RandomIntInRange, sizeof(M10_M10_Receptionist_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Receptionist_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_IsObjectInsideBox_fc = { M10_M10_Receptionist_IsObjectInsideBox, sizeof(M10_M10_Receptionist_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Receptionist_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_fc = { M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog, sizeof(M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Receptionist_root_run_fc = { M10_M10_Receptionist_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Receptionist_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Receptionist_SetIdleState_Frame, state), SC_MEMBER_END(M10_M10_Receptionist_SetIdleState_Frame, state), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Receptionist_SetIdleState_fc = { M10_M10_Receptionist_SetIdleState, sizeof(M10_M10_Receptionist_SetIdleState_Frame), 0, M10_M10_Receptionist_SetIdleState_fc_strings };
const STATECONTROLLER M10_M10_Receptionist_root = { &M10_M10_Receptionist_root_run_fc, &M10_M10_Receptionist_root_enter_fc, 0, 0, M10_M10_Receptionist_functions, 1, 6, &M10_M10_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Receptionist_CheckInConversationState = { &M10_M10_Receptionist_CheckInConversationState_run_fc, 0, &M10_M10_Receptionist_CheckInConversationState_destroy_fc, 0, M10_M10_Receptionist_functions, 2, 6, &M10_M10_Receptionist_root, 0 };
const STATECONTROLLER M10_M10_Receptionist_WaitAtDeskState = { &M10_M10_Receptionist_WaitAtDeskState_run_fc, &M10_M10_Receptionist_WaitAtDeskState_enter_fc, &M10_M10_Receptionist_WaitAtDeskState_destroy_fc, M10_M10_Receptionist_WaitAtDeskState_messages, M10_M10_Receptionist_functions, 2, 6, &M10_M10_Receptionist_root, 0 };
static const SCRIPTIMPORT M10_M10_Receptionist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Receptionist_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Receptionist = {
    "M10_M10_Receptionist",
    sizeof(M10_M10_Receptionist_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Receptionist_root,
    &__ob_script_M10_M10_Civilian,
    M10_M10_Receptionist_virtual_states,
    M10_M10_Receptionist_ProcessMessage,
    M10_M10_Receptionist_Initialize,
    M10_M10_Receptionist_statics,
    M10_M10_Receptionist_Imports,
    M10_M10_Receptionist_StaticImports,
    M10_M10_Receptionist_UnpackResources,
    M10_M10_Receptionist_UnpackStaticResources,
    M10_M10_Receptionist_properties
};

f32 M10_M10_Receptionist_UpdateCheckInAction(ScriptState *pSS) {
    enum {
        RECEPTIONIST_CheckingIn = 2,
        RECEPTIONIST_CheckInOffered = 4,
        LEVELCONTROL_StaffActionAvailable = 0x20
    };
    typedef struct {
        u32 beforeFlags;
        u32 flags;
    } LevelControlVariables;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Receptionist_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Receptionist_UpdateCheckInAction_Frame *frame = (M10_M10_Receptionist_UpdateCheckInAction_Frame *)pFrame;
    const volatile M10_M10_Receptionist_UpdateCheckInAction_Frame *saved = (const volatile M10_M10_Receptionist_UpdateCheckInAction_Frame *)pFrame;
    ScriptState *levelControl;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->levelControl = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m10.m10_levelcontrol");
        levelControl = SF.GetAlienScriptState(saved->levelControl);
        if (levelControl == NULL) {
            return SC_TERMINATE;
        }
        if ((variables->checkInFlags & (RECEPTIONIST_CheckingIn | RECEPTIONIST_CheckInOffered)) == RECEPTIONIST_CheckInOffered && (((const LevelControlVariables *)levelControl->m_pScriptVariables)->flags & LEVELCONTROL_StaffActionAvailable)) {
            SF.SendCommand(pSS->m_rThis, MSG_actionshow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        } else {
            SF.SendCommand(pSS->m_rThis, MSG_actionhide, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 2:
    case 3:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Receptionist_CheckInConversationState_destroy(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Dialog__Stopdialog();
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_Frame M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog;
    M10_M10_Receptionist_SetIdleState_Frame M10_M10_Receptionist_SetIdleState;
    M10_M10_Receptionist_UpdateCheckInAction_Frame M10_M10_Receptionist_UpdateCheckInAction;
} M10_M10_Receptionist_CheckInConversationState_run_Children;

f32 M10_M10_Receptionist_CheckInConversationState_run(ScriptState *pSS) {
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 equipRes : 1;
        u8 unequipRes : 1;
        u8 : 6;
    } FrameBitFlags;
    typedef struct {
        LocalVarEntry header;
        u8 frameFlags;
        u8 pad15[3];
        f32 dialogStart;
        v3 hmPos;
    } ReceptionistFrame;
    typedef char check_rec_frame[(sizeof(void *) != 4 ||
                                     (SC_MEMBER_OFFSET(ReceptionistFrame, dialogStart) == 0x18 &&
                                         SC_MEMBER_OFFSET(ReceptionistFrame, hmPos) == 0x1C))
            ? 1
            : -1];
    typedef struct {
        u8 header[sizeof(LocalVarEntry)];
        u8 flag0 : 1;
        u8 : 7;
    } FlagBitView;
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        u8 pad15;
        anim clip;
    } PlayUbArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 from;
        f32 speed;
        f32 to;
        anim clip;
    } AnimSegArgs;
    typedef struct {
        LocalVarEntry header;
        struct {
            u8 result : 1;
            u8 : 7;
        } status;
        u8 pad15[3];
        REF actor;
        REF item;
    } EquipItemArgs;
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *state;
    } ChangeStateArgs;
    enum { ChildFrameSize = sizeof(M10_M10_Receptionist_CheckInConversationState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile FrameBitFlags *vframeBits = (volatile FrameBitFlags *)pFrame;
    M10_M10_Receptionist_Variables *variables = pSS->m_pScriptVariables;
    ReceptionistFrame *frame = (ReceptionistFrame *)pFrame;
    volatile ReceptionistFrame *vframe = (volatile ReceptionistFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(ChildFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->activeItem = variables->keycardItem;
        ScriptImports.Zgeom__Getposition(&frame->hmPos, variables->hmStandPos);
        variables->checkInConversationStarted = 1;
        ScriptImports.Dialog__Sethmposbeforedialog(&frame->hmPos);
        ScriptImports.Dialog__Startdialogex(variables->dialogObj, pSS->m_rThis, "/M10/Dialogue/HMChecksIn/M10_HMCI_", "HM", "WCF", 1, 1, 1, 1, 0);
        {
            volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
            args->clip = variables->talkAnim;
            ((volatile FlagBitView *)pFrame->m_pNextVariables)->flag0 = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
            return SC_CONTINUE;
        }
    case 2:
        vframe->dialogStart = ScriptImports.Engine__Gettime();
    case 3:
    case 4:
    case 6:
        if (ScriptImports.Dialog__Isplaying() != 0 && !(ScriptImports.Engine__Gettime() >= vframe->dialogStart + 5.0f)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.0f;
        }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 8: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        args->clip = variables->takeAnim;
        args->mode = ANIMCON_StopMatching;
        args->from = 0.0f;
        args->to = 11.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->keycardItem;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        vframeBits->equipRes = ((const EquipItemArgs *)args)->status.result;
        args->clip = variables->takeAnim;
        args->mode = ANIMCON_StopMatching;
        args->from = 11.0f;
        args->to = -1.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 11, &M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
        args->clip = variables->giveAnim;
        args->mode = ANIMCON_StopMatching;
        args->from = 0.0f;
        args->to = 22.0f;
        args->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 12, &M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_fc);
        return SC_CONTINUE;
    }
    case 12: {
        volatile EquipItemArgs *args = (volatile EquipItemArgs *)pFrame->m_pNextVariables;
        args->actor = pSS->m_rThis;
        args->item = variables->keycardItem;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 13:
        vframeBits->unequipRes = ((const EquipItemArgs *)pFrame->m_pNextVariables)->status.result;
        ScriptImports.Zgeom__Copyobjectposdir(variables->activeItem, variables->keycardPlacePos);
        {
            volatile AnimSegArgs *args = (volatile AnimSegArgs *)pFrame->m_pNextVariables;
            args->clip = variables->giveAnim;
            args->mode = ANIMCON_StopMatching;
            args->from = 22.0f;
            args->to = -1.0f;
            args->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 14, &M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_fc);
            return SC_CONTINUE;
        }
    case 14: {
        volatile PlayUbArgs *args = (volatile PlayUbArgs *)pFrame->m_pNextVariables;
        args->clip = variables->talkAnim;
        ((volatile FlagBitView *)pFrame->m_pNextVariables)->flag0 = 0;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 15:
    case 16:
    case 17:
    case 19:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 18)) {
                return 0.0f;
            }
        case 18:
            pFrame->m_lFunctionIndex = 19;
            return 0.0f;
        }
    case 20:
        SF.SendCommand(variables->triggerObj, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 21)) {
            return 0.0f;
        }
    case 21:
        variables->flag294_2 = 0;
        __ob_rt_call(pSS, pFrame, 22, &M10_M10_Receptionist_UpdateCheckInAction_fc);
        return SC_CONTINUE;
    case 22:
        ((volatile ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M10_M10_Receptionist_WaitAtDeskState;
        __ob_rt_call(pSS, pFrame, 23, &M10_M10_Receptionist_SetIdleState_fc);
        return SC_CONTINUE;
    case 23:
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
    M10_M10_Receptionist_SetIdleState_Frame M10_M10_Receptionist_SetIdleState;
} M10_M10_Receptionist_root_enter_Children;

f32 M10_M10_Receptionist_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Receptionist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Receptionist_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Receptionist_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag294_0 = 1;
        pScriptVariables->checkInConversationStarted = 0;
        pScriptVariables->flag294_2 = 0;
        pScriptVariables->takeAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PickUp_Keycard");
        pScriptVariables->giveAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Give_Keycard");
        pScriptVariables->talkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Talk_Listen/Talk_01");
        ScriptImports.Silevelcontrol__Subscribehitmanchangeclothes(pSS->m_rThis);
        ((M10_M10_Receptionist_SetIdleState_Frame *)pFrame->m_pNextVariables)->state = &M10_M10_Receptionist_WaitAtDeskState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Receptionist_SetIdleState_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Receptionist_Imports(ScriptState *pSS) {
    M10_M10_Receptionist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M10_M10_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->deskWaypoint, sizeof(pScriptVariables->deskWaypoint));
    SF.Input(&pScriptVariables->dialogObj, sizeof(pScriptVariables->dialogObj));
    SF.Input(&pScriptVariables->keycardItem, sizeof(pScriptVariables->keycardItem));
    SF.Input(&pScriptVariables->keycardPlacePos, sizeof(pScriptVariables->keycardPlacePos));
    SF.Input(&pScriptVariables->importedRef298, sizeof(pScriptVariables->importedRef298));
    SF.Input(&pScriptVariables->importedRef29C, sizeof(pScriptVariables->importedRef29C));
    SF.Input(&pScriptVariables->triggerObj, sizeof(pScriptVariables->triggerObj));
    SF.Input(&pScriptVariables->hmStandPos, sizeof(pScriptVariables->hmStandPos));
}

f32 M10_M10_Receptionist_WaitAtDeskState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Receptionist_WaitAtDeskState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Receptionist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Receptionist_UpdateCheckInAction_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Receptionist_UpdateCheckInAction_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flag294_2 = 0;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Receptionist_UpdateCheckInAction_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Receptionist_WaitAtDeskState_on_m10_talk(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M10_M10_Receptionist_CheckInConversationState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M10_M10_Receptionist_WaitAtDeskState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m10_talk:
        M10_M10_Receptionist_WaitAtDeskState_on_m10_talk(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M10_M10_Receptionist_UpdateCheckInAction_Frame M10_M10_Receptionist_UpdateCheckInAction;
} M10_M10_Receptionist_WaitAtDeskState_run_Children;

f32 M10_M10_Receptionist_WaitAtDeskState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Receptionist_WaitAtDeskState_run_Frame *frame;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *child;
    M10_M10_Receptionist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Receptionist_WaitAtDeskState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Receptionist_WaitAtDeskState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Receptionist_WaitAtDeskState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->deskWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->callResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        frame->currenthitmansuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        pScriptVariables->checkInFlags |= 4;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Receptionist_UpdateCheckInAction_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M10_M10_Receptionist_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Receptionist_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Receptionist_RandomIntInRange_Frame *vframe;
    s32 minSec2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Receptionist_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Receptionist_RandomIntInRange_Frame *)pFrame;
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

f32 M10_M10_Receptionist_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Receptionist_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Receptionist_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Receptionist_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Receptionist_IsObjectInsideBox_Frame *)pFrame;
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

void M10_M10_Receptionist_on_hitmanchangeclothes(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(M10_M10_Receptionist_UpdateCheckInAction_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 3, &M10_M10_Receptionist_UpdateCheckInAction_fc);
    SF.Free(callFrame);
}

void M10_M10_Receptionist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_hitmanchangeclothes:
        M10_M10_Receptionist_on_hitmanchangeclothes(pSS, msg, pData);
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

f32 M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog(ScriptState *pSS) {
    LocalVarEntry *next;
    LocalVarEntry *pFrame;
    const volatile M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Receptionist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Receptionist_PlayIdleAnimationUnlessInDialog_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *playback = (volatile Alllevels_Basefunc_PlayIdleAnimationRange_Frame *)next;
            playback->clip = vframe->clip;
            playback->playbackMode = vframe->seat;
            playback->from = vframe->from;
            playback->to = vframe->to;
            playback->speed = vframe->speed;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationRange_fc);
        return SC_CONTINUE;
    case 2:
        if (pScriptVariables->idleAnimation != 0) {
        case 3:
        case 4:
        case 6:
            if (!(pScriptVariables->status & BASEFUNC_STATUS_LINK_ANIM_ENDED) && ScriptImports.Dialog__Isplaying() != 0) {
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                pFrame->m_lFunctionIndex = 6;
                return 0.0f;
            } else {
            case 7:
resume_case_7:
                if (!(pScriptVariables->status & BASEFUNC_STATUS_LINK_ANIM_ENDED)) {
                    ScriptImports.Zlink__Stopallanims(pSS->m_rThis);
                }
                break;
            }
        }
        goto resume_case_7;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Receptionist_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Receptionist_root_enter_fc);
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

void M10_M10_Receptionist_StaticImports(ScriptState *pSS) {
}

void M10_M10_Receptionist_Initialize(void) {
}

f32 M10_M10_Receptionist_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Receptionist_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Receptionist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Receptionist_SetIdleState_Frame *)pFrame;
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
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->state;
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

void M10_M10_Receptionist_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Receptionist_UnpackStaticResources(ScriptState *pSS) {
}
