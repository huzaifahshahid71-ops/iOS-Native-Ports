#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M03_M03_CARPENTERSHOOTINGRATS_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    s8 count; \
    s8 ratCount; \
    u8 unknown292[2]; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state4Target; \
    REF gun; \
    REF gunPosition; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state2NextState; \
    s32 resourceId; \
    REF ratList; \
    REF rats;

typedef struct {
    M03_M03_CARPENTERSHOOTINGRATS_VARIABLES
} M03_M03_Carpentershootingrats_Variables;
typedef char check_m03_m03_carpentershootingrats_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Carpentershootingrats_Variables) == 0x2b0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 pickedUp : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M03_M03_Carpentershootingrats_FetchGun_Frame;
typedef char check_m03_m03_carpentershootingrats_fetchgun_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpentershootingrats_FetchGun_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 rat;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Carpentershootingrats_FindTargetRat_Frame;
typedef char check_m03_m03_carpentershootingrats_findtargetrat_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpentershootingrats_FindTargetRat_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    uptr target;
    union {
        u8 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 flags18Pad[3];
    s32 sourceRef;
    f32 angletoobject;
} M03_M03_Carpentershootingrats_FireGunAtTarget_Frame;
typedef char check_m03_m03_carpentershootingrats_firegunattarget_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpentershootingrats_FireGunAtTarget_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M03_M03_Carpentershootingrats_PutAwayGun_Frame;
typedef char check_m03_m03_carpentershootingrats_putawaygun_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpentershootingrats_PutAwayGun_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 nr;
    u8 unknown15[3];
    s32 walkResult;
} M03_M03_Carpentershootingrats_ShootRatsState_run_Frame;
typedef char check_m03_m03_carpentershootingrats_shootratsstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpentershootingrats_ShootRatsState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M03_M03_Carpentershootingrats_FetchGunState_run_Frame;
typedef char check_m03_m03_carpentershootingrats_fetchgunstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpentershootingrats_FetchGunState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 counter;
    u8 unknown16[2];
} M03_M03_Carpentershootingrats_ShootTargetRatState_run_Frame;
typedef char check_m03_m03_carpentershootingrats_shoottargetratstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Carpentershootingrats_ShootTargetRatState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemDefaultAnimation_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;

