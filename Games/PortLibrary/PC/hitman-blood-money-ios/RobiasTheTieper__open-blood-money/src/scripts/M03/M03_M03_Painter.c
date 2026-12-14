#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M03_M03_PAINTER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    REF lightSwitch2; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state3NextState; \
    REF paintItem; \
    REF workObject;

typedef struct {
    M03_M03_PAINTER_VARIABLES
} M03_M03_Painter_Variables;
typedef char check_m03_m03_painter_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Painter_Variables) == 0x2a0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 message;
    u8 unknown16[2];
    void *unknown18;
    REF subscriber;
} M03_M03_Painter_root_enter_Frame;
typedef char check_m03_m03_painter_root_enter_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Painter_root_enter_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF alignTarget;
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 flag18_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    v3 unknown1C;
    u8 unknown28[12];
    REF targetCopy;
} M03_M03_Painter_PickUpPaintItem_Frame;
typedef char check_m03_m03_painter_pickuppaintitem_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Painter_PickUpPaintItem_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF object;
    u8 turnResult;
    u8 unknown19[3];
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    v3 objectPosition;
    u32 objectCopy;
} M03_M03_Painter_PutDownPaintItem_Frame;
typedef char check_m03_m03_painter_putdownpaintitem_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Painter_PutDownPaintItem_Frame) == 0x38) ? 1 : -1];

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
    s32 chaseResult;
    f32 giveUpTime;
    s32 moveResult;
} M03_M03_Painter_InvestigatePaintItemState_run_Frame;
typedef char check_m03_m03_painter_investigatepaintitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Painter_InvestigatePaintItemState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Painter_TurnToFaceHitmanState_run_Frame;
typedef char check_m03_m03_painter_turntofacehitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Painter_TurnToFaceHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Painter_WaitForHitmanVisibleState_run_Frame;
typedef char check_m03_m03_painter_waitforhitmanvisiblestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Painter_WaitForHitmanVisibleState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} M03_M03_Painter_PutDownPaintItemState_run_Frame;
typedef char check_m03_m03_painter_putdownpaintitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Painter_PutDownPaintItemState_run_Frame) == 0x18) ? 1 : -1];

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

