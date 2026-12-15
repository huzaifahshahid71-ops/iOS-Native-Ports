#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"
#include "module-support.h"

#define M12_M12_CARPENTERALT_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 chatFlags; \
        struct { \
            u8 partnerReady : 1; \
            u8 atChatSpot : 1; \
            u8 chatPlanned : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF externalWaypoints; \
    s32 chatWaypoint; \
    s32 workWaypoint; \
    REF partner2; \
    REF interactionTarget; \
    REF tool; \
    REF stolenItem;

typedef struct {
    M12_M12_CARPENTERALT_VARIABLES
} M12_M12_Carpenteralt_Variables;
typedef char check_m12_m12_carpenteralt_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Carpenteralt_Variables) == 0x2b0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M12_M12_Carpenteralt_root_enter_Frame;
typedef char check_m12_m12_carpenteralt_root_enter_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Carpenteralt_root_enter_Frame) == 0x18) ? 1 : -1];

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
    u8 unknown18[4];
    f32 alertDeadline;
    f32 speechRoll;
    u8 unknown24[4];
} M12_M12_Carpenteralt_WatchItemOwnerState_run_Frame;
typedef char check_m12_m12_carpenteralt_watchitemownerstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Carpenteralt_WatchItemOwnerState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 controller;
} M12_M12_Carpenteralt_ChatWithPartnerState_enter_Frame;
typedef char check_m12_m12_carpenteralt_chatwithpartnerstate_enter_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Carpenteralt_ChatWithPartnerState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} M12_M12_Carpenteralt_ChatWithPartnerState_run_Frame;
typedef char check_m12_m12_carpenteralt_chatwithpartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Carpenteralt_ChatWithPartnerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M12_M12_Carpenteralt_WalkToChatSpotState_run_Frame;
typedef char check_m12_m12_carpenteralt_walktochatspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Carpenteralt_WalkToChatSpotState_run_Frame) == 0x18) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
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
extern const STATECONTROLLER Alllevels_Human_HideFromThreatState;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_02;
extern REF Alllevels_Perceptionconverter_savedHitman;

extern s8 M12_M12_Carpenteralt_savedStatic0;

