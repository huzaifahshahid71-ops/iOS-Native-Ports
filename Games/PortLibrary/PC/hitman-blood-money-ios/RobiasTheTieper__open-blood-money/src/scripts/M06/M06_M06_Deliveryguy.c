#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M06_M06_DELIVERYGUY_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 deliveryFlags; \
        struct { \
            u8 suitcaseDelivered : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF deliveryRoute; \
    REF commandTarget; \
    REF recipient; \
    REF dropPoint; \
    REF exit; \
    REF routes[3]; \
    REF suitcase; \
    REF activationList;

typedef struct {
    M06_M06_DELIVERYGUY_VARIABLES
} M06_M06_Deliveryguy_Variables;
typedef char check_m06_m06_deliveryguy_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Deliveryguy_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15[2];
    u8 unknown17;
} M06_M06_Deliveryguy_PickUpSuitcase_Frame;
typedef char check_m06_m06_deliveryguy_pickupsuitcase_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Deliveryguy_PickUpSuitcase_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 x;
    f32 y;
    f32 z;
    u16 nr;
    u8 unknown22[2];
    u32 ref;
} M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame;
typedef char check_m06_m06_deliveryguy_activateobjectsatposition_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    f32 routeRoll;
} M06_M06_Deliveryguy_root_enter_Frame;
typedef char check_m06_m06_deliveryguy_root_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Deliveryguy_root_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 pickedUp : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M06_M06_Deliveryguy_PickUpSuitcaseState_run_Frame;
typedef char check_m06_m06_deliveryguy_pickupsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Deliveryguy_PickUpSuitcaseState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} M06_M06_Deliveryguy_SurrenderState_run_Frame;
typedef char check_m06_m06_deliveryguy_surrenderstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Deliveryguy_SurrenderState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 interactionResult;
    s32 lastResult;
} M06_M06_Deliveryguy_RunToDropPointState_run_Frame;
typedef char check_m06_m06_deliveryguy_runtodroppointstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Deliveryguy_RunToDropPointState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M06_M06_Deliveryguy_LeaveThroughExitState_run_Frame;
typedef char check_m06_m06_deliveryguy_leavethroughexitstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Deliveryguy_LeaveThroughExitState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_WalkToAndPickUpItemWithLeftHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_AI_Surrender;

