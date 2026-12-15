#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "Alllevels/Human.h"

#define M04_M04_THERAPIST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 therapistFlags; \
        struct { \
            u8 activated : 1; \
            u8 flag290_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 chatIndex; \
    f32 time2; \
    REF wardenChatSeat; \
    REF nurseChatSeat; \
    const STATECONTROLLER *stateBeforePerception; \
    sptr unknown2A8; \
    sptr unknown2AC; \
    REF wardenObj; \
    REF nurseObj;

typedef struct {
    M04_M04_THERAPIST_VARIABLES
} M04_M04_Therapist_Variables;
typedef char check_m04_m04_therapist_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Therapist_Variables) == 0x2b8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
    s32 speechResult;
} M04_M04_Therapist_InviteHitmanToTherapyState_run_Frame;
typedef char check_m04_m04_therapist_invitehitmantotherapystate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Therapist_InviteHitmanToTherapyState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 moveResult;
    u32 alienHumanRef;
} M04_M04_Therapist_ChatWithWardenState_run_Frame;
typedef char check_m04_m04_therapist_chatwithwardenstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Therapist_ChatWithWardenState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 moveResult;
    u32 alienHumanRef;
} M04_M04_Therapist_ChatWithNurseState_run_Frame;
typedef char check_m04_m04_therapist_chatwithnursestate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Therapist_ChatWithNurseState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitResult;
    u8 unknown15[3];
    s32 walkResult;
} M04_M04_Therapist_SitDownForWardenChatState_run_Frame;
typedef char check_m04_m04_therapist_sitdownforwardenchatstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Therapist_SitDownForWardenChatState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitResult;
    u8 unknown15[3];
    s32 walkResult;
} M04_M04_Therapist_SitDownForNurseChatState_run_Frame;
typedef char check_m04_m04_therapist_sitdownfornursechatstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Therapist_SitDownForNurseChatState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_root_enter_fc;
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
extern const SCRIPTCREATOR __ob_script_Alllevels_Civilian;
extern const STATECONTROLLER Alllevels_Civilian_root;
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
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M04_M04_Therapist_InviteHitmanToTherapyState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Therapist_InviteHitmanToTherapyState_run_fc;
const STATECONTROLLER M04_M04_Therapist_InviteHitmanToTherapyState;
const FUNCTIONCONTROLLER M04_M04_Therapist_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Therapist_ChatWithWardenState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Therapist_ChatWithWardenState_run_fc;
const STATECONTROLLER M04_M04_Therapist_ChatWithWardenState;
const FUNCTIONCONTROLLER M04_M04_Therapist_ChatWithNurseState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Therapist_ChatWithNurseState_run_fc;
const STATECONTROLLER M04_M04_Therapist_ChatWithNurseState;
const FUNCTIONCONTROLLER M04_M04_Therapist_SitDownForWardenChatState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Therapist_SitDownForWardenChatState_run_fc;
const STATECONTROLLER M04_M04_Therapist_SitDownForWardenChatState;
const FUNCTIONCONTROLLER M04_M04_Therapist_SitDownForNurseChatState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Therapist_SitDownForNurseChatState_run_fc;
const STATECONTROLLER M04_M04_Therapist_SitDownForNurseChatState;
const FUNCTIONCONTROLLER M04_M04_Therapist_StartNurseChatState_run_fc;
const STATECONTROLLER M04_M04_Therapist_StartNurseChatState;
const FUNCTIONCONTROLLER M04_M04_Therapist_RecoverFromUnconsciousness_fc;
const FUNCTIONCONTROLLER M04_M04_Therapist_root_run_fc;
const STATECONTROLLER M04_M04_Therapist_root;
const FUNCTIONCONTROLLER M04_M04_Therapist_state7_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Therapist_state7_run_fc;
const STATECONTROLLER M04_M04_Therapist_state7;
f32 M04_M04_Therapist_InviteHitmanToTherapyState_enter(ScriptState *pSS);
f32 M04_M04_Therapist_InviteHitmanToTherapyState_run(ScriptState *pSS);
f32 M04_M04_Therapist_root_enter(ScriptState *pSS);
void M04_M04_Therapist_Imports(ScriptState *pSS);
f32 M04_M04_Therapist_ChatWithWardenState_enter(ScriptState *pSS);
f32 M04_M04_Therapist_ChatWithWardenState_run(ScriptState *pSS);
f32 M04_M04_Therapist_ChatWithNurseState_enter(ScriptState *pSS);
f32 M04_M04_Therapist_ChatWithNurseState_run(ScriptState *pSS);
f32 M04_M04_Therapist_SitDownForWardenChatState_enter(ScriptState *pSS);
f32 M04_M04_Therapist_SitDownForWardenChatState_run(ScriptState *pSS);
f32 M04_M04_Therapist_SitDownForNurseChatState_enter(ScriptState *pSS);
f32 M04_M04_Therapist_SitDownForNurseChatState_run(ScriptState *pSS);
void M04_M04_Therapist_ChatWithWardenState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Therapist_ChatWithWardenState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Therapist_StartNurseChatState_run(ScriptState *pSS);
void M04_M04_Therapist_on_activate(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Therapist_RecoverFromUnconsciousness(ScriptState *pSS);
void M04_M04_Therapist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Therapist_root_run(ScriptState *pSS);
void M04_M04_Therapist_StaticImports(ScriptState *pSS);
void M04_M04_Therapist_Initialize(void);
void M04_M04_Therapist_UnpackResources(ScriptState *pSS);
void M04_M04_Therapist_UnpackStaticResources(ScriptState *pSS);
f32 M04_M04_Therapist_state7_enter(ScriptState *pSS);
f32 M04_M04_Therapist_state7_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Therapist_functions[] = {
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
    &M04_M04_Therapist_RecoverFromUnconsciousness_fc,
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
};
static const STATECONTROLLER *const M04_M04_Therapist_virtual_states[] = {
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
    &M04_M04_Therapist_StartNurseChatState,
};
const FUNCTIONCONTROLLER M04_M04_Therapist_InviteHitmanToTherapyState_enter_fc = { M04_M04_Therapist_InviteHitmanToTherapyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_InviteHitmanToTherapyState_run_fc = { M04_M04_Therapist_InviteHitmanToTherapyState_run, sizeof(M04_M04_Therapist_InviteHitmanToTherapyState_run_Frame), SC_LOCALS_SIZE(M04_M04_Therapist_InviteHitmanToTherapyState_run_Frame, followResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_root_enter_fc = { M04_M04_Therapist_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_ChatWithWardenState_enter_fc = { M04_M04_Therapist_ChatWithWardenState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_ChatWithWardenState_run_fc = { M04_M04_Therapist_ChatWithWardenState_run, sizeof(M04_M04_Therapist_ChatWithWardenState_run_Frame), SC_LOCALS_SIZE(M04_M04_Therapist_ChatWithWardenState_run_Frame, flags), 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_ChatWithNurseState_enter_fc = { M04_M04_Therapist_ChatWithNurseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_ChatWithNurseState_run_fc = { M04_M04_Therapist_ChatWithNurseState_run, sizeof(M04_M04_Therapist_ChatWithNurseState_run_Frame), SC_LOCALS_SIZE(M04_M04_Therapist_ChatWithNurseState_run_Frame, flags), 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_SitDownForWardenChatState_enter_fc = { M04_M04_Therapist_SitDownForWardenChatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_SitDownForWardenChatState_run_fc = { M04_M04_Therapist_SitDownForWardenChatState_run, sizeof(M04_M04_Therapist_SitDownForWardenChatState_run_Frame), SC_LOCALS_SIZE(M04_M04_Therapist_SitDownForWardenChatState_run_Frame, sitResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_SitDownForNurseChatState_enter_fc = { M04_M04_Therapist_SitDownForNurseChatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_SitDownForNurseChatState_run_fc = { M04_M04_Therapist_SitDownForNurseChatState_run, sizeof(M04_M04_Therapist_SitDownForNurseChatState_run_Frame), SC_LOCALS_SIZE(M04_M04_Therapist_SitDownForNurseChatState_run_Frame, sitResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_StartNurseChatState_run_fc = { M04_M04_Therapist_StartNurseChatState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_RecoverFromUnconsciousness_fc = { M04_M04_Therapist_RecoverFromUnconsciousness, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_root_run_fc = { M04_M04_Therapist_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_state7_enter_fc = { M04_M04_Therapist_state7_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Therapist_state7_run_fc = { M04_M04_Therapist_state7_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M04_M04_Therapist_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M04_M04_Therapist_Variables, stateBeforePerception), SC_MEMBER_END(M04_M04_Therapist_Variables, unknown2AC), FIXUP_END };
const STATECONTROLLER M04_M04_Therapist_root = { &M04_M04_Therapist_root_run_fc, &M04_M04_Therapist_root_enter_fc, 0, 0, M04_M04_Therapist_functions, 1, 5, &Alllevels_Civilian_root, M04_M04_Therapist_root_strings };
const STATECONTROLLER M04_M04_Therapist_InviteHitmanToTherapyState = { &M04_M04_Therapist_InviteHitmanToTherapyState_run_fc, &M04_M04_Therapist_InviteHitmanToTherapyState_enter_fc, 0, 0, M04_M04_Therapist_functions, 2, 5, &M04_M04_Therapist_root, 0 };
const STATECONTROLLER M04_M04_Therapist_ChatWithWardenState = { &M04_M04_Therapist_ChatWithWardenState_run_fc, &M04_M04_Therapist_ChatWithWardenState_enter_fc, 0, M04_M04_Therapist_ChatWithWardenState_messages, M04_M04_Therapist_functions, 3, 5, &M04_M04_Therapist_StartNurseChatState, 0 };
const STATECONTROLLER M04_M04_Therapist_ChatWithNurseState = { &M04_M04_Therapist_ChatWithNurseState_run_fc, &M04_M04_Therapist_ChatWithNurseState_enter_fc, 0, M04_M04_Therapist_ChatWithWardenState_messages, M04_M04_Therapist_functions, 3, 5, &M04_M04_Therapist_StartNurseChatState, 0 };
const STATECONTROLLER M04_M04_Therapist_SitDownForWardenChatState = { &M04_M04_Therapist_SitDownForWardenChatState_run_fc, &M04_M04_Therapist_SitDownForWardenChatState_enter_fc, 0, M04_M04_Therapist_ChatWithWardenState_messages, M04_M04_Therapist_functions, 3, 5, &M04_M04_Therapist_StartNurseChatState, 0 };
const STATECONTROLLER M04_M04_Therapist_SitDownForNurseChatState = { &M04_M04_Therapist_SitDownForNurseChatState_run_fc, &M04_M04_Therapist_SitDownForNurseChatState_enter_fc, 0, M04_M04_Therapist_ChatWithWardenState_messages, M04_M04_Therapist_functions, 3, 5, &M04_M04_Therapist_StartNurseChatState, 0 };
const STATECONTROLLER M04_M04_Therapist_StartNurseChatState = { &M04_M04_Therapist_StartNurseChatState_run_fc, 0, 0, M04_M04_Therapist_ChatWithWardenState_messages, M04_M04_Therapist_functions, 2, 5, &M04_M04_Therapist_root, 0 };
const STATECONTROLLER M04_M04_Therapist_state7 = { &M04_M04_Therapist_state7_run_fc, &M04_M04_Therapist_state7_enter_fc, 0, 0, M04_M04_Therapist_functions, 2, 5, &M04_M04_Therapist_root, 0 };
static const SCRIPTIMPORT M04_M04_Therapist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Therapist_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Therapist = {
    "M04_M04_Therapist",
    sizeof(M04_M04_Therapist_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M04_M04_Therapist_root,
    &__ob_script_Alllevels_Civilian,
    M04_M04_Therapist_virtual_states,
    M04_M04_Therapist_ProcessMessage,
    M04_M04_Therapist_Initialize,
    M04_M04_Therapist_statics,
    M04_M04_Therapist_Imports,
    M04_M04_Therapist_StaticImports,
    M04_M04_Therapist_UnpackResources,
    M04_M04_Therapist_UnpackStaticResources,
    M04_M04_Therapist_properties
};

f32 M04_M04_Therapist_InviteHitmanToTherapyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Therapist_InviteHitmanToTherapyState_run_Children;

f32 M04_M04_Therapist_InviteHitmanToTherapyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_InviteHitmanToTherapyState_run_Frame *frame;
    Alllevels_Basefunc_FollowObjectWalking_Frame *next;
    LocalVarEntry *child;
    const STATECONTROLLER *nextState;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Therapist_InviteHitmanToTherapyState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Therapist_InviteHitmanToTherapyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Therapist_InviteHitmanToTherapyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables;
        {
            Alllevels_Basefunc_FollowObjectWalking_Frame *args = (Alllevels_Basefunc_FollowObjectWalking_Frame *)next;
            args->stopDistance = -200.0f;
            args->target = Alllevels_Perceptionconverter_savedHitman;
        }
        *(SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
        return SC_CONTINUE;
    case 2:
        frame->followResult = ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            pScriptVariables->time2 = ScriptImports.Engine__Gettime();
            ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "M04/Oneliners/TherapistInvitesHMTherapy/M04_TIHMT_01Therapist";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
resume_previous_state:
        nextState = pScriptVariables->stateBeforePerception;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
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
    case 3:
        frame->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto resume_previous_state;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M04_M04_Therapist_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Therapist_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->stateBeforePerception = 0;
        pScriptVariables->time2 = -120.0f;
        pScriptVariables->flag290_1 = 1;
        pScriptVariables->unknown2A8 = 0;
        pScriptVariables->unknown2AC = 0;
        pScriptVariables->chatIndex = 0;
        pScriptVariables->activated = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Therapist_Imports(ScriptState *pSS) {
    M04_M04_Therapist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->nurseChatSeat, sizeof(pScriptVariables->nurseChatSeat));
    SF.Input(&pScriptVariables->wardenChatSeat, sizeof(pScriptVariables->wardenChatSeat));
    SF.Input(&pScriptVariables->nurseObj, sizeof(pScriptVariables->nurseObj));
    SF.Input(&pScriptVariables->wardenObj, sizeof(pScriptVariables->wardenObj));
}

f32 M04_M04_Therapist_ChatWithWardenState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Therapist_ChatWithWardenState_run_Children;

f32 M04_M04_Therapist_ChatWithWardenState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct TherapistVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *nextState;
        u8 pad_02C[0x268];
        s32 chatIndex;
        u8 pad_298[0x18];
        REF wardenObj;
        REF nurseObj;
    };
    struct AlienHumanVars {
        u8 pad_000[SC_MEMBER_OFFSET(Alllevels_Human_Variables, perception.level)];
        s32 busyState;
    };
    struct TherapistChatFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 moveResult;
        u32 alienHumanRef;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct FollowArgs {
        LocalVarEntry header;
        s32 result;
        f32 stopDist;
        REF target;
        sptr mode;
    };
    struct TwoActorDialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *prefix;
        const char *speaker1;
        const char *speaker2;
        u32 partnerScriptRef;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct TherapistVars) == 0x2B8 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct TherapistChatFrame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Therapist_Variables *vars = pSS->m_pScriptVariables;
    M04_M04_Therapist_ChatWithWardenState_run_Frame *frame = (M04_M04_Therapist_ChatWithWardenState_run_Frame *)pFrame;
    volatile M04_M04_Therapist_ChatWithWardenState_run_Frame *vframe = (volatile M04_M04_Therapist_ChatWithWardenState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M04_M04_Therapist_ChatWithWardenState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Therapist_ChatWithWardenState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ScriptState *partnerSS;
        frame->alienHumanRef = SF.FindScriptStateByRef(vars->nurseObj, "alllevels.human");
        partnerSS = SF.GetAlienScriptState(vframe->alienHumanRef);
        if (partnerSS == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zactor__Isawake(vars->wardenObj) != 0 &&
            ((struct AlienHumanVars *)partnerSS->m_pScriptVariables)->busyState == 0) {
            volatile struct FollowArgs *follow = (volatile struct FollowArgs *)pFrame->m_pNextVariables;
            follow->target = vars->wardenObj;
            follow->stopDist = -150.0f;
            follow->mode = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        }
leave_state:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M04_M04_Therapist_SitDownForNurseChatState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 2: {
        ScriptState *partnerSS;
        vframe->moveResult = ((struct FollowArgs *)pFrame->m_pNextVariables)->result;
        partnerSS = SF.GetAlienScriptState(vframe->alienHumanRef);
        if (partnerSS == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zactor__Isawake(vars->wardenObj) == 0 ||
            ((struct AlienHumanVars *)partnerSS->m_pScriptVariables)->busyState != 0) {
            goto leave_state;
        }
        vars->idleState = &M04_M04_Therapist_SitDownForNurseChatState;
        vars->chatIndex++;
        if (vars->chatIndex >= 3) {
            vars->chatIndex = 0;
        }
        switch (vars->chatIndex) {
        case 0: {
            struct TwoActorDialogArgs *dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            struct TwoActorDialogArgs *dlg2;
            dlg->prefix = "M04/Dialogue/TherapistWardenChat1/M04_TWC1_";
            dlg->partnerScriptRef = SF.FindScriptStateByRef(vars->wardenObj, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->speaker1 = "Therapist";
            dlg2->speaker2 = "Warden";
            ((FlagBits8 *)&dlg2->options)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        case 1: {
            struct TwoActorDialogArgs *dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            struct TwoActorDialogArgs *dlg2;
            dlg->prefix = "M04/Dialogue/TherapistWardenChat2/M04_TWC2_";
            dlg->partnerScriptRef = SF.FindScriptStateByRef(vars->wardenObj, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->speaker1 = "Therapist";
            dlg2->speaker2 = "Warden";
            ((FlagBits8 *)&dlg2->options)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        case 2: {
            struct TwoActorDialogArgs *dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            struct TwoActorDialogArgs *dlg2;
            dlg->prefix = "M04/Dialogue/TherapistWardenChat3/M04_TWC3_";
            dlg->partnerScriptRef = SF.FindScriptStateByRef(vars->wardenObj, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->speaker1 = "Warden";
            dlg2->speaker2 = "Therapist";
            ((FlagBits8 *)&dlg2->options)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        default:
            goto leave_state;
        }
    }
    case 3:
        vframe->flags = (vframe->flags & 0xFEU) | (((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result & 1U);
        goto leave_state;
    case 4:
        vframe->flags = (vframe->flags & 0xFDU) | ((((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result & 1U) << 1);
        goto leave_state;
    case 5:
        vframe->flags = (vframe->flags & 0xFBU) | ((((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result & 1U) << 2);
        goto leave_state;
    case 6:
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

f32 M04_M04_Therapist_ChatWithNurseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Therapist_ChatWithNurseState_run_Children;

f32 M04_M04_Therapist_ChatWithNurseState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct TherapistVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *nextState;
        u8 pad_02C[0x268];
        s32 chatIndex;
        u8 pad_298[0x18];
        REF wardenObj;
        REF nurseObj;
    };
    struct AlienHumanVars {
        u8 pad_000[SC_MEMBER_OFFSET(Alllevels_Human_Variables, perception.level)];
        s32 busyState;
    };
    struct TherapistChatFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 moveResult;
        u32 alienHumanRef;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct FollowArgs {
        LocalVarEntry header;
        s32 result;
        f32 stopDist;
        REF target;
        sptr mode;
    };
    struct TwoActorDialogArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        const char *prefix;
        const char *speaker1;
        const char *speaker2;
        u32 partnerScriptRef;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct TherapistVars) == 0x2B8 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct TherapistChatFrame) == 0x20 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Therapist_Variables *vars = pSS->m_pScriptVariables;
    M04_M04_Therapist_ChatWithNurseState_run_Frame *frame = (M04_M04_Therapist_ChatWithNurseState_run_Frame *)pFrame;
    volatile M04_M04_Therapist_ChatWithNurseState_run_Frame *vframe = (volatile M04_M04_Therapist_ChatWithNurseState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M04_M04_Therapist_ChatWithNurseState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Therapist_ChatWithNurseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ScriptState *partnerSS;
        frame->alienHumanRef = SF.FindScriptStateByRef(vars->nurseObj, "alllevels.human");
        partnerSS = SF.GetAlienScriptState(vframe->alienHumanRef);
        if (partnerSS == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zactor__Isawake(vars->nurseObj) != 0 &&
            ((struct AlienHumanVars *)partnerSS->m_pScriptVariables)->busyState == 0) {
            volatile struct FollowArgs *follow = (volatile struct FollowArgs *)pFrame->m_pNextVariables;
            follow->target = vars->nurseObj;
            follow->stopDist = -150.0f;
            follow->mode = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        }
leave_state:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M04_M04_Therapist_SitDownForWardenChatState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 2: {
        ScriptState *partnerSS;
        vframe->moveResult = ((struct FollowArgs *)pFrame->m_pNextVariables)->result;
        partnerSS = SF.GetAlienScriptState(vframe->alienHumanRef);
        if (partnerSS == NULL) {
            return SC_TERMINATE;
        }
        if (ScriptImports.Zactor__Isawake(vars->nurseObj) == 0 ||
            ((struct AlienHumanVars *)partnerSS->m_pScriptVariables)->busyState != 0) {
            goto leave_state;
        }
        vars->idleState = &M04_M04_Therapist_SitDownForWardenChatState;
        vars->chatIndex++;
        if (vars->chatIndex >= 3) {
            vars->chatIndex = 0;
        }
        switch (vars->chatIndex) {
        case 0: {
            struct TwoActorDialogArgs *dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            struct TwoActorDialogArgs *dlg2;
            dlg->prefix = "M04/Dialogue/TherapistNurseChat1/M04_TNC1_";
            dlg->partnerScriptRef = SF.FindScriptStateByRef(vars->nurseObj, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->speaker1 = "Therapist";
            dlg2->speaker2 = "Nurse";
            ((FlagBits8 *)&dlg2->options)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        case 1: {
            struct TwoActorDialogArgs *dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            struct TwoActorDialogArgs *dlg2;
            dlg->prefix = "M04/Dialogue/TherapistNurseChat2/M04_TNC2_";
            dlg->partnerScriptRef = SF.FindScriptStateByRef(vars->nurseObj, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->speaker1 = "Therapist";
            dlg2->speaker2 = "Nurse";
            ((FlagBits8 *)&dlg2->options)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        case 2: {
            struct TwoActorDialogArgs *dlg = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            struct TwoActorDialogArgs *dlg2;
            dlg->prefix = "M04/Dialogue/TherapistNurseChat3/M04_TNC3_";
            dlg->partnerScriptRef = SF.FindScriptStateByRef(vars->nurseObj, "alllevels.human");
            dlg2 = (struct TwoActorDialogArgs *)pFrame->m_pNextVariables;
            dlg2->speaker1 = "Nurse";
            dlg2->speaker2 = "Therapist";
            ((FlagBits8 *)&dlg2->options)->b0 = 1;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        default:
            goto leave_state;
        }
    }
    case 3:
        vframe->flags = (vframe->flags & 0xFEU) | (((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result & 1U);
        goto leave_state;
    case 4:
        vframe->flags = (vframe->flags & 0xFDU) | ((((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result & 1U) << 1);
        goto leave_state;
    case 5:
        vframe->flags = (vframe->flags & 0xFBU) | ((((struct TwoActorDialogArgs *)pFrame->m_pNextVariables)->result & 1U) << 2);
        goto leave_state;
    case 6:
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

f32 M04_M04_Therapist_SitDownForWardenChatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M04_M04_Therapist_SitDownForWardenChatState_run_Children;

f32 M04_M04_Therapist_SitDownForWardenChatState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_SitDownForWardenChatState_run_Frame *frame;
    volatile M04_M04_Therapist_SitDownForWardenChatState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    Alllevels_Human_SitDown_Frame *next2;
    LocalVarEntry *child;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Therapist_SitDownForWardenChatState_run_Frame *)pFrame;
    vframe = (volatile M04_M04_Therapist_SitDownForWardenChatState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Therapist_SitDownForWardenChatState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Therapist_SitDownForWardenChatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->wardenChatSeat);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->idleState = &M04_M04_Therapist_ChatWithWardenState;
        vframe->walkResult = (s32) * (u32 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Human_SitDown_Frame *vargs = (volatile Alllevels_Human_SitDown_Frame *)next2;
            vargs->duration = 0x14;
            vargs->postureArg = 0;
            vargs->staySeatedByte &= 0xFE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 3:
        vframe->sitResult = (frame->sitResult & 0xFE) | (*(u8 *)&((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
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

f32 M04_M04_Therapist_SitDownForNurseChatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M04_M04_Therapist_SitDownForNurseChatState_run_Children;

f32 M04_M04_Therapist_SitDownForNurseChatState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_SitDownForNurseChatState_run_Frame *frame;
    volatile M04_M04_Therapist_SitDownForNurseChatState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    Alllevels_Human_SitDown_Frame *next2;
    LocalVarEntry *child;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Therapist_SitDownForNurseChatState_run_Frame *)pFrame;
    vframe = (volatile M04_M04_Therapist_SitDownForNurseChatState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Therapist_SitDownForNurseChatState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Therapist_SitDownForNurseChatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->nurseChatSeat);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
        pScriptVariables->idleState = &M04_M04_Therapist_ChatWithNurseState;
        vframe->walkResult = (s32) * (u32 *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        {
            volatile Alllevels_Human_SitDown_Frame *vargs = (volatile Alllevels_Human_SitDown_Frame *)next2;
            vargs->duration = 0x14;
            vargs->postureArg = 0;
            vargs->staySeatedByte &= 0xFE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 3:
        vframe->sitResult = (frame->sitResult & 0xFE) | (*(u8 *)&((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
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

void M04_M04_Therapist_ChatWithWardenState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    f32 expiryTime;
    void (*process)(ScriptState *, u16, void *);
    M04_M04_Therapist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->type == ePerceptionType_HitmanVisible) && (ScriptImports.M04Levelcontrol__Ishmaspatient() != 0)) {
        expiryTime = pScriptVariables->time2 + 120.0f;
        if (expiryTime < ScriptImports.Engine__Gettime()) {
            pScriptVariables->stateBeforePerception = (const STATECONTROLLER *)pSS->m_pStateController;
            ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Therapist_InviteHitmanToTherapyState;
            __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
        }
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_7:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_7;
        }
    }
    SF.Free(stateFrame);
}

void M04_M04_Therapist_ChatWithWardenState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M04_M04_Therapist_ChatWithWardenState_on_perception(pSS, msg, pData);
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

f32 M04_M04_Therapist_StartNurseChatState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Therapist_SitDownForNurseChatState;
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

void M04_M04_Therapist_on_activate(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Therapist_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (!variables->activated) {
        variables->activated = 1;
        ((volatile ScriptStateChangeArguments *)frame)->target = &M04_M04_Therapist_StartNurseChatState;
        __ob_rt_call_state(pSS, frame, 3, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

f32 M04_M04_Therapist_RecoverFromUnconsciousness(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 25.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Therapist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_activate:
        M04_M04_Therapist_on_activate(pSS, msg, pData);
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

f32 M04_M04_Therapist_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Therapist_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Therapist_state7;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Therapist_StaticImports(ScriptState *pSS) {
}

void M04_M04_Therapist_Initialize(void) {
}

void M04_M04_Therapist_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Therapist_UnpackStaticResources(ScriptState *pSS) {
}

f32 M04_M04_Therapist_state7_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Therapist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Therapist_state7_run(ScriptState *pSS) {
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
