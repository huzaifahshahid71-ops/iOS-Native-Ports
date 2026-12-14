#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M02_M02_DRINKINGVIPGUEST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 guestFlags; \
        struct { \
            u8 startsChat : 1; \
            u8 chatStarted : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF importedRef294; \
    REF importedRef298; \
    REF importedRef29C; \
    REF partner2; \
    ZSC_EVENT replyEvent; \
    anim sitDownFrontAnim; \
    u8 unknown2AE[2]; \
    ScriptArgumentWord waypoint;

typedef struct {
    M02_M02_DRINKINGVIPGUEST_VARIABLES
} M02_M02_Drinkingvipguest_Variables;
typedef char check_m02_m02_drinkingvipguest_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Drinkingvipguest_Variables) == 0x2b4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 conversationFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 topicIndex;
    s32 replySpeech4;
    s32 replySpeech5;
    s32 initSpeech1;
    s32 initSpeech2;
    s32 initSpeech3;
    s32 initSpeech4;
    s32 initSpeech5;
    s32 replySpeech1;
    s32 replySpeech2;
    s32 replySpeech3;
} M02_M02_Drinkingvipguest_HoldGuestConversation_Frame;
typedef char check_m02_m02_drinkingvipguest_holdguestconversation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M02_M02_Drinkingvipguest_WalkToWaypointState_run_Frame;
typedef char check_m02_m02_drinkingvipguest_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Drinkingvipguest_WalkToWaypointState_run_Frame) == 0x18) ? 1 : -1];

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

const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_HoldGuestConversation_fc;
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_root_run_fc;
const STATECONTROLLER M02_M02_Drinkingvipguest_root;
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_StartRandomConversation_fc;
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_ConversationState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_ConversationState_run_fc;
const STATECONTROLLER M02_M02_Drinkingvipguest_ConversationState;
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_WalkToWaypointState_run_fc;
const STATECONTROLLER M02_M02_Drinkingvipguest_WalkToWaypointState;
f32 M02_M02_Drinkingvipguest_root_enter(ScriptState *pSS);
void M02_M02_Drinkingvipguest_Imports(ScriptState *pSS);
void M02_M02_Drinkingvipguest_on_message_9cd(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Drinkingvipguest_on_message_9ce(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Drinkingvipguest_on_message_9cf(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Drinkingvipguest_on_message_9d0(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Drinkingvipguest_on_message_9d1(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Drinkingvipguest_on_message_9cc(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Drinkingvipguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Drinkingvipguest_HoldGuestConversation(ScriptState *pSS);
f32 M02_M02_Drinkingvipguest_root_run(ScriptState *pSS);
void M02_M02_Drinkingvipguest_StaticImports(ScriptState *pSS);
void M02_M02_Drinkingvipguest_Initialize(void);
f32 M02_M02_Drinkingvipguest_PlaySeatedAnimation(ScriptState *pSS);
f32 M02_M02_Drinkingvipguest_StartRandomConversation(ScriptState *pSS);
void M02_M02_Drinkingvipguest_UnpackResources(ScriptState *pSS);
void M02_M02_Drinkingvipguest_UnpackStaticResources(ScriptState *pSS);
f32 M02_M02_Drinkingvipguest_ConversationState_enter(ScriptState *pSS);
void M02_M02_Drinkingvipguest_ConversationState_on_evm02_viptalk(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Drinkingvipguest_ConversationState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Drinkingvipguest_ConversationState_run(ScriptState *pSS);
f32 M02_M02_Drinkingvipguest_WalkToWaypointState_enter(ScriptState *pSS);
f32 M02_M02_Drinkingvipguest_WalkToWaypointState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Drinkingvipguest_functions[] = {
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
    &M02_M02_Drinkingvipguest_PlaySeatedAnimation_fc,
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
    &M02_M02_Drinkingvipguest_StartRandomConversation_fc,
};
static const STATECONTROLLER *const M02_M02_Drinkingvipguest_virtual_states[] = {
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
    &M02_M02_Drinkingvipguest_ConversationState,
};
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_root_enter_fc = { M02_M02_Drinkingvipguest_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_HoldGuestConversation_fc = { M02_M02_Drinkingvipguest_HoldGuestConversation, sizeof(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame), SC_LOCALS_SIZE(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame, replySpeech4), 0 };
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_root_run_fc = { M02_M02_Drinkingvipguest_root_run, sizeof(LocalVarEntry), 0, 0 };
typedef struct {
    LocalVarEntry header;
    ScriptState *chatThread;
    ZSC_EVENT chat;
} M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame;
typedef char check_m02_m02_drinkingvipguest_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame) == 0x20) ? 1 : -1];
static unsigned short M02_M02_Drinkingvipguest_PlaySeatedAnimation_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame, chatThread), SC_MEMBER_END(M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame, chatThread), FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame, chat), SC_MEMBER_END(M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame, chat.pData), FIXUP_END };

typedef struct {
    LocalVarEntry header;
    f32 topicRoll;
    sptr replyResult5;
    sptr replyResult1;
    sptr replyResult2;
    sptr replyResult3;
    sptr replyResult4;
} M02_M02_Drinkingvipguest_StartRandomConversation_Frame;
typedef char check_m02_m02_drinkingvipguest_startrandomconversation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Drinkingvipguest_StartRandomConversation_Frame) == 0x2c) ? 1 : -1];

