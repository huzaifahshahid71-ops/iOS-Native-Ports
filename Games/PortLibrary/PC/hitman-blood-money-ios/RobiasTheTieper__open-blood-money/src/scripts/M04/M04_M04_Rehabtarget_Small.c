#include "openblood/decompiled.h"
#include "M04_M04_Rehabtargetbase.h"
#include "payloads.h"
#include "module-support.h"
#include "Alllevels/Civilian.h"
#include "Alllevels/Useable_Useable_Sitdown.h"

#define M04_M04_REHABTARGET_SMALL_VARIABLES \
    M04_M04_REHABTARGETBASE_VARIABLES \
    union { \
        u32 smallTargetFlags; \
        struct { \
            u8 globeCameraShown : 1; \
            u8 flag310_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 poolStartTime; \
    REF unknown318; \
    REF globeObj; \
    REF pool; \
    REF chair; \
    u8 unknown328[48];

typedef struct {
    M04_M04_REHABTARGET_SMALL_VARIABLES
} M04_M04_Rehabtarget_Small_Variables;
typedef char check_m04_m04_rehabtarget_small_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Small_Variables) == 0x358) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 end;
    f32 land;
    f32 speed;
    f32 start;
    REF target;
    anim clip;
    u8 unknown2E[2];
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    u32 targetCopy;
    v3 position;
} M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame;
typedef char check_m04_m04_rehabtarget_small_playanimationalignedtotarget_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 transferFlags;
    u8 unknown15[3];
    v3 direction;
    v3 position;
} M04_M04_Rehabtarget_Small_OperateGlobe_Frame;
typedef char check_m04_m04_rehabtarget_small_operateglobe_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Small_OperateGlobe_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
    v3 direction;
    v3 position;
} M04_M04_Rehabtarget_Small_SitInPoolState_run_Frame;
typedef char check_m04_m04_rehabtarget_small_sitinpoolstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Small_SitInPoolState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
} M04_M04_Rehabtarget_Small_OperateGlobeState_run_Frame;
typedef char check_m04_m04_rehabtarget_small_operateglobestate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Small_OperateGlobeState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 results;
    u8 unknown15[3];
    REF chairScript;
    u8 unknown1C[4];
} M04_M04_Rehabtarget_Small_SitOnChairState_run_Frame;
typedef char check_m04_m04_rehabtarget_small_sitonchairstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Rehabtarget_Small_SitOnChairState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_CheckItemInfectionType_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_root_enter_fc;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_SeekTherapistState;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_CheckAtTherapist_fc;
extern const SCRIPTCREATOR __ob_script_M04_M04_Rehabtargetbase;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_root;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc;
extern const FUNCTIONCONTROLLER M04_M04_Rehabtargetbase_F181_fc;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_SitDownState;
extern const STATECONTROLLER M04_M04_Rehabtargetbase_WaitToMoveState;
void M04_M04_Rehabtargetbase_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_CloseGlobe_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OperateGlobe_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_SitInPoolState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_SitInPoolState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_SitInPoolState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Small_SitInPoolState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OperateGlobeState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OperateGlobeState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OperateGlobeState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Small_OperateGlobeState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_SitOnChairState_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Small_SitOnChairState;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OpenGlobe_fc;
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_root_run_fc;
const STATECONTROLLER M04_M04_Rehabtarget_Small_root;
f32 M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_CloseGlobe(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_OperateGlobe(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_root_enter(ScriptState *pSS);
void M04_M04_Rehabtarget_Small_Imports(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_SitInPoolState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_SitInPoolState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_SitInPoolState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_OperateGlobeState_enter(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_OperateGlobeState_destroy(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_OperateGlobeState_run(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_SitOnChairState_run(ScriptState *pSS);
void M04_M04_Rehabtarget_Small_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Rehabtarget_Small_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M04_M04_Rehabtarget_Small_OpenGlobe(ScriptState *pSS);
void M04_M04_Rehabtarget_Small_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Rehabtarget_Small_root_run(ScriptState *pSS);
void M04_M04_Rehabtarget_Small_StaticImports(ScriptState *pSS);
void M04_M04_Rehabtarget_Small_Initialize(void);
void M04_M04_Rehabtarget_Small_UnpackResources(ScriptState *pSS);
void M04_M04_Rehabtarget_Small_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Rehabtarget_Small_functions[] = {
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
    &M04_M04_Rehabtargetbase_ReactToDamageStatus_fc,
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
    &M04_M04_Rehabtargetbase_PlaySeatedAnimation_fc,
    &M04_M04_Rehabtarget_Small_DisableUpperBodyHoldAnimations_fc,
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
    &M04_M04_Rehabtargetbase_F181_fc,
    &M04_M04_Rehabtargetbase_PlayDrinkSecretFloorAnimation_fc,
    &M04_M04_Rehabtargetbase_CheckAtTherapist_fc,
    &M04_M04_Rehabtarget_Small_CloseGlobe_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M04_M04_Rehabtarget_Small_virtual_states[] = {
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
    &M04_M04_Rehabtargetbase_SeekTherapistState,
    &M04_M04_Rehabtargetbase_SitDownState,
    &M04_M04_Rehabtarget_Small_OperateGlobeState,
};
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_fc = { M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget, sizeof(M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_CloseGlobe_fc = { M04_M04_Rehabtarget_Small_CloseGlobe, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OperateGlobe_fc = { M04_M04_Rehabtarget_Small_OperateGlobe, sizeof(M04_M04_Rehabtarget_Small_OperateGlobe_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Small_OperateGlobe_Frame, transferFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_root_enter_fc = { M04_M04_Rehabtarget_Small_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_SitInPoolState_enter_fc = { M04_M04_Rehabtarget_Small_SitInPoolState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_SitInPoolState_destroy_fc = { M04_M04_Rehabtarget_Small_SitInPoolState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_SitInPoolState_run_fc = { M04_M04_Rehabtarget_Small_SitInPoolState_run, sizeof(M04_M04_Rehabtarget_Small_SitInPoolState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Small_SitInPoolState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OperateGlobeState_enter_fc = { M04_M04_Rehabtarget_Small_OperateGlobeState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OperateGlobeState_destroy_fc = { M04_M04_Rehabtarget_Small_OperateGlobeState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OperateGlobeState_run_fc = { M04_M04_Rehabtarget_Small_OperateGlobeState_run, sizeof(M04_M04_Rehabtarget_Small_OperateGlobeState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Small_OperateGlobeState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_SitOnChairState_run_fc = { M04_M04_Rehabtarget_Small_SitOnChairState_run, sizeof(M04_M04_Rehabtarget_Small_SitOnChairState_run_Frame), SC_LOCALS_SIZE(M04_M04_Rehabtarget_Small_SitOnChairState_run_Frame, results), 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_DisableUpperBodyHoldAnimations_fc = { M04_M04_Rehabtarget_Small_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_OpenGlobe_fc = { M04_M04_Rehabtarget_Small_OpenGlobe, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Rehabtarget_Small_root_run_fc = { M04_M04_Rehabtarget_Small_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Small_root = { &M04_M04_Rehabtarget_Small_root_run_fc, &M04_M04_Rehabtarget_Small_root_enter_fc, 0, 0, M04_M04_Rehabtarget_Small_functions, 1, 6, &M04_M04_Rehabtargetbase_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Small_SitInPoolState = { &M04_M04_Rehabtarget_Small_SitInPoolState_run_fc, &M04_M04_Rehabtarget_Small_SitInPoolState_enter_fc, &M04_M04_Rehabtarget_Small_SitInPoolState_destroy_fc, 0, M04_M04_Rehabtarget_Small_functions, 2, 6, &M04_M04_Rehabtarget_Small_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Small_OperateGlobeState = { &M04_M04_Rehabtarget_Small_OperateGlobeState_run_fc, &M04_M04_Rehabtarget_Small_OperateGlobeState_enter_fc, &M04_M04_Rehabtarget_Small_OperateGlobeState_destroy_fc, 0, M04_M04_Rehabtarget_Small_functions, 2, 6, &M04_M04_Rehabtarget_Small_root, 0 };
const STATECONTROLLER M04_M04_Rehabtarget_Small_SitOnChairState = { &M04_M04_Rehabtarget_Small_SitOnChairState_run_fc, 0, 0, 0, M04_M04_Rehabtarget_Small_functions, 2, 6, &M04_M04_Rehabtarget_Small_root, 0 };
static const SCRIPTIMPORT M04_M04_Rehabtarget_Small_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Rehabtarget_Small_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Rehabtarget_Small = {
    "M04_M04_Rehabtarget_Small",
    sizeof(M04_M04_Rehabtarget_Small_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M04_M04_Rehabtarget_Small_root,
    &__ob_script_M04_M04_Rehabtargetbase,
    M04_M04_Rehabtarget_Small_virtual_states,
    M04_M04_Rehabtarget_Small_ProcessMessage,
    M04_M04_Rehabtarget_Small_Initialize,
    M04_M04_Rehabtarget_Small_statics,
    M04_M04_Rehabtarget_Small_Imports,
    M04_M04_Rehabtarget_Small_StaticImports,
    M04_M04_Rehabtarget_Small_UnpackResources,
    M04_M04_Rehabtarget_Small_UnpackStaticResources,
    M04_M04_Rehabtarget_Small_properties
};

f32 M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame *frame;
    volatile M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame *vframe;
    s32 playbackId;
    u16 flags;
    v3 *position;
    v3 *direction;
    M04_M04_Rehabtarget_Small_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame *)pFrame;
    vframe = (volatile M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        position = &frame->position;
        direction = (v3 *)&frame->directionX;
        vframe->targetCopy = vframe->target;
        ScriptImports.Zgeom__Getposdir(vframe->targetCopy, position, direction);
        pScriptVariables->playback = 0;
        vframe->directionX = -vframe->directionX;
        vframe->directionY = -vframe->directionY;
        vframe->directionZ = -vframe->directionZ;
        pScriptVariables->animationFinished = 0;
        playbackId = ScriptImports.Zlink__Playaniminterpolated(pSS->m_rThis, vframe->clip, position, direction, vframe->land, vframe->start, vframe->end, vframe->speed, vframe->playbackMode);
        pScriptVariables->playback = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->status & BASEFUNC_STATUS_ANIMATION_FINISHED)) {
                flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    }
                }
            }
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Small_CloseGlobe(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Small_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->globeController, MSG_m04_closeglobe, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    LocalVarEntry header;
    M04_M04_Rehabtargetbase_CheckItemInfectionType_Frame M04_M04_Rehabtargetbase_CheckItemInfectionType;
} M04_M04_Rehabtarget_Small_OperateGlobe_Children;

f32 M04_M04_Rehabtarget_Small_OperateGlobe(ScriptState *pSS) {
    typedef union {
        u32 all;
        struct {
            u32 : 2;
            u32 busy : 1;
            u32 : 1;
            u32 upperBodyLocked : 1;
            u32 : 27;
        } bits;
    } ActorFlags;
    enum { NoEventCamera = 0x8000 };
    typedef struct {
        ActorFlags flags;
        u8 beforeGlobeAnimation[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Small_Variables, drinkGlobeAnimation) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Small_Variables, lastVisualFlags)];
        anim drinkGlobeAnimation;
        u8 beforeGlobeController[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Small_Variables, globeController) - SC_MEMBER_END(M04_M04_Rehabtarget_Small_Variables, drinkGlobeAnimation)];
        REF globeController;
        u8 beforeGlobeFlags[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Small_Variables, smallTargetFlags) - SC_MEMBER_END(M04_M04_Rehabtarget_Small_Variables, globeController)];
        u32 globeCameraShown : 1;
        u32 : 31;
        u8 beforeGlobe[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Small_Variables, unknown318) - SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Small_Variables, poolStartTime)];
        REF globe;
        REF operatePoint;
        u8 beforeGlobePlacement[SC_MEMBER_OFFSET(M04_M04_Rehabtarget_Small_Variables, unknown328) + 0x18 - SC_MEMBER_END(M04_M04_Rehabtarget_Small_Variables, globeObj)];
        v3 globeDirection;
        v3 globePosition;
    } SmallTargetVariables;
    typedef char check_small_target_layout[(sizeof(void *) != 4 || sizeof(SmallTargetVariables) == 0x358) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 transferFlags;
        u8 unknown[3];
        v3 direction;
        v3 position;
    } OperateFrame;
    typedef char check_operate_frame_layout[(sizeof(void *) != 4 || sizeof(OperateFrame) == 0x30) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 priority;
        f32 duration;
        REF lookAt;
        REF subject;
        eEventCameraType type;
    } CameraArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end, landing, speed, start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction, position;
    } InterpolatedAnimationArguments;
    typedef char check_interpolated_layout[(sizeof(void *) != 4 || sizeof(InterpolatedAnimationArguments) == 0x48) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        REF actor;
        REF item;
    } ItemTransferArguments;
    typedef char check_item_transfer_layout[(sizeof(void *) != 4 || sizeof(ItemTransferArguments) == 0x20) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF item;
    } ItemArguments;
    typedef struct {
        s8 enabled;
    } OperateGlobeMessage;
    enum { ChildFrameSize = sizeof(M04_M04_Rehabtarget_Small_OperateGlobe_Children),
        ExitIndex = 14 };
    enum { PutDownGlobe = 1,
        PickedUpGlobe = 2,
        TransferSucceeded = 1 };
    enum { GlobeCameraPriority = 1,
        PlaybackMode = 1 };
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Small_OperateGlobe_Frame *frame;
    volatile M04_M04_Rehabtarget_Small_OperateGlobe_Frame *vframe;
    SmallTargetVariables *variables;
    OperateGlobeMessage disableOperating;
    OperateGlobeMessage enableOperating;

    pFrame = __ob_rt_frame(pSS);
    OperateFrame *frameView = (OperateFrame *)pFrame;
    frame = (M04_M04_Rehabtarget_Small_OperateGlobe_Frame *)pFrame;
    vframe = (volatile M04_M04_Rehabtarget_Small_OperateGlobe_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = ExitIndex;
    }
    case 1:
        variables->flags.bits.busy = 1;
        ScriptImports.Zgeom__Getposdir(variables->globe, &variables->globePosition, &variables->globeDirection);
        disableOperating.enabled = 0;
        SF.SendCommand(variables->globeController, MSG_m04_enableoperateglobe, &disableOperating, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2: {
        volatile InterpolatedAnimationArguments *animation;

        variables->flags.bits.upperBodyLocked = 1;
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 0);
        ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        ScriptImports.Zgeom__Getposdir(variables->operatePoint, &frameView->position, &frameView->direction);
        vframe->direction.x = -vframe->direction.x;
        vframe->direction.y = -vframe->direction.y;
        vframe->direction.z = -vframe->direction.z;
        if (!(variables->flags.all & NoEventCamera) && !variables->globeCameraShown) {
            volatile CameraArguments *camera = (volatile CameraArguments *)pFrame->m_pNextVariables;
            camera->subject = pSS->m_rThis;
            camera->type = eEventCameraType_TopView;
            camera->priority = GlobeCameraPriority;
            camera->duration = 20.0f;
            camera->lookAt = 0;
            __ob_rt_call_any(pSS, pFrame, 3, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        case 3:
            variables->globeCameraShown = 1;
        }
        animation = (volatile InterpolatedAnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = variables->drinkGlobeAnimation;
        animation->position = vframe->position;
        animation->direction = vframe->direction;
        animation->landing = 90.0f;
        animation->start = 0.0f;
        animation->end = 95.0f;
        animation->speed = 1.0f;
        animation->mode = PlaybackMode;
        animation->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M04_M04_Rehabtarget_Small_OpenGlobe_fc);
        return SC_CONTINUE;
    case 5: {
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkGlobeAnimation;
        segment->mode = PlaybackMode;
        segment->from = 95.0f;
        segment->to = 150.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile ItemTransferArguments *transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->globe;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 7: {
        frame->transferFlags = (vframe->transferFlags & ~PickedUpGlobe) |
            (((const ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & TransferSucceeded) * PickedUpGlobe;
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkGlobeAnimation;
        segment->mode = PlaybackMode;
        segment->from = 150.0f;
        segment->to = 365.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        ((volatile ItemArguments *)pFrame->m_pNextVariables)->item = variables->globe;
        __ob_rt_call(pSS, pFrame, 9, &M04_M04_Rehabtargetbase_CheckItemInfectionType_fc);
        return SC_CONTINUE;
    case 9: {
        volatile ItemTransferArguments *transfer = (volatile ItemTransferArguments *)pFrame->m_pNextVariables;
        transfer->actor = pSS->m_rThis;
        transfer->item = variables->globe;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 10: {
        vframe->transferFlags = (frame->transferFlags & ~PutDownGlobe) |
            (((const volatile ItemTransferArguments *)pFrame->m_pNextVariables)->resultFlags & TransferSucceeded);
        ScriptImports.Zgeom__Setposdir(variables->globe, &variables->globePosition, &variables->globeDirection);
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkGlobeAnimation;
        segment->mode = PlaybackMode;
        segment->from = 365.0f;
        segment->to = 392.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 11:
        __ob_rt_call(pSS, pFrame, 12, &M04_M04_Rehabtarget_Small_CloseGlobe_fc);
        return SC_CONTINUE;
    case 12: {
        volatile ScriptAnimationSegmentFrame *segment = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        segment->clip = variables->drinkGlobeAnimation;
        segment->mode = PlaybackMode;
        segment->from = 392.0f;
        segment->to = 462.0f;
        segment->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 13:
        if (!__ob_rt_check_timeout(pSS, ExitIndex)) {
        case ExitIndex:
            pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
            ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 1);
            variables->flags.bits.upperBodyLocked = 0;
            ScriptImports.Zgeom__Setposdir(variables->globe, &variables->globePosition, &variables->globeDirection);
            enableOperating.enabled = 1;
            SF.SendCommand(variables->globeController, MSG_m04_enableoperateglobe, &enableOperating, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 15)) {
                return 0.0f;
            }
        case 15:
            ScriptImports.Zhm3Actor__Lockubanim(pSS->m_rThis, 1);
            variables->flags.bits.busy = 0;
            break;
        }
        return 0.0f;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Small_root_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(LocalVarEntry) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Rehabtarget_Small_Variables *variables = pSS->m_pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M04_M04_Rehabtargetbase_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->seekingTherapist = "M04/Oneliners/TargetToHMSeekingTherapist/M04_TTHMST_02RehabTargTwo";
        variables->therapistGreeting = "M04/Oneliners/TargetToHMAsTherapist/M04_TTHMAT_02RehabTargTwo";
        variables->monologue = "M04/Oneliners/TherapyMonologues/M04_TM_02RehabTargTwo";
        variables->dissatisfaction = "M04/Oneliners/TherapyDissatisfaction/M04_TD_02RehabTargTwo";
        variables->identification = "M04/Oneliners/TherapyHMIdentification/M04_THMID_02RehabTargTwo";
        variables->flag310_1 = 0;
        variables->globeCameraShown = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M04_M04_Rehabtarget_Small_Imports(ScriptState *pSS) {
    M04_M04_Rehabtarget_Small_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M04_M04_Rehabtargetbase_Imports(pSS);
    SF.Input(&pScriptVariables->globeObj, sizeof(pScriptVariables->globeObj));
    SF.Input(&pScriptVariables->unknown318, sizeof(pScriptVariables->unknown318));
    SF.Input(&pScriptVariables->pool, sizeof(pScriptVariables->pool));
    SF.Input(&pScriptVariables->chair, sizeof(pScriptVariables->chair));
}

f32 M04_M04_Rehabtarget_Small_SitInPoolState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Small_SitInPoolState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 1);
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M04_M04_Rehabtarget_Small_SitInPoolState_run_Children;

f32 M04_M04_Rehabtarget_Small_SitInPoolState_run(ScriptState *pSS) {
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
        ScriptArgumentWord result;
    } InteractionResult;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 end, landing, speed, start;
        const FUNCTIONCONTROLLER *followUp;
        anim clip;
        v3 direction, position;
    } InterpolatedAnimationArguments;
    typedef char check_interpolated_layout[(sizeof(void *) != 4 || sizeof(InterpolatedAnimationArguments) == 0x48) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord returnApproachResult;
        ScriptArgumentWord poolApproachResult;
        v3 direction;
        v3 position;
    } PoolFrame;
    typedef char check_pool_frame_layout[(sizeof(void *) != 4 || sizeof(PoolFrame) == 0x34) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M04_M04_Rehabtarget_Small_SitInPoolState_run_Children),
        PlaybackMode = 1 };
    LocalVarEntry *pFrame;
    volatile M04_M04_Rehabtarget_Small_SitInPoolState_run_Frame *vframe;
    u16 frameSize = ChildFrameSize;
    M04_M04_Rehabtarget_Small_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    PoolFrame *frame = (PoolFrame *)pFrame;
    volatile PoolFrame *vframeView = (volatile PoolFrame *)pFrame;
    vframe = (volatile M04_M04_Rehabtarget_Small_SitInPoolState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->pool;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile InterpolatedAnimationArguments *animation;
        vframeView->poolApproachResult =
            ((const volatile InteractionResult *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 0);
        ScriptImports.Zgeom__Getposdir(variables->pool, &frame->position, &frame->direction);
        vframe->direction.x = -vframe->direction.x;
        vframe->direction.y = -vframe->direction.y;
        vframe->direction.z = -vframe->direction.z;
        animation = (volatile InterpolatedAnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = variables->poolSitDownAnimation;
        animation->position = vframe->position;
        animation->direction = vframe->direction;
        animation->landing = -1.0f;
        animation->start = 0.0f;
        animation->end = -1.0f;
        animation->speed = 1.0f;
        animation->mode = PlaybackMode;
        animation->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        variables->poolStartTime = ScriptImports.Engine__Gettime();
    case 4:
    case 5:
    case 7:
        if (!(ScriptImports.Engine__Gettime() >= variables->poolStartTime + 60.0f)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6: {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->poolLoopAnimation;
            args->playbackMode = PlaybackMode;
        }
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 8: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->poolGetUpAnimation;
        args->playbackMode = PlaybackMode;
    }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9: {
        InteractionArguments *arguments;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 1);
        arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->currentWaypoint;
        arguments->callback = NULL;
        arguments->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 10:
        vframeView->returnApproachResult =
            ((const volatile InteractionResult *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 11:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        } else {
            goto resume;
        }
    }
    return 0.0f;
}

f32 M04_M04_Rehabtarget_Small_OperateGlobeState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;
    M04_M04_Rehabtarget_Small_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        pScriptVariables->idleState = &M04_M04_Rehabtarget_Small_OperateGlobeState;
        SF.SendCommand(self, MSG_deactivate, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Small_OperateGlobeState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame Alllevels_Basefunc_PlayScriptUbAnimation;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    LocalVarEntry header;
    M04_M04_Rehabtarget_Small_OperateGlobe_Frame M04_M04_Rehabtarget_Small_OperateGlobe;
    M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_Frame M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget;
} M04_M04_Rehabtarget_Small_OperateGlobeState_run_Children;

f32 M04_M04_Rehabtarget_Small_OperateGlobeState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct RehabSmallVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *nextState;
        u8 pad_02C[0x100];
        REF currentWaypoint;
        u8 pad_130[0x194];
        anim closeGlobeAnim;
        u8 pad_2C6[0x20];
        anim scratchHeadAnim;
        u8 pad_2E8[0x34];
        REF globeObj;
    };
    struct RehabSmallFrame {
        LocalVarEntry header;
        enum MoveResult approachResult;
        enum MoveResult leaveResult;
    };
    struct MoveObjArgs {
        LocalVarEntry header;
        enum MoveResult result;
        u8 faceTarget : 1;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct UbAnimArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    struct AlignAnimArgs {
        LocalVarEntry header;
        s32 mode;
        f32 blendIn;
        f32 blendOut;
        f32 speed;
        s32 startTime;
        REF target;
        anim clip;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct RehabSmallVars) == 0x320 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct RehabSmallFrame) == 0x1C ? 1 : -1];

    u16 frameSize = sizeof(M04_M04_Rehabtarget_Small_OperateGlobeState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Rehabtarget_Small_Variables *vars = pSS->m_pScriptVariables;
    struct RehabSmallFrame *frame = (struct RehabSmallFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 slotSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        LocalVarEntry *nextVars;
        if (frameSize < slotSize) {
            frameSize = slotSize;
        }
        nextVars = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveObjArgs *move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->globeObj;
        move->followUp = NULL;
        move->faceTarget = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachResult = ((volatile struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        if (!ScriptImports.M04Levelcontrol__Isglobeopen()) {
            __ob_rt_call(pSS, pFrame, 3, &M04_M04_Rehabtarget_Small_OperateGlobe_fc);
            return SC_CONTINUE;
        } else {
            volatile struct UbAnimArgs *ub = (volatile struct UbAnimArgs *)pFrame->m_pNextVariables;
            ub->clip = vars->scratchHeadAnim;
            ((volatile FlagBits8 *)&ub->flags)->b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile struct AlignAnimArgs *align = (volatile struct AlignAnimArgs *)pFrame->m_pNextVariables;
        align->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        align->target = vars->globeObj;
        align->blendOut = -1.0f;
        align->startTime = 0;
        align->blendIn = -1.0f;
        align->speed = 1.0f;
        align->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &M04_M04_Rehabtarget_Small_PlayAnimationAlignedToTarget_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->closeGlobeAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 0.0f;
        playback->to = 14.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &M04_M04_Rehabtarget_Small_CloseGlobe_fc);
        return SC_CONTINUE;
    case 7: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        playback->clip = vars->closeGlobeAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 14.0f;
        playback->to = 24.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
    case 8: {
        volatile struct MoveObjArgs *move;
        vars->idleState = &Alllevels_Basefunc_FollowPathState;
        move = (volatile struct MoveObjArgs *)pFrame->m_pNextVariables;
        move->target = vars->currentWaypoint;
        move->followUp = NULL;
        move->faceTarget = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 9:
        ((volatile struct RehabSmallFrame *)pFrame)->leaveResult = ((struct MoveObjArgs *)pFrame->m_pNextVariables)->result;
        SF.SendCommand(pSS->m_rThis, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

f32 M04_M04_Rehabtarget_Small_SitOnChairState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
    } InteractionResult;
    typedef struct {
        LocalVarEntry header;
        u8 unknown[4];
        REF user;
    } SitArguments;
    typedef struct {
        LocalVarEntry header;
        REF root;
    } ChairArguments;
    typedef struct {
        u8 unknown[SC_MEMBER_OFFSET(Alllevels_Useable_Useable_Sitdown_Variables, sitDuration)];
        s32 chairSetting;
    } ChairVariables;
    typedef struct {
        LocalVarEntry header;
        u8 results;
        u8 unknown[3];
        REF chairScript;
        ScriptArgumentWord approachResult;
    } SitFrame;
    typedef char check_sit_frame_layout[(sizeof(void *) != 4 || sizeof(SitFrame) == 0x20) ? 1 : -1];
    enum { ChildFrameSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame),
        SitDownOffset = 0,
        ChairOffset = 0x18 };
    enum { SatDown = 1 };
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Small_SitOnChairState_run_Frame *frame;
    volatile M04_M04_Rehabtarget_Small_SitOnChairState_run_Frame *vframe;
    u16 frameSize = ChildFrameSize;
    const M04_M04_Rehabtarget_Small_Variables *variables;
    const FUNCTIONCONTROLLER *chairFunction;
    ScriptState *chairState;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Rehabtarget_Small_SitOnChairState_run_Frame *)pFrame;
    vframe = (volatile M04_M04_Rehabtarget_Small_SitOnChairState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated;
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->currentWaypoint;
        arguments->followUp = NULL;
        arguments->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((SitFrame *)pFrame)->approachResult = ((const volatile InteractionResult *)pFrame->m_pNextVariables)->result;
        frame->chairScript = SF.FindScriptStateByRef(variables->chair, "alllevels.useable.useable_sitdown");
        chairFunction = SF.GetAlienVirtualTableEntry(vframe->chairScript, SitDownOffset);
        if (vframe->chairScript != 0) {
            u16 inputSize = chairFunction->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
            }
        }
        ((volatile SitArguments *)pFrame->m_pNextVariables)->user = SF.FindScriptStateByRef(pSS->m_rThis, "alllevels.basefunc");
        return __ob_rt_alien_call(pSS, vframe->chairScript, pFrame, 3, chairFunction);
    case 3:
        vframe->results = (frame->results & ~SatDown) | ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->done;
        chairState = SF.GetAlienScriptState(vframe->chairScript);
        if (chairState == NULL) {
            return SC_TERMINATE;
        }
        ((ChairVariables *)chairState->m_pScriptVariables)->chairSetting = 30;
        chairFunction = SF.GetAlienVirtualTableEntry(vframe->chairScript, ChairOffset);
        if (vframe->chairScript != 0) {
            u16 inputSize = chairFunction->m_lInputSize;
            if (pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
            }
        }
        ((volatile ChairArguments *)pFrame->m_pNextVariables)->root = SF.GetRootScriptStateRef();
        return __ob_rt_alien_call(pSS, vframe->chairScript, pFrame, 4, chairFunction);
    case 4:
        SF.SendCommand(pSS->m_rThis, MSG_activate, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        } else {
            goto resume;
        }
    }
    return 0.0f;
}

void M04_M04_Rehabtarget_Small_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Small_SitOnChairState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    if (payload->event == 2) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Small_OperateGlobeState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    if (payload->event == 3) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Rehabtarget_Small_SitInPoolState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_9:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_9;
        }
    }
    SF.Free(stateFrame);
}

f32 M04_M04_Rehabtarget_Small_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M04_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Rehabtarget_Small_OpenGlobe(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Rehabtarget_Small_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(pScriptVariables->globeController, MSG_m04_openglobe, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Rehabtarget_Small_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M04_M04_Rehabtarget_Small_on_waypointnotify(pSS, msg, pData);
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

f32 M04_M04_Rehabtarget_Small_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Rehabtarget_Small_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Rehabtargetbase_WaitToMoveState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Rehabtarget_Small_StaticImports(ScriptState *pSS) {
}

void M04_M04_Rehabtarget_Small_Initialize(void) {
}

void M04_M04_Rehabtarget_Small_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Rehabtarget_Small_UnpackStaticResources(ScriptState *pSS) {
}
