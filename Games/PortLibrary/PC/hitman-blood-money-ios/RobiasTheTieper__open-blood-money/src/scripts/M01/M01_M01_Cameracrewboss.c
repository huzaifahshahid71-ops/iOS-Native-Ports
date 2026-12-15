#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M01_M01_CAMERACREWBOSS_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 bossFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 starFilmingStarted : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    target3; \
    REF crewMemberA; \
    REF receptionPoint; \
    REF crewMemberB; \
    REF courtyardPointA; \
    REF courtyardPointB; \
    REF courtyardPointC; \
    REF crewMemberC; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    firstTarget; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    secondTarget; \
    anim crossArmsAnim; \
    anim gestureClipC; \
    anim clipboardEndClip; \
    u16 headLookAnim; \
    anim gestureClipA; \
    anim clipboardClip;

typedef struct {
    M01_M01_CAMERACREWBOSS_VARIABLES
} M01_M01_Cameracrewboss_Variables;
typedef char check_m01_m01_cameracrewboss_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrewboss_Variables) == 0x2c8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 speechId3;
    s32 speechId4;
    s32 speechId1;
    s32 speechId2;
    f32 roll;
} M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_Frame;
typedef char check_m01_m01_cameracrewboss_idlenearreceptionwithspeech_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 runToWaypointResult;
} M01_M01_Cameracrewboss_CallCrewState_run_Frame;
typedef char check_m01_m01_cameracrewboss_callcrewstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrewboss_CallCrewState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M01_M01_Cameracrewboss_IdleNearReceptionState_run_Frame;
typedef char check_m01_m01_cameracrewboss_idlenearreceptionstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrewboss_IdleNearReceptionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    s32 moveResultA;
    s32 moveResultB;
    s32 moveResultC;
    s32 moveResultExit;
    s32 moveResultReception;
    s32 moveResultLook;
} M01_M01_Cameracrewboss_WalkToReceptionState_run_Frame;
typedef char check_m01_m01_cameracrewboss_walktoreceptionstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrewboss_WalkToReceptionState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 walkToWaypointAndUseObjectResult;
    s32 walkToWaypointResult;
} M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Frame;
typedef char check_m01_m01_cameracrewboss_walktotargetandfacestate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToOffsetFromObjectResult;
} M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Frame;
typedef char check_m01_m01_cameracrewboss_walktooffsetfromtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForIdleAnimation_fc;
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

