#include "openblood/decompiled.h"
#include "M08_Basewaiter.h"
#include "Alllevels/Civilian.h"

#define M08_BOSSWAITER_VARIABLES \
    M08_BASEWAITER_VARIABLES \
    union { \
        s32 bossWaiterFlags; \
        struct { \
            u8 screamAvailable : 1; \
            u8 insideCheckArea : 1; \
            u8 undressed : 1; \
            u8 saluteRequested : 1; \
            u8 flag294_4 : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 waitDeadline; \
    REF savedOutfit; \
    REF boss; \
    REF barPoint; \
    REF importedRef2A8; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state7NextState; \
    REF changeWaypoint; \
    REF objectList; \
    anim giggle01Anim; \
    anim giggle02Anim; \
    anim undressClip; \
    anim serveAnim; \
    u16 showerAnim; \
    anim screamLoopClip; \
    anim screamClip; \
    u8 unknown2C6[2];

typedef struct {
    M08_BOSSWAITER_VARIABLES
} M08_Bosswaiter_Variables;
typedef char check_m08_bosswaiter_variables[(sizeof(void *) != 4 || sizeof(M08_Bosswaiter_Variables) == 0x2c8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pickupFrame;
    u8 unknown18[4];
} M08_Bosswaiter_DressUpState_run_Frame;
typedef char check_m08_bosswaiter_dressupstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Bosswaiter_DressUpState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
    s32 count;
    s32 nr;
    u32 ref;
} M08_Bosswaiter_WalkObjectListState_run_Frame;
typedef char check_m08_bosswaiter_walkobjectliststate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Bosswaiter_WalkObjectListState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M08_Bosswaiter_NotReadyState_run_Frame;
typedef char check_m08_bosswaiter_notreadystate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Bosswaiter_NotReadyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pickupFrame;
    u8 unknown18[4];
} M08_Bosswaiter_UndressState_run_Frame;
typedef char check_m08_bosswaiter_undressstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Bosswaiter_UndressState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M08_Bosswaiter_ShowerState_run_Frame;
typedef char check_m08_bosswaiter_showerstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Bosswaiter_ShowerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} M08_Bosswaiter_GiggleState_run_Frame;
typedef char check_m08_bosswaiter_gigglestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Bosswaiter_GiggleState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M08_Basewaiter_root_enter_fc;
extern const SCRIPTCREATOR __ob_script_M08_Basewaiter;
extern const STATECONTROLLER M08_Basewaiter_root;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M08_Basewaiter_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M08_Bosswaiter_DressUpState_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_DressUpState_run_fc;
const STATECONTROLLER M08_Bosswaiter_DressUpState;
const FUNCTIONCONTROLLER M08_Bosswaiter_state1_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_WalkObjectListState_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_WalkObjectListState_run_fc;
const STATECONTROLLER M08_Bosswaiter_WalkObjectListState;
const STATECONTROLLER M08_Bosswaiter_state1;
const FUNCTIONCONTROLLER M08_Bosswaiter_NotReadyState_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_NotReadyState_run_fc;
const STATECONTROLLER M08_Bosswaiter_NotReadyState;
const FUNCTIONCONTROLLER M08_Bosswaiter_ScreamState_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_ScreamState_destroy_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_ScreamState_run_fc;
const STATECONTROLLER M08_Bosswaiter_ScreamState;
const FUNCTIONCONTROLLER M08_Bosswaiter_UndressState_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_UndressState_run_fc;
const STATECONTROLLER M08_Bosswaiter_UndressState;
const FUNCTIONCONTROLLER M08_Bosswaiter_ShowerState_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_ShowerState_run_fc;
const STATECONTROLLER M08_Bosswaiter_ShowerState;
const FUNCTIONCONTROLLER M08_Bosswaiter_GiggleState_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_GiggleState_run_fc;
const STATECONTROLLER M08_Bosswaiter_GiggleState;
const FUNCTIONCONTROLLER M08_Bosswaiter_root_enter_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M08_Bosswaiter_root_run_fc;
const STATECONTROLLER M08_Bosswaiter_root;
f32 M08_Bosswaiter_DressUpState_enter(ScriptState *pSS);
f32 M08_Bosswaiter_DressUpState_run(ScriptState *pSS);
f32 M08_Bosswaiter_state1_enter(ScriptState *pSS);
f32 M08_Bosswaiter_WalkObjectListState_enter(ScriptState *pSS);
f32 M08_Bosswaiter_WalkObjectListState_run(ScriptState *pSS);
void M08_Bosswaiter_DressUpState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Bosswaiter_DressUpState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Bosswaiter_DressUpState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Bosswaiter_NotReadyState_enter(ScriptState *pSS);
void M08_Bosswaiter_NotReadyState_on_m08_comeandsaluteme(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Bosswaiter_NotReadyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Bosswaiter_NotReadyState_run(ScriptState *pSS);
f32 M08_Bosswaiter_ScreamState_enter(ScriptState *pSS);
f32 M08_Bosswaiter_ScreamState_destroy(ScriptState *pSS);
f32 M08_Bosswaiter_ScreamState_run(ScriptState *pSS);
f32 M08_Bosswaiter_UndressState_enter(ScriptState *pSS);
f32 M08_Bosswaiter_UndressState_run(ScriptState *pSS);
f32 M08_Bosswaiter_ShowerState_enter(ScriptState *pSS);
void M08_Bosswaiter_ShowerState_on_m08_comeandsaluteme(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Bosswaiter_ShowerState_on_m08_impissingcomeandsee(ScriptState *pSS, ZMSG msg, void *pData);
void M08_Bosswaiter_ShowerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M08_Bosswaiter_ShowerState_run(ScriptState *pSS);
f32 M08_Bosswaiter_GiggleState_enter(ScriptState *pSS);
f32 M08_Bosswaiter_GiggleState_run(ScriptState *pSS);
f32 M08_Bosswaiter_root_enter(ScriptState *pSS);
void M08_Bosswaiter_Imports(ScriptState *pSS);
f32 M08_Bosswaiter_OnFleeStarted(ScriptState *pSS);
f32 M08_Bosswaiter_root_run(ScriptState *pSS);
void M08_Bosswaiter_StaticImports(ScriptState *pSS);
void M08_Bosswaiter_Initialize(void);
void M08_Bosswaiter_UnpackResources(ScriptState *pSS);
void M08_Bosswaiter_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M08_Bosswaiter_functions[] = {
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
    &M08_Bosswaiter_OnFleeStarted_fc,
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
static const STATECONTROLLER *const M08_Bosswaiter_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER M08_Bosswaiter_DressUpState_enter_fc = { M08_Bosswaiter_DressUpState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_DressUpState_run_fc = { M08_Bosswaiter_DressUpState_run, sizeof(M08_Bosswaiter_DressUpState_run_Frame), SC_LOCALS_SIZE(M08_Bosswaiter_DressUpState_run_Frame, pickupFrame), 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_state1_enter_fc = { M08_Bosswaiter_state1_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_WalkObjectListState_enter_fc = { M08_Bosswaiter_WalkObjectListState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_WalkObjectListState_run_fc = { M08_Bosswaiter_WalkObjectListState_run, sizeof(M08_Bosswaiter_WalkObjectListState_run_Frame), SC_LOCALS_SIZE(M08_Bosswaiter_WalkObjectListState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_NotReadyState_enter_fc = { M08_Bosswaiter_NotReadyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_NotReadyState_run_fc = { M08_Bosswaiter_NotReadyState_run, sizeof(M08_Bosswaiter_NotReadyState_run_Frame), SC_LOCALS_SIZE(M08_Bosswaiter_NotReadyState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_ScreamState_enter_fc = { M08_Bosswaiter_ScreamState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_ScreamState_destroy_fc = { M08_Bosswaiter_ScreamState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_ScreamState_run_fc = { M08_Bosswaiter_ScreamState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_UndressState_enter_fc = { M08_Bosswaiter_UndressState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_UndressState_run_fc = { M08_Bosswaiter_UndressState_run, sizeof(M08_Bosswaiter_UndressState_run_Frame), SC_LOCALS_SIZE(M08_Bosswaiter_UndressState_run_Frame, pickupFrame), 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_ShowerState_enter_fc = { M08_Bosswaiter_ShowerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_ShowerState_run_fc = { M08_Bosswaiter_ShowerState_run, sizeof(M08_Bosswaiter_ShowerState_run_Frame), SC_LOCALS_SIZE(M08_Bosswaiter_ShowerState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_GiggleState_enter_fc = { M08_Bosswaiter_GiggleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_GiggleState_run_fc = { M08_Bosswaiter_GiggleState_run, sizeof(M08_Bosswaiter_GiggleState_run_Frame), SC_LOCALS_SIZE(M08_Bosswaiter_GiggleState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_root_enter_fc = { M08_Bosswaiter_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_OnFleeStarted_fc = { M08_Bosswaiter_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M08_Bosswaiter_root_run_fc = { M08_Bosswaiter_root_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M08_Bosswaiter_root = { &M08_Bosswaiter_root_run_fc, &M08_Bosswaiter_root_enter_fc, 0, 0, M08_Bosswaiter_functions, 1, 6, &M08_Basewaiter_root, 0 };
const STATECONTROLLER M08_Bosswaiter_DressUpState = { &M08_Bosswaiter_DressUpState_run_fc, &M08_Bosswaiter_DressUpState_enter_fc, 0, M08_Bosswaiter_DressUpState_messages, M08_Bosswaiter_functions, 3, 6, &M08_Bosswaiter_state1, 0 };
const STATECONTROLLER M08_Bosswaiter_WalkObjectListState = { &M08_Bosswaiter_WalkObjectListState_run_fc, &M08_Bosswaiter_WalkObjectListState_enter_fc, 0, M08_Bosswaiter_DressUpState_messages, M08_Bosswaiter_functions, 3, 6, &M08_Bosswaiter_state1, 0 };
const STATECONTROLLER M08_Bosswaiter_state1 = { &SuspendState_run_fc, &M08_Bosswaiter_state1_enter_fc, 0, M08_Bosswaiter_DressUpState_messages, M08_Bosswaiter_functions, 2, 6, &M08_Bosswaiter_root, 0 };
const STATECONTROLLER M08_Bosswaiter_NotReadyState = { &M08_Bosswaiter_NotReadyState_run_fc, &M08_Bosswaiter_NotReadyState_enter_fc, 0, M08_Bosswaiter_NotReadyState_messages, M08_Bosswaiter_functions, 3, 6, &M08_Bosswaiter_state1, 0 };
const STATECONTROLLER M08_Bosswaiter_ScreamState = { &M08_Bosswaiter_ScreamState_run_fc, &M08_Bosswaiter_ScreamState_enter_fc, &M08_Bosswaiter_ScreamState_destroy_fc, M08_Bosswaiter_DressUpState_messages, M08_Bosswaiter_functions, 3, 6, &M08_Bosswaiter_state1, 0 };
const STATECONTROLLER M08_Bosswaiter_UndressState = { &M08_Bosswaiter_UndressState_run_fc, &M08_Bosswaiter_UndressState_enter_fc, 0, M08_Bosswaiter_DressUpState_messages, M08_Bosswaiter_functions, 3, 6, &M08_Bosswaiter_state1, 0 };
const STATECONTROLLER M08_Bosswaiter_ShowerState = { &M08_Bosswaiter_ShowerState_run_fc, &M08_Bosswaiter_ShowerState_enter_fc, 0, M08_Bosswaiter_ShowerState_messages, M08_Bosswaiter_functions, 3, 6, &M08_Bosswaiter_state1, 0 };
const STATECONTROLLER M08_Bosswaiter_GiggleState = { &M08_Bosswaiter_GiggleState_run_fc, &M08_Bosswaiter_GiggleState_enter_fc, 0, M08_Bosswaiter_DressUpState_messages, M08_Bosswaiter_functions, 3, 6, &M08_Bosswaiter_state1, 0 };
static const SCRIPTIMPORT M08_Bosswaiter_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M08_Bosswaiter_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M08_Bosswaiter = {
    "M08_Bosswaiter",
    sizeof(M08_Bosswaiter_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M08_Bosswaiter_root,
    &__ob_script_M08_Basewaiter,
    M08_Bosswaiter_virtual_states,
    0,
    M08_Bosswaiter_Initialize,
    M08_Bosswaiter_statics,
    M08_Bosswaiter_Imports,
    M08_Bosswaiter_StaticImports,
    M08_Bosswaiter_UnpackResources,
    M08_Bosswaiter_UnpackStaticResources,
    M08_Bosswaiter_properties
};

f32 M08_Bosswaiter_DressUpState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Bosswaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Bosswaiter_DressUpState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M08_Bosswaiter_DressUpState_run_Children;

f32 M08_Bosswaiter_DressUpState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 pickupFrame;
        ScriptArgumentWord pathResult;
    } DressFrame;
    typedef char check_dress_frame[(sizeof(void *) != 4 || sizeof(DressFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    enum { ChildFrameSize = sizeof(M08_Bosswaiter_DressUpState_run_Children),
        PlayAnimation = 1,
        DressPickupFrame = 30 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Bosswaiter_Variables *variables = pSS->m_pScriptVariables;
    volatile DressFrame *frame = (volatile DressFrame *)pFrame;
    LocalVarEntry *child;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->changeWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->pathResult = ((volatile PathArguments *)pFrame->m_pNextVariables)->result;
        frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->undressClip, eMeta_PICKUP);
        frame->pickupFrame = DressPickupFrame;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->undressClip;
            args->playbackMode = PlayAnimation;
            args->from = 0.0f;
            args->to = frame->pickupFrame;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        if (ScriptImports.Zhm3Actor__Dress(pSS->m_rThis, variables->savedOutfit) == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Bosswaiter_WalkObjectListState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        variables->undressed = 0;
    case 4: {
        volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->undressClip;
        args->playbackMode = PlayAnimation;
        args->from = frame->pickupFrame;
        args->to = -1.0f;
        args->speed = 1.0f;
    }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Bosswaiter_NotReadyState;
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

f32 M08_Bosswaiter_state1_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Bosswaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->screamAvailable = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Bosswaiter_WalkObjectListState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Bosswaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Bosswaiter_WalkObjectListState;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Bosswaiter_WalkObjectListState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M08_Bosswaiter_WalkObjectListState_run_Frame *vframe;
    LocalVarEntry *child;
    M08_Bosswaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M08_Bosswaiter_WalkObjectListState_run_Frame *)pFrame;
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
        vframe->nr = 0;
        vframe->count = ScriptImports.Zlist__Getcount(pScriptVariables->objectList);
    case 2:
    case 3:
check_next_list_object:
        if (vframe->nr < vframe->count) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->objectList, vframe->nr);
            {
                volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables;
                args->waypoint = vframe->ref;
                args->followUp = NULL;
                args->faceWaypoint = 1;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        } else {
        case 6:
        default:
            pFrame->m_lFunctionIndex = 1;
            if (!SF.CheckTimeout()) {
                goto resume;
            }
        }
        return 0.0f;
    case 5:
        vframe->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        vframe->nr++;
        goto check_next_list_object;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M08_Bosswaiter_DressUpState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Bosswaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 1;
}

void M08_Bosswaiter_DressUpState_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Bosswaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 0;
}

void M08_Bosswaiter_DressUpState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M08_Bosswaiter_DressUpState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M08_Bosswaiter_DressUpState_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M08_Bosswaiter_NotReadyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Bosswaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Bosswaiter_NotReadyState;
    }
    return __ob_rt_return(pSS);
}

void M08_Bosswaiter_NotReadyState_on_m08_comeandsaluteme(ScriptState *pSS, ZMSG msg, void *pData) {
    M08_Bosswaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->saluteRequested = 1;
}

void M08_Bosswaiter_NotReadyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m08_comeandsaluteme:
        M08_Bosswaiter_NotReadyState_on_m08_comeandsaluteme(pSS, msg, pData);
        return;
    }
    M08_Bosswaiter_DressUpState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M08_Bosswaiter_NotReadyState_run_Children;

f32 M08_Bosswaiter_NotReadyState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { BossWaiterMoveNone } BossWaiterMoveResult;
    struct BossWaiterVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, bossWaiterFlags)];
        ScriptFlagWord flags;
        f32 waitDeadline;
        u8 pad_29C[SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, boss) - SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, savedOutfit)];
        REF boss;
        REF barPoint;
        u8 pad_2A8[SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, serveAnim) - SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, importedRef2A8)];
        anim serveAnim;
    };
    struct BossWaiterState4Frame {
        LocalVarEntry header;
        BossWaiterMoveResult moveResult;
    };
    struct MoveArgs {
        LocalVarEntry header;
        BossWaiterMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct FocusArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 loopCount;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BossWaiterVars) == 0x2C0 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BossWaiterState4Frame) == 0x18 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BossWaiterVars *vars = (struct BossWaiterVars *)pSS->m_pScriptVariables;
    struct BossWaiterState4Frame *frame = (struct BossWaiterState4Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Bosswaiter_NotReadyState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Bosswaiter_NotReadyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveArgs *move;
        vars->waitDeadline = ScriptImports.Engine__Gettime() + 5.0f;
        move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->barPoint;
        move->followUp = NULL;
        ((volatile FlagBits8 *)&move->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((struct MoveArgs *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(vars->boss, MSG_m08_comeandsaluteme, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
    case 4:
    case 5:
wait_loop:
        if (!(vars->flags.signedWord & 0x18)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        }
    case 8:
        if (vars->flags.bits.b3) {
            ((struct FocusArgs *)pFrame->m_pNextVariables)->target = vars->boss;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Bosswaiter_UndressState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
        if (vars->waitDeadline < ScriptImports.Engine__Gettime()) {
            vars->flags.bits.b4 = 1;
        }
        goto wait_loop;
    case 9: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->serveAnim;
        animArgs->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->serveAnim;
        animArgs->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        ((struct FocusArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 13:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/WaiterNotReady/M08_WNR_01_VIPW");
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Bosswaiter_UndressState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 14:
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

f32 M08_Bosswaiter_ScreamState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M08_Bosswaiter_ScreamState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M08_Bosswaiter_ScreamState_run_Children;

f32 M08_Bosswaiter_ScreamState_run(ScriptState *pSS) {
    enum { InsideCheckArea = 1 << 1 };
    enum { PlayOnce = 1,
        PlayLooped = 5,
        ResumeSlot = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Bosswaiter_Variables *variables = pSS->m_pScriptVariables;
    u16 frameSize = sizeof(M08_Bosswaiter_ScreamState_run_Children);
    u16 inputSize;
    LocalVarEntry *child;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, ResumeSlot)->m_lInputSize;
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
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/BossWaiterScream/M08_BWS_01Waiter");
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->screamClip;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/Oneliners/BossWaiterScream/M08_BWS_01Waiter");
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->screamLoopClip;
            args->playbackMode = PlayLooped;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 10.0f;
    case 4:
        if (variables->bossWaiterFlags & InsideCheckArea) {
            if (variables->perception.level < eInterestlevel_Strange) {
                variables->perception.level = eInterestlevel_Strange;
            }
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HideFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 5:
        __ob_rt_call(pSS, pFrame, 6, SC_VIRTUAL_FUNCTION(pSS, ResumeSlot));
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
        }
        goto resume;
    }
    return 0.0f;
}

f32 M08_Bosswaiter_UndressState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Bosswaiter_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M08_Bosswaiter_UndressState;
        if (pScriptVariables->bossWaiterFlags & 4) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Bosswaiter_ShowerState;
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

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M08_Bosswaiter_UndressState_run_Children;

f32 M08_Bosswaiter_UndressState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 pickupFrame;
        ScriptArgumentWord pathResult;
    } UndressFrame;
    typedef char check_undress_frame[(sizeof(void *) != 4 || sizeof(UndressFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } PathArguments;
    enum { ChildFrameSize = sizeof(M08_Bosswaiter_UndressState_run_Children),
        PlayAnimation = 1,
        UndressPickupFrame = 30 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Bosswaiter_Variables *variables = pSS->m_pScriptVariables;
    volatile UndressFrame *frame = (volatile UndressFrame *)pFrame;
    LocalVarEntry *child;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->changeWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->pathResult = ((volatile PathArguments *)pFrame->m_pNextVariables)->result;
        frame->pickupFrame = ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, variables->undressClip, eMeta_PICKUP);
        frame->pickupFrame = UndressPickupFrame;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->undressClip;
            args->playbackMode = PlayAnimation;
            args->from = 0.0f;
            args->to = frame->pickupFrame;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 3:
        variables->savedOutfit = ScriptImports.Zhm3Actor__Undress(pSS->m_rThis);
        variables->undressed = 1;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->undressClip;
            args->playbackMode = PlayAnimation;
            args->from = frame->pickupFrame;
            args->to = -1.0f;
            args->speed = 1.0f;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Bosswaiter_ShowerState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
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

f32 M08_Bosswaiter_ShowerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Bosswaiter_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M08_Bosswaiter_ShowerState;
        if (!(pScriptVariables->bossWaiterFlags & 4)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Bosswaiter_UndressState;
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

void M08_Bosswaiter_ShowerState_on_m08_comeandsaluteme(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M08_Bosswaiter_DressUpState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M08_Bosswaiter_ShowerState_on_m08_impissingcomeandsee(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M08_Bosswaiter_GiggleState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M08_Bosswaiter_ShowerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m08_comeandsaluteme:
        M08_Bosswaiter_ShowerState_on_m08_comeandsaluteme(pSS, MSG_m08_comeandsaluteme, pData);
        return;
    case MSG_m08_impissingcomeandsee:
        M08_Bosswaiter_ShowerState_on_m08_impissingcomeandsee(pSS, MSG_m08_impissingcomeandsee, pData);
        return;
    }
    M08_Bosswaiter_DressUpState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M08_Bosswaiter_ShowerState_run_Children;

f32 M08_Bosswaiter_ShowerState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M08_Bosswaiter_ShowerState_run_Frame *vframe;
    LocalVarEntry *child;
    M08_Bosswaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M08_Bosswaiter_ShowerState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M08_Bosswaiter_ShowerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Bosswaiter_ShowerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state7NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->showerAnim;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Bosswaiter_DressUpState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M08_Bosswaiter_GiggleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M08_Bosswaiter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M08_Bosswaiter_GiggleState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M08_Bosswaiter_GiggleState_run_Children;

f32 M08_Bosswaiter_GiggleState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    typedef enum { BossWaiterMoveNone } BossWaiterMoveResult;
    struct BossWaiterVars {
        u8 pad_00[SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, bossWaiterFlags)];
        ScriptFlagWord flags;
        f32 waitDeadline;
        u8 pad_29C[SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, boss) - SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, savedOutfit)];
        REF boss;
        u8 pad_2A4[SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, importedRef2A8) - SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, barPoint)];
        REF vipPoint;
        u32 pad_2AC;
        u8 pad_2ACTail[SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, giggle01Anim) - SC_MEMBER_OFFSET(M08_Bosswaiter_Variables, changeWaypoint)];
        anim flirtAnim1;
        anim flirtAnim2;
    };
    struct BossWaiterState8Frame {
        LocalVarEntry header;
        BossWaiterMoveResult moveResult;
    };
    struct MoveArgs {
        LocalVarEntry header;
        BossWaiterMoveResult result;
        u8 flags;
        u8 pad_19[3];
        uptr target;
        const void *followUp;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 loopCount;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct BossWaiterVars) == 0x2BC ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct BossWaiterState8Frame) == 0x18 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BossWaiterVars *vars = (struct BossWaiterVars *)pSS->m_pScriptVariables;
    struct BossWaiterState8Frame *frame = (struct BossWaiterState8Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M08_Bosswaiter_GiggleState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M08_Bosswaiter_GiggleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveArgs *move;
        vars->waitDeadline = ScriptImports.Engine__Gettime() + 5.0f;
        move = (volatile struct MoveArgs *)pFrame->m_pNextVariables;
        move->target = vars->vipPoint;
        move->followUp = NULL;
        ((volatile FlagBits8 *)&move->flags)->b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((struct MoveArgs *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(vars->boss, MSG_m08_impissingcomeandsee, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
    case 4:
    case 5:
wait_loop:
        if (!(vars->flags.signedWord & 0x18)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            pFrame->m_lFunctionIndex = 7;
            return 0.1f;
        }
    case 8:
        if (vars->flags.bits.b3) {
            volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
            animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            animArgs->loopCount = 1;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
    case 11:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M08_Bosswaiter_ShowerState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
        if (vars->waitDeadline < ScriptImports.Engine__Gettime()) {
            vars->flags.bits.b4 = 1;
        }
        goto wait_loop;
    case 9: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->flirtAnim1;
        animArgs->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile struct PlayAnimArgs *animArgs;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M08/ActorSounds/GayVIPWaiterGiggle");
        animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->flirtAnim2;
        animArgs->loopCount = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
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

f32 M08_Bosswaiter_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M08_Bosswaiter_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M08_Basewaiter_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->showerAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shower");
        pScriptVariables->serveAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Salute");
        pScriptVariables->undressClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/ChangeClothes");
        pScriptVariables->screamClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/ScreamStart");
        pScriptVariables->screamLoopClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Scream");
        pScriptVariables->giggle01Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Giggle_01");
        pScriptVariables->giggle02Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Giggle_02");
        pScriptVariables->savedOutfit = 0;
        pScriptVariables->waitDeadline = 0.0f;
        pScriptVariables->idleState = &M08_Bosswaiter_GiggleState;
        pScriptVariables->undressed = 0;
        pScriptVariables->insideCheckArea = 0;
        pScriptVariables->saluteRequested = 0;
        pScriptVariables->flag294_4 = 0;
        pScriptVariables->screamAvailable = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M08_Bosswaiter_Imports(ScriptState *pSS) {
    M08_Bosswaiter_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M08_Basewaiter_Imports(pSS);
    SF.Input(&pScriptVariables->state7NextState, sizeof(pScriptVariables->state7NextState));
    SF.Input(&pScriptVariables->changeWaypoint, sizeof(pScriptVariables->changeWaypoint));
    SF.Input(&pScriptVariables->boss, sizeof(pScriptVariables->boss));
    SF.Input(&pScriptVariables->barPoint, sizeof(pScriptVariables->barPoint));
    SF.Input(&pScriptVariables->objectList, sizeof(pScriptVariables->objectList));
    SF.Input(&pScriptVariables->importedRef2A8, sizeof(pScriptVariables->importedRef2A8));
}

f32 M08_Bosswaiter_OnFleeStarted(ScriptState *pSS) {
    enum { ChangeStateFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M08_Bosswaiter_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *child;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(ChangeStateFrameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChangeStateFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->screamAvailable) {
            variables->screamAvailable = 0;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M08_Bosswaiter_ScreamState;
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

f32 M08_Bosswaiter_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M08_Bosswaiter_root_enter_fc);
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

void M08_Bosswaiter_StaticImports(ScriptState *pSS) {
}

void M08_Bosswaiter_Initialize(void) {
}

void M08_Bosswaiter_UnpackResources(ScriptState *pSS) {
}

void M08_Bosswaiter_UnpackStaticResources(ScriptState *pSS) {
}
