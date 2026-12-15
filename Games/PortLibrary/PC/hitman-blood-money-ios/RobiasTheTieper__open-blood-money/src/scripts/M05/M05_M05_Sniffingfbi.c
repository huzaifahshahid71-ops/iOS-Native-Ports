#include "openblood/decompiled.h"
#include "M05_M05_Guard.h"
#include "payloads.h"
#include "Alllevels_Basefunc.h"

#define M05_M05_SNIFFINGFBI_VARIABLES \
    M05_M05_GUARD_VARIABLES \
    union { \
        u32 sniffFlags; \
        struct { \
            u8 pantiesRigged : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 waypointEvent; \
    REF searchPoint; \
    REF targetObject; \
    REF destinationPoint; \
    REF initialPoint; \
    REF importedRef314; \
    const char *firstSpeech; \
    const char *secondSpeech; \
    const char *strangeSpeechPath; \
    const char *interestSpeechPath; \
    anim dieOnSpotAnim; \
    anim headFrontSmallAnim; \
    anim uBLookLeftRightAnim; \
    anim inspectAnim; \
    anim standAnim; \
    u8 unknown332[2];

typedef struct {
    M05_M05_SNIFFINGFBI_VARIABLES
} M05_M05_Sniffingfbi_Variables;
typedef char check_m05_m05_sniffingfbi_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Sniffingfbi_Variables) == 0x334) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstInspection;
    s32 approach;
    s32 secondInspection;
} M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Frame;
typedef char check_m05_m05_sniffingfbi_investigatesearchpointstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Frame) == 0x20) ? 1 : -1];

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
    s32 firstSpeechResult;
    s32 secondSpeechResult;
    u8 unknown20[8];
} M05_M05_Sniffingfbi_InvestigateItemState_run_Frame;
typedef char check_m05_m05_sniffingfbi_investigateitemstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Sniffingfbi_InvestigateItemState_run_Frame) == 0x28) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_BeginInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SetAlertTarget_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_WarnAboutTrespassing_fc;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const STATECONTROLLER Alllevels_Civilian_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F175_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToStrangePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakSeeCorpse_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakSuspiciousHitmanBehavior_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakThreateningHitmanBehavior_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_PlayHandGesture_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
extern const STATECONTROLLER Alllevels_Civilian_IdleState;
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskHitmanState;
extern const STATECONTROLLER Alllevels_Guard_WalkToBodyToBagState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_FinishQuartersTask_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_DenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetupFriskOperation_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskSearchState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Guard_KeyholeReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RespondToTrespassingHitman_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PutAwaySecurityDevice_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Guard_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_MoveToWarnedActor_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_OnFriskWeaponWaitFailed_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PlayFriskOkAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StartFrisk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleFriskFailure_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_AfterFriskTurn_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskOk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ShouldDenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpProjectileWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskConfiscate_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWontStandStillWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StoreConfiscatedWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportCorpseVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToDroppedWeapon_fc;
extern const STATECONTROLLER Alllevels_Guard_StoreHeldWeaponState;
extern const STATECONTROLLER Alllevels_Guard_DeliverItemToStorageState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomFriendlyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetReactionLevels_fc;
extern const STATECONTROLLER Alllevels_Guard_NotorietyResponseState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleSurrenderWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SearchAroundCovers_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAngryMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomHappyMood_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_RegisterActor_fc;
extern const STATECONTROLLER M05_M05_Guard_WatchClownState;
extern const FUNCTIONCONTROLLER M05_M05_Guard_root_enter_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_HandleDeath_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_EnterIdle_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_ReactToSuspiciousPerception_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_ReactToThreateningPerception_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_SpeakAttackingPain_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_SpeakTrespassWarning_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_SpeakFriskStart_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER M05_M05_Guard_ReportDeadBody_fc;
extern const SCRIPTCREATOR __ob_script_M05_M05_Guard;
extern const STATECONTROLLER M05_M05_Guard_root;
void M05_M05_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateSearchPointState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateSearchPointState_run_fc;
const STATECONTROLLER M05_M05_Sniffingfbi_InvestigateSearchPointState;
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_root_run_fc;
const STATECONTROLLER M05_M05_Sniffingfbi_root;
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateItemState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateItemState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateItemState_run_fc;
const STATECONTROLLER M05_M05_Sniffingfbi_InvestigateItemState;
f32 M05_M05_Sniffingfbi_root_enter(ScriptState *pSS);
void M05_M05_Sniffingfbi_Imports(ScriptState *pSS);
f32 M05_M05_Sniffingfbi_InvestigateSearchPointState_enter(ScriptState *pSS);
f32 M05_M05_Sniffingfbi_InvestigateSearchPointState_run(ScriptState *pSS);
void M05_M05_Sniffingfbi_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Sniffingfbi_on_m05_pantiesrigged(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Sniffingfbi_on_m05_playteddysound(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Sniffingfbi_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Sniffingfbi_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Sniffingfbi_root_run(ScriptState *pSS);
void M05_M05_Sniffingfbi_StaticImports(ScriptState *pSS);
void M05_M05_Sniffingfbi_Initialize(void);
void M05_M05_Sniffingfbi_UnpackResources(ScriptState *pSS);
void M05_M05_Sniffingfbi_UnpackStaticResources(ScriptState *pSS);
f32 M05_M05_Sniffingfbi_InvestigateItemState_enter(ScriptState *pSS);
f32 M05_M05_Sniffingfbi_InvestigateItemState_destroy(ScriptState *pSS);
f32 M05_M05_Sniffingfbi_InvestigateItemState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Sniffingfbi_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M05_M05_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &M05_M05_Guard_ReactToSuspiciousPerception_fc,
    &M05_M05_Guard_ReactToThreateningPerception_fc,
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
    &Alllevels_Guard_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &M05_M05_Guard_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Guard_SetRandomMood_fc,
    &Alllevels_Guard_SetRandomFriendlyMood_fc,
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
    &Alllevels_Guard_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Guard_ReactToDroppedWeapon_fc,
    &Alllevels_Guard_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Guard_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &M05_M05_Guard_ReportDeadBody_fc,
    &Alllevels_Guard_ReportCorpseVisible_fc,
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
    &M05_M05_Guard_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Guard_ReactToPerceivedEvent_fc,
    &Alllevels_Guard_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Guard_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Guard_InvestigateDistractionSound_fc,
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Guard_SetReactionLevels_fc,
    &Alllevels_Guard_RespondToTrespassingHitman_fc,
    &Alllevels_Guard_FinishQuartersTask_fc,
    &Alllevels_Guard_StoreConfiscatedWeapon_fc,
    &Alllevels_Guard_SetupFriskOperation_fc,
    &Alllevels_Guard_SpeakFriskWontStandStillWarning_fc,
    &M05_M05_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &M05_M05_Guard_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &M05_M05_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &M05_M05_Guard_SpeakTrespassWarning_fc,
    &Alllevels_Guard_ShouldDenyAccess_fc,
    &Alllevels_Guard_AfterFriskTurn_fc,
    &Alllevels_Guard_PutAwaySecurityDevice_fc,
    &Alllevels_Guard_MoveToWarnedActor_fc,
    &Alllevels_Guard_StartFrisk_fc,
    &Alllevels_Guard_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
    &M05_M05_Guard_RegisterActor_fc,
};
static const STATECONTROLLER *const M05_M05_Sniffingfbi_virtual_states[] = {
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
    &Alllevels_Guard_KeyholeReactionState,
    &Alllevels_Civilian_RunToDisturbanceState,
    &Alllevels_Civilian_PerceptionReactionState,
    &Alllevels_Civilian_ThreatReactionState,
    &Alllevels_Guard_WalkToBodyToBagState,
    &Alllevels_Guard_DeliverItemToStorageState,
    &Alllevels_Guard_StoreHeldWeaponState,
    &Alllevels_Guard_WalkToSuitcasePlaceState,
    &Alllevels_Guard_NotorietyResponseState,
    &Alllevels_Guard_FriskSearchState,
    &Alllevels_Guard_FriskHitmanState,
    &M05_M05_Guard_WatchClownState,
    &M05_M05_Sniffingfbi_InvestigateSearchPointState,
};
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_root_enter_fc = { M05_M05_Sniffingfbi_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateSearchPointState_enter_fc = { M05_M05_Sniffingfbi_InvestigateSearchPointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateSearchPointState_run_fc = { M05_M05_Sniffingfbi_InvestigateSearchPointState_run, sizeof(M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Frame), SC_LOCALS_SIZE(M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Frame, firstInspection), 0 };
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_root_run_fc = { M05_M05_Sniffingfbi_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateItemState_enter_fc = { M05_M05_Sniffingfbi_InvestigateItemState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateItemState_destroy_fc = { M05_M05_Sniffingfbi_InvestigateItemState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Sniffingfbi_InvestigateItemState_run_fc = { M05_M05_Sniffingfbi_InvestigateItemState_run, sizeof(M05_M05_Sniffingfbi_InvestigateItemState_run_Frame), SC_LOCALS_SIZE(M05_M05_Sniffingfbi_InvestigateItemState_run_Frame, frameFlags), 0 };
static unsigned short M05_M05_Sniffingfbi_root_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, firstSpeech), SC_MEMBER_END(M05_M05_Sniffingfbi_Variables, interestSpeechPath), FIXUP_END };
const STATECONTROLLER M05_M05_Sniffingfbi_root = { &M05_M05_Sniffingfbi_root_run_fc, &M05_M05_Sniffingfbi_root_enter_fc, 0, 0, M05_M05_Sniffingfbi_functions, 1, 7, &M05_M05_Guard_root, M05_M05_Sniffingfbi_root_strings };
const STATECONTROLLER M05_M05_Sniffingfbi_InvestigateSearchPointState = { &M05_M05_Sniffingfbi_InvestigateSearchPointState_run_fc, &M05_M05_Sniffingfbi_InvestigateSearchPointState_enter_fc, 0, 0, M05_M05_Sniffingfbi_functions, 2, 7, &M05_M05_Sniffingfbi_root, 0 };
const STATECONTROLLER M05_M05_Sniffingfbi_InvestigateItemState = { &M05_M05_Sniffingfbi_InvestigateItemState_run_fc, &M05_M05_Sniffingfbi_InvestigateItemState_enter_fc, &M05_M05_Sniffingfbi_InvestigateItemState_destroy_fc, 0, M05_M05_Sniffingfbi_functions, 2, 7, &M05_M05_Sniffingfbi_root, 0 };
static const SCRIPTIMPORT M05_M05_Sniffingfbi_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Sniffingfbi_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Sniffingfbi = {
    "M05_M05_Sniffingfbi",
    sizeof(M05_M05_Sniffingfbi_Variables),
    sizeof(M05_M05_Guard_StateVariables),
    &M05_M05_Sniffingfbi_root,
    &__ob_script_M05_M05_Guard,
    M05_M05_Sniffingfbi_virtual_states,
    M05_M05_Sniffingfbi_ProcessMessage,
    M05_M05_Sniffingfbi_Initialize,
    M05_M05_Sniffingfbi_statics,
    M05_M05_Sniffingfbi_Imports,
    M05_M05_Sniffingfbi_StaticImports,
    M05_M05_Sniffingfbi_UnpackResources,
    M05_M05_Sniffingfbi_UnpackStaticResources,
    M05_M05_Sniffingfbi_properties
};

f32 M05_M05_Sniffingfbi_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Guard_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Guard_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->inspectAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sniff_Panties");
        pScriptVariables->uBLookLeftRightAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Movement/Ambient/UB_Look_Left_Right");
        pScriptVariables->headFrontSmallAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Hit/HeadFrontSmall");
        pScriptVariables->standAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Drunk/Stand");
        pScriptVariables->dieOnSpotAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Die/Die_OnSpot");
        pScriptVariables->pantiesRigged = 0;
        pScriptVariables->firstSpeech = "/M05/Oneliners/FBIAgentSniffingPanties/M05_FBIASP_01FBIIn";
        pScriptVariables->secondSpeech = "/M05/Oneliners/FBIAgentSniffingPanties/M05_FBIASP_02FBIIn";
        pScriptVariables->strangeSpeechPath = "/AllLevels/Oneliners/Generic/Guards/Audios/Strange/All_G_G_A_Strange_03G";
        pScriptVariables->interestSpeechPath = "/AllLevels/Oneliners/Generic/Guards/Audios/StandDowns/Interesting/All_G_G_A_SD_Interest_01G";
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Sniffingfbi_Imports(ScriptState *pSS) {
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M05_M05_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef314, sizeof(pScriptVariables->importedRef314));
    SF.Input(&pScriptVariables->targetObject, sizeof(pScriptVariables->targetObject));
    SF.Input(&pScriptVariables->destinationPoint, sizeof(pScriptVariables->destinationPoint));
    SF.Input(&pScriptVariables->initialPoint, sizeof(pScriptVariables->initialPoint));
    SF.Input(&pScriptVariables->searchPoint, sizeof(pScriptVariables->searchPoint));
}

f32 M05_M05_Sniffingfbi_InvestigateSearchPointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Sniffingfbi_InvestigateSearchPointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Children;

f32 M05_M05_Sniffingfbi_InvestigateSearchPointState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        SC_POINTER_SLOT(ScriptReference) target;
    } InspectArguments;
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef char check_approach_arguments[(sizeof(void *) != 4 || sizeof(ApproachArguments) == 0x24) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Sniffingfbi_Variables *variables = pSS->m_pScriptVariables;
    M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Frame *frame = (M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Sniffingfbi_InvestigateSearchPointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((InspectArguments *)pFrame->m_pNextVariables)->target = ((uptr)variables->strangeSpeechPath);
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2: {
        ApproachArguments *approach = (ApproachArguments *)pFrame->m_pNextVariables;

        frame->firstInspection = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)approach)->result;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)approach;
            vargs->waypoint = variables->searchPoint;
            vargs->followUp = NULL;
            vargs->faceWaypoint = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        InspectArguments *inspect = (InspectArguments *)pFrame->m_pNextVariables;

        inspect->target = ((uptr)variables->interestSpeechPath);
        frame->approach = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)inspect)->result;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    }
    case 4: {
        ScriptStateChangeArguments *change = (ScriptStateChangeArguments *)pFrame->m_pNextVariables;

        variables->idleState = &Alllevels_Basefunc_FollowPathState;
        change->target = &Alllevels_Basefunc_FollowPathState;
        frame->secondInspection = ((Alllevels_Human_PlaySpeechLine_Frame *)change)->result;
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

void M05_M05_Sniffingfbi_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Sniffingfbi_InvestigateSearchPointState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Sniffingfbi_on_m05_pantiesrigged(ScriptState *pSS, ZMSG msg, void *pData) {
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->pantiesRigged = 1;
}

void M05_M05_Sniffingfbi_on_m05_playteddysound(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (pScriptVariables->idleState == &Alllevels_Basefunc_FollowPathState)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Sniffingfbi_InvestigateSearchPointState;
        __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    }
    pScriptVariables->idleState = &M05_M05_Sniffingfbi_InvestigateItemState;
    SF.Free(stateFrame);
}

