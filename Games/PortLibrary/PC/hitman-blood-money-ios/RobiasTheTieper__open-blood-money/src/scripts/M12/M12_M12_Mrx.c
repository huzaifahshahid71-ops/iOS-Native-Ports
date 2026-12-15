#include "openblood/decompiled.h"
#include "M12_M12_Justice.h"
#include "Alllevels/Armed.h"
#include "payloads.h"
#include "module-support.h"
#include "Alllevels/Poodle.h"

#define M12_M12_MRX_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        u32 areaFlags; \
        struct { \
            u8 albinoGreeted : 1; \
            u8 flag2A0_1 : 1; \
            u8 insideCheckArea : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 time2; \
    s32 requiredSuit; \
    REF lookTarget; \
    REF meetingPoint; \
    REF interactionTarget; \
    REF firstArea; \
    REF secondArea; \
    REF importedRef2C0; \
    s32 state6Argument; \
    REF routeWaypoints; \
    REF waypointList2; \
    REF justiceScript; \
    anim crossArmsAnim; \
    anim uBGreeting06Anim; \
    anim scratchHeadAnim; \
    u8 unknown2DA[2];

typedef struct {
    M12_M12_MRX_VARIABLES
} M12_M12_Mrx_Variables;
typedef char check_m12_m12_mrx_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_Variables) == 0x2dc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 justiceIsDead : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 speechRoll;
} M12_M12_Mrx_WalkTheDogState_run_Frame;
typedef char check_m12_m12_mrx_walkthedogstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_WalkTheDogState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 turnResultPad;
    u8 unknown16;
    u8 unknown17;
} M12_M12_Mrx_MeetFirstLadyState_run_Frame;
typedef char check_m12_m12_mrx_meetfirstladystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_MeetFirstLadyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 justiceDead;
    u8 unknown15[3];
    u32 speechResult;
} M12_M12_Mrx_AnswerFirstLadyCallState_run_Frame;
typedef char check_m12_m12_mrx_answerfirstladycallstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_AnswerFirstLadyCallState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M12_M12_Mrx_UseIntercomState_run_Frame;
typedef char check_m12_m12_mrx_useintercomstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_UseIntercomState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF justiceScript;
} M12_M12_Mrx_WaitForDogState_run_Frame;
typedef char check_m12_m12_mrx_waitfordogstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_WaitForDogState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
} M12_M12_Mrx_FollowSuspiciousHitmanState_run_Frame;
typedef char check_m12_m12_mrx_followsuspicioushitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_FollowSuspiciousHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF justiceState;
} M12_M12_Mrx_StartWalkTheDogState_destroy_Frame;
typedef char check_m12_m12_mrx_startwalkthedogstate_destroy_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_StartWalkTheDogState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF justiceState;
} M12_M12_Mrx_StartWalkTheDogState_run_Frame;
typedef char check_m12_m12_mrx_startwalkthedogstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_StartWalkTheDogState_run_Frame) == 0x18) ? 1 : -1];