const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_PlaySeatedAnimation_fc = { M02_M02_Drinkingvipguest_PlaySeatedAnimation, sizeof(M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame, chatThread), M02_M02_Drinkingvipguest_PlaySeatedAnimation_fc_strings };
static unsigned short M02_M02_Drinkingvipguest_StartRandomConversation_fc_strings[] = { FIXUP_SCRIPTSTATES, SC_MEMBER_OFFSET(M02_M02_Drinkingvipguest_StartRandomConversation_Frame, replyResult5), SC_MEMBER_END(M02_M02_Drinkingvipguest_StartRandomConversation_Frame, replyResult4), FIXUP_END };
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_StartRandomConversation_fc = { M02_M02_Drinkingvipguest_StartRandomConversation, sizeof(M02_M02_Drinkingvipguest_StartRandomConversation_Frame), SC_LOCALS_SIZE(M02_M02_Drinkingvipguest_StartRandomConversation_Frame, topicRoll), M02_M02_Drinkingvipguest_StartRandomConversation_fc_strings };
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_ConversationState_enter_fc = { M02_M02_Drinkingvipguest_ConversationState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_ConversationState_run_fc = { M02_M02_Drinkingvipguest_ConversationState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_WalkToWaypointState_enter_fc = { M02_M02_Drinkingvipguest_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Drinkingvipguest_WalkToWaypointState_run_fc = { M02_M02_Drinkingvipguest_WalkToWaypointState_run, sizeof(M02_M02_Drinkingvipguest_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M02_M02_Drinkingvipguest_WalkToWaypointState_run_Frame, walkResult), 0 };
static unsigned short M02_M02_Drinkingvipguest_root_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M02_M02_Drinkingvipguest_Variables, replyEvent), SC_MEMBER_END(M02_M02_Drinkingvipguest_Variables, replyEvent.pData), FIXUP_END };
const STATECONTROLLER M02_M02_Drinkingvipguest_root = { &M02_M02_Drinkingvipguest_root_run_fc, &M02_M02_Drinkingvipguest_root_enter_fc, 0, 0, M02_M02_Drinkingvipguest_functions, 1, 5, &Alllevels_Civilian_root, M02_M02_Drinkingvipguest_root_strings };
const STATECONTROLLER M02_M02_Drinkingvipguest_ConversationState = { &M02_M02_Drinkingvipguest_ConversationState_run_fc, &M02_M02_Drinkingvipguest_ConversationState_enter_fc, 0, M02_M02_Drinkingvipguest_ConversationState_messages, M02_M02_Drinkingvipguest_functions, 2, 5, &M02_M02_Drinkingvipguest_root, 0 };
const STATECONTROLLER M02_M02_Drinkingvipguest_WalkToWaypointState = { &M02_M02_Drinkingvipguest_WalkToWaypointState_run_fc, &M02_M02_Drinkingvipguest_WalkToWaypointState_enter_fc, 0, 0, M02_M02_Drinkingvipguest_functions, 2, 5, &M02_M02_Drinkingvipguest_root, 0 };
static const SCRIPTIMPORT M02_M02_Drinkingvipguest_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Drinkingvipguest_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 topicIndex;
    u8 unknown4[56];
} M02_M02_Drinkingvipguest_ConversationState_Variables;
typedef char check_m02_m02_drinkingvipguest_conversationstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Drinkingvipguest_ConversationState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M02_M02_Drinkingvipguest_ConversationState_Variables conversationState;
    Alllevels_Civilian_StateVariables inherited;
} M02_M02_Drinkingvipguest_StateVariables;