void M05_M05_Sniffingfbi_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    s32 event;
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    event = payload->event;
    pScriptVariables->waypointEvent = event;
    if (event == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Sniffingfbi_InvestigateItemState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Sniffingfbi_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M05_M05_Sniffingfbi_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m05_playteddysound:
        M05_M05_Sniffingfbi_on_m05_playteddysound(pSS, msg, pData);
        return;
    case MSG_m05_pantiesrigged:
        M05_M05_Sniffingfbi_on_m05_pantiesrigged(pSS, msg, pData);
        return;
    case MSG_waypointnotify:
        M05_M05_Sniffingfbi_on_waypointnotify(pSS, msg, pData);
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

f32 M05_M05_Sniffingfbi_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Sniffingfbi_root_enter_fc);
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

void M05_M05_Sniffingfbi_StaticImports(ScriptState *pSS) {
}

void M05_M05_Sniffingfbi_Initialize(void) {
}

void M05_M05_Sniffingfbi_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Sniffingfbi_UnpackStaticResources(ScriptState *pSS) {
}

f32 M05_M05_Sniffingfbi_InvestigateItemState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Sniffingfbi_InvestigateItemState;
    }
    return __ob_rt_return(pSS);
}

f32 M05_M05_Sniffingfbi_InvestigateItemState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 owner;
    M05_M05_Sniffingfbi_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->lookAtEnabled = 1;
        owner = ScriptImports.Item__Getowner(pScriptVariables->targetObject);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_SetAlertTarget_Frame Alllevels_Basefunc_SetAlertTarget;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    Alllevels_Basefunc_BeginInfectionCountdown_Frame Alllevels_Basefunc_BeginInfectionCountdown;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Sniffingfbi_InvestigateItemState_run_Children;