const FUNCTIONCONTROLLER M06_M06_Deliveryguy_ActivateObjectsAtPosition_fc;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_PickUpSuitcase_fc;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_WalkDeliveryRouteState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_PutDownSuitcaseState_run_fc;
const STATECONTROLLER M06_M06_Deliveryguy_PutDownSuitcaseState;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_WalkDeliveryRouteState_run_fc;
const STATECONTROLLER M06_M06_Deliveryguy_WalkDeliveryRouteState;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_PickUpSuitcaseState_run_fc;
const STATECONTROLLER M06_M06_Deliveryguy_PickUpSuitcaseState;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_HandleDeath_fc;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_RecoverFromUnconsciousness_fc;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_SurrenderState_run_fc;
const STATECONTROLLER M06_M06_Deliveryguy_SurrenderState;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_root_run_fc;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_RunToDropPointState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_RunToDropPointState_run_fc;
const STATECONTROLLER M06_M06_Deliveryguy_RunToDropPointState;
const STATECONTROLLER M06_M06_Deliveryguy_root;
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_LeaveThroughExitState_run_fc;
const STATECONTROLLER M06_M06_Deliveryguy_LeaveThroughExitState;
f32 M06_M06_Deliveryguy_ActivateObjectsAtPosition(ScriptState *pSS);
f32 M06_M06_Deliveryguy_PickUpSuitcase(ScriptState *pSS);
f32 M06_M06_Deliveryguy_root_enter(ScriptState *pSS);
f32 M06_M06_Deliveryguy_WalkDeliveryRouteState_enter(ScriptState *pSS);
f32 M06_M06_Deliveryguy_PutDownSuitcaseState_run(ScriptState *pSS);
f32 M06_M06_Deliveryguy_WalkDeliveryRouteState_run(ScriptState *pSS);
void M06_M06_Deliveryguy_Imports(ScriptState *pSS);
f32 M06_M06_Deliveryguy_PickUpSuitcaseState_run(ScriptState *pSS);
void M06_M06_Deliveryguy_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Deliveryguy_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Deliveryguy_on_putdownsuitcase(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Deliveryguy_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Deliveryguy_HandleDeath(ScriptState *pSS);
f32 M06_M06_Deliveryguy_RecoverFromUnconsciousness(ScriptState *pSS);
void M06_M06_Deliveryguy_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Deliveryguy_SurrenderState_run(ScriptState *pSS);
f32 M06_M06_Deliveryguy_root_run(ScriptState *pSS);
f32 M06_M06_Deliveryguy_RunToDropPointState_enter(ScriptState *pSS);
f32 M06_M06_Deliveryguy_RunToDropPointState_run(ScriptState *pSS);
void M06_M06_Deliveryguy_StaticImports(ScriptState *pSS);
void M06_M06_Deliveryguy_Initialize(void);
f32 M06_M06_Deliveryguy_LeaveThroughExitState_run(ScriptState *pSS);
void M06_M06_Deliveryguy_UnpackResources(ScriptState *pSS);
void M06_M06_Deliveryguy_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Deliveryguy_functions[] = {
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
    &M06_M06_Deliveryguy_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &M06_M06_Deliveryguy_HandleDeath_fc,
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
    &M06_M06_Deliveryguy_PickUpSuitcase_fc,
};
enum {
    VSlot_AskForHelp = 149
};
static const STATECONTROLLER *const M06_M06_Deliveryguy_virtual_states[] = {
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
    &M06_M06_Deliveryguy_WalkDeliveryRouteState,
    &M06_M06_Deliveryguy_PickUpSuitcaseState,
};
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_ActivateObjectsAtPosition_fc = { M06_M06_Deliveryguy_ActivateObjectsAtPosition, sizeof(M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame), SC_LOCALS_SIZE(M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame, nr), 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_PickUpSuitcase_fc = { M06_M06_Deliveryguy_PickUpSuitcase, sizeof(M06_M06_Deliveryguy_PickUpSuitcase_Frame), SC_LOCALS_SIZE(M06_M06_Deliveryguy_PickUpSuitcase_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_root_enter_fc = { M06_M06_Deliveryguy_root_enter, sizeof(M06_M06_Deliveryguy_root_enter_Frame), SC_LOCALS_SIZE(M06_M06_Deliveryguy_root_enter_Frame, resultFlags), 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_WalkDeliveryRouteState_enter_fc = { M06_M06_Deliveryguy_WalkDeliveryRouteState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_PutDownSuitcaseState_run_fc = { M06_M06_Deliveryguy_PutDownSuitcaseState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_WalkDeliveryRouteState_run_fc = { M06_M06_Deliveryguy_WalkDeliveryRouteState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_PickUpSuitcaseState_run_fc = { M06_M06_Deliveryguy_PickUpSuitcaseState_run, sizeof(M06_M06_Deliveryguy_PickUpSuitcaseState_run_Frame), SC_LOCALS_SIZE(M06_M06_Deliveryguy_PickUpSuitcaseState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_HandleDeath_fc = { M06_M06_Deliveryguy_HandleDeath, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_RecoverFromUnconsciousness_fc = { M06_M06_Deliveryguy_RecoverFromUnconsciousness, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_SurrenderState_run_fc = { M06_M06_Deliveryguy_SurrenderState_run, sizeof(M06_M06_Deliveryguy_SurrenderState_run_Frame), SC_LOCALS_SIZE(M06_M06_Deliveryguy_SurrenderState_run_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_root_run_fc = { M06_M06_Deliveryguy_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_RunToDropPointState_enter_fc = { M06_M06_Deliveryguy_RunToDropPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_RunToDropPointState_run_fc = { M06_M06_Deliveryguy_RunToDropPointState_run, sizeof(M06_M06_Deliveryguy_RunToDropPointState_run_Frame), SC_LOCALS_SIZE(M06_M06_Deliveryguy_RunToDropPointState_run_Frame, interactionResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Deliveryguy_LeaveThroughExitState_run_fc = { M06_M06_Deliveryguy_LeaveThroughExitState_run, sizeof(M06_M06_Deliveryguy_LeaveThroughExitState_run_Frame), SC_LOCALS_SIZE(M06_M06_Deliveryguy_LeaveThroughExitState_run_Frame, moveResult), 0 };
const STATECONTROLLER M06_M06_Deliveryguy_root = { &M06_M06_Deliveryguy_root_run_fc, &M06_M06_Deliveryguy_root_enter_fc, 0, 0, M06_M06_Deliveryguy_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M06_M06_Deliveryguy_PutDownSuitcaseState = { &M06_M06_Deliveryguy_PutDownSuitcaseState_run_fc, 0, 0, 0, M06_M06_Deliveryguy_functions, 3, 5, &M06_M06_Deliveryguy_WalkDeliveryRouteState, 0 };
const STATECONTROLLER M06_M06_Deliveryguy_WalkDeliveryRouteState = { &M06_M06_Deliveryguy_WalkDeliveryRouteState_run_fc, &M06_M06_Deliveryguy_WalkDeliveryRouteState_enter_fc, 0, 0, M06_M06_Deliveryguy_functions, 2, 5, &M06_M06_Deliveryguy_root, 0 };
const STATECONTROLLER M06_M06_Deliveryguy_PickUpSuitcaseState = { &M06_M06_Deliveryguy_PickUpSuitcaseState_run_fc, 0, 0, 0, M06_M06_Deliveryguy_functions, 2, 5, &M06_M06_Deliveryguy_root, 0 };
const STATECONTROLLER M06_M06_Deliveryguy_SurrenderState = { &M06_M06_Deliveryguy_SurrenderState_run_fc, 0, 0, 0, M06_M06_Deliveryguy_functions, 2, 5, &M06_M06_Deliveryguy_root, 0 };
const STATECONTROLLER M06_M06_Deliveryguy_RunToDropPointState = { &M06_M06_Deliveryguy_RunToDropPointState_run_fc, &M06_M06_Deliveryguy_RunToDropPointState_enter_fc, 0, 0, M06_M06_Deliveryguy_functions, 2, 5, &M06_M06_Deliveryguy_root, 0 };
const STATECONTROLLER M06_M06_Deliveryguy_LeaveThroughExitState = { &M06_M06_Deliveryguy_LeaveThroughExitState_run_fc, 0, 0, 0, M06_M06_Deliveryguy_functions, 2, 5, &M06_M06_Deliveryguy_root, 0 };
static const SCRIPTIMPORT M06_M06_Deliveryguy_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Deliveryguy_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Deliveryguy = {
    "M06_M06_Deliveryguy",
    sizeof(M06_M06_Deliveryguy_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M06_M06_Deliveryguy_root,
    &__ob_script_Alllevels_Civilian,
    M06_M06_Deliveryguy_virtual_states,
    M06_M06_Deliveryguy_ProcessMessage,
    M06_M06_Deliveryguy_Initialize,
    M06_M06_Deliveryguy_statics,
    M06_M06_Deliveryguy_Imports,
    M06_M06_Deliveryguy_StaticImports,
    M06_M06_Deliveryguy_UnpackResources,
    M06_M06_Deliveryguy_UnpackStaticResources,
    M06_M06_Deliveryguy_properties
};

f32 M06_M06_Deliveryguy_ActivateObjectsAtPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame *frame;
    const volatile M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame *vframe;
    s16 nr2;
    M06_M06_Deliveryguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame *)pFrame;
    vframe = (const volatile M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->nr = 0;
        for (;;) {
        case 2:
        case 5:
            nr2 = (s16)vframe->nr;
            if (nr2 >= ScriptImports.Zlist__Getcount(pScriptVariables->activationList)) {
                return __ob_rt_return(pSS);
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->activationList, (s32)(s16)vframe->nr);
            ScriptImports.Zgeom__Setposition(vframe->ref, vframe->x, vframe->y, vframe->z);
            SF.SendCommand(ScriptImports.Zlist__Getref(pScriptVariables->activationList, (s32)(s16)vframe->nr), MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3:
        case 4:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        }
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M06_M06_Deliveryguy_PickUpSuitcase_Children;

f32 M06_M06_Deliveryguy_PickUpSuitcase(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Deliveryguy_PickUpSuitcase_Frame *frame;
    LocalVarEntry *child;
    M06_M06_Deliveryguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Deliveryguy_PickUpSuitcase_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Deliveryguy_PickUpSuitcase_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Deliveryguy_PickUpSuitcase_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->suitcase;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->actionFlags = (frame->actionFlags & 0xFE) | (*(u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = (s32)pScriptVariables->suitcase;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->actionFlags = (frame->actionFlags & 0xFD) | ((*(u8 *)&((Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1) * 2);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Deliveryguy_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        volatile f32 routeRoll;
    } DeliveryFrame;
    typedef struct {
        LocalVarEntry header;
        REF waypoints;
    } RouteArguments;
    typedef struct {
        LocalVarEntry header;
        s8 result;
        u8 resultPadding[3];
        REF actor;
        REF item;
        u8 attached : 1;
        u8 : 7;
    } AttachItemFrame;
    enum { FirstRoute,
        SecondRoute,
        ThirdRoute };
    enum { SuitcaseAttached = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Deliveryguy_Variables *variables = pSS->m_pScriptVariables;
    DeliveryFrame *frame = (DeliveryFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(AttachItemFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AttachItemFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->suitcaseDelivered = 0;
        variables->respondToThreat = &M06_M06_Deliveryguy_RunToDropPointState;
        variables->ignoreNotoriety = 1;
        variables->civilianPerception = 1;
        frame->routeRoll = ScriptImports.Engine__Random();
        if (frame->routeRoll < 0.66f) {
            if (frame->routeRoll < 0.33f) {
                ((RouteArguments *)pFrame->m_pNextVariables)->waypoints = variables->routes[0];
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
                return SC_CONTINUE;
            } else {
                ((RouteArguments *)pFrame->m_pNextVariables)->waypoints = variables->routes[1];
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
                return SC_CONTINUE;
            }
        } else {
            ((RouteArguments *)pFrame->m_pNextVariables)->waypoints = variables->routes[2];
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
            return SC_CONTINUE;
        }
    case 3:
    case 4:
    case 5: {
        AttachItemFrame *arguments = (AttachItemFrame *)pFrame->m_pNextVariables;
        arguments->actor = pSS->m_rThis;
        arguments->item = variables->suitcase;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->resultFlags = (frame->resultFlags & ~SuitcaseAttached) |
            (((const volatile AttachItemFrame *)pFrame->m_pNextVariables)->result & SuitcaseAttached);
        variables->idleState = &M06_M06_Deliveryguy_LeaveThroughExitState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Deliveryguy_WalkDeliveryRouteState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Deliveryguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->respondToThreat = &M06_M06_Deliveryguy_SurrenderState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_SetPathFollowerWaypointList_Frame Alllevels_Basefunc_SetPathFollowerWaypointList;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Deliveryguy_PutDownSuitcaseState_run_Children;

f32 M06_M06_Deliveryguy_PutDownSuitcaseState_run(ScriptState *pSS) {
    enum { DeliveryCameraPriority = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Deliveryguy_Variables *variables = pSS->m_pScriptVariables;
    const FUNCTIONCONTROLLER *followRoute;
    s8 inMeeting;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M06_M06_Deliveryguy_PutDownSuitcaseState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Deliveryguy_PutDownSuitcaseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_StartEventCamera_Frame *camera;

        ScriptImports.Hm3Gui__Displaypipinfo("/M06/Info/SuitcaseDelivered");
        camera = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)pFrame->m_pNextVariables;
        camera->subject = pSS->m_rThis;
        camera->type = eEventCameraType_SideView;
        camera->priority = DeliveryCameraPriority;
        camera->duration = 3.0f;
        camera->lookAt = 0;
        __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *place = (volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *)pFrame->m_pNextVariables;

        place->item = variables->suitcase;
        place->destination = variables->dropPoint;
        place->copyDirection = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        SF.SendScriptCommand(variables->recipient, MSG_m06_moneydelivered, NULL, pSS->m_rThis);
        followRoute = &Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
        variables->suitcaseDelivered = 1;
        ((Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame->m_pNextVariables)->waypoints = variables->deliveryRoute;
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 4, followRoute);
        return SC_CONTINUE;
    case 4:
        inMeeting = 0;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_assassininmeeting, &inMeeting, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return SC_CONTINUE;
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

typedef union {
    Alllevels_Basefunc_SetPathFollowerWaypointList_Frame Alllevels_Basefunc_SetPathFollowerWaypointList;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Deliveryguy_WalkDeliveryRouteState_run_Children;

f32 M06_M06_Deliveryguy_WalkDeliveryRouteState_run(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    M06_M06_Deliveryguy_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Deliveryguy_WalkDeliveryRouteState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Deliveryguy_WalkDeliveryRouteState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->suitcase) != pSS->m_rThis) {
            ((Alllevels_Basefunc_SetPathFollowerWaypointList_Frame *)pFrame->m_pNextVariables)->waypoints = pScriptVariables->deliveryRoute;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_SetPathFollowerWaypointList_fc);
            return SC_CONTINUE;
        }
    case 3:
        messageData = 1;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_assassininmeeting, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        SF.SendScriptCommand(pScriptVariables->commandTarget, MSG_m06_deliversuitcaseready, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
    case 6:
    case 7:
    case 9:
        if (__ob_rt_check_timeout(pSS, 8)) {
            return 0.0f;
        }
    case 8:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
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

void M06_M06_Deliveryguy_Imports(ScriptState *pSS) {
    M06_M06_Deliveryguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->routes, 4);
    SF.Input(&pScriptVariables->routes[1], sizeof(pScriptVariables->routes[1]));
    SF.Input(&pScriptVariables->routes[2], sizeof(pScriptVariables->routes[2]));
    SF.Input(&pScriptVariables->suitcase, sizeof(pScriptVariables->suitcase));
    SF.Input(&pScriptVariables->dropPoint, sizeof(pScriptVariables->dropPoint));
    SF.Input(&pScriptVariables->deliveryRoute, sizeof(pScriptVariables->deliveryRoute));
    SF.Input(&pScriptVariables->commandTarget, sizeof(pScriptVariables->commandTarget));
    SF.Input(&pScriptVariables->recipient, sizeof(pScriptVariables->recipient));
    SF.Input(&pScriptVariables->exit, sizeof(pScriptVariables->exit));
    SF.Input(&pScriptVariables->activationList, sizeof(pScriptVariables->activationList));
}

typedef union {
    Alllevels_Human_WalkToAndPickUpItemWithLeftHand_Frame Alllevels_Human_WalkToAndPickUpItemWithLeftHand;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Deliveryguy_PickUpSuitcaseState_run_Children;

f32 M06_M06_Deliveryguy_PickUpSuitcaseState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp : 1;
        u8 : 7;
        u8 padding[3];
        REF item;
    } PickupArguments;
    typedef char check_pickup_arguments[(sizeof(void *) != 4 || sizeof(PickupArguments) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp : 1;
        u8 : 7;
    } SuitcasePickupFrame;
    enum { ChildFrameSize = sizeof(M06_M06_Deliveryguy_PickUpSuitcaseState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Deliveryguy_Variables *variables = pSS->m_pScriptVariables;
    PickupArguments *pickup;
    const STATECONTROLLER *nextState;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!variables->suitcaseDelivered) {
            ((PickupArguments *)pFrame->m_pNextVariables)->item = variables->suitcase;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_WalkToAndPickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        case 2:
            pickup = (PickupArguments *)pFrame->m_pNextVariables;
            ((volatile SuitcasePickupFrame *)pFrame)->pickedUp = pickup->pickedUp;
            ((ScriptStateChangeArguments *)pickup)->target = &M06_M06_Deliveryguy_RunToDropPointState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 3:;
        } else {
            nextState = variables->idleState;
            if (nextState != NULL) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
                __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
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

void M06_M06_Deliveryguy_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptActorDamage *payload = pData;
    M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame *callFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    s32 hitLink;
    void (*process)(ScriptState *, u16, void *);

    callFrame = SF.Alloc(sizeof(M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->idamagetype == 1) && ((hitLink = payload->ihitlink, (((u32)(hitLink - 1) < 2U) != 0)) || (hitLink == 4) || (hitLink == 3))) {
        {
            M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame *args = (M06_M06_Deliveryguy_ActivateObjectsAtPosition_Frame *)callFrame;
            args->x = payload->vhitlocationx;
            args->y = payload->vhitlocationy;
            args->z = payload->vhitlocationz;
        }
        __ob_rt_call(pSS, &callFrame->header, 7, &M06_M06_Deliveryguy_ActivateObjectsAtPosition_fc);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_8:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_8;
        }
    }
    SF.Free(callFrame);
}

void M06_M06_Deliveryguy_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);
    M06_M06_Deliveryguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((payload->type == ePerceptionType_CorpseVisible) && (payload->source == pScriptVariables->commandTarget)) {
        pScriptVariables->idleState = &Alllevels_Civilian_WalkToSuitcasePlaceState;
        pScriptVariables->respondToThreat = &M06_M06_Deliveryguy_SurrenderState;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Deliveryguy_SurrenderState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_6:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_6;
        }
    }
    SF.Free(stateFrame);
}

void M06_M06_Deliveryguy_on_putdownsuitcase(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M06_M06_Deliveryguy_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) == pScriptVariables->suitcase) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Deliveryguy_PutDownSuitcaseState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M06_M06_Deliveryguy_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Deliveryguy_WalkDeliveryRouteState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

f32 M06_M06_Deliveryguy_HandleDeath(ScriptState *pSS) {
    s8 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    pFrame = __ob_rt_frame(pSS);
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageData = 0;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_assassininmeeting, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

f32 M06_M06_Deliveryguy_RecoverFromUnconsciousness(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Deliveryguy_PickUpSuitcaseState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Deliveryguy_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M06_M06_Deliveryguy_on_perception(pSS, msg, pData);
        return;
    case MSG_putdownsuitcase:
        M06_M06_Deliveryguy_on_putdownsuitcase(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M06_M06_Deliveryguy_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M06_M06_Deliveryguy_on_actordamage(pSS, msg, pData);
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

f32 M06_M06_Deliveryguy_SurrenderState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    volatile M06_M06_Deliveryguy_SurrenderState_run_Frame *vframe;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M06_M06_Deliveryguy_SurrenderState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_AskForHelp)->m_lInputSize;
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
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Human_savedAnim_AI_Surrender;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        vframe->randomValue = ScriptImports.Engine__Random();
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_AskForHelp);
        __ob_rt_call(pSS, pFrame, 3, virtualFunction);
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

f32 M06_M06_Deliveryguy_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M06_M06_Deliveryguy_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Deliveryguy_root_enter_fc);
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

f32 M06_M06_Deliveryguy_RunToDropPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Deliveryguy_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Deliveryguy_RunToDropPointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Deliveryguy_RunToDropPointState_run_Children;

f32 M06_M06_Deliveryguy_RunToDropPointState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 interactionResult;
        volatile s32 lastResult;
    } DeliveryFrame;
    typedef volatile struct {
        LocalVarEntry header;
        u8 unknown[4];
        u8 runFollowUp : 1;
        u8 unknown2[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_layout[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
    } InteractionResult;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } IdleArguments;
    enum { IdleSlot = 0,
        ChildFrameSize = sizeof(M06_M06_Deliveryguy_RunToDropPointState_run_Children),
        Interrupted = 2 };
    u16 frameSize = ChildFrameSize;
    LocalVarEntry *pFrame;
    DeliveryFrame *frame;
    volatile DeliveryFrame *vframe;
    M06_M06_Deliveryguy_Variables *variables;
    u16 idleSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (DeliveryFrame *)pFrame;
    vframe = (volatile DeliveryFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        idleSize = SC_VIRTUAL_FUNCTION(pSS, IdleSlot)->m_lInputSize;
        if (frameSize < idleSize) {
            frameSize = idleSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->dropPoint;
        arguments->callback = NULL;
        arguments->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->interactionResult = ((const InteractionResult *)child)->result;
        frame->lastResult = vframe->interactionResult;
        if (frame->lastResult == Interrupted) {
            variables->idleState = &Alllevels_Civilian_WalkToSuitcasePlaceState;
            ((IdleArguments *)child)->mode = 0;
            variables->respondToThreat = &M06_M06_Deliveryguy_SurrenderState;
            __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, IdleSlot));
            return SC_CONTINUE;
        }
        break;
    }
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Deliveryguy_WalkDeliveryRouteState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    case 4:
        break;
    }
    pFrame->m_lFunctionIndex = 1;
    if (SF.CheckTimeout()) {
        return 0.0f;
    }
    goto resume;
}

void M06_M06_Deliveryguy_StaticImports(ScriptState *pSS) {
}

void M06_M06_Deliveryguy_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Deliveryguy_LeaveThroughExitState_run_Children;

f32 M06_M06_Deliveryguy_LeaveThroughExitState_run(ScriptState *pSS) {
    enum { ExitWaitSeconds = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Deliveryguy_LeaveThroughExitState_run_Frame *frame = (M06_M06_Deliveryguy_LeaveThroughExitState_run_Frame *)pFrame;
    M06_M06_Deliveryguy_Variables *variables = pSS->m_pScriptVariables;
    const STATECONTROLLER *nextState;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M06_M06_Deliveryguy_LeaveThroughExitState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Deliveryguy_LeaveThroughExitState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *follow;

        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        follow = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        follow->target = variables->exit;
        follow->followUp = NULL;
        follow->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = ExitWaitSeconds;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        nextState = variables->idleState;
        if (nextState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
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
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M06_M06_Deliveryguy_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Deliveryguy_UnpackStaticResources(ScriptState *pSS) {
}
