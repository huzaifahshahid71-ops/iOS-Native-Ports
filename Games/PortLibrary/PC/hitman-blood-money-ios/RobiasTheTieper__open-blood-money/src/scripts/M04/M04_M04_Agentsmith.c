#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M04_M04_AGENTSMITH_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 agentSmithFlags; \
        struct { \
            u8 agentInMorgue : 1; \
            u8 metHitman : 1; \
            u8 insideCheckArea : 1; \
            u8 insideEnterBox : 1; \
            u8 flag290_4 : 1; \
            u8 : 3; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 soundHandle; \
    f32 dialogStartTime; \
    f32 arrivalTime; \
    REF rewardItem; \
    s32 soundResource; \
    s32 transportSound; \
    REF hitman; \
    anim flipAnim; \
    anim sitDopedBed; \
    anim wakeUp; \
    anim giveAnim; \
    anim killAgent; \
    u8 unknown2BA[2]; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    runWaypoint; \
    v3 savedFollowPosition; \
    REF bed; \
    REF notifyTarget; \
    REF importedRef2D4; \
    REF soundSource; \
    REF activeGeom;

typedef struct {
    M04_M04_AGENTSMITH_VARIABLES
} M04_M04_Agentsmith_Variables;
typedef char check_m04_m04_agentsmith_variables[(sizeof(void *) != 4 || sizeof(M04_M04_Agentsmith_Variables) == 0x2e0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 direction;
    v3 position;
} M04_M04_Agentsmith_SittingDopedOnBedState_run_Frame;
typedef char check_m04_m04_agentsmith_sittingdopedonbedstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Agentsmith_SittingDopedOnBedState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 x;
    f32 y;
    f32 z;
    u8 unknown20[12];
} M04_M04_Agentsmith_TransportedToMorgueState_run_Frame;
typedef char check_m04_m04_agentsmith_transportedtomorguestate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Agentsmith_TransportedToMorgueState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveStatus;
    v3 positionAheadOfHitman;
} M04_M04_Agentsmith_FollowHitmanState_run_Frame;
typedef char check_m04_m04_agentsmith_followhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Agentsmith_FollowHitmanState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M04_M04_Agentsmith_RunToWaypointState_run_Frame;
typedef char check_m04_m04_agentsmith_runtowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Agentsmith_RunToWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} M04_M04_Agentsmith_LieDownOnBedState_run_Frame;
typedef char check_m04_m04_agentsmith_liedownonbedstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Agentsmith_LieDownOnBedState_run_Frame) == 0x2c) ? 1 : -1];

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
    u8 unknown18[12];
} M04_M04_Agentsmith_TalkToHitmanState_run_Frame;
typedef char check_m04_m04_agentsmith_talktohitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M04_M04_Agentsmith_TalkToHitmanState_run_Frame) == 0x24) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCamera_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartEventCameraWithPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StartInfectionCountdown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopMovement_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_StopScriptUbAnimation_fc;
extern const STATECONTROLLER Alllevels_Basefunc_BeingStrangledState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ApplyDamage_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForAnimationToEnd_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_FollowTargetWithOffset_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkOrRunToPositionByDistance_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToOffsetFromObject_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectWalking_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionAndFace_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToLocation_fc;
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
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M04_M04_Agentsmith_OnKnockedUnconscious_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_StartRunningToWaypoint_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_SittingDopedOnBedState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_SittingDopedOnBedState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_SittingDopedOnBedState_run_fc;
const STATECONTROLLER M04_M04_Agentsmith_SittingDopedOnBedState;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_root_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TransportedToMorgueState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TransportedToMorgueState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TransportedToMorgueState_run_fc;
const STATECONTROLLER M04_M04_Agentsmith_TransportedToMorgueState;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_FollowHitmanState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_FollowHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_FollowHitmanState_run_fc;
const STATECONTROLLER M04_M04_Agentsmith_FollowHitmanState;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_RunToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_RunToWaypointState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_RunToWaypointState_run_fc;
const STATECONTROLLER M04_M04_Agentsmith_RunToWaypointState;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_root_run_fc;
const STATECONTROLLER M04_M04_Agentsmith_root;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_LieDownOnBedState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_LieDownOnBedState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_LieDownOnBedState_run_fc;
const STATECONTROLLER M04_M04_Agentsmith_LieDownOnBedState;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TalkToHitmanState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TalkToHitmanState_destroy_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TalkToHitmanState_run_fc;
const STATECONTROLLER M04_M04_Agentsmith_TalkToHitmanState;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_WakeUpState_enter_fc;
const FUNCTIONCONTROLLER M04_M04_Agentsmith_WakeUpState_run_fc;
const STATECONTROLLER M04_M04_Agentsmith_WakeUpState;
f32 M04_M04_Agentsmith_OnKnockedUnconscious(ScriptState *pSS);
f32 M04_M04_Agentsmith_StartRunningToWaypoint(ScriptState *pSS);
f32 M04_M04_Agentsmith_SittingDopedOnBedState_enter(ScriptState *pSS);
f32 M04_M04_Agentsmith_SittingDopedOnBedState_destroy(ScriptState *pSS);
void M04_M04_Agentsmith_SittingDopedOnBedState_on_m04_startsedating(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_SittingDopedOnBedState_on_m04_talktoagent(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_SittingDopedOnBedState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Agentsmith_SittingDopedOnBedState_run(ScriptState *pSS);
f32 M04_M04_Agentsmith_root_enter(ScriptState *pSS);
f32 M04_M04_Agentsmith_TransportedToMorgueState_enter(ScriptState *pSS);
f32 M04_M04_Agentsmith_TransportedToMorgueState_destroy(ScriptState *pSS);
void M04_M04_Agentsmith_TransportedToMorgueState_on_m04_agentarrivedtomorgue(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_TransportedToMorgueState_on_m04_startwakeup(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_TransportedToMorgueState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Agentsmith_TransportedToMorgueState_run(ScriptState *pSS);
f32 M04_M04_Agentsmith_FollowHitmanState_enter(ScriptState *pSS);
f32 M04_M04_Agentsmith_FollowHitmanState_destroy(ScriptState *pSS);
f32 M04_M04_Agentsmith_FollowHitmanState_run(ScriptState *pSS);
f32 M04_M04_Agentsmith_RunToWaypointState_enter(ScriptState *pSS);
f32 M04_M04_Agentsmith_RunToWaypointState_destroy(ScriptState *pSS);
void M04_M04_Agentsmith_RunToWaypointState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_RunToWaypointState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Agentsmith_RunToWaypointState_run(ScriptState *pSS);
void M04_M04_Agentsmith_Imports(ScriptState *pSS);
void M04_M04_Agentsmith_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_on_enterboxenter(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_on_enterboxexit(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_on_m04_settargetphoto(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Agentsmith_root_run(ScriptState *pSS);
void M04_M04_Agentsmith_StaticImports(ScriptState *pSS);
void M04_M04_Agentsmith_Initialize(void);
f32 M04_M04_Agentsmith_LieDownOnBedState_enter(ScriptState *pSS);
f32 M04_M04_Agentsmith_LieDownOnBedState_destroy(ScriptState *pSS);
f32 M04_M04_Agentsmith_LieDownOnBedState_run(ScriptState *pSS);
f32 M04_M04_Agentsmith_TalkToHitmanState_enter(ScriptState *pSS);
f32 M04_M04_Agentsmith_TalkToHitmanState_destroy(ScriptState *pSS);
void M04_M04_Agentsmith_TalkToHitmanState_on_actorisspeaking(ScriptState *pSS, ZMSG msg, void *pData);
void M04_M04_Agentsmith_TalkToHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M04_M04_Agentsmith_TalkToHitmanState_run(ScriptState *pSS);
void M04_M04_Agentsmith_UnpackResources(ScriptState *pSS);
void M04_M04_Agentsmith_UnpackStaticResources(ScriptState *pSS);
f32 M04_M04_Agentsmith_WakeUpState_enter(ScriptState *pSS);
f32 M04_M04_Agentsmith_WakeUpState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M04_M04_Agentsmith_functions[] = {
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
    &M04_M04_Agentsmith_OnKnockedUnconscious_fc,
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
static const STATECONTROLLER *const M04_M04_Agentsmith_virtual_states[] = {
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
    &M04_M04_Agentsmith_SittingDopedOnBedState,
    &M04_M04_Agentsmith_TransportedToMorgueState,
    &M04_M04_Agentsmith_FollowHitmanState,
};
const FUNCTIONCONTROLLER M04_M04_Agentsmith_OnKnockedUnconscious_fc = { M04_M04_Agentsmith_OnKnockedUnconscious, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_StartRunningToWaypoint_fc = { M04_M04_Agentsmith_StartRunningToWaypoint, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_SittingDopedOnBedState_enter_fc = { M04_M04_Agentsmith_SittingDopedOnBedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_SittingDopedOnBedState_destroy_fc = { M04_M04_Agentsmith_SittingDopedOnBedState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_SittingDopedOnBedState_run_fc = { M04_M04_Agentsmith_SittingDopedOnBedState_run, sizeof(M04_M04_Agentsmith_SittingDopedOnBedState_run_Frame), SC_LOCALS_SIZE(M04_M04_Agentsmith_SittingDopedOnBedState_run_Frame, direction), 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_root_enter_fc = { M04_M04_Agentsmith_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TransportedToMorgueState_enter_fc = { M04_M04_Agentsmith_TransportedToMorgueState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TransportedToMorgueState_destroy_fc = { M04_M04_Agentsmith_TransportedToMorgueState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TransportedToMorgueState_run_fc = { M04_M04_Agentsmith_TransportedToMorgueState_run, sizeof(M04_M04_Agentsmith_TransportedToMorgueState_run_Frame), SC_LOCALS_SIZE(M04_M04_Agentsmith_TransportedToMorgueState_run_Frame, x), 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_FollowHitmanState_enter_fc = { M04_M04_Agentsmith_FollowHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_FollowHitmanState_destroy_fc = { M04_M04_Agentsmith_FollowHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_FollowHitmanState_run_fc = { M04_M04_Agentsmith_FollowHitmanState_run, sizeof(M04_M04_Agentsmith_FollowHitmanState_run_Frame), SC_LOCALS_SIZE(M04_M04_Agentsmith_FollowHitmanState_run_Frame, moveStatus), 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_RunToWaypointState_enter_fc = { M04_M04_Agentsmith_RunToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_RunToWaypointState_destroy_fc = { M04_M04_Agentsmith_RunToWaypointState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_RunToWaypointState_run_fc = { M04_M04_Agentsmith_RunToWaypointState_run, sizeof(M04_M04_Agentsmith_RunToWaypointState_run_Frame), SC_LOCALS_SIZE(M04_M04_Agentsmith_RunToWaypointState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_root_run_fc = { M04_M04_Agentsmith_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_LieDownOnBedState_enter_fc = { M04_M04_Agentsmith_LieDownOnBedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_LieDownOnBedState_destroy_fc = { M04_M04_Agentsmith_LieDownOnBedState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_LieDownOnBedState_run_fc = { M04_M04_Agentsmith_LieDownOnBedState_run, sizeof(M04_M04_Agentsmith_LieDownOnBedState_run_Frame), SC_LOCALS_SIZE(M04_M04_Agentsmith_LieDownOnBedState_run_Frame, directionX), 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TalkToHitmanState_enter_fc = { M04_M04_Agentsmith_TalkToHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TalkToHitmanState_destroy_fc = { M04_M04_Agentsmith_TalkToHitmanState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_TalkToHitmanState_run_fc = { M04_M04_Agentsmith_TalkToHitmanState_run, sizeof(M04_M04_Agentsmith_TalkToHitmanState_run_Frame), SC_LOCALS_SIZE(M04_M04_Agentsmith_TalkToHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_WakeUpState_enter_fc = { M04_M04_Agentsmith_WakeUpState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M04_M04_Agentsmith_WakeUpState_run_fc = { M04_M04_Agentsmith_WakeUpState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M04_M04_Agentsmith_root = { &M04_M04_Agentsmith_root_run_fc, &M04_M04_Agentsmith_root_enter_fc, 0, 0, M04_M04_Agentsmith_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M04_M04_Agentsmith_SittingDopedOnBedState = { &M04_M04_Agentsmith_SittingDopedOnBedState_run_fc, &M04_M04_Agentsmith_SittingDopedOnBedState_enter_fc, &M04_M04_Agentsmith_SittingDopedOnBedState_destroy_fc, M04_M04_Agentsmith_SittingDopedOnBedState_messages, M04_M04_Agentsmith_functions, 2, 5, &M04_M04_Agentsmith_root, 0 };
const STATECONTROLLER M04_M04_Agentsmith_TransportedToMorgueState = { &M04_M04_Agentsmith_TransportedToMorgueState_run_fc, &M04_M04_Agentsmith_TransportedToMorgueState_enter_fc, &M04_M04_Agentsmith_TransportedToMorgueState_destroy_fc, M04_M04_Agentsmith_TransportedToMorgueState_messages, M04_M04_Agentsmith_functions, 2, 5, &M04_M04_Agentsmith_root, 0 };
const STATECONTROLLER M04_M04_Agentsmith_FollowHitmanState = { &M04_M04_Agentsmith_FollowHitmanState_run_fc, &M04_M04_Agentsmith_FollowHitmanState_enter_fc, &M04_M04_Agentsmith_FollowHitmanState_destroy_fc, 0, M04_M04_Agentsmith_functions, 2, 5, &M04_M04_Agentsmith_root, 0 };
const STATECONTROLLER M04_M04_Agentsmith_RunToWaypointState = { &M04_M04_Agentsmith_RunToWaypointState_run_fc, &M04_M04_Agentsmith_RunToWaypointState_enter_fc, &M04_M04_Agentsmith_RunToWaypointState_destroy_fc, M04_M04_Agentsmith_RunToWaypointState_messages, M04_M04_Agentsmith_functions, 2, 5, &M04_M04_Agentsmith_root, 0 };
const STATECONTROLLER M04_M04_Agentsmith_LieDownOnBedState = { &M04_M04_Agentsmith_LieDownOnBedState_run_fc, &M04_M04_Agentsmith_LieDownOnBedState_enter_fc, &M04_M04_Agentsmith_LieDownOnBedState_destroy_fc, 0, M04_M04_Agentsmith_functions, 2, 5, &M04_M04_Agentsmith_root, 0 };
const STATECONTROLLER M04_M04_Agentsmith_TalkToHitmanState = { &M04_M04_Agentsmith_TalkToHitmanState_run_fc, &M04_M04_Agentsmith_TalkToHitmanState_enter_fc, &M04_M04_Agentsmith_TalkToHitmanState_destroy_fc, M04_M04_Agentsmith_TalkToHitmanState_messages, M04_M04_Agentsmith_functions, 2, 5, &M04_M04_Agentsmith_root, 0 };
const STATECONTROLLER M04_M04_Agentsmith_WakeUpState = { &M04_M04_Agentsmith_WakeUpState_run_fc, &M04_M04_Agentsmith_WakeUpState_enter_fc, 0, 0, M04_M04_Agentsmith_functions, 2, 5, &M04_M04_Agentsmith_root, 0 };
static const SCRIPTIMPORT M04_M04_Agentsmith_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M04_M04_Agentsmith_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M04_M04_Agentsmith = {
    "M04_M04_Agentsmith",
    sizeof(M04_M04_Agentsmith_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M04_M04_Agentsmith_root,
    &__ob_script_Alllevels_Civilian,
    M04_M04_Agentsmith_virtual_states,
    M04_M04_Agentsmith_ProcessMessage,
    M04_M04_Agentsmith_Initialize,
    M04_M04_Agentsmith_statics,
    M04_M04_Agentsmith_Imports,
    M04_M04_Agentsmith_StaticImports,
    M04_M04_Agentsmith_UnpackResources,
    M04_M04_Agentsmith_UnpackStaticResources,
    M04_M04_Agentsmith_properties
};

f32 M04_M04_Agentsmith_OnKnockedUnconscious(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Uncompleteobjective(3);
        ScriptImports.Silevelcontrol__Missionfailed("AllLevels/Interface/MissionFailed/m04_agentdied");
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Agentsmith_StartRunningToWaypoint(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M04_M04_Agentsmith_Variables *pScriptVariables;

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
        if (!(pScriptVariables->agentSmithFlags & 0xC)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Agentsmith_RunToWaypointState;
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

f32 M04_M04_Agentsmith_SittingDopedOnBedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->visionSuppressed = 1;
        ScriptImports.Zhm3Actor__Setseerblind(pSS->m_rThis, 1);
        pScriptVariables->hearingSuppressed = 1;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Agentsmith_SittingDopedOnBedState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Agentsmith_SittingDopedOnBedState_on_m04_startsedating(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    u32 self;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    self = pSS->m_rThis;
    SF.SendCommand(self, MSG_actionhide, NULL, self);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Agentsmith_TransportedToMorgueState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M04_M04_Agentsmith_SittingDopedOnBedState_on_m04_talktoagent(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    u32 self;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->agentSmithFlags & 2)) {
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_hidetalkaction, NULL, self);
        ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Agentsmith_TalkToHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M04_M04_Agentsmith_SittingDopedOnBedState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m04_talktoagent:
        M04_M04_Agentsmith_SittingDopedOnBedState_on_m04_talktoagent(pSS, msg, pData);
        return;
    case MSG_m04_startsedating:
        M04_M04_Agentsmith_SittingDopedOnBedState_on_m04_startsedating(pSS, msg, pData);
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

f32 M04_M04_Agentsmith_SittingDopedOnBedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Agentsmith_SittingDopedOnBedState_run_Frame *frame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Agentsmith_SittingDopedOnBedState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
check_timeout:
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ScriptImports.Zgeom__Getposdir(pScriptVariables->bed, &frame->position, &frame->direction);
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->sitDopedBed;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &frame->position, &frame->direction);
        goto check_timeout;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M04_M04_Agentsmith_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Agentsmith_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LocalVarEntry);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        variables->soundHandle = 0;
        variables->metHitman = 0;
        variables->agentInMorgue = 0;
        variables->sitDopedBed = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CIA_SitDopedBed");
        variables->killAgent = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Hm_KillAgent");
        variables->giveAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/M04_Cia_HandoverPhoto");
        variables->wakeUp = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CIA_WakeUp");
        variables->flipAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/CIA_Dead");
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        variables->metHitman = 0;
        variables->arrivalTime = 0.0f;
        variables->upperBodyLocked = 1;
        variables->hitman = Alllevels_Perceptionconverter_savedHitman;
        variables->flag290_4 = 0;
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 0);
        variables->ignoreDamageChance = 0.0f;
        variables->insideCheckArea = 0;
        variables->insideEnterBox = 0;
        variables->soundHandle = ScriptImports.Audio__Playsound3D(variables->soundResource, variables->soundSource);
        ScriptImports.Zhm3Actor__Forceshowmapicon(pSS->m_rThis);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M04_M04_Agentsmith_TransportedToMorgueState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Agentsmith_TransportedToMorgueState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Agentsmith_TransportedToMorgueState_on_m04_agentarrivedtomorgue(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Agentsmith_Variables *variables = pSS->m_pScriptVariables;

    variables->agentInMorgue = 1;
    variables->arrivalTime = ScriptImports.Engine__Gettime();
    SF.SendCommand(pSS->m_rThis, MSG_actionshow, NULL, pSS->m_rThis);
}

void M04_M04_Agentsmith_TransportedToMorgueState_on_m04_startwakeup(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Agentsmith_WakeUpState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M04_M04_Agentsmith_TransportedToMorgueState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m04_agentarrivedtomorgue:
        M04_M04_Agentsmith_TransportedToMorgueState_on_m04_agentarrivedtomorgue(pSS, msg, pData);
        return;
    case MSG_m04_startwakeup:
        M04_M04_Agentsmith_TransportedToMorgueState_on_m04_startwakeup(pSS, msg, pData);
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

f32 M04_M04_Agentsmith_TransportedToMorgueState_run(ScriptState *pSS) {
    struct AgentSmithVars {
        u8 pad_000[0x290];
        u32 flags;
        s32 ambientSound;
        u8 pad_298[0x4];
        f32 lastFlipTime;
        u8 pad_2A0[0x8];
        s32 transportSound;
        u8 pad_2AC[0x4];
        anim flipAnim;
        u8 pad_2B2[0x6];
        anim enterAnim;
        u8 pad_2BA[0x1E];
        REF inactiveGeom;
        REF activeGeom;
    };
    struct AgentSmithState2Frame {
        LocalVarEntry header;
        v3 dir;
        v3 pos;
    };
    struct AnimCallArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct EventCamArgs {
        LocalVarEntry header;
        s32 type;
        f32 duration;
        REF subject;
        REF lookAt;
        s32 priority;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct AgentSmithVars) == 0x2E0 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct AgentSmithState2Frame) == 0x2C ? 1 : -1];
    typedef char CheckCam[sizeof(void *) != 4 || sizeof(struct EventCamArgs) == 0x28 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Agentsmith_Variables *vars = pSS->m_pScriptVariables;
    struct AgentSmithState2Frame *frame = (struct AgentSmithState2Frame *)pFrame;
    volatile M04_M04_Agentsmith_TransportedToMorgueState_run_Frame *vframe = (volatile M04_M04_Agentsmith_TransportedToMorgueState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(struct EventCamArgs));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct EventCamArgs);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct AnimCallArgs *args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->killAgent;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 2:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        ScriptImports.Zgeom__Makeinactive(vars->soundSource);
        ScriptImports.Zgeom__Makeactive(vars->activeGeom);
        ScriptImports.Audio__Stopsound(vars->soundHandle);
        ScriptImports.Audio__Playsound3D(vars->transportSound, vars->activeGeom);
        ScriptImports.Zhm3Actor__Setblinking(pSS->m_rThis, 0);
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
    case 3:
    case 4:
    case 8:
wait_loop:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (vars->agentSmithFlags & 1U) {
            volatile struct AnimCallArgs *args;
            ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->pos, &frame->dir);
            args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
            args->clip = vars->flipAnim;
            args->mode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        pFrame->m_lFunctionIndex = 8;
        return 1.0f;
    case 6:
        vframe->x = -vframe->x;
        vframe->y = -vframe->y;
        vframe->z = -vframe->z;
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &frame->pos, &frame->dir);
        if (ScriptImports.Engine__Gettime() > vars->arrivalTime + 2.0f && !(vars->agentSmithFlags & 0x10U)) {
            volatile struct EventCamArgs *cam = (volatile struct EventCamArgs *)pFrame->m_pNextVariables;
            cam->lookAt = pSS->m_rThis;
            cam->priority = 3;
            cam->type = 4;
            cam->duration = 4.0f;
            cam->subject = pSS->m_rThis;
            __ob_rt_call_any(pSS, pFrame, 7, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
        goto wait_loop;
    case 7:
        ScriptImports.Hm3Gui__Displaypipinfo("M04/Info/AgentTransported");
        vars->agentSmithFlags |= 0x10U;
        goto wait_loop;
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

f32 M04_M04_Agentsmith_FollowHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M04_M04_Agentsmith_FollowHitmanState;
        ScriptImports.Zgeom__Getobjectrelpos(&pScriptVariables->savedFollowPosition, pScriptVariables->hitman, 0.0f, 0.0f, 100.0f);
        ScriptImports.Zactor__Enablelookat(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Agentsmith_FollowHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame Alllevels_Guard_FollowTargetWithOffset;
    LocalVarEntry header;
} M04_M04_Agentsmith_FollowHitmanState_run_Children;

f32 M04_M04_Agentsmith_FollowHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Agentsmith_FollowHitmanState_run_Frame *frame;
    volatile M04_M04_Agentsmith_FollowHitmanState_run_Frame *vframe;
    LocalVarEntry *child;
    f32 followDistance;
    v3 *positionAheadOfHitman;
    v3 *savedFollowPosition;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Agentsmith_FollowHitmanState_run_Frame *)pFrame;
    vframe = (volatile M04_M04_Agentsmith_FollowHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Agentsmith_FollowHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Agentsmith_FollowHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        followDistance = 100.0f;
        positionAheadOfHitman = &frame->positionAheadOfHitman;
        savedFollowPosition = &pScriptVariables->savedFollowPosition;
        ScriptImports.Zgeom__Getobjectrelpos(positionAheadOfHitman, pScriptVariables->hitman, 0.0f, 0.0f, followDistance);
        if (30.0f < ScriptImports.Math__Vdist(positionAheadOfHitman, savedFollowPosition)) {
            ScriptImports.Zgeom__Getobjectrelpos(savedFollowPosition, pScriptVariables->hitman, 0.0f, 0.0f, followDistance);
            {
                {
                    volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *args = (volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables;
                    args->targetArg = Alllevels_Perceptionconverter_savedHitman;
                    args->x = 0.0f;
                    args->y = 0.0f;
                    args->z = followDistance;
                    args->runDistance = 300.0f;
                    args->tickCallback = &M04_M04_Agentsmith_StartRunningToWaypoint_fc;
                }
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_FollowTargetWithOffset_fc);
            return SC_CONTINUE;
        }
wait_retry:
        pFrame->m_lFunctionIndex = 3;
        return 1.0f;
    case 2:
        vframe->moveStatus = ((volatile Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame *)pFrame->m_pNextVariables)->returnStatus;
        goto wait_retry;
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

f32 M04_M04_Agentsmith_RunToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M04_M04_Agentsmith_RunToWaypointState;
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Agentsmith_RunToWaypointState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Agentsmith_RunToWaypointState_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parentCreator;
    void (*parentProcessMessage)(ScriptState *, u16, void *);

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M04_M04_Agentsmith_FollowHitmanState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    if (pSS->m_pMessageHandler != NULL) {
loop_3:
        parentCreator = pSS->m_pMessageHandler->m_pParentCreator;
        parentProcessMessage = pSS->m_pMessageHandler->ProcessMessage;
        pSS->m_pMessageHandler = parentCreator;
        if (parentProcessMessage != NULL) {
            parentProcessMessage(pSS, msg, pData);
        } else if (parentCreator != NULL) {
            goto loop_3;
        }
    }
    SF.Free(stateFrame);
}

void M04_M04_Agentsmith_RunToWaypointState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M04_M04_Agentsmith_RunToWaypointState_on_checkinsideenter(pSS, msg, pData);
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
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Agentsmith_RunToWaypointState_run_Children;

f32 M04_M04_Agentsmith_RunToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Agentsmith_RunToWaypointState_run_Frame *frame;
    LocalVarEntry *child;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Agentsmith_RunToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Agentsmith_RunToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Agentsmith_RunToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->runWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->runResult = ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 7:
check_timeout:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->playbackMode = ANIMCON_StopMatching;
    }
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        if (pScriptVariables->agentSmithFlags & 0xC) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Agentsmith_FollowHitmanState;
            __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
            return SC_CONTINUE;
        } else {
            goto check_timeout;
        }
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

void M04_M04_Agentsmith_Imports(ScriptState *pSS) {
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->bed, sizeof(pScriptVariables->bed));
    SF.Input(&pScriptVariables->importedRef2D4, sizeof(pScriptVariables->importedRef2D4));
    SF.Input(&pScriptVariables->notifyTarget, sizeof(pScriptVariables->notifyTarget));
    SF.Input(&pScriptVariables->runWaypoint, sizeof(pScriptVariables->runWaypoint));
    SF.Input(&pScriptVariables->soundSource, sizeof(pScriptVariables->soundSource));
    SF.Input(&pScriptVariables->activeGeom, sizeof(pScriptVariables->activeGeom));
    SF.Input(&pScriptVariables->soundResource, sizeof(pScriptVariables->soundResource));
    SF.Input(&pScriptVariables->transportSound, sizeof(pScriptVariables->transportSound));
}

void M04_M04_Agentsmith_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 1;
}

void M04_M04_Agentsmith_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideCheckArea = 0;
}

void M04_M04_Agentsmith_on_enterboxenter(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideEnterBox = 1;
}

void M04_M04_Agentsmith_on_enterboxexit(ScriptState *pSS, ZMSG msg, void *pData) {
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->insideEnterBox = 0;
}

void M04_M04_Agentsmith_on_m04_settargetphoto(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_m04_settargetphoto_Payload *payload = pData;
    ((M04_M04_Agentsmith_Variables *)pSS->m_pScriptVariables)->rewardItem = payload->rewardItem;
}

void M04_M04_Agentsmith_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M04_M04_Agentsmith_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M04_M04_Agentsmith_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m04_settargetphoto:
        M04_M04_Agentsmith_on_m04_settargetphoto(pSS, msg, pData);
        return;
    case MSG_enterboxexit:
        M04_M04_Agentsmith_on_enterboxexit(pSS, msg, pData);
        return;
    case MSG_enterboxenter:
        M04_M04_Agentsmith_on_enterboxenter(pSS, msg, pData);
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

f32 M04_M04_Agentsmith_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M04_M04_Agentsmith_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Agentsmith_LieDownOnBedState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

void M04_M04_Agentsmith_StaticImports(ScriptState *pSS) {
}

void M04_M04_Agentsmith_Initialize(void) {
}

f32 M04_M04_Agentsmith_LieDownOnBedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Setinterruptable(pSS->m_rThis, 0);
        pScriptVariables->visionSuppressed = 1;
        ScriptImports.Zhm3Actor__Setseerblind(pSS->m_rThis, 1);
        pScriptVariables->hearingSuppressed = 1;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionhide, NULL, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Agentsmith_LieDownOnBedState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame Alllevels_Basefunc_PlayInterpolatedAnimationAndWait;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Agentsmith_LieDownOnBedState_run_Children;

f32 M04_M04_Agentsmith_LieDownOnBedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Agentsmith_LieDownOnBedState_run_Frame *frame;
    const volatile M04_M04_Agentsmith_LieDownOnBedState_run_Frame *vframe;
    Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *next;
    LocalVarEntry *child;
    f32 result;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M04_M04_Agentsmith_LieDownOnBedState_run_Frame *)pFrame;
    vframe = (const volatile M04_M04_Agentsmith_LieDownOnBedState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Agentsmith_LieDownOnBedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Agentsmith_LieDownOnBedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        result = 3.0f;
        pFrame->m_lFunctionIndex = 2;
        return result;
    case 2:
        ScriptImports.Zgeom__Getposdir(pScriptVariables->bed, (v3 *)&frame->positionX, (v3 *)&frame->directionX);
        next = (Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->clip = pScriptVariables->sitDopedBed;
        *(volatile s32 *)&next->pos.x = vframe->positionX;
        *(volatile s32 *)&next->pos.y = vframe->positionY;
        *(volatile s32 *)&next->pos.z = vframe->positionZ;
        *(volatile s32 *)&next->dir.x = vframe->directionX;
        *(volatile s32 *)&next->dir.y = vframe->directionY;
        *(volatile s32 *)&next->dir.z = vframe->directionZ;
        ((volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next)->blendOut = 3.0f;
        *(volatile s32 *)&next->start = 0;
        {
            volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *vargs = (volatile Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame *)next;
            vargs->blendIn = -1.0f;
            vargs->blendInFrames = 1.0f;
            vargs->flags = 1;
        }
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_fc);
        result = SC_CONTINUE;
        return result;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Agentsmith_SittingDopedOnBedState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        result = SC_CONTINUE;
        return result;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        result = 0.0f;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return result;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M04_M04_Agentsmith_TalkToHitmanState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->visionSuppressed = 1;
        ScriptImports.Zhm3Actor__Setseerblind(pSS->m_rThis, 1);
        pScriptVariables->hearingSuppressed = 1;
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 0);
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

f32 M04_M04_Agentsmith_TalkToHitmanState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setshootintoground(pSS->m_rThis, 1);
    }
    return __ob_rt_return(pSS);
}

void M04_M04_Agentsmith_TalkToHitmanState_on_actorisspeaking(ScriptState *pSS, ZMSG msg, void *pData) {
    f32 now;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->dialogStartTime == 0.0f) {
        now = ScriptImports.Engine__Gettime();
    } else {
        now = -1.0f;
    }
    pScriptVariables->dialogStartTime = now;
}

void M04_M04_Agentsmith_TalkToHitmanState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_actorisspeaking:
        M04_M04_Agentsmith_TalkToHitmanState_on_actorisspeaking(pSS, msg, pData);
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
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
    Alllevels_Human_DetachItemFromLeftHand_Frame Alllevels_Human_DetachItemFromLeftHand;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Agentsmith_TalkToHitmanState_run_Children;

f32 M04_M04_Agentsmith_TalkToHitmanState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct AgentSmithDialogVars {
        u8 pad_000[0x290];
        ScriptFlagWord flags;
        u8 pad_294[0x4];
        f32 dialogStartTime;
        u8 pad_29C[0x4];
        REF rewardItem;
        u8 pad_2A4[0xE];
        anim finishAnim;
        u8 pad_2B4[0x2];
        anim giveAnim;
        u8 pad_2B8[0x18];
        REF notifyTarget;
    };
    struct AgentSmithState6Frame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        v3 relPos;
    };
    struct ItemAttachArgs {
        LocalVarEntry header;
        u8 result;
        u8 pad_15[3];
        REF actor;
        REF item;
    };
    struct AnimCallArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct AgentSmithDialogVars) == 0x2D4 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct AgentSmithState6Frame) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M04_M04_Agentsmith_Variables *vars = pSS->m_pScriptVariables;
    struct AgentSmithState6Frame *frame = (struct AgentSmithState6Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M04_M04_Agentsmith_TalkToHitmanState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            ((volatile LocalVarEntry *)pFrame)->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Agentsmith_TalkToHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        vars->dialogStartTime = 0.0f;
        ScriptImports.Dialog__Setdialogskipable(0);
        ScriptImports.Zgeom__Getobjectrelpos(&frame->relPos, pSS->m_rThis, -80.0f, 0.0f, -150.0f);
        ScriptImports.Dialog__Sethmposbeforedialog(&frame->relPos);
        ScriptImports.Dialog__Startdialogex(
            Alllevels_Perceptionconverter_savedHitman, pSS->m_rThis,
            "/M04/Dialogue/HMFindsAgentSmith/M04_HMFAS_", "HM", "AgentSmith",
            1, 1U, 0U, 1U, 0U);
    case 2:
    case 3:
dialog_loop:
        if (ScriptImports.Dialog__Isplaying()) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            pFrame->m_lFunctionIndex = 5;
            return 0.2f;
        }
    case 11: {
        REF self;
        vars->metHitman = 1;
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionshow, NULL, self);
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    }
    case 12:
        SF.SendCommand(vars->notifyTarget, MSG_m04_talktoagent, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
    case 13:
        ((struct ChangeStateArgs *)pFrame->m_pNextVariables)->state = &M04_M04_Agentsmith_SittingDopedOnBedState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5: {
        f32 t = vars->dialogStartTime;
        if (t != -1.0f && t != 0.0f) {
            if (ScriptImports.Engine__Gettime() > vars->dialogStartTime + 13.0f) {
                volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
                playback->clip = vars->giveAnim;
                playback->mode = ANIMCON_StopMatching;
                playback->from = 0.0f;
                playback->to = 37.0f;
                playback->speed = 1.0f;
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
                return SC_CONTINUE;
            }
        }
        goto dialog_loop;
    }
    case 6: {
        volatile struct ItemAttachArgs *attach;
        ScriptImports.Item__Setitemstate(vars->rewardItem, 1);
        attach = (volatile struct ItemAttachArgs *)pFrame->m_pNextVariables;
        attach->actor = pSS->m_rThis;
        attach->item = vars->rewardItem;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_AttachItemToLeftHand_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile ScriptAnimationSegmentFrame *playback = (volatile ScriptAnimationSegmentFrame *)pFrame->m_pNextVariables;
        struct ItemAttachArgs *attach = (struct ItemAttachArgs *)pFrame->m_pNextVariables;
        ((FlagBits8 *)&frame->flags)->b0 = ((FlagBits8 *)&attach->result)->b0;
        playback->clip = vars->giveAnim;
        playback->mode = ANIMCON_StopMatching;
        playback->from = 37.0f;
        playback->to = 150.0f;
        playback->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8: {
        volatile struct ItemAttachArgs *detach = (volatile struct ItemAttachArgs *)pFrame->m_pNextVariables;
        detach->actor = pSS->m_rThis;
        detach->item = vars->rewardItem;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_DetachItemFromLeftHand_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile struct AnimCallArgs *args;
        ((FlagBits8 *)&frame->flags)->b1 =
            ((volatile FlagBits8 *)&((struct ItemAttachArgs *)pFrame->m_pNextVariables)->result)->b0;
        ScriptImports.Item__Setitemstate(vars->rewardItem, 2);
        ScriptImports.Item__Setforceunpickablebyhm(vars->rewardItem, 0);
        ScriptImports.Item__Setowner(Alllevels_Perceptionconverter_savedHitman, vars->rewardItem);
        args = (volatile struct AnimCallArgs *)pFrame->m_pNextVariables;
        args->clip = vars->sitDopedBed;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 10:
        vars->dialogStartTime = -1.0f;
        goto dialog_loop;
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

void M04_M04_Agentsmith_UnpackResources(ScriptState *pSS) {
}

void M04_M04_Agentsmith_UnpackStaticResources(ScriptState *pSS) {
}

f32 M04_M04_Agentsmith_WakeUpState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 self;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        self = pSS->m_rThis;
        SF.SendCommand(self, MSG_actionhide, NULL, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Zhm3Actor__Setblinking(pSS->m_rThis, 1);
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M04_M04_Agentsmith_WakeUpState_run_Children;

f32 M04_M04_Agentsmith_WakeUpState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *next;
    LocalVarEntry *child;
    M04_M04_Agentsmith_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M04_M04_Agentsmith_WakeUpState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M04_M04_Agentsmith_WakeUpState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 3.0f;
    case 2:
        next = (Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->wakeUp;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Zhm3Actor__Positionunlock(pSS->m_rThis);
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M04_M04_Agentsmith_FollowHitmanState;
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
