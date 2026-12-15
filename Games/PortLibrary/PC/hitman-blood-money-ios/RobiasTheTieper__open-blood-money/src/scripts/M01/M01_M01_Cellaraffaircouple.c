#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M01_M01_CELLARAFFAIRCOUPLE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 affairFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 kissReady : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 kissEndTime; \
    REF partner2; \
    anim kissStopClip; \
    anim kissLoopClip; \
    anim kissStartClip; \
    u8 unknown2A2[2]; \
    REF partnerAnchor; \
    REF kissPoint;

typedef struct {
    M01_M01_CELLARAFFAIRCOUPLE_VARIABLES
} M01_M01_Cellaraffaircouple_Variables;
typedef char check_m01_m01_cellaraffaircouple_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Cellaraffaircouple_Variables) == 0x2ac) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[24];
    v3 unknown2C;
    v3 unknown38;
} M01_M01_Cellaraffaircouple_root_enter_Frame;
typedef char check_m01_m01_cellaraffaircouple_root_enter_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellaraffaircouple_root_enter_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    v3 partnerOffset;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    s32 partnerPositionX;
    s32 partnerPositionY;
    s32 partnerPositionZ;
    u32 partner2;
    f32 kissOffsetX;
    f32 kissOffsetY;
    f32 kissOffsetZ;
} M01_M01_Cellaraffaircouple_KissingState_enter_Frame;
typedef char check_m01_m01_cellaraffaircouple_kissingstate_enter_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellaraffaircouple_KissingState_enter_Frame) == 0x60) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 partnerScript;
} M01_M01_Cellaraffaircouple_KissingState_run_Frame;
typedef char check_m01_m01_cellaraffaircouple_kissingstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellaraffaircouple_KissingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Frame;
typedef char check_m01_m01_cellaraffaircouple_walktokisspointstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 unknown14;
    u8 unknown20[12];
    v3 unknown2C;
    u8 unknown38[12];
} M01_M01_Cellaraffaircouple_StartKissState_run_Frame;
typedef char check_m01_m01_cellaraffaircouple_startkissstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellaraffaircouple_StartKissState_run_Frame) == 0x44) ? 1 : -1];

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

