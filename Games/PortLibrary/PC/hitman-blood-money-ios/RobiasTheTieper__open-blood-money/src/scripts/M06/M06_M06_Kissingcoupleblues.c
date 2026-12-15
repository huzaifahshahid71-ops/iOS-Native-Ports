#include "openblood/decompiled.h"
#include "Alllevels/Kissingcouple.h"
#include "module-support.h"

#define M06_M06_KISSINGCOUPLEBLUES_VARIABLES \
    ALLLEVELS_KISSINGCOUPLE_VARIABLES \
    union { \
        u32 coupleFlags; \
        struct { \
            u8 flag2B8_0 : 1; \
            u8 hitmanInsideArea : 1; \
            u8 spottedHitman : 1; \
            u8 rejectsHitman : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF firstDestination; \
    REF secondDestination; \
    REF importedRef2C4; \
    REF importedRef2C8;

typedef struct {
    M06_M06_KISSINGCOUPLEBLUES_VARIABLES
} M06_M06_Kissingcoupleblues_Variables;
typedef char check_m06_m06_kissingcoupleblues_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Kissingcoupleblues_Variables) == 0x2cc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_Frame;
typedef char check_m06_m06_kissingcoupleblues_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_BEFORESPEAKINGTOTARGET_ARGUMENTS
} M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget_Frame;
typedef char check_m06_m06_kissingcoupleblues_beforespeakingtotarget_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKTRESPASSWARNING_ARGUMENTS
} M06_M06_Kissingcoupleblues_SpeakTrespassWarning_Frame;
typedef char check_m06_m06_kissingcoupleblues_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Kissingcoupleblues_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M06_M06_Kissingcoupleblues_KissingState_run_Frame;
typedef char check_m06_m06_kissingcoupleblues_kissingstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Kissingcoupleblues_KissingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstResult;
    s32 secondResult;
} M06_M06_Kissingcoupleblues_WalkToPartyState_run_Frame;
typedef char check_m06_m06_kissingcoupleblues_walktopartystate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Kissingcoupleblues_WalkToPartyState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 hitmanTrespassing : 1;
            u8 turnedToHitman : 1;
            u8 stillTrespassing : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 approachResult;
} M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_Frame;
typedef char check_m06_m06_kissingcoupleblues_confronttrespassinghitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Kissingcouple_root_enter_fc;
extern const STATECONTROLLER Alllevels_Kissingcouple_TurnToHitmanState;
extern const STATECONTROLLER Alllevels_Kissingcouple_KissingState;
extern const STATECONTROLLER Alllevels_Kissingcouple_WaitForKissGoState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Kissingcouple;
extern const STATECONTROLLER Alllevels_Kissingcouple_root;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClassifyPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_FilterPerceptionEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit27_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Kissingcouple_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
extern anim Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_KissingState_run_fc;
const STATECONTROLLER M06_M06_Kissingcoupleblues_KissingState;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_WalkToPartyState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_WalkToPartyState_run_fc;
const STATECONTROLLER M06_M06_Kissingcoupleblues_WalkToPartyState;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget_fc;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_SpeakTrespassWarning_fc;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_root_run_fc;
const STATECONTROLLER M06_M06_Kissingcoupleblues_root;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_fc;
const STATECONTROLLER M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState;
f32 M06_M06_Kissingcoupleblues_KissingState_run(ScriptState *pSS);
f32 M06_M06_Kissingcoupleblues_root_enter(ScriptState *pSS);
f32 M06_M06_Kissingcoupleblues_WalkToPartyState_enter(ScriptState *pSS);
f32 M06_M06_Kissingcoupleblues_WalkToPartyState_run(ScriptState *pSS);
void M06_M06_Kissingcoupleblues_Imports(ScriptState *pSS);
void M06_M06_Kissingcoupleblues_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Kissingcoupleblues_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Kissingcoupleblues_on_evkissgo(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Kissingcoupleblues_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Kissingcoupleblues_on_evm06gotoparty(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Kissingcoupleblues_on_lightswitchchanged(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Kissingcoupleblues_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget(ScriptState *pSS);
f32 M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel(ScriptState *pSS);
void M06_M06_Kissingcoupleblues_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Kissingcoupleblues_SpeakTrespassWarning(ScriptState *pSS);
f32 M06_M06_Kissingcoupleblues_root_run(ScriptState *pSS);
void M06_M06_Kissingcoupleblues_StaticImports(ScriptState *pSS);
void M06_M06_Kissingcoupleblues_Initialize(void);
f32 M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_enter(ScriptState *pSS);
f32 M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_destroy(ScriptState *pSS);
f32 M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run(ScriptState *pSS);
void M06_M06_Kissingcoupleblues_UnpackResources(ScriptState *pSS);
void M06_M06_Kissingcoupleblues_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Kissingcoupleblues_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_fc,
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
    &M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget_fc,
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
    &M06_M06_Kissingcoupleblues_SpeakTrespassWarning_fc,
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
static const STATECONTROLLER *const M06_M06_Kissingcoupleblues_virtual_states[] = {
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
    &Alllevels_Kissingcouple_WaitForKissGoState,
    &Alllevels_Kissingcouple_KissingState,
    &Alllevels_Kissingcouple_TurnToHitmanState,
    &M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState,
};
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_KissingState_run_fc = { M06_M06_Kissingcoupleblues_KissingState_run, sizeof(M06_M06_Kissingcoupleblues_KissingState_run_Frame), SC_LOCALS_SIZE(M06_M06_Kissingcoupleblues_KissingState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_root_enter_fc = { M06_M06_Kissingcoupleblues_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_WalkToPartyState_enter_fc = { M06_M06_Kissingcoupleblues_WalkToPartyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_WalkToPartyState_run_fc = { M06_M06_Kissingcoupleblues_WalkToPartyState_run, sizeof(M06_M06_Kissingcoupleblues_WalkToPartyState_run_Frame), SC_LOCALS_SIZE(M06_M06_Kissingcoupleblues_WalkToPartyState_run_Frame, firstResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget_fc = { M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget, sizeof(M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_fc = { M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel, sizeof(M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_SpeakTrespassWarning_fc = { M06_M06_Kissingcoupleblues_SpeakTrespassWarning, sizeof(M06_M06_Kissingcoupleblues_SpeakTrespassWarning_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_root_run_fc = { M06_M06_Kissingcoupleblues_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_enter_fc = { M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_destroy_fc = { M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_fc = { M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run, sizeof(M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_Frame), SC_LOCALS_SIZE(M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M06_M06_Kissingcoupleblues_root = { &M06_M06_Kissingcoupleblues_root_run_fc, &M06_M06_Kissingcoupleblues_root_enter_fc, 0, 0, M06_M06_Kissingcoupleblues_functions, 1, 6, &Alllevels_Kissingcouple_root, 0 };
const STATECONTROLLER M06_M06_Kissingcoupleblues_KissingState = { &M06_M06_Kissingcoupleblues_KissingState_run_fc, 0, 0, 0, M06_M06_Kissingcoupleblues_functions, 2, 6, &M06_M06_Kissingcoupleblues_root, 0 };
const STATECONTROLLER M06_M06_Kissingcoupleblues_WalkToPartyState = { &M06_M06_Kissingcoupleblues_WalkToPartyState_run_fc, &M06_M06_Kissingcoupleblues_WalkToPartyState_enter_fc, 0, 0, M06_M06_Kissingcoupleblues_functions, 2, 6, &M06_M06_Kissingcoupleblues_root, 0 };
const STATECONTROLLER M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState = { &M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_fc, &M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_enter_fc, &M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_destroy_fc, 0, M06_M06_Kissingcoupleblues_functions, 2, 6, &M06_M06_Kissingcoupleblues_root, 0 };
static const SCRIPTIMPORT M06_M06_Kissingcoupleblues_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Kissingcoupleblues_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Kissingcoupleblues = {
    "M06_M06_Kissingcoupleblues",
    sizeof(M06_M06_Kissingcoupleblues_Variables),
    sizeof(Alllevels_Kissingcouple_StateVariables),
    &M06_M06_Kissingcoupleblues_root,
    &__ob_script_Alllevels_Kissingcouple,
    M06_M06_Kissingcoupleblues_virtual_states,
    M06_M06_Kissingcoupleblues_ProcessMessage,
    M06_M06_Kissingcoupleblues_Initialize,
    M06_M06_Kissingcoupleblues_statics,
    M06_M06_Kissingcoupleblues_Imports,
    M06_M06_Kissingcoupleblues_StaticImports,
    M06_M06_Kissingcoupleblues_UnpackResources,
    M06_M06_Kissingcoupleblues_UnpackStaticResources,
    M06_M06_Kissingcoupleblues_properties
};

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M06_M06_Kissingcoupleblues_KissingState_run_Children;

f32 M06_M06_Kissingcoupleblues_KissingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Kissingcoupleblues_KissingState_run_Frame *frame;
    volatile M06_M06_Kissingcoupleblues_KissingState_run_Frame *vframe;
    LocalVarEntry *child;
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Kissingcoupleblues_KissingState_run_Frame *)pFrame;
    vframe = (volatile M06_M06_Kissingcoupleblues_KissingState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Kissingcoupleblues_KissingState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Kissingcoupleblues_KissingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1.0f;
    case 2:
    case 3:
    case 4:
    case 7:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->partner2;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        frame->turnFlags = (vframe->turnFlags & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M06_M06_Kissingcoupleblues_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Kissingcouple_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Kissingcouple_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Kissingcouple_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->returnState2 = &M06_M06_Kissingcoupleblues_WalkToPartyState;
        pScriptVariables->spottedHitman = 0;
        pScriptVariables->flag2B8_0 = 0;
        pScriptVariables->hitmanInsideArea = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Kissingcoupleblues_WalkToPartyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Kissingcoupleblues_WalkToPartyState;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Kissingcoupleblues_WalkToPartyState_run(ScriptState *pSS) {
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    enum { ChildFrameSize = sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M06_M06_Kissingcoupleblues_Variables *variables = pSS->m_pScriptVariables;
    volatile M06_M06_Kissingcoupleblues_WalkToPartyState_run_Frame *walk = (volatile M06_M06_Kissingcoupleblues_WalkToPartyState_run_Frame *)pFrame;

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
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->firstDestination;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        walk->firstResult = arguments->result;
        arguments->target = variables->secondDestination;
        arguments->callback = NULL;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 3:
        walk->secondResult = ((InteractionArguments *)pFrame->m_pNextVariables)->result;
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

void M06_M06_Kissingcoupleblues_Imports(ScriptState *pSS) {
    u8 importedValue;
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Kissingcouple_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef2C8, sizeof(pScriptVariables->importedRef2C8));
    SF.Input(&pScriptVariables->importedRef2C4, sizeof(pScriptVariables->importedRef2C4));
    SF.Input(&pScriptVariables->firstDestination, sizeof(pScriptVariables->firstDestination));
    SF.Input(&pScriptVariables->secondDestination, sizeof(pScriptVariables->secondDestination));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->rejectsHitman = importedValue;
}

void M06_M06_Kissingcoupleblues_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInsideArea = 1;
}

void M06_M06_Kissingcoupleblues_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanInsideArea = 0;
}

void M06_M06_Kissingcoupleblues_on_evkissgo(ScriptState *pSS, ZMSG msg, void *pData) {

    ((M06_M06_Kissingcoupleblues_Variables *)pSS->m_pScriptVariables)->idleState = &M06_M06_Kissingcoupleblues_WalkToPartyState;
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

void M06_M06_Kissingcoupleblues_on_evkissinterrupt(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    ScriptState *alien;
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    alien = SF.GetAlienScriptState(pScriptVariables->partnerScript);
    if (alien == NULL) {
        SF.Sleep(-2.0f);
        return;
    }
    if (((Alllevels_Kissingcouple_Variables *)alien->m_pScriptVariables)->kissingCoupleFlags & 2) {
        SF.SendScriptCommand(pScriptVariables->partner2, MSG_evkissinterrupt, NULL, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Kissingcoupleblues_WalkToPartyState;
        __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M06_M06_Kissingcoupleblues_on_evm06gotoparty(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M06_M06_Kissingcoupleblues_WalkToPartyState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M06_M06_Kissingcoupleblues_on_lightswitchchanged(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M06_M06_Kissingcoupleblues_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const M06_M06_Kissingcoupleblues_Variables *variables = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_HitmanVisible && variables->hitmanInsideArea && !variables->spottedHitman && variables->rejectsHitman) {
        transition->target = &M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState;
        __ob_rt_call_state(pSS, &transition->header, 10, &__ob_rt_change_state);
    } else {
        while (pSS->m_pMessageHandler != NULL) {
            const SCRIPTCREATOR *creator = pSS->m_pMessageHandler;
            pSS->m_pMessageHandler = creator->m_pParentCreator;
            if (creator->ProcessMessage != NULL) {
                creator->ProcessMessage(pSS, msg, pData);
                break;
            }
        }
    }
    SF.Free(transition);
}

f32 M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 line;
    } RejectionFrame;
    typedef char check_rejection_frame[(sizeof(void *) != 4 || sizeof(RejectionFrame) == 0x18) ? 1 : -1];
    enum { FirstLeaderLine = 1 << 0,
        RejectsHitman = 1 << 3 };
    LocalVarEntry *pFrame;
    M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget_Frame *frame;
    LocalVarEntry *arguments;
    M06_M06_Kissingcoupleblues_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Kissingcoupleblues_BeforeSpeakingToTarget_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        arguments = SF.Alloc(sizeof(RejectionFrame));
        pFrame->m_pNextVariables = arguments;
        if (arguments == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(RejectionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->coupleFlags & RejectsHitman) {
            if (variables->coupleFlags & FirstLeaderLine) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/LeaderGuardRejectsHM/M06_LGRHM_01Guard");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/LeaderGuardRejectsHM/M06_LGRHM_02Guard");
            }
        } else {
            ((Alllevels_Civilian_SpeakTrespassWarning_Frame *)pFrame->m_pNextVariables)->warning = frame->warningLevel;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_SpeakTrespassWarning_fc);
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

f32 M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M06_M06_Kissingcoupleblues_AdjustSoundPerceptionLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

void M06_M06_Kissingcoupleblues_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M06_M06_Kissingcoupleblues_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_lightswitchchanged:
        M06_M06_Kissingcoupleblues_on_lightswitchchanged(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M06_M06_Kissingcoupleblues_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_evkissgo:
        M06_M06_Kissingcoupleblues_on_evkissgo(pSS, msg, pData);
        return;
    case MSG_evm06gotoparty:
        M06_M06_Kissingcoupleblues_on_evm06gotoparty(pSS, msg, pData);
        return;
    case MSG_evkissinterrupt:
        M06_M06_Kissingcoupleblues_on_evkissinterrupt(pSS, msg, pData);
        return;
    case MSG_perception:
        M06_M06_Kissingcoupleblues_on_perception(pSS, msg, pData);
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

f32 M06_M06_Kissingcoupleblues_SpeakTrespassWarning(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 line;
    } RejectionFrame;
    typedef char check_rejection_frame[(sizeof(void *) != 4 || sizeof(RejectionFrame) == 0x18) ? 1 : -1];
    enum { RejectsHitman = 1 << 3 };
    LocalVarEntry *pFrame;
    M06_M06_Kissingcoupleblues_SpeakTrespassWarning_Frame *frame;
    LocalVarEntry *arguments;
    M06_M06_Kissingcoupleblues_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Kissingcoupleblues_SpeakTrespassWarning_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        arguments = SF.Alloc(sizeof(RejectionFrame));
        pFrame->m_pNextVariables = arguments;
        if (arguments == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(RejectionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->coupleFlags & RejectsHitman) {
            switch (frame->warning) {
            case 1:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/LeaderGuardRejectsHM/M06_LGRHM_02Guard");
                break;
            case 0:
            default:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M06/Oneliners/LeaderGuardRejectsHM/M06_LGRHM_01Guard");
                break;
            }
        } else {
            ((Alllevels_Civilian_SpeakTrespassWarning_Frame *)pFrame->m_pNextVariables)->warning = frame->warning;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_SpeakTrespassWarning_fc);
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

f32 M06_M06_Kissingcoupleblues_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Kissingcoupleblues_root_enter_fc);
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

void M06_M06_Kissingcoupleblues_StaticImports(ScriptState *pSS) {
}

void M06_M06_Kissingcoupleblues_Initialize(void) {
}

f32 M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Kissingcoupleblues_WalkToPartyState;
        pScriptVariables->spottedHitman = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Kissingcoupleblues_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->spottedHitman = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit27;
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_Children;

f32 M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 hitmanTrespassing : 1;
        u8 turnedToHitman : 1;
        u8 stillTrespassing : 1;
        u8 : 5;
        s32 approachResult;
    } ReactionFrame;
    typedef struct {
        LocalVarEntry header;
        u8 trespassing : 1;
        u8 : 7;
    } TrespassResult;
    typedef struct {
        LocalVarEntry header;
        REF source;
        ePerceptionInfo info;
        eInterestlevel level;
        ePerceptionType type;
    } PerceptionArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 distance;
        REF target;
        sptr mode;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 waitForTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        anim clip;
    } UpperBodyArguments;
    typedef char check_reaction_frames[(sizeof(void *) != 4 || (sizeof(ReactionFrame) == 0x1C && sizeof(PerceptionArguments) == 0x24 && sizeof(ApproachArguments) == 0x24 && sizeof(TurnArguments) == 0x20 && sizeof(UpperBodyArguments) == 0x18)) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M06_M06_Kissingcoupleblues_ConfrontTrespassingHitmanState_run_Children),
        StandPlaybackMode = 5 };
    LocalVarEntry *pFrame;
    ReactionFrame *frame;
    volatile ReactionFrame *reaction;
    M06_M06_Kissingcoupleblues_Variables *variables;
    LocalVarEntry *allocated;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (ReactionFrame *)pFrame;
    reaction = (volatile ReactionFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        variables->armedResponse = 1;
        variables->civilianPerception = 0;
        SF.SendScriptCommand(variables->partner2, MSG_evm06gotoparty, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_HasLastVisualKindBit27_fc);
        return SC_CONTINUE;
    case 3:
        child = pFrame->m_pNextVariables;
        reaction->hitmanTrespassing = ((TrespassResult *)child)->trespassing;
        if (reaction->hitmanTrespassing) {
            volatile PerceptionArguments *perception = (volatile PerceptionArguments *)child;
            perception->type = ePerceptionType_HitmanTrespasing;
            perception->level = eInterestlevel_Suspicious;
            perception->source = Alllevels_Perceptionconverter_savedHitman;
            perception->info = ePerceptionInfo_NONE;
            __ob_rt_call(pSS, pFrame, 4, &SendPerception_fc);
            return SC_CONTINUE;
        }
    case 4: {
        volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = Alllevels_Perceptionconverter_savedHitman;
        approach->distance = -200.0f;
        approach->mode = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_FollowObjectWalking_fc);
        return SC_CONTINUE;
    }
    case 5:
        frame->approachResult = ((ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->waitForTurn = 1;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 6:
        reaction->turnedToHitman = ((TurnArguments *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_HasLastVisualKindBit27_fc);
        return SC_CONTINUE;
    case 7:
        child = pFrame->m_pNextVariables;
        reaction->stillTrespassing = ((TrespassResult *)child)->trespassing;
        if (!reaction->stillTrespassing) {
            volatile PlaybackArguments *playback = (volatile PlaybackArguments *)child;
            playback->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            playback->mode = StandPlaybackMode;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        case 8:
            ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_ScratchHead;
            ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->mirror = 0;
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 9:
            ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->clip = Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
            ((volatile UpperBodyArguments *)pFrame->m_pNextVariables)->mirror = 0;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
            return SC_CONTINUE;
        case 10:
            variables->rejectsHitman = 0;
            if (variables->idleState != NULL) {
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
                __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 11:
        if (variables->idleState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
            __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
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

void M06_M06_Kissingcoupleblues_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Kissingcoupleblues_UnpackStaticResources(ScriptState *pSS) {
}