const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_CallCrewState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_CallCrewState_run_fc;
const STATECONTROLLER M01_M01_Cameracrewboss_CallCrewState;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_IdleNearReceptionState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_IdleNearReceptionState_run_fc;
const STATECONTROLLER M01_M01_Cameracrewboss_IdleNearReceptionState;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToReceptionState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToReceptionState_run_fc;
const STATECONTROLLER M01_M01_Cameracrewboss_WalkToReceptionState;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_root_run_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToTargetAndFaceState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_fc;
const STATECONTROLLER M01_M01_Cameracrewboss_WalkToTargetAndFaceState;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_fc;
const STATECONTROLLER M01_M01_Cameracrewboss_WalkToOffsetFromTargetState;
const STATECONTROLLER M01_M01_Cameracrewboss_root;
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_fc;
f32 M01_M01_Cameracrewboss_CallCrewState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_CallCrewState_run(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_IdleNearReceptionState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_IdleNearReceptionState_run(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_WalkToReceptionState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_WalkToReceptionState_run(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_root_enter(ScriptState *pSS);
void M01_M01_Cameracrewboss_Imports(ScriptState *pSS);
void M01_M01_Cameracrewboss_on_m01_startfilmingstar(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cameracrewboss_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cameracrewboss_root_run(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_WalkToTargetAndFaceState_enter(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run(ScriptState *pSS);
f32 M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run(ScriptState *pSS);
void M01_M01_Cameracrewboss_StaticImports(ScriptState *pSS);
void M01_M01_Cameracrewboss_Initialize(void);
f32 M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech(ScriptState *pSS);
void M01_M01_Cameracrewboss_UnpackResources(ScriptState *pSS);
void M01_M01_Cameracrewboss_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Cameracrewboss_functions[] = {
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
static const STATECONTROLLER *const M01_M01_Cameracrewboss_virtual_states[] = {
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
    &M01_M01_Cameracrewboss_WalkToReceptionState,
    &M01_M01_Cameracrewboss_WalkToTargetAndFaceState,
};
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_CallCrewState_enter_fc = { M01_M01_Cameracrewboss_CallCrewState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_CallCrewState_run_fc = { M01_M01_Cameracrewboss_CallCrewState_run, sizeof(M01_M01_Cameracrewboss_CallCrewState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrewboss_CallCrewState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_IdleNearReceptionState_enter_fc = { M01_M01_Cameracrewboss_IdleNearReceptionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_IdleNearReceptionState_run_fc = { M01_M01_Cameracrewboss_IdleNearReceptionState_run, sizeof(M01_M01_Cameracrewboss_IdleNearReceptionState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrewboss_IdleNearReceptionState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToReceptionState_enter_fc = { M01_M01_Cameracrewboss_WalkToReceptionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToReceptionState_run_fc = { M01_M01_Cameracrewboss_WalkToReceptionState_run, sizeof(M01_M01_Cameracrewboss_WalkToReceptionState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrewboss_WalkToReceptionState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_root_enter_fc = { M01_M01_Cameracrewboss_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_root_run_fc = { M01_M01_Cameracrewboss_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToTargetAndFaceState_enter_fc = { M01_M01_Cameracrewboss_WalkToTargetAndFaceState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_fc = { M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run, sizeof(M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_fc = { M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run, sizeof(M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Frame, walkToOffsetFromObjectResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_fc = { M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech, sizeof(M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_Frame), SC_LOCALS_SIZE(M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_Frame, frameFlags), 0 };
const STATECONTROLLER M01_M01_Cameracrewboss_root = { &M01_M01_Cameracrewboss_root_run_fc, &M01_M01_Cameracrewboss_root_enter_fc, 0, 0, M01_M01_Cameracrewboss_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M01_M01_Cameracrewboss_CallCrewState = { &M01_M01_Cameracrewboss_CallCrewState_run_fc, &M01_M01_Cameracrewboss_CallCrewState_enter_fc, 0, 0, M01_M01_Cameracrewboss_functions, 2, 5, &M01_M01_Cameracrewboss_root, 0 };
const STATECONTROLLER M01_M01_Cameracrewboss_IdleNearReceptionState = { &M01_M01_Cameracrewboss_IdleNearReceptionState_run_fc, &M01_M01_Cameracrewboss_IdleNearReceptionState_enter_fc, 0, 0, M01_M01_Cameracrewboss_functions, 2, 5, &M01_M01_Cameracrewboss_root, 0 };
const STATECONTROLLER M01_M01_Cameracrewboss_WalkToReceptionState = { &M01_M01_Cameracrewboss_WalkToReceptionState_run_fc, &M01_M01_Cameracrewboss_WalkToReceptionState_enter_fc, 0, 0, M01_M01_Cameracrewboss_functions, 2, 5, &M01_M01_Cameracrewboss_root, 0 };
const STATECONTROLLER M01_M01_Cameracrewboss_WalkToTargetAndFaceState = { &M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_fc, &M01_M01_Cameracrewboss_WalkToTargetAndFaceState_enter_fc, 0, 0, M01_M01_Cameracrewboss_functions, 2, 5, &M01_M01_Cameracrewboss_root, 0 };
const STATECONTROLLER M01_M01_Cameracrewboss_WalkToOffsetFromTargetState = { &M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_fc, 0, 0, 0, M01_M01_Cameracrewboss_functions, 2, 5, &M01_M01_Cameracrewboss_root, 0 };
static const SCRIPTIMPORT M01_M01_Cameracrewboss_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Cameracrewboss_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M01_M01_Cameracrewboss = {
    "M01_M01_Cameracrewboss",
    sizeof(M01_M01_Cameracrewboss_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M01_M01_Cameracrewboss_root,
    &__ob_script_Alllevels_Civilian,
    M01_M01_Cameracrewboss_virtual_states,
    M01_M01_Cameracrewboss_ProcessMessage,
    M01_M01_Cameracrewboss_Initialize,
    M01_M01_Cameracrewboss_statics,
    M01_M01_Cameracrewboss_Imports,
    M01_M01_Cameracrewboss_StaticImports,
    M01_M01_Cameracrewboss_UnpackResources,
    M01_M01_Cameracrewboss_UnpackStaticResources,
    M01_M01_Cameracrewboss_properties
};

f32 M01_M01_Cameracrewboss_CallCrewState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand((REF)pScriptVariables->target3, MSG_m01_startfilmingstar, NULL, pSS->m_rThis);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrewboss_CallCrewState_run_Children;

f32 M01_M01_Cameracrewboss_CallCrewState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrewboss_CallCrewState_run_Frame *frame;
    volatile M01_M01_Cameracrewboss_CallCrewState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrewboss_CallCrewState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Cameracrewboss_CallCrewState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrewboss_CallCrewState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrewboss_CallCrewState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->firstTarget;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        next2 = pFrame->m_pNextVariables;
        frame->runToWaypointResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))pScriptVariables->target3;
        ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte = ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte & 0xFE;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 5:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)next->frameFlags & 1);
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = pScriptVariables->clipboardClip;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrewboss_IdleNearReceptionState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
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

f32 M01_M01_Cameracrewboss_IdleNearReceptionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M01_M01_Cameracrewboss_IdleNearReceptionState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_Frame M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrewboss_IdleNearReceptionState_run_Children;

f32 M01_M01_Cameracrewboss_IdleNearReceptionState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrewboss_IdleNearReceptionState_run_Frame *frame;
    LocalVarEntry *child;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrewboss_IdleNearReceptionState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrewboss_IdleNearReceptionState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrewboss_IdleNearReceptionState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->secondTarget;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->headLookAnim;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrewboss_WalkToReceptionState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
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

f32 M01_M01_Cameracrewboss_WalkToReceptionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cameracrewboss_WalkToReceptionState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_WaitForIdleAnimation_Frame Alllevels_Basefunc_WaitForIdleAnimation;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrewboss_WalkToReceptionState_run_Children;

f32 M01_M01_Cameracrewboss_WalkToReceptionState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        s32 speechResult;
        volatile s32 moveResultA;
        volatile s32 moveResultB;
        volatile s32 moveResultC;
        volatile s32 moveResultExit;
        volatile s32 moveResultReception;
        volatile s32 moveResultLook;
    } CrewBossState3Frame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        struct { u8 runFollowUp : 1; } flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } MoveToPointArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    typedef struct {
        LocalVarEntry header;
        sptr arg;
    } WaitIdleArgs;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localeResource;
    } SpeakArgs;
    enum { CallFrameSize = sizeof(M01_M01_Cameracrewboss_WalkToReceptionState_run_Children),
        FlagReturnToState1 = 2 };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cameracrewboss_Variables *vars = pSS->m_pScriptVariables;
    CrewBossState3Frame *frame = (CrewBossState3Frame *)pFrame;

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
    case 1: {
        volatile MoveToPointArgs *args = (volatile MoveToPointArgs *)pFrame->m_pNextVariables;
        args->target = vars->receptionPoint;
        args->followUp = NULL;
        args->flags.runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        frame->moveResultReception = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = vars->clipboardClip;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3:
        ((volatile WaitIdleArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4: {
        volatile MoveToPointArgs *args = (volatile MoveToPointArgs *)pFrame->m_pNextVariables;
        args->target = ((uptr)vars->firstTarget);
        args->followUp = NULL;
        args->flags.runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 5: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        frame->moveResultLook = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = vars->clipboardClip;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 6:
        ((volatile SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
            "/M01/Oneliners/TVCrewIdlesNearReception/M01_TVCINR_01TVCM";
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 7:
        frame->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile WaitIdleArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 8:
        ((volatile WaitIdleArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 9: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        args->clip = vars->clipboardEndClip;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile MoveToPointArgs *args = (volatile MoveToPointArgs *)pFrame->m_pNextVariables;
        args->target = vars->courtyardPointA;
        args->followUp = NULL;
        args->flags.runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 11:
        frame->moveResultA = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile WaitIdleArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 12: {
        volatile MoveToPointArgs *args = (volatile MoveToPointArgs *)pFrame->m_pNextVariables;
        args->target = vars->courtyardPointB;
        args->followUp = NULL;
        args->flags.runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile PlayAnimArgs *args = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        frame->moveResultB = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        args->clip = vars->clipboardClip;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 14:
        ((volatile WaitIdleArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 15: {
        volatile MoveToPointArgs *args = (volatile MoveToPointArgs *)pFrame->m_pNextVariables;
        args->target = vars->courtyardPointC;
        args->followUp = NULL;
        args->flags.runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 16:
        frame->moveResultC = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile WaitIdleArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 17: {
        volatile MoveToPointArgs *args = (volatile MoveToPointArgs *)pFrame->m_pNextVariables;
        args->target = ((uptr)vars->secondTarget);
        args->followUp = NULL;
        args->flags.runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 18: {
        ScriptStateChangeArguments *stateArgs = (ScriptStateChangeArguments *)pFrame->m_pNextVariables;
        frame->moveResultExit = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)stateArgs)->result;
        if (!(vars->bossFlags & FlagReturnToState1)) {
            stateArgs->target = &M01_M01_Cameracrewboss_IdleNearReceptionState;
            __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 19:;
        } else {
            stateArgs->target = &M01_M01_Cameracrewboss_CallCrewState;
            __ob_rt_call_state(pSS, pFrame, 20, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 20:;
        }
    }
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
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrewboss_root_enter_Children;

f32 M01_M01_Cameracrewboss_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 bossFlags2;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrewboss_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrewboss_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->clipboardClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        pScriptVariables->gestureClipA = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/LookWatch");
        pScriptVariables->gestureClipC = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Grumble");
        pScriptVariables->crossArmsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Cross_Arms");
        pScriptVariables->headLookAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/HeadLook");
        pScriptVariables->clipboardEndClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/Tie_Shoelaces");
        bossFlags2 = pScriptVariables->bossFlags;
        pScriptVariables->bossFlags = bossFlags2 & ~2;
        if (bossFlags2 & 1) {
            pScriptVariables->idleState = &M01_M01_Cameracrewboss_IdleNearReceptionState;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrewboss_WalkToReceptionState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        pScriptVariables->idleState = &M01_M01_Cameracrewboss_WalkToTargetAndFaceState;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrewboss_WalkToTargetAndFaceState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Cameracrewboss_Imports(ScriptState *pSS) {
    u8 importedValue;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->crewMemberB, sizeof(pScriptVariables->crewMemberB));
    SF.Input(&pScriptVariables->crewMemberA, sizeof(pScriptVariables->crewMemberA));
    SF.Input(&pScriptVariables->crewMemberC, sizeof(pScriptVariables->crewMemberC));
    SF.Input(&pScriptVariables->secondTarget, sizeof(pScriptVariables->secondTarget));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag290_0 = importedValue;
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->receptionPoint, sizeof(pScriptVariables->receptionPoint));
    SF.Input(&pScriptVariables->firstTarget, sizeof(pScriptVariables->firstTarget));
    SF.Input(&pScriptVariables->courtyardPointA, sizeof(pScriptVariables->courtyardPointA));
    SF.Input(&pScriptVariables->courtyardPointB, sizeof(pScriptVariables->courtyardPointB));
    SF.Input(&pScriptVariables->courtyardPointC, sizeof(pScriptVariables->courtyardPointC));
}

void M01_M01_Cameracrewboss_on_m01_startfilmingstar(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->starFilmingStarted = 1;
}

void M01_M01_Cameracrewboss_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_startfilmingstar:
        M01_M01_Cameracrewboss_on_m01_startfilmingstar(pSS, msg, pData);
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

f32 M01_M01_Cameracrewboss_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cameracrewboss_root_enter_fc);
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

f32 M01_M01_Cameracrewboss_WalkToTargetAndFaceState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M01_M01_Cameracrewboss_WalkToTargetAndFaceState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Children;

f32 M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Frame *frame;
    volatile M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Frame *vframe;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    sptr waypointTarget;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrewboss_WalkToTargetAndFaceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = ((sptr)pScriptVariables->secondTarget);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = waypointTarget;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        frame->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_TurnToFaceObject_TargetWord *)next2)->target = (SC_POINTER_TYPED_WORD(const STATECONTROLLER *))pScriptVariables->target3;
        ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte = ((Alllevels_Human_TurnToFaceObject_Frame *)next2)->quickTurnByte & 0xFE;
        ((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & 0xFE) | (next->frameFlags & 1);
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)next;
            vargs->clip = pScriptVariables->headLookAnim;
            vargs->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        waypointTarget = ((sptr)pScriptVariables->firstTarget);
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
            args->waypoint = waypointTarget;
            args->followUp = NULL;
            args->faceWaypoint = 1;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 6:
        next3 = pFrame->m_pNextVariables;
        frame->walkToWaypointAndUseObjectResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)next3)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next3)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cameracrewboss_WalkToOffsetFromTargetState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToOffsetFromObject_Frame Alllevels_Basefunc_WalkToOffsetFromObject;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Children;

f32 M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Frame *frame;
    LocalVarEntry *next;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next2;
    Alllevels_Basefunc_WalkToOffsetFromObject_Frame *next3;
    LocalVarEntry *child;
    M01_M01_Cameracrewboss_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cameracrewboss_WalkToOffsetFromTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next3 = (Alllevels_Basefunc_WalkToOffsetFromObject_Frame *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToOffsetFromObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToOffsetFromObject_Frame *)next3;
            vargs->target = (sptr)pScriptVariables->target3;
            vargs->x = -350.0f;
        }
        *(volatile s32 *)&next3->y = 0;
        ((volatile Alllevels_Basefunc_WalkToOffsetFromObject_Frame *)next3)->z = -400.0f;
        *(volatile SC_POINTER_SLOT(s32) *)&next3->followUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToOffsetFromObject_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        frame->walkToOffsetFromObjectResult = ((Alllevels_Basefunc_WalkToOffsetFromObject_Frame *)next)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next2->clip = pScriptVariables->headLookAnim;
        next2->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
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

void M01_M01_Cameracrewboss_StaticImports(ScriptState *pSS) {
}

void M01_M01_Cameracrewboss_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    LocalVarEntry header;
    Alllevels_Basefunc_WaitForIdleAnimation_Frame Alllevels_Basefunc_WaitForIdleAnimation;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_Children;

f32 M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad15[3];
        s32 speechId3;
        s32 speechId4;
        s32 speechId1;
        s32 speechId2;
        f32 roll;
    } CrewBossIdleFrame;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArgs;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile u8 options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToObjectArgs;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localeResource;
    } SpeakArgs;
    typedef struct {
        LocalVarEntry header;
        sptr arg;
    } WaitArgs;
    enum { CallFrameSize = sizeof(M01_M01_Cameracrewboss_IdleNearReceptionWithSpeech_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cameracrewboss_Variables *vars = pSS->m_pScriptVariables;
    CrewBossIdleFrame *frame = (CrewBossIdleFrame *)pFrame;
    volatile CrewBossIdleFrame *vframe = frame;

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
        frame->roll = ScriptImports.Engine__Random();
        if (vframe->roll < 0.6f) {
            if (vframe->roll < 0.4f) {
                if (vframe->roll < 0.2f) {
                    ((WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
                    __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
                    return SC_CONTINUE;
                } else {
                    volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
                    turnArgs->target = vars->crewMemberA;
                    turnArgs->options &= (u8)~1;
                    ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                    __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
                    return SC_CONTINUE;
                }
            } else {
                volatile PlayAnimArgs *animArgs = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = vars->gestureClipA;
                animArgs->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
                return SC_CONTINUE;
            }
        } else {
            if (vframe->roll < 0.8f) {
                volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
                turnArgs->target = vars->crewMemberB;
                turnArgs->options &= (u8)~1;
                ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            } else {
                volatile PlayAnimArgs *animArgs = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
                animArgs->clip = vars->gestureClipC;
                animArgs->mode = ANIMCON_StopMatching;
                __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
                return SC_CONTINUE;
            }
        }
    case 2:
    case 7:
    case 10:
    case 14:
    case 17:
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 3: {
        volatile PlayAnimArgs *animArgs = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b1 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        animArgs->clip = vars->clipboardClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile TurnToObjectArgs *turnArgs = (volatile TurnToObjectArgs *)pFrame->m_pNextVariables;
        turnArgs->target = vars->crewMemberC;
        turnArgs->options &= (u8)~1;
        ((volatile TurnToObjectArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5: {
        SpeakArgs *speakArgs = (SpeakArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b2 = ((const TurnToObjectArgs *)speakArgs)->result.b0;
        speakArgs->localeResource = "/M01/Oneliners/TVCrewIdlesNearReception/M01_TVCINR_01TVCM";
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->speechId1 = ((const volatile SpeakArgs *)pFrame->m_pNextVariables)->speechId;
        ((WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 8:
        ((SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
            "/M01/Oneliners/TVCrewIdlesNearReception/M01_TVCINR_02TVCM";
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 9:
        frame->speechId2 = ((const volatile SpeakArgs *)pFrame->m_pNextVariables)->speechId;
        ((WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 11: {
        volatile PlayAnimArgs *animArgs = (volatile PlayAnimArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b0 = ((const TurnToObjectArgs *)pFrame->m_pNextVariables)->result.b0;
        animArgs->clip = vars->clipboardClip;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 12:
        ((SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
            "/M01/Oneliners/TVCrewIdlesNearReception/M01_TVCINR_03TVCM";
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 13:
        frame->speechId3 = ((const volatile SpeakArgs *)pFrame->m_pNextVariables)->speechId;
        ((WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 15:
        ((SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
            "/M01/Oneliners/TVCrewIdlesNearReception/M01_TVCINR_04TVCM";
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 16:
        frame->speechId4 = ((const volatile SpeakArgs *)pFrame->m_pNextVariables)->speechId;
        ((WaitArgs *)pFrame->m_pNextVariables)->arg = 0;
        __ob_rt_call(pSS, pFrame, 17, &Alllevels_Basefunc_WaitForIdleAnimation_fc);
        return SC_CONTINUE;
    case 18:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Cameracrewboss_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Cameracrewboss_UnpackStaticResources(ScriptState *pSS) {
}
