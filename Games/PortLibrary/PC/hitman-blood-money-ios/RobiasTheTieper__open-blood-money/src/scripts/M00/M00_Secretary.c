#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M00_SECRETARY_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    s32 unknown290; \
    s32 unknown294; \
    REF importedRef298; \
    REF coffeePoint; \
    REF dialogueSpotWaypoint; \
    REF desk; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followUpState; \
    REF cupItem; \
    REF cupSpawnPoint; \
    REF notifyScript;

typedef struct {
    M00_SECRETARY_VARIABLES
} M00_Secretary_Variables;
typedef char check_m00_secretary_variables[(sizeof(void *) != 4 || sizeof(M00_Secretary_Variables) == 0x2b8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    f32 rawHeight;
    f32 clampedHeight;
    u8 unknown28[4];
    f32 y;
    u8 unknown30[8];
    f32 y2;
    u8 unknown3C[4];
} M00_Secretary_DropItemAtPoint_Frame;
typedef char check_m00_secretary_dropitematpoint_frame[(sizeof(void *) != 4 || sizeof(M00_Secretary_DropItemAtPoint_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    union {
        u32 extraFlags;
        struct {
            u8 pickedUpAfterApproach : 1;
            u8 pickedUpNearby : 1;
            u8 flag1C_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distancetoobject;
    REF owner;
    u8 unknown28[4];
} M00_Secretary_PickUpItemNearby_Frame;
typedef char check_m00_secretary_pickupitemnearby_frame[(sizeof(void *) != 4 || sizeof(M00_Secretary_PickUpItemNearby_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runToWaypointResult;
} M00_Secretary_RunToWaypointState_run_Frame;
typedef char check_m00_secretary_runtowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Secretary_RunToWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
    REF copyDst;
} M00_Secretary_CupRoutineState_run_Frame;
typedef char check_m00_secretary_cuproutinestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Secretary_CupRoutineState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    s32 moveResult;
} M00_Secretary_SitAtDeskState_run_Frame;
typedef char check_m00_secretary_sitatdeskstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Secretary_SitAtDeskState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M00_Secretary_SpeakAndReturnState_run_Frame;
typedef char check_m00_secretary_speakandreturnstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Secretary_SpeakAndReturnState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M00_Secretary_WalkToDialogueSpotState_run_Frame;
typedef char check_m00_secretary_walktodialoguespotstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Secretary_WalkToDialogueSpotState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} M00_Secretary_WalkAndNotifyState_run_Frame;
typedef char check_m00_secretary_walkandnotifystate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Secretary_WalkAndNotifyState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToWaypoint_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_ConsumeItem_fc;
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
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern anim Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;

const FUNCTIONCONTROLLER M00_Secretary_PickUpItemNearby_fc;
const FUNCTIONCONTROLLER M00_Secretary_DropItemAtPoint_fc;
const FUNCTIONCONTROLLER M00_Secretary_RunToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M00_Secretary_RunToWaypointState_run_fc;
const STATECONTROLLER M00_Secretary_RunToWaypointState;
const FUNCTIONCONTROLLER M00_Secretary_CupRoutineState_enter_fc;
const FUNCTIONCONTROLLER M00_Secretary_CupRoutineState_destroy_fc;
const FUNCTIONCONTROLLER M00_Secretary_CupRoutineState_run_fc;
const STATECONTROLLER M00_Secretary_CupRoutineState;
const FUNCTIONCONTROLLER M00_Secretary_root_enter_fc;
const FUNCTIONCONTROLLER M00_Secretary_SitAtDeskState_enter_fc;
const FUNCTIONCONTROLLER M00_Secretary_SitAtDeskState_run_fc;
const STATECONTROLLER M00_Secretary_SitAtDeskState;
const FUNCTIONCONTROLLER M00_Secretary_SpeakAndReturnState_run_fc;
const STATECONTROLLER M00_Secretary_SpeakAndReturnState;
const FUNCTIONCONTROLLER M00_Secretary_StandRelaxedState_enter_fc;
const FUNCTIONCONTROLLER M00_Secretary_StandRelaxedState_destroy_fc;
const FUNCTIONCONTROLLER M00_Secretary_StandRelaxedState_run_fc;
const STATECONTROLLER M00_Secretary_StandRelaxedState;
const FUNCTIONCONTROLLER M00_Secretary_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M00_Secretary_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M00_Secretary_root_run_fc;
const STATECONTROLLER M00_Secretary_root;
const FUNCTIONCONTROLLER M00_Secretary_WalkToDialogueSpotState_enter_fc;
const FUNCTIONCONTROLLER M00_Secretary_WalkToDialogueSpotState_run_fc;
const STATECONTROLLER M00_Secretary_WalkToDialogueSpotState;
const FUNCTIONCONTROLLER M00_Secretary_WalkAndNotifyState_enter_fc;
const FUNCTIONCONTROLLER M00_Secretary_WalkAndNotifyState_run_fc;
const STATECONTROLLER M00_Secretary_WalkAndNotifyState;
f32 M00_Secretary_PickUpItemNearby(ScriptState *pSS);
f32 M00_Secretary_DropItemAtPoint(ScriptState *pSS);
f32 M00_Secretary_RunToWaypointState_enter(ScriptState *pSS);
f32 M00_Secretary_RunToWaypointState_run(ScriptState *pSS);
f32 M00_Secretary_CupRoutineState_enter(ScriptState *pSS);
f32 M00_Secretary_CupRoutineState_destroy(ScriptState *pSS);
f32 M00_Secretary_CupRoutineState_run(ScriptState *pSS);
f32 M00_Secretary_root_enter(ScriptState *pSS);
f32 M00_Secretary_SitAtDeskState_enter(ScriptState *pSS);
f32 M00_Secretary_SitAtDeskState_run(ScriptState *pSS);
void M00_Secretary_SpeakAndReturnState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Secretary_SpeakAndReturnState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Secretary_SpeakAndReturnState_run(ScriptState *pSS);
void M00_Secretary_Imports(ScriptState *pSS);
f32 M00_Secretary_StandRelaxedState_enter(ScriptState *pSS);
f32 M00_Secretary_StandRelaxedState_destroy(ScriptState *pSS);
f32 M00_Secretary_StandRelaxedState_run(ScriptState *pSS);
void M00_Secretary_on_m00_callsecretary(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Secretary_on_m00_startdialog(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Secretary_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Secretary_OnFleeStarted(ScriptState *pSS);
f32 M00_Secretary_ReactToThreateningPerception(ScriptState *pSS);
void M00_Secretary_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Secretary_root_run(ScriptState *pSS);
void M00_Secretary_StaticImports(ScriptState *pSS);
void M00_Secretary_Initialize(void);
f32 M00_Secretary_WalkToDialogueSpotState_enter(ScriptState *pSS);
f32 M00_Secretary_WalkToDialogueSpotState_run(ScriptState *pSS);
f32 M00_Secretary_WalkAndNotifyState_enter(ScriptState *pSS);
f32 M00_Secretary_WalkAndNotifyState_run(ScriptState *pSS);
void M00_Secretary_UnpackResources(ScriptState *pSS);
void M00_Secretary_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_Secretary_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M00_Secretary_ReactToThreateningPerception_fc,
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
    &M00_Secretary_OnFleeStarted_fc,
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
static const STATECONTROLLER *const M00_Secretary_virtual_states[] = {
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
    &M00_Secretary_CupRoutineState,
    &M00_Secretary_SpeakAndReturnState,
    &M00_Secretary_WalkAndNotifyState,
};
const FUNCTIONCONTROLLER M00_Secretary_PickUpItemNearby_fc = { M00_Secretary_PickUpItemNearby, sizeof(M00_Secretary_PickUpItemNearby_Frame), SC_LOCALS_SIZE(M00_Secretary_PickUpItemNearby_Frame, extraFlags), 0 };
const FUNCTIONCONTROLLER M00_Secretary_DropItemAtPoint_fc = { M00_Secretary_DropItemAtPoint, sizeof(M00_Secretary_DropItemAtPoint_Frame), SC_LOCALS_SIZE(M00_Secretary_DropItemAtPoint_Frame, rawHeight), 0 };
const FUNCTIONCONTROLLER M00_Secretary_RunToWaypointState_enter_fc = { M00_Secretary_RunToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_RunToWaypointState_run_fc = { M00_Secretary_RunToWaypointState_run, sizeof(M00_Secretary_RunToWaypointState_run_Frame), SC_LOCALS_SIZE(M00_Secretary_RunToWaypointState_run_Frame, runToWaypointResult), 0 };
const FUNCTIONCONTROLLER M00_Secretary_CupRoutineState_enter_fc = { M00_Secretary_CupRoutineState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_CupRoutineState_destroy_fc = { M00_Secretary_CupRoutineState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_CupRoutineState_run_fc = { M00_Secretary_CupRoutineState_run, sizeof(M00_Secretary_CupRoutineState_run_Frame), SC_LOCALS_SIZE(M00_Secretary_CupRoutineState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M00_Secretary_root_enter_fc = { M00_Secretary_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_SitAtDeskState_enter_fc = { M00_Secretary_SitAtDeskState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_SitAtDeskState_run_fc = { M00_Secretary_SitAtDeskState_run, sizeof(M00_Secretary_SitAtDeskState_run_Frame), SC_LOCALS_SIZE(M00_Secretary_SitAtDeskState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M00_Secretary_SpeakAndReturnState_run_fc = { M00_Secretary_SpeakAndReturnState_run, sizeof(M00_Secretary_SpeakAndReturnState_run_Frame), SC_LOCALS_SIZE(M00_Secretary_SpeakAndReturnState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M00_Secretary_StandRelaxedState_enter_fc = { M00_Secretary_StandRelaxedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_StandRelaxedState_destroy_fc = { M00_Secretary_StandRelaxedState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_StandRelaxedState_run_fc = { M00_Secretary_StandRelaxedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_OnFleeStarted_fc = { M00_Secretary_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_ReactToThreateningPerception_fc = { M00_Secretary_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_root_run_fc = { M00_Secretary_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_WalkToDialogueSpotState_enter_fc = { M00_Secretary_WalkToDialogueSpotState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_WalkToDialogueSpotState_run_fc = { M00_Secretary_WalkToDialogueSpotState_run, sizeof(M00_Secretary_WalkToDialogueSpotState_run_Frame), SC_LOCALS_SIZE(M00_Secretary_WalkToDialogueSpotState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M00_Secretary_WalkAndNotifyState_enter_fc = { M00_Secretary_WalkAndNotifyState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Secretary_WalkAndNotifyState_run_fc = { M00_Secretary_WalkAndNotifyState_run, sizeof(M00_Secretary_WalkAndNotifyState_run_Frame), SC_LOCALS_SIZE(M00_Secretary_WalkAndNotifyState_run_Frame, moveResult), 0 };
const STATECONTROLLER M00_Secretary_root = { &M00_Secretary_root_run_fc, &M00_Secretary_root_enter_fc, 0, 0, M00_Secretary_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M00_Secretary_RunToWaypointState = { &M00_Secretary_RunToWaypointState_run_fc, &M00_Secretary_RunToWaypointState_enter_fc, 0, 0, M00_Secretary_functions, 2, 5, &M00_Secretary_root, 0 };
const STATECONTROLLER M00_Secretary_CupRoutineState = { &M00_Secretary_CupRoutineState_run_fc, &M00_Secretary_CupRoutineState_enter_fc, &M00_Secretary_CupRoutineState_destroy_fc, 0, M00_Secretary_functions, 2, 5, &M00_Secretary_root, 0 };
const STATECONTROLLER M00_Secretary_SitAtDeskState = { &M00_Secretary_SitAtDeskState_run_fc, &M00_Secretary_SitAtDeskState_enter_fc, 0, 0, M00_Secretary_functions, 2, 5, &M00_Secretary_root, 0 };
const STATECONTROLLER M00_Secretary_SpeakAndReturnState = { &M00_Secretary_SpeakAndReturnState_run_fc, 0, 0, M00_Secretary_SpeakAndReturnState_messages, M00_Secretary_functions, 2, 5, &M00_Secretary_root, 0 };
const STATECONTROLLER M00_Secretary_StandRelaxedState = { &M00_Secretary_StandRelaxedState_run_fc, &M00_Secretary_StandRelaxedState_enter_fc, &M00_Secretary_StandRelaxedState_destroy_fc, 0, M00_Secretary_functions, 2, 5, &M00_Secretary_root, 0 };
const STATECONTROLLER M00_Secretary_WalkToDialogueSpotState = { &M00_Secretary_WalkToDialogueSpotState_run_fc, &M00_Secretary_WalkToDialogueSpotState_enter_fc, 0, 0, M00_Secretary_functions, 2, 5, &M00_Secretary_root, 0 };
const STATECONTROLLER M00_Secretary_WalkAndNotifyState = { &M00_Secretary_WalkAndNotifyState_run_fc, &M00_Secretary_WalkAndNotifyState_enter_fc, 0, 0, M00_Secretary_functions, 2, 5, &M00_Secretary_root, 0 };
static const SCRIPTIMPORT M00_Secretary_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_Secretary_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_Secretary = {
    "M00_Secretary",
    sizeof(M00_Secretary_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M00_Secretary_root,
    &__ob_script_Alllevels_Civilian,
    M00_Secretary_virtual_states,
    M00_Secretary_ProcessMessage,
    M00_Secretary_Initialize,
    M00_Secretary_statics,
    M00_Secretary_Imports,
    M00_Secretary_StaticImports,
    M00_Secretary_UnpackResources,
    M00_Secretary_UnpackStaticResources,
    M00_Secretary_properties
};

f32 M00_Secretary_PickUpItemNearby(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s8 pickedUp;
    } PickupResult;
    typedef struct {
        LocalVarEntry header;
        s8 pickedUp;
        REF item;
        struct {
            u8 pickedUpAfterApproach : 1;
            u8 pickedUpNearby : 1;
            u8 turned : 1;
            u8 : 5;
        } flags;
        f32 distance;
        REF owner;
        ScriptArgumentWord walkResult;
    } PickupSearchFrame;
    typedef struct {
        LocalVarEntry header;
        u8 turned : 1;
        u8 : 7;
        volatile u8 quick : 1;
        u8 : 7;
        f32 tolerance;
        uptr item;
    } TurnFrame;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 faceItem : 1;
        u8 : 7;
        uptr item;
        const FUNCTIONCONTROLLER *followUp;
    } WalkFrame;
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PickupSearchFrame *frame = (PickupSearchFrame *)pFrame;
    volatile PickupSearchFrame *saved = frame;
    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *lookAroundPlayback;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(Alllevels_Human_PickUpItemWithLeftHand_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PickUpItemWithLeftHand_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!saved->item) {
            goto lookAround;
        }
        frame->owner = ScriptImports.Item__Getowner(saved->item);
        frame->distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, saved->item);
        if (!saved->owner && saved->distance < 100.0f) {
            ((volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables)->item = saved->item;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PickUpItemWithLeftHand_fc);
            return SC_CONTINUE;
        }
        if (!saved->owner && saved->distance < 500.0f) {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *look = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            look->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
            look->playbackMode = PlayOnce;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        }
        goto lookAround;
lookAround:
        lookAroundPlayback = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        lookAroundPlayback->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        lookAroundPlayback->playbackMode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 2:
        saved->flags.pickedUpNearby = ((const PickupResult *)pFrame->m_pNextVariables)->pickedUp;
        frame->pickedUp = saved->flags.pickedUpNearby;
        break;
    case 3: {
        volatile TurnFrame *turn = (volatile TurnFrame *)pFrame->m_pNextVariables;
        turn->item = saved->item;
        turn->quick = 0;
        ((volatile TurnFrame *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 4:
        saved->flags.turned = ((const TurnFrame *)pFrame->m_pNextVariables)->turned;
    case 5:
    case 6:
checkDistance:
        if (!saved->owner && !(saved->distance <= 110.0f)) {
            if (__ob_rt_check_timeout(pSS, 7)) {
                return 0.0f;
            }
        case 7: {
            ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -50.0f);
            volatile WalkFrame *walk = (volatile WalkFrame *)pFrame->m_pNextVariables;
            walk->item = saved->item;
            walk->followUp = NULL;
            walk->faceItem = 0;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
        } else {
        case 9:
            if (saved->owner) {
                goto lookAround;
            } else {
                volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *pickup = (volatile Alllevels_Human_PickUpItemWithLeftHand_Frame *)pFrame->m_pNextVariables;
                pickup->item = frame->item;
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PickUpItemWithLeftHand_fc);
                return SC_CONTINUE;
            }
        }
    case 8:
        saved->walkResult = ((const WalkFrame *)pFrame->m_pNextVariables)->result;
        frame->owner = ScriptImports.Item__Getowner(saved->item);
        frame->distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, saved->item);
        goto checkDistance;
    case 10:
        saved->flags.pickedUpAfterApproach = ((const PickupResult *)pFrame->m_pNextVariables)->pickedUp;
        frame->pickedUp = saved->flags.pickedUpAfterApproach;
        break;
    case 11: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *shrug = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        shrug->clip = Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
        shrug->playbackMode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 12:
        frame->pickedUp = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_DropItemAtPoint(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15[3];
        REF item;
        REF dropPoint;
        u8 pad20[0x0c];
    } DropTargetArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15[3];
        REF item;
        REF dropPoint;
        f32 rawHeight;
        f32 clampedHeight;
        v3 actorPos;
        v3 dropPos;
    } DropHeightFrame;
    typedef char check_sec_drop_layout[(sizeof(void *) != 4 || (sizeof(DropTargetArguments) == 0x2c && sizeof(DropHeightFrame) == 0x40)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DropHeightFrame *frame = (DropHeightFrame *)pFrame;
    volatile DropHeightFrame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(DropTargetArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(DropTargetArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ScriptImports.Scene__Getobjectposition(&frame->actorPos, pSS->m_rThis);
        ScriptImports.Scene__Getobjectposition(&frame->dropPos, saved->dropPoint);
        frame->rawHeight = saved->dropPos.y - saved->actorPos.y;
        if (150.0f < saved->rawHeight) {
            frame->rawHeight = 150.0f;
        }
        frame->clampedHeight = saved->rawHeight;
        if (saved->clampedHeight < 88.0f) {
            if (saved->clampedHeight < 40.0f) {
                volatile DropTargetArguments *args = (volatile DropTargetArguments *)pFrame->m_pNextVariables;
                args->item = saved->item;
                args->dropPoint = saved->dropPoint;
                args->flags.b0 = saved->flags.b0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_fc);
                return SC_CONTINUE;
            } else {
                volatile DropTargetArguments *args = (volatile DropTargetArguments *)pFrame->m_pNextVariables;
                args->item = saved->item;
                args->dropPoint = saved->dropPoint;
                args->flags.b0 = saved->flags.b0;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceLeftHandItemAtObject75Animation_fc);
                return SC_CONTINUE;
            }
        } else {
            if (saved->clampedHeight < 110.0f) {
                volatile DropTargetArguments *args = (volatile DropTargetArguments *)pFrame->m_pNextVariables;
                args->item = saved->item;
                args->dropPoint = saved->dropPoint;
                args->flags.b0 = saved->flags.b0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaceLeftHandItemAtObject100Animation_fc);
                return SC_CONTINUE;
            } else {
                volatile DropTargetArguments *args = (volatile DropTargetArguments *)pFrame->m_pNextVariables;
                args->item = saved->item;
                args->dropPoint = saved->dropPoint;
                args->flags.b0 = saved->flags.b0;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceLeftHandItemAtObject120Animation_fc);
                return SC_CONTINUE;
            }
        }
    case 2: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 3: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 4: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 5: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_RunToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Secretary_RunToWaypointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M00_Secretary_RunToWaypointState_run_Children;

f32 M00_Secretary_RunToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M00_Secretary_RunToWaypointState_run_Frame *vframe;
    Alllevels_Basefunc_RunToWaypoint_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *child;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_Secretary_RunToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Secretary_RunToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Secretary_RunToWaypointState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->followUpState);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->seatIndex = *(volatile u8 *)&next->seatIndex & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next2 = pFrame->m_pNextVariables;
        vframe->runToWaypointResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next2)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next2)->duration = 0xC8;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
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

f32 M00_Secretary_CupRoutineState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Secretary_CupRoutineState;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_CupRoutineState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    u32 owner;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        owner = ScriptImports.Item__Getowner(pScriptVariables->cupItem);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_ConsumeItem_Frame Alllevels_Human_ConsumeItem;
    M00_Secretary_DropItemAtPoint_Frame M00_Secretary_DropItemAtPoint;
    M00_Secretary_PickUpItemNearby_Frame M00_Secretary_PickUpItemNearby;
    ScriptStateTransitionFrame stateChange;
} M00_Secretary_CupRoutineState_run_Children;

f32 M00_Secretary_CupRoutineState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef enum {
        MoveResult_None = 0
    } MoveResult;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 pickupResult;
        u8 pad15[3];
        MoveResult moveResult;
        volatile REF copyDst;
    } SecretaryState2Frame;
    typedef struct {
        LocalVarEntry header;
        MoveResult moveResult;
        FlagBits8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF item;
    } PickupArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15[3];
        u32 mode;
        u32 biteCount;
        REF item;
    } ConsumeArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 flags;
        u8 pad15[3];
        REF item;
        REF dropPoint;
    } DropArguments;
    enum { CallFrameSize = sizeof(M00_Secretary_CupRoutineState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_Secretary_Variables *vars = pSS->m_pScriptVariables;
    SecretaryState2Frame *frame = (SecretaryState2Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(CallFrameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
        move->target = vars->coffeePoint;
        move->callback = NULL;
        move->moveFlags.b0 = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
        if (ScriptImports.Item__Getowner(vars->cupItem) == 0) {
            frame->copyDst = vars->cupSpawnPoint;
            ScriptImports.Zgeom__Copyobjectposdir(frame->copyDst, vars->cupItem);
            ((PickupArguments *)pFrame->m_pNextVariables)->item = vars->cupItem;
            __ob_rt_call(pSS, pFrame, 3, &M00_Secretary_PickUpItemNearby_fc);
            return SC_CONTINUE;
        case 3: {
            volatile ConsumeArguments *consume = (volatile ConsumeArguments *)pFrame->m_pNextVariables;
            frame->pickupResult.b0 = ((const PickupArguments *)consume)->result.b0;
            if (frame->pickupResult.b0) {
                consume->item = vars->cupItem;
                consume->mode = 2;
                consume->biteCount = 2;
                consume->flags.b0 = 1;
                ((volatile ConsumeArguments *)pFrame->m_pNextVariables)->flags.b1 = 0;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_ConsumeItem_fc);
                return SC_CONTINUE;
            case 4: {
                volatile DropArguments *drop = (volatile DropArguments *)pFrame->m_pNextVariables;
                drop->item = vars->cupItem;
                drop->dropPoint = vars->cupSpawnPoint;
                drop->flags.b0 = 1;
                __ob_rt_call(pSS, pFrame, 5, &M00_Secretary_DropItemAtPoint_fc);
                return SC_CONTINUE;
            }
            }
        }
        }
    case 5:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Secretary_SitAtDeskState;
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

f32 M00_Secretary_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Secretary_Variables *pScriptVariables;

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
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 1;
        pScriptVariables->unknown294 = 1;
        pScriptVariables->unknown290 = 1;
        pScriptVariables->idleState = &M00_Secretary_StandRelaxedState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_SitAtDeskState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Secretary_SpeakAndReturnState;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_SitAtDeskState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 staySeated : 1;
        u8 : 7;
        s32 bodyPosition;
        s32 duration;
        u8 outcomes;
        s32 previousBodyPosition;
    } SitArguments;
    enum { SitSucceeded = 1,
        SittingBodyPosition = 1,
        SitSeconds = 30 };
    typedef struct {
        LocalVarEntry header;
        s32 result;
        u8 faceWaypoint : 1;
        u8 : 7;
        REF waypoint;
        const FUNCTIONCONTROLLER *followUp;
        u8 outcomes;
        s32 continuationResult;
        s32 failureResult;
        s32 savedResult;
    } WaypointArguments;
    typedef char check_waypoint_layout[(sizeof(void *) != 4 || sizeof(WaypointArguments) == 0x34) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_Secretary_Variables *variables = pSS->m_pScriptVariables;
    M00_Secretary_SitAtDeskState_run_Frame *frame = (M00_Secretary_SitAtDeskState_run_Frame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(WaypointArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(WaypointArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->desk;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile SitArguments *sit = (volatile SitArguments *)pFrame->m_pNextVariables;
        frame->moveResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)sit)->result;
        {
            volatile Alllevels_Human_SitDown_Frame *vargs = (volatile Alllevels_Human_SitDown_Frame *)sit;
            vargs->duration = SitSeconds;
            vargs->postureArg = SittingBodyPosition;
            vargs->staySeated = 0;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
        return SC_CONTINUE;
    }
    case 3: {
        const SitArguments *sit = (const SitArguments *)pFrame->m_pNextVariables;
        volatile M00_Secretary_SitAtDeskState_run_Frame *result = frame;
        result->result = (result->result & ~SitSucceeded) | (sit->result & SitSucceeded);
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

void M00_Secretary_SpeakAndReturnState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
}

void M00_Secretary_SpeakAndReturnState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M00_Secretary_SpeakAndReturnState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M00_Secretary_SpeakAndReturnState_run_Children;

f32 M00_Secretary_SpeakAndReturnState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Secretary_SpeakAndReturnState_run_Frame *frame;
    LocalVarEntry *child;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Secretary_SpeakAndReturnState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Secretary_SpeakAndReturnState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Secretary_SpeakAndReturnState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->followUpState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M00/Dialogue/SwingKingCarolAnne/M00_SKCA_06CarolAnne");
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0x1E;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Secretary_CupRoutineState;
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

void M00_Secretary_Imports(ScriptState *pSS) {
    M00_Secretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->importedRef298, sizeof(pScriptVariables->importedRef298));
    SF.Input(&pScriptVariables->notifyScript, sizeof(pScriptVariables->notifyScript));
    SF.Input(&pScriptVariables->desk, sizeof(pScriptVariables->desk));
    SF.Input(&pScriptVariables->followUpState, sizeof(pScriptVariables->followUpState));
    SF.Input(&pScriptVariables->dialogueSpotWaypoint, sizeof(pScriptVariables->dialogueSpotWaypoint));
    SF.Input(&pScriptVariables->cupItem, sizeof(pScriptVariables->cupItem));
    SF.Input(&pScriptVariables->cupSpawnPoint, sizeof(pScriptVariables->cupSpawnPoint));
    SF.Input(&pScriptVariables->coffeePoint, sizeof(pScriptVariables->coffeePoint));
}

f32 M00_Secretary_StandRelaxedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_SetSpeechContext_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_SetSpeechContext_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Secretary_StandRelaxedState;
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 5;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_StandRelaxedState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_SetSpeechContext_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_SetSpeechContext_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_StandRelaxedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
start_animation:
        ((volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        *(volatile s32 *)&((Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables)->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 1:
        goto start_animation;
    case 2:
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1000.0f;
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

void M00_Secretary_on_m00_callsecretary(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M00_Secretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Threatening) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Secretary_RunToWaypointState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M00_Secretary_on_m00_startdialog(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Secretary_WalkToDialogueSpotState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_Secretary_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if (payload->type != ePerceptionType_WeaponVisible) {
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

f32 M00_Secretary_OnFleeStarted(ScriptState *pSS) {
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
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m00_skipsecretaryhint, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_ReactToThreateningPerception(ScriptState *pSS) {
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
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m00_skipsecretaryhint, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_Secretary_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M00_Secretary_on_perception(pSS, msg, pData);
        return;
    case MSG_m00_startdialog:
        M00_Secretary_on_m00_startdialog(pSS, msg, pData);
        return;
    case MSG_m00_callsecretary:
        M00_Secretary_on_m00_callsecretary(pSS, msg, pData);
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

f32 M00_Secretary_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_Secretary_root_enter_fc);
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

void M00_Secretary_StaticImports(ScriptState *pSS) {
}

void M00_Secretary_Initialize(void) {
}

f32 M00_Secretary_WalkToDialogueSpotState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Secretary_WalkAndNotifyState;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Secretary_WalkToDialogueSpotState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M00_Secretary_WalkToDialogueSpotState_run_Frame *vframe;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next;
    LocalVarEntry *child;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_Secretary_WalkToDialogueSpotState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next->target = SC_ARGUMENT_WORD(pScriptVariables->dialogueSpotWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next->followUp = 0;
        *(volatile u8 *)&next->user = *(volatile u8 *)&next->user & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkToWaypointResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1000.0f;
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

f32 M00_Secretary_WalkAndNotifyState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Secretary_CupRoutineState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M00_Secretary_WalkAndNotifyState_run_Children;

f32 M00_Secretary_WalkAndNotifyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Secretary_WalkAndNotifyState_run_Frame *frame;
    LocalVarEntry *child;
    M00_Secretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Secretary_WalkAndNotifyState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Secretary_WalkAndNotifyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Secretary_WalkAndNotifyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->followUpState;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        *(ScriptArgumentWord *)&frame->moveResult = *(volatile ScriptArgumentWord *)&((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        SF.SendScriptCommand(pScriptVariables->notifyScript, MSG_m00_startdialog, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0x64;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Secretary_CupRoutineState;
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

void M00_Secretary_UnpackResources(ScriptState *pSS) {
}

void M00_Secretary_UnpackStaticResources(ScriptState *pSS) {
}