const SCRIPTCREATOR __ob_script_M02_M02_Drinkingvipguest = {
    "M02_M02_Drinkingvipguest",
    sizeof(M02_M02_Drinkingvipguest_Variables),
    sizeof(M02_M02_Drinkingvipguest_StateVariables),
    &M02_M02_Drinkingvipguest_root,
    &__ob_script_Alllevels_Civilian,
    M02_M02_Drinkingvipguest_virtual_states,
    M02_M02_Drinkingvipguest_ProcessMessage,
    M02_M02_Drinkingvipguest_Initialize,
    M02_M02_Drinkingvipguest_statics,
    M02_M02_Drinkingvipguest_Imports,
    M02_M02_Drinkingvipguest_StaticImports,
    M02_M02_Drinkingvipguest_UnpackResources,
    M02_M02_Drinkingvipguest_UnpackStaticResources,
    M02_M02_Drinkingvipguest_properties
};



f32 M02_M02_Drinkingvipguest_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Drinkingvipguest_Variables *pScriptVariables;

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
        pScriptVariables->sitDownFrontAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitDownFront");
        pScriptVariables->chatStarted = 0;
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->idleState = &M02_M02_Drinkingvipguest_WalkToWaypointState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Drinkingvipguest_Imports(ScriptState *pSS) {
    u8 importedValue;
    M02_M02_Drinkingvipguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
    SF.Input(&pScriptVariables->waypoint, sizeof(pScriptVariables->waypoint));
    SF.Input(&pScriptVariables->importedRef29C, sizeof(pScriptVariables->importedRef29C));
    SF.Input(&pScriptVariables->importedRef298, sizeof(pScriptVariables->importedRef298));
    SF.Input(&pScriptVariables->importedRef294, sizeof(pScriptVariables->importedRef294));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->startsChat = importedValue;
}

void M02_M02_Drinkingvipguest_on_message_9cd(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)callFrame)->topicIndex = 1;
    *(volatile u8 *)&callFrame->conversationFlags = *(volatile u8 *)&callFrame->conversationFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0xB, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
    SF.Free(callFrame);
}

void M02_M02_Drinkingvipguest_on_message_9ce(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)callFrame)->topicIndex = 2;
    *(volatile u8 *)&callFrame->conversationFlags = *(volatile u8 *)&callFrame->conversationFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0xC, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
    SF.Free(callFrame);
}

void M02_M02_Drinkingvipguest_on_message_9cf(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)callFrame)->topicIndex = 3;
    *(volatile u8 *)&callFrame->conversationFlags = *(volatile u8 *)&callFrame->conversationFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0xD, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
    SF.Free(callFrame);
}

void M02_M02_Drinkingvipguest_on_message_9d0(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)callFrame)->topicIndex = 4;
    *(volatile u8 *)&callFrame->conversationFlags = *(volatile u8 *)&callFrame->conversationFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0xE, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
    SF.Free(callFrame);
}

void M02_M02_Drinkingvipguest_on_message_9d1(ScriptState *pSS, ZMSG msg, void *pData) {
    M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)callFrame)->topicIndex = 5;
    *(volatile u8 *)&callFrame->conversationFlags = *(volatile u8 *)&callFrame->conversationFlags & 0xFE;
    __ob_rt_call(pSS, &callFrame->header, 0xF, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
    SF.Free(callFrame);
}