extern const FUNCTIONCONTROLLER Alllevels_Armed_root_enter_fc;
extern const STATECONTROLLER Alllevels_Armed_PickUpDroppedWeaponState;
extern const FUNCTIONCONTROLLER Alllevels_Armed_WarnAboutTrespassing_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeHiding_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_RecoverFromUnconsciousness_fc;
extern const STATECONTROLLER Alllevels_Armed_FightFromCoverState;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const STATECONTROLLER Alllevels_Armed_root;
extern const FUNCTIONCONTROLLER Alllevels_Armed_SetThreatAndObjectResponseStates_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armed_AfterInterestResponse_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowWaypointListOnce_fc;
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
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Civilian_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToDangerousPerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F175_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingPerception_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ReactToDamageStatus_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeEnded_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_AfterSpeakingToTarget_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnFleeStarted_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_HandleLargeWeaponPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolEndReached_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_OnPatrolTurnBack_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_IsHitmanVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_EnterNearDeathState_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_F73_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_GetOwner_fc;
extern const FUNCTIONCONTROLLER M12_SetRequestedTarget_fc;
extern const FUNCTIONCONTROLLER M12_M12_Justice_IsSelfDead_fc;
void Alllevels_Armed_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Poodle_SetCanRelieveSelf_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_WalkTheDogState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_WalkTheDogState_run_fc;
const STATECONTROLLER M12_M12_Mrx_WalkTheDogState;
const FUNCTIONCONTROLLER M12_M12_Mrx_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_MeetFirstLadyState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_MeetFirstLadyState_run_fc;
const STATECONTROLLER M12_M12_Mrx_MeetFirstLadyState;
const FUNCTIONCONTROLLER M12_M12_Mrx_AnswerFirstLadyCallState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_AnswerFirstLadyCallState_run_fc;
const STATECONTROLLER M12_M12_Mrx_AnswerFirstLadyCallState;
const FUNCTIONCONTROLLER M12_M12_Mrx_UseIntercomState_run_fc;
const STATECONTROLLER M12_M12_Mrx_UseIntercomState;
const FUNCTIONCONTROLLER M12_M12_Mrx_GreetAlbinoState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_GreetAlbinoState_run_fc;
const STATECONTROLLER M12_M12_Mrx_GreetAlbinoState;
const FUNCTIONCONTROLLER M12_M12_Mrx_FollowRouteState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_FollowRouteState_run_fc;
const STATECONTROLLER M12_M12_Mrx_FollowRouteState;
const FUNCTIONCONTROLLER M12_M12_Mrx_HandleDeath_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_root_run_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_WaitForDogState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_WaitForDogState_run_fc;
const STATECONTROLLER M12_M12_Mrx_WaitForDogState;
const STATECONTROLLER M12_M12_Mrx_root;
const FUNCTIONCONTROLLER M12_M12_Mrx_FollowSuspiciousHitmanState_run_fc;
const STATECONTROLLER M12_M12_Mrx_FollowSuspiciousHitmanState;
const FUNCTIONCONTROLLER M12_M12_Mrx_StartWalkTheDogState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_StartWalkTheDogState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Mrx_StartWalkTheDogState_run_fc;
const STATECONTROLLER M12_M12_Mrx_StartWalkTheDogState;
f32 Alllevels_Poodle_SetCanRelieveSelf(ScriptState *pSS);
f32 M12_M12_Mrx_WalkTheDogState_enter(ScriptState *pSS);
f32 M12_M12_Mrx_WalkTheDogState_run(ScriptState *pSS);
f32 M12_M12_Mrx_root_enter(ScriptState *pSS);
f32 M12_M12_Mrx_MeetFirstLadyState_destroy(ScriptState *pSS);
f32 M12_M12_Mrx_MeetFirstLadyState_run(ScriptState *pSS);
f32 M12_M12_Mrx_AnswerFirstLadyCallState_enter(ScriptState *pSS);
f32 M12_M12_Mrx_AnswerFirstLadyCallState_run(ScriptState *pSS);
f32 M12_M12_Mrx_UseIntercomState_run(ScriptState *pSS);
void M12_M12_Mrx_Imports(ScriptState *pSS);
void M12_M12_Mrx_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_on_crossingdoor(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_on_m12_firstladyfoundmrx(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_on_m12_intercom(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_on_m12_mrxalbinonod(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Mrx_GreetAlbinoState_enter(ScriptState *pSS);
f32 M12_M12_Mrx_GreetAlbinoState_run(ScriptState *pSS);
f32 M12_M12_Mrx_FollowRouteState_enter(ScriptState *pSS);
void M12_M12_Mrx_FollowRouteState_on_m12_intercom(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_FollowRouteState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Mrx_FollowRouteState_run(ScriptState *pSS);
f32 M12_M12_Mrx_HandleDeath(ScriptState *pSS);
void M12_M12_Mrx_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Mrx_root_run(ScriptState *pSS);
f32 M12_M12_Mrx_WaitForDogState_enter(ScriptState *pSS);
f32 M12_M12_Mrx_WaitForDogState_run(ScriptState *pSS);
void M12_M12_Mrx_StaticImports(ScriptState *pSS);
void M12_M12_Mrx_Initialize(void);
f32 M12_M12_Mrx_FollowSuspiciousHitmanState_run(ScriptState *pSS);
void M12_M12_Mrx_UnpackResources(ScriptState *pSS);
void M12_M12_Mrx_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Mrx_StartWalkTheDogState_enter(ScriptState *pSS);
f32 M12_M12_Mrx_StartWalkTheDogState_destroy(ScriptState *pSS);
void M12_M12_Mrx_StartWalkTheDogState_on_m12_mrxalbinonod(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Mrx_StartWalkTheDogState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Mrx_StartWalkTheDogState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Mrx_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Armed_EnterIdle_fc,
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
    &Alllevels_Armed_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &M12_M12_Mrx_HandleDeath_fc,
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
    &Alllevels_Armed_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Armed_HolsterWeaponBeforeMovingToHide_fc,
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
    &Alllevels_Armed_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Armed_SetThreatAndObjectResponseStates_fc,
    &Alllevels_Armed_AfterInterestResponse_fc,
};
static const STATECONTROLLER *const M12_M12_Mrx_virtual_states[] = {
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
    &Alllevels_Armed_PickUpDroppedWeaponState,
    &Alllevels_Armed_FightFromCoverState,
    &M12_M12_Mrx_AnswerFirstLadyCallState,
    &M12_M12_Mrx_StartWalkTheDogState,
    &M12_M12_Mrx_GreetAlbinoState,
    &M12_M12_Mrx_FollowSuspiciousHitmanState,
};
typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    REF escortedActor;
    REF hitman;
    u8 unknown20[36];
} M12_M12_Mrx_HandleDeath_Frame;
typedef char check_m12_m12_mrx_handledeath_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_HandleDeath_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 dogControlEnabled;
    u8 unknown15[3];
} M12_M12_Mrx_SetDogControlEnabled_Frame;
typedef char check_m12_m12_mrx_setdogcontrolenabled_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_SetDogControlEnabled_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER Alllevels_Poodle_SetCanRelieveSelf_fc = { Alllevels_Poodle_SetCanRelieveSelf, sizeof(M12_M12_Mrx_SetDogControlEnabled_Frame), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_WalkTheDogState_enter_fc = { M12_M12_Mrx_WalkTheDogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_WalkTheDogState_run_fc = { M12_M12_Mrx_WalkTheDogState_run, sizeof(M12_M12_Mrx_WalkTheDogState_run_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_WalkTheDogState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_root_enter_fc = { M12_M12_Mrx_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_MeetFirstLadyState_destroy_fc = { M12_M12_Mrx_MeetFirstLadyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_MeetFirstLadyState_run_fc = { M12_M12_Mrx_MeetFirstLadyState_run, sizeof(M12_M12_Mrx_MeetFirstLadyState_run_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_MeetFirstLadyState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_AnswerFirstLadyCallState_enter_fc = { M12_M12_Mrx_AnswerFirstLadyCallState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_AnswerFirstLadyCallState_run_fc = { M12_M12_Mrx_AnswerFirstLadyCallState_run, sizeof(M12_M12_Mrx_AnswerFirstLadyCallState_run_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_AnswerFirstLadyCallState_run_Frame, justiceDead), 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_UseIntercomState_run_fc = { M12_M12_Mrx_UseIntercomState_run, sizeof(M12_M12_Mrx_UseIntercomState_run_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_UseIntercomState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_GreetAlbinoState_enter_fc = { M12_M12_Mrx_GreetAlbinoState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_GreetAlbinoState_run_fc = { M12_M12_Mrx_GreetAlbinoState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_FollowRouteState_enter_fc = { M12_M12_Mrx_FollowRouteState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_FollowRouteState_run_fc = { M12_M12_Mrx_FollowRouteState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_HandleDeath_fc = { M12_M12_Mrx_HandleDeath, sizeof(M12_M12_Mrx_HandleDeath_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_HandleDeath_Frame, flags), 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_root_run_fc = { M12_M12_Mrx_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_WaitForDogState_enter_fc = { M12_M12_Mrx_WaitForDogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_WaitForDogState_run_fc = { M12_M12_Mrx_WaitForDogState_run, sizeof(M12_M12_Mrx_WaitForDogState_run_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_WaitForDogState_run_Frame, justiceScript), 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_FollowSuspiciousHitmanState_run_fc = { M12_M12_Mrx_FollowSuspiciousHitmanState_run, sizeof(M12_M12_Mrx_FollowSuspiciousHitmanState_run_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_FollowSuspiciousHitmanState_run_Frame, followResult), 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_StartWalkTheDogState_enter_fc = { M12_M12_Mrx_StartWalkTheDogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_StartWalkTheDogState_destroy_fc = { M12_M12_Mrx_StartWalkTheDogState_destroy, sizeof(M12_M12_Mrx_StartWalkTheDogState_destroy_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_StartWalkTheDogState_destroy_Frame, justiceState), 0 };
const FUNCTIONCONTROLLER M12_M12_Mrx_StartWalkTheDogState_run_fc = { M12_M12_Mrx_StartWalkTheDogState_run, sizeof(M12_M12_Mrx_StartWalkTheDogState_run_Frame), SC_LOCALS_SIZE(M12_M12_Mrx_StartWalkTheDogState_run_Frame, justiceState), 0 };
const STATECONTROLLER M12_M12_Mrx_root = { &M12_M12_Mrx_root_run_fc, &M12_M12_Mrx_root_enter_fc, 0, 0, M12_M12_Mrx_functions, 1, 6, &Alllevels_Armed_root, 0 };
const STATECONTROLLER M12_M12_Mrx_WalkTheDogState = { &M12_M12_Mrx_WalkTheDogState_run_fc, &M12_M12_Mrx_WalkTheDogState_enter_fc, 0, 0, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
const STATECONTROLLER M12_M12_Mrx_MeetFirstLadyState = { &M12_M12_Mrx_MeetFirstLadyState_run_fc, 0, &M12_M12_Mrx_MeetFirstLadyState_destroy_fc, 0, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
const STATECONTROLLER M12_M12_Mrx_AnswerFirstLadyCallState = { &M12_M12_Mrx_AnswerFirstLadyCallState_run_fc, &M12_M12_Mrx_AnswerFirstLadyCallState_enter_fc, 0, 0, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
const STATECONTROLLER M12_M12_Mrx_UseIntercomState = { &M12_M12_Mrx_UseIntercomState_run_fc, 0, 0, 0, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
const STATECONTROLLER M12_M12_Mrx_GreetAlbinoState = { &M12_M12_Mrx_GreetAlbinoState_run_fc, &M12_M12_Mrx_GreetAlbinoState_enter_fc, 0, 0, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
const STATECONTROLLER M12_M12_Mrx_FollowRouteState = { &M12_M12_Mrx_FollowRouteState_run_fc, &M12_M12_Mrx_FollowRouteState_enter_fc, 0, M12_M12_Mrx_FollowRouteState_messages, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
const STATECONTROLLER M12_M12_Mrx_WaitForDogState = { &M12_M12_Mrx_WaitForDogState_run_fc, &M12_M12_Mrx_WaitForDogState_enter_fc, 0, 0, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
const STATECONTROLLER M12_M12_Mrx_FollowSuspiciousHitmanState = { &M12_M12_Mrx_FollowSuspiciousHitmanState_run_fc, 0, 0, 0, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
const STATECONTROLLER M12_M12_Mrx_StartWalkTheDogState = { &M12_M12_Mrx_StartWalkTheDogState_run_fc, &M12_M12_Mrx_StartWalkTheDogState_enter_fc, &M12_M12_Mrx_StartWalkTheDogState_destroy_fc, M12_M12_Mrx_StartWalkTheDogState_messages, M12_M12_Mrx_functions, 2, 6, &M12_M12_Mrx_root, 0 };
static const SCRIPTIMPORT M12_M12_Mrx_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Mrx_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    REF justiceScript;
    u8 unknown4[56];
} M12_M12_Mrx_AnswerFirstLadyCallState_Variables;
typedef char check_m12_m12_mrx_answerfirstladycallstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_AnswerFirstLadyCallState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    f32 startTime;
    u8 unknown4[56];
} M12_M12_Mrx_WaitForDogState_Variables;
typedef char check_m12_m12_mrx_waitfordogstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Mrx_WaitForDogState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M12_M12_Mrx_AnswerFirstLadyCallState_Variables answerFirstLadyCallState;
    M12_M12_Mrx_WaitForDogState_Variables waitForDogState;
    Alllevels_Armed_StateVariables inherited;
} M12_M12_Mrx_StateVariables;

const SCRIPTCREATOR __ob_script_M12_M12_Mrx = {
    "M12_M12_Mrx",
    sizeof(M12_M12_Mrx_Variables),
    sizeof(M12_M12_Mrx_StateVariables),
    &M12_M12_Mrx_root,
    &__ob_script_Alllevels_Armed,
    M12_M12_Mrx_virtual_states,
    M12_M12_Mrx_ProcessMessage,
    M12_M12_Mrx_Initialize,
    M12_M12_Mrx_statics,
    M12_M12_Mrx_Imports,
    M12_M12_Mrx_StaticImports,
    M12_M12_Mrx_UnpackResources,
    M12_M12_Mrx_UnpackStaticResources,
    M12_M12_Mrx_properties
};



f32 Alllevels_Poodle_SetCanRelieveSelf(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M12_M12_Mrx_SetDogControlEnabled_Frame *vframe;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M12_M12_Mrx_SetDogControlEnabled_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->actorFlags = (pScriptVariables->actorFlags & ~HUMAN_FLAG_RETRIEVING_SUITCASE) | ((vframe->dogControlEnabled & 1) << 6);
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Mrx_WalkTheDogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowWaypointListOnce_Frame Alllevels_Basefunc_FollowWaypointListOnce;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M12_M12_Justice_IsSelfDead_Frame M12_M12_Justice_IsSelfDead;
} M12_M12_Mrx_WalkTheDogState_run_Children;

f32 M12_M12_Mrx_WalkTheDogState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 justiceIsDead : 1;
        u8 : 7;
        f32 speechRoll;
    } WalkTheDogFrame;
    typedef struct {
        LocalVarEntry header;
        u8 isDead : 1;
        u8 : 7;
    } JusticeStatusFrame;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        REF waypoints;
        const STATECONTROLLER *nextState;
        REF pathFollower;
    } FollowWaypointsFrame;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    WalkTheDogFrame *frame;
    volatile WalkTheDogFrame *vframe;
    const M12_M12_Mrx_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (WalkTheDogFrame *)pFrame;
    vframe = (volatile WalkTheDogFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Mrx_WalkTheDogState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Mrx_WalkTheDogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        return __ob_rt_alien_call(pSS, variables->justiceScript, pFrame, 2, &M12_M12_Justice_IsSelfDead_fc);
    case 2:
        vframe->justiceIsDead = *(const u8 *)&((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject;
        if (!vframe->justiceIsDead) {
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = variables->lookTarget;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
leave:
        {
            volatile FollowWaypointsFrame *args = (volatile FollowWaypointsFrame *)pFrame->m_pNextVariables;
            args->waypoints = variables->routeWaypoints;
            args->nextState = &M12_M12_Mrx_WaitForDogState;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
        return SC_CONTINUE;
    case 3:
        frame->speechRoll = ScriptImports.Engine__Random() * 4.0f;
        if (vframe->speechRoll < 2.0f) {
            if (vframe->speechRoll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/XWalksDog/M12_XWD_01MrX");
                ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/XWalksDog/M12_XWD_02MrX");
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        } else {
            if (vframe->speechRoll < 3.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/XWalksDog/M12_XWD_03MrX");
                ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
                return SC_CONTINUE;
            }
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M12/Oneliners/XWalksDog/M12_XWD_04MrX");
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
            return SC_CONTINUE;
        }
    case 4:
        goto leave;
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

f32 M12_M12_Mrx_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Mrx_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Armed_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->time2 = 0.0f;
        pScriptVariables->flag2A0_1 = 0;
        pScriptVariables->insideCheckArea = 1;
        pScriptVariables->albinoGreeted = 0;
        pScriptVariables->crossArmsAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Cross_Arms");
        pScriptVariables->scratchHeadAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/ScratchHead");
        pScriptVariables->uBGreeting06Anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Ambient_02/UB_Greeting_06");
        pScriptVariables->justiceScript = 0;
        pScriptVariables->justiceScript = SF.FindScriptStateByRef(pScriptVariables->lookTarget, "m12.m12_justice");
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M12_M12_Mrx_MeetFirstLadyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, 0);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Mrx_MeetFirstLadyState_run_Children;

f32 M12_M12_Mrx_MeetFirstLadyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Mrx_MeetFirstLadyState_run_Frame *frame;
    Alllevels_Human_TurnToFaceObject_Frame *next;
    LocalVarEntry *child;
    u32 meetingPoint;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Mrx_MeetFirstLadyState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Mrx_MeetFirstLadyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Mrx_MeetFirstLadyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        ScriptImports.Zactor__Stoppath(pSS->m_rThis);
        SF.SendScriptCommand((pScriptVariables->meetingPoint), MSG_m12_firstladyfoundmrx, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables;
        *(volatile uptr *)&next->target = (uptr)pScriptVariables->meetingPoint;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next)->quickTurnByte = ((volatile Alllevels_Human_TurnToFaceObject_Frame *)next)->quickTurnByte & 0xFE;
        *(volatile f32 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnResult = (frame->turnResult & ~1) | (*(volatile u8 *)&((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ScriptImports.Zlink__Lockfacing(pSS->m_rThis, (pScriptVariables->meetingPoint));
        meetingPoint = (pScriptVariables->meetingPoint);
        *(uptr *)&((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = meetingPoint;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        *(volatile u16 *)&((Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile u32 *)&((Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 2.5f;
    case 6:
        *(uptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = (uptr)&M12_M12_Mrx_AnswerFirstLadyCallState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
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

f32 M12_M12_Mrx_AnswerFirstLadyCallState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF requester;
    } JusticeRequestArguments;
    typedef char check_justice_request[(sizeof(void *) != 4 || sizeof(JusticeRequestArguments) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Mrx_AnswerFirstLadyCallState_Variables *state = pSS->m_pStateVariables;
    const M12_M12_Mrx_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(JusticeRequestArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(JusticeRequestArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        state->justiceScript = SF.FindScriptStateByRef(variables->lookTarget, "m12.m12_justice");
        ((JusticeRequestArguments *)pFrame->m_pNextVariables)->requester = pSS->m_rThis;
        return __ob_rt_alien_call(pSS, state->justiceScript, pFrame, 2, &M12_SetRequestedTarget_fc);
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowWaypointListOnce_Frame Alllevels_Basefunc_FollowWaypointListOnce;
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Poodle_F73_Frame Alllevels_Poodle_F73;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M12_M12_Justice_IsSelfDead_Frame M12_M12_Justice_IsSelfDead;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Mrx_AnswerFirstLadyCallState_run_Children;

f32 M12_M12_Mrx_AnswerFirstLadyCallState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *calleeController;
    LocalVarEntry *pFrame;
    volatile M12_M12_Mrx_AnswerFirstLadyCallState_run_Frame *vframe;
    LocalVarEntry *next;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next2;
    volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *next3;
    Alllevels_Basefunc_FollowWaypointListOnce_Frame *next4;
    volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next5;
    LocalVarEntry *child;
    u32 justiceScript;
    M12_M12_Mrx_Variables *pScriptVariables;
    M12_M12_Mrx_AnswerFirstLadyCallState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Mrx_AnswerFirstLadyCallState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Mrx_AnswerFirstLadyCallState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Mrx_AnswerFirstLadyCallState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        justiceScript = (pScriptVariables->justiceScript);
        return __ob_rt_alien_call(pSS, justiceScript, pFrame, 2, &M12_M12_Justice_IsSelfDead_fc);
    case 2:
        next = pFrame->m_pNextVariables;
        vframe->justiceDead = (vframe->justiceDead & 0xFE) | (((M12_M12_Justice_IsSelfDead_Frame *)next)->result & 1);
        if (vframe->justiceDead & 1) {
            ((ScriptStateChangeArguments *)next)->target = &M12_M12_Mrx_FollowRouteState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        *(volatile uptr *)&((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = (uptr)pStateVariables->justiceScript;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 4:
        next5 = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next5->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        next5->playbackMode = 1;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = "/M12/Dialogue/FirstLadyCallXForWalk/M12_FLCXFW_02MrX";
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 6:
        next2 = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        vframe->speechResult = (u32)((Alllevels_Human_PlaySpeechLine_Frame *)next2)->result;
        *(volatile u16 *)&next2->clip = pScriptVariables->scratchHeadAnim;
        *(volatile u8 *)&next2->mirror = *(volatile u8 *)&((Alllevels_Human_PlaySpeechLine_Frame *)next2)->result & 0xFE;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 7:
        *(volatile uptr *)&((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 8:
        next4 = (Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
        calleeController = &Alllevels_Poodle_F73_fc;
        *(u8 *)&next4->waypoints = (u8) * (u8 *)&((M12_LookAtTarget_Frame *)next4)->refObject & 0xFE;
        justiceScript = (pStateVariables->justiceScript);
        return __ob_rt_alien_call(pSS, justiceScript, pFrame, 9, calleeController);
    case 9:
        next3 = (volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
        next3->waypoints = pScriptVariables->waypointList2;
        next3->nextState = &M12_M12_Mrx_StartWalkTheDogState;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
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

f32 M12_M12_Mrx_UseIntercomState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 loop : 1;
        u8 : 7;
        anim clip;
    } UpperBodyAnimationArguments;
    enum { PlayOnce = 1 };
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 playFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    typedef char check_interaction_frame[(sizeof(void *) != 4 || sizeof(InteractionFrame) == 0x34) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M12_M12_Mrx_UseIntercomState_run_Frame *vframe = (volatile M12_M12_Mrx_UseIntercomState_run_Frame *)pFrame;
    M12_M12_Mrx_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(InteractionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(InteractionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->idleState = pSS->m_pStateController;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = variables->interactionTarget;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        vframe->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)child)->result;
        {
            volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)child;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        ((volatile UpperBodyAnimationArguments *)child)->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        ((volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)child)->rightHand = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M12_M12_Mrx_FollowRouteState;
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

void M12_M12_Mrx_Imports(ScriptState *pSS) {
    M12_M12_Mrx_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Armed_Imports(pSS);
    SF.Input(&pScriptVariables->lookTarget, sizeof(pScriptVariables->lookTarget));
    SF.Input(&pScriptVariables->waypointList2, sizeof(pScriptVariables->waypointList2));
    SF.Input(&pScriptVariables->routeWaypoints, sizeof(pScriptVariables->routeWaypoints));
    SF.Input(&pScriptVariables->meetingPoint, sizeof(pScriptVariables->meetingPoint));
    SF.Input(&pScriptVariables->interactionTarget, sizeof(pScriptVariables->interactionTarget));
    SF.Input(&pScriptVariables->importedRef2C0, sizeof(pScriptVariables->importedRef2C0));
    SF.Input(&pScriptVariables->state6Argument, sizeof(pScriptVariables->state6Argument));
    SF.Input(&pScriptVariables->firstArea, sizeof(pScriptVariables->firstArea));
    SF.Input(&pScriptVariables->secondArea, sizeof(pScriptVariables->secondArea));
    SF.Input(&pScriptVariables->requiredSuit, sizeof(pScriptVariables->requiredSuit));
}

void M12_M12_Mrx_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF area;
    } CheckInsideMessage;
    enum {
        InsideFirstArea = 1 << 1,
        InsideSecondArea = 1 << 2,
        InsideBothAreas = InsideFirstArea | InsideSecondArea
    };
    M12_M12_Mrx_Variables *variables = pSS->m_pScriptVariables;
    const CheckInsideMessage *entered = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (entered->area == variables->firstArea) {
        variables->areaFlags |= InsideFirstArea;
    } else if (entered->area == variables->secondArea) {
        variables->areaFlags |= InsideSecondArea;
    }
    if ((variables->areaFlags & InsideBothAreas) == InsideBothAreas &&
        ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
        transition->target = &M12_M12_Mrx_FollowSuspiciousHitmanState;
        __ob_rt_call_state(pSS, &transition->header, 4, &__ob_rt_change_state);
    }
    SF.Free(transition);
}

void M12_M12_Mrx_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    s32 triggerArea;
    M12_M12_Mrx_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    triggerArea = payload->area;
    if (triggerArea == pScriptVariables->firstArea) {
        pScriptVariables->flag2A0_1 = 0;
        return;
    }
    if (triggerArea == pScriptVariables->secondArea) {
        pScriptVariables->insideCheckArea = 0;
    }
}

void M12_M12_Mrx_on_crossingdoor(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Mrx_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        SF.SendScriptCommand(pScriptVariables->lookTarget, MSG_evsmdog_ownerwalksdoor, NULL, pSS->m_rThis);
    }
}

void M12_M12_Mrx_on_m12_firstladyfoundmrx(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Mrx_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Mrx_MeetFirstLadyState;
        __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Mrx_on_m12_intercom(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Mrx_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->areaFlags & 4) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Mrx_UseIntercomState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Mrx_on_m12_mrxalbinonod(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Mrx_GreetAlbinoState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Mrx_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_objectvisible_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    void (*process)(ScriptState *, u16, void *);
    M12_M12_Mrx_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (((pScriptVariables->areaFlags & 6) == 6) && (payload->subject == Alllevels_Perceptionconverter_savedHitman)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Mrx_FollowSuspiciousHitmanState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    if (pSS->m_pMessageHandler != NULL) {
loop_6:
        handler = pSS->m_pMessageHandler;
        parent = handler->m_pParentCreator;
        process = handler->ProcessMessage;
        pSS->m_pMessageHandler = parent;
        if (process != NULL) {
            process(pSS, msg, pData);
        } else if (parent == NULL) {

        } else {
            goto loop_6;
        }
    }
    SF.Free(stateFrame);
}

void M12_M12_Mrx_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

    if (ScriptImports.M12Levelcontrol__Sihighnoonsilenced() == 0) {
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

f32 M12_M12_Mrx_GreetAlbinoState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M12_M12_Mrx_WalkTheDogState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Mrx_GreetAlbinoState_run_Children;

f32 M12_M12_Mrx_GreetAlbinoState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *next;
    LocalVarEntry *child;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Mrx_GreetAlbinoState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Mrx_GreetAlbinoState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->albinoGreeted = 1;
        next = (Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = (u16)pScriptVariables->uBGreeting06Anim;
        *(volatile u8 *)&next->mirror = *(volatile u8 *)&next->mirror & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Mrx_WalkTheDogState;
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

f32 M12_M12_Mrx_FollowRouteState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Mrx_FollowRouteState_on_m12_intercom(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Mrx_UseIntercomState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Mrx_FollowRouteState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_intercom:
        M12_M12_Mrx_FollowRouteState_on_m12_intercom(pSS, msg, pData);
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

f32 M12_M12_Mrx_FollowRouteState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        {
            volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *args = (volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
            args->waypoints = pScriptVariables->state6Argument;
            args->nextState = &M12_M12_Mrx_FollowRouteState;
        }
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
        return SC_CONTINUE;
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
    Alllevels_Poodle_GetOwner_Frame Alllevels_Poodle_GetOwner;
    M12_M12_Justice_IsSelfDead_Frame M12_M12_Justice_IsSelfDead;
} M12_M12_Mrx_HandleDeath_Children;

f32 M12_M12_Mrx_HandleDeath(ScriptState *pSS) {
    enum { JusticeIsDead = 1 << 0 };
    typedef struct {
        LocalVarEntry header;
        u8 flags;
        REF escortedActor;
        REF hitman;
        v3 hitmanDirection;
        v3 hitmanPosition;
        v3 ownPosition;
    } JusticeOwnerFrame;
    typedef char check_owner_frame[(sizeof(void *) != 4 ||
                                       sizeof(JusticeOwnerFrame) == 0x44)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 flags;
    } JusticeStatusFrame;
    typedef struct {
        LocalVarEntry header;
        REF actor;
    } EscortedActorFrame;
    enum { ChildFrameSize = sizeof(M12_M12_Mrx_HandleDeath_Children) };
    LocalVarEntry *pFrame;
    LocalVarEntry *allocated;
    LocalVarEntry *child;
    JusticeOwnerFrame *frame;
    volatile JusticeOwnerFrame *vframe;
    M12_M12_Mrx_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (JusticeOwnerFrame *)pFrame;
    vframe = (volatile JusticeOwnerFrame *)pFrame;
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
        return __ob_rt_alien_call(pSS, variables->justiceScript, pFrame, 2, &Alllevels_Poodle_GetOwner_fc);
    case 2:
        vframe->escortedActor =
            ((const EscortedActorFrame *)pFrame->m_pNextVariables)->actor;
        return __ob_rt_alien_call(pSS, variables->justiceScript, pFrame, 3, &M12_M12_Justice_IsSelfDead_fc);
    case 3:
        child = pFrame->m_pNextVariables;
        vframe->flags =
            (vframe->flags & ~JusticeIsDead) |
            (((const JusticeStatusFrame *)child)->flags & JusticeIsDead);
        if (vframe->escortedActor != pSS->m_rThis) {
            break;
        }
        if (vframe->flags & JusticeIsDead) {
            break;
        }
        vframe->hitman = Alllevels_Perceptionconverter_savedHitman;
        ScriptImports.Zgeom__Getposdir(vframe->hitman, &frame->hitmanPosition,
            &frame->hitmanDirection);
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &frame->ownPosition, &frame->hitmanDirection);
        if (!(ScriptImports.Math__Vdist(&frame->hitmanPosition, &frame->ownPosition) < 2500.0f)) {
            break;
        }
        SF.SendScriptCommand(variables->lookTarget, MSG_m12_hitmanownsjustice, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
        break;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Mrx_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_objectvisible:
        M12_M12_Mrx_on_objectvisible(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M12_M12_Mrx_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_crossingdoor:
        M12_M12_Mrx_on_crossingdoor(pSS, msg, pData);
        return;
    case MSG_perception:
        M12_M12_Mrx_on_perception(pSS, msg, pData);
        return;
    case MSG_m12_intercom:
        M12_M12_Mrx_on_m12_intercom(pSS, msg, pData);
        return;
    case MSG_m12_firstladyfoundmrx:
        M12_M12_Mrx_on_m12_firstladyfoundmrx(pSS, msg, pData);
        return;
    case MSG_m12_mrxalbinonod:
        M12_M12_Mrx_on_m12_mrxalbinonod(pSS, msg, pData);
        return;
    case MSG_checkinsideleave:
        M12_M12_Mrx_on_checkinsideleave(pSS, msg, pData);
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

f32 M12_M12_Mrx_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Mrx_root_enter_fc);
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Mrx_FollowRouteState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

f32 M12_M12_Mrx_WaitForDogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Mrx_WaitForDogState_Variables *pStateVariables;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->startTime = ScriptImports.Engine__Gettime();
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Poodle_F73_Frame Alllevels_Poodle_F73;
    M12_SetRequestedTarget_Frame M12_SetRequestedTarget;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Mrx_WaitForDogState_run_Children;

f32 M12_M12_Mrx_WaitForDogState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 flags;
    } PoodleSettingArguments;
    typedef struct {
        LocalVarEntry header;
        REF target;
    } JusticeTargetArguments;
    enum { ChildFrameSize = sizeof(M12_M12_Mrx_WaitForDogState_run_Children),
        PoodleSettingEnabled = 1 << 0 };
    LocalVarEntry *pFrame;
    volatile M12_M12_Mrx_WaitForDogState_run_Frame *vframe;
    LocalVarEntry *allocated;
    const M12_M12_Mrx_Variables *variables;
    const M12_M12_Mrx_WaitForDogState_Variables *state;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Mrx_WaitForDogState_run_Frame *)pFrame;
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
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
    case 2:
    case 3:
    case 5:
        if (!(25.0f <= ScriptImports.Engine__Gettime() - state->startTime ||
                ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, variables->meetingPoint) <= 500.0f)) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        vframe->justiceScript =
            SF.FindScriptStateByRef(variables->lookTarget, "alllevels.poodle");
        ((PoodleSettingArguments *)pFrame->m_pNextVariables)->flags |= PoodleSettingEnabled;
        return __ob_rt_alien_call(pSS, vframe->justiceScript, pFrame, 7,
            &Alllevels_Poodle_F73_fc);
    case 7:
        ((volatile JusticeTargetArguments *)pFrame->m_pNextVariables)->target = variables->meetingPoint;
        return __ob_rt_alien_call(pSS, vframe->justiceScript, pFrame, 8,
            &M12_SetRequestedTarget_fc);
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Mrx_FollowRouteState;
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

void M12_M12_Mrx_StaticImports(ScriptState *pSS) {
}

void M12_M12_Mrx_Initialize(void) {
}

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Mrx_FollowSuspiciousHitmanState_run_Children;

f32 M12_M12_Mrx_FollowSuspiciousHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Mrx_FollowSuspiciousHitmanState_run_Frame *frame;
    Alllevels_Basefunc_FollowObjectWalking_Frame *next;
    LocalVarEntry *child;
    uptr idleState;
    uptr nextIdleState;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Mrx_FollowSuspiciousHitmanState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Mrx_FollowSuspiciousHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Mrx_FollowSuspiciousHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Silevelcontrol__Getcurrenthitmansuit() != pScriptVariables->requiredSuit) {
            idleState = ((uptr)pScriptVariables->idleState);
            if (idleState != 0) {
                *(uptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = idleState;
                __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 2:
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0 && 30.0f < (ScriptImports.Engine__Gettime() - pScriptVariables->time2)) {
            next = (Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables;
            {
                Alllevels_Basefunc_FollowObjectWalking_Frame *args = (Alllevels_Basefunc_FollowObjectWalking_Frame *)next;
                args->stopDistance = -150.0f;
                args->target = Alllevels_Perceptionconverter_savedHitman;
            }
            *(SC_POINTER_SLOT(s32) *)&next->followUp = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        }
resume_idle_state:
        nextIdleState = ((uptr)pScriptVariables->idleState);
        if (nextIdleState != 0) {
            *(uptr *)&((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = nextIdleState;
            __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 9:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        frame->followResult = ((volatile Alllevels_Basefunc_FollowObjectWalking_Frame *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Zhm3Actor__Gettension(pSS->m_rThis) <= 20.0f) {
            ScriptImports.Dialog__Startonelinerdialog(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman, "/M12/Oneliners/XSeeHMAsCarpenter/M12_XSHMAC_01MrX");
        case 4:
        case 5:
        case 7:
            if (ScriptImports.Dialog__Isplaying()) {
                if (__ob_rt_check_timeout(pSS, 6)) {
                    return 0.0f;
                }
            case 6:
                pFrame->m_lFunctionIndex = 7;
                return 0.2f;
            } else {
            case 8:
                pScriptVariables->time2 = ScriptImports.Engine__Gettime();
                goto resume_idle_state;
            }
            return 0.0f;
        }
        goto resume_idle_state;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M12_M12_Mrx_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Mrx_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Mrx_StartWalkTheDogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Mrx_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &M12_M12_Mrx_StartWalkTheDogState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Poodle_F73_Frame Alllevels_Poodle_F73;
    M12_M12_Mrx_SetDogControlEnabled_Frame Alllevels_Poodle_SetCanRelieveSelf;
} M12_M12_Mrx_StartWalkTheDogState_destroy_Children;

f32 M12_M12_Mrx_StartWalkTheDogState_destroy(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 enable : 1;
        u8 : 7;
    } DogSettingArguments;
    typedef char check_dog_setting_arguments[(sizeof(void *) != 4 || sizeof(DogSettingArguments) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Mrx_StartWalkTheDogState_destroy_Frame *frame = (M12_M12_Mrx_StartWalkTheDogState_destroy_Frame *)pFrame;
    const M12_M12_Mrx_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M12_M12_Mrx_StartWalkTheDogState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Mrx_StartWalkTheDogState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->justiceState = SF.FindScriptStateByRef(variables->lookTarget, "alllevels.poodle");
        ((volatile DogSettingArguments *)pFrame->m_pNextVariables)->enable = 0;
        return __ob_rt_alien_call(pSS, frame->justiceState, pFrame, 2, &Alllevels_Poodle_SetCanRelieveSelf_fc);
    case 2:
        ((volatile DogSettingArguments *)pFrame->m_pNextVariables)->enable = 0;
        return __ob_rt_alien_call(pSS, frame->justiceState, pFrame, 3, &Alllevels_Poodle_F73_fc);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Mrx_StartWalkTheDogState_on_m12_mrxalbinonod(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Mrx_GreetAlbinoState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Mrx_StartWalkTheDogState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_mrxalbinonod:
        M12_M12_Mrx_StartWalkTheDogState_on_m12_mrxalbinonod(pSS, msg, pData);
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
    Alllevels_Poodle_F73_Frame Alllevels_Poodle_F73;
    M12_M12_Mrx_SetDogControlEnabled_Frame Alllevels_Poodle_SetCanRelieveSelf;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Mrx_StartWalkTheDogState_run_Children;

f32 M12_M12_Mrx_StartWalkTheDogState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Mrx_StartWalkTheDogState_run_Frame *frame = (M12_M12_Mrx_StartWalkTheDogState_run_Frame *)pFrame;
    const M12_M12_Mrx_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(M12_M12_Mrx_StartWalkTheDogState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Mrx_StartWalkTheDogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->justiceState = SF.FindScriptStateByRef(variables->lookTarget, "alllevels.poodle");
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->enable = 1;
        return __ob_rt_alien_call(pSS, frame->justiceState, pFrame, 2, &Alllevels_Poodle_F73_fc);
    case 2:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->enable = 1;
        return __ob_rt_alien_call(pSS, frame->justiceState, pFrame, 3, &Alllevels_Poodle_SetCanRelieveSelf_fc);
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M12_M12_Mrx_WalkTheDogState;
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