const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_KissingState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_KissingState_run_fc;
const STATECONTROLLER M01_M01_Cellaraffaircouple_KissingState;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_WalkToKissPointState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_WalkToKissPointState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_WalkToKissPointState_run_fc;
const STATECONTROLLER M01_M01_Cellaraffaircouple_WalkToKissPointState;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_StartKissState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_StartKissState_run_fc;
const STATECONTROLLER M01_M01_Cellaraffaircouple_StartKissState;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_EndKissState_run_fc;
const STATECONTROLLER M01_M01_Cellaraffaircouple_EndKissState;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_PlayKissLoop_fc;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_SignalKissGoState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_SignalKissGoState_run_fc;
const STATECONTROLLER M01_M01_Cellaraffaircouple_SignalKissGoState;
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_root_run_fc;
const STATECONTROLLER M01_M01_Cellaraffaircouple_root;
f32 M01_M01_Cellaraffaircouple_KissingState_enter(ScriptState *pSS);
void M01_M01_Cellaraffaircouple_KissingState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellaraffaircouple_KissingState_on_evm01_kissgo(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellaraffaircouple_KissingState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellaraffaircouple_KissingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellaraffaircouple_KissingState_run(ScriptState *pSS);
f32 M01_M01_Cellaraffaircouple_root_enter(ScriptState *pSS);
f32 M01_M01_Cellaraffaircouple_WalkToKissPointState_enter(ScriptState *pSS);
f32 M01_M01_Cellaraffaircouple_WalkToKissPointState_destroy(ScriptState *pSS);
f32 M01_M01_Cellaraffaircouple_WalkToKissPointState_run(ScriptState *pSS);
void M01_M01_Cellaraffaircouple_Imports(ScriptState *pSS);
f32 M01_M01_Cellaraffaircouple_StartKissState_enter(ScriptState *pSS);
void M01_M01_Cellaraffaircouple_StartKissState_on_evm01_kissinterrupt(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellaraffaircouple_StartKissState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellaraffaircouple_StartKissState_run(ScriptState *pSS);
f32 M01_M01_Cellaraffaircouple_EndKissState_run(ScriptState *pSS);
f32 M01_M01_Cellaraffaircouple_PlayKissLoop(ScriptState *pSS);
f32 M01_M01_Cellaraffaircouple_SignalKissGoState_enter(ScriptState *pSS);
void M01_M01_Cellaraffaircouple_SignalKissGoState_on_evm01_kissgo(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellaraffaircouple_SignalKissGoState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellaraffaircouple_SignalKissGoState_run(ScriptState *pSS);
void M01_M01_Cellaraffaircouple_on_evm01_comekiss(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellaraffaircouple_on_evm01_kissready(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellaraffaircouple_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellaraffaircouple_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellaraffaircouple_root_run(ScriptState *pSS);
void M01_M01_Cellaraffaircouple_StaticImports(ScriptState *pSS);
void M01_M01_Cellaraffaircouple_Initialize(void);
void M01_M01_Cellaraffaircouple_UnpackResources(ScriptState *pSS);
void M01_M01_Cellaraffaircouple_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Cellaraffaircouple_functions[] = {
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
static const STATECONTROLLER *const M01_M01_Cellaraffaircouple_virtual_states[] = {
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
    &M01_M01_Cellaraffaircouple_WalkToKissPointState,
    &M01_M01_Cellaraffaircouple_StartKissState,
};
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_KissingState_enter_fc = { M01_M01_Cellaraffaircouple_KissingState_enter, sizeof(M01_M01_Cellaraffaircouple_KissingState_enter_Frame), SC_LOCALS_SIZE(M01_M01_Cellaraffaircouple_KissingState_enter_Frame, direction), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_KissingState_run_fc = { M01_M01_Cellaraffaircouple_KissingState_run, sizeof(M01_M01_Cellaraffaircouple_KissingState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellaraffaircouple_KissingState_run_Frame, partnerScript), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_root_enter_fc = { M01_M01_Cellaraffaircouple_root_enter, sizeof(M01_M01_Cellaraffaircouple_root_enter_Frame), SC_LOCALS_SIZE(M01_M01_Cellaraffaircouple_root_enter_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_WalkToKissPointState_enter_fc = { M01_M01_Cellaraffaircouple_WalkToKissPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_WalkToKissPointState_destroy_fc = { M01_M01_Cellaraffaircouple_WalkToKissPointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_WalkToKissPointState_run_fc = { M01_M01_Cellaraffaircouple_WalkToKissPointState_run, sizeof(M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_StartKissState_enter_fc = { M01_M01_Cellaraffaircouple_StartKissState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_StartKissState_run_fc = { M01_M01_Cellaraffaircouple_StartKissState_run, sizeof(M01_M01_Cellaraffaircouple_StartKissState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellaraffaircouple_StartKissState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_EndKissState_run_fc = { M01_M01_Cellaraffaircouple_EndKissState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_PlayKissLoop_fc = { M01_M01_Cellaraffaircouple_PlayKissLoop, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_SignalKissGoState_enter_fc = { M01_M01_Cellaraffaircouple_SignalKissGoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_SignalKissGoState_run_fc = { M01_M01_Cellaraffaircouple_SignalKissGoState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellaraffaircouple_root_run_fc = { M01_M01_Cellaraffaircouple_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M01_M01_Cellaraffaircouple_root = { &M01_M01_Cellaraffaircouple_root_run_fc, &M01_M01_Cellaraffaircouple_root_enter_fc, 0, 0, M01_M01_Cellaraffaircouple_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M01_M01_Cellaraffaircouple_KissingState = { &M01_M01_Cellaraffaircouple_KissingState_run_fc, &M01_M01_Cellaraffaircouple_KissingState_enter_fc, 0, M01_M01_Cellaraffaircouple_KissingState_messages, M01_M01_Cellaraffaircouple_functions, 2, 5, &M01_M01_Cellaraffaircouple_root, 0 };
const STATECONTROLLER M01_M01_Cellaraffaircouple_WalkToKissPointState = { &M01_M01_Cellaraffaircouple_WalkToKissPointState_run_fc, &M01_M01_Cellaraffaircouple_WalkToKissPointState_enter_fc, &M01_M01_Cellaraffaircouple_WalkToKissPointState_destroy_fc, 0, M01_M01_Cellaraffaircouple_functions, 2, 5, &M01_M01_Cellaraffaircouple_root, 0 };
const STATECONTROLLER M01_M01_Cellaraffaircouple_StartKissState = { &M01_M01_Cellaraffaircouple_StartKissState_run_fc, &M01_M01_Cellaraffaircouple_StartKissState_enter_fc, 0, M01_M01_Cellaraffaircouple_StartKissState_messages, M01_M01_Cellaraffaircouple_functions, 2, 5, &M01_M01_Cellaraffaircouple_root, 0 };
const STATECONTROLLER M01_M01_Cellaraffaircouple_EndKissState = { &M01_M01_Cellaraffaircouple_EndKissState_run_fc, 0, 0, 0, M01_M01_Cellaraffaircouple_functions, 2, 5, &M01_M01_Cellaraffaircouple_root, 0 };
const STATECONTROLLER M01_M01_Cellaraffaircouple_SignalKissGoState = { &M01_M01_Cellaraffaircouple_SignalKissGoState_run_fc, &M01_M01_Cellaraffaircouple_SignalKissGoState_enter_fc, 0, M01_M01_Cellaraffaircouple_SignalKissGoState_messages, M01_M01_Cellaraffaircouple_functions, 2, 5, &M01_M01_Cellaraffaircouple_root, 0 };
static const SCRIPTIMPORT M01_M01_Cellaraffaircouple_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Cellaraffaircouple_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Cellaraffaircouple = {
    "M01_M01_Cellaraffaircouple",
    sizeof(M01_M01_Cellaraffaircouple_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M01_M01_Cellaraffaircouple_root,
    &__ob_script_Alllevels_Civilian,
    M01_M01_Cellaraffaircouple_virtual_states,
    M01_M01_Cellaraffaircouple_ProcessMessage,
    M01_M01_Cellaraffaircouple_Initialize,
    M01_M01_Cellaraffaircouple_statics,
    M01_M01_Cellaraffaircouple_Imports,
    M01_M01_Cellaraffaircouple_StaticImports,
    M01_M01_Cellaraffaircouple_UnpackResources,
    M01_M01_Cellaraffaircouple_UnpackStaticResources,
    M01_M01_Cellaraffaircouple_properties
};

f32 M01_M01_Cellaraffaircouple_KissingState_enter(ScriptState *pSS) {
    v3 *direction;
    LocalVarEntry *pFrame;
    M01_M01_Cellaraffaircouple_KissingState_enter_Frame *frame;
    volatile M01_M01_Cellaraffaircouple_KissingState_enter_Frame *vframe;
    v3 *partnerOffset;
    v3 *partnerPosition;
    v3 *position;
    v3 *kissOffset;
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellaraffaircouple_KissingState_enter_Frame *)pFrame;
    vframe = (volatile M01_M01_Cellaraffaircouple_KissingState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->flags |= 6;
        if (pScriptVariables->partnerAnchor != 0) {
            direction = &frame->direction;
            position = (v3 *)&frame->positionX;
            partnerOffset = &frame->partnerOffset;
            ScriptImports.Zgeom__Getposdir(pScriptVariables->kissPoint, position, direction);
            partnerPosition = (v3 *)&frame->partnerPositionX;
            kissOffset = (v3 *)&frame->kissOffsetX;
            ScriptImports.Math__Vcpy((v3 *)&frame->directionX, direction);
            ScriptImports.Zhm3Actor__Setposdiractor(pSS->m_rThis, position, direction);
            ScriptImports.Zgeom__Setposition(pScriptVariables->partnerAnchor, 0.0f, 0.0f, 0.0f);
            vframe->partnerPositionX = vframe->positionX;
            vframe->partnerPositionY = vframe->positionY;
            vframe->partnerPositionZ = vframe->positionZ;
            ScriptImports.Math__Vcpy(partnerOffset, direction);
            ScriptImports.Math__Vscalar(partnerOffset, partnerOffset, -17.0f);
            ScriptImports.Math__Vadd(partnerPosition, partnerPosition, partnerOffset);
            ScriptImports.Math__Vneg(direction);
            vframe->kissOffsetZ = vframe->directionX;
            vframe->kissOffsetX = vframe->directionZ;
            vframe->kissOffsetY = vframe->directionY;
            vframe->kissOffsetZ = -vframe->kissOffsetZ;
            ScriptImports.Math__Vscalar(kissOffset, kissOffset, 15.0f);
            ScriptImports.Math__Vadd(partnerPosition, partnerPosition, kissOffset);
            ScriptImports.Zgeom__Setposdir(pScriptVariables->partnerAnchor, partnerPosition, direction);
            vframe->partner2 = pScriptVariables->partner2;
            ScriptImports.Zhm3Actor__Setposdiractor(vframe->partner2, partnerPosition, direction);
        }
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cellaraffaircouple_KissingState_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M01_M01_Cellaraffaircouple_KissingState_on_evm01_kissgo(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Cellaraffaircouple_KissingState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Cellaraffaircouple_KissingState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M01_M01_Cellaraffaircouple_KissingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M01_M01_Cellaraffaircouple_KissingState_on_perception(pSS, msg, pData);
        return;
    case MSG_evm01_kissgo:
        M01_M01_Cellaraffaircouple_KissingState_on_evm01_kissgo(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M01_M01_Cellaraffaircouple_KissingState_on_actordamage(pSS, msg, pData);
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

f32 M01_M01_Cellaraffaircouple_KissingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellaraffaircouple_KissingState_run_Frame *frame;
    const volatile M01_M01_Cellaraffaircouple_KissingState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 affairFlags2;
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellaraffaircouple_KissingState_run_Frame *)pFrame;
    vframe = (const volatile M01_M01_Cellaraffaircouple_KissingState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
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
        if (pScriptVariables->partnerAnchor != 0) {
            affairFlags2 = pScriptVariables->affairFlags;
            if (affairFlags2 & 1) {
                pScriptVariables->affairFlags = affairFlags2 & ~1;
                frame->partnerScript = SF.FindScriptStateByRef(pScriptVariables->partner2, "m01.m01_cellaraffaircouple");
                pSS->m_Flags |= SC_KEEP_RUNNING;
                __ob_rt_call(pSS, pFrame, 2, &M01_M01_Cellaraffaircouple_PlayKissLoop_fc);
                return SC_CONTINUE;
            }
        }
wait_retry:
        pFrame->m_lFunctionIndex = 4;
        return 0.1f;
    case 2:
        return __ob_rt_alien_call(pSS, vframe->partnerScript, pFrame, 3U, &M01_M01_Cellaraffaircouple_PlayKissLoop_fc);
    case 3:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
        goto wait_retry;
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

f32 M01_M01_Cellaraffaircouple_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 kissDir;
        v3 offsetDir;
        v3 kissPos;
        v3 partnerPos;
    } AffairRootFrame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Cellaraffaircouple_Variables *vars = pSS->m_pScriptVariables;
    AffairRootFrame *frame = (AffairRootFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(LocalVarEntry));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        vars->kissStartClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_Start");
        vars->kissLoopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss");
        vars->kissStopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kiss_Stop");
        vars->kissReady = 0;
        vars->flag290_0 = 1;
        vars->kissEndTime = 0.0f;
        vars->civilianPerception = 1;
        vars->armedResponse = 0;
        vars->idleState = &M01_M01_Cellaraffaircouple_KissingState;
        vars->perception.level = eInterestlevel_Neutral;
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        if (vars->partnerAnchor != 0) {
            ScriptImports.Zgeom__Getposdir(vars->kissPoint, &frame->kissPos, &frame->kissDir);
            ScriptImports.Zgeom__Setposition(vars->partnerAnchor, 0.0f, 0.0f, 0.0f);
            *(volatile v3 *)&frame->partnerPos = *(const volatile v3 *)&frame->kissPos;
            ScriptImports.Math__Vcpy(&frame->offsetDir, &frame->kissDir);
            ScriptImports.Math__Vscalar(&frame->offsetDir, &frame->offsetDir, -71.0f);
            ScriptImports.Math__Vadd(&frame->partnerPos, &frame->partnerPos, &frame->offsetDir);
            ScriptImports.Math__Vneg(&frame->kissDir);
            ScriptImports.Zgeom__Setposdir(vars->partnerAnchor, &frame->partnerPos, &frame->kissDir);
            break;
        }
        pFrame->m_lFunctionIndex = 3;
        return 1.0f;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellaraffaircouple_WalkToKissPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M01_M01_Cellaraffaircouple_WalkToKissPointState;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellaraffaircouple_WalkToKissPointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Children;

f32 M01_M01_Cellaraffaircouple_WalkToKissPointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Frame *frame;
    LocalVarEntry *child;
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cellaraffaircouple_WalkToKissPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->kissPoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(volatile ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (pScriptVariables->partnerAnchor != 0) {
            SF.SendCommand(pScriptVariables->partner2, MSG_evm01_kissready, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        }
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cellaraffaircouple_SignalKissGoState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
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

void M01_M01_Cellaraffaircouple_Imports(ScriptState *pSS) {
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->kissPoint, sizeof(pScriptVariables->kissPoint));
    SF.Input(&pScriptVariables->partnerAnchor, sizeof(pScriptVariables->partnerAnchor));
    SF.Input(&pScriptVariables->partner2, sizeof(pScriptVariables->partner2));
}

f32 M01_M01_Cellaraffaircouple_StartKissState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 deadline;
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->partnerAnchor != 0) {
            pScriptVariables->kissEndTime = (f32)(ScriptImports.Engine__Gettime() + 20.0f);
            break;
        }
        deadline = ScriptImports.Engine__Gettime() + 20.0f;
        pScriptVariables->kissEndTime = (f32)(deadline + 100.0f);
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cellaraffaircouple_StartKissState_on_evm01_kissinterrupt(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Cellaraffaircouple_EndKissState;
    __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Cellaraffaircouple_StartKissState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm01_kissinterrupt:
        M01_M01_Cellaraffaircouple_StartKissState_on_evm01_kissinterrupt(pSS, msg, pData);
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

f32 M01_M01_Cellaraffaircouple_StartKissState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 kissDir;
        v3 unusedVec;
        v3 kissPos;
    } AffairState3Frame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 endFrame;
        f32 speed;
        f32 blendTime;
        sptr reserved;
        anim clip;
        u8 pad2E[2];
        v3 direction;
        v3 position;
    } PlayInterpAnimArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayLoopAnimArgs;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Cellaraffaircouple_Variables *vars = pSS->m_pScriptVariables;
    AffairState3Frame *frame = (AffairState3Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile PlayInterpAnimArgs *args;
        ScriptImports.Zgeom__Getposdir(vars->kissPoint, &frame->kissPos, &frame->kissDir);
        ScriptImports.Math__Vneg(&frame->kissDir);
        ScriptImports.Zlink__Getanimendpoint(pSS->m_rThis, vars->kissStartClip, vars->kissPoint, &frame->kissPos);
        args = (volatile PlayInterpAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->kissStartClip;
        args->position = *(const volatile v3 *)&frame->kissPos;
        args->direction = *(const volatile v3 *)&frame->kissDir;
        args->endFrame = -1.0f;
        args->blendTime = 0.0f;
        args->startFrame = -1.0f;
        args->speed = 1.0f;
        args->mode = ANIMCON_StopMatching;
        args->reserved = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile PlayLoopAnimArgs *args = (volatile PlayLoopAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->kissLoopClip;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 4:
    case 5:
kiss_wait_check:
        if (!(ScriptImports.Engine__Gettime() >= vars->kissEndTime)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            if (vars->gender == 1) {
                pFrame->m_lFunctionIndex = 7;
                return 7.0f;
            case 7:;
            } else {
                pFrame->m_lFunctionIndex = 8;
                return 5.0f;
            case 8:;
            }
            goto kiss_wait_check;
        }
    case 9:
        if (vars->partnerAnchor != 0) {
            SF.SendCommand(vars->partner2, MSG_evm01_kissinterrupt, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10:
            vars->kissReady = 0;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cellaraffaircouple_EndKissState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 11:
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
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cellaraffaircouple_EndKissState_run_Children;

f32 M01_M01_Cellaraffaircouple_EndKissState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cellaraffaircouple_EndKissState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cellaraffaircouple_EndKissState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->kissStopClip;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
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

f32 M01_M01_Cellaraffaircouple_PlayKissLoop(ScriptState *pSS) {
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        *(u16 *)&next->clip = (u16)pScriptVariables->kissLoopClip;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellaraffaircouple_SignalKissGoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cellaraffaircouple_SignalKissGoState_on_evm01_kissgo(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Cellaraffaircouple_StartKissState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Cellaraffaircouple_SignalKissGoState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm01_kissgo:
        M01_M01_Cellaraffaircouple_SignalKissGoState_on_evm01_kissgo(pSS, msg, pData);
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

f32 M01_M01_Cellaraffaircouple_SignalKissGoState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *target;
        u8 pad20[4];
    } StateChangeArgs;
    enum { FlagReadyToKiss = 2 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cellaraffaircouple_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(StateChangeArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(StateChangeArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->affairFlags & FlagReadyToKiss) {
            SF.SendCommand(vars->partner2, MSG_evm01_kissgo, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
            ((StateChangeArgs *)pFrame->m_pNextVariables)->target = &M01_M01_Cellaraffaircouple_StartKissState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 1.0f;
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

void M01_M01_Cellaraffaircouple_on_evm01_comekiss(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Cellaraffaircouple_WalkToKissPointState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M01_M01_Cellaraffaircouple_on_evm01_kissready(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->kissReady = 1;
}

void M01_M01_Cellaraffaircouple_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M01_M01_Cellaraffaircouple_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        SF.SendCommand(pScriptVariables->partner2, MSG_evm01_comekiss, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Cellaraffaircouple_WalkToKissPointState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M01_M01_Cellaraffaircouple_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M01_M01_Cellaraffaircouple_on_waypointnotify(pSS, msg, pData);
        return;
    case MSG_evm01_kissready:
        M01_M01_Cellaraffaircouple_on_evm01_kissready(pSS, msg, pData);
        return;
    case MSG_evm01_comekiss:
        M01_M01_Cellaraffaircouple_on_evm01_comekiss(pSS, msg, pData);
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

f32 M01_M01_Cellaraffaircouple_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M01_M01_Cellaraffaircouple_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cellaraffaircouple_root_enter_fc);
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

void M01_M01_Cellaraffaircouple_StaticImports(ScriptState *pSS) {
}

void M01_M01_Cellaraffaircouple_Initialize(void) {
}

void M01_M01_Cellaraffaircouple_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Cellaraffaircouple_UnpackStaticResources(ScriptState *pSS) {
}
