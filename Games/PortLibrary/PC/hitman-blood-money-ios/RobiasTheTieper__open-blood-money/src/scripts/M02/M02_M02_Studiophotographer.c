#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M02_M02_STUDIOPHOTOGRAPHER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 photographerFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 targetIndex; \
    REF model; \
    s32 heldItem; \
    s32 modelPoseSpot; \
    s32 paceWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    spotWaypoint; \
    REF photoSpot; \
    anim denyAccessClip; \
    anim pointDirectionClip; \
    anim secondDenyAccessClip; \
    anim takePicturesClip; \
    REF photoTargets;

typedef struct {
    M02_M02_STUDIOPHOTOGRAPHER_VARIABLES
} M02_M02_Studiophotographer_Variables;
typedef char check_m02_m02_studiophotographer_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Studiophotographer_Variables) == 0x2bc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad;
    u8 unknown16;
    u8 unknown17;
} M02_M02_Studiophotographer_root_enter_Frame;
typedef char check_m02_m02_studiophotographer_root_enter_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Studiophotographer_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstCallResult;
    s32 secondCallResult;
} M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Frame;
typedef char check_m02_m02_studiophotographer_pacebetweenspotsstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 actor;
} M02_M02_Studiophotographer_PickPhotoModelState_run_Frame;
typedef char check_m02_m02_studiophotographer_pickphotomodelstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Studiophotographer_PickPhotoModelState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M02_M02_Studiophotographer_WalkToSpotState_run_Frame;
typedef char check_m02_m02_studiophotographer_walktospotstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Studiophotographer_WalkToSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
    u8 unknown18[4];
} M02_M02_Studiophotographer_TakePhotoState_run_Frame;
typedef char check_m02_m02_studiophotographer_takephotostate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Studiophotographer_TakePhotoState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    f32 startTime;
} M02_M02_Studiophotographer_PointToPhotoSpotState_run_Frame;
typedef char check_m02_m02_studiophotographer_pointtophotospotstate_run_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Studiophotographer_PointToPhotoSpotState_run_Frame) == 0x1c) ? 1 : -1];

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