f32 M05_M05_Sniffingfbi_InvestigateItemState_run(ScriptState *pSS) {
    typedef struct {
        ScriptFlagWord baseFlags;
        u8 beforeReturnState[SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, idleState) - SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, lastVisualFlags)];
        const STATECONTROLLER *returnState;
        u8 beforePostureMode[SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, status) + 3 - SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, approachSource)];
        s8 postureMode;
        u8 beforeSniffFlags[SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, sniffFlags) - SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, secondsUntilDizzy)];
        u32 sniffFlags;
        u8 beforeTargetObject[SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, targetObject) - SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, waypointEvent)];
        REF targetObject;
        REF destinationPoint;
        REF initialPoint;
        u8 beforeSpeeches[SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, firstSpeech) - SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, importedRef314)];
        const char *firstSpeech;
        const char *secondSpeech;
        u8 beforeInspectAnim[SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, inspectAnim) - SC_MEMBER_OFFSET(M05_M05_Sniffingfbi_Variables, strangeSpeechPath)];
        anim inspectAnim;
    } SniffingFbiVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        volatile s8 inspectMidFrame;
        u8 pad16[2];
        s32 firstSpeechResult;
        volatile s32 secondSpeechResult;
        ScriptArgumentWord initialApproachResult;
        ScriptArgumentWord itemApproachResult;
    } SniffingFbiState2Frame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        uptr item;
    } PickupItemArguments;
    typedef struct {
        LocalVarEntry header;
        s32 eventKind;
        f32 radius;
        REF extraTarget;
        REF actor;
        s32 priority;
    } BroadcastAlertArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        sptr mode;
    } SingleIntArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } Function0xdf8Args;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } SetAlertTargetArgs;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 options;
        u8 pad15[3];
        REF item;
        REF destination;
    } PlaceItemArguments;
    typedef char check_sniffingfbi_state2_layout[(sizeof(void *) != 4 || (sizeof(SniffingFbiVariables) == 0x330 && sizeof(SniffingFbiState2Frame) == 0x28 && sizeof(ApproachArguments) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(PickupItemArguments) == 0x1C && sizeof(BroadcastAlertArguments) == 0x28 && sizeof(AnimPlayArguments) == 0x1C && sizeof(SpeechArguments) == 0x1C && sizeof(PlaceItemArguments) == 0x20)) ? 1 : -1];

    enum {
        CallFrameSize = sizeof(M05_M05_Sniffingfbi_InvestigateItemState_run_Children),
        FlagLaced = 0x1,
        InspectMidFrame = 81
    };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SniffingFbiVariables *vars = pSS->m_pScriptVariables;
    SniffingFbiState2Frame *frame = (SniffingFbiState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile ApproachArguments *args;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -40.0f);
        args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->initialPoint;
        args->callback = NULL;
        args->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        vars->returnState = &Alllevels_Basefunc_FollowPathState;
        frame->initialApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->targetObject;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->stepFlags.b1 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Scene__Getdistancebetweenobjects(vars->targetObject, vars->destinationPoint) > 50.0f) {
            volatile ApproachArguments *args;
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
            args->target = vars->targetObject;
            args->callback = NULL;
            args->runFollowUp = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
pickup_target:
        ((volatile PickupItemArguments *)pFrame->m_pNextVariables)->item = vars->targetObject;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        frame->itemApproachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        goto pickup_target;
    case 5:
        frame->stepFlags.b2 = ((const PickupItemArguments *)pFrame->m_pNextVariables)->result.b0;
        if (!frame->stepFlags.b2) {
            const STATECONTROLLER *ret = vars->returnState;
            if (ret != NULL) {
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = ret;
                __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 6:
        if ((vars->sniffFlags & FlagLaced) && !(vars->baseFlags.signedWord & 0x8000)) {
            volatile BroadcastAlertArguments *args = (volatile BroadcastAlertArguments *)pFrame->m_pNextVariables;
            args->actor = pSS->m_rThis;
            args->priority = 4;
            args->eventKind = 2;
            args->radius = 20.0f;
            args->extraTarget = 0;
            __ob_rt_call_any(pSS, pFrame, 7, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((SingleIntArguments *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 8: {
        volatile AnimPlayArguments *args;
        vars->baseFlags.bits.b12 = 0;
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->inspectAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile AnimPlayArguments *args;
        vars->baseFlags.signedWord |= 0x1000;
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 10:
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource = vars->firstSpeech;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 11:
        frame->firstSpeechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        if (vars->sniffFlags & FlagLaced) {
            vars->postureMode = 14;
            ((Function0xdf8Args *)pFrame->m_pNextVariables)->mode = 15;
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_BeginInfectionCountdown_fc);
            return SC_CONTINUE;
        } else {
            ((SingleIntArguments *)pFrame->m_pNextVariables)->mode = 0;
            __ob_rt_call(pSS, pFrame, 17, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
    case 12:
        ((SingleIntArguments *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 13: {
        volatile ScriptAnimationSegmentFrame *seg;
        vars->baseFlags.bits.b12 = 0;
        frame->inspectMidFrame = InspectMidFrame;
        seg = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->inspectAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = 1.0f;
        seg->to = frame->inspectMidFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 14:
        ((SetAlertTargetArgs *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_SetAlertTarget_fc);
        return SC_CONTINUE;
    case 15: {
        volatile ScriptAnimationSegmentFrame *seg =
            (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        seg->clip = vars->inspectAnim;
        seg->mode = ANIMCON_StopMatching;
        seg->from = frame->inspectMidFrame;
        seg->to = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 16:
turn_to_destination:
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->destinationPoint;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.b0 = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 21, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 17: {
        volatile AnimPlayArguments *args;
        vars->baseFlags.bits.b12 = 0;
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = vars->inspectAnim;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 18: {
        volatile AnimPlayArguments *args;
        vars->baseFlags.signedWord |= 0x1000;
        args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 19, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 19:
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource = vars->secondSpeech;
        __ob_rt_call(pSS, pFrame, 20, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 20:
        frame->secondSpeechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        goto turn_to_destination;
    case 21: {
        volatile PlaceItemArguments *args = (volatile PlaceItemArguments *)pFrame->m_pNextVariables;
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        args->item = vars->targetObject;
        args->destination = vars->destinationPoint;
        args->options.b0 = 1;
        __ob_rt_call(pSS, pFrame, 22, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 22: {
        const STATECONTROLLER *ret = vars->returnState;
        if (ret != NULL) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = ret;
            __ob_rt_call_state(pSS, pFrame, 23, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 23:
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
