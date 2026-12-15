#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

#define M06_M06_POLITICIAN_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 politicianFlags; \
        struct { \
            u8 insideHotel : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 eventDeadline; \
    REF spotListener; \
    REF lastSpotListener; \
    REF spot1Area; \
    REF spot10Area; \
    REF spot2Area; \
    REF spot3Area; \
    REF raymond; \
    REF cameraAnchor; \
    u16 clip; \
    anim floatClip; \
    u16 speechAnim; \
    u8 unknown2BE[2];

typedef struct {
    M06_M06_POLITICIAN_VARIABLES
} M06_M06_Politician_Variables;
typedef char check_m06_m06_politician_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Politician_Variables) == 0x2c0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 m_rThis;
} M06_M06_Politician_DeathState_enter_Frame;
typedef char check_m06_m06_politician_deathstate_enter_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Politician_DeathState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M06_M06_Politician_LookAroundState_run_Frame;
typedef char check_m06_m06_politician_lookaroundstate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Politician_LookAroundState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M06_M06_Politician_BigSpeechFirstLineState_run_Frame;
typedef char check_m06_m06_politician_bigspeechfirstlinestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Politician_BigSpeechFirstLineState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M06_M06_Politician_BigSpeechSecondLineState_run_Frame;
typedef char check_m06_m06_politician_bigspeechsecondlinestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Politician_BigSpeechSecondLineState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
} M06_M06_Politician_BigSpeechThirdLineState_run_Frame;
typedef char check_m06_m06_politician_bigspeechthirdlinestate_run_frame[(sizeof(void *) != 4 || sizeof(M06_M06_Politician_BigSpeechThirdLineState_run_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Basefunc_OnKnockedUnconscious_fc;
extern const STATECONTROLLER Alllevels_Basefunc_WaitForPushEndState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetPathFollowerWaypointList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegment_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayIdleAnimationRangePf_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern u32 Alllevels_Basefunc_savedDamageAnesthetic;
extern anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;

const FUNCTIONCONTROLLER M06_M06_Politician_DeathState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_DeathState_run_fc;
const STATECONTROLLER M06_M06_Politician_DeathState;
const FUNCTIONCONTROLLER M06_M06_Politician_root_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_FloatState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_LookAroundState_run_fc;
const STATECONTROLLER M06_M06_Politician_LookAroundState;
const FUNCTIONCONTROLLER M06_M06_Politician_FloatState_run_fc;
const STATECONTROLLER M06_M06_Politician_FloatState;
const FUNCTIONCONTROLLER M06_M06_Politician_WaitForSpeechState_run_fc;
const STATECONTROLLER M06_M06_Politician_WaitForSpeechState;
const FUNCTIONCONTROLLER M06_M06_Politician_root_run_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_RunToPosition_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_RunToLocation_fc;
const STATECONTROLLER M06_M06_Politician_root;
const STATECONTROLLER M06_M06_Politician_BigSpeechState;
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechFirstLineState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechFirstLineState_run_fc;
const STATECONTROLLER M06_M06_Politician_BigSpeechFirstLineState;
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechSecondLineState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechSecondLineState_run_fc;
const STATECONTROLLER M06_M06_Politician_BigSpeechSecondLineState;
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechThirdLineState_enter_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechThirdLineState_run_fc;
const STATECONTROLLER M06_M06_Politician_BigSpeechThirdLineState;
const FUNCTIONCONTROLLER M06_M06_Politician_WalkToPosition_fc;
const FUNCTIONCONTROLLER M06_M06_Politician_WalkToLocation_fc;
f32 M06_M06_Politician_DeathState_enter(ScriptState *pSS);
void M06_M06_Politician_DeathState_on_other(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Politician_DeathState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Politician_DeathState_run(ScriptState *pSS);
f32 M06_M06_Politician_root_enter(ScriptState *pSS);
f32 M06_M06_Politician_FloatState_enter(ScriptState *pSS);
f32 M06_M06_Politician_LookAroundState_run(ScriptState *pSS);
f32 M06_M06_Politician_FloatState_run(ScriptState *pSS);
void M06_M06_Politician_Imports(ScriptState *pSS);
void M06_M06_Politician_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Politician_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Politician_on_m06_die(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Politician_on_m06_hotelinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M06_M06_Politician_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M06_M06_Politician_WaitForSpeechState_run(ScriptState *pSS);
f32 M06_M06_Politician_root_run(ScriptState *pSS);
f32 M06_M06_Politician_RunToPosition(ScriptState *pSS);
f32 M06_M06_Politician_RunToLocation(ScriptState *pSS);
void M06_M06_Politician_StaticImports(ScriptState *pSS);
void M06_M06_Politician_Initialize(void);
f32 M06_M06_Politician_BigSpeechFirstLineState_enter(ScriptState *pSS);
f32 M06_M06_Politician_BigSpeechFirstLineState_run(ScriptState *pSS);
f32 M06_M06_Politician_BigSpeechSecondLineState_enter(ScriptState *pSS);
f32 M06_M06_Politician_BigSpeechSecondLineState_run(ScriptState *pSS);
f32 M06_M06_Politician_BigSpeechThirdLineState_enter(ScriptState *pSS);
f32 M06_M06_Politician_BigSpeechThirdLineState_run(ScriptState *pSS);
void M06_M06_Politician_UnpackResources(ScriptState *pSS);
void M06_M06_Politician_UnpackStaticResources(ScriptState *pSS);
f32 M06_M06_Politician_WalkToPosition(ScriptState *pSS);
f32 M06_M06_Politician_WalkToLocation(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M06_M06_Politician_functions[] = {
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
    &M06_M06_Politician_WalkToLocation_fc,
    &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc,
    &Alllevels_Basefunc_F22_fc,
    &M06_M06_Politician_WalkToPosition_fc,
    &Alllevels_Basefunc_FollowObjectWalking_fc,
    &Alllevels_Basefunc_WalkToOffsetFromObject_fc,
    &M06_M06_Politician_RunToLocation_fc,
    &Alllevels_Basefunc_FollowObjectRunning_fc,
    &M06_M06_Politician_RunToPosition_fc,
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
    VSlot_SetAlertLevel = 0,
    VSlot_ApplyDamage = 63,
    VSlot_HandleDeath = 67
};
static const STATECONTROLLER *const M06_M06_Politician_virtual_states[] = {
    &Alllevels_Basefunc_DragAmbientState,
    &Alllevels_Basefunc_WaitUntilDizzyState,
    &Alllevels_Human_UnconsciousState,
    &M06_M06_Politician_DeathState,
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
    &M06_M06_Politician_BigSpeechState,
};
enum {
    VState_UnconsciousState = 2,
    VState_DeathState = 3
};
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_RUNTOPOSITION_ARGUMENTS
} M06_M06_Politician_RunToPosition_Frame;
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_RUNTOLOCATION_ARGUMENTS
} M06_M06_Politician_RunToLocation_Frame;
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_WALKTOPOSITION_ARGUMENTS
} M06_M06_Politician_WalkToPosition_Frame;
typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_WALKTOLOCATION_ARGUMENTS
} M06_M06_Politician_WalkToLocation_Frame;
const FUNCTIONCONTROLLER M06_M06_Politician_DeathState_enter_fc = { M06_M06_Politician_DeathState_enter, sizeof(M06_M06_Politician_DeathState_enter_Frame), SC_LOCALS_SIZE(M06_M06_Politician_DeathState_enter_Frame, m_rThis), 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_DeathState_run_fc = { M06_M06_Politician_DeathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_root_enter_fc = { M06_M06_Politician_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_FloatState_enter_fc = { M06_M06_Politician_FloatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_LookAroundState_run_fc = { M06_M06_Politician_LookAroundState_run, sizeof(M06_M06_Politician_LookAroundState_run_Frame), SC_LOCALS_SIZE(M06_M06_Politician_LookAroundState_run_Frame, roll), 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_FloatState_run_fc = { M06_M06_Politician_FloatState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_WaitForSpeechState_run_fc = { M06_M06_Politician_WaitForSpeechState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_root_run_fc = { M06_M06_Politician_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_RunToPosition_fc = { M06_M06_Politician_RunToPosition, sizeof(M06_M06_Politician_RunToPosition_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_RunToLocation_fc = { M06_M06_Politician_RunToLocation, sizeof(M06_M06_Politician_RunToLocation_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechFirstLineState_enter_fc = { M06_M06_Politician_BigSpeechFirstLineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechFirstLineState_run_fc = { M06_M06_Politician_BigSpeechFirstLineState_run, sizeof(M06_M06_Politician_BigSpeechFirstLineState_run_Frame), SC_LOCALS_SIZE(M06_M06_Politician_BigSpeechFirstLineState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechSecondLineState_enter_fc = { M06_M06_Politician_BigSpeechSecondLineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechSecondLineState_run_fc = { M06_M06_Politician_BigSpeechSecondLineState_run, sizeof(M06_M06_Politician_BigSpeechSecondLineState_run_Frame), SC_LOCALS_SIZE(M06_M06_Politician_BigSpeechSecondLineState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechThirdLineState_enter_fc = { M06_M06_Politician_BigSpeechThirdLineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_BigSpeechThirdLineState_run_fc = { M06_M06_Politician_BigSpeechThirdLineState_run, sizeof(M06_M06_Politician_BigSpeechThirdLineState_run_Frame), SC_LOCALS_SIZE(M06_M06_Politician_BigSpeechThirdLineState_run_Frame, speechResult), 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_WalkToPosition_fc = { M06_M06_Politician_WalkToPosition, sizeof(M06_M06_Politician_WalkToPosition_Frame), 0, 0 };
const FUNCTIONCONTROLLER M06_M06_Politician_WalkToLocation_fc = { M06_M06_Politician_WalkToLocation, sizeof(M06_M06_Politician_WalkToLocation_Frame), 0, 0 };
const STATECONTROLLER M06_M06_Politician_root = { &M06_M06_Politician_root_run_fc, &M06_M06_Politician_root_enter_fc, 0, 0, M06_M06_Politician_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M06_M06_Politician_DeathState = { &M06_M06_Politician_DeathState_run_fc, &M06_M06_Politician_DeathState_enter_fc, 0, M06_M06_Politician_DeathState_messages, M06_M06_Politician_functions, 2, 5, &M06_M06_Politician_root, 0 };
const STATECONTROLLER M06_M06_Politician_LookAroundState = { &M06_M06_Politician_LookAroundState_run_fc, 0, 0, 0, M06_M06_Politician_functions, 3, 5, &M06_M06_Politician_FloatState, 0 };
const STATECONTROLLER M06_M06_Politician_FloatState = { &M06_M06_Politician_FloatState_run_fc, &M06_M06_Politician_FloatState_enter_fc, 0, 0, M06_M06_Politician_functions, 2, 5, &M06_M06_Politician_root, 0 };
const STATECONTROLLER M06_M06_Politician_WaitForSpeechState = { &M06_M06_Politician_WaitForSpeechState_run_fc, 0, 0, 0, M06_M06_Politician_functions, 2, 5, &M06_M06_Politician_root, 0 };
const STATECONTROLLER M06_M06_Politician_BigSpeechState = { &SuspendState_run_fc, 0, 0, 0, M06_M06_Politician_functions, 2, 5, &M06_M06_Politician_root, 0 };
const STATECONTROLLER M06_M06_Politician_BigSpeechFirstLineState = { &M06_M06_Politician_BigSpeechFirstLineState_run_fc, &M06_M06_Politician_BigSpeechFirstLineState_enter_fc, 0, 0, M06_M06_Politician_functions, 3, 5, &M06_M06_Politician_BigSpeechState, 0 };
const STATECONTROLLER M06_M06_Politician_BigSpeechSecondLineState = { &M06_M06_Politician_BigSpeechSecondLineState_run_fc, &M06_M06_Politician_BigSpeechSecondLineState_enter_fc, 0, 0, M06_M06_Politician_functions, 3, 5, &M06_M06_Politician_BigSpeechState, 0 };
const STATECONTROLLER M06_M06_Politician_BigSpeechThirdLineState = { &M06_M06_Politician_BigSpeechThirdLineState_run_fc, &M06_M06_Politician_BigSpeechThirdLineState_enter_fc, 0, 0, M06_M06_Politician_functions, 3, 5, &M06_M06_Politician_BigSpeechState, 0 };
static const SCRIPTIMPORT M06_M06_Politician_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M06_M06_Politician_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M06_M06_Politician = {
    "M06_M06_Politician",
    sizeof(M06_M06_Politician_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M06_M06_Politician_root,
    &__ob_script_Alllevels_Civilian,
    M06_M06_Politician_virtual_states,
    M06_M06_Politician_ProcessMessage,
    M06_M06_Politician_Initialize,
    M06_M06_Politician_statics,
    M06_M06_Politician_Imports,
    M06_M06_Politician_StaticImports,
    M06_M06_Politician_UnpackResources,
    M06_M06_Politician_UnpackStaticResources,
    M06_M06_Politician_properties
};

f32 M06_M06_Politician_DeathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Politician_DeathState_enter_Frame *frame;
    const volatile M06_M06_Politician_DeathState_enter_Frame *vframe;
    LocalVarEntry *child;
    u16 frameSize = sizeof(LocalVarEntry);
    u32 inputSize;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Politician_DeathState_enter_Frame *)pFrame;
    vframe = (const volatile M06_M06_Politician_DeathState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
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
        ScriptImports.Zhm3Actor__Die(pSS->m_rThis);
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Neutral;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StopMovement_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->isRagdollWaiting = 0;
        frame->m_rThis = pSS->m_rThis;
        ScriptImports.Zhm3Actor__Setdisableragdollforshots(vframe->m_rThis, 1);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M06_M06_Politician_DeathState_on_other(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M06_M06_Politician_DeathState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled = 1;

    M06_M06_Politician_DeathState_on_other(pSS, msg, pData);
    bHandled = 0;
}

f32 M06_M06_Politician_DeathState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    u16 frameSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
    u16 inputSize;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_HandleDeath)->m_lInputSize;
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
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_HandleDeath);
        __ob_rt_call(pSS, pFrame, 2, virtualFunction);
        return SC_CONTINUE;
    case 2:
        next = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        pSS->m_Flags |= SC_NO_MESSAGES;
        next->clip = pScriptVariables->clip;
        next->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return SC_SUSPEND;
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

f32 M06_M06_Politician_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M06_M06_Politician_Variables *pScriptVariables;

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
        pScriptVariables->speechAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Speech");
        pScriptVariables->floatClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Float");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Die/Die_OnSpot");
        pScriptVariables->insideHotel = 0;
        pScriptVariables->upperBodyLocked = 1;
        pScriptVariables->idleState = &M06_M06_Politician_WaitForSpeechState;
        pScriptVariables->clip = anim;
        ScriptImports.Audio__Setvolume(pSS->m_rThis, 100.0f);
        pScriptVariables->ignoreDamageChance = 0;
        pScriptVariables->eventDeadline = (f32)(ScriptImports.Engine__Gettime() + 480.0f);
        ScriptImports.Zhm3Actor__Disableragdollanddieanim(pSS->m_rThis);
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M06_M06_Politician_FloatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_startfloats, NULL, pSS->m_rThis);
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
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    LocalVarEntry header;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M06_M06_Politician_LookAroundState_run_Children;

f32 M06_M06_Politician_LookAroundState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        f32 roll;
    } IdleFrame;
    typedef struct {
        LocalVarEntry header;
        u8 options;
        anim clip;
    } UpperBodyArguments;
    typedef char check_idle_frame[sizeof(void *) != 4 || sizeof(IdleFrame) == 0x18 ? 1 : -1];
    enum { ChildFrameSize = sizeof(M06_M06_Politician_LookAroundState_run_Children),
        MirrorUpperBody = 1,
        FloatPlaybackMode = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M06_M06_Politician_LookAroundState_run_Frame *frame = (volatile M06_M06_Politician_LookAroundState_run_Frame *)pFrame;
    M06_M06_Politician_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;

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
        ((IdleFrame *)pFrame)->roll = ScriptImports.Engine__Random();
        if (frame->roll < 0.66f) {
            if (frame->roll < 0.33f) {
                ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
                return SC_CONTINUE;
            } else {
                {
                    volatile UpperBodyArguments *args = (volatile UpperBodyArguments *)pFrame->m_pNextVariables;
                    args->clip = Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
                    args->options &= ~MirrorUpperBody;
                }
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
                return SC_CONTINUE;
            case 3:
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
                return SC_CONTINUE;
            case 4:;
            }
        } else {
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = variables->floatClip;
                args->playbackMode = FloatPlaybackMode;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 5:;
        }
    case 2:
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
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Politician_FloatState_run_Children;

f32 M06_M06_Politician_FloatState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M06_M06_Politician_FloatState_run_Children),
        CameraPriority = 1,
        PlayOnce = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M06_M06_Politician_Variables *politician = pSS->m_pScriptVariables;
    LocalVarEntry *allocated;
    const STATECONTROLLER *nextState;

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
    case 1: {
        volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *camera;
        ScriptImports.Hm3Gui__Displaypipinfo("/M06/Info/PoliticianStartsMoving");
        camera = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables;
        camera->subject = pSS->m_rThis;
        camera->lookAt = politician->cameraAnchor;
        camera->priority = CameraPriority;
        camera->duration = 5.0f;
        camera->position = eEventCameraPosition_DefaultPosition;
        __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = politician->floatClip;
        args->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 4:
        nextState = &M06_M06_Politician_LookAroundState;
        politician->idleState = nextState;
        if (nextState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

void M06_M06_Politician_Imports(ScriptState *pSS) {
    M06_M06_Politician_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->raymond, sizeof(pScriptVariables->raymond));
    SF.Input(&pScriptVariables->lastSpotListener, sizeof(pScriptVariables->lastSpotListener));
    SF.Input(&pScriptVariables->spotListener, sizeof(pScriptVariables->spotListener));
    SF.Input(&pScriptVariables->spot2Area, sizeof(pScriptVariables->spot2Area));
    SF.Input(&pScriptVariables->spot3Area, sizeof(pScriptVariables->spot3Area));
    SF.Input(&pScriptVariables->spot1Area, sizeof(pScriptVariables->spot1Area));
    SF.Input(&pScriptVariables->spot10Area, sizeof(pScriptVariables->spot10Area));
    SF.Input(&pScriptVariables->cameraAnchor, sizeof(pScriptVariables->cameraAnchor));
}

void M06_M06_Politician_on_actordamage(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptActorDamage *payload = pData;
    u32 lSize;
    LocalVarEntry *stateFrame;
    u32 inputSize;
    M06_M06_Politician_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_ApplyDamage)->m_lInputSize;
    lSize = sizeof(ScriptStateTransitionFrame);
    if (lSize < inputSize) {
        lSize = inputSize;
    }
    stateFrame = SF.Alloc(lSize);
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->ihitlink != 1) {
        if (payload->rowner == pScriptVariables->raymond) {
            goto apply_damage_override;
        }
    } else {
apply_damage_override:
        payload->idamage = 0x3E8;
    }
    if (payload->idamagetype == Alllevels_Basefunc_savedDamageAnesthetic) {
        ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_UnconsciousState);
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    {
        volatile Alllevels_Basefunc_ApplyDamage_Frame *vargs = (volatile Alllevels_Basefunc_ApplyDamage_Frame *)stateFrame;
        vargs->attacker = payload->rowner;
        vargs->damage = payload->idamage;
        vargs->damageType = payload->idamagetype;
        vargs->hitClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, *(const char **)&payload->shitanim);
    }
    {
        volatile Alllevels_Basefunc_ApplyDamage_Frame *vargs = (volatile Alllevels_Basefunc_ApplyDamage_Frame *)stateFrame;
        vargs->weapon = payload->rweapon;
        vargs->playbackMode = payload->ianimmode;
        vargs->reaction = 0;
    }
    __ob_rt_call(pSS, stateFrame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_ApplyDamage));
    SF.Free(stateFrame);
}

void M06_M06_Politician_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        s32 spot;
    } PoliticianAtMessage;
    const M06_M06_Politician_Variables *variables = pSS->m_pScriptVariables;
    const REF *area = pData;

    if (*area == variables->spot2Area) {
        PoliticianAtMessage toRaymond;
        PoliticianAtMessage toListener;
        toRaymond.spot = 2;
        SF.SendScriptCommand(variables->raymond, MSG_m06_politicianat, &toRaymond, pSS->m_rThis);
        toListener.spot = 2;
        SF.SendScriptCommand(variables->spotListener, MSG_m06_politicianat, &toListener, pSS->m_rThis);
    } else if (*area == variables->spot3Area) {
        PoliticianAtMessage toRaymond;
        PoliticianAtMessage toListener;
        toRaymond.spot = 3;
        SF.SendScriptCommand(variables->raymond, MSG_m06_politicianat, &toRaymond, pSS->m_rThis);
        toListener.spot = 3;
        SF.SendScriptCommand(variables->spotListener, MSG_m06_politicianat, &toListener, pSS->m_rThis);
    } else if (*area == variables->spot1Area) {
        PoliticianAtMessage toRaymond;
        PoliticianAtMessage toListener;
        toRaymond.spot = 1;
        SF.SendScriptCommand(variables->raymond, MSG_m06_politicianat, &toRaymond, pSS->m_rThis);
        toListener.spot = 1;
        SF.SendScriptCommand(variables->spotListener, MSG_m06_politicianat, &toListener, pSS->m_rThis);
    } else if (*area == variables->spot10Area) {
        PoliticianAtMessage toListener;
        PoliticianAtMessage toLevelControl;
        toListener.spot = 10;
        SF.SendScriptCommand(variables->lastSpotListener, MSG_m06_politicianat, &toListener, pSS->m_rThis);
        toLevelControl.spot = 10;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m06_politicianat, &toLevelControl, pSS->m_rThis);
    }
}

void M06_M06_Politician_on_m06_die(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = SC_VIRTUAL_STATE(pSS, VState_DeathState);
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M06_M06_Politician_on_m06_hotelinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M06_M06_Politician_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideHotel = 1;
}

void M06_M06_Politician_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M06_M06_Politician_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m06_die:
        M06_M06_Politician_on_m06_die(pSS, msg, pData);
        return;
    case MSG_m06_hotelinsideenter:
        M06_M06_Politician_on_m06_hotelinsideenter(pSS, msg, pData);
        return;
    case MSG_actordamage:
        M06_M06_Politician_on_actordamage(pSS, msg, pData);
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
} M06_M06_Politician_WaitForSpeechState_run_Children;

f32 M06_M06_Politician_WaitForSpeechState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Politician_WaitForSpeechState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Politician_WaitForSpeechState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        if (pScriptVariables->politicianFlags & 1) {
            pScriptVariables->idleState = &M06_M06_Politician_BigSpeechFirstLineState;
            if (&M06_M06_Politician_BigSpeechFirstLineState != NULL) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M06_M06_Politician_BigSpeechFirstLineState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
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

f32 M06_M06_Politician_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M06_M06_Politician_root_enter_fc);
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

f32 M06_M06_Politician_RunToPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&((Alllevels_Basefunc_RunToPosition_Frame *)pFrame)->frameFlags = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Politician_RunToLocation(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&((Alllevels_Basefunc_RunToLocation_Frame *)pFrame)->resultWord = 1;
    }
    return __ob_rt_return(pSS);
}

void M06_M06_Politician_StaticImports(ScriptState *pSS) {
}

void M06_M06_Politician_Initialize(void) {
}

f32 M06_M06_Politician_BigSpeechFirstLineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Politician_BigSpeechSecondLineState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Politician_BigSpeechFirstLineState_run_Children;

f32 M06_M06_Politician_BigSpeechFirstLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Politician_BigSpeechFirstLineState_run_Frame *frame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    Alllevels_Human_PlayStandAnimationByTension_Frame *next2;
    LocalVarEntry *child;
    s32 resume2;
    const STATECONTROLLER *nextState;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Politician_BigSpeechFirstLineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Politician_BigSpeechFirstLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Politician_BigSpeechFirstLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = pScriptVariables->speechAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M06/Oneliners/PoliticianBigSpeech/M06_PBS_01Politician";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables;
        frame->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next2)->result;
        *(sptr *)&next2->duration = resume2;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        nextState = pScriptVariables->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M06_M06_Politician_BigSpeechSecondLineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Politician_BigSpeechThirdLineState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Politician_BigSpeechSecondLineState_run_Children;

f32 M06_M06_Politician_BigSpeechSecondLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Politician_BigSpeechSecondLineState_run_Frame *frame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    Alllevels_Human_PlayStandAnimationByTension_Frame *next2;
    LocalVarEntry *child;
    s32 resume2;
    const STATECONTROLLER *nextState;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Politician_BigSpeechSecondLineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Politician_BigSpeechSecondLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Politician_BigSpeechSecondLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = pScriptVariables->speechAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M06/Oneliners/PoliticianBigSpeech/M06_PBS_02Politician";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables;
        frame->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next2)->result;
        *(sptr *)&next2->duration = resume2;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        nextState = pScriptVariables->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

f32 M06_M06_Politician_BigSpeechThirdLineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M06_M06_Politician_FloatState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M06_M06_Politician_BigSpeechThirdLineState_run_Children;

f32 M06_M06_Politician_BigSpeechThirdLineState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M06_M06_Politician_BigSpeechThirdLineState_run_Frame *frame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    Alllevels_Human_PlayStandAnimationByTension_Frame *next2;
    LocalVarEntry *child;
    s32 resume2;
    const STATECONTROLLER *nextState;
    M06_M06_Politician_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M06_M06_Politician_BigSpeechThirdLineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M06_M06_Politician_BigSpeechThirdLineState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M06_M06_Politician_BigSpeechThirdLineState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = pScriptVariables->speechAnim;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M06/Oneliners/PoliticianBigSpeech/M06_PBS_03Politician";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        next2 = (Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables;
        frame->speechResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next2)->result;
        *(sptr *)&next2->duration = resume2;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        nextState = pScriptVariables->idleState;
        if (nextState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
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

void M06_M06_Politician_UnpackResources(ScriptState *pSS) {
}

void M06_M06_Politician_UnpackStaticResources(ScriptState *pSS) {
}

f32 M06_M06_Politician_WalkToPosition(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&((Alllevels_Basefunc_WalkToPosition_Frame *)pFrame)->frameFlags = 1;
    }
    return __ob_rt_return(pSS);
}

f32 M06_M06_Politician_WalkToLocation(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&((Alllevels_Basefunc_WalkToLocation_Frame *)pFrame)->frameFlags = 1;
    }
    return __ob_rt_return(pSS);
}