const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PaceBetweenSpotsState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PaceBetweenSpotsState_run_fc;
const STATECONTROLLER M02_M02_Studiophotographer_PaceBetweenSpotsState;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_OnKnockedUnconscious_fc;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_root_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PickPhotoModelState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PickPhotoModelState_run_fc;
const STATECONTROLLER M02_M02_Studiophotographer_PickPhotoModelState;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_WalkToSpotState_run_fc;
const STATECONTROLLER M02_M02_Studiophotographer_WalkToSpotState;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_root_run_fc;
const STATECONTROLLER M02_M02_Studiophotographer_root;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_EndPhotoState_destroy_fc;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_TakePhotoState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_TakePhotoState_run_fc;
const STATECONTROLLER M02_M02_Studiophotographer_TakePhotoState;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_EndPhotoState_run_fc;
const STATECONTROLLER M02_M02_Studiophotographer_EndPhotoState;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PointToPhotoSpotState_enter_fc;
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PointToPhotoSpotState_run_fc;
const STATECONTROLLER M02_M02_Studiophotographer_PointToPhotoSpotState;
f32 M02_M02_Studiophotographer_PaceBetweenSpotsState_enter(ScriptState *pSS);
f32 M02_M02_Studiophotographer_PaceBetweenSpotsState_run(ScriptState *pSS);
f32 M02_M02_Studiophotographer_OnKnockedUnconscious(ScriptState *pSS);
f32 M02_M02_Studiophotographer_root_enter(ScriptState *pSS);
f32 M02_M02_Studiophotographer_PickPhotoModelState_enter(ScriptState *pSS);
void M02_M02_Studiophotographer_PickPhotoModelState_on_evm02_photoresponse(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Studiophotographer_PickPhotoModelState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Studiophotographer_PickPhotoModelState_run(ScriptState *pSS);
f32 M02_M02_Studiophotographer_WalkToSpotState_run(ScriptState *pSS);
void M02_M02_Studiophotographer_Imports(ScriptState *pSS);
f32 M02_M02_Studiophotographer_root_run(ScriptState *pSS);
void M02_M02_Studiophotographer_StaticImports(ScriptState *pSS);
void M02_M02_Studiophotographer_Initialize(void);
f32 M02_M02_Studiophotographer_EndPhotoState_destroy(ScriptState *pSS);
f32 M02_M02_Studiophotographer_TakePhotoState_enter(ScriptState *pSS);
f32 M02_M02_Studiophotographer_TakePhotoState_run(ScriptState *pSS);
f32 M02_M02_Studiophotographer_EndPhotoState_run(ScriptState *pSS);
f32 M02_M02_Studiophotographer_PointToPhotoSpotState_enter(ScriptState *pSS);
void M02_M02_Studiophotographer_PointToPhotoSpotState_on_evm02_takephoto(ScriptState *pSS, ZMSG msg, void *pData);
void M02_M02_Studiophotographer_PointToPhotoSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M02_M02_Studiophotographer_PointToPhotoSpotState_run(ScriptState *pSS);
void M02_M02_Studiophotographer_UnpackResources(ScriptState *pSS);
void M02_M02_Studiophotographer_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M02_M02_Studiophotographer_functions[] = {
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
    &M02_M02_Studiophotographer_OnKnockedUnconscious_fc,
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
    VSlot_CopyActorToReference = 50
};
static const STATECONTROLLER *const M02_M02_Studiophotographer_virtual_states[] = {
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
    &M02_M02_Studiophotographer_PaceBetweenSpotsState,
    &M02_M02_Studiophotographer_PickPhotoModelState,
};
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PaceBetweenSpotsState_enter_fc = { M02_M02_Studiophotographer_PaceBetweenSpotsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PaceBetweenSpotsState_run_fc = { M02_M02_Studiophotographer_PaceBetweenSpotsState_run, sizeof(M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Frame), SC_LOCALS_SIZE(M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Frame, firstCallResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_OnKnockedUnconscious_fc = { M02_M02_Studiophotographer_OnKnockedUnconscious, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_root_enter_fc = { M02_M02_Studiophotographer_root_enter, sizeof(M02_M02_Studiophotographer_root_enter_Frame), SC_LOCALS_SIZE(M02_M02_Studiophotographer_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PickPhotoModelState_enter_fc = { M02_M02_Studiophotographer_PickPhotoModelState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PickPhotoModelState_run_fc = { M02_M02_Studiophotographer_PickPhotoModelState_run, sizeof(M02_M02_Studiophotographer_PickPhotoModelState_run_Frame), SC_LOCALS_SIZE(M02_M02_Studiophotographer_PickPhotoModelState_run_Frame, actor), 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_WalkToSpotState_run_fc = { M02_M02_Studiophotographer_WalkToSpotState_run, sizeof(M02_M02_Studiophotographer_WalkToSpotState_run_Frame), SC_LOCALS_SIZE(M02_M02_Studiophotographer_WalkToSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_root_run_fc = { M02_M02_Studiophotographer_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_EndPhotoState_destroy_fc = { M02_M02_Studiophotographer_EndPhotoState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_TakePhotoState_enter_fc = { M02_M02_Studiophotographer_TakePhotoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_TakePhotoState_run_fc = { M02_M02_Studiophotographer_TakePhotoState_run, sizeof(M02_M02_Studiophotographer_TakePhotoState_run_Frame), SC_LOCALS_SIZE(M02_M02_Studiophotographer_TakePhotoState_run_Frame, speechRoll), 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_EndPhotoState_run_fc = { M02_M02_Studiophotographer_EndPhotoState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PointToPhotoSpotState_enter_fc = { M02_M02_Studiophotographer_PointToPhotoSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M02_M02_Studiophotographer_PointToPhotoSpotState_run_fc = { M02_M02_Studiophotographer_PointToPhotoSpotState_run, sizeof(M02_M02_Studiophotographer_PointToPhotoSpotState_run_Frame), SC_LOCALS_SIZE(M02_M02_Studiophotographer_PointToPhotoSpotState_run_Frame, resultFlags), 0 };
const STATECONTROLLER M02_M02_Studiophotographer_root = { &M02_M02_Studiophotographer_root_run_fc, &M02_M02_Studiophotographer_root_enter_fc, 0, 0, M02_M02_Studiophotographer_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M02_M02_Studiophotographer_PaceBetweenSpotsState = { &M02_M02_Studiophotographer_PaceBetweenSpotsState_run_fc, &M02_M02_Studiophotographer_PaceBetweenSpotsState_enter_fc, 0, 0, M02_M02_Studiophotographer_functions, 2, 5, &M02_M02_Studiophotographer_root, 0 };
const STATECONTROLLER M02_M02_Studiophotographer_PickPhotoModelState = { &M02_M02_Studiophotographer_PickPhotoModelState_run_fc, &M02_M02_Studiophotographer_PickPhotoModelState_enter_fc, 0, M02_M02_Studiophotographer_PickPhotoModelState_messages, M02_M02_Studiophotographer_functions, 2, 5, &M02_M02_Studiophotographer_root, 0 };
const STATECONTROLLER M02_M02_Studiophotographer_WalkToSpotState = { &M02_M02_Studiophotographer_WalkToSpotState_run_fc, 0, 0, 0, M02_M02_Studiophotographer_functions, 2, 5, &M02_M02_Studiophotographer_root, 0 };
const STATECONTROLLER M02_M02_Studiophotographer_TakePhotoState = { &M02_M02_Studiophotographer_TakePhotoState_run_fc, &M02_M02_Studiophotographer_TakePhotoState_enter_fc, 0, 0, M02_M02_Studiophotographer_functions, 3, 5, &M02_M02_Studiophotographer_EndPhotoState, 0 };
const STATECONTROLLER M02_M02_Studiophotographer_EndPhotoState = { &M02_M02_Studiophotographer_EndPhotoState_run_fc, 0, &M02_M02_Studiophotographer_EndPhotoState_destroy_fc, 0, M02_M02_Studiophotographer_functions, 2, 5, &M02_M02_Studiophotographer_root, 0 };
const STATECONTROLLER M02_M02_Studiophotographer_PointToPhotoSpotState = { &M02_M02_Studiophotographer_PointToPhotoSpotState_run_fc, &M02_M02_Studiophotographer_PointToPhotoSpotState_enter_fc, 0, M02_M02_Studiophotographer_PointToPhotoSpotState_messages, M02_M02_Studiophotographer_functions, 3, 5, &M02_M02_Studiophotographer_EndPhotoState, 0 };
static const SCRIPTIMPORT M02_M02_Studiophotographer_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M02_M02_Studiophotographer_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    s32 listIndex;
    s32 attemptsLeft;
    u8 unknown8[52];
} M02_M02_Studiophotographer_PickPhotoModelState_Variables;
typedef char check_m02_m02_studiophotographer_pickphotomodelstate_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Studiophotographer_PickPhotoModelState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M02_M02_Studiophotographer_PickPhotoModelState_Variables pickPhotoModelState;
    Alllevels_Civilian_StateVariables inherited;
} M02_M02_Studiophotographer_StateVariables;

const SCRIPTCREATOR __ob_script_M02_M02_Studiophotographer = {
    "M02_M02_Studiophotographer",
    sizeof(M02_M02_Studiophotographer_Variables),
    sizeof(M02_M02_Studiophotographer_StateVariables),
    &M02_M02_Studiophotographer_root,
    &__ob_script_Alllevels_Civilian,
    M02_M02_Studiophotographer_virtual_states,
    0,
    M02_M02_Studiophotographer_Initialize,
    M02_M02_Studiophotographer_statics,
    M02_M02_Studiophotographer_Imports,
    M02_M02_Studiophotographer_StaticImports,
    M02_M02_Studiophotographer_UnpackResources,
    M02_M02_Studiophotographer_UnpackStaticResources,
    M02_M02_Studiophotographer_properties
};


f32 M02_M02_Studiophotographer_PaceBetweenSpotsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Studiophotographer_PaceBetweenSpotsState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
} M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Children;

f32 M02_M02_Studiophotographer_PaceBetweenSpotsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Frame *vframe;
    LocalVarEntry *child;
    sptr waypointTarget;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Studiophotographer_PaceBetweenSpotsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        waypointTarget = pScriptVariables->paceWaypoint;
        *(volatile sptr *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile sptr *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->followCallback = 0;
        *(volatile u8 *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->callFlags = *(volatile u8 *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->callFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->firstCallResult = *(volatile s32 *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        waypointTarget = ((sptr)pScriptVariables->spotWaypoint);
        *(volatile sptr *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->target = waypointTarget;
        *(volatile sptr *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->followCallback = 0;
        *(volatile u8 *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->callFlags = *(volatile u8 *)&((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->endTime & 0xFE;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
        vframe->secondCallResult = *(volatile s32 *)&((M02_MoveToTarget_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M02_M02_Studiophotographer_OnKnockedUnconscious(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Studiophotographer_WalkToSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M02_M02_Studiophotographer_root_enter_Children;

f32 M02_M02_Studiophotographer_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToRightHand_Frame *next;
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_root_enter_Frame *frame;
    LocalVarEntry *child;
    s16 anim;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Studiophotographer_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Studiophotographer_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Studiophotographer_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->takePicturesClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TakePics");
        pScriptVariables->secondDenyAccessClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Deny_Access_02");
        pScriptVariables->pointDirectionClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Point_Direction");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/AI/Deny_Access_01");
        pScriptVariables->targetIndex = 0;
        pScriptVariables->flag290_0 = 1;
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->denyAccessClip = anim;
        next = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
        next->actor = pSS->m_rThis;
        next->item = pScriptVariables->heldItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        pScriptVariables->idleState = &M02_M02_Studiophotographer_PickPhotoModelState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M02_M02_Studiophotographer_PickPhotoModelState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_Variables *pScriptVariables;
    M02_M02_Studiophotographer_PickPhotoModelState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->listIndex = 0;
        pScriptVariables->idleState = &M02_M02_Studiophotographer_PickPhotoModelState;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Studiophotographer_PickPhotoModelState_on_evm02_photoresponse(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm02_photoresponse_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M02_M02_Studiophotographer_PickPhotoModelState_Variables *pStateVariables;

    pStateVariables = pSS->m_pStateVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->allowed != 0) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Studiophotographer_EndPhotoState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    } else {
        pStateVariables->attemptsLeft = 0;
    }
    SF.Free(stateFrame);
}

void M02_M02_Studiophotographer_PickPhotoModelState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_photoresponse:
        M02_M02_Studiophotographer_PickPhotoModelState_on_evm02_photoresponse(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Studiophotographer_PickPhotoModelState_run_Children;

f32 M02_M02_Studiophotographer_PickPhotoModelState_run(ScriptState *pSS) {
    struct {
        u32 word0;
        s32 word1;
    } messageData;
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_PickPhotoModelState_run_Frame *frame;
    const volatile M02_M02_Studiophotographer_PickPhotoModelState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    u32 ref;
    M02_M02_Studiophotographer_Variables *pScriptVariables;
    M02_M02_Studiophotographer_PickPhotoModelState_Variables *pStateVariables;
    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Studiophotographer_PickPhotoModelState_run_Frame *)pFrame;
    vframe = (const volatile M02_M02_Studiophotographer_PickPhotoModelState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Studiophotographer_PickPhotoModelState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Studiophotographer_PickPhotoModelState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->listIndex++;
        pScriptVariables->targetIndex++;
        if (pScriptVariables->targetIndex >= ScriptImports.Zlist__Getcount(pScriptVariables->photoTargets)) {
            pScriptVariables->targetIndex = 0;
        }
        ref = ScriptImports.Zlist__Getref(pScriptVariables->photoTargets, pScriptVariables->targetIndex);
        pScriptVariables->model = ref;
        frame->actor = ref;
        if (!ScriptImports.Zactor__Isdead(vframe->actor)) {
            pStateVariables->attemptsLeft = 5;
            self = pSS->m_rThis;
            messageData.word0 = self;
            messageData.word1 = pScriptVariables->modelPoseSpot;
            SF.SendCommand(pScriptVariables->model, MSG_evm02_phototime, &messageData, self);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        case 2:
        case 3:
        case 4:
retry_check:
            if (pStateVariables->attemptsLeft > 0) {
                if (__ob_rt_check_timeout(pSS, 5)) {
                    return 0.0f;
                }
            case 5:
                ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
                return SC_CONTINUE;
            } else {
            case 7:
list_loop_check:
                if (pStateVariables->listIndex >= ScriptImports.Zlist__Getcount(pScriptVariables->photoTargets)) {
                    ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Studiophotographer_PickPhotoModelState;
                    __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
                    return SC_CONTINUE;
                }
            case 8:
            default:
                pFrame->m_lFunctionIndex = 1;
                if (!SF.CheckTimeout()) {
                    goto resume;
                }
            }
            return 0.0f;
        }
        goto list_loop_check;
    case 6:
        pStateVariables->attemptsLeft--;
        goto retry_check;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Studiophotographer_WalkToSpotState_run_Children;

f32 M02_M02_Studiophotographer_WalkToSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_WalkToSpotState_run_Frame *frame;
    M02_MoveToTarget_Frame *next;
    LocalVarEntry *child;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M02_M02_Studiophotographer_WalkToSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M02_M02_Studiophotographer_WalkToSpotState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Studiophotographer_WalkToSpotState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile M02_MoveToTarget_Frame *args = (volatile M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->spotWaypoint;
        args->followCallback = NULL;
        args->flag18_0 = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = (M02_MoveToTarget_Frame *)pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M02_M02_Studiophotographer_PaceBetweenSpotsState;
        frame->walkResult = next->result;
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

void M02_M02_Studiophotographer_Imports(ScriptState *pSS) {
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->photoTargets, sizeof(pScriptVariables->photoTargets));
    SF.Input(&pScriptVariables->modelPoseSpot, sizeof(pScriptVariables->modelPoseSpot));
    SF.Input(&pScriptVariables->photoSpot, sizeof(pScriptVariables->photoSpot));
    SF.Input(&pScriptVariables->heldItem, sizeof(pScriptVariables->heldItem));
    SF.Input(&pScriptVariables->spotWaypoint, sizeof(pScriptVariables->spotWaypoint));
    SF.Input(&pScriptVariables->paceWaypoint, sizeof(pScriptVariables->paceWaypoint));
}

f32 M02_M02_Studiophotographer_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M02_M02_Studiophotographer_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M02_M02_Studiophotographer_root_enter_fc);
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

void M02_M02_Studiophotographer_StaticImports(ScriptState *pSS) {
}

void M02_M02_Studiophotographer_Initialize(void) {
}

f32 M02_M02_Studiophotographer_EndPhotoState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M02_M02_Studiophotographer_TakePhotoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Studiophotographer_TakePhotoState;
        pScriptVariables->lookAtEnabled = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M02_MoveToTarget_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Studiophotographer_TakePhotoState_run_Children;

f32 M02_M02_Studiophotographer_TakePhotoState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 speechRoll;
        ScriptArgumentWord approachResult;
    } PhotoFrame;
    typedef char check_photo_frame[(sizeof(void *) != 4 || sizeof(PhotoFrame) == 0x1c) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runArrivalCallback : 1;
        u8 : 7;
        u8 padding[3];
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } MoveArguments;
    typedef char check_move_arguments[(sizeof(void *) != 4 || sizeof(MoveArguments) == 0x24) ? 1 : -1];
    enum { StopMatchingAnimation = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    M02_M02_Studiophotographer_Variables *variables;
    volatile PhotoFrame *photo;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    photo = (volatile PhotoFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(M02_M02_Studiophotographer_TakePhotoState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M02_M02_Studiophotographer_TakePhotoState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (50.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->photoSpot)) {
            {
                MoveArguments *args = (MoveArguments *)pFrame->m_pNextVariables;
                args->waypoint = variables->photoSpot;
                args->followUp = NULL;
                args->runArrivalCallback = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            photo->approachResult = ((MoveArguments *)pFrame->m_pNextVariables)->result;
        }
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->denyAccessClip;
            args->playbackMode = StopMatchingAnimation;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        photo->speechRoll = ScriptImports.Engine__Random() * 6.0f;
        if (photo->speechRoll < 3.0f) {
            if (photo->speechRoll < 2.0f) {
                if (photo->speechRoll < 1.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PhotographerShootingSweatheart/M02_PSS_01PhotoM");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PhotographerShootingSweatheart/M02_PSS_02PhotoM");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PhotographerShootingSweatheart/M02_PSS_03PhotoM");
            }
        } else {
            if (photo->speechRoll < 5.0f) {
                if (photo->speechRoll < 4.0f) {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PhotographerShootingSweatheart/M02_PSS_04PhotoM");
                } else {
                    ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PhotographerShootingSweatheart/M02_PSS_05PhotoM");
                }
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M02/Oneliners/PhotographerShootingSweatheart/M02_PSS_06PhotoM");
            }
        }
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->takePicturesClip;
            args->playbackMode = StopMatchingAnimation;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->secondDenyAccessClip;
        args->playbackMode = StopMatchingAnimation;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        SF.SendCommand(variables->model, MSG_evm02_endofphoto, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        variables->lookAtEnabled = 1;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Studiophotographer_PickPhotoModelState;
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

f32 M02_M02_Studiophotographer_EndPhotoState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Studiophotographer_PointToPhotoSpotState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        SF.SendCommand(pScriptVariables->model, MSG_evm02_endofphoto, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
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

f32 M02_M02_Studiophotographer_PointToPhotoSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M02_M02_Studiophotographer_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M02_M02_Studiophotographer_PickPhotoModelState;
    }
    return __ob_rt_return(pSS);
}

void M02_M02_Studiophotographer_PointToPhotoSpotState_on_evm02_takephoto(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M02_M02_Studiophotographer_TakePhotoState;
    __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M02_M02_Studiophotographer_PointToPhotoSpotState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm02_takephoto:
        M02_M02_Studiophotographer_PointToPhotoSpotState_on_evm02_takephoto(pSS, msg, pData);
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M02_M02_Studiophotographer_PointToPhotoSpotState_run_Children;

f32 M02_M02_Studiophotographer_PointToPhotoSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 resultFlags;
        u8 padding[3];
        f32 startTime;
    } DirectionsFrame;
    typedef char check_directions_frame[(sizeof(void *) != 4 || sizeof(DirectionsFrame) == 0x1c) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef volatile struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        REF target;
    } CopyActorToReferenceArgs;
    typedef char check_turn_arguments[(sizeof(void *) != 4 || sizeof(TurnArguments) == 0x20) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        sptr seconds;
    } TensionArguments;
    enum { ChildSucceeded = 1 };
    enum { TurnedToModel = 1,
        TurnedToPhotoSpot = 2 };
    enum { PlaySegment = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    const M02_M02_Studiophotographer_Variables *variables;
    M02_M02_Studiophotographer_PointToPhotoSpotState_run_Frame *directions;
    u16 frameSize = sizeof(M02_M02_Studiophotographer_PointToPhotoSpotState_run_Children);
    u16 turnInputSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    directions = (M02_M02_Studiophotographer_PointToPhotoSpotState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        turnInputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        if (frameSize < turnInputSize) {
            frameSize = turnInputSize;
        }
        allocated = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((TurnArguments *)pFrame->m_pNextVariables)->target = variables->model;
        ((TurnArguments *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2: {
        volatile ScriptAnimationSegmentFrame *point;

        directions->resultFlags = (directions->resultFlags & ~TurnedToModel) |
            (((const DirectionsFrame *)pFrame->m_pNextVariables)->resultFlags & ChildSucceeded);
        point = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        point->clip = variables->pointDirectionClip;
        point->mode = PlaySegment;
        point->from = 0.0f;
        point->to = 16.0f;
        point->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile ScriptAnimationSegmentFrame *point = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;

        point->clip = variables->pointDirectionClip;
        point->mode = PlaySegment;
        point->from = 97.0f;
        point->to = 121.0f;
        point->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 4: {
        CopyActorToReferenceArgs *turn = (CopyActorToReferenceArgs *)pFrame->m_pNextVariables;

        turn->target = variables->photoSpot;
        turn->quickTurn = 0;
        ((CopyActorToReferenceArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 5:
        directions->resultFlags = (directions->resultFlags & ~TurnedToPhotoSpot) |
            ((((const DirectionsFrame *)pFrame->m_pNextVariables)->resultFlags & ChildSucceeded) << 1);
        directions->startTime = ScriptImports.Engine__Gettime();
    case 6:
    case 7:
    case 9:
        if (!(ScriptImports.Engine__Gettime() >= directions->startTime + 60.0f)) {
            if (__ob_rt_check_timeout(pSS, 8)) {
                return 0.0f;
            }
        case 8:
            ((TensionArguments *)pFrame->m_pNextVariables)->seconds = 0;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 10:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M02_M02_Studiophotographer_PickPhotoModelState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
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

void M02_M02_Studiophotographer_UnpackResources(ScriptState *pSS) {
}

void M02_M02_Studiophotographer_UnpackStaticResources(ScriptState *pSS) {
}