const FUNCTIONCONTROLLER M03_M03_Painter_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Painter_PickUpPaintItem_fc;
const FUNCTIONCONTROLLER M03_M03_Painter_PutDownPaintItem_fc;
const FUNCTIONCONTROLLER M03_M03_Painter_InvestigatePaintItemState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Painter_InvestigatePaintItemState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Painter_InvestigatePaintItemState_run_fc;
const STATECONTROLLER M03_M03_Painter_InvestigatePaintItemState;
const FUNCTIONCONTROLLER M03_M03_Painter_TurnToFaceHitmanState_run_fc;
const STATECONTROLLER M03_M03_Painter_TurnToFaceHitmanState;
const FUNCTIONCONTROLLER M03_M03_Painter_WaitForHitmanVisibleState_run_fc;
const STATECONTROLLER M03_M03_Painter_WaitForHitmanVisibleState;
const FUNCTIONCONTROLLER M03_M03_Painter_PutDownPaintItemState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Painter_PutDownPaintItemState_run_fc;
const STATECONTROLLER M03_M03_Painter_PutDownPaintItemState;
const FUNCTIONCONTROLLER M03_M03_Painter_root_run_fc;
const STATECONTROLLER M03_M03_Painter_root;
f32 M03_M03_Painter_root_enter(ScriptState *pSS);
f32 M03_M03_Painter_PickUpPaintItem(ScriptState *pSS);
f32 M03_M03_Painter_PutDownPaintItem(ScriptState *pSS);
f32 M03_M03_Painter_InvestigatePaintItemState_enter(ScriptState *pSS);
f32 M03_M03_Painter_InvestigatePaintItemState_destroy(ScriptState *pSS);
void M03_M03_Painter_InvestigatePaintItemState_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Painter_InvestigatePaintItemState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Painter_InvestigatePaintItemState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Painter_InvestigatePaintItemState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Painter_InvestigatePaintItemState_run(ScriptState *pSS);
void M03_M03_Painter_Imports(ScriptState *pSS);
f32 M03_M03_Painter_TurnToFaceHitmanState_run(ScriptState *pSS);
void M03_M03_Painter_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Painter_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Painter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Painter_WaitForHitmanVisibleState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Painter_WaitForHitmanVisibleState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Painter_WaitForHitmanVisibleState_run(ScriptState *pSS);
f32 M03_M03_Painter_PutDownPaintItemState_enter(ScriptState *pSS);
f32 M03_M03_Painter_PutDownPaintItemState_run(ScriptState *pSS);
f32 M03_M03_Painter_root_run(ScriptState *pSS);
void M03_M03_Painter_StaticImports(ScriptState *pSS);
void M03_M03_Painter_Initialize(void);
void M03_M03_Painter_UnpackResources(ScriptState *pSS);
void M03_M03_Painter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Painter_functions[] = {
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
    &M03_M03_Painter_PutDownPaintItem_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M03_M03_Painter_virtual_states[] = {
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
    &M03_M03_Painter_TurnToFaceHitmanState,
    &M03_M03_Painter_PutDownPaintItemState,
};
static unsigned short M03_M03_Painter_root_enter_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M03_M03_Painter_root_enter_Frame, message), SC_MEMBER_END(M03_M03_Painter_root_enter_Frame, unknown18), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Painter_root_enter_fc = { M03_M03_Painter_root_enter, sizeof(M03_M03_Painter_root_enter_Frame), SC_LOCALS_SIZE(M03_M03_Painter_root_enter_Frame, message), M03_M03_Painter_root_enter_fc_strings };
const FUNCTIONCONTROLLER M03_M03_Painter_PickUpPaintItem_fc = { M03_M03_Painter_PickUpPaintItem, sizeof(M03_M03_Painter_PickUpPaintItem_Frame), SC_LOCALS_SIZE(M03_M03_Painter_PickUpPaintItem_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_PutDownPaintItem_fc = { M03_M03_Painter_PutDownPaintItem, sizeof(M03_M03_Painter_PutDownPaintItem_Frame), SC_LOCALS_SIZE(M03_M03_Painter_PutDownPaintItem_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_InvestigatePaintItemState_enter_fc = { M03_M03_Painter_InvestigatePaintItemState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_InvestigatePaintItemState_destroy_fc = { M03_M03_Painter_InvestigatePaintItemState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_InvestigatePaintItemState_run_fc = { M03_M03_Painter_InvestigatePaintItemState_run, sizeof(M03_M03_Painter_InvestigatePaintItemState_run_Frame), SC_LOCALS_SIZE(M03_M03_Painter_InvestigatePaintItemState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_TurnToFaceHitmanState_run_fc = { M03_M03_Painter_TurnToFaceHitmanState_run, sizeof(M03_M03_Painter_TurnToFaceHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Painter_TurnToFaceHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_WaitForHitmanVisibleState_run_fc = { M03_M03_Painter_WaitForHitmanVisibleState_run, sizeof(M03_M03_Painter_WaitForHitmanVisibleState_run_Frame), SC_LOCALS_SIZE(M03_M03_Painter_WaitForHitmanVisibleState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_PutDownPaintItemState_enter_fc = { M03_M03_Painter_PutDownPaintItemState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_PutDownPaintItemState_run_fc = { M03_M03_Painter_PutDownPaintItemState_run, sizeof(M03_M03_Painter_PutDownPaintItemState_run_Frame), SC_LOCALS_SIZE(M03_M03_Painter_PutDownPaintItemState_run_Frame, approachResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Painter_root_run_fc = { M03_M03_Painter_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Painter_root = { &M03_M03_Painter_root_run_fc, &M03_M03_Painter_root_enter_fc, 0, 0, M03_M03_Painter_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Painter_InvestigatePaintItemState = { &M03_M03_Painter_InvestigatePaintItemState_run_fc, &M03_M03_Painter_InvestigatePaintItemState_enter_fc, &M03_M03_Painter_InvestigatePaintItemState_destroy_fc, M03_M03_Painter_InvestigatePaintItemState_messages, M03_M03_Painter_functions, 2, 5, &M03_M03_Painter_root, 0 };
const STATECONTROLLER M03_M03_Painter_TurnToFaceHitmanState = { &M03_M03_Painter_TurnToFaceHitmanState_run_fc, 0, 0, 0, M03_M03_Painter_functions, 2, 5, &M03_M03_Painter_root, 0 };
const STATECONTROLLER M03_M03_Painter_WaitForHitmanVisibleState = { &M03_M03_Painter_WaitForHitmanVisibleState_run_fc, 0, 0, M03_M03_Painter_WaitForHitmanVisibleState_messages, M03_M03_Painter_functions, 2, 5, &M03_M03_Painter_root, 0 };
const STATECONTROLLER M03_M03_Painter_PutDownPaintItemState = { &M03_M03_Painter_PutDownPaintItemState_run_fc, &M03_M03_Painter_PutDownPaintItemState_enter_fc, 0, 0, M03_M03_Painter_functions, 2, 5, &M03_M03_Painter_root, 0 };
static const SCRIPTIMPORT M03_M03_Painter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Painter_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Painter = {
    "M03_M03_Painter",
    sizeof(M03_M03_Painter_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Painter_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Painter_virtual_states,
    M03_M03_Painter_ProcessMessage,
    M03_M03_Painter_Initialize,
    M03_M03_Painter_statics,
    M03_M03_Painter_Imports,
    M03_M03_Painter_StaticImports,
    M03_M03_Painter_UnpackResources,
    M03_M03_Painter_UnpackStaticResources,
    M03_M03_Painter_properties
};

f32 M03_M03_Painter_root_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u16 message;
        void *data;
        REF subscriber;
    } SubscribeFrame;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Painter_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
    case 2: {
        volatile SubscribeFrame *subscribe = (volatile SubscribeFrame *)pFrame;

        variables->civilianPerception = 0;
        variables->idleState = &M03_M03_Painter_WaitForHitmanVisibleState;
        variables->armedResponse = 1;
        if (variables->lightSwitch2 == 0) {
            break;
        }
        subscribe->subscriber = pSS->m_rThis;
        subscribe->data = (void *)&subscribe->subscriber;
        subscribe->message = MSG_subscribelightswitch;
        SF.SendCommand(variables->lightSwitch2, subscribe->message, subscribe->data, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 3)) {
            break;
        }
        return 0.0f;
    }
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Painter_PickUpPaintItem(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile REF alignTarget;
        volatile FlagBits8 results;
        u8 pad19[3];
        v3 targetDir;
        v3 targetPos;
        volatile REF targetCopy;
    } PickupPaintFrame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 turnSpeed;
        v3 direction;
        u8 pad28[4];
    } TurnDirArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF item;
    } PickupItemArguments;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Painter_Variables *vars = pSS->m_pScriptVariables;
    PickupPaintFrame *frame = (PickupPaintFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(TurnDirArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(TurnDirArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(vars->paintItem) != pSS->m_rThis) {
            if (frame->alignTarget != 0) {
                volatile TurnDirArguments *turn;
                frame->targetCopy = frame->alignTarget;
                ScriptImports.Zgeom__Getposdir(frame->targetCopy, &frame->targetPos, &frame->targetDir);
                turn = (volatile TurnDirArguments *)pFrame->m_pNextVariables;
                turn->direction = *(const volatile v3 *)&frame->targetDir;
                turn->options.quickTurn = 0;
                ((volatile TurnDirArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceDirection_fc);
                return SC_CONTINUE;
            case 2:
                frame->results.b0 = ((const TurnDirArguments *)pFrame->m_pNextVariables)->result.b0;
            }
            ((PickupItemArguments *)pFrame->m_pNextVariables)->item = vars->paintItem;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_WalkToAndPickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        case 3:
            frame->results.b1 = ((const PickupItemArguments *)pFrame->m_pNextVariables)->result.b0;
        }
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlaceLeftHandItemDefaultAnimation_Frame Alllevels_Human_PlaceLeftHandItemDefaultAnimation;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M03_M03_Painter_PutDownPaintItem_Children;

f32 M03_M03_Painter_PutDownPaintItem(ScriptState *pSS) {
    Alllevels_Human_TurnToFaceDirection_Frame *next;
    Alllevels_Human_TurnToFaceDirection_Frame *next2;
    LocalVarEntry *pFrame;
    M03_M03_Painter_PutDownPaintItem_Frame *frame;
    volatile M03_M03_Painter_PutDownPaintItem_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Painter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Painter_PutDownPaintItem_Frame *)pFrame;
    vframe = (volatile M03_M03_Painter_PutDownPaintItem_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Painter_PutDownPaintItem_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Painter_PutDownPaintItem_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->paintItem) == pSS->m_rThis) {
            vframe->objectCopy = vframe->object;
            ScriptImports.Zgeom__Getposdir(vframe->objectCopy, &frame->objectPosition, (v3 *)&frame->directionX);
            next2 = (Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables;
            *(volatile s32 *)&next2->direction.x = vframe->directionX;
            *(volatile s32 *)&next2->direction.y = vframe->directionY;
            *(volatile s32 *)&next2->direction.z = vframe->directionZ;
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next2)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)next2)->quickTurnByte & 0xFE;
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceDirection_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        next = (Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables;
        vframe->turnResult = (vframe->turnResult & 0xFE) | (next->frameFlags & 1);
        ((Alllevels_Human_PlaceLeftHandItemDefaultAnimation_Frame *)next)->paintItem = pScriptVariables->paintItem;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItemDefaultAnimation_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Painter_InvestigatePaintItemState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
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

f32 M03_M03_Painter_InvestigatePaintItemState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Painter_InvestigatePaintItemState_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M03_M03_Painter_InvestigatePaintItemState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;

    if (payload->subject != Alllevels_Perceptionconverter_savedHitman) {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
            void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
            pSS->m_pMessageHandler = pParent;
            if (pProcess != NULL) {
                pProcess(pSS, msg, pData);
                return;
            }
        }
    }
}

void M03_M03_Painter_InvestigatePaintItemState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M03_M03_Painter_Variables *pScriptVariables = pSS->m_pScriptVariables;

    if ((payload->type != ePerceptionType_Sound_Distraction) || (payload->source != pScriptVariables->paintItem)) {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *pCreator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *pParent = pCreator->m_pParentCreator;
            void (*pProcess)(ScriptState *, ZMSG, void *) = pCreator->ProcessMessage;
            pSS->m_pMessageHandler = pParent;
            if (pProcess != NULL) {
                pProcess(pSS, msg, pData);
                return;
            }
        }
    }
}

void M03_M03_Painter_InvestigatePaintItemState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Painter_InvestigatePaintItemState_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_perception:
        M03_M03_Painter_InvestigatePaintItemState_on_perception(pSS, msg, pData);
        return;
    case MSG_itemwatch:
        M03_M03_Painter_InvestigatePaintItemState_on_itemwatch(pSS, msg, pData);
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
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
    M03_M03_Painter_PickUpPaintItem_Frame M03_M03_Painter_PickUpPaintItem;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Painter_InvestigatePaintItemState_run_Children;

f32 M03_M03_Painter_InvestigatePaintItemState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M03_M03_Painter_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeAlertLevel[SC_MEMBER_OFFSET(M03_M03_Painter_Variables, perception.level) - SC_MEMBER_OFFSET(M03_M03_Painter_Variables, approachSource)];
        s32 alertLevel;
        u8 beforePaintItem[SC_MEMBER_OFFSET(M03_M03_Painter_Variables, paintItem) - SC_MEMBER_OFFSET(M03_M03_Painter_Variables, perception.dress)];
        REF paintItem;
    } PainterVariables;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15[3];
        s32 chaseResult;
        volatile f32 giveUpTime;
        s32 moveResult;
    } PainterState1Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 turnSpeed;
        uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
    } PickUpPaintItemArgs;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlayAnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 timeout;
        f32 stopDistance;
        REF target;
        sptr mode;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
        s32 extra;
        s32 alertLevel;
        s32 perceptionType;
    } ReportThreatArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        struct { u8 runFollowUp : 1; } flags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveToItemArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } ResetModeArguments;
    typedef char check_painter_s1_layout[(sizeof(void *) != 4 || (sizeof(PainterVariables) == 0x29c && sizeof(PainterState1Frame) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(ApproachArguments) == 0x28 && sizeof(ReportThreatArguments) == 0x24)) ? 1 : -1];
    enum { BaseCallFrameSize = sizeof(M03_M03_Painter_InvestigatePaintItemState_run_Children) };

    u16 frameSize = BaseCallFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PainterVariables *vars = (PainterVariables *)pSS->m_pScriptVariables;
    PainterState1Frame *frame = (PainterState1Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        REF owner = ScriptImports.Item__Getowner(vars->paintItem);
        if (owner == Alllevels_Perceptionconverter_savedHitman) {
            volatile TurnToArguments *turn = (volatile TurnToArguments *)pFrame->m_pNextVariables;
            turn->target = owner;
            turn->options.quickTurn = 1;
            ((volatile TurnToArguments *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    }
    case 4:
        frame->giveUpTime = ScriptImports.Engine__Gettime() + 10.0f;
    case 5:
    case 6:
chase_loop:
        if (ScriptImports.Item__Getowner(vars->paintItem) != Alllevels_Perceptionconverter_savedHitman) {
            goto retrieve_item;
        }
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        if (300.0f < ScriptImports.Scene__Getdistancebetweenobjects(
                         pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman)) {
            volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            approach->target = Alllevels_Perceptionconverter_savedHitman;
            approach->stopDistance = -150.0f;
            approach->mode = 0;
            approach->timeout = 20.0f;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        }
check_timeout_giveup:
        if (frame->giveUpTime < ScriptImports.Engine__Gettime()) {
            volatile ReportThreatArguments *report = (volatile ReportThreatArguments *)pFrame->m_pNextVariables;
            pSS->m_Flags |= SC_KEEP_RUNNING;
            vars->returnState = &Alllevels_Basefunc_FollowPathState;
            report->perceptionType = ePerceptionType_ItemVisible;
            report->alertLevel = eInterestlevel_Threatening;
            report->target = Alllevels_Perceptionconverter_savedHitman;
            report->extra = 0;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_StorePerception_fc);
            return SC_CONTINUE;
        }
deny_gesture:
        if (frame->stepFlags.b1) {
            volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = *(const u16 *)&Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        } else {
            volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = *(const u16 *)&Alllevels_Human_savedAnim_AI_Deny_Access_02;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 13:
retrieve_item:
        {
            volatile MoveToItemArguments *move = (volatile MoveToItemArguments *)pFrame->m_pNextVariables;
            move->target = vars->paintItem;
            move->callback = NULL;
            move->flags.runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        if (!ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis,
                "/AllLevels/Oneliners/French/Civilians/Audios/Suspicious/All_F_C_A_Sus_01C");
        }
        {
            volatile PlayAnimArguments *animArgs = (volatile PlayAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = *(const u16 *)&Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
            animArgs->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 8:
        frame->chaseResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        goto check_timeout_giveup;
    case 9:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        goto deny_gesture;
    case 11:
        frame->stepFlags.b1 = !frame->stepFlags.b1;
        goto chase_loop;
    case 12:
        frame->stepFlags.b1 = !frame->stepFlags.b1;
        goto chase_loop;
    case 14:
        frame->moveResult = ((const MoveToItemArguments *)pFrame->m_pNextVariables)->result;
        ((PickUpPaintItemArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 15, &M03_M03_Painter_PickUpPaintItem_fc);
        return SC_CONTINUE;
    case 15:
        vars->alertLevel = eInterestlevel_Neutral;
        ((ResetModeArguments *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 16, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 16:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M03_M03_Painter_PutDownPaintItemState;
        __ob_rt_call_state(pSS, pFrame, 17, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 17:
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

void M03_M03_Painter_Imports(ScriptState *pSS) {
    M03_M03_Painter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->lightSwitch2, sizeof(pScriptVariables->lightSwitch2));
    SF.Input(&pScriptVariables->paintItem, sizeof(pScriptVariables->paintItem));
    SF.Input(&pScriptVariables->workObject, sizeof(pScriptVariables->workObject));
    SF.Input(&pScriptVariables->state3NextState, sizeof(pScriptVariables->state3NextState));
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M03_M03_Painter_TurnToFaceHitmanState_run_Children;

f32 M03_M03_Painter_TurnToFaceHitmanState_run(ScriptState *pSS) {
    enum { TurnSucceeded = 1 };
    LocalVarEntry *pFrame;
    M03_M03_Painter_TurnToFaceHitmanState_run_Frame *frame;
    volatile M03_M03_Painter_TurnToFaceHitmanState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Painter_Variables *variables;
    u16 frameSize = sizeof(M03_M03_Painter_TurnToFaceHitmanState_run_Children);
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Painter_TurnToFaceHitmanState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Painter_TurnToFaceHitmanState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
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
    case 1: {
        volatile Alllevels_Human_TurnToFaceObject_Frame *turn = (volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        variables->perception.level = eInterestlevel_Interesting;
        turn->target = Alllevels_Perceptionconverter_savedHitman;
        turn->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        LocalVarEntry *turnFrame = pFrame->m_pNextVariables;
        frame->turnFlags = (vframe->turnFlags & ~TurnSucceeded) |
            ((Alllevels_Human_TurnToFaceObject_Frame *)turnFrame)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)turnFrame)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 3:
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

void M03_M03_Painter_on_itemwatch(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_itemwatch_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    u32 paintItem;
    M03_M03_Painter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    paintItem = pScriptVariables->paintItem;
    if ((paintItem != 0) && (payload->actor == paintItem) && (payload->item == 0) && ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) && ((ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) || (ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, pScriptVariables->paintItem) < 150.0f))) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Painter_InvestigatePaintItemState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Painter_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    u32 paintItem;
    void (*process)(ScriptState *, u16, void *);
    M03_M03_Painter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    paintItem = pScriptVariables->paintItem;
    if ((paintItem != 0) && (payload->subject == Alllevels_Perceptionconverter_savedHitman) && (ScriptImports.Item__Getowner(paintItem) == Alllevels_Perceptionconverter_savedHitman) && ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Painter_InvestigatePaintItemState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    } else if (pSS->m_pMessageHandler != NULL) {
loop_9:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process == NULL) {
            if (parent == NULL) {

            } else {
                goto loop_9;
            }
        } else {
            process(pSS, msg, pData);
        }
    }
    SF.Free(stateFrame);
}

void M03_M03_Painter_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_itemwatch:
        M03_M03_Painter_on_itemwatch(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M03_M03_Painter_on_objectvisible(pSS, msg, pData);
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

void M03_M03_Painter_WaitForHitmanVisibleState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF visible;
        u32 flags;
        u32 attackFlags;
    } ObjectVisibleMessage;
    const ObjectVisibleMessage *visible = pData;
    const M03_M03_Painter_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (visible->visible == Alllevels_Perceptionconverter_savedHitman && variables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateTransitionFrame *)frame)->target = &M03_M03_Painter_TurnToFaceHitmanState;
        __ob_rt_call_state(pSS, frame, 5, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            const SCRIPTCREATOR *parent = creator->m_pParentCreator;
            void (*handler)(ScriptState *, ZMSG, void *) = creator->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (handler != NULL) {
                handler(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(frame);
}

void M03_M03_Painter_WaitForHitmanVisibleState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M03_M03_Painter_WaitForHitmanVisibleState_on_objectvisible(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Painter_WaitForHitmanVisibleState_run_Children;

f32 M03_M03_Painter_WaitForHitmanVisibleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Painter_WaitForHitmanVisibleState_run_Frame *frame;
    LocalVarEntry *child;
    M03_M03_Painter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Painter_WaitForHitmanVisibleState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Painter_WaitForHitmanVisibleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Painter_WaitForHitmanVisibleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Painter_TurnToFaceHitmanState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
        args->waypoint = (uptr)pScriptVariables->state3NextState;
        args->followUp = NULL;
        args->faceWaypoint = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M03_M03_Painter_PutDownPaintItemState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Painter_Variables *pScriptVariables;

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
    M03_M03_Painter_PutDownPaintItem_Frame M03_M03_Painter_PutDownPaintItem;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Painter_PutDownPaintItemState_run_Children;

f32 M03_M03_Painter_PutDownPaintItemState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M03_M03_Painter_PutDownPaintItemState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Painter_PutDownPaintItemState_run_Frame *frame = (M03_M03_Painter_PutDownPaintItemState_run_Frame *)pFrame;
    M03_M03_Painter_Variables *variables = pSS->m_pScriptVariables;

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
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *approach = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        approach->target = variables->workObject;
        approach->followUp = NULL;
        approach->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF workObject = variables->workObject;
        frame->approachResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile M03_M03_Painter_PutDownPaintItem_Frame *)pFrame->m_pNextVariables)->object = workObject;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Painter_PutDownPaintItem_fc);
        return SC_CONTINUE;
    }
    case 3:
        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

f32 M03_M03_Painter_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M03_M03_Painter_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Painter_root_enter_fc);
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

void M03_M03_Painter_StaticImports(ScriptState *pSS) {
}

void M03_M03_Painter_Initialize(void) {
}

void M03_M03_Painter_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Painter_UnpackStaticResources(ScriptState *pSS) {
}
