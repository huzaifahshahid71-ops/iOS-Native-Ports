#include "openblood/decompiled.h"
#include "M08_Socializingtourist.h"
#include "Alllevels/Civilian.h"

#define M08_CHAMPAGNETOURIST_VARIABLES \
    M08_SOCIALIZINGTOURIST_VARIABLES \
    union { \
        s32 champagneFlags; \
        struct { \
            u8 flag398_0 : 1; \
            u8 flag398_1 : 1; \
            u8 flag398_2 : 1; \
            u8 insideCheckArea : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF wineGlass; \
    REF spotUsePoint; \
    REF importedRef3A4; \
    REF waiterSuit2; \
    REF waiterSuit4; \
    REF waiterSuit1; \
    REF waiterSuit3; \
    anim pickupGlassAnim; \
    anim putDownGlassAnim; \
    anim talkAnim; \
    anim waveAnim;

typedef struct {
    M08_CHAMPAGNETOURIST_VARIABLES
} M08_Champagnetourist_Variables;
typedef char check_m08_champagnetourist_variables[(sizeof(void *) != 4 || sizeof(M08_Champagnetourist_Variables) == 0x3c0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    M08_SOCIALIZINGTOURIST_ACCEPTTALKPARTNERREQUEST_ARGUMENTS
    u8 unknown1F;
} M08_Champagnetourist_AcceptTalkPartnerRequest_Frame;
typedef char check_m08_champagnetourist_accepttalkpartnerrequest_frame[(sizeof(void *) != 4 || sizeof(M08_Champagnetourist_AcceptTalkPartnerRequest_Frame) == 0x20) ? 1 : -1];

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
    s32 pickupKeyFrame;
    s32 putDownKeyFrame;
    REF currentSuit;
} M08_Champagnetourist_PlaySeatedAnimation_Frame;
typedef char check_m08_champagnetourist_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M08_Champagnetourist_PlaySeatedAnimation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M08_Champagnetourist_WalkToSpotState_run_Frame;
typedef char check_m08_champagnetourist_walktospotstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Champagnetourist_WalkToSpotState_run_Frame) == 0x18) ? 1 : -1];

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
} M08_Champagnetourist_GetStatusBit8_Frame;
typedef char check_m08_champagnetourist_getstatusbit8_frame[(sizeof(void *) != 4 || sizeof(M08_Champagnetourist_GetStatusBit8_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M08_Socializingtourist_root_enter_fc;
extern const FUNCTIONCONTROLLER M08_Socializingtourist_ClaimChatSpot_fc;
extern const FUNCTIONCONTROLLER M08_Socializingtourist_EnterIdle_fc;
extern const FUNCTIONCONTROLLER M08_Socializingtourist_OnStandUp_fc;
extern const SCRIPTCREATOR __ob_script_M08_Socializingtourist;
extern const STATECONTROLLER M08_Socializingtourist_root;
extern const FUNCTIONCONTROLLER M08_Socializingtourist_ComputePerceptionPriority_fc;
extern const STATECONTROLLER M08_Socializingtourist_FindChatPartnerState;
extern const FUNCTIONCONTROLLER M08_Socializingtourist_TurnToFacePartner_fc;
extern const STATECONTROLLER M08_Socializingtourist_ChatDialogueState;
extern const FUNCTIONCONTROLLER M08_Socializingtourist_UpdateDebugLineToPartner_fc;
extern const FUNCTIONCONTROLLER M08_Socializingtourist_AcceptTalkPartnerRequest_fc;
void M08_Socializingtourist_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Basefunc_GetStatusBit8_fc;
const FUNCTIONCONTROLLER M08_Champagnetourist_WalkToSpotState_enter_fc;
const FUNCTIONCONTROLLER M08_Champagnetourist_WalkToSpotState_run_fc;
const STATECONTROLLER M08_Champagnetourist_WalkToSpotState;
const FUNCTIONCONTROLLER M08_Champagnetourist_root_enter_fc;
const FUNCTIONCONTROLLER M08_Champagnetourist_root_run_fc;
const STATECONTROLLER M08_Champagnetourist_root;
const FUNCTIONCONTROLLER M08_Champagnetourist_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M08_Champagnetourist_AcceptTalkPartnerRequest_fc;
f32 Alllevels_Basefunc_GetStatusBit8(ScriptState *pSS);
f32 M08_Champagnetourist_WalkToSpotState_enter(ScriptState *pSS);
f32 M08_Champagnetourist_WalkToSpotState_run(ScriptState *pSS);
f32 M08_Champagnetourist_root_enter(ScriptState *pSS);
void M08_Champagnetourist_Imports(ScriptState *pSS);
void M08_Champagnetourist_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Champagnetourist_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Champagnetourist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Champagnetourist_root_run(ScriptState *pSS);
void M08_Champagnetourist_StaticImports(ScriptState *pSS);
void M08_Champagnetourist_Initialize(void);
f32 M08_Champagnetourist_PlaySeatedAnimation(ScriptState *pSS);
void M08_Champagnetourist_UnpackResources(ScriptState *pSS);
void M08_Champagnetourist_UnpackStaticResources(ScriptState *pSS);
f32 M08_Champagnetourist_AcceptTalkPartnerRequest(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_Champagnetourist_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &M08_Socializingtourist_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M08_Socializingtourist_EnterIdle_fc,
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
    &M08_Champagnetourist_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M08_Socializingtourist_OnStandUp_fc,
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
    &M08_Champagnetourist_AcceptTalkPartnerRequest_fc,
    &M08_Socializingtourist_TurnToFacePartner_fc,
    &M08_Socializingtourist_UpdateDebugLineToPartner_fc,
    &M08_Socializingtourist_ClaimChatSpot_fc,
};
static const STATECONTROLLER *const M08_Champagnetourist_virtual_states[] = {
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
    &M08_Socializingtourist_ChatDialogueState,
};
const FUNCTIONCONTROLLER Alllevels_Basefunc_GetStatusBit8_fc = { Alllevels_Basefunc_GetStatusBit8, sizeof(M08_Champagnetourist_GetStatusBit8_Frame), 0, 0 };
const FUNCTIONCONTROLLER M08_Champagnetourist_WalkToSpotState_enter_fc = { M08_Champagnetourist_WalkToSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Champagnetourist_WalkToSpotState_run_fc = { M08_Champagnetourist_WalkToSpotState_run, sizeof(M08_Champagnetourist_WalkToSpotState_run_Frame), SC_LOCALS_SIZE(M08_Champagnetourist_WalkToSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M08_Champagnetourist_root_enter_fc = { M08_Champagnetourist_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Champagnetourist_root_run_fc = { M08_Champagnetourist_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Champagnetourist_PlaySeatedAnimation_fc = { M08_Champagnetourist_PlaySeatedAnimation, sizeof(M08_Champagnetourist_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M08_Champagnetourist_PlaySeatedAnimation_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M08_Champagnetourist_AcceptTalkPartnerRequest_fc = { M08_Champagnetourist_AcceptTalkPartnerRequest, sizeof(M08_Champagnetourist_AcceptTalkPartnerRequest_Frame), SC_LOCALS_SIZE(M08_Champagnetourist_AcceptTalkPartnerRequest_Frame, unknown1F), 0 };
const STATECONTROLLER M08_Champagnetourist_root = { &M08_Champagnetourist_root_run_fc, &M08_Champagnetourist_root_enter_fc, 0, 0, M08_Champagnetourist_functions, 1, 6, &M08_Socializingtourist_root, 0 };
const STATECONTROLLER M08_Champagnetourist_WalkToSpotState = { &M08_Champagnetourist_WalkToSpotState_run_fc, &M08_Champagnetourist_WalkToSpotState_enter_fc, 0, 0, M08_Champagnetourist_functions, 2, 6, &M08_Champagnetourist_root, 0 };
static const SCRIPTIMPORT M08_Champagnetourist_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_Champagnetourist_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_Champagnetourist = {
    "M08_Champagnetourist",
    sizeof(M08_Champagnetourist_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M08_Champagnetourist_root,
    &__ob_script_M08_Socializingtourist,
    M08_Champagnetourist_virtual_states,
    M08_Champagnetourist_ProcessMessage,
    M08_Champagnetourist_Initialize,
    M08_Champagnetourist_statics,
    M08_Champagnetourist_Imports,
    M08_Champagnetourist_StaticImports,
    M08_Champagnetourist_UnpackResources,
    M08_Champagnetourist_UnpackStaticResources,
    M08_Champagnetourist_properties
};

f32 Alllevels_Basefunc_GetStatusBit8(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Champagnetourist_GetStatusBit8_Frame *frame;
    M08_Champagnetourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M08_Champagnetourist_GetStatusBit8_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = ((u32)pScriptVariables->status >> 8) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Champagnetourist_WalkToSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Champagnetourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M08_Champagnetourist_WalkToSpotState;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Champagnetourist_WalkToSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M08_Champagnetourist_WalkToSpotState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *next;
    LocalVarEntry *child;
    M08_Champagnetourist_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M08_Champagnetourist_WalkToSpotState_run_Frame *)pFrame;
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
        *(volatile SC_ARGUMENT_SLOT *)&next->waypoint = SC_ARGUMENT_WORD(pScriptVariables->spotUsePoint);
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

f32 M08_Champagnetourist_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Champagnetourist_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M08_Socializingtourist_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag398_2 = 0;
        pScriptVariables->flag398_1 = 0;
        pScriptVariables->flag398_0 = 0;
        pScriptVariables->insideCheckArea = 0;
        pScriptVariables->waveAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CallForWaiter");
        pScriptVariables->putDownGlassAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PutDown_KeyCard");
        pScriptVariables->pickupGlassAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/PullOut_KeyCard");
        pScriptVariables->talkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Talk_Listen/Sit_Talk_01");
        pScriptVariables->idleState = &M08_Champagnetourist_WalkToSpotState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_Champagnetourist_Imports(ScriptState *pSS) {
    M08_Champagnetourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M08_Socializingtourist_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef3A4, sizeof(pScriptVariables->importedRef3A4));
    SF.Input(&pScriptVariables->spotUsePoint, sizeof(pScriptVariables->spotUsePoint));
    SF.Input(&pScriptVariables->waiterSuit1, sizeof(pScriptVariables->waiterSuit1));
    SF.Input(&pScriptVariables->waiterSuit3, sizeof(pScriptVariables->waiterSuit3));
    SF.Input(&pScriptVariables->waiterSuit2, sizeof(pScriptVariables->waiterSuit2));
    SF.Input(&pScriptVariables->waiterSuit4, sizeof(pScriptVariables->waiterSuit4));
    SF.Input(&pScriptVariables->wineGlass, sizeof(pScriptVariables->wineGlass));
}

void M08_Champagnetourist_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Champagnetourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 1;
}

void M08_Champagnetourist_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Champagnetourist_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 0;
}

void M08_Champagnetourist_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M08_Champagnetourist_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M08_Champagnetourist_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M08_Champagnetourist_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_Champagnetourist_root_enter_fc);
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

void M08_Champagnetourist_StaticImports(ScriptState *pSS) {
}

void M08_Champagnetourist_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_SaveInterruptedState_Frame Alllevels_Human_SaveInterruptedState;
    M08_Champagnetourist_GetStatusBit8_Frame Alllevels_Basefunc_GetStatusBit8;
} M08_Champagnetourist_PlaySeatedAnimation_Children;

f32 M08_Champagnetourist_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ChampagneTouristVars {
        ScriptFlagWord baseFlags;
        u8 pad_04[SC_MEMBER_OFFSET(M08_Champagnetourist_Variables, seatedClip) - SC_MEMBER_OFFSET(M08_Champagnetourist_Variables, lastVisualFlags)];
        anim idleAnim;
        u8 pad_226[SC_MEMBER_OFFSET(M08_Champagnetourist_Variables, champagneFlags) - SC_MEMBER_OFFSET(M08_Champagnetourist_Variables, savedClip)];
        ScriptFlagWord wineFlags;
        REF wineGlass;
        u8 pad_3A0[SC_MEMBER_OFFSET(M08_Champagnetourist_Variables, waiterSuit2) - SC_MEMBER_OFFSET(M08_Champagnetourist_Variables, spotUsePoint)];
        REF waiterSuit2;
        REF waiterSuit4;
        REF waiterSuit1;
        REF waiterSuit3;
        anim pickupGlassAnim;
        anim putDownGlassAnim;
        anim talkAnim;
        anim waveAnim;
    };
    struct ChampagneFrame {
        LocalVarEntry header;
        u8 statusBits;
        u8 pad_15[3];
        s32 pickupKeyFrame;
        s32 putDownKeyFrame;
        REF currentSuit;
    };
    struct SetIdleAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct CheckExitArgs {
        LocalVarEntry header;
        u8 shouldExit;
    };
    struct UpperAnimArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    struct PlayAnimSegmentArgs {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    };
    struct DropItemArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct ChampagneTouristVars) == 0x3C0 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct ChampagneFrame) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ChampagneTouristVars *vars = (struct ChampagneTouristVars *)pSS->m_pScriptVariables;
    struct ChampagneFrame *frame = (struct ChampagneFrame *)pFrame;
    volatile struct ChampagneFrame *vframe = (volatile struct ChampagneFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Champagnetourist_PlaySeatedAnimation_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Champagnetourist_PlaySeatedAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct SetIdleAnimArgs *args = (volatile struct SetIdleAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->idleAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
    case 3:
    case 4:
    case 29:
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_GetStatusBit8_fc);
        return SC_CONTINUE;
    case 5:
        ((FlagBits8 *)&frame->statusBits)->b1 = ((FlagBits8 *)&((struct CheckExitArgs *)pFrame->m_pNextVariables)->shouldExit)->b0;
        if (((volatile FlagBits8 *)&frame->statusBits)->b1) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        if (vars->wineFlags.bits.b3) {
            frame->currentSuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            if (vframe->currentSuit == vars->waiterSuit1 || vframe->currentSuit == vars->waiterSuit2 || vframe->currentSuit == vars->waiterSuit3 || vframe->currentSuit == vars->waiterSuit4) {
                if (!vars->wineFlags.bits.b0) {
                    volatile struct UpperAnimArgs *animArgs;
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/CivilianCallsWaiter/Male03/M08_CCW_M3_01C");
                    animArgs = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = vars->waveAnim;
                    ((volatile FlagBits8 *)&animArgs->flags)->b0 = 0;
                    __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                    return SC_CONTINUE;
                }
            } else {
                if (!(vars->wineFlags.signedWord & 3)) {
                    volatile struct UpperAnimArgs *animArgs;
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/CivilianCallsWaiter/Male03/M08_CCW_M3_01C");
                    animArgs = (volatile struct UpperAnimArgs *)pFrame->m_pNextVariables;
                    animArgs->clip = vars->waveAnim;
                    ((volatile FlagBits8 *)&animArgs->flags)->b0 = 0;
                    __ob_rt_call(pSS, pFrame, 21, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                    return SC_CONTINUE;
                }
            }
        }
    case 20:
    case 27:
wait_next:
        pFrame->m_lFunctionIndex = 28;
        return 0.1f;
    case 7:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 400.0f && vars->baseFlags.bits.b15) {
            volatile struct PlayAnimSegmentArgs *animArgs;
            frame->pickupKeyFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->pickupGlassAnim, eMeta_PICKUP);
            if (vframe->pickupKeyFrame == -1) {
                frame->pickupKeyFrame = 17;
            }
            animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
            animArgs->clip = vars->pickupGlassAnim;
            animArgs->mode = ANIMCON_StopMatching;
            animArgs->startFrame = 0.0f;
            animArgs->endFrame = (f32)vframe->pickupKeyFrame;
            animArgs->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        goto wait_next;
    case 8: {
        volatile struct PlayAnimSegmentArgs *animArgs;
        ScriptImports.Zhm3Actor__Removeitemfrominventory(pSS->m_rThis, vars->wineGlass);
        ScriptImports.Item__Attachrhand(pSS->m_rThis, vars->wineGlass);
        vars->wineFlags.bits.b0 = 1;
        ScriptImports.Dialog__Startdialogex(
            pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
            "/M08/Oneliners/RichPatronWantsWine/M08_RPWW_01CivGuest",
            "", "", -1, 0U, 1U, 1U, 1U);
        animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->pickupGlassAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = (f32)vframe->pickupKeyFrame;
        animArgs->endFrame = -1.0f;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile struct SetIdleAnimArgs *args = (volatile struct SetIdleAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->talkAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 10:
    case 11:
    case 12:
    case 14:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
        case 13:
            pFrame->m_lFunctionIndex = 14;
            return 0.2f;
        }
    case 15: {
        volatile struct SetIdleAnimArgs *args = (volatile struct SetIdleAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->idleAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 16: {
        volatile struct PlayAnimSegmentArgs *animArgs;
        frame->putDownKeyFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->putDownGlassAnim, eMeta_PUT_DOWN);
        if (vframe->putDownKeyFrame == -1) {
            frame->putDownKeyFrame = 17;
        }
        animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->putDownGlassAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = 0.0f;
        animArgs->endFrame = (f32)vframe->putDownKeyFrame;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 17: {
        volatile struct DropItemArgs *drop = (volatile struct DropItemArgs *)pFrame->m_pNextVariables;
        drop->actor = pSS->m_rThis;
        drop->item = vars->wineGlass;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 18: {
        volatile struct PlayAnimSegmentArgs *animArgs;
        ((FlagBits8 *)&frame->statusBits)->b0 = ((FlagBits8 *)&((struct DropItemArgs *)pFrame->m_pNextVariables)->result)->b0;
        ScriptImports.Item__Setitemstate(vars->wineGlass, 1);
        animArgs = (volatile struct PlayAnimSegmentArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->putDownGlassAnim;
        animArgs->mode = ANIMCON_StopMatching;
        animArgs->startFrame = (f32)vframe->putDownKeyFrame;
        animArgs->endFrame = 34.0f;
        animArgs->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 19: {
        volatile struct SetIdleAnimArgs *args = (volatile struct SetIdleAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->idleAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 21:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 400.0f && vars->baseFlags.bits.b15) {
            volatile struct SetIdleAnimArgs *args;
            vars->wineFlags.bits.b1 = 1;
            ScriptImports.Dialog__Startdialogex(
                pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman,
                "/M08/Oneliners/RichPatronWantsWine/M08_RPWW_02CivGuest",
                "", "", -1, 0U, 1U, 0U, 1U);
            args = (volatile struct SetIdleAnimArgs *)pFrame->m_pNextVariables;
            args->clip = vars->talkAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 22, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
            return SC_CONTINUE;
        }
        goto wait_next;
    case 22:
    case 23:
    case 24:
    case 26:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 25)) {
                return 0.0f;
            }
        case 25:
            pFrame->m_lFunctionIndex = 26;
            return 0.2f;
        }
        goto wait_next;
    case 28:
        __ob_rt_call(pSS, pFrame, 29, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 30:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_Champagnetourist_UnpackResources(ScriptState *pSS) {
}

void M08_Champagnetourist_UnpackStaticResources(ScriptState *pSS) {
}

f32 M08_Champagnetourist_AcceptTalkPartnerRequest(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 accepted;
        u8 beforeCandidate[3];
        s32 candidate;
        volatile u8 partnerAccepted : 1;
        volatile u8 : 7;
    } PartnerRequestFrame;
    typedef char check_partner_request_frame[(sizeof(void *) != 4 || sizeof(PartnerRequestFrame) == 0x20) ? 1 : -1];
    PartnerRequestFrame *pFrame = (PartnerRequestFrame *)__ob_rt_frame(pSS);
    const M08_Champagnetourist_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_pNextVariables = SF.Alloc(sizeof(PartnerRequestFrame));
        if (pFrame->header.m_pNextVariables == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(PartnerRequestFrame);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->idleState == &M08_Socializingtourist_FindChatPartnerState) {
            ((PartnerRequestFrame *)pFrame->header.m_pNextVariables)->candidate = pFrame->candidate;
            __ob_rt_call(pSS, &pFrame->header, 2, &M08_Socializingtourist_AcceptTalkPartnerRequest_fc);
            return SC_CONTINUE;
        }
        pFrame->accepted = 0;
        break;
    case 2:
        pFrame->partnerAccepted = ((PartnerRequestFrame *)pFrame->header.m_pNextVariables)->accepted;
        pFrame->accepted = pFrame->partnerAccepted;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
