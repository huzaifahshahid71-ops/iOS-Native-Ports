#include "openblood/decompiled.h"
#include "M12_M12_Justice.h"
#include "Alllevels/Civilian.h"
#include "payloads.h"
#include "module-support.h"
#include "Alllevels/Poodle.h"

#define M12_M12_FIRSTLADY_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 mask; \
        struct { \
            u8 enteredSecondArea : 1; \
            u8 insideFirstArea : 1; \
            u8 mrxFound : 1; \
            u8 flag290_3 : 1; \
            u8 flag290_4 : 1; \
            u8 returnInProgress : 1; \
            u8 flag290_6 : 1; \
            u8 : 1; \
            s8 impatience; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF justiceRef; \
    REF interactionTarget; \
    s32 geomRef; \
    REF nsaGuyRef; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state7NextState; \
    REF interactionTarget2; \
    REF conversationPartner; \
    REF importedRef2B0; \
    REF returnWaypoints; \
    REF waypoints; \
    REF walkPointRef; \
    REF importedRef2C0; \
    s32 state8Argument; \
    REF firstArea; \
    REF secondArea; \
    REF justiceScript; \
    anim kissingAnim; \
    anim kissingStartAnim; \
    u16 kissingStopAnim; \
    anim shrugShoulderAnim; \
    anim talkTelecomAnim; \
    u8 unknown2DE[2];

typedef struct {
    M12_M12_FIRSTLADY_VARIABLES
} M12_M12_Firstlady_Variables;
typedef char check_m12_m12_firstlady_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_Variables) == 0x2e0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const char *spokenLine;
    const char *intercomLine;
    s32 speechResult;
} M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame;
typedef char check_m12_m12_firstlady_callnsaguyontelecom_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 justiceOwner;
    s32 savedOwner;
} M12_M12_Firstlady_root_enter_Frame;
typedef char check_m12_m12_firstlady_root_enter_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_root_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15[2];
    u8 unknown17;
} M12_M12_Firstlady_KissState_run_Frame;
typedef char check_m12_m12_firstlady_kissstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_KissState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    REF escortedActor;
    s32 interactionResult;
} M12_M12_Firstlady_WaitForNsaGuyState_run_Frame;
typedef char check_m12_m12_firstlady_waitfornsaguystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_WaitForNsaGuyState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M12_M12_Firstlady_WalkToInteractionSpotState_run_Frame;
typedef char check_m12_m12_firstlady_walktointeractionspotstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_WalkToInteractionSpotState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 speechResult;
    s32 moveResult;
    REF dogOwner;
} M12_M12_Firstlady_CallForWalkState_run_Frame;
typedef char check_m12_m12_firstlady_callforwalkstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_CallForWalkState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[2];
    u8 unknown17;
} M12_M12_Firstlady_CallNsaGuyState_run_Frame;
typedef char check_m12_m12_firstlady_callnsaguystate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_CallNsaGuyState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 justiceDead;
    u8 unknown15[3];
    s32 callResult;
} M12_M12_Firstlady_NsaGuyVisitState_run_Frame;
typedef char check_m12_m12_firstlady_nsaguyvisitstate_run_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Firstlady_NsaGuyVisitState_run_Frame) == 0x1c) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Poodle_GetOwner_fc;
extern const FUNCTIONCONTROLLER M12_SetRequestedTarget_fc;
extern const FUNCTIONCONTROLLER M12_M12_Justice_IsSelfDead_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
extern anim Alllevels_Human_savedAnim_Talk_Listen_Talk_01;