void M02_M02_Drinkingvipguest_on_message_9cc(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;
    M02_M02_Drinkingvipguest_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    callFrame = SF.Alloc(sizeof(M02_M02_Drinkingvipguest_StartRandomConversation_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->chatStarted = 0;
    __ob_rt_call_any(pSS, callFrame, 0x10, &M02_M02_Drinkingvipguest_StartRandomConversation_fc);
    SF.Free(callFrame);
}

void M02_M02_Drinkingvipguest_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    u16 message;
    void (*process)(ScriptState *, u16, void *);

    message = msg;
    switch (message) {
    case MSG_m02_dialog1:
        M02_M02_Drinkingvipguest_on_message_9cd(pSS, message, pData);
        return;
    case MSG_m02_initiatechat:
        M02_M02_Drinkingvipguest_on_message_9cc(pSS, message, pData);
        return;
    case MSG_m02_dialog2:
        M02_M02_Drinkingvipguest_on_message_9ce(pSS, message, pData);
        return;
    case MSG_m02_dialog3:
        M02_M02_Drinkingvipguest_on_message_9cf(pSS, message, pData);
        return;
    case MSG_m02_dialog4:
        M02_M02_Drinkingvipguest_on_message_9d0(pSS, message, pData);
        return;
    case MSG_m02_dialog5:
        M02_M02_Drinkingvipguest_on_message_9d1(pSS, message, pData);
        return;
    default:
        if (pSS->m_pMessageHandler != NULL) {
loop_15:
            handler = pSS->m_pMessageHandler;
            parent = handler->m_pParentCreator;
            process = handler->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (process == NULL) {
                if (parent != NULL) {
                    goto loop_15;
                }
            } else {
                process(pSS, message, pData);
            }
        }
        return;
    }
}

f32 M02_M02_Drinkingvipguest_HoldGuestConversation(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 isInitiator;
        u8 pad15[3];
        volatile s32 topicIndex;
        s32 replySpeech4;
        s32 replySpeech5;
        s32 initSpeech1;
        s32 initSpeech2;
        s32 initSpeech3;
        s32 initSpeech4;
        s32 initSpeech5;
        s32 replySpeech1;
        s32 replySpeech2;
        s32 replySpeech3;
    } VipTalkFrame;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localePath;
    } SpeechArguments;
    typedef char check_drinkingvip_talk_layout[(sizeof(void *) != 4 || (sizeof(VipTalkFrame) == 0x44 && sizeof(SpeechArguments) == 0x1c)) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    VipTalkFrame *frame = (VipTalkFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(SpeechArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeechArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->isInitiator.b0) {
            switch (frame->topicIndex) {
            case 1:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Dialogue/BeenGrotto1/M02_BG1_01CPGMA";
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 2:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Dialogue/BeenGrotto2/M02_BG2_01CPGMA";
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 3:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/GuestSwimIdles/M02_GSI_01CPGMSwimA";
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 4:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/RandomGuestIdles/M02_RGI_02CPGM";
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 5:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/RandomGuestIdles/M02_RGI_01CPGM";
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else {
            switch (frame->topicIndex) {
            case 1:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Dialogue/BeenGrotto1/M02_BG1_02CPGMB";
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 2:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Dialogue/BeenGrotto2/M02_BG2_02CPGMB";
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 3:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/GuestSwimIdles/M02_GSI_02CPGMSwimB";
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 4:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/RandomGuestIdles/M02_RGI_03CPGM";
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 5:
                ((SpeechArguments *)pFrame->m_pNextVariables)->localePath =
                    "/M02/Oneliners/RandomGuestIdles/M02_RGI_04CPGM";
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        }
        break;
    case 2:
        frame->initSpeech1 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 3:
        frame->initSpeech2 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 4:
        frame->initSpeech3 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 5:
        frame->initSpeech4 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 6:
        frame->initSpeech5 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 7:
        frame->replySpeech1 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 8:
        frame->replySpeech2 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 9:
        frame->replySpeech3 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 10:
        frame->replySpeech4 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    case 11:
        frame->replySpeech5 = ((const SpeechArguments *)pFrame->m_pNextVariables)->speechId;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Drinkingvipguest_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Drinkingvipguest_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Drinkingvipguest_WalkToWaypointState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M02_M02_Drinkingvipguest_StaticImports(ScriptState *pSS) {
}

void M02_M02_Drinkingvipguest_Initialize(void) {
}

f32 M02_M02_Drinkingvipguest_PlaySeatedAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Drinkingvipguest_Variables *variables;
    volatile M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame *frame;
    volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *command;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (volatile M02_M02_Drinkingvipguest_PlaySeatedAnimation_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptDelayedCommandFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptDelayedCommandFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!variables->chatStarted && variables->startsChat) {
            variables->chatStarted = 1;
            frame->chat.pData = NULL;
            frame->chat.zmsg = MSG_m02_initiatechat;
            command = (volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables;
            command->target = pSS->m_rThis;
            command->event = frame->chat;
            command->delay = 40.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        frame->chatThread = ((volatile Alllevels_Basefunc_SendDelayedMessageInFork_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_SendDelayedMessageInFork_Frame Alllevels_Basefunc_SendDelayedMessageInFork;
    M02_M02_Drinkingvipguest_HoldGuestConversation_Frame M02_M02_Drinkingvipguest_HoldGuestConversation;
} M02_M02_Drinkingvipguest_StartRandomConversation_Children;

f32 M02_M02_Drinkingvipguest_StartRandomConversation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 topicRoll;
        volatile sptr replyResult5;
        volatile sptr replyResult1;
        volatile sptr replyResult2;
        volatile sptr replyResult3;
        volatile sptr replyResult4;
    } DrinkingVipF181Frame;
    typedef struct {
        LocalVarEntry header;
        u8 isInitiator;
        u8 pad15[3];
        s32 topicIndex;
    } VipTalkArguments;
    typedef struct {
        LocalVarEntry header;
        sptr threadResult;
        f32 delay;
        REF target;
        ZSC_EVENT event;
    } DelayedEventArguments;
    enum {
        CallFrameSize = sizeof(M02_M02_Drinkingvipguest_StartRandomConversation_Children),
        ReplyMsg1 = MSG_m02_dialog1,
        ReplyMsg2 = MSG_m02_dialog2,
        ReplyMsg3 = MSG_m02_dialog3,
        ReplyMsg4 = MSG_m02_dialog4,
        ReplyMsg5 = MSG_m02_dialog5
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M02_M02_Drinkingvipguest_Variables *vars = pSS->m_pScriptVariables;
    DrinkingVipF181Frame *frame = (DrinkingVipF181Frame *)pFrame;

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
        frame->topicRoll = ScriptImports.Engine__Random() * 5.0f;
        if (frame->topicRoll < 3.0f) {
            if (frame->topicRoll < 2.0f) {
                if (frame->topicRoll < 1.0f) {
                    volatile VipTalkArguments *talk = (volatile VipTalkArguments *)pFrame->m_pNextVariables;
                    ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)talk)->topicIndex = 1;
                    talk->isInitiator |= 1;
                    __ob_rt_call(pSS, pFrame, 2, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
                    return SC_CONTINUE;
                } else {
                    volatile VipTalkArguments *talk = (volatile VipTalkArguments *)pFrame->m_pNextVariables;
                    ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)talk)->topicIndex = 2;
                    talk->isInitiator |= 1;
                    __ob_rt_call(pSS, pFrame, 4, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
                    return SC_CONTINUE;
                }
            } else {
                volatile VipTalkArguments *talk = (volatile VipTalkArguments *)pFrame->m_pNextVariables;
                ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)talk)->topicIndex = 3;
                talk->isInitiator |= 1;
                __ob_rt_call(pSS, pFrame, 6, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
                return SC_CONTINUE;
            }
        } else {
            if (frame->topicRoll < 4.0f) {
                volatile VipTalkArguments *talk = (volatile VipTalkArguments *)pFrame->m_pNextVariables;
                ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)talk)->topicIndex = 4;
                talk->isInitiator |= 1;
                __ob_rt_call(pSS, pFrame, 8, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
                return SC_CONTINUE;
            } else {
                volatile VipTalkArguments *talk = (volatile VipTalkArguments *)pFrame->m_pNextVariables;
                ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)talk)->topicIndex = 5;
                talk->isInitiator |= 1;
                __ob_rt_call(pSS, pFrame, 10, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
                return SC_CONTINUE;
            }
        }
    case 2: {
        volatile DelayedEventArguments *ev = (volatile DelayedEventArguments *)pFrame->m_pNextVariables;
        vars->replyEvent.zmsg = ReplyMsg1;
        vars->replyEvent.pData = NULL;
        ev->target = vars->partner2;
        ev->event = vars->replyEvent;
        ev->delay = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->replyResult1 = ((const volatile DelayedEventArguments *)pFrame->m_pNextVariables)->threadResult;
        break;
    case 4: {
        volatile DelayedEventArguments *ev = (volatile DelayedEventArguments *)pFrame->m_pNextVariables;
        vars->replyEvent.zmsg = ReplyMsg2;
        vars->replyEvent.pData = NULL;
        ev->target = vars->partner2;
        ev->event = vars->replyEvent;
        ev->delay = 1.5f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->replyResult2 = ((const volatile DelayedEventArguments *)pFrame->m_pNextVariables)->threadResult;
        break;
    case 6: {
        volatile DelayedEventArguments *ev = (volatile DelayedEventArguments *)pFrame->m_pNextVariables;
        vars->replyEvent.zmsg = ReplyMsg3;
        vars->replyEvent.pData = NULL;
        ev->target = vars->partner2;
        ev->event = vars->replyEvent;
        ev->delay = 1.5f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    }
    case 7:
        frame->replyResult3 = ((const volatile DelayedEventArguments *)pFrame->m_pNextVariables)->threadResult;
        break;
    case 8: {
        volatile DelayedEventArguments *ev = (volatile DelayedEventArguments *)pFrame->m_pNextVariables;
        vars->replyEvent.zmsg = ReplyMsg4;
        vars->replyEvent.pData = NULL;
        ev->target = vars->partner2;
        ev->event = vars->replyEvent;
        ev->delay = 1.5f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    }
    case 9:
        frame->replyResult4 = ((const volatile DelayedEventArguments *)pFrame->m_pNextVariables)->threadResult;
        break;
    case 10: {
        volatile DelayedEventArguments *ev = (volatile DelayedEventArguments *)pFrame->m_pNextVariables;
        vars->replyEvent.zmsg = ReplyMsg5;
        vars->replyEvent.pData = NULL;
        ev->target = vars->partner2;
        ev->event = vars->replyEvent;
        ev->delay = 1.5f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_SendDelayedMessageInFork_fc);
        return SC_CONTINUE;
    }
    case 11:
        frame->replyResult5 = ((const volatile DelayedEventArguments *)pFrame->m_pNextVariables)->threadResult;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M02_M02_Drinkingvipguest_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Drinkingvipguest_UnpackStaticResources(ScriptState *pSS) {
}

f32 M02_M02_Drinkingvipguest_ConversationState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Drinkingvipguest_ConversationState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->topicIndex = 0;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Drinkingvipguest_ConversationState_on_evm02_viptalk(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_viptalk_Payload *payload = pData;
    ((M02_M02_Drinkingvipguest_ConversationState_Variables *)pSS->m_pStateVariables)->topicIndex = payload->topicIndex;
}

void M02_M02_Drinkingvipguest_ConversationState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_viptalk:
        M02_M02_Drinkingvipguest_ConversationState_on_evm02_viptalk(pSS, msg, pData);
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

f32 M02_M02_Drinkingvipguest_ConversationState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 isInitiator;
        u8 pad15[3];
        s32 topicIndex;
    } VipTalkArguments;
    typedef struct {
        REF sender;
        s32 topicIndex;
    } VipTalkMessage;
    enum { CallFrameSize = sizeof(M02_M02_Drinkingvipguest_HoldGuestConversation_Frame) };
    VipTalkMessage message;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M02_M02_Drinkingvipguest_Variables *vars = pSS->m_pScriptVariables;
    M02_M02_Drinkingvipguest_ConversationState_Variables *state = pSS->m_pStateVariables;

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
        if (vars->partner2 != 0) {
            s32 topic = (s32)(ScriptImports.Engine__Random() * 5.0f + 1.0f);
            volatile VipTalkArguments *talk = (volatile VipTalkArguments *)pFrame->m_pNextVariables;
            state->topicIndex = topic;
            ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)talk)->topicIndex = topic;
            talk->isInitiator |= 1;
            __ob_rt_call(pSS, pFrame, 2, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
            return SC_CONTINUE;
        }
    case 5:
    case 6:
    case 8:
        if (state->topicIndex == 0) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            pFrame->m_lFunctionIndex = 8;
            return 0.1f;
        }
    case 9: {
        s32 topic = state->topicIndex;
        volatile VipTalkArguments *talk = (volatile VipTalkArguments *)pFrame->m_pNextVariables;
        ((volatile M02_M02_Drinkingvipguest_HoldGuestConversation_Frame *)talk)->topicIndex = topic;
        talk->isInitiator &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 10, &M02_M02_Drinkingvipguest_HoldGuestConversation_fc);
        return SC_CONTINUE;
    }
    case 2:
        message.sender = pSS->m_rThis;
        message.topicIndex = state->topicIndex;
        SF.SendCommand(vars->partner2, MSG_evm02_viptalk, &message, message.sender);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return ScriptImports.Engine__Random() * 3.0f + 5.0f;
    case 10:
        state->topicIndex = 0;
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

f32 M02_M02_Drinkingvipguest_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Drinkingvipguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Drinkingvipguest_WalkToWaypointState;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Drinkingvipguest_WalkToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M02_M02_Drinkingvipguest_WalkToWaypointState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next;
    LocalVarEntry *child;
    M02_M02_Drinkingvipguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Drinkingvipguest_WalkToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->waypoint = SC_ARGUMENT_WORD(pScriptVariables->waypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->callFlags = *(volatile u8 *)&next->callFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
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
