#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"

#define M03_M03_SECRETARY_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 secretaryFlags; \
        struct { \
            u8 protectingForever : 1; \
            u8 hasApplauded : 1; \
            u8 : 6; \
            u8 actorsInside; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 deadline; \
    REF target3; \
    REF hideSpot; \
    REF cameraAnchor; \
    REF cameraTarget; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state3NextState; \
    REF actorTarget; \
    REF vantagePoint; \
    s32 watchedArea; \
    REF escapeWaypoint; \
    s32 allowedSuit; \
    REF importedRef2C0; \
    anim uBCryingAnim; \
    anim leanOnRailEndAnim; \
    u16 leanOnRailLoopAnim; \
    anim leanOnRailStartAnim; \
    anim standUp; \
    anim secretaryRunOutAnim; \
    anim idleClip; \
    anim tripBack; \
    REF listeners;

typedef struct {
    M03_M03_SECRETARY_VARIABLES
} M03_M03_Secretary_Variables;
typedef char check_m03_m03_secretary_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_Variables) == 0x2d8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT deathEvent;
} M03_M03_Secretary_HandleDeath_Frame;
typedef char check_m03_m03_secretary_handledeath_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_HandleDeath_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M03_M03_Secretary_SendProtectForeverEvent_Frame;
typedef char check_m03_m03_secretary_sendprotectforeverevent_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_SendProtectForeverEvent_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M03_M03_Secretary_SendRunningToSingerEvent_Frame;
typedef char check_m03_m03_secretary_sendrunningtosingerevent_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_SendRunningToSingerEvent_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M03_M03_Secretary_SendSecretaryCoolEvent_Frame;
typedef char check_m03_m03_secretary_sendsecretarycoolevent_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_SendSecretaryCoolEvent_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZSC_EVENT event;
} M03_M03_Secretary_SendSecretaryStandingEvent_Frame;
typedef char check_m03_m03_secretary_sendsecretarystandingevent_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_SendSecretaryStandingEvent_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 resultPos;
    f32 bestDist;
    f32 candDist;
    REF actorCopy;
    REF targetCopy;
    v3 bestPos;
    v3 debugTopPos;
    f32 x;
    f32 y;
    f32 z2;
    f32 x2;
    f32 y2;
    f32 z;
    v3 unknown60;
    v3 unknown6C;
} M03_M03_Secretary_ChooseApproachPosition_Frame;
typedef char check_m03_m03_secretary_chooseapproachposition_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_ChooseApproachPosition_Frame) == 0x78) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speechRoll;
} M03_M03_Secretary_SayApplause_Frame;
typedef char check_m03_m03_secretary_sayapplause_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_SayApplause_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 resultA;
    s32 resultB;
    s32 resultC;
    f32 speechRoll;
} M03_M03_Secretary_SayPanicAtSightOfHitman_Frame;
typedef char check_m03_m03_secretary_saypanicatsightofhitman_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_SayPanicAtSightOfHitman_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M03_M03_Secretary_RunToWaypointState_run_Frame;
typedef char check_m03_m03_secretary_runtowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_RunToWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Secretary_RunToHideSpotState_run_Frame;
typedef char check_m03_m03_secretary_runtohidespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_RunToHideSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M03_M03_Secretary_LeanOnRailState_run_Frame;
typedef char check_m03_m03_secretary_leanonrailstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_LeanOnRailState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Secretary_CryOverDeadFriendState_run_Frame;
typedef char check_m03_m03_secretary_cryoverdeadfriendstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_CryOverDeadFriendState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Secretary_PanicAtHitmanState_run_Frame;
typedef char check_m03_m03_secretary_panicathitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_PanicAtHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    v3 targetPosition;
    u8 unknown24[4];
    v3 destination;
} M03_M03_Secretary_RunToSingerState_run_Frame;
typedef char check_m03_m03_secretary_runtosingerstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_RunToSingerState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 tripBackEndFrame;
    u8 unknown15[3];
    v3 targetPosition;
    u8 unknown24[4];
    v3 destination;
} M03_M03_Secretary_TripAndStandUpState_run_Frame;
typedef char check_m03_m03_secretary_tripandstandupstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_TripAndStandUpState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitResult;
    u8 unknown15[3];
    s32 walkResult;
} M03_M03_Secretary_SitDownState_run_Frame;
typedef char check_m03_m03_secretary_sitdownstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Secretary_SitDownState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToLocation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToObjectRelativePosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDelayedMessageInFork_fc;
extern const STATECONTROLLER Alllevels_Basefunc_DelayedCommandState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FetchLevelCoverList_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetScriptPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
extern anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M03_M03_Secretary_RunToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToWaypointState_run_fc;
const STATECONTROLLER M03_M03_Secretary_RunToWaypointState;
const FUNCTIONCONTROLLER M03_M03_Secretary_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_ChooseApproachPosition_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_StartProtectForever_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToHideSpotState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToHideSpotState_run_fc;
const STATECONTROLLER M03_M03_Secretary_RunToHideSpotState;
const FUNCTIONCONTROLLER M03_M03_Secretary_LeanOnRailState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_LeanOnRailState_run_fc;
const STATECONTROLLER M03_M03_Secretary_LeanOnRailState;
const FUNCTIONCONTROLLER M03_M03_Secretary_HandleDeath_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_SayPanicAtSightOfHitman_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_SayApplause_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_CryOverDeadFriendState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_CryOverDeadFriendState_run_fc;
const STATECONTROLLER M03_M03_Secretary_CryOverDeadFriendState;
const FUNCTIONCONTROLLER M03_M03_Secretary_OnStandUp_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_PanicAtHitmanState_run_fc;
const STATECONTROLLER M03_M03_Secretary_PanicAtHitmanState;
const FUNCTIONCONTROLLER M03_M03_Secretary_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToSingerState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToSingerState_run_fc;
const STATECONTROLLER M03_M03_Secretary_RunToSingerState;
const STATECONTROLLER M03_M03_Secretary_root;
const FUNCTIONCONTROLLER M03_M03_Secretary_SendSecretaryCoolEvent_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_SendProtectForeverEvent_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_SendRunningToSingerEvent_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_SendSecretaryStandingEvent_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_PlaySeatedAnimation_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_TripAndStandUpState_run_fc;
const STATECONTROLLER M03_M03_Secretary_TripAndStandUpState;
const FUNCTIONCONTROLLER M03_M03_Secretary_SitDownState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Secretary_SitDownState_run_fc;
const STATECONTROLLER M03_M03_Secretary_SitDownState;
f32 M03_M03_Secretary_RunToWaypointState_enter(ScriptState *pSS);
f32 M03_M03_Secretary_RunToWaypointState_run(ScriptState *pSS);
f32 M03_M03_Secretary_root_enter(ScriptState *pSS);
f32 M03_M03_Secretary_ChooseApproachPosition(ScriptState *pSS);
f32 M03_M03_Secretary_StartProtectForever(ScriptState *pSS);
f32 M03_M03_Secretary_RunToHideSpotState_enter(ScriptState *pSS);
f32 M03_M03_Secretary_RunToHideSpotState_run(ScriptState *pSS);
void M03_M03_Secretary_Imports(ScriptState *pSS);
f32 M03_M03_Secretary_LeanOnRailState_destroy(ScriptState *pSS);
f32 M03_M03_Secretary_LeanOnRailState_run(ScriptState *pSS);
void M03_M03_Secretary_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_on_evm03_hitmaninsecretaryroom(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_on_evm03_secrerarygetup(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_on_evm03_secretaryapplaudactor(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_on_evm03_singerdead(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Secretary_HandleDeath(ScriptState *pSS);
f32 M03_M03_Secretary_SayPanicAtSightOfHitman(ScriptState *pSS);
f32 M03_M03_Secretary_SayApplause(ScriptState *pSS);
f32 M03_M03_Secretary_CryOverDeadFriendState_enter(ScriptState *pSS);
void M03_M03_Secretary_CryOverDeadFriendState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_CryOverDeadFriendState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Secretary_CryOverDeadFriendState_run(ScriptState *pSS);
f32 M03_M03_Secretary_OnStandUp(ScriptState *pSS);
void M03_M03_Secretary_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Secretary_PanicAtHitmanState_run(ScriptState *pSS);
f32 M03_M03_Secretary_root_run(ScriptState *pSS);
f32 M03_M03_Secretary_RunToSingerState_enter(ScriptState *pSS);
void M03_M03_Secretary_RunToSingerState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_RunToSingerState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_RunToSingerState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Secretary_RunToSingerState_run(ScriptState *pSS);
void M03_M03_Secretary_StaticImports(ScriptState *pSS);
void M03_M03_Secretary_Initialize(void);
f32 M03_M03_Secretary_SendSecretaryCoolEvent(ScriptState *pSS);
f32 M03_M03_Secretary_SendProtectForeverEvent(ScriptState *pSS);
f32 M03_M03_Secretary_SendRunningToSingerEvent(ScriptState *pSS);
f32 M03_M03_Secretary_SendSecretaryStandingEvent(ScriptState *pSS);
f32 M03_M03_Secretary_PlaySeatedAnimation(ScriptState *pSS);
void M03_M03_Secretary_TripAndStandUpState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Secretary_TripAndStandUpState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Secretary_TripAndStandUpState_run(ScriptState *pSS);
void M03_M03_Secretary_UnpackResources(ScriptState *pSS);
void M03_M03_Secretary_UnpackStaticResources(ScriptState *pSS);
f32 M03_M03_Secretary_SitDownState_enter(ScriptState *pSS);
f32 M03_M03_Secretary_SitDownState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Secretary_functions[] = {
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
    &M03_M03_Secretary_HandleDeath_fc,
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
    &M03_M03_Secretary_PlaySeatedAnimation_fc,
    &Alllevels_Human_DisableUpperBodyHoldAnimations_fc,
    &M03_M03_Secretary_OnStandUp_fc,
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
    &M03_M03_Secretary_SendRunningToSingerEvent_fc,
    &M03_M03_Secretary_SendProtectForeverEvent_fc,
    &M03_M03_Secretary_StartProtectForever_fc,
    &M03_M03_Secretary_SayApplause_fc,
};
static const STATECONTROLLER *const M03_M03_Secretary_virtual_states[] = {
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
    &M03_M03_Secretary_LeanOnRailState,
    &M03_M03_Secretary_PanicAtHitmanState,
    &M03_M03_Secretary_TripAndStandUpState,
    &M03_M03_Secretary_CryOverDeadFriendState,
};
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToWaypointState_enter_fc = { M03_M03_Secretary_RunToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToWaypointState_run_fc = { M03_M03_Secretary_RunToWaypointState_run, sizeof(M03_M03_Secretary_RunToWaypointState_run_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_RunToWaypointState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_root_enter_fc = { M03_M03_Secretary_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_ChooseApproachPosition_fc = { M03_M03_Secretary_ChooseApproachPosition, sizeof(M03_M03_Secretary_ChooseApproachPosition_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_ChooseApproachPosition_Frame, bestDist), 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_StartProtectForever_fc = { M03_M03_Secretary_StartProtectForever, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToHideSpotState_enter_fc = { M03_M03_Secretary_RunToHideSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToHideSpotState_run_fc = { M03_M03_Secretary_RunToHideSpotState_run, sizeof(M03_M03_Secretary_RunToHideSpotState_run_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_RunToHideSpotState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_LeanOnRailState_destroy_fc = { M03_M03_Secretary_LeanOnRailState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_LeanOnRailState_run_fc = { M03_M03_Secretary_LeanOnRailState_run, sizeof(M03_M03_Secretary_LeanOnRailState_run_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_LeanOnRailState_run_Frame, walkResult), 0 };
static unsigned short M03_M03_Secretary_HandleDeath_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M03_M03_Secretary_HandleDeath_Frame, deathEvent), SC_MEMBER_END(M03_M03_Secretary_HandleDeath_Frame, deathEvent.pData), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Secretary_HandleDeath_fc = { M03_M03_Secretary_HandleDeath, sizeof(M03_M03_Secretary_HandleDeath_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_HandleDeath_Frame, deathEvent), M03_M03_Secretary_HandleDeath_fc_strings };
const FUNCTIONCONTROLLER M03_M03_Secretary_SayPanicAtSightOfHitman_fc = { M03_M03_Secretary_SayPanicAtSightOfHitman, sizeof(M03_M03_Secretary_SayPanicAtSightOfHitman_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_SayPanicAtSightOfHitman_Frame, resultA), 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_SayApplause_fc = { M03_M03_Secretary_SayApplause, sizeof(M03_M03_Secretary_SayApplause_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_SayApplause_Frame, speechRoll), 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_CryOverDeadFriendState_enter_fc = { M03_M03_Secretary_CryOverDeadFriendState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_CryOverDeadFriendState_run_fc = { M03_M03_Secretary_CryOverDeadFriendState_run, sizeof(M03_M03_Secretary_CryOverDeadFriendState_run_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_CryOverDeadFriendState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_OnStandUp_fc = { M03_M03_Secretary_OnStandUp, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_PanicAtHitmanState_run_fc = { M03_M03_Secretary_PanicAtHitmanState_run, sizeof(M03_M03_Secretary_PanicAtHitmanState_run_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_PanicAtHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_root_run_fc = { M03_M03_Secretary_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToSingerState_enter_fc = { M03_M03_Secretary_RunToSingerState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_RunToSingerState_run_fc = { M03_M03_Secretary_RunToSingerState_run, sizeof(M03_M03_Secretary_RunToSingerState_run_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_RunToSingerState_run_Frame, unknown14), 0 };
static unsigned short M03_M03_Secretary_SendSecretaryCoolEvent_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M03_M03_Secretary_SendSecretaryCoolEvent_Frame, event), SC_MEMBER_END(M03_M03_Secretary_SendSecretaryCoolEvent_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Secretary_SendSecretaryCoolEvent_fc = { M03_M03_Secretary_SendSecretaryCoolEvent, sizeof(M03_M03_Secretary_SendSecretaryCoolEvent_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_SendSecretaryCoolEvent_Frame, event), M03_M03_Secretary_SendSecretaryCoolEvent_fc_strings };
static unsigned short M03_M03_Secretary_SendProtectForeverEvent_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M03_M03_Secretary_SendProtectForeverEvent_Frame, event), SC_MEMBER_END(M03_M03_Secretary_SendProtectForeverEvent_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Secretary_SendProtectForeverEvent_fc = { M03_M03_Secretary_SendProtectForeverEvent, sizeof(M03_M03_Secretary_SendProtectForeverEvent_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_SendProtectForeverEvent_Frame, event), M03_M03_Secretary_SendProtectForeverEvent_fc_strings };
static unsigned short M03_M03_Secretary_SendRunningToSingerEvent_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M03_M03_Secretary_SendRunningToSingerEvent_Frame, event), SC_MEMBER_END(M03_M03_Secretary_SendRunningToSingerEvent_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Secretary_SendRunningToSingerEvent_fc = { M03_M03_Secretary_SendRunningToSingerEvent, sizeof(M03_M03_Secretary_SendRunningToSingerEvent_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_SendRunningToSingerEvent_Frame, event), M03_M03_Secretary_SendRunningToSingerEvent_fc_strings };
static unsigned short M03_M03_Secretary_SendSecretaryStandingEvent_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M03_M03_Secretary_SendSecretaryStandingEvent_Frame, event), SC_MEMBER_END(M03_M03_Secretary_SendSecretaryStandingEvent_Frame, event.pData), FIXUP_END };
const FUNCTIONCONTROLLER M03_M03_Secretary_SendSecretaryStandingEvent_fc = { M03_M03_Secretary_SendSecretaryStandingEvent, sizeof(M03_M03_Secretary_SendSecretaryStandingEvent_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_SendSecretaryStandingEvent_Frame, event), M03_M03_Secretary_SendSecretaryStandingEvent_fc_strings };
const FUNCTIONCONTROLLER M03_M03_Secretary_PlaySeatedAnimation_fc = { M03_M03_Secretary_PlaySeatedAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_TripAndStandUpState_run_fc = { M03_M03_Secretary_TripAndStandUpState_run, sizeof(M03_M03_Secretary_TripAndStandUpState_run_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_TripAndStandUpState_run_Frame, tripBackEndFrame), 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_SitDownState_enter_fc = { M03_M03_Secretary_SitDownState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Secretary_SitDownState_run_fc = { M03_M03_Secretary_SitDownState_run, sizeof(M03_M03_Secretary_SitDownState_run_Frame), SC_LOCALS_SIZE(M03_M03_Secretary_SitDownState_run_Frame, sitResult), 0 };
const STATECONTROLLER M03_M03_Secretary_root = { &M03_M03_Secretary_root_run_fc, &M03_M03_Secretary_root_enter_fc, 0, 0, M03_M03_Secretary_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Secretary_RunToWaypointState = { &M03_M03_Secretary_RunToWaypointState_run_fc, &M03_M03_Secretary_RunToWaypointState_enter_fc, 0, 0, M03_M03_Secretary_functions, 2, 5, &M03_M03_Secretary_root, 0 };
const STATECONTROLLER M03_M03_Secretary_RunToHideSpotState = { &M03_M03_Secretary_RunToHideSpotState_run_fc, &M03_M03_Secretary_RunToHideSpotState_enter_fc, 0, 0, M03_M03_Secretary_functions, 2, 5, &M03_M03_Secretary_root, 0 };
const STATECONTROLLER M03_M03_Secretary_LeanOnRailState = { &M03_M03_Secretary_LeanOnRailState_run_fc, 0, &M03_M03_Secretary_LeanOnRailState_destroy_fc, 0, M03_M03_Secretary_functions, 2, 5, &M03_M03_Secretary_root, 0 };
const STATECONTROLLER M03_M03_Secretary_CryOverDeadFriendState = { &M03_M03_Secretary_CryOverDeadFriendState_run_fc, &M03_M03_Secretary_CryOverDeadFriendState_enter_fc, 0, M03_M03_Secretary_CryOverDeadFriendState_messages, M03_M03_Secretary_functions, 2, 5, &M03_M03_Secretary_root, 0 };
const STATECONTROLLER M03_M03_Secretary_PanicAtHitmanState = { &M03_M03_Secretary_PanicAtHitmanState_run_fc, 0, 0, 0, M03_M03_Secretary_functions, 2, 5, &M03_M03_Secretary_root, 0 };
const STATECONTROLLER M03_M03_Secretary_RunToSingerState = { &M03_M03_Secretary_RunToSingerState_run_fc, &M03_M03_Secretary_RunToSingerState_enter_fc, 0, M03_M03_Secretary_RunToSingerState_messages, M03_M03_Secretary_functions, 2, 5, &M03_M03_Secretary_root, 0 };
const STATECONTROLLER M03_M03_Secretary_TripAndStandUpState = { &M03_M03_Secretary_TripAndStandUpState_run_fc, 0, 0, M03_M03_Secretary_TripAndStandUpState_messages, M03_M03_Secretary_functions, 2, 5, &M03_M03_Secretary_root, 0 };
const STATECONTROLLER M03_M03_Secretary_SitDownState = { &M03_M03_Secretary_SitDownState_run_fc, &M03_M03_Secretary_SitDownState_enter_fc, 0, 0, M03_M03_Secretary_functions, 2, 5, &M03_M03_Secretary_root, 0 };
static const SCRIPTIMPORT M03_M03_Secretary_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Secretary_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M03_M03_Secretary = {
    "M03_M03_Secretary",
    sizeof(M03_M03_Secretary_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M03_M03_Secretary_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Secretary_virtual_states,
    M03_M03_Secretary_ProcessMessage,
    M03_M03_Secretary_Initialize,
    M03_M03_Secretary_statics,
    M03_M03_Secretary_Imports,
    M03_M03_Secretary_StaticImports,
    M03_M03_Secretary_UnpackResources,
    M03_M03_Secretary_UnpackStaticResources,
    M03_M03_Secretary_properties
};

f32 M03_M03_Secretary_RunToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Secretary_Variables *pScriptVariables;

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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Secretary_RunToWaypointState_run_Children;

f32 M03_M03_Secretary_RunToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Secretary_RunToWaypointState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Secretary_RunToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_RunToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_RunToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
        {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)(SC_POINTER_TYPED_WORD(const STATECONTROLLER *))*(SC_POINTER_TYPED_WORD(const STATECONTROLLER *)*)&pScriptVariables->actorTarget;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M03_M03_Secretary_CryOverDeadFriendState;
        frame->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next)->result;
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

f32 M03_M03_Secretary_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;
    M03_M03_Secretary_Variables *pScriptVariables;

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
        pScriptVariables->secretaryRunOutAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Secretary_Run_Out");
        pScriptVariables->idleClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Secretary_Hurray");
        pScriptVariables->uBCryingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/UB_Crying");
        pScriptVariables->tripBack = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Push/Trip_Back");
        pScriptVariables->standUp = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Crouch_Rise/From_Stomach_Fast");
        pScriptVariables->leanOnRailStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Lean_On_Rail_Start");
        pScriptVariables->leanOnRailLoopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Lean_On_Rail_Loop");
        pScriptVariables->leanOnRailEndAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Lean_On_Rail_End");
        pScriptVariables->deadline = 0.0f;
        pScriptVariables->hasApplauded = 0;
        pScriptVariables->protectingForever = 0;
        pScriptVariables->armedResponse = 0;
        pScriptVariables->ignoreNotoriety = 1;
        pScriptVariables->civilianPerception = 1;
        pScriptVariables->idleState = &M03_M03_Secretary_SitDownState;
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_deactivate, NULL, self);
        if (!__ob_rt_check_timeout(pSS, 3)) {
            break;
        }
        return 0.0f;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_ChooseApproachPosition(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 resultPos;
        f32 bestDist;
        f32 candDist;
        REF actorCopy;
        REF targetCopy;
        v3 bestPos;
        v3 debugTopPos;
        v3 targetDir;
        v3 sideOffset;
        v3 candidatePos;
        v3 targetPos;
    } ApproachPosFrame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Secretary_Variables *vars = pSS->m_pScriptVariables;
    ApproachPosFrame *frame = (ApproachPosFrame *)pFrame;
    volatile ApproachPosFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (200.0f < ScriptImports.Scene__Getdistancebetweenobjects(vars->actorTarget, vars->vantagePoint)) {
            vframe->targetCopy = vars->actorTarget;
            ScriptImports.Zgeom__Getposdir(vframe->targetCopy, &frame->targetPos, &frame->targetDir);
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -100.0f);
            frame->resultPos = *(const volatile v3 *)&frame->targetPos;
            break;
        }
        vframe->targetCopy = vars->vantagePoint;
        ScriptImports.Zgeom__Getposdir(vframe->targetCopy, &frame->targetPos, &frame->targetDir);
        vframe->sideOffset.z = vframe->targetDir.x;
        vframe->sideOffset.x = vframe->targetDir.z;
        vframe->sideOffset.y = vframe->targetDir.y;
        vframe->sideOffset.z = -vframe->sideOffset.z;
        ScriptImports.Math__Vscalar(&frame->sideOffset, &frame->sideOffset, 75.0f);
        ScriptImports.Math__Vadd(&frame->candidatePos, &frame->targetPos, &frame->sideOffset);
        vframe->bestDist = 0.0f;
        vframe->candDist = 0.0f;
        vframe->candDist = ScriptImports.Scene__Getdistancebetweenobjects(vars->actorTarget, vars->vantagePoint);
        if (vframe->candDist > vframe->bestDist) {
            vframe->bestDist = vframe->candDist;
            vframe->bestPos = *(const volatile v3 *)&frame->targetPos;
            vframe->debugTopPos = *(const volatile v3 *)&frame->bestPos;
            vframe->debugTopPos.y += 150.0f;
            ScriptImports.Debugfunctions__Displaypermanentscriptlinefrompos(&frame->bestPos, &frame->debugTopPos, -1);
        }
        vframe->actorCopy = vars->actorTarget;
        vframe->candDist = ScriptImports.Zgeom__Getdistancetopos(vframe->actorCopy, &frame->candidatePos);
        if (vframe->bestDist < 100.0f && vframe->candDist > vframe->bestDist) {
            vframe->bestDist = vframe->candDist;
            vframe->bestPos = *(const volatile v3 *)&frame->candidatePos;
            vframe->debugTopPos = *(const volatile v3 *)&frame->bestPos;
            vframe->debugTopPos.y += 150.0f;
            ScriptImports.Debugfunctions__Displaypermanentscriptlinefrompos(&frame->bestPos, &frame->debugTopPos, -1);
        }
        ScriptImports.Math__Vneg(&frame->sideOffset);
        ScriptImports.Math__Vadd(&frame->candidatePos, &frame->targetPos, &frame->sideOffset);
        vframe->candDist = ScriptImports.Zgeom__Getdistancetopos(vframe->actorCopy, &frame->candidatePos);
        if (vframe->bestDist < 100.0f && vframe->candDist > vframe->bestDist) {
            vframe->bestDist = vframe->candDist;
            vframe->bestPos = *(const volatile v3 *)&frame->candidatePos;
            vframe->debugTopPos = *(const volatile v3 *)&frame->bestPos;
            vframe->debugTopPos.y += 150.0f;
            ScriptImports.Debugfunctions__Displaypermanentscriptlinefrompos(&frame->bestPos, &frame->debugTopPos, -1);
        }
        frame->resultPos = *(const volatile v3 *)&frame->bestPos;
        break;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_SetScriptPriority_Frame Alllevels_Perceptionconverter_SetScriptPriority;
    M03_M03_Secretary_SendProtectForeverEvent_Frame M03_M03_Secretary_SendProtectForeverEvent;
} M03_M03_Secretary_StartProtectForever_Children;

f32 M03_M03_Secretary_StartProtectForever(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u16 runOutAnimation;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_StartProtectForever_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_StartProtectForever_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetScriptPriority_Frame *)pFrame->m_pNextVariables)->priority = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->perception.type = ePerceptionType_CorpseVisible;
        pScriptVariables->perception.level = eInterestlevel_Threatening;
        if (pScriptVariables->actorFlags & HUMAN_FLAG_IGNORES_RESERVATIONS) {
            runOutAnimation = pScriptVariables->secretaryRunOutAnim;
            pScriptVariables->getUpAnim = runOutAnimation;
            pScriptVariables->getUpFastAnim = runOutAnimation;
        }
        pScriptVariables->protectingForever = 1;
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Secretary_SendProtectForeverEvent_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_RunToHideSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Secretary_RunToHideSpotState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Secretary_RunToHideSpotState_run_Children;

f32 M03_M03_Secretary_RunToHideSpotState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeActorsInside[SC_MEMBER_OFFSET(M03_M03_Secretary_Variables, secretaryFlags) + 0x1];
        s8 actorsInside;
        u8 beforeHideSpot[SC_MEMBER_OFFSET(M03_M03_Secretary_Variables, hideSpot) - (SC_MEMBER_OFFSET(M03_M03_Secretary_Variables, secretaryFlags) + 0x2)];
        REF hideSpot;
    } SecretaryVariables;
    typedef char check_secretary_variables[(sizeof(void *) != 4 || sizeof(SecretaryVariables) == 0x2A0) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 walkResult;
    } SecretaryFrame;
    typedef char check_secretary_frame[(sizeof(void *) != 4 || sizeof(SecretaryFrame) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_arguments[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        anim clip;
    } PlayAnimationArguments;
    typedef char check_play_animation_arguments[(sizeof(void *) != 4 || sizeof(PlayAnimationArguments) == 0x1C) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M03_M03_Secretary_RunToHideSpotState_run_Children),
        OncePlaybackMode = 1,
        LoopPlaybackMode = 5 };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    SecretaryVariables *variables;
    volatile SecretaryFrame *secretary;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    secretary = (volatile SecretaryFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile InteractionArguments *walk = (volatile InteractionArguments *)pFrame->m_pNextVariables;
        walk->target = variables->hideSpot;
        walk->callback = NULL;
        walk->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile PlayAnimationArguments *animation;
        secretary->walkResult = ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        animation = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
        animation->playbackMode = OncePlaybackMode;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile PlayAnimationArguments *animation = (volatile PlayAnimationArguments *)pFrame->m_pNextVariables;
        animation->clip = Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
        animation->playbackMode = LoopPlaybackMode;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
    case 5:
    case 6:
    case 8:
        if (variables->actorsInside <= 0) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7:
            pFrame->m_lFunctionIndex = 8;
            return 1.0f;
        }
    case 9:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Secretary_SitDownState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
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

void M03_M03_Secretary_Imports(ScriptState *pSS) {
    M03_M03_Secretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->actorTarget, sizeof(pScriptVariables->actorTarget));
    SF.Input(&pScriptVariables->escapeWaypoint, sizeof(pScriptVariables->escapeWaypoint));
    SF.Input(&pScriptVariables->watchedArea, sizeof(pScriptVariables->watchedArea));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->hideSpot, sizeof(pScriptVariables->hideSpot));
    SF.Input(&pScriptVariables->vantagePoint, sizeof(pScriptVariables->vantagePoint));
    SF.Input(&pScriptVariables->state3NextState, sizeof(pScriptVariables->state3NextState));
    SF.Input(&pScriptVariables->allowedSuit, sizeof(pScriptVariables->allowedSuit));
    SF.Input(&pScriptVariables->importedRef2C0, sizeof(pScriptVariables->importedRef2C0));
    SF.Input(&pScriptVariables->cameraTarget, sizeof(pScriptVariables->cameraTarget));
    SF.Input(&pScriptVariables->cameraAnchor, sizeof(pScriptVariables->cameraAnchor));
    SF.Input(&pScriptVariables->listeners, sizeof(pScriptVariables->listeners));
}

f32 M03_M03_Secretary_LeanOnRailState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->deadline = 0.0f;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Secretary_LeanOnRailState_run_Children;

f32 M03_M03_Secretary_LeanOnRailState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Secretary_LeanOnRailState_run_Frame *vframe;
    LocalVarEntry *child;
    u16 animationClip;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Secretary_LeanOnRailState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_LeanOnRailState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_LeanOnRailState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state3NextState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->leanOnRailStartAnim;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = pScriptVariables->leanOnRailLoopAnim;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 4:
        animationClip = pScriptVariables->leanOnRailLoopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        animationClip = pScriptVariables->leanOnRailLoopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        animationClip = pScriptVariables->leanOnRailEndAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Secretary_SitDownState;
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

void M03_M03_Secretary_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Secretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->actorsInside = pScriptVariables->actorsInside + 1;
}

void M03_M03_Secretary_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Secretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->actorsInside = pScriptVariables->actorsInside - 1;
}

void M03_M03_Secretary_on_evm03_hitmaninsecretaryroom(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Secretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((pScriptVariables->perception.level == eInterestlevel_Neutral) && (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() != pScriptVariables->allowedSuit)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Secretary_PanicAtHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Secretary_on_evm03_secrerarygetup(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Secretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        pScriptVariables->deadline = ScriptImports.Engine__Gettime();
    }
}

void M03_M03_Secretary_on_evm03_secretaryapplaudactor(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(M03_M03_Secretary_SayApplause_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 2, &M03_M03_Secretary_SayApplause_fc);
    SF.Free(callFrame);
}

void M03_M03_Secretary_on_evm03_singerdead(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *callFrame;

    callFrame = SF.Alloc(sizeof(LocalVarEntry));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, callFrame, 3, &M03_M03_Secretary_StartProtectForever_fc);
    SF.Free(callFrame);
}

void M03_M03_Secretary_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

    const M03_M03_Secretary_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    LocalVarEntry *frame = SF.Alloc(sizeof(LocalVarEntry));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_CorpseVisible && perception->source == vars->actorTarget) {
        __ob_rt_call(pSS, frame, 5, &M03_M03_Secretary_StartProtectForever_fc);
    } else if ((u32)(perception->level - 4) < 2U) {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

f32 M03_M03_Secretary_HandleDeath(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT deathEvent;
    } DeathFrame;
    typedef char check_death_frame[(sizeof(void *) != 4 || sizeof(DeathFrame) == 0x1C) ? 1 : -1];
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    M03_M03_Secretary_Variables *variables;
    DeathFrame *frame;
    REF rThis;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (DeathFrame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        allocated = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        rThis = pSS->m_rThis;
        SF.SendCommand(rThis, MSG_deactivate, NULL, rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        frame->deathEvent.pData = NULL;
        frame->deathEvent.zmsg = MSG_evm03_secretarydead;
        ScriptImports.Zlist__Sendeventtolist_with_event(variables->listeners, frame->deathEvent);
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_HandleDeath_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_SayPanicAtSightOfHitman(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 resultA;
        s32 resultB;
        s32 resultC;
        volatile f32 speechRoll;
    } PanicSpeechFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speech;
    } PlaySpeechArguments;
    typedef char check_sec_panic_layout[(sizeof(void *) != 4 || (sizeof(PanicSpeechFrame) == 0x24 && sizeof(PlaySpeechArguments) == 0x1c)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PanicSpeechFrame *frame = (PanicSpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(PlaySpeechArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(PlaySpeechArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->speechRoll = ScriptImports.Engine__Random() * 3.0f;
        if (frame->speechRoll < 2.0f) {
            if (frame->speechRoll < 1.0f) {
                ((PlaySpeechArguments *)pFrame->m_pNextVariables)->speech =
                    "/M03/Oneliners/EmSecPanicsSightOfHM/03_ESPSOHM_01EmSec";
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            } else {
                ((PlaySpeechArguments *)pFrame->m_pNextVariables)->speech =
                    "/M03/Oneliners/EmSecPanicsSightOfHM/03_ESPSOHM_02EmSec";
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
        } else {
            ((PlaySpeechArguments *)pFrame->m_pNextVariables)->speech =
                "/M03/Oneliners/EmSecPanicsSightOfHM/03_ESPSOHM_03EmSec";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->resultA = ((const PlaySpeechArguments *)pFrame->m_pNextVariables)->result;
        break;
    case 3:
        frame->resultB = ((const PlaySpeechArguments *)pFrame->m_pNextVariables)->result;
        break;
    case 4:
        frame->resultC = ((const PlaySpeechArguments *)pFrame->m_pNextVariables)->result;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_SayApplause(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 speechRoll;
    } ApplaudFrame;

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Secretary_Variables *vars = pSS->m_pScriptVariables;
    ApplaudFrame *frame = (ApplaudFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        vars->hasApplauded = 1;
        frame->speechRoll = ScriptImports.Engine__Random() * 3.0f;
        if (frame->speechRoll < 2.0f) {
            if (frame->speechRoll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/SecretaryApplaudActor/M03_SAA_01EmSec");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/SecretaryApplaudActor/M03_SAA_02EmSec");
            }
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M03/Oneliners/SecretaryApplaudActor/M03_SAA_03EmSec");
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_CryOverDeadFriendState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_SendSecretaryStandingEvent_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_SendSecretaryStandingEvent_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_activate, NULL, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Secretary_SendSecretaryStandingEvent_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Secretary_CryOverDeadFriendState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *event = pData;
    M03_M03_Secretary_Variables *variables = pSS->m_pScriptVariables;

    if (event->type == ePerceptionType_CorpseVisible && event->source == variables->actorTarget) {
        variables->perception.type = event->type;
        variables->perception.level = eInterestlevel_Threatening;
        return;
    }
    if ((u32)(event->level - eInterestlevel_Threatening) < 2U) {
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

void M03_M03_Secretary_CryOverDeadFriendState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Secretary_CryOverDeadFriendState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M03_M03_Secretary_CryOverDeadFriendState_run_Children;

f32 M03_M03_Secretary_CryOverDeadFriendState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Secretary_CryOverDeadFriendState_run_Frame *frame;
    volatile M03_M03_Secretary_CryOverDeadFriendState_run_Frame *vframe;
    volatile Alllevels_Basefunc_StartEventCamera_Frame *next;
    LocalVarEntry *child;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Secretary_CryOverDeadFriendState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Secretary_CryOverDeadFriendState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_CryOverDeadFriendState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_CryOverDeadFriendState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)pFrame->m_pNextVariables;
        next->subject = pSS->m_rThis;
        next->type = eEventCameraType_FrontView;
        next->priority = 1;
        next->duration = 4.0f;
        next->lookAt = 0;
        __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
        return SC_CONTINUE;
    case 2:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)pScriptVariables->actorTarget;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnResult = (vframe->turnResult & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = pScriptVariables->uBCryingAnim;
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
    case 6:
    case 8:
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/EmSecReactsDeadFriend/M03_ESRDF_02EmSec");
        pFrame->m_lFunctionIndex = 8;
        return 14.0f;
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

typedef union {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    LocalVarEntry header;
} M03_M03_Secretary_OnStandUp_Children;

f32 M03_M03_Secretary_OnStandUp(ScriptState *pSS) {
    volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_OnStandUp_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_OnStandUp_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->secretaryFlags & 1) {
            next = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables;
            next->subject = pScriptVariables->cameraTarget;
            next->lookAt = pScriptVariables->cameraAnchor;
            next->priority = 1;
            next->duration = 4.5f;
            next->position = eEventCameraPosition_DefaultPosition;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->deadline = 0.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnStandUp_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Secretary_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M03_M03_Secretary_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_evm03_hitmaninsecretaryroom:
        M03_M03_Secretary_on_evm03_hitmaninsecretaryroom(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M03_M03_Secretary_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_evm03_singerdead:
        M03_M03_Secretary_on_evm03_singerdead(pSS, msg, pData);
        return;
    case MSG_evm03_secrerarygetup:
        M03_M03_Secretary_on_evm03_secrerarygetup(pSS, msg, pData);
        return;
    case MSG_evm03_secretaryapplaudactor:
        M03_M03_Secretary_on_evm03_secretaryapplaudactor(pSS, msg, pData);
        return;
    case MSG_perception:
        M03_M03_Secretary_on_perception(pSS, msg, pData);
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
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M03_M03_Secretary_SayPanicAtSightOfHitman_Frame M03_M03_Secretary_SayPanicAtSightOfHitman;
    M03_M03_Secretary_SendSecretaryStandingEvent_Frame M03_M03_Secretary_SendSecretaryStandingEvent;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Secretary_PanicAtHitmanState_run_Children;

f32 M03_M03_Secretary_PanicAtHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Secretary_PanicAtHitmanState_run_Frame *frame;
    volatile M03_M03_Secretary_PanicAtHitmanState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Secretary_PanicAtHitmanState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Secretary_PanicAtHitmanState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_PanicAtHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_PanicAtHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnResult = (vframe->turnResult & 0xFE) | ((u8)((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 3:
        *(volatile u16 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = (u16)Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
        __ob_rt_call(pSS, pFrame, 5, &M03_M03_Secretary_SayPanicAtSightOfHitman_fc);
        return SC_CONTINUE;
    case 5:
        __ob_rt_call(pSS, pFrame, 6, &M03_M03_Secretary_SendSecretaryStandingEvent_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_FleeFromThreatState;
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

f32 M03_M03_Secretary_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Secretary_root_enter_fc);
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

f32 M03_M03_Secretary_RunToSingerState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Secretary_RunToWaypointState;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Secretary_RunToSingerState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideenter_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Secretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->area == pScriptVariables->watchedArea) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Secretary_TripAndStandUpState;
        __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Secretary_RunToSingerState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } StopLookArguments;

    M03_M03_Secretary_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    Alllevels_Perceptionconverter_SetScriptPriority_Frame *frame = SF.Alloc(sizeof(StopLookArguments));
    ePerceptionType type;
    if (frame == NULL) {
        ZDebugBreak();
    }
    type = perception->type;
    if (type == ePerceptionType_CorpseVisible && perception->source == vars->actorTarget) {
        frame->priority = 0;
        __ob_rt_call(pSS, &frame->header, 8, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
        vars->perception.type = type;
        vars->perception.level = eInterestlevel_Threatening;
    } else if ((u32)(perception->level - 4) < 2U) {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M03_M03_Secretary_RunToSingerState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M03_M03_Secretary_RunToSingerState_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_perception:
        M03_M03_Secretary_RunToSingerState_on_perception(pSS, MSG_perception, pData);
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
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    M03_M03_Secretary_ChooseApproachPosition_Frame M03_M03_Secretary_ChooseApproachPosition;
    M03_M03_Secretary_SendRunningToSingerEvent_Frame M03_M03_Secretary_SendRunningToSingerEvent;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Secretary_RunToSingerState_run_Children;

f32 M03_M03_Secretary_RunToSingerState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord waypointResult;
        v3 targetPosition;
        ScriptArgumentWord walkResult;
        v3 destination;
    } SecretaryFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceWaypoint : 1;
        u8 : 7;
        uptr waypoint;
        const FUNCTIONCONTROLLER *followUp;
    } WaypointArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } WalkArguments;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    SecretaryFrame *secretary;
    const M03_M03_Secretary_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    secretary = (SecretaryFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_RunToSingerState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_RunToSingerState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Secretary_SendRunningToSingerEvent_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = variables->escapeWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 0;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile SecretaryFrame *)secretary)->waypointResult =
            ((volatile WaypointArguments *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 4, &M03_M03_Secretary_ChooseApproachPosition_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile SecretaryFrame *)secretary)->targetPosition =
            ((M03_M03_Secretary_ChooseApproachPosition_Frame *)pFrame->m_pNextVariables)->resultPos;
        ((volatile SecretaryFrame *)secretary)->destination = ((volatile SecretaryFrame *)secretary)->targetPosition;
        {
            volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *args = (volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
            args->targetPos = ((volatile SecretaryFrame *)secretary)->destination;
            args->followUp = NULL;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 5:
        secretary->walkResult = ((const WalkArguments *)pFrame->m_pNextVariables)->result;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Secretary_CryOverDeadFriendState;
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

void M03_M03_Secretary_StaticImports(ScriptState *pSS) {
}

void M03_M03_Secretary_Initialize(void) {
}

f32 M03_M03_Secretary_SendSecretaryCoolEvent(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT event;
    } EventFrame;
    void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
        &ScriptImports.Zlist__Sendeventtolist_with_event;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Secretary_Variables *variables = pSS->m_pScriptVariables;
    EventFrame *frame = (EventFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_evm03_secretarysecretarycool;
        (*sendEventToList)(variables->listeners, frame->event);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_SendProtectForeverEvent(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT event;
    } EventFrame;
    void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
        &ScriptImports.Zlist__Sendeventtolist_with_event;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Secretary_Variables *variables = pSS->m_pScriptVariables;
    EventFrame *frame = (EventFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_evm03_secretaryprotectforever;
        (*sendEventToList)(variables->listeners, frame->event);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_SendRunningToSingerEvent(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT event;
    } EventFrame;
    void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
        &ScriptImports.Zlist__Sendeventtolist_with_event;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Secretary_Variables *variables = pSS->m_pScriptVariables;
    EventFrame *frame = (EventFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_evm03_secretaryrunningtosinger;
        (*sendEventToList)(variables->listeners, frame->event);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_SendSecretaryStandingEvent(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile ZSC_EVENT event;
    } EventFrame;
    void (*const *sendEventToList)(REF rList, ScriptEventArgument event) =
        &ScriptImports.Zlist__Sendeventtolist_with_event;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M03_M03_Secretary_Variables *variables = pSS->m_pScriptVariables;
    EventFrame *frame = (EventFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->event.pData = NULL;
        frame->event.zmsg = MSG_evm03_secretarystanding;
        (*sendEventToList)(variables->listeners, frame->event);
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Secretary_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M03_M03_Secretary_Variables, secretaryFlags)];
        union {
            u32 flags;
            struct {
                u8 flagBits;
                s8 waitCount;
            } counts;
        };
        f32 deadline;
        u8 beforeCamera[SC_MEMBER_OFFSET(M03_M03_Secretary_Variables, cameraAnchor) - SC_MEMBER_OFFSET(M03_M03_Secretary_Variables, target3)];
        REF cameraAnchor;
        REF cameraTarget;
        u8 beforeClip[SC_MEMBER_OFFSET(M03_M03_Secretary_Variables, idleClip) - SC_MEMBER_OFFSET(M03_M03_Secretary_Variables, state3NextState)];
        anim idleClip;
    } SecretaryVariables;
    typedef char check_secretary_variables[(sizeof(void *) != 4 || sizeof(SecretaryVariables) == 0x2d4) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 priority;
        f32 duration;
        REF cameraAnchor;
        REF target;
        eEventCameraPosition screenPosition;
    } CameraArguments;
    typedef union {
        CameraArguments view;
        ScriptStateTransitionFrame member0;
    } CameraArgumentsCover;
    enum { ProtectRequested = 0x1,
        CameraRequested = 0x2 };
    enum { CameraPriority = 1,
        IdlePlaybackMode = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SecretaryVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(CameraArgumentsCover));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(CameraArgumentsCover);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->flags & ProtectRequested) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Secretary_RunToSingerState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (variables->flags & CameraRequested) {
            variables->flags &= ~CameraRequested;
            {
                volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *args = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables;
                args->subject = variables->cameraTarget;
                args->lookAt = variables->cameraAnchor;
                args->priority = CameraPriority;
                args->duration = 4.0f;
                args->position = eEventCameraPosition_DefaultPosition;
            }
            __ob_rt_call_any(pSS, pFrame, 3, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
            return SC_CONTINUE;
        }
        if (variables->counts.waitCount <= 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Secretary_RunToHideSpotState;
            __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (variables->deadline != 0.0f && variables->deadline < ScriptImports.Engine__Gettime()) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Secretary_LeanOnRailState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
    case 4:
    case 5:
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySeatedAnimation_fc);
        return SC_CONTINUE;
    case 3: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->idleClip;
        args->playbackMode = IdlePlaybackMode;
    }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Secretary_TripAndStandUpState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } StopLookArguments;

    M03_M03_Secretary_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    Alllevels_Perceptionconverter_SetScriptPriority_Frame *frame = SF.Alloc(sizeof(StopLookArguments));
    ePerceptionType type;
    if (frame == NULL) {
        ZDebugBreak();
    }
    type = perception->type;
    if (type == ePerceptionType_CorpseVisible && perception->source == vars->actorTarget) {
        frame->priority = 0;
        __ob_rt_call(pSS, &frame->header, 7, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
        vars->perception.type = type;
        vars->perception.level = eInterestlevel_Threatening;
    } else if ((u32)(perception->level - 4) < 2U) {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M03_M03_Secretary_TripAndStandUpState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Secretary_TripAndStandUpState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    M03_M03_Secretary_ChooseApproachPosition_Frame M03_M03_Secretary_ChooseApproachPosition;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Secretary_TripAndStandUpState_run_Children;

f32 M03_M03_Secretary_TripAndStandUpState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s8 tripBackEndFrame;
        u8 padding[3];
        v3 targetPosition;
        ScriptArgumentWord walkResult;
        v3 destination;
    } SecretaryFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } WalkArguments;
    enum { PlayOnce = 1,
        TripBackEndFrame = 26 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    SecretaryFrame *secretary;
    const M03_M03_Secretary_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    secretary = (SecretaryFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_TripAndStandUpState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_TripAndStandUpState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile SecretaryFrame *)secretary)->tripBackEndFrame = TripBackEndFrame;
        {
            volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->tripBack;
            args->playbackMode = PlayOnce;
            args->from = 0.0f;
        }
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->to =
            ((volatile SecretaryFrame *)secretary)->tripBackEndFrame;
        ((volatile Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame *)pFrame->m_pNextVariables)->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = variables->standUp;
        args->playbackMode = PlayOnce;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M03/Oneliners/EmSecReactsDeadFriend/M03_ESRDF_01EmSec");
        __ob_rt_call(pSS, pFrame, 4, &M03_M03_Secretary_ChooseApproachPosition_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile SecretaryFrame *)secretary)->targetPosition =
            ((M03_M03_Secretary_ChooseApproachPosition_Frame *)pFrame->m_pNextVariables)->resultPos;
        ((volatile SecretaryFrame *)secretary)->destination = ((volatile SecretaryFrame *)secretary)->targetPosition;
        {
            volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *args = (volatile Alllevels_Basefunc_RunToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables;
            args->targetPos = ((volatile SecretaryFrame *)secretary)->destination;
            args->followUp = NULL;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 5:
        secretary->walkResult = ((const WalkArguments *)pFrame->m_pNextVariables)->result;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Secretary_CryOverDeadFriendState;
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

void M03_M03_Secretary_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Secretary_UnpackStaticResources(ScriptState *pSS) {
}

f32 M03_M03_Secretary_SitDownState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_SendSecretaryCoolEvent_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_SendSecretaryCoolEvent_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Secretary_SitDownState;
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Secretary_SendSecretaryCoolEvent_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M03_M03_Secretary_SitDownState_run_Children;

f32 M03_M03_Secretary_SitDownState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Secretary_SitDownState_run_Frame *frame;
    volatile M03_M03_Secretary_SitDownState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Secretary_SitDownState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Secretary_SitDownState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Secretary_SitDownState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Secretary_SitDownState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M03_M03_Secretary_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->target3;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            {
                volatile Alllevels_Human_SitDown_Frame *args = (volatile Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables;
                args->duration = 0;
                args->postureArg = 0;
                args->staySeated = 0;
            }
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    case 3:
        vframe->sitResult = (frame->sitResult & 0xFE) | (*(volatile u8 *)&((Alllevels_Human_SitDown_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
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