const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FireGunAtTarget_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FetchGun_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_PutAwayGun_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootRatsState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FindTargetRat_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootRatsState_run_fc;
const STATECONTROLLER M03_M03_Carpentershootingrats_ShootRatsState;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FetchGunState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FetchGunState_run_fc;
const STATECONTROLLER M03_M03_Carpentershootingrats_FetchGunState;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_PutAwayGunState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_PutAwayGunState_run_fc;
const STATECONTROLLER M03_M03_Carpentershootingrats_PutAwayGunState;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_root_run_fc;
const STATECONTROLLER M03_M03_Carpentershootingrats_root;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootTargetRatState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootTargetRatState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootTargetRatState_run_fc;
const STATECONTROLLER M03_M03_Carpentershootingrats_ShootTargetRatState;
f32 M03_M03_Carpentershootingrats_root_enter(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_FireGunAtTarget(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_FetchGun(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_PutAwayGun(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_ShootRatsState_enter(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_FindTargetRat(ScriptState *pSS);
void M03_M03_Carpentershootingrats_ShootRatsState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpentershootingrats_ShootRatsState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpentershootingrats_ShootRatsState_run(ScriptState *pSS);
void M03_M03_Carpentershootingrats_Imports(ScriptState *pSS);
void M03_M03_Carpentershootingrats_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Carpentershootingrats_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Carpentershootingrats_FetchGunState_enter(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_FetchGunState_run(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_PutAwayGunState_enter(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_PutAwayGunState_run(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_root_run(ScriptState *pSS);
void M03_M03_Carpentershootingrats_StaticImports(ScriptState *pSS);
void M03_M03_Carpentershootingrats_Initialize(void);
f32 M03_M03_Carpentershootingrats_ShootTargetRatState_enter(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_ShootTargetRatState_destroy(ScriptState *pSS);
f32 M03_M03_Carpentershootingrats_ShootTargetRatState_run(ScriptState *pSS);
void M03_M03_Carpentershootingrats_UnpackResources(ScriptState *pSS);
void M03_M03_Carpentershootingrats_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Carpentershootingrats_functions[] = {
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
    &M03_M03_Carpentershootingrats_PutAwayGun_fc,
};
static const STATECONTROLLER *const M03_M03_Carpentershootingrats_virtual_states[] = {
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
    &M03_M03_Carpentershootingrats_ShootRatsState,
    &M03_M03_Carpentershootingrats_PutAwayGunState,
};
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_root_enter_fc = { M03_M03_Carpentershootingrats_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FireGunAtTarget_fc = { M03_M03_Carpentershootingrats_FireGunAtTarget, sizeof(M03_M03_Carpentershootingrats_FireGunAtTarget_Frame), SC_LOCALS_SIZE(M03_M03_Carpentershootingrats_FireGunAtTarget_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FetchGun_fc = { M03_M03_Carpentershootingrats_FetchGun, sizeof(M03_M03_Carpentershootingrats_FetchGun_Frame), SC_LOCALS_SIZE(M03_M03_Carpentershootingrats_FetchGun_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_PutAwayGun_fc = { M03_M03_Carpentershootingrats_PutAwayGun, sizeof(M03_M03_Carpentershootingrats_PutAwayGun_Frame), SC_LOCALS_SIZE(M03_M03_Carpentershootingrats_PutAwayGun_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootRatsState_enter_fc = { M03_M03_Carpentershootingrats_ShootRatsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FindTargetRat_fc = { M03_M03_Carpentershootingrats_FindTargetRat, sizeof(M03_M03_Carpentershootingrats_FindTargetRat_Frame), SC_LOCALS_SIZE(M03_M03_Carpentershootingrats_FindTargetRat_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootRatsState_run_fc = { M03_M03_Carpentershootingrats_ShootRatsState_run, sizeof(M03_M03_Carpentershootingrats_ShootRatsState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpentershootingrats_ShootRatsState_run_Frame, nr), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FetchGunState_enter_fc = { M03_M03_Carpentershootingrats_FetchGunState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_FetchGunState_run_fc = { M03_M03_Carpentershootingrats_FetchGunState_run, sizeof(M03_M03_Carpentershootingrats_FetchGunState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpentershootingrats_FetchGunState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_PutAwayGunState_enter_fc = { M03_M03_Carpentershootingrats_PutAwayGunState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_PutAwayGunState_run_fc = { M03_M03_Carpentershootingrats_PutAwayGunState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_root_run_fc = { M03_M03_Carpentershootingrats_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootTargetRatState_enter_fc = { M03_M03_Carpentershootingrats_ShootTargetRatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootTargetRatState_destroy_fc = { M03_M03_Carpentershootingrats_ShootTargetRatState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Carpentershootingrats_ShootTargetRatState_run_fc = { M03_M03_Carpentershootingrats_ShootTargetRatState_run, sizeof(M03_M03_Carpentershootingrats_ShootTargetRatState_run_Frame), SC_LOCALS_SIZE(M03_M03_Carpentershootingrats_ShootTargetRatState_run_Frame, unknown16), 0 };
const STATECONTROLLER M03_M03_Carpentershootingrats_root = { &M03_M03_Carpentershootingrats_root_run_fc, &M03_M03_Carpentershootingrats_root_enter_fc, 0, 0, M03_M03_Carpentershootingrats_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Carpentershootingrats_ShootRatsState = { &M03_M03_Carpentershootingrats_ShootRatsState_run_fc, &M03_M03_Carpentershootingrats_ShootRatsState_enter_fc, 0, M03_M03_Carpentershootingrats_ShootRatsState_messages, M03_M03_Carpentershootingrats_functions, 2, 5, &M03_M03_Carpentershootingrats_root, 0 };
const STATECONTROLLER M03_M03_Carpentershootingrats_FetchGunState = { &M03_M03_Carpentershootingrats_FetchGunState_run_fc, &M03_M03_Carpentershootingrats_FetchGunState_enter_fc, 0, 0, M03_M03_Carpentershootingrats_functions, 2, 5, &M03_M03_Carpentershootingrats_root, 0 };
const STATECONTROLLER M03_M03_Carpentershootingrats_PutAwayGunState = { &M03_M03_Carpentershootingrats_PutAwayGunState_run_fc, &M03_M03_Carpentershootingrats_PutAwayGunState_enter_fc, 0, 0, M03_M03_Carpentershootingrats_functions, 2, 5, &M03_M03_Carpentershootingrats_root, 0 };
const STATECONTROLLER M03_M03_Carpentershootingrats_ShootTargetRatState = { &M03_M03_Carpentershootingrats_ShootTargetRatState_run_fc, &M03_M03_Carpentershootingrats_ShootTargetRatState_enter_fc, &M03_M03_Carpentershootingrats_ShootTargetRatState_destroy_fc, 0, M03_M03_Carpentershootingrats_functions, 2, 5, &M03_M03_Carpentershootingrats_root, 0 };
static const SCRIPTIMPORT M03_M03_Carpentershootingrats_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Carpentershootingrats_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Carpentershootingrats = {
    "M03_M03_Carpentershootingrats",
    sizeof(M03_M03_Carpentershootingrats_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Carpentershootingrats_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Carpentershootingrats_virtual_states,
    M03_M03_Carpentershootingrats_ProcessMessage,
    M03_M03_Carpentershootingrats_Initialize,
    M03_M03_Carpentershootingrats_statics,
    M03_M03_Carpentershootingrats_Imports,
    M03_M03_Carpentershootingrats_StaticImports,
    M03_M03_Carpentershootingrats_UnpackResources,
    M03_M03_Carpentershootingrats_UnpackStaticResources,
    M03_M03_Carpentershootingrats_properties
};

f32 M03_M03_Carpentershootingrats_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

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
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        ScriptImports.Item__Setvisibletonpcs(pScriptVariables->gun, 0);
        pScriptVariables->ratCount = ScriptImports.Zlist__Getcount(pScriptVariables->rats);
        pScriptVariables->count = ScriptImports.Zlist__Getcount(pScriptVariables->ratList);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpentershootingrats_FireGunAtTarget(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpentershootingrats_FireGunAtTarget_Frame *frame;
    volatile M03_M03_Carpentershootingrats_FireGunAtTarget_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpentershootingrats_FireGunAtTarget_Frame *)pFrame;
    vframe = (volatile M03_M03_Carpentershootingrats_FireGunAtTarget_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_TurnToFaceObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 5:
        if ((pScriptVariables->actorFlags & HUMAN_FLAG_AIM_WEAPON) && ScriptImports.Zhm3Actor__Isaiminposition(pSS->m_rThis) == 0) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.05f;
        } else {
        case 6:
            frame->angletoobject = ScriptImports.Zgeom__Getangletoobject(pSS->m_rThis, vframe->target);
            if (vframe->angletoobject < 0.0f) {
                frame->angletoobject = -vframe->angletoobject;
            }
            if (60.0f < vframe->angletoobject) {
                ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (u32)vframe->target;
                ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
                ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
                __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
play_gunshot_sound:
            frame->sourceRef = ScriptImports.Audio__Playsound3D(pScriptVariables->resourceId, pSS->m_rThis);
        case 8:
        case 9:
        case 11:
            if (ScriptImports.Audio__Gettimeleft(vframe->sourceRef) <= 0.0f) {
                break;
            }
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10:
            pFrame->m_lFunctionIndex = 11;
            return 0.1f;
        }
        return 0.0f;
    case 7:
        frame->callFlags = (frame->callFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto play_gunshot_sound;
    case 12:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpentershootingrats_FetchGun(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 playFollowUp : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp : 1;
        u8 : 7;
        u8 padding[3];
        REF item;
    } PickUpArguments;
    typedef struct {
        LocalVarEntry header;
        u8 pickedUp : 1;
        u8 armed : 1;
        u8 : 6;
        u8 padding[3];
        ScriptArgumentWord approachResult;
    } FetchGunFrame;
    typedef char check_interaction_frame[(sizeof(void *) != 4 || sizeof(InteractionFrame) == 0x34) ? 1 : -1];
    typedef char check_fetch_gun_frame[(sizeof(void *) != 4 || sizeof(FetchGunFrame) == 0x1C) ? 1 : -1];
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    volatile FetchGunFrame *vframe = (volatile FetchGunFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(InteractionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InteractionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile InteractionFrame *args = (volatile InteractionFrame *)pFrame->m_pNextVariables;
        args->target = variables->gunPosition;
        args->followUp = NULL;
        args->playFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        ((FetchGunFrame *)pFrame)->approachResult = ((volatile InteractionFrame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getowner(variables->gun) == 0) {
            ((PickUpArguments *)pFrame->m_pNextVariables)->item = variables->gun;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_WalkToAndPickUpItemWithRightHand_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        LocalVarEntry *pickUp = pFrame->m_pNextVariables;
        vframe->pickedUp = ((PickUpArguments *)pickUp)->pickedUp;
        vframe->armed = vframe->pickedUp;
        if (!vframe->armed) {
            variables->idleState = &Alllevels_Basefunc_FollowPathState;
            ((ScriptStateChangeArguments *)pickUp)->target = &Alllevels_Basefunc_FollowPathState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 4:
        variables->idleState = &M03_M03_Carpentershootingrats_PutAwayGunState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaceRightHandItemDefaultAnimation_Frame Alllevels_Human_PlaceRightHandItemDefaultAnimation;
} M03_M03_Carpentershootingrats_PutAwayGun_Children;

f32 M03_M03_Carpentershootingrats_PutAwayGun(ScriptState *pSS) {
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Carpentershootingrats_PutAwayGun_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpentershootingrats_PutAwayGun_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpentershootingrats_PutAwayGun_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpentershootingrats_PutAwayGun_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->gunPosition);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Item__Getowner(pScriptVariables->gun) == pSS->m_rThis) {
            ((Alllevels_Human_PlaceRightHandItemDefaultAnimation_Frame *)pFrame->m_pNextVariables)->crateTarget = pScriptVariables->gun;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceRightHandItemDefaultAnimation_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpentershootingrats_ShootRatsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (ScriptImports.Item__Getowner(pScriptVariables->gun) != pSS->m_rThis) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpentershootingrats_FetchGunState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpentershootingrats_FindTargetRat(ScriptState *pSS) {
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeRatCounts[SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, count) - SC_MEMBER_END(M03_M03_Carpentershootingrats_Variables, idleState)];
        s8 hidingPlaceCount;
        s8 ratCount;
        u8 ratCountsPadding[SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, state4Target) - SC_MEMBER_END(M03_M03_Carpentershootingrats_Variables, ratCount)];
        REF targetRat;
        REF gun;
        REF gunPosition;
        u8 beforeGunshotSound[SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, resourceId) - SC_MEMBER_END(M03_M03_Carpentershootingrats_Variables, gunPosition)];
        s32 gunshotSound;
        REF hidingPlaces;
        REF rats;
    } CarpenterVariables;
    typedef char check_carpenter_variables[(sizeof(void *) != 4 || sizeof(CarpenterVariables) == 0x2B0) ? 1 : -1];
    LocalVarEntry *pFrame;
    M03_M03_Carpentershootingrats_FindTargetRat_Frame *frame;
    const volatile M03_M03_Carpentershootingrats_FindTargetRat_Frame *vframe;
    LocalVarEntry *child;
    CarpenterVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpentershootingrats_FindTargetRat_Frame *)pFrame;
    vframe = (const volatile M03_M03_Carpentershootingrats_FindTargetRat_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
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
        frame->rat = 0;
    case 2:
    case 5:
check_next_rat:
        if (vframe->rat < variables->ratCount) {
            if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, ScriptImports.Zlist__Getref(variables->rats, vframe->rat)) < 300.0f) {
                variables->targetRat = ScriptImports.Zlist__Getref(variables->rats, vframe->rat);
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpentershootingrats_ShootTargetRatState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        case 3:
        case 4:
            frame->rat = vframe->rat + 1;
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
            goto check_next_rat;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 0.5f;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Carpentershootingrats_ShootRatsState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeRatCounts[SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, count) - SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, approachSource)];
        s8 hidingPlaceCount;
        s8 ratCount;
        u8 ratCountsPadding[SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, state4Target) - SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, unknown292)];
        REF targetRat;
        REF gun;
        REF gunPosition;
        u8 beforeGunshotSound[SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, resourceId) - SC_MEMBER_OFFSET(M03_M03_Carpentershootingrats_Variables, state2NextState)];
        s32 gunshotSound;
        REF hidingPlaces;
        REF rats;
    } CarpenterVariables;
    typedef char check_carpenter_variables[(sizeof(void *) != 4 || sizeof(CarpenterVariables) == 0x2B0) ? 1 : -1];
    typedef struct {
        REF rvisible;
        int data;
        int extradata;
    } ObjectVisibleMessage;
    CarpenterVariables *variables = pSS->m_pScriptVariables;
    const ObjectVisibleMessage *visible = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));
    s8 rat;

    if (transition == NULL) {
        ZDebugBreak();
    }
    rat = 0;
check_next_rat:
    if (rat < variables->ratCount) {
        if (visible->rvisible == ScriptImports.Zlist__Getref(variables->rats, rat)) {
            variables->targetRat = visible->rvisible;
            transition->target = &M03_M03_Carpentershootingrats_ShootTargetRatState;
            __ob_rt_call_state(pSS, &transition->header, 10, &__ob_rt_change_state);
        }
        rat++;
        goto check_next_rat;
    }
    while (pSS->m_pMessageHandler != NULL) {
        const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
        pSS->m_pMessageHandler = creator->m_pParentCreator;
        if (creator->ProcessMessage != NULL) {
            creator->ProcessMessage(pSS, msg, pData);
            break;
        }
    }
    SF.Free(transition);
}

void M03_M03_Carpentershootingrats_ShootRatsState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Carpentershootingrats_ShootRatsState_on_objectvisible(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Carpentershootingrats_FindTargetRat_Frame M03_M03_Carpentershootingrats_FindTargetRat;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpentershootingrats_ShootRatsState_run_Children;

f32 M03_M03_Carpentershootingrats_ShootRatsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Carpentershootingrats_ShootRatsState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Carpentershootingrats_ShootRatsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpentershootingrats_ShootRatsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpentershootingrats_ShootRatsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Carpentershootingrats_FindTargetRat_fc);
        return SC_CONTINUE;
    case 2:
        vframe->nr = 0;
    case 3:
    case 7:
check_next_rat_waypoint:
        if ((s8)vframe->nr < pScriptVariables->count) {
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->target = ScriptImports.Zlist__Getref(pScriptVariables->ratList, (s32)(s8)vframe->nr);
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->followUp = &M03_M03_Carpentershootingrats_FindTargetRat_fc;
                args->runFollowUp = 0;
            }
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpentershootingrats_PutAwayGunState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
            args->playbackMode = 0x801;
            args->from = 0.0f;
            args->to = -1.0f;
            args->speed = 2.0f;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
        vframe->nr = vframe->nr + 1;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto check_next_rat_waypoint;
    case 9:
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

void M03_M03_Carpentershootingrats_Imports(ScriptState *pSS) {
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->gun, sizeof(pScriptVariables->gun));
    SF.Input(&pScriptVariables->gunPosition, sizeof(pScriptVariables->gunPosition));
    SF.Input(&pScriptVariables->state2NextState, sizeof(pScriptVariables->state2NextState));
    SF.Input(&pScriptVariables->rats, sizeof(pScriptVariables->rats));
    SF.Input(&pScriptVariables->ratList, sizeof(pScriptVariables->ratList));
    SF.Input(&pScriptVariables->resourceId, sizeof(pScriptVariables->resourceId));
}

void M03_M03_Carpentershootingrats_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (payload->event == 1)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Carpentershootingrats_FetchGunState;
        __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Carpentershootingrats_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M03_M03_Carpentershootingrats_on_waypointnotify(pSS, msg, pData);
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

f32 M03_M03_Carpentershootingrats_FetchGunState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->state4Target = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    M03_M03_Carpentershootingrats_FetchGun_Frame M03_M03_Carpentershootingrats_FetchGun;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpentershootingrats_FetchGunState_run_Children;

f32 M03_M03_Carpentershootingrats_FetchGunState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpentershootingrats_FetchGunState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpentershootingrats_FetchGunState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpentershootingrats_FetchGunState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpentershootingrats_FetchGunState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->gun) != pSS->m_rThis) {
            __ob_rt_call(pSS, pFrame, 2, &M03_M03_Carpentershootingrats_FetchGun_fc);
            return SC_CONTINUE;
        }
    case 2: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state2NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M03_M03_Carpentershootingrats_ShootRatsState;
        frame->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next)->result;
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

f32 M03_M03_Carpentershootingrats_PutAwayGunState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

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
    M03_M03_Carpentershootingrats_PutAwayGun_Frame M03_M03_Carpentershootingrats_PutAwayGun;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpentershootingrats_PutAwayGunState_run_Children;

f32 M03_M03_Carpentershootingrats_PutAwayGunState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpentershootingrats_PutAwayGunState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpentershootingrats_PutAwayGunState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Carpentershootingrats_PutAwayGun_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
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

f32 M03_M03_Carpentershootingrats_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Carpentershootingrats_root_enter_fc);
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

void M03_M03_Carpentershootingrats_StaticImports(ScriptState *pSS) {
}

void M03_M03_Carpentershootingrats_Initialize(void) {
}

f32 M03_M03_Carpentershootingrats_ShootTargetRatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        if (((sptr)pScriptVariables->state4Target) == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpentershootingrats_PutAwayGunState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Carpentershootingrats_ShootTargetRatState_destroy(ScriptState *pSS) {
    Alllevels_Human_AimWeaponAtObject_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_AimWeaponAtObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_AimWeaponAtObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables;
        next->duration = 0;
        next->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Setweapon(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Human_AimWeaponAtObject_Frame Alllevels_Human_AimWeaponAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M03_M03_Carpentershootingrats_FireGunAtTarget_Frame M03_M03_Carpentershootingrats_FireGunAtTarget;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Carpentershootingrats_ShootTargetRatState_run_Children;

f32 M03_M03_Carpentershootingrats_ShootTargetRatState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Carpentershootingrats_ShootTargetRatState_run_Frame *frame;
    volatile M03_M03_Carpentershootingrats_ShootTargetRatState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Carpentershootingrats_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Carpentershootingrats_ShootTargetRatState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Carpentershootingrats_ShootTargetRatState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Carpentershootingrats_ShootTargetRatState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Carpentershootingrats_ShootTargetRatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Setweapon(pSS->m_rThis, pScriptVariables->gun);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)pScriptVariables->state4Target;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnResult = (vframe->turnResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = (uptr)pScriptVariables->state4Target;
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->counter = 0;
    case 4:
    case 7:
loop_check:
        if ((s8)vframe->counter < 0xA) {
            {
                ((volatile M03_M03_Carpentershootingrats_FireGunAtTarget_Frame *)pFrame->m_pNextVariables)->target = ((uptr)pScriptVariables->state4Target);
            }
            __ob_rt_call(pSS, pFrame, 5, &M03_M03_Carpentershootingrats_FireGunAtTarget_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->target = 0;
        ((volatile Alllevels_Human_AimWeaponAtObject_Frame *)pFrame->m_pNextVariables)->duration = 0.0f;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_AimWeaponAtObject_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
        frame->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto loop_check;
    case 9:
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->playbackMode = 0x801;
        *(SC_POINTER_TYPED_WORD(STATECONTROLLER *)volatile *)&((Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->from = 0;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->to = -1.0f;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->speed = 2.0f;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 10:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Carpentershootingrats_PutAwayGunState;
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

void M03_M03_Carpentershootingrats_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Carpentershootingrats_UnpackStaticResources(ScriptState *pSS) {
}