const FUNCTIONCONTROLLER M12_M12_Carpenteralt_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_WatchItemOwnerState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_WatchItemOwnerState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_WatchItemOwnerState_run_fc;
const STATECONTROLLER M12_M12_Carpenteralt_WatchItemOwnerState;
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_root_run_fc;
const STATECONTROLLER M12_M12_Carpenteralt_root;
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_ChatWithPartnerState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_ChatWithPartnerState_run_fc;
const STATECONTROLLER M12_M12_Carpenteralt_ChatWithPartnerState;
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_WalkToChatSpotState_run_fc;
const STATECONTROLLER M12_M12_Carpenteralt_WalkToChatSpotState;
f32 M12_M12_Carpenteralt_root_enter(ScriptState *pSS);
f32 M12_M12_Carpenteralt_WatchItemOwnerState_enter(ScriptState *pSS);
f32 M12_M12_Carpenteralt_WatchItemOwnerState_destroy(ScriptState *pSS);
f32 M12_M12_Carpenteralt_WatchItemOwnerState_run(ScriptState *pSS);
void M12_M12_Carpenteralt_Imports(ScriptState *pSS);
void M12_M12_Carpenteralt_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Carpenteralt_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Carpenteralt_on_m12_carpentercontinue(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Carpenteralt_on_m12_carpentertalkready(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Carpenteralt_on_m12_carpenterwalk(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Carpenteralt_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Carpenteralt_root_run(ScriptState *pSS);
void M12_M12_Carpenteralt_StaticImports(ScriptState *pSS);
void M12_M12_Carpenteralt_Initialize(void);
f32 M12_M12_Carpenteralt_ChatWithPartnerState_enter(ScriptState *pSS);
f32 M12_M12_Carpenteralt_ChatWithPartnerState_run(ScriptState *pSS);
void M12_M12_Carpenteralt_UnpackResources(ScriptState *pSS);
void M12_M12_Carpenteralt_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Carpenteralt_WalkToChatSpotState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Carpenteralt_functions[] = {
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
};
enum {
    VSlot_SetAlertLevel = 0
};
static const STATECONTROLLER *const M12_M12_Carpenteralt_virtual_states[] = {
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
    &M12_M12_Carpenteralt_ChatWithPartnerState,
};
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_root_enter_fc = { M12_M12_Carpenteralt_root_enter, sizeof(M12_M12_Carpenteralt_root_enter_Frame), SC_LOCALS_SIZE(M12_M12_Carpenteralt_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_WatchItemOwnerState_enter_fc = { M12_M12_Carpenteralt_WatchItemOwnerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_WatchItemOwnerState_destroy_fc = { M12_M12_Carpenteralt_WatchItemOwnerState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_WatchItemOwnerState_run_fc = { M12_M12_Carpenteralt_WatchItemOwnerState_run, sizeof(M12_M12_Carpenteralt_WatchItemOwnerState_run_Frame), SC_LOCALS_SIZE(M12_M12_Carpenteralt_WatchItemOwnerState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_root_run_fc = { M12_M12_Carpenteralt_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_ChatWithPartnerState_enter_fc = { M12_M12_Carpenteralt_ChatWithPartnerState_enter, sizeof(M12_M12_Carpenteralt_ChatWithPartnerState_enter_Frame), SC_LOCALS_SIZE(M12_M12_Carpenteralt_ChatWithPartnerState_enter_Frame, controller), 0 };
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_ChatWithPartnerState_run_fc = { M12_M12_Carpenteralt_ChatWithPartnerState_run, sizeof(M12_M12_Carpenteralt_ChatWithPartnerState_run_Frame), SC_LOCALS_SIZE(M12_M12_Carpenteralt_ChatWithPartnerState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Carpenteralt_WalkToChatSpotState_run_fc = { M12_M12_Carpenteralt_WalkToChatSpotState_run, sizeof(M12_M12_Carpenteralt_WalkToChatSpotState_run_Frame), SC_LOCALS_SIZE(M12_M12_Carpenteralt_WalkToChatSpotState_run_Frame, result), 0 };
const STATECONTROLLER M12_M12_Carpenteralt_root = { &M12_M12_Carpenteralt_root_run_fc, &M12_M12_Carpenteralt_root_enter_fc, 0, 0, M12_M12_Carpenteralt_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M12_M12_Carpenteralt_WatchItemOwnerState = { &M12_M12_Carpenteralt_WatchItemOwnerState_run_fc, &M12_M12_Carpenteralt_WatchItemOwnerState_enter_fc, &M12_M12_Carpenteralt_WatchItemOwnerState_destroy_fc, 0, M12_M12_Carpenteralt_functions, 2, 5, &M12_M12_Carpenteralt_root, 0 };
const STATECONTROLLER M12_M12_Carpenteralt_ChatWithPartnerState = { &M12_M12_Carpenteralt_ChatWithPartnerState_run_fc, &M12_M12_Carpenteralt_ChatWithPartnerState_enter_fc, 0, 0, M12_M12_Carpenteralt_functions, 2, 5, &M12_M12_Carpenteralt_root, 0 };
const STATECONTROLLER M12_M12_Carpenteralt_WalkToChatSpotState = { &M12_M12_Carpenteralt_WalkToChatSpotState_run_fc, 0, 0, 0, M12_M12_Carpenteralt_functions, 2, 5, &M12_M12_Carpenteralt_root, 0 };
static const SCRIPTIMPORT M12_M12_Carpenteralt_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Carpenteralt_statics[] = { { SGST_RAW, sizeof(M12_M12_Carpenteralt_savedStatic0), &M12_M12_Carpenteralt_savedStatic0 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Carpenteralt = {
    "M12_M12_Carpenteralt",
    sizeof(M12_M12_Carpenteralt_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M12_M12_Carpenteralt_root,
    &__ob_script_Alllevels_Civilian,
    M12_M12_Carpenteralt_virtual_states,
    M12_M12_Carpenteralt_ProcessMessage,
    M12_M12_Carpenteralt_Initialize,
    M12_M12_Carpenteralt_statics,
    M12_M12_Carpenteralt_Imports,
    M12_M12_Carpenteralt_StaticImports,
    M12_M12_Carpenteralt_UnpackResources,
    M12_M12_Carpenteralt_UnpackStaticResources,
    M12_M12_Carpenteralt_properties
};

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M12_M12_Carpenteralt_root_enter_Children;

f32 M12_M12_Carpenteralt_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 attached;
        u8 padding[3];
        REF actor, item;
    } AttachItemArguments;
    typedef char check_attach_item_arguments[(sizeof(void *) != 4 || sizeof(AttachItemArguments) == 0x20) ? 1 : -1];
    enum { ToolAttached = 1,
        ActorFlag9 = 0x200,
        CivilianFlag2 = 0x4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Carpenteralt_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M12_M12_Carpenteralt_root_enter_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Carpenteralt_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->chatPlanned = 0;
        variables->partnerReady = 0;
        variables->atChatSpot = 0;
        variables->flags &= ~ActorFlag9;
        variables->civFlags |= CivilianFlag2;
        ScriptImports.Zhm3Actor__Setignoredisguise(pSS->m_rThis, 0);
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        if (variables->workWaypoint != 0 && variables->chatWaypoint != 0) {
            variables->chatPlanned = 1;
        }
        if (variables->tool != 0) {
            {
                Alllevels_Human_AttachItemToRightHand_Frame *args = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
                args->actor = pSS->m_rThis;
                args->item = variables->tool;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        LocalVarEntry *pAttachmentFrame = pFrame->m_pNextVariables;
        M12_M12_Carpenteralt_root_enter_Frame *entry = (M12_M12_Carpenteralt_root_enter_Frame *)pFrame;
        entry->resultFlags = (entry->resultFlags & ~ToolAttached) |
            (((AttachItemArguments *)pAttachmentFrame)->attached & ToolAttached);
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Carpenteralt_WatchItemOwnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;
    M12_M12_Carpenteralt_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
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

f32 M12_M12_Carpenteralt_WatchItemOwnerState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Carpenteralt_WatchItemOwnerState_run_Children;

f32 M12_M12_Carpenteralt_WatchItemOwnerState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct CarpenterVars {
        u8 pad_000[SC_MEMBER_OFFSET(M12_M12_Carpenteralt_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M12_M12_Carpenteralt_Variables, perception.level) - SC_MEMBER_OFFSET(M12_M12_Carpenteralt_Variables, approachSource)];
        s32 walkMode;
        u8 pad_06C[SC_MEMBER_OFFSET(M12_M12_Carpenteralt_Variables, stolenItem) - SC_MEMBER_OFFSET(M12_M12_Carpenteralt_Variables, perception.dress)];
        REF stolenItem;
    };
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct CarpenterFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        enum MoveResult followResult;
        f32 alertDeadline;
        f32 speechRoll;
        enum MoveResult returnMoveResult;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtTargetArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct ReportArgs {
        LocalVarEntry header;
        REF target;
        f32 dist;
        u32 interest;
        u32 info;
    };
    struct FollowDistArgs {
        LocalVarEntry header;
        enum MoveResult result;
        f32 minDist;
        f32 stopDist;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct AlertLevelArgs {
        LocalVarEntry header;
        s32 level;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct CarpenterVars) == 0x2B0 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct CarpenterFrame) == 0x28 ? 1 : -1];

    u16 frameSize = sizeof(M12_M12_Carpenteralt_WatchItemOwnerState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct CarpenterVars *vars = (struct CarpenterVars *)pSS->m_pScriptVariables;
    struct CarpenterFrame *frame = (struct CarpenterFrame *)pFrame;
    volatile struct CarpenterFrame *vframe = (volatile struct CarpenterFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        REF owner;
        ((FlagBits8 *)&frame->flags)->b1 = 1;
        owner = ScriptImports.Item__Getowner(vars->stolenItem);
        if (owner == Alllevels_Perceptionconverter_savedHitman) {
            volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
            turn->target = owner;
            ((volatile FlagBits8 *)&turn->options)->b0 = 1;
            ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 2:
            ((FlagBits8 *)&frame->flags)->b0 = ((volatile FlagBits8 *)&((volatile struct LookAtTargetArgs *)pFrame->m_pNextVariables)->result)->b0;
            ((volatile struct LookAtArgs *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        case 3:
            if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
                frame->speechRoll = ScriptImports.Engine__Random();
                if (vframe->speechRoll < 0.66f) {
                    if (vframe->speechRoll < 0.33f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male03/All_G_G_E_HMSI_M3_01G");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male03/All_G_G_E_HMSI_M3_02G");
                    }
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                        pSS->m_rThis, "/AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male03/All_G_G_E_HMSI_M3_03G");
                }
            }
            {
                volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
                animArgs->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        case 4:;
        }
        frame->alertDeadline = ScriptImports.Engine__Gettime() + 10.0f;
    }
    case 5:
    case 6:
follow_loop:
        if (ScriptImports.Item__Getowner(vars->stolenItem) == Alllevels_Perceptionconverter_savedHitman) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            if (vframe->alertDeadline < ScriptImports.Engine__Gettime()) {
                volatile struct ReportArgs *rep = (volatile struct ReportArgs *)pFrame->m_pNextVariables;
                rep->info = 15;
                pSS->m_Flags |= SC_KEEP_RUNNING;
                rep->interest = 4;
                vars->returnState = &Alllevels_Basefunc_FollowPathState;
                rep->target = Alllevels_Perceptionconverter_savedHitman;
                rep->dist = 0.0f;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_StorePerception_fc);
                return SC_CONTINUE;
            case 8:
                ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Human_HideFromThreatState;
                __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 9:
                pSS->m_Flags &= ~SC_KEEP_RUNNING;
            }
            if (300.0f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
                volatile struct FollowDistArgs *follow = (volatile struct FollowDistArgs *)pFrame->m_pNextVariables;
                follow->target = Alllevels_Perceptionconverter_savedHitman;
                follow->stopDist = -150.0f;
                follow->followUp = NULL;
                follow->minDist = 20.0f;
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_FollowObjectRunning_fc);
                return SC_CONTINUE;
            case 10:
                frame->followResult = ((volatile struct FollowDistArgs *)pFrame->m_pNextVariables)->result;
            }
            if (((volatile FlagBits8 *)&frame->flags)->b1) {
                volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
                animArgs->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            } else {
                volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = Alllevels_Human_savedAnim_AI_Deny_Access_02;
                animArgs->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        case 11:
            goto after_deny;
        case 12:
after_deny:
            ((volatile FlagBits8 *)&frame->flags)->b1 = !((volatile FlagBits8 *)&frame->flags)->b1;
            goto follow_loop;
        }
    case 13: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->stolenItem;
        move->followUp = NULL;
        move->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 14: {
        struct MoveObjArgs *prev = (struct MoveObjArgs *)pFrame->m_pNextVariables;
        const FUNCTIONCONTROLLER *fc;
        ((volatile struct CarpenterVars *)vars)->walkMode = 0;
        vframe->returnMoveResult = prev->result;
        fc = ((const FUNCTIONCONTROLLER *volatile *)pSS->m_pFunctionsVirtualTable)[0];
        ((volatile struct AlertLevelArgs *)prev)->level = 0;
        __ob_rt_call(pSS, pFrame, 15, fc);
        return SC_CONTINUE;
    }
    case 15:
        ((volatile struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 16:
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

void M12_M12_Carpenteralt_Imports(ScriptState *pSS) {
    M12_M12_Carpenteralt_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->workWaypoint, sizeof(pScriptVariables->workWaypoint));
    SF.Input(&pScriptVariables->chatWaypoint, sizeof(pScriptVariables->chatWaypoint));
    SF.Input(&pScriptVariables->interactionTarget, sizeof(pScriptVariables->interactionTarget));
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
    SF.Input(&pScriptVariables->tool, sizeof(pScriptVariables->tool));
    SF.Input(&pScriptVariables->stolenItem, sizeof(pScriptVariables->stolenItem));
    SF.Input(&pScriptVariables->externalWaypoints, sizeof(pScriptVariables->externalWaypoints));
}

void M12_M12_Carpenteralt_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M12_M12_Carpenteralt_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->area == pScriptVariables->workWaypoint) && (pScriptVariables->chatFlags & 4)) {
        SF.SendScriptCommand(pScriptVariables->partner2, MSG_m12_carpenterwalk, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Carpenteralt_WalkToChatSpotState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    if (payload->area == pScriptVariables->chatWaypoint) {
        pScriptVariables->atChatSpot = 1;
    }
    SF.Free(stateFrame);
}

void M12_M12_Carpenteralt_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF item;
        s32 reason;
    } ItemWatchEvent;
    const f32 noticeDistance = 300.0f;
    const M12_M12_Carpenteralt_Variables *variables = pSS->m_pScriptVariables;
    const ItemWatchEvent *event = pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    s32 currentWatcher;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (event->item == variables->stolenItem && event->reason == 0 &&
        variables->perception.level < eInterestlevel_Threatening &&
        (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) ||
            ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, variables->stolenItem) < noticeDistance)) {
        currentWatcher = M12_M12_Carpenteralt_savedStatic0;
        if (currentWatcher == 0 || currentWatcher == pSS->m_rThis) {
            ((ScriptStateChangeArguments *)frame)->target = &M12_M12_Carpenteralt_WatchItemOwnerState;
            M12_M12_Carpenteralt_savedStatic0 = pSS->m_rThis;
            __ob_rt_call_state(pSS, frame, 6, &__ob_rt_change_state);
        }
    }
    SF.Free(frame);
}

void M12_M12_Carpenteralt_on_m12_carpentercontinue(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &Alllevels_Basefunc_FollowPathState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Carpenteralt_on_m12_carpentertalkready(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Carpenteralt_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->partnerReady = 1;
}

void M12_M12_Carpenteralt_on_m12_carpenterwalk(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Carpenteralt_WalkToChatSpotState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Carpenteralt_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M12_M12_Carpenteralt_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_itemwatch:
        M12_M12_Carpenteralt_on_itemwatch(pSS, msg, pData);
        return;
    case MSG_m12_carpentercontinue:
        M12_M12_Carpenteralt_on_m12_carpentercontinue(pSS, msg, pData);
        return;
    case MSG_m12_carpenterwalk:
        M12_M12_Carpenteralt_on_m12_carpenterwalk(pSS, msg, pData);
        return;
    case MSG_m12_carpentertalkready:
        M12_M12_Carpenteralt_on_m12_carpentertalkready(pSS, msg, pData);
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

f32 M12_M12_Carpenteralt_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M12_M12_Carpenteralt_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Carpenteralt_root_enter_fc);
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

void M12_M12_Carpenteralt_StaticImports(ScriptState *pSS) {
}

void M12_M12_Carpenteralt_Initialize(void) {
    M12_M12_Carpenteralt_savedStatic0 = 0;
}

f32 M12_M12_Carpenteralt_ChatWithPartnerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Carpenteralt_ChatWithPartnerState_enter_Frame *frame;
    const volatile M12_M12_Carpenteralt_ChatWithPartnerState_enter_Frame *vframe;
    M12_M12_Carpenteralt_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Carpenteralt_ChatWithPartnerState_enter_Frame *)pFrame;
    vframe = (const volatile M12_M12_Carpenteralt_ChatWithPartnerState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        SF.SendScriptCommand(pScriptVariables->partner2, MSG_m12_carpentertalkready, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        if (pScriptVariables->externalWaypoints != 0) {
            frame->controller = ScriptImports.Zgeom__Getcontroller(pSS->m_rThis, "PathFollower");
            ScriptImports.Pathfollower__Setexternalwaypointlist(vframe->controller, pScriptVariables->externalWaypoints);
        }
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Carpenteralt_ChatWithPartnerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 dialogueOption : 1;
        u8 : 7;
        const char *prefix;
        const char *speakerPostfix, *partnerPostfix;
        REF partner;
    } DialogueArguments;
    typedef char check_dialogue_arguments_layout[(sizeof(void *) != 4 || sizeof(DialogueArguments) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
    } DialogueResultFrame;
    enum {
        PartnerReady = 1 << 0,
        AtChatSpot = 1 << 1,
        ChatPlanned = 1 << 2,
        ReadyToChat = PartnerReady | AtChatSpot,
        ChildFrameSize = sizeof(Alllevels_Human_StartDialogue_Frame),
        DialogueSucceeded = 1
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Carpenteralt_ChatWithPartnerState_run_Frame *frame = (M12_M12_Carpenteralt_ChatWithPartnerState_run_Frame *)pFrame;
    volatile M12_M12_Carpenteralt_ChatWithPartnerState_run_Frame *vframe = (volatile M12_M12_Carpenteralt_ChatWithPartnerState_run_Frame *)pFrame;
    M12_M12_Carpenteralt_Variables *variables = pSS->m_pScriptVariables;
    DialogueArguments *dialogue, *nextDialogue;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (variables->chatFlags & ChatPlanned) {
        case 2:
        case 3:
        case 5:
            if ((variables->chatFlags & ReadyToChat) != ReadyToChat) {
                if (__ob_rt_check_timeout(pSS, 4)) {
                    return 0.0f;
                }
            case 4:
                pFrame->m_lFunctionIndex = 5;
                return 0.2f;
            }
        case 6:
            dialogue = (DialogueArguments *)pFrame->m_pNextVariables;
            variables->idleState = &Alllevels_Basefunc_FollowPathState;
            dialogue->prefix = "/M12/Dialogue/CarpenterChat1/M12_CC1_";
            dialogue->partner = SF.FindScriptStateByRef(variables->partner2, "alllevels.human");
            nextDialogue = (DialogueArguments *)pFrame->m_pNextVariables;
            nextDialogue->speakerPostfix = "CarpenterA";
            nextDialogue->partnerPostfix = "CarpenterB";
            nextDialogue->dialogueOption = 0;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_StartDialogue_fc);
            return SC_CONTINUE;
        }
        pFrame->m_lFunctionIndex = 8;
        return 1.0f;
    case 7:
        vframe->resultFlags =
            (frame->resultFlags & ~DialogueSucceeded) |
            (((const volatile DialogueResultFrame *)pFrame->m_pNextVariables)->resultFlags & DialogueSucceeded);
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

void M12_M12_Carpenteralt_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Carpenteralt_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Carpenteralt_WalkToChatSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 playFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    typedef char check_interaction_frame[(sizeof(void *) != 4 || sizeof(InteractionFrame) == 0x34) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Carpenteralt_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(InteractionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InteractionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->idleState = pSS->m_pStateController;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = variables->interactionTarget;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        ScriptStateTransitionFrame *transition = (ScriptStateTransitionFrame *)pFrame->m_pNextVariables;
        M12_M12_Carpenteralt_WalkToChatSpotState_run_Frame *current = (M12_M12_Carpenteralt_WalkToChatSpotState_run_Frame *)pFrame;
        transition->target = &M12_M12_Carpenteralt_ChatWithPartnerState;
        current->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)transition)->result;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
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
