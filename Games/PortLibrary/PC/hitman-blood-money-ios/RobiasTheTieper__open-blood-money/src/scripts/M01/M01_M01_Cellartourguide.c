#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M01_M01_CELLARTOURGUIDE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 tourGuideFlags; \
        struct { \
            u8 flag290_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 tourStopIndex; \
    s32 visitorsAtPoint; \
    s32 count; \
    REF returnPointA; \
    REF returnPointB; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state2NextState; \
    REF tourScript; \
    REF tourGroup; \
    REF tourWaitTarget; \
    anim uBClapAnim; \
    anim touristGuidePointAnim; \
    anim gestureClip; \
    anim touristGuideWalkAnim; \
    anim touristGuideWalkStopAnim; \
    u8 unknown2C2[2]; \
    REF tourStopList; \
    REF lookPoints;

typedef struct {
    M01_M01_CELLARTOURGUIDE_VARIABLES
} M01_M01_Cellartourguide_Variables;
typedef char check_m01_m01_cellartourguide_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourguide_Variables) == 0x2cc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF result;
} M01_M01_Cellartourguide_GetNextTourStop_Frame;
typedef char check_m01_m01_cellartourguide_getnexttourstop_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourguide_GetNextTourStop_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechId1;
    s32 speechId2;
    s32 speechId3;
    s32 speechId4;
    s32 speechId5;
} M01_M01_Cellartourguide_GiveTourSpeech_Frame;
typedef char check_m01_m01_cellartourguide_givetourspeech_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourguide_GiveTourSpeech_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstPlaySpeechLineResult;
    s32 secondPlaySpeechLineResult;
    s32 walkToWaypointResult;
} M01_M01_Cellartourguide_AnnounceTourState_run_Frame;
typedef char check_m01_m01_cellartourguide_announcetourstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourguide_AnnounceTourState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 moveResult;
    f32 waitingSince;
    REF newWaypoint;
    REF waypoint;
    REF lookPoint;
} M01_M01_Cellartourguide_LeadTourStopState_run_Frame;
typedef char check_m01_m01_cellartourguide_leadtourstopstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourguide_LeadTourStopState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResultA;
    s32 moveResultB;
} M01_M01_Cellartourguide_ReturnToStartState_run_Frame;
typedef char check_m01_m01_cellartourguide_returntostartstate_run_frame[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourguide_ReturnToStartState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;

const FUNCTIONCONTROLLER M01_M01_Cellartourguide_root_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_GetNextTourStop_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_root_run_fc;
const STATECONTROLLER M01_M01_Cellartourguide_root;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_GiveTourSpeech_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_AnnounceTourState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_AnnounceTourState_run_fc;
const STATECONTROLLER M01_M01_Cellartourguide_AnnounceTourState;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_IdleState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_LeadTourStopState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_LeadTourStopState_destroy_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_LeadTourStopState_run_fc;
const STATECONTROLLER M01_M01_Cellartourguide_LeadTourStopState;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_ReturnToStartState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_ReturnToStartState_run_fc;
const STATECONTROLLER M01_M01_Cellartourguide_ReturnToStartState;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_IdleState_run_fc;
const STATECONTROLLER M01_M01_Cellartourguide_IdleState;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_WaitForTouristCountState_enter_fc;
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_WaitForTouristCountState_run_fc;
const STATECONTROLLER M01_M01_Cellartourguide_WaitForTouristCountState;
f32 M01_M01_Cellartourguide_root_enter(ScriptState *pSS);
f32 M01_M01_Cellartourguide_GetNextTourStop(ScriptState *pSS);
void M01_M01_Cellartourguide_Imports(ScriptState *pSS);
void M01_M01_Cellartourguide_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellartourguide_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellartourguide_root_run(ScriptState *pSS);
void M01_M01_Cellartourguide_StaticImports(ScriptState *pSS);
void M01_M01_Cellartourguide_Initialize(void);
f32 M01_M01_Cellartourguide_GiveTourSpeech(ScriptState *pSS);
f32 M01_M01_Cellartourguide_AnnounceTourState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourguide_AnnounceTourState_run(ScriptState *pSS);
f32 M01_M01_Cellartourguide_IdleState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourguide_LeadTourStopState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourguide_LeadTourStopState_destroy(ScriptState *pSS);
void M01_M01_Cellartourguide_LeadTourStopState_on_m01_attourpoint(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellartourguide_LeadTourStopState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellartourguide_LeadTourStopState_run(ScriptState *pSS);
f32 M01_M01_Cellartourguide_ReturnToStartState_enter(ScriptState *pSS);
f32 M01_M01_Cellartourguide_ReturnToStartState_run(ScriptState *pSS);
f32 M01_M01_Cellartourguide_IdleState_run(ScriptState *pSS);
f32 M01_M01_Cellartourguide_WaitForTouristCountState_enter(ScriptState *pSS);
void M01_M01_Cellartourguide_WaitForTouristCountState_on_m01_touristcount(ScriptState *pSS, ZMSG msg, void *pData);
void M01_M01_Cellartourguide_WaitForTouristCountState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M01_M01_Cellartourguide_WaitForTouristCountState_run(ScriptState *pSS);
void M01_M01_Cellartourguide_UnpackResources(ScriptState *pSS);
void M01_M01_Cellartourguide_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M01_M01_Cellartourguide_functions[] = {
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
    &M01_M01_Cellartourguide_GiveTourSpeech_fc,
};
static const STATECONTROLLER *const M01_M01_Cellartourguide_virtual_states[] = {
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
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_root_enter_fc = { M01_M01_Cellartourguide_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_GetNextTourStop_fc = { M01_M01_Cellartourguide_GetNextTourStop, sizeof(M01_M01_Cellartourguide_GetNextTourStop_Frame), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_root_run_fc = { M01_M01_Cellartourguide_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_GiveTourSpeech_fc = { M01_M01_Cellartourguide_GiveTourSpeech, sizeof(M01_M01_Cellartourguide_GiveTourSpeech_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourguide_GiveTourSpeech_Frame, speechId1), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_AnnounceTourState_enter_fc = { M01_M01_Cellartourguide_AnnounceTourState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_AnnounceTourState_run_fc = { M01_M01_Cellartourguide_AnnounceTourState_run, sizeof(M01_M01_Cellartourguide_AnnounceTourState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourguide_AnnounceTourState_run_Frame, firstPlaySpeechLineResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_IdleState_enter_fc = { M01_M01_Cellartourguide_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_LeadTourStopState_enter_fc = { M01_M01_Cellartourguide_LeadTourStopState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_LeadTourStopState_destroy_fc = { M01_M01_Cellartourguide_LeadTourStopState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_LeadTourStopState_run_fc = { M01_M01_Cellartourguide_LeadTourStopState_run, sizeof(M01_M01_Cellartourguide_LeadTourStopState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourguide_LeadTourStopState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_ReturnToStartState_enter_fc = { M01_M01_Cellartourguide_ReturnToStartState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_ReturnToStartState_run_fc = { M01_M01_Cellartourguide_ReturnToStartState_run, sizeof(M01_M01_Cellartourguide_ReturnToStartState_run_Frame), SC_LOCALS_SIZE(M01_M01_Cellartourguide_ReturnToStartState_run_Frame, moveResultA), 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_IdleState_run_fc = { M01_M01_Cellartourguide_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_WaitForTouristCountState_enter_fc = { M01_M01_Cellartourguide_WaitForTouristCountState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M01_M01_Cellartourguide_WaitForTouristCountState_run_fc = { M01_M01_Cellartourguide_WaitForTouristCountState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M01_M01_Cellartourguide_root = { &M01_M01_Cellartourguide_root_run_fc, &M01_M01_Cellartourguide_root_enter_fc, 0, 0, M01_M01_Cellartourguide_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M01_M01_Cellartourguide_AnnounceTourState = { &M01_M01_Cellartourguide_AnnounceTourState_run_fc, &M01_M01_Cellartourguide_AnnounceTourState_enter_fc, 0, 0, M01_M01_Cellartourguide_functions, 3, 5, &M01_M01_Cellartourguide_IdleState, 0 };
const STATECONTROLLER M01_M01_Cellartourguide_LeadTourStopState = { &M01_M01_Cellartourguide_LeadTourStopState_run_fc, &M01_M01_Cellartourguide_LeadTourStopState_enter_fc, &M01_M01_Cellartourguide_LeadTourStopState_destroy_fc, M01_M01_Cellartourguide_LeadTourStopState_messages, M01_M01_Cellartourguide_functions, 3, 5, &M01_M01_Cellartourguide_IdleState, 0 };
const STATECONTROLLER M01_M01_Cellartourguide_ReturnToStartState = { &M01_M01_Cellartourguide_ReturnToStartState_run_fc, &M01_M01_Cellartourguide_ReturnToStartState_enter_fc, 0, 0, M01_M01_Cellartourguide_functions, 3, 5, &M01_M01_Cellartourguide_IdleState, 0 };
const STATECONTROLLER M01_M01_Cellartourguide_IdleState = { &M01_M01_Cellartourguide_IdleState_run_fc, &M01_M01_Cellartourguide_IdleState_enter_fc, 0, 0, M01_M01_Cellartourguide_functions, 2, 5, &M01_M01_Cellartourguide_root, 0 };
const STATECONTROLLER M01_M01_Cellartourguide_WaitForTouristCountState = { &M01_M01_Cellartourguide_WaitForTouristCountState_run_fc, &M01_M01_Cellartourguide_WaitForTouristCountState_enter_fc, 0, M01_M01_Cellartourguide_WaitForTouristCountState_messages, M01_M01_Cellartourguide_functions, 3, 5, &M01_M01_Cellartourguide_IdleState, 0 };
static const SCRIPTIMPORT M01_M01_Cellartourguide_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M01_M01_Cellartourguide_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 deadline;
    u8 unknown4[56];
} M01_M01_Cellartourguide_WaitForTouristCountState_Variables;
typedef char check_m01_m01_cellartourguide_waitfortouristcountstate_variables[(sizeof(void *) != 4 || sizeof(M01_M01_Cellartourguide_WaitForTouristCountState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M01_M01_Cellartourguide_WaitForTouristCountState_Variables waitForTouristCountState;
    Alllevels_Civilian_StateVariables inherited;
} M01_M01_Cellartourguide_StateVariables;

const SCRIPTCREATOR __ob_script_M01_M01_Cellartourguide = {
    "M01_M01_Cellartourguide",
    sizeof(M01_M01_Cellartourguide_Variables),
    sizeof(M01_M01_Cellartourguide_StateVariables),
    &M01_M01_Cellartourguide_root,
    &__ob_script_Alllevels_Civilian,
    M01_M01_Cellartourguide_virtual_states,
    M01_M01_Cellartourguide_ProcessMessage,
    M01_M01_Cellartourguide_Initialize,
    M01_M01_Cellartourguide_statics,
    M01_M01_Cellartourguide_Imports,
    M01_M01_Cellartourguide_StaticImports,
    M01_M01_Cellartourguide_UnpackResources,
    M01_M01_Cellartourguide_UnpackStaticResources,
    M01_M01_Cellartourguide_properties
};


f32 M01_M01_Cellartourguide_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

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
        pScriptVariables->tourStopIndex = 1;
        pScriptVariables->count = 0;
        pScriptVariables->flag290_0 = 1;
        pScriptVariables->visitorsAtPoint = 0;
        pScriptVariables->gestureClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuideStand");
        pScriptVariables->touristGuideWalkAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuideWalk");
        pScriptVariables->touristGuideWalkStopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuideWalkStop");
        pScriptVariables->touristGuidePointAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TouristGuidePoint");
        pScriptVariables->uBClapAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Clap");
        pScriptVariables->idleState = &M01_M01_Cellartourguide_IdleState;
        pScriptVariables->count = ScriptImports.Zlist__Getcount(pScriptVariables->tourStopList);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourguide_GetNextTourStop(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourguide_GetNextTourStop_Frame *frame;
    s32 tourStopIndex2;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellartourguide_GetNextTourStop_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        tourStopIndex2 = pScriptVariables->tourStopIndex;
        if (tourStopIndex2 < (pScriptVariables->count - 1)) {
            pScriptVariables->tourStopIndex = tourStopIndex2 + 1;
        } else {
            pScriptVariables->tourStopIndex = 1;
        }
        frame->result = ScriptImports.Zlist__Getref(pScriptVariables->tourStopList, pScriptVariables->tourStopIndex);
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cellartourguide_Imports(ScriptState *pSS) {
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->tourStopList, sizeof(pScriptVariables->tourStopList));
    SF.Input(&pScriptVariables->lookPoints, sizeof(pScriptVariables->lookPoints));
    SF.Input(&pScriptVariables->tourGroup, sizeof(pScriptVariables->tourGroup));
    SF.Input(&pScriptVariables->tourWaitTarget, sizeof(pScriptVariables->tourWaitTarget));
    SF.Input(&pScriptVariables->state2NextState, sizeof(pScriptVariables->state2NextState));
    SF.Input(&pScriptVariables->returnPointA, sizeof(pScriptVariables->returnPointA));
    SF.Input(&pScriptVariables->returnPointB, sizeof(pScriptVariables->returnPointB));
    SF.Input(&pScriptVariables->tourScript, sizeof(pScriptVariables->tourScript));
}

void M01_M01_Cellartourguide_on_waypointnotify(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_waypointnotify_Payload *payload = pData;
    s32 messageData;
    LocalVarEntry *stateFrame;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->event == 1) {
        SF.SendScriptCommand(*(u32 *)&pScriptVariables->tourScript, MSG_m01_resettouristcount, NULL, pSS->m_rThis);
        messageData = 0;
        SF.SendCommand(*(u32 *)&pScriptVariables->tourGroup, MSG_m01_nexttourpoint, &messageData, pSS->m_rThis);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Cellartourguide_IdleState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M01_M01_Cellartourguide_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_waypointnotify:
        M01_M01_Cellartourguide_on_waypointnotify(pSS, msg, pData);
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

f32 M01_M01_Cellartourguide_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M01_M01_Cellartourguide_root_enter_fc);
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

void M01_M01_Cellartourguide_StaticImports(ScriptState *pSS) {
}

void M01_M01_Cellartourguide_Initialize(void) {
}

f32 M01_M01_Cellartourguide_GiveTourSpeech(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s32 speechId1;
        volatile s32 speechId2;
        volatile s32 speechId3;
        volatile s32 speechId4;
        volatile s32 speechId5;
    } TourSpeechFrame;
    typedef struct {
        LocalVarEntry header;
        u8 options;
        u8 pad15;
        anim clip;
        u8 pad18[4];
    } UpperBodyGestureArgs;
    typedef struct {
        LocalVarEntry header;
        s32 speechId;
        const char *localeResource;
    } SpeakArgs;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cellartourguide_Variables *vars = pSS->m_pScriptVariables;
    TourSpeechFrame *frame = (TourSpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(SpeakArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeakArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile UpperBodyGestureArgs *args = (volatile UpperBodyGestureArgs *)pFrame->m_pNextVariables;
        args->clip = vars->gestureClip;
        args->options &= (u8)~1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 2:
        switch (vars->tourStopIndex) {
        case 1:
            ((SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
                "/M01/Oneliners/TourGuideTourStatements/M01_TGTS_04DrugLabWorker";
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3:
            ((SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
                "/M01/Oneliners/TourGuideTourStatements/M01_TGTS_02DrugLabWorker";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ((SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
                "/M01/Oneliners/TourGuideTourStatements/M01_TGTS_03DrugLabWorker";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            ((SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
                "/M01/Oneliners/TourGuideTourStatements/M01_TGTS_01DrugLabWorker";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 5:
            ((SpeakArgs *)pFrame->m_pNextVariables)->localeResource =
                "/M01/Oneliners/TourGuideTourStatements/M01_TGTS_05DrugLabWorker";
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        goto finish_speech;
    case 3:
        frame->speechId1 = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto finish_speech;
    case 4:
        frame->speechId2 = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto finish_speech;
    case 5:
        frame->speechId3 = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto finish_speech;
    case 6:
        frame->speechId4 = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto finish_speech;
    case 7:
        frame->speechId5 = ((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
finish_speech:
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourguide_AnnounceTourState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cellartourguide_AnnounceTourState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cellartourguide_AnnounceTourState_run_Children;

f32 M01_M01_Cellartourguide_AnnounceTourState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourguide_AnnounceTourState_run_Frame *frame;
    volatile M01_M01_Cellartourguide_AnnounceTourState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    LocalVarEntry *next3;
    LocalVarEntry *child;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M01_M01_Cellartourguide_AnnounceTourState_run_Frame *)pFrame;
    vframe = (volatile M01_M01_Cellartourguide_AnnounceTourState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cellartourguide_AnnounceTourState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cellartourguide_AnnounceTourState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state2NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        ((Alllevels_Human_PlaySpeechLine_Frame *)next2)->line = (s8 *)"/M01/Oneliners/TourGuideAnnouncesTour/M01_TGAT_01DrugLabWorker";
        frame->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next2)->result;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        next = pFrame->m_pNextVariables;
        vframe->firstPlaySpeechLineResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
        SF.SendCommand(pScriptVariables->tourWaitTarget, MSG_m01_waitfortour, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5: {
        volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->uBClapAnim;
        args->rightHand = 0;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 7: {
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M01/Oneliners/TourGuideAnnouncesTour/M01_TGAT_01DrugLabWorker";
    }
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 8:
        next3 = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next3)->target = &M01_M01_Cellartourguide_WaitForTouristCountState;
        frame->secondPlaySpeechLineResult = ((Alllevels_Human_PlaySpeechLine_Frame *)next3)->result;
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

f32 M01_M01_Cellartourguide_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M01_M01_Cellartourguide_IdleState;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourguide_LeadTourStopState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cellartourguide_LeadTourStopState;
        ((Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 2;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourguide_LeadTourStopState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Perceptionconverter_SetMinInterestLevel_Frame *)pFrame->m_pNextVariables)->animArg = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M01_M01_Cellartourguide_LeadTourStopState_on_m01_attourpoint(ScriptState *pSS, ZMSG msg, void *pData) {
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->visitorsAtPoint++;
}

void M01_M01_Cellartourguide_LeadTourStopState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_attourpoint:
        M01_M01_Cellartourguide_LeadTourStopState_on_m01_attourpoint(pSS, msg, pData);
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

f32 M01_M01_Cellartourguide_LeadTourStopState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 turnResult;
        volatile s32 moveResult;
        volatile f32 waitingSince;
        volatile REF newWaypoint;
        volatile REF waypoint;
        volatile REF lookPoint;
    } TourGuideFrame;
    typedef struct {
        LocalVarEntry header;
        volatile REF result;
    } SelectWaypointFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
        s32 moveResult;
        s32 savedResult;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 quickTurn : 1;
        u8 : 7;
        f32 tolerance;
        uptr target;
        f32 angle;
        u8 reserved[8];
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } IdleArguments;
    typedef struct { REF lookPoint; } NextTourPointMessage;
    enum { TurnSucceeded = 1,
        LoopAnimation = 5,
        VisitorCount = 4 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Cellartourguide_Variables *variables = pSS->m_pScriptVariables;
    TourGuideFrame *frame = (TourGuideFrame *)pFrame;
    volatile TourGuideFrame *vframe = (volatile TourGuideFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(Alllevels_Human_TurnToFaceObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M01_M01_Cellartourguide_GetNextTourStop_fc);
        return SC_CONTINUE;
    case 2: {
        NextTourPointMessage message;
        frame->newWaypoint = ((const SelectWaypointFrame *)pFrame->m_pNextVariables)->result;
        frame->waypoint = frame->newWaypoint;
        frame->lookPoint = ScriptImports.Zlist__Getref(variables->lookPoints, variables->tourStopIndex);
        variables->visitorsAtPoint = 0;
        message.lookPoint = frame->lookPoint;
        SF.SendCommand(variables->tourGroup, MSG_m01_nexttourpoint, &message, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3: {
        volatile WaypointArguments *move = (volatile WaypointArguments *)pFrame->m_pNextVariables;
        move->waypoint = frame->waypoint;
        move->followUp = NULL;
        move->faceWaypoint = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 4: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->moveResult = ((const WaypointArguments *)child)->result;
        volatile TurnArguments *turn = (volatile TurnArguments *)child;
        turn->target = frame->lookPoint;
        turn->quickTurn = 0;
        ((volatile TurnArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 5: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        frame->turnResult = (vframe->turnResult & ~TurnSucceeded) |
            (((const TurnArguments *)child)->result & TurnSucceeded);
        volatile IdleArguments *idle = (volatile IdleArguments *)child;
        idle->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        idle->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->waitingSince = ScriptImports.Engine__Gettime();
    case 7:
    case 8:
    case 10:
        if (!(frame->waitingSince <= ScriptImports.Engine__Gettime() - 15.0f) &&
            variables->visitorsAtPoint < VisitorCount) {
            if (__ob_rt_check_timeout(pSS, 9)) {
                return 0.0f;
            }
        case 9:
            pFrame->m_lFunctionIndex = 10;
            return 1.0f;
        }
    case 11:
        __ob_rt_call(pSS, pFrame, 12, &M01_M01_Cellartourguide_GiveTourSpeech_fc);
        return SC_CONTINUE;
    case 12: {
        volatile IdleArguments *idle = (volatile IdleArguments *)pFrame->m_pNextVariables;
        idle->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        idle->mode = LoopAnimation;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 13:
        pFrame->m_lFunctionIndex = 14;
        return 3.0f;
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

f32 M01_M01_Cellartourguide_ReturnToStartState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M01_M01_Cellartourguide_AnnounceTourState;
    }
    return __ob_rt_return(pSS);
}

f32 M01_M01_Cellartourguide_ReturnToStartState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 flags;
        u8 pad19[3];
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 tail[8];
    } MoveToPointArgs;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M01_M01_Cellartourguide_Variables *vars = pSS->m_pScriptVariables;
    M01_M01_Cellartourguide_ReturnToStartState_run_Frame *frame = (M01_M01_Cellartourguide_ReturnToStartState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(MoveToPointArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(MoveToPointArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveToPointArgs *args = (volatile MoveToPointArgs *)pFrame->m_pNextVariables;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)args;
            vargs->waypoint = vars->returnPointA;
            vargs->followUp = NULL;
        }
        args->flags |= 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile MoveToPointArgs *args = (volatile MoveToPointArgs *)pFrame->m_pNextVariables;
        frame->moveResultA = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)args)->result;
        {
            volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)args;
            vargs->waypoint = vars->returnPointB;
            vargs->followUp = NULL;
        }
        args->flags |= 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        ScriptStateChangeArguments *args = (ScriptStateChangeArguments *)pFrame->m_pNextVariables;
        frame->moveResultB = ((Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)args)->result;
        args->target = &M01_M01_Cellartourguide_AnnounceTourState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M01_M01_Cellartourguide_IdleState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *target;
        u8 pad20[4];
    } StateChangeArgs;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M01_M01_Cellartourguide_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(StateChangeArgs));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(StateChangeArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->flag290_0) {
            vars->flag290_0 = 0;
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 2:
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        case 3:
            ((StateChangeArgs *)pFrame->m_pNextVariables)->target = &M01_M01_Cellartourguide_AnnounceTourState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 4:;
        } else {
            ((StateChangeArgs *)pFrame->m_pNextVariables)->target = &M01_M01_Cellartourguide_ReturnToStartState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 5:;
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

f32 M01_M01_Cellartourguide_WaitForTouristCountState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    f32 now;
    M01_M01_Cellartourguide_WaitForTouristCountState_Variables *pStateVariables;
    M01_M01_Cellartourguide_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        now = ScriptImports.Engine__Gettime();
        pScriptVariables->idleState = &M01_M01_Cellartourguide_WaitForTouristCountState;
        pStateVariables->deadline = (f32)(now + 30.0f);
    }
    return __ob_rt_return(pSS);
}

void M01_M01_Cellartourguide_WaitForTouristCountState_on_m01_touristcount(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m01_touristcount_Payload *payload = pData;
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->count >= 3) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M01_M01_Cellartourguide_LeadTourStopState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M01_M01_Cellartourguide_WaitForTouristCountState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m01_touristcount:
        M01_M01_Cellartourguide_WaitForTouristCountState_on_m01_touristcount(pSS, msg, pData);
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
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M01_M01_Cellartourguide_WaitForTouristCountState_run_Children;

f32 M01_M01_Cellartourguide_WaitForTouristCountState_run(ScriptState *pSS) {
    struct {
        s32 word0;
        u32 word1;
    } messageData;
    s32 messageData2;
    LocalVarEntry *pFrame;
    volatile Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M01_M01_Cellartourguide_WaitForTouristCountState_Variables *pStateVariables;
    M01_M01_Cellartourguide_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M01_M01_Cellartourguide_WaitForTouristCountState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M01_M01_Cellartourguide_WaitForTouristCountState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 3.0f;
    case 3:
        self = pSS->m_rThis;
        messageData.word1 = self;
        messageData.word0 = 0;
        SF.SendScriptCommand(pScriptVariables->tourScript, MSG_m01_touristcount, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        if (pStateVariables->deadline < ScriptImports.Engine__Gettime()) {
            SF.SendScriptCommand(pScriptVariables->tourScript, MSG_m01_resettouristcount, NULL, pSS->m_rThis);
            messageData2 = 0;
            SF.SendCommand(pScriptVariables->tourGroup, MSG_m01_nexttourpoint, &messageData2, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M01_M01_Cellartourguide_IdleState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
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
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M01_M01_Cellartourguide_UnpackResources(ScriptState *pSS) {
}

void M01_M01_Cellartourguide_UnpackStaticResources(ScriptState *pSS) {
}
