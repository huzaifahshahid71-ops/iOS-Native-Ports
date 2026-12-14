#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M12_M12_TOURGUIDE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    s8 tourStop; \
    s8 touristCount; \
    s8 count; \
    u8 unknown293; \
    REF touristCountReceiver; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state1NextState; \
    REF tourRecipient; \
    REF tourStopList; \
    REF tourists; \
    REF lookTargets; \
    anim touristGuidePointAnim; \
    anim headLookClip; \
    anim touristGuideWalkAnim; \
    anim touristGuideWalkStopAnim;

typedef struct {
    M12_M12_TOURGUIDE_VARIABLES
} M12_M12_Tourguide_Variables;
typedef char check_m12_m12_tourguide_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Tourguide_Variables) == 0x2b4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF stop;
} M12_M12_Tourguide_AdvanceToNextTourStop_Frame;
typedef char check_m12_m12_tourguide_advancetonexttourstop_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourguide_AdvanceToNextTourStop_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 activeTourists;
    s32 nr;
    s32 activeTourists2;
    u32 ref;
    u32 tourist;
} M12_M12_Tourguide_CountLivingTourists_Frame;
typedef char check_m12_m12_tourguide_countlivingtourists_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourguide_CountLivingTourists_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M12_M12_Tourguide_WalkToTourStopState_run_Frame;
typedef char check_m12_m12_tourguide_walktotourstopstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourguide_WalkToTourStopState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 reachedStop : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 activeTourists;
    f32 waitStart;
    REF nextStop;
    REF destination;
    REF lookTarget;
    s32 pathResult;
} M12_M12_Tourguide_AnnounceTourStopState_run_Frame;
typedef char check_m12_m12_tourguide_announcetourstopstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Tourguide_AnnounceTourStopState_run_Frame) == 0x30) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForMovementToFinish_fc;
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