const FUNCTIONCONTROLLER M12_M12_Firstlady_root_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_WaitForNsaGuyState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_WaitForNsaGuyState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_WaitForNsaGuyState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_IdleState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_IdleState_run_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_WalkToInteractionSpotState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_WalkToInteractionSpotState;
const STATECONTROLLER M12_M12_Firstlady_IdleState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_TalkToNsaGuyState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_TalkToNsaGuyState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_TalkToNsaGuyState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_CallForWalkState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_CallForWalkState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_CallNsaGuyState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_NsaGuyVisitState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_NsaGuyVisitState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_NsaGuyVisitState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_CallNsaGuyState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_CallNsaGuyState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_WalkRouteState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_WalkRouteState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_KissState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_KissState_destroy_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_KissState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_KissState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_KissingState_run_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_ReturnAfterKissState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_ReturnAfterKissState;
const STATECONTROLLER M12_M12_Firstlady_KissingState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_WaitForKissState_enter_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_WaitForKissState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_WaitForKissState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_WalkToKissSpotState_run_fc;
const STATECONTROLLER M12_M12_Firstlady_WalkToKissSpotState;
const FUNCTIONCONTROLLER M12_M12_Firstlady_LockMovementIgnoringReservations_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_root_run_fc;
const STATECONTROLLER M12_M12_Firstlady_root;
const FUNCTIONCONTROLLER M12_M12_Firstlady_UnlockMovementUsingReservations_fc;
const FUNCTIONCONTROLLER M12_M12_Firstlady_CallNsaGuyOnTelecom_fc;
f32 M12_M12_Firstlady_root_enter(ScriptState *pSS);
void M12_M12_Firstlady_Imports(ScriptState *pSS);
f32 M12_M12_Firstlady_WaitForNsaGuyState_enter(ScriptState *pSS);
f32 M12_M12_Firstlady_WaitForNsaGuyState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_IdleState_enter(ScriptState *pSS);
void M12_M12_Firstlady_WaitForNsaGuyState_on_m12_talktonsaguy(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_WaitForNsaGuyState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_WaitForNsaGuyState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Firstlady_IdleState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_WalkToInteractionSpotState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_TalkToNsaGuyState_destroy(ScriptState *pSS);
f32 M12_M12_Firstlady_TalkToNsaGuyState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_CallForWalkState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_CallNsaGuyState_destroy(ScriptState *pSS);
f32 M12_M12_Firstlady_NsaGuyVisitState_destroy(ScriptState *pSS);
f32 M12_M12_Firstlady_NsaGuyVisitState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_CallNsaGuyState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_WalkRouteState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_KissState_enter(ScriptState *pSS);
f32 M12_M12_Firstlady_KissState_destroy(ScriptState *pSS);
f32 M12_M12_Firstlady_KissState_run(ScriptState *pSS);
void M12_M12_Firstlady_KissState_on_m12_letsgoback(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_KissState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Firstlady_KissingState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_ReturnAfterKissState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_WaitForKissState_enter(ScriptState *pSS);
void M12_M12_Firstlady_WaitForKissState_on_m12_kiss(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_WaitForKissState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Firstlady_WaitForKissState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_WalkToKissSpotState_run(ScriptState *pSS);
f32 M12_M12_Firstlady_LockMovementIgnoringReservations(ScriptState *pSS);
void M12_M12_Firstlady_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_on_m12_firstladyfoundmrx(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_on_m12_letsgokissing(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M12_M12_Firstlady_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M12_M12_Firstlady_root_run(ScriptState *pSS);
void M12_M12_Firstlady_StaticImports(ScriptState *pSS);
void M12_M12_Firstlady_Initialize(void);
void M12_M12_Firstlady_UnpackResources(ScriptState *pSS);
void M12_M12_Firstlady_UnpackStaticResources(ScriptState *pSS);
f32 M12_M12_Firstlady_UnlockMovementUsingReservations(ScriptState *pSS);
f32 M12_M12_Firstlady_CallNsaGuyOnTelecom(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M12_M12_Firstlady_functions[] = {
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
    &M12_M12_Firstlady_LockMovementIgnoringReservations_fc,
};
static const STATECONTROLLER *const M12_M12_Firstlady_virtual_states[] = {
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
    &M12_M12_Firstlady_IdleState,
};
const FUNCTIONCONTROLLER M12_M12_Firstlady_root_enter_fc = { M12_M12_Firstlady_root_enter, sizeof(M12_M12_Firstlady_root_enter_Frame), SC_LOCALS_SIZE(M12_M12_Firstlady_root_enter_Frame, justiceOwner), 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_WaitForNsaGuyState_enter_fc = { M12_M12_Firstlady_WaitForNsaGuyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_WaitForNsaGuyState_run_fc = { M12_M12_Firstlady_WaitForNsaGuyState_run, sizeof(M12_M12_Firstlady_WaitForNsaGuyState_run_Frame), SC_LOCALS_SIZE(M12_M12_Firstlady_WaitForNsaGuyState_run_Frame, flags), 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_IdleState_enter_fc = { M12_M12_Firstlady_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_IdleState_run_fc = { M12_M12_Firstlady_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_WalkToInteractionSpotState_run_fc = { M12_M12_Firstlady_WalkToInteractionSpotState_run, sizeof(M12_M12_Firstlady_WalkToInteractionSpotState_run_Frame), SC_LOCALS_SIZE(M12_M12_Firstlady_WalkToInteractionSpotState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_TalkToNsaGuyState_destroy_fc = { M12_M12_Firstlady_TalkToNsaGuyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_TalkToNsaGuyState_run_fc = { M12_M12_Firstlady_TalkToNsaGuyState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_CallForWalkState_run_fc = { M12_M12_Firstlady_CallForWalkState_run, sizeof(M12_M12_Firstlady_CallForWalkState_run_Frame), SC_LOCALS_SIZE(M12_M12_Firstlady_CallForWalkState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_CallNsaGuyState_destroy_fc = { M12_M12_Firstlady_CallNsaGuyState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_NsaGuyVisitState_destroy_fc = { M12_M12_Firstlady_NsaGuyVisitState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_NsaGuyVisitState_run_fc = { M12_M12_Firstlady_NsaGuyVisitState_run, sizeof(M12_M12_Firstlady_NsaGuyVisitState_run_Frame), SC_LOCALS_SIZE(M12_M12_Firstlady_NsaGuyVisitState_run_Frame, justiceDead), 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_CallNsaGuyState_run_fc = { M12_M12_Firstlady_CallNsaGuyState_run, sizeof(M12_M12_Firstlady_CallNsaGuyState_run_Frame), SC_LOCALS_SIZE(M12_M12_Firstlady_CallNsaGuyState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_WalkRouteState_run_fc = { M12_M12_Firstlady_WalkRouteState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_KissState_enter_fc = { M12_M12_Firstlady_KissState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_KissState_destroy_fc = { M12_M12_Firstlady_KissState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_KissState_run_fc = { M12_M12_Firstlady_KissState_run, sizeof(M12_M12_Firstlady_KissState_run_Frame), SC_LOCALS_SIZE(M12_M12_Firstlady_KissState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_KissingState_run_fc = { M12_M12_Firstlady_KissingState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_ReturnAfterKissState_run_fc = { M12_M12_Firstlady_ReturnAfterKissState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_WaitForKissState_enter_fc = { M12_M12_Firstlady_WaitForKissState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_WaitForKissState_run_fc = { M12_M12_Firstlady_WaitForKissState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_WalkToKissSpotState_run_fc = { M12_M12_Firstlady_WalkToKissSpotState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_LockMovementIgnoringReservations_fc = { M12_M12_Firstlady_LockMovementIgnoringReservations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_root_run_fc = { M12_M12_Firstlady_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M12_M12_Firstlady_UnlockMovementUsingReservations_fc = { M12_M12_Firstlady_UnlockMovementUsingReservations, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M12_M12_Firstlady_CallNsaGuyOnTelecom_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame, spokenLine), SC_MEMBER_END(M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame, intercomLine), FIXUP_END };
const FUNCTIONCONTROLLER M12_M12_Firstlady_CallNsaGuyOnTelecom_fc = { M12_M12_Firstlady_CallNsaGuyOnTelecom, sizeof(M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame), SC_LOCALS_SIZE(M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame, speechResult), M12_M12_Firstlady_CallNsaGuyOnTelecom_fc_strings };
const STATECONTROLLER M12_M12_Firstlady_root = { &M12_M12_Firstlady_root_run_fc, &M12_M12_Firstlady_root_enter_fc, 0, 0, M12_M12_Firstlady_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M12_M12_Firstlady_WaitForNsaGuyState = { &M12_M12_Firstlady_WaitForNsaGuyState_run_fc, &M12_M12_Firstlady_WaitForNsaGuyState_enter_fc, 0, M12_M12_Firstlady_WaitForNsaGuyState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_IdleState, 0 };
const STATECONTROLLER M12_M12_Firstlady_WalkToInteractionSpotState = { &M12_M12_Firstlady_WalkToInteractionSpotState_run_fc, 0, 0, M12_M12_Firstlady_WaitForNsaGuyState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_IdleState, 0 };
const STATECONTROLLER M12_M12_Firstlady_IdleState = { &M12_M12_Firstlady_IdleState_run_fc, &M12_M12_Firstlady_IdleState_enter_fc, 0, M12_M12_Firstlady_WaitForNsaGuyState_messages, M12_M12_Firstlady_functions, 2, 5, &M12_M12_Firstlady_root, 0 };
const STATECONTROLLER M12_M12_Firstlady_TalkToNsaGuyState = { &M12_M12_Firstlady_TalkToNsaGuyState_run_fc, 0, &M12_M12_Firstlady_TalkToNsaGuyState_destroy_fc, M12_M12_Firstlady_WaitForNsaGuyState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_IdleState, 0 };
const STATECONTROLLER M12_M12_Firstlady_CallForWalkState = { &M12_M12_Firstlady_CallForWalkState_run_fc, 0, 0, M12_M12_Firstlady_WaitForNsaGuyState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_IdleState, 0 };
const STATECONTROLLER M12_M12_Firstlady_NsaGuyVisitState = { &M12_M12_Firstlady_NsaGuyVisitState_run_fc, 0, &M12_M12_Firstlady_NsaGuyVisitState_destroy_fc, M12_M12_Firstlady_WaitForNsaGuyState_messages, M12_M12_Firstlady_functions, 4, 5, &M12_M12_Firstlady_CallNsaGuyState, 0 };
const STATECONTROLLER M12_M12_Firstlady_CallNsaGuyState = { &M12_M12_Firstlady_CallNsaGuyState_run_fc, 0, &M12_M12_Firstlady_CallNsaGuyState_destroy_fc, M12_M12_Firstlady_WaitForNsaGuyState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_IdleState, 0 };
const STATECONTROLLER M12_M12_Firstlady_WalkRouteState = { &M12_M12_Firstlady_WalkRouteState_run_fc, 0, 0, M12_M12_Firstlady_WaitForNsaGuyState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_IdleState, 0 };
const STATECONTROLLER M12_M12_Firstlady_KissState = { &M12_M12_Firstlady_KissState_run_fc, &M12_M12_Firstlady_KissState_enter_fc, &M12_M12_Firstlady_KissState_destroy_fc, M12_M12_Firstlady_KissState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_KissingState, 0 };
const STATECONTROLLER M12_M12_Firstlady_ReturnAfterKissState = { &M12_M12_Firstlady_ReturnAfterKissState_run_fc, 0, 0, M12_M12_Firstlady_KissState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_KissingState, 0 };
const STATECONTROLLER M12_M12_Firstlady_KissingState = { &M12_M12_Firstlady_KissingState_run_fc, 0, 0, M12_M12_Firstlady_KissState_messages, M12_M12_Firstlady_functions, 2, 5, &M12_M12_Firstlady_root, 0 };
const STATECONTROLLER M12_M12_Firstlady_WaitForKissState = { &M12_M12_Firstlady_WaitForKissState_run_fc, &M12_M12_Firstlady_WaitForKissState_enter_fc, 0, M12_M12_Firstlady_WaitForKissState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_KissingState, 0 };
const STATECONTROLLER M12_M12_Firstlady_WalkToKissSpotState = { &M12_M12_Firstlady_WalkToKissSpotState_run_fc, 0, 0, M12_M12_Firstlady_KissState_messages, M12_M12_Firstlady_functions, 3, 5, &M12_M12_Firstlady_KissingState, 0 };
static const SCRIPTIMPORT M12_M12_Firstlady_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M12_M12_Firstlady_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M12_M12_Firstlady = {
    "M12_M12_Firstlady",
    sizeof(M12_M12_Firstlady_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M12_M12_Firstlady_root,
    &__ob_script_Alllevels_Civilian,
    M12_M12_Firstlady_virtual_states,
    M12_M12_Firstlady_ProcessMessage,
    M12_M12_Firstlady_Initialize,
    M12_M12_Firstlady_statics,
    M12_M12_Firstlady_Imports,
    M12_M12_Firstlady_StaticImports,
    M12_M12_Firstlady_UnpackResources,
    M12_M12_Firstlady_UnpackStaticResources,
    M12_M12_Firstlady_properties
};

typedef union {
    LocalVarEntry header;
    Alllevels_Poodle_GetOwner_Frame Alllevels_Poodle_GetOwner;
    M12_SetRequestedTarget_Frame M12_SetRequestedTarget;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Firstlady_root_enter_Children;

f32 M12_M12_Firstlady_root_enter(ScriptState *pSS) {
    Alllevels_Poodle_GetOwner_Frame *next;
    LocalVarEntry *pFrame;
    volatile M12_M12_Firstlady_root_enter_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Firstlady_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Firstlady_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Firstlady_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->justiceScript = 0;
        pScriptVariables->flag290_4 = 0;
        pScriptVariables->flag290_3 = 0;
        pScriptVariables->flag290_6 = 0;
        pScriptVariables->returnInProgress = 0;
        pScriptVariables->impatience = -1;
        pScriptVariables->insideFirstArea = 0;
        pScriptVariables->mrxFound = 0;
        pScriptVariables->enteredSecondArea = 0;
        pScriptVariables->talkTelecomAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/TalkTelecom");
        pScriptVariables->kissingStartAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_Start");
        pScriptVariables->kissingAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing");
        pScriptVariables->kissingStopAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kissing_Stop");
        pScriptVariables->shrugShoulderAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/Shrug_Shoulder");
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        pScriptVariables->justiceScript = SF.FindScriptStateByRef(pScriptVariables->justiceRef, "m12.m12_justice");
        ((volatile M12_SetRequestedTarget_Frame *)pFrame->m_pNextVariables)->target = pSS->m_rThis;
        return __ob_rt_alien_call(pSS, pScriptVariables->justiceScript, pFrame, 3, &M12_SetRequestedTarget_fc);
    case 3:
        return __ob_rt_alien_call(pSS, pScriptVariables->justiceScript, pFrame, 4, &Alllevels_Poodle_GetOwner_fc);
    case 4:
        next = (Alllevels_Poodle_GetOwner_Frame *)pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M12_M12_Firstlady_IdleState;
        vframe->justiceOwner = next->owner;
        vframe->savedOwner = vframe->justiceOwner;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Firstlady_Imports(ScriptState *pSS) {
    M12_M12_Firstlady_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->interactionTarget, sizeof(pScriptVariables->interactionTarget));
    SF.Input(&pScriptVariables->geomRef, sizeof(pScriptVariables->geomRef));
    SF.Input(&pScriptVariables->justiceRef, sizeof(pScriptVariables->justiceRef));
    SF.Input(&pScriptVariables->importedRef2C0, sizeof(pScriptVariables->importedRef2C0));
    SF.Input(&pScriptVariables->nsaGuyRef, sizeof(pScriptVariables->nsaGuyRef));
    SF.Input(&pScriptVariables->conversationPartner, sizeof(pScriptVariables->conversationPartner));
    SF.Input(&pScriptVariables->importedRef2B0, sizeof(pScriptVariables->importedRef2B0));
    SF.Input(&pScriptVariables->interactionTarget2, sizeof(pScriptVariables->interactionTarget2));
    SF.Input(&pScriptVariables->state7NextState, sizeof(pScriptVariables->state7NextState));
    SF.Input(&pScriptVariables->walkPointRef, sizeof(pScriptVariables->walkPointRef));
    SF.Input(&pScriptVariables->waypoints, sizeof(pScriptVariables->waypoints));
    SF.Input(&pScriptVariables->returnWaypoints, sizeof(pScriptVariables->returnWaypoints));
    SF.Input(&pScriptVariables->firstArea, sizeof(pScriptVariables->firstArea));
    SF.Input(&pScriptVariables->secondArea, sizeof(pScriptVariables->secondArea));
    SF.Input(&pScriptVariables->state8Argument, sizeof(pScriptVariables->state8Argument));
}

f32 M12_M12_Firstlady_WaitForNsaGuyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Firstlady_WaitForNsaGuyState_run(ScriptState *pSS) {
    enum { EnteredSecondArea = 1 << 0,
        JusticeIsDead = 1 << 0 };
    typedef struct {
        u8 beforeStatus[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, mask)];
        union {
            u32 mask;
            struct {
                u8 areaFlags;
                s8 impatience;
            } bytes;
        } status;
        u8 beforeInteractionTarget[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, interactionTarget) - SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, justiceRef)];
        REF interactionTarget;
        u8 beforeJusticeScript[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, justiceScript) - SC_MEMBER_END(M12_M12_Firstlady_Variables, interactionTarget)];
        REF justiceScript;
    } FirstLadyVariables;
    typedef char check_first_lady_variables[(sizeof(void *) != 4 ||
                                                sizeof(FirstLadyVariables) == 0x2D4)
            ? 1
            : -1];
    typedef struct {
        LocalVarEntry header;
        u8 flags;
    } JusticeStatusFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 playFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    typedef char check_interaction_frame[(sizeof(void *) != 4 ||
                                             sizeof(InteractionFrame) == 0x34)
            ? 1
            : -1];
    enum { ChildFrameSize = sizeof(InteractionFrame) };
    LocalVarEntry *pFrame;
    M12_M12_Firstlady_WaitForNsaGuyState_run_Frame *frame;
    const volatile M12_M12_Firstlady_WaitForNsaGuyState_run_Frame *vframe;
    LocalVarEntry *allocated;
    LocalVarEntry *child;
    FirstLadyVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Firstlady_WaitForNsaGuyState_run_Frame *)pFrame;
    vframe = (const volatile M12_M12_Firstlady_WaitForNsaGuyState_run_Frame *)pFrame;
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
        return __ob_rt_alien_call(pSS, variables->justiceScript, pFrame, 2, &M12_M12_Justice_IsSelfDead_fc);
    case 2:
        child = pFrame->m_pNextVariables;
        frame->flags =
            (vframe->flags & ~JusticeIsDead) |
            (((const M12_M12_Justice_IsSelfDead_Frame *)child)->result & JusticeIsDead);
        if (vframe->flags & JusticeIsDead) {
            ((ScriptStateChangeArguments *)child)->target = &M12_M12_Firstlady_WalkRouteState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        return __ob_rt_alien_call(pSS, variables->justiceScript, pFrame, 4, &Alllevels_Poodle_GetOwner_fc);
    case 4:
        child = pFrame->m_pNextVariables;
        frame->escortedActor = *(const REF *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)child)->result;
        if ((variables->status.mask & EnteredSecondArea) &&
            vframe->escortedActor == pSS->m_rThis) {
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *vargs = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)child;
                vargs->target = variables->interactionTarget;
                vargs->followUp = NULL;
                vargs->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        ((ScriptStateChangeArguments *)child)->target = &M12_M12_Firstlady_WalkRouteState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5: {
        M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame *intercom;

        frame->interactionResult =
            ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        variables->status.bytes.impatience = 1;
        intercom = (M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame *)pFrame->m_pNextVariables;
        intercom->spokenLine = "/M12/Oneliners/FirstLadyImpatient/M12_FLI_01FirstLady";
        intercom->intercomLine = "/M12/Oneliners/FirstLadyImpatient/M12_FLI_01FirstLady_Intercom";
        __ob_rt_call(pSS, pFrame, 6, &M12_M12_Firstlady_CallNsaGuyOnTelecom_fc);
        return SC_CONTINUE;
    }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Firstlady_CallNsaGuyState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 7:
        goto waitForTimeout;
    case 8:
    default:
waitForTimeout:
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

f32 M12_M12_Firstlady_IdleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Firstlady_Variables *pScriptVariables;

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

void M12_M12_Firstlady_WaitForNsaGuyState_on_m12_talktonsaguy(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Firstlady_TalkToNsaGuyState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Firstlady_WaitForNsaGuyState_on_objectvisible(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF rvisible;
        int data;
        int extradata;
    } ObjectVisibleMessage;
    const M12_M12_Firstlady_Variables *variables = pSS->m_pScriptVariables;
    const ObjectVisibleMessage *visible = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (visible->rvisible == variables->nsaGuyRef) {
        transition->target = &M12_M12_Firstlady_CallForWalkState;
        __ob_rt_call_state(pSS, &transition->header, 5, &__ob_rt_change_state);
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

void M12_M12_Firstlady_WaitForNsaGuyState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_talktonsaguy:
        M12_M12_Firstlady_WaitForNsaGuyState_on_m12_talktonsaguy(pSS, msg, pData);
        return;
    case MSG_objectvisible:
        M12_M12_Firstlady_WaitForNsaGuyState_on_objectvisible(pSS, msg, pData);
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

f32 M12_M12_Firstlady_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Firstlady_WalkRouteState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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

f32 M12_M12_Firstlady_WalkToInteractionSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 playFollowUp : 1;
        u8 : 7;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
        u8 interactionLocals[0x10];
    } InteractionFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Firstlady_Variables *variables = pSS->m_pScriptVariables;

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
            args->target = variables->interactionTarget2;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2: {
        ScriptStateTransitionFrame *transition = (ScriptStateTransitionFrame *)pFrame->m_pNextVariables;
        M12_M12_Firstlady_WalkToInteractionSpotState_run_Frame *current = (M12_M12_Firstlady_WalkToInteractionSpotState_run_Frame *)pFrame;
        current->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)transition)->result;
        transition->target = &M12_M12_Firstlady_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M12_M12_Firstlady_TalkToNsaGuyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_LookAtTarget_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_LookAtTarget_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Firstlady_TalkToNsaGuyState_run_Children;

f32 M12_M12_Firstlady_TalkToNsaGuyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Firstlady_TalkToNsaGuyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Firstlady_TalkToNsaGuyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = pScriptVariables->conversationPartner;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        SF.SendScriptCommand(pScriptVariables->conversationPartner, MSG_m12_talkto1stlady, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 7:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Firstlady_WalkToInteractionSpotState;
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

typedef union {
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_FollowWaypointListOnce_Frame Alllevels_Basefunc_FollowWaypointListOnce;
    Alllevels_Basefunc_PlayScriptUbAnimation_Frame Alllevels_Basefunc_PlayScriptUbAnimation;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Poodle_GetOwner_Frame Alllevels_Poodle_GetOwner;
    M12_M12_Justice_IsSelfDead_Frame M12_M12_Justice_IsSelfDead;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Firstlady_CallForWalkState_run_Children;

f32 M12_M12_Firstlady_CallForWalkState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct FirstLadyVars {
        u8 pad_000[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, idleState)];
        const STATECONTROLLER *returnState;
        uptr pad_02C[3];
        u8 pad_02CTail[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, mask) - SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, alertLevel)];
        ScriptFlagWord ladyFlags;
        u8 pad_294[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, nsaGuyRef) - SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, justiceRef)];
        REF nsaGuyRef;
        u32 pad_2A4;
        u8 pad_2A4Tail[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, walkPointRef) - SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, interactionTarget2)];
        REF walkPointRef;
        u8 pad_2C0[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, justiceScript) - SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, importedRef2C0)];
        u32 poodleSS;
    };
    enum MoveResult { MOVE_RESULT_OK = 0 };
    struct FirstLadyFrame {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15[3];
        s32 speechResult;
        s32 moveResult;
        REF dogOwner;
    };
    struct OwnerArgs {
        LocalVarEntry header;
        REF owner;
    };
    struct BoolResultArgs {
        LocalVarEntry header;
        u8 result;
    };
    struct ApproachArgs {
        LocalVarEntry header;
        s32 result;
        f32 stopDist;
        REF target;
        const FUNCTIONCONTROLLER *followUp;
    };
    struct TurnArgs {
        LocalVarEntry header;
        u8 result;
        u8 options;
        u8 pad_16[2];
        f32 tolerance;
        uptr target;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct PlayUbArgs {
        LocalVarEntry header;
        u8 flags;
        u8 pad_15;
        anim clip;
    };
    struct SpeechArgs {
        LocalVarEntry header;
        s32 result;
        const char *resource;
    };
    struct FollowStateArgs {
        LocalVarEntry header;
        REF target;
        const STATECONTROLLER *nextState;
    };
    struct ChangeStateArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckVars[sizeof(void *) != 4 || sizeof(struct FirstLadyVars) == 0x2D4 ? 1 : -1];
    typedef char CheckFrame[sizeof(void *) != 4 || sizeof(struct FirstLadyFrame) == 0x24 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct FirstLadyVars *vars = (struct FirstLadyVars *)pSS->m_pScriptVariables;
    struct FirstLadyFrame *frame = (struct FirstLadyFrame *)pFrame;
    volatile struct FirstLadyFrame *vframe = (volatile struct FirstLadyFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextVars = SF.Alloc(sizeof(M12_M12_Firstlady_CallForWalkState_run_Children));
        pFrame->m_pNextVariables = nextVars;
        if (nextVars == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Firstlady_CallForWalkState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        return __ob_rt_alien_call(pSS, vars->poodleSS, pFrame, 2, &Alllevels_Poodle_GetOwner_fc);
    case 2:
        frame->dogOwner = ((struct OwnerArgs *)pFrame->m_pNextVariables)->owner;
        return __ob_rt_alien_call(pSS, vars->poodleSS, pFrame, 3, &M12_M12_Justice_IsSelfDead_fc);
    case 3: {
        volatile struct BoolResultArgs *prev = (volatile struct BoolResultArgs *)pFrame->m_pNextVariables;
        ((volatile FlagBits8 *)&frame->flags)->b0 = ((Alllevels_Basefunc_FollowObjectWalking_Frame *)prev)->result;
        if (vframe->dogOwner == pSS->m_rThis && !((volatile FlagBits8 *)&frame->flags)->b0) {
            volatile struct ApproachArgs *app = (volatile struct ApproachArgs *)prev;
            app->target = vars->nsaGuyRef;
            app->stopDist = -300.0f;
            vars->returnState = pSS->m_pStateController;
            app->followUp = NULL;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        }
        ((struct ChangeStateArgs *)prev)->state = &M12_M12_Firstlady_WalkRouteState;
        __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
        return SC_CONTINUE;
    }
    case 4:
        vframe->moveResult = ((volatile struct ApproachArgs *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(vars->nsaGuyRef, MSG_m12_firstladyfoundmrx, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5: {
        volatile struct TurnArgs *turn = (volatile struct TurnArgs *)pFrame->m_pNextVariables;
        turn->target = vars->nsaGuyRef;
        ((volatile FlagBits8 *)&turn->options)->b0 = 1;
        ((volatile struct TurnArgs *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile struct PlayAnimArgs *animArgs;
        ((volatile FlagBits8 *)&frame->flags)->b1 = ((FlagBits8 *)&((struct TurnArgs *)pFrame->m_pNextVariables)->result)->b0;
        animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7:
    case 8:
    case 9:
    case 11:
        if (!vars->ladyFlags.bits.b2) {
            if (__ob_rt_check_timeout(pSS, 10)) {
                return 0.0f;
            }
        case 10:
            pFrame->m_lFunctionIndex = 11;
            return 0.1f;
        }
    case 12: {
        volatile struct PlayUbArgs *ub = (volatile struct PlayUbArgs *)pFrame->m_pNextVariables;
        ub->clip = Alllevels_Human_savedAnim_Talk_Listen_Talk_01;
        ((volatile FlagBits8 *)&ub->flags)->b0 = 0;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayScriptUbAnimation_fc);
        return SC_CONTINUE;
    }
    case 13:
        ((volatile struct SpeechArgs *)pFrame->m_pNextVariables)->resource = "/M12/Dialogue/FirstLadyCallXForWalk/M12_FLCXFW_01FirstLady";
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 14: {
        volatile struct FollowStateArgs *fs;
        vframe->speechResult = ((struct SpeechArgs *)pFrame->m_pNextVariables)->result;
        fs = (volatile struct FollowStateArgs *)pFrame->m_pNextVariables;
        fs->target = vars->walkPointRef;
        fs->nextState = &M12_M12_Firstlady_TalkToNsaGuyState;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
        return SC_CONTINUE;
    }
    case 15:
        goto restart_15;
    case 16:
restart_15:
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

f32 M12_M12_Firstlady_CallNsaGuyState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Makeactorinvisible(pSS->m_rThis, pScriptVariables->nsaGuyRef);
    }
    return __ob_rt_return(pSS);
}

f32 M12_M12_Firstlady_NsaGuyVisitState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Makeactorinvisible(pSS->m_rThis, pScriptVariables->nsaGuyRef);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame Alllevels_Basefunc_PlayScriptUbAnimationAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M12_M12_Justice_IsSelfDead_Frame M12_M12_Justice_IsSelfDead;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Firstlady_NsaGuyVisitState_run_Children;

f32 M12_M12_Firstlady_NsaGuyVisitState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M12_M12_Firstlady_NsaGuyVisitState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Firstlady_NsaGuyVisitState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Firstlady_NsaGuyVisitState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Firstlady_NsaGuyVisitState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        return __ob_rt_alien_call(pSS, pScriptVariables->justiceScript, pFrame, 2U, &M12_M12_Justice_IsSelfDead_fc);
    case 2:
        next = pFrame->m_pNextVariables;
        vframe->justiceDead = (vframe->justiceDead & 0xFE) | (((M12_M12_Justice_IsSelfDead_Frame *)next)->result & 1);
        if (vframe->justiceDead & 1) {
            ((ScriptStateChangeArguments *)next)->target = &M12_M12_Firstlady_WalkRouteState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        pScriptVariables->idleState = (const STATECONTROLLER *)pSS->m_pStateController;
        ScriptImports.Zhm3Actor__Makeactorvisible(pSS->m_rThis, pScriptVariables->nsaGuyRef);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)pScriptVariables->state7NextState;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        vframe->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
            args->rightHand = 0;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc);
        return SC_CONTINUE;
    case 5:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Firstlady_IdleState;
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

f32 M12_M12_Firstlady_CallNsaGuyState_run(ScriptState *pSS) {
    enum { JusticeIsDead = 1 << 0 };
    typedef struct {
        LocalVarEntry header;
        u8 flags;
    } JusticeStatusFrame;
    typedef struct {
        LocalVarEntry header;
        sptr delaySeconds;
    } IdleArguments;
    typedef struct {
        LocalVarEntry header;
        const char *spokenLine;
        const char *intercomLine;
    } IntercomArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Firstlady_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        return __ob_rt_alien_call(pSS, variables->justiceScript, pFrame, 2U, &M12_M12_Justice_IsSelfDead_fc);
    case 2: {
        ScriptStateTransitionFrame *transition = (ScriptStateTransitionFrame *)pFrame->m_pNextVariables;
        JusticeStatusFrame *status = (JusticeStatusFrame *)pFrame;
        status->flags = (status->flags & ~JusticeIsDead) |
            (((const M12_M12_Justice_IsSelfDead_Frame *)transition)->result & JusticeIsDead);
        if (((const volatile JusticeStatusFrame *)status)->flags & JusticeIsDead) {
            transition->target = &M12_M12_Firstlady_WalkRouteState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 3:
        variables->idleState = pSS->m_pStateController;
        ScriptImports.Zhm3Actor__Makeactorvisible(pSS->m_rThis, variables->nsaGuyRef);
        ((IdleArguments *)pFrame->m_pNextVariables)->delaySeconds = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4: {
        IntercomArguments *args = (IntercomArguments *)pFrame->m_pNextVariables;
        args->spokenLine = "/M12/Oneliners/FirstLadyImpatient/M12_FLI_02FirstLady";
        args->intercomLine = "/M12/Oneliners/FirstLadyImpatient/M12_FLI_02FirstLady_Intercom";
    }
        __ob_rt_call(pSS, pFrame, 5, &M12_M12_Firstlady_CallNsaGuyOnTelecom_fc);
        return SC_CONTINUE;
    case 5:
        ((IdleArguments *)pFrame->m_pNextVariables)->delaySeconds = 0;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6: {
        IntercomArguments *args = (IntercomArguments *)pFrame->m_pNextVariables;
        args->spokenLine = "/M12/Oneliners/FirstLadyImpatient/M12_FLI_03FirstLady";
        args->intercomLine = "/M12/Oneliners/FirstLadyImpatient/M12_FLI_03FirstLady_Intercom";
    }
        __ob_rt_call(pSS, pFrame, 7, &M12_M12_Firstlady_CallNsaGuyOnTelecom_fc);
        return SC_CONTINUE;
    case 7:
        ((IdleArguments *)pFrame->m_pNextVariables)->delaySeconds = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M12_M12_Firstlady_NsaGuyVisitState;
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

f32 M12_M12_Firstlady_WalkRouteState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Firstlady_Variables *pScriptVariables;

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
            args->waypoints = pScriptVariables->state8Argument;
            args->nextState = &M12_M12_Firstlady_WaitForNsaGuyState;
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

f32 M12_M12_Firstlady_KissState_enter(ScriptState *pSS) {
    enum AlertLevel { ALERT_RELAXED = 0 };
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeAlertLevel[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, perception.level) - SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, approachSource)];
        enum AlertLevel alertLevel;
        u8 beforeConversationPartner[SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, conversationPartner) - SC_MEMBER_OFFSET(M12_M12_Firstlady_Variables, perception.dress)];
        REF conversationPartner;
    } FirstLadyVariables;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    FirstLadyVariables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *child;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(LookAtArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(LookAtArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        variables->alertLevel = ALERT_RELAXED;
        REF partner = variables->conversationPartner;
        LookAtArguments *arguments = (LookAtArguments *)pFrame->m_pNextVariables;
        arguments->target = partner;
        variables->returnState = &M12_M12_Firstlady_ReturnAfterKissState;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    }
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M12_LookAtTarget_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    LocalVarEntry header;
} M12_M12_Firstlady_KissState_destroy_Children;

f32 M12_M12_Firstlady_KissState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Firstlady_KissState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Firstlady_KissState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M12_LookAtTarget_Frame *)pFrame->m_pNextVariables)->refObject = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Firstlady_UnlockMovementUsingReservations_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartEventCamera_Frame Alllevels_Basefunc_StartEventCamera;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M12_M12_Firstlady_KissState_run_Children;

f32 M12_M12_Firstlady_KissState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M12_M12_Firstlady_KissState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    u16 animationClip;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M12_M12_Firstlady_KissState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Firstlady_KissState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Firstlady_KissState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->flags & 0x8000) && !(pScriptVariables->mask & 0x40)) {
            ScriptImports.Hm3Gui__Displaypipinfo("/M12/Info/PIP_FirstLadyKiss");
            next = pFrame->m_pNextVariables;
            {
                volatile Alllevels_Basefunc_StartEventCamera_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)next;
                vargs->subject = pSS->m_rThis;
                vargs->type = eEventCameraType_SideView;
                vargs->priority = 1;
                vargs->duration = 10.0f;
            }
            ((volatile Alllevels_Basefunc_StartEventCamera_TargetWord *)next)->target = 0;
            __ob_rt_call_any(pSS, pFrame, 2, &Alllevels_Basefunc_StartEventCamera_fc);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->flag290_6 = 1;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = pScriptVariables->kissingStartAnim;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        vframe->index = 0;
    case 4:
    case 7:
loop_check:
        if ((s8)vframe->index >= 4) {
            animationClip = pScriptVariables->kissingStopAnim;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = animationClip;
                args->playbackMode = ANIMCON_StopMatching;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        animationClip = pScriptVariables->kissingAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
        vframe->index = vframe->index + 1;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto loop_check;
    case 8:
        animationClip = pScriptVariables->kissingStopAnim;
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = animationClip;
            args->playbackMode = ANIMCON_StopMatching;
        }
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 10:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Firstlady_ReturnAfterKissState;
        __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 11:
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

void M12_M12_Firstlady_KissState_on_m12_letsgoback(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (!(pScriptVariables->mask & 0x20)) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Firstlady_ReturnAfterKissState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M12_M12_Firstlady_KissState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_letsgoback:
        M12_M12_Firstlady_KissState_on_m12_letsgoback(pSS, msg, pData);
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

f32 M12_M12_Firstlady_KissingState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M12_M12_Firstlady_WalkToKissSpotState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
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

f32 M12_M12_Firstlady_ReturnAfterKissState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF waypoints;
        const STATECONTROLLER *nextState;
        REF pathFollower;
    } FollowWaypointsFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Firstlady_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(FollowWaypointsFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(FollowWaypointsFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        const STATECONTROLLER *currentState = pSS->m_pStateController;
        variables->returnInProgress = 1;
        variables->idleState = currentState;
        SF.SendScriptCommand(variables->conversationPartner, MSG_m12_letsgoback, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    }
    case 2: {
        volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *args = (volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
        args->waypoints = variables->returnWaypoints;
        args->nextState = &M12_M12_Firstlady_IdleState;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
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

f32 M12_M12_Firstlady_WaitForKissState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Firstlady_Variables *pScriptVariables;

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
        pScriptVariables->perception.level = eInterestlevel_Neutral;
        pScriptVariables->returnInProgress = 0;
        pScriptVariables->idleState = &M12_M12_Firstlady_ReturnAfterKissState;
        __ob_rt_call(pSS, pFrame, 2, &M12_M12_Firstlady_LockMovementIgnoringReservations_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M12_M12_Firstlady_WaitForKissState_on_m12_kiss(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Firstlady_KissState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Firstlady_WaitForKissState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m12_kiss:
        M12_M12_Firstlady_WaitForKissState_on_m12_kiss(pSS, msg, pData);
        return;
    }
    M12_M12_Firstlady_KissState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_FollowWaypointListOnce_Frame Alllevels_Basefunc_FollowWaypointListOnce;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    LocalVarEntry header;
} M12_M12_Firstlady_WaitForKissState_run_Children;

f32 M12_M12_Firstlady_WaitForKissState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *calleeController;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Firstlady_WaitForKissState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Firstlady_WaitForKissState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->conversationPartner, MSG_m12_readyforkiss, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        calleeController = &M12_M12_Firstlady_UnlockMovementUsingReservations_fc;
        pSS->m_Flags |= SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 6, calleeController);
        return SC_CONTINUE;
    case 6: {
        volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *args = (volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
        args->waypoints = pScriptVariables->returnWaypoints;
        args->nextState = &M12_M12_Firstlady_IdleState;
    }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_FollowWaypointListOnce_fc);
        return SC_CONTINUE;
    case 7:
        pSS->m_Flags &= ~SC_KEEP_RUNNING;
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

f32 M12_M12_Firstlady_WalkToKissSpotState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF waypoints;
        const STATECONTROLLER *nextState;
        REF pathFollower;
    } FollowWaypointsFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M12_M12_Firstlady_Variables *variables = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(FollowWaypointsFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(FollowWaypointsFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->idleState = pSS->m_pStateController;
        {
            volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *args = (volatile Alllevels_Basefunc_FollowWaypointListOnce_Frame *)pFrame->m_pNextVariables;
            args->waypoints = variables->waypoints;
            args->nextState = &M12_M12_Firstlady_WaitForKissState;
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

f32 M12_M12_Firstlady_LockMovementIgnoringReservations(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Ignorereservations(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 2.0f);
        ScriptImports.Zactor__Lockmovement(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

void M12_M12_Firstlady_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        REF area;
    } CheckInsideMessage;
    M12_M12_Firstlady_Variables *variables = pSS->m_pScriptVariables;
    const CheckInsideMessage *entered = pData;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));

    if (transition == NULL) {
        ZDebugBreak();
    }
    if (variables->perception.level == eInterestlevel_Neutral) {
        if (entered->area == variables->firstArea) {
            variables->insideFirstArea = 1;
            transition->target = &M12_M12_Firstlady_CallForWalkState;
            __ob_rt_call_state(pSS, &transition->header, 7, &__ob_rt_change_state);
        } else if (entered->area == variables->secondArea) {
            variables->enteredSecondArea = 1;
            transition->target = &M12_M12_Firstlady_WaitForNsaGuyState;
            __ob_rt_call_state(pSS, &transition->header, 8, &__ob_rt_change_state);
        }
    }
    SF.Free(transition);
}

void M12_M12_Firstlady_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_checkinsideleave_Payload *payload = pData;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    if (payload->area == pScriptVariables->firstArea) {
        pScriptVariables->insideFirstArea = 0;
    }
}

void M12_M12_Firstlady_on_m12_firstladyfoundmrx(ScriptState *pSS, ZMSG msg, void *pData) {
    M12_M12_Firstlady_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->mrxFound = 1;
}

void M12_M12_Firstlady_on_m12_letsgokissing(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M12_M12_Firstlady_KissingState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M12_M12_Firstlady_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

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

void M12_M12_Firstlady_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideleave:
        M12_M12_Firstlady_on_checkinsideleave(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M12_M12_Firstlady_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m12_letsgokissing:
        M12_M12_Firstlady_on_m12_letsgokissing(pSS, msg, pData);
        return;
    case MSG_m12_firstladyfoundmrx:
        M12_M12_Firstlady_on_m12_firstladyfoundmrx(pSS, msg, pData);
        return;
    case MSG_perception:
        M12_M12_Firstlady_on_perception(pSS, msg, pData);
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

f32 M12_M12_Firstlady_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M12_M12_Firstlady_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M12_M12_Firstlady_root_enter_fc);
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

void M12_M12_Firstlady_StaticImports(ScriptState *pSS) {
}

void M12_M12_Firstlady_Initialize(void) {
}

void M12_M12_Firstlady_UnpackResources(ScriptState *pSS) {
}

void M12_M12_Firstlady_UnpackStaticResources(ScriptState *pSS) {
}

f32 M12_M12_Firstlady_UnlockMovementUsingReservations(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Usereservations(pSS->m_rThis);
        ScriptImports.Zactor__Unlockmovement(pSS->m_rThis);
        ScriptImports.Zactor__Setmovepoolweight(pSS->m_rThis, 1.0f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame Alllevels_Basefunc_PlayIdleAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
} M12_M12_Firstlady_CallNsaGuyOnTelecom_Children;

f32 M12_M12_Firstlady_CallNsaGuyOnTelecom(ScriptState *pSS) {
    Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame *frame;
    const volatile M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame *vframe;
    LocalVarEntry *child;
    M12_M12_Firstlady_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame *)pFrame;
    vframe = (const volatile M12_M12_Firstlady_CallNsaGuyOnTelecom_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M12_M12_Firstlady_CallNsaGuyOnTelecom_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M12_M12_Firstlady_CallNsaGuyOnTelecom_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->nsaGuyRef, MSG_m12_intercom, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        next = (Alllevels_Basefunc_PlayIdleAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->playbackMode = ANIMCON_StopMatching;
        next->clip = pScriptVariables->talkTelecomAnim;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayIdleAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        ScriptImports.Audio__Playsound3D(ScriptImports.Zhm3Actor__Getlocalesoundresource(pSS->m_rThis, frame->intercomLine), pScriptVariables->geomRef);
        *(uptr *)&((Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->line = (sptr)vframe->spokenLine;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 4:
        frame->speechResult = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