const FUNCTIONCONTROLLER M12_M12_Tourguide_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourguide_AdvanceToNextTourStop_fc;
const FUNCTIONCONTROLLER M12_M12_Tourguide_root_run_fc;
const STATECONTROLLER M12_M12_Tourguide_root;
const FUNCTIONCONTROLLER M12_M12_Tourguide_AnnounceTourStop_fc;
const FUNCTIONCONTROLLER M12_M12_Tourguide_WalkToTourStopState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourguide_AnnounceTourStopState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourguide_AnnounceTourStopState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Tourguide_AnnounceTourStopState_run_fc;
const STATECONTROLLER M12_M12_Tourguide_AnnounceTourStopState;
const FUNCTIONCONTROLLER M12_M12_Tourguide_WalkToTourStopState_run_fc;
const STATECONTROLLER M12_M12_Tourguide_WalkToTourStopState;
const FUNCTIONCONTROLLER M12_M12_Tourguide_CountTouristsState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Tourguide_CountTouristsState_run_fc;
const STATECONTROLLER M12_M12_Tourguide_CountTouristsState;
const FUNCTIONCONTROLLER M12_M12_Tourguide_CountLivingTourists_fc;
f32 M12_M12_Tourguide_root_enter(ScriptState *pSS);
f32 M12_M12_Tourguide_AdvanceToNextTourStop(ScriptState *pSS);
void M12_M12_Tourguide_Imports(ScriptState *pSS);
void M12_M12_Tourguide_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourguide_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Tourguide_root_run(ScriptState *pSS);
void M12_M12_Tourguide_StaticImports(ScriptState *pSS);
void M12_M12_Tourguide_Initialize(void);
f32 M12_M12_Tourguide_AnnounceTourStop(ScriptState *pSS);
f32 M12_M12_Tourguide_WalkToTourStopState_enter(ScriptState *pSS);
f32 M12_M12_Tourguide_AnnounceTourStopState_enter(ScriptState *pSS);
f32 M12_M12_Tourguide_AnnounceTourStopState_destroy(ScriptState *pSS);
void M12_M12_Tourguide_AnnounceTourStopState_on_m12_attourpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourguide_AnnounceTourStopState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Tourguide_AnnounceTourStopState_run(ScriptState *pSS);
f32 M12_M12_Tourguide_WalkToTourStopState_run(ScriptState *pSS);
f32 M12_M12_Tourguide_CountTouristsState_enter(ScriptState *pSS);
void M12_M12_Tourguide_CountTouristsState_on_m12_touristcount(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Tourguide_CountTouristsState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Tourguide_CountTouristsState_run(ScriptState *pSS);
f32 M12_M12_Tourguide_CountLivingTourists(ScriptState *pSS);
void M12_M12_Tourguide_UnpackResources(ScriptState *pSS);
void M12_M12_Tourguide_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Tourguide_functions[] = {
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
    &M12_M12_Tourguide_AnnounceTourStop_fc,
};
enum {
    VSlot_WalkToLocation = 20
};
static const STATECONTROLLER *const M12_M12_Tourguide_virtual_states[] = {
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
const FUNCTIONCONTROLLER M12_M12_Tourguide_root_enter_fc = { M12_M12_Tourguide_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_AdvanceToNextTourStop_fc = { M12_M12_Tourguide_AdvanceToNextTourStop, sizeof(M12_M12_Tourguide_AdvanceToNextTourStop_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_root_run_fc = { M12_M12_Tourguide_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_AnnounceTourStop_fc = { M12_M12_Tourguide_AnnounceTourStop, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_WalkToTourStopState_enter_fc = { M12_M12_Tourguide_WalkToTourStopState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_AnnounceTourStopState_enter_fc = { M12_M12_Tourguide_AnnounceTourStopState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_AnnounceTourStopState_destroy_fc = { M12_M12_Tourguide_AnnounceTourStopState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_AnnounceTourStopState_run_fc = { M12_M12_Tourguide_AnnounceTourStopState_run, sizeof(M12_M12_Tourguide_AnnounceTourStopState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourguide_AnnounceTourStopState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_WalkToTourStopState_run_fc = { M12_M12_Tourguide_WalkToTourStopState_run, sizeof(M12_M12_Tourguide_WalkToTourStopState_run_Frame), SC_LOCALS_SIZE(M12_M12_Tourguide_WalkToTourStopState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_CountTouristsState_enter_fc = { M12_M12_Tourguide_CountTouristsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_CountTouristsState_run_fc = { M12_M12_Tourguide_CountTouristsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Tourguide_CountLivingTourists_fc = { M12_M12_Tourguide_CountLivingTourists, sizeof(M12_M12_Tourguide_CountLivingTourists_Frame), SC_LOCALS_SIZE(M12_M12_Tourguide_CountLivingTourists_Frame, nr), 0 };
const STATECONTROLLER M12_M12_Tourguide_root = { &M12_M12_Tourguide_root_run_fc, &M12_M12_Tourguide_root_enter_fc, 0, 0, M12_M12_Tourguide_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M12_M12_Tourguide_AnnounceTourStopState = { &M12_M12_Tourguide_AnnounceTourStopState_run_fc, &M12_M12_Tourguide_AnnounceTourStopState_enter_fc, &M12_M12_Tourguide_AnnounceTourStopState_destroy_fc, M12_M12_Tourguide_AnnounceTourStopState_messages, M12_M12_Tourguide_functions, 3, 5, &M12_M12_Tourguide_WalkToTourStopState, 0 };
const STATECONTROLLER M12_M12_Tourguide_WalkToTourStopState = { &M12_M12_Tourguide_WalkToTourStopState_run_fc, &M12_M12_Tourguide_WalkToTourStopState_enter_fc, 0, 0, M12_M12_Tourguide_functions, 2, 5, &M12_M12_Tourguide_root, 0 };
const STATECONTROLLER M12_M12_Tourguide_CountTouristsState = { &M12_M12_Tourguide_CountTouristsState_run_fc, &M12_M12_Tourguide_CountTouristsState_enter_fc, 0, M12_M12_Tourguide_CountTouristsState_messages, M12_M12_Tourguide_functions, 3, 5, &M12_M12_Tourguide_WalkToTourStopState, 0 };
static const SCRIPTIMPORT M12_M12_Tourguide_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Tourguide_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Tourguide = {
    "M12_M12_Tourguide",
    sizeof(M12_M12_Tourguide_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M12_M12_Tourguide_root,
    &__ob_script_Alllevels_Civilian,
    M12_M12_Tourguide_virtual_states,
    M12_M12_Tourguide_ProcessMessage,
    M12_M12_Tourguide_Initialize,
    M12_M12_Tourguide_statics,
    M12_M12_Tourguide_Imports,
    M12_M12_Tourguide_StaticImports,
    M12_M12_Tourguide_UnpackResources,
    M12_M12_Tourguide_UnpackStaticResources,
    M12_M12_Tourguide_properties
};

f32 M12_M12_Tourguide_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Tourguide_Variables *pScriptVariables;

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
        pScriptVariables->count = 0;
        pScriptVariables->tourStop = -1;
        pScriptVariables->touristCount = 0;
        pScriptVariables->headLookClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuideStand");
        pScriptVariables->touristGuideWalkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuideWalk");
        pScriptVariables->touristGuideWalkStopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuideWalkStop");
        pScriptVariables->touristGuidePointAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuidePoint");
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        ScriptImports.Zhm3Actor__Setignoredisguise(pSS->m_rThis, 0);
        pScriptVariables->idleState = &M12_M12_Tourguide_WalkToTourStopState;
        pScriptVariables->count = ScriptImports.Zlist__Getcount(pScriptVariables->tourStopList);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourguide_AdvanceToNextTourStop(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourguide_AdvanceToNextTourStop_Frame *frame;
    s32 nextTourStop;
    M12_M12_Tourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Tourguide_AdvanceToNextTourStop_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        nextTourStop = (s32)(pScriptVariables->tourStop + 1) % (s8)pScriptVariables->count;
        pScriptVariables->tourStop = (s8)nextTourStop;
        frame->stop = ScriptImports.Zlist__Getref(pScriptVariables->tourStopList, (s32)(s8)nextTourStop);
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Tourguide_Imports(ScriptState *pSS) {
    M12_M12_Tourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->tourStopList, sizeof(pScriptVariables->tourStopList));
    SF.Input(&pScriptVariables->lookTargets, sizeof(pScriptVariables->lookTargets));
    SF.Input(&pScriptVariables->tourRecipient, sizeof(pScriptVariables->tourRecipient));
    SF.Input(&pScriptVariables->tourists, sizeof(pScriptVariables->tourists));
    SF.Input(&pScriptVariables->touristCountReceiver, sizeof(pScriptVariables->touristCountReceiver));
    SF.Input(&pScriptVariables->state1NextState, sizeof(pScriptVariables->state1NextState));
}

void M12_M12_Tourguide_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Tourguide_WalkToTourStopState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Tourguide_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M12_M12_Tourguide_on_waypointnotify(pSS, msg, pData);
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

f32 M12_M12_Tourguide_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Tourguide_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourguide_WalkToTourStopState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M12_M12_Tourguide_StaticImports(ScriptState *pSS) {
}

void M12_M12_Tourguide_Initialize(void) {
}

f32 M12_M12_Tourguide_AnnounceTourStop(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 mirror : 1;
        u8 : 7;
        anim clip;
    } HeadLookArguments;
    typedef char check_head_look_arguments[(sizeof(void *) != 4 || sizeof(HeadLookArguments) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M12_M12_Tourguide_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(HeadLookArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(HeadLookArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile HeadLookArguments *headLook = (volatile HeadLookArguments *)pFrame->m_pNextVariables;
        headLook->clip = variables->headLookClip;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimation_Frame *)headLook)->mirror = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
        return SC_CONTINUE;
    }
    case 2:
        switch (variables->tourStop) {
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/TourGuideAnnouncements/M12_TGA_01TourGuide");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/TourGuideAnnouncements/M12_TGA_02TourGuide");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/TourGuideAnnouncements/M12_TGA_03TourGuide");
            break;
        case 4:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/TourGuideAnnouncements/M12_TGA_04TourGuide");
            break;
        }
    case 3:
    case 4:
    case 6:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            pFrame->m_lFunctionIndex = 6;
            return 0.3f;
        }
    case 7:
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourguide_WalkToTourStopState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M12_M12_Tourguide_WalkToTourStopState;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourguide_AnnounceTourStopState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Tourguide_AnnounceTourStopState;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Tourguide_AnnounceTourStopState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Tourguide_AnnounceTourStopState_on_m12_attourpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m12_attourpoint_Payload *payload = pData;
    M12_M12_Tourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->touristCount++;
    ScriptImports.Zlist__Add(pScriptVariables->tourists, payload->geom);
}

void M12_M12_Tourguide_AnnounceTourStopState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_attourpoint:
        M12_M12_Tourguide_AnnounceTourStopState_on_m12_attourpoint(pSS, msg, pData);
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
    Alllevels_Basefunc_WaitForMovementToFinish_Frame Alllevels_Basefunc_WaitForMovementToFinish;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_M12_Tourguide_AdvanceToNextTourStop_Frame M12_M12_Tourguide_AdvanceToNextTourStop;
    LocalVarEntry header;
    M12_M12_Tourguide_CountLivingTourists_Frame M12_M12_Tourguide_CountLivingTourists;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourguide_AnnounceTourStopState_run_Children;

f32 M12_M12_Tourguide_AnnounceTourStopState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 reachedStop : 1;
        u8 turned : 1;
        u8 : 6;
        s32 activeTourists;
        f32 waitStart;
        REF nextStop;
        REF destination;
        REF lookTarget;
        s32 pathResult;
    } TourFrame;
    typedef char check_tour_frame[(sizeof(void *) != 4 || sizeof(TourFrame) == 0x30) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF stop;
    } NextStopArguments;
    typedef struct {
        LocalVarEntry header;
        u8 reached;
        u8 : 8;
        u16 : 16;
        REF destination;
    } WalkArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const FUNCTIONCONTROLLER *followUp;
    } PathWaitArguments;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        sptr seconds;
    } TensionArguments;
    typedef struct {
        LocalVarEntry header;
        s32 activeTourists;
    } CountArguments;
    typedef struct {
        REF lookTarget;
    } NextTourPointMessage;
    enum { ChildFrameSize = sizeof(M12_M12_Tourguide_AnnounceTourStopState_run_Children),
        MaximumTourists = 4 };
    u16 frameSize = ChildFrameSize;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    TourFrame *frame = (TourFrame *)pFrame;
    volatile TourFrame *vframe = (volatile TourFrame *)pFrame;
    const M12_M12_Tourguide_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 walkSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation)->m_lInputSize;
        LocalVarEntry *child;
        if (frameSize < walkSize)
            frameSize = walkSize;
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Tourguide_AdvanceToNextTourStop_fc);
        return SC_CONTINUE;
    case 2:
        vframe->nextStop = ((volatile NextStopArguments *)pFrame->m_pNextVariables)->stop;
        vframe->destination = vframe->nextStop;
        vframe->lookTarget = ScriptImports.Zlist__Getref(variables->lookTargets, variables->tourStop);
        ((volatile WalkArguments *)pFrame->m_pNextVariables)->destination = vframe->destination;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_WalkToLocation));
        return SC_CONTINUE;
    case 3:
        vframe->reachedStop = ((WalkArguments *)pFrame->m_pNextVariables)->reached;
        pFrame->m_lFunctionIndex = 4;
        return 1.0f;
    case 4: {
        NextTourPointMessage message = { vframe->lookTarget };
        SF.SendCommand(variables->tourRecipient, MSG_nexttourpoint, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    }
    case 5:
        ((volatile PathWaitArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_WaitForMovementToFinish_fc);
        return SC_CONTINUE;
    case 6:
        vframe->pathResult = ((PathWaitArguments *)pFrame->m_pNextVariables)->result;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->target = vframe->lookTarget;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 7:
        vframe->turned = ((TurnArguments *)pFrame->m_pNextVariables)->turned;
        frame->waitStart = ScriptImports.Engine__Gettime();
    case 8:
    case 9:
    case 11:
        if (vframe->waitStart <= ScriptImports.Engine__Gettime() - 30.0f || variables->touristCount >= MaximumTourists) {
            __ob_rt_call(pSS, pFrame, 13, &M12_M12_Tourguide_CountLivingTourists_fc);
            return SC_CONTINUE;
        }
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
        ((volatile TensionArguments *)pFrame->m_pNextVariables)->seconds = 0;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 10:
        ((volatile TensionArguments *)pFrame->m_pNextVariables)->seconds = 0;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 12:
        __ob_rt_call(pSS, pFrame, 13, &M12_M12_Tourguide_CountLivingTourists_fc);
        return SC_CONTINUE;
    case 13:
        vframe->activeTourists = ((CountArguments *)pFrame->m_pNextVariables)->activeTourists;
        if (vframe->activeTourists == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Tourguide_WalkToTourStopState;
            __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 14:
        ScriptImports.Zlist__Clear(variables->tourists);
        __ob_rt_call(pSS, pFrame, 15, &M12_M12_Tourguide_AnnounceTourStop_fc);
        return SC_CONTINUE;
    case 15:
        ((volatile TensionArguments *)pFrame->m_pNextVariables)->seconds = 0;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 16:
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Tourguide_WalkToTourStopState_run_Children;

f32 M12_M12_Tourguide_WalkToTourStopState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourguide_WalkToTourStopState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M12_M12_Tourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Tourguide_WalkToTourStopState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Tourguide_WalkToTourStopState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Tourguide_WalkToTourStopState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state1NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M12_M12_Tourguide_CountTouristsState;
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M12_M12_Tourguide_CountTouristsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M12_M12_Tourguide_CountTouristsState;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Tourguide_CountTouristsState_on_m12_touristcount(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        s8 count;
        REF sender;
    } TouristCountMessage;
    typedef union {
        LocalVarEntry header;
        ScriptStateChangeArguments transition;
        ScriptStateTransitionFrame stateChange;
    } TransitionFrame;
    enum { EnoughTourists = 3 };
    const TouristCountMessage *message = pData;
    TransitionFrame *frame = SF.Alloc(sizeof(*frame));

    if (frame == NULL)
        ZDebugBreak();
    if (message->count >= EnoughTourists) {
        frame->transition.target = &M12_M12_Tourguide_AnnounceTourStopState;
        __ob_rt_call_state(pSS, &frame->header, 5, &__ob_rt_change_state);
    } else {
        frame->transition.target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, &frame->header, 6, &__ob_rt_change_state);
    }
    SF.Free(frame);
}

void M12_M12_Tourguide_CountTouristsState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_touristcount:
        M12_M12_Tourguide_CountTouristsState_on_m12_touristcount(pSS, msg, pData);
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

f32 M12_M12_Tourguide_CountTouristsState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 seconds;
        u8 tensionLocals[0x8];
    } TensionArguments;
    typedef char check_tension_arguments[(sizeof(void *) != 4 || sizeof(TensionArguments) == 0x20) ? 1 : -1];
    typedef struct {
        u8 count;
        REF sender;
    } TouristCountMessage;
    typedef char check_tourist_count_message[(sizeof(void *) != 4 || sizeof(TouristCountMessage) == 8) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M12_M12_Tourguide_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(TensionArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(TensionArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3: {
        TouristCountMessage message = { 0, pSS->m_rThis };
        SF.SendScriptCommand(variables->touristCountReceiver, MSG_m12_touristcount, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    }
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

f32 M12_M12_Tourguide_CountLivingTourists(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Tourguide_CountLivingTourists_Frame *frame;
    const volatile M12_M12_Tourguide_CountLivingTourists_Frame *vframe;
    M12_M12_Tourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Tourguide_CountLivingTourists_Frame *)pFrame;
    vframe = (const volatile M12_M12_Tourguide_CountLivingTourists_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->activeTourists2 = 0;
        frame->nr = 0;
        for (;;) {
        case 2:
        case 4:
            if (vframe->nr >= ScriptImports.Zlist__Getcount(pScriptVariables->tourists)) {
                break;
            }
            frame->ref = ScriptImports.Zlist__Getref(pScriptVariables->tourists, vframe->nr);
            frame->tourist = vframe->ref;
            if (!ScriptImports.Zactor__Isdead(vframe->tourist)) {
                frame->activeTourists2 = vframe->activeTourists2 + 1;
            }
        case 3:
            frame->nr = vframe->nr + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->activeTourists = vframe->activeTourists2;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Tourguide_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Tourguide_UnpackStaticResources(ScriptState *pSS) {
}
