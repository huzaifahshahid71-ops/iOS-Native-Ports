#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"

enum {
    AlienUseableIsReservedOffset = 8
};

#define M10_M10_SLOTMACHINEGAMBLER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    s32 roundCount; \
    REF slotMachine; \
    REF machineList;

typedef struct {
    M10_M10_SLOTMACHINEGAMBLER_VARIABLES
} M10_M10_Slotmachinegambler_Variables;
typedef char check_m10_m10_slotmachinegambler_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Slotmachinegambler_Variables) == 0x29c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 sitDownAnim;
    u16 getUpAnim;
    u16 playAnim;
    u16 scratchHeadAnim;
    u16 ambientAnim;
    u8 unknown1E[2];
} M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_Frame;
typedef char check_m10_m10_slotmachinegambler_lookupslotmachineanimations_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 leftMachine : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 round;
    f32 animationRoll;
    REF machineScript;
} M10_M10_Slotmachinegambler_PlaySeatedAnimation_Frame;
typedef char check_m10_m10_slotmachinegambler_playseatedanimation_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Slotmachinegambler_PlaySeatedAnimation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim getUp;
    anim getUpFast;
    anim beforeGetUp;
    anim afterSitDown;
    anim sitDown;
    u8 unknown1E[2];
} M10_M10_Slotmachinegambler_SetSeatedAnimations_Frame;
typedef char check_m10_m10_slotmachinegambler_setseatedanimations_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Slotmachinegambler_SetSeatedAnimations_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15[3];
    u32 rndref;
    u32 machineState;
    s32 callResult;
    u32 machineList;
} M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_Frame;
typedef char check_m10_m10_slotmachinegambler_userandomslotmachinestate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_Frame) == 0x28) ? 1 : -1];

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
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineGetUp;
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineScratchHead;
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineAmbient;
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachinePlay;
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineSitDown;

const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_SetSeatedAnimations_fc;
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_fc;
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_fc;
const STATECONTROLLER M10_M10_Slotmachinegambler_UseRandomSlotMachineState;
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_DisableUpperBodyHoldAnimations_fc;
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_root_run_fc;
const STATECONTROLLER M10_M10_Slotmachinegambler_root;
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_PlaySeatedAnimation_fc;
f32 M10_M10_Slotmachinegambler_SetSeatedAnimations(ScriptState *pSS);
f32 M10_M10_Slotmachinegambler_root_enter(ScriptState *pSS);
void M10_M10_Slotmachinegambler_Imports(ScriptState *pSS);
f32 M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations(ScriptState *pSS);
f32 M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run(ScriptState *pSS);
f32 M10_M10_Slotmachinegambler_DisableUpperBodyHoldAnimations(ScriptState *pSS);
f32 M10_M10_Slotmachinegambler_root_run(ScriptState *pSS);
void M10_M10_Slotmachinegambler_StaticImports(ScriptState *pSS);
void M10_M10_Slotmachinegambler_Initialize(void);
f32 M10_M10_Slotmachinegambler_PlaySeatedAnimation(ScriptState *pSS);
void M10_M10_Slotmachinegambler_UnpackResources(ScriptState *pSS);
void M10_M10_Slotmachinegambler_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Slotmachinegambler_functions[] = {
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
    &M10_M10_Slotmachinegambler_PlaySeatedAnimation_fc,
    &M10_M10_Slotmachinegambler_DisableUpperBodyHoldAnimations_fc,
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
static const STATECONTROLLER *const M10_M10_Slotmachinegambler_virtual_states[] = {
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
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_SetSeatedAnimations_fc = { M10_M10_Slotmachinegambler_SetSeatedAnimations, sizeof(M10_M10_Slotmachinegambler_SetSeatedAnimations_Frame), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_root_enter_fc = { M10_M10_Slotmachinegambler_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_fc = { M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations, sizeof(M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_Frame), SC_LOCALS_SIZE(M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_Frame, getUpAnim), 0 };
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_fc = { M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run, sizeof(M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_Frame), SC_LOCALS_SIZE(M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_Frame, actionFlags), 0 };
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_DisableUpperBodyHoldAnimations_fc = { M10_M10_Slotmachinegambler_DisableUpperBodyHoldAnimations, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_root_run_fc = { M10_M10_Slotmachinegambler_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Slotmachinegambler_PlaySeatedAnimation_fc = { M10_M10_Slotmachinegambler_PlaySeatedAnimation, sizeof(M10_M10_Slotmachinegambler_PlaySeatedAnimation_Frame), SC_LOCALS_SIZE(M10_M10_Slotmachinegambler_PlaySeatedAnimation_Frame, frameFlags), 0 };
const STATECONTROLLER M10_M10_Slotmachinegambler_root = { &M10_M10_Slotmachinegambler_root_run_fc, &M10_M10_Slotmachinegambler_root_enter_fc, 0, 0, M10_M10_Slotmachinegambler_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M10_M10_Slotmachinegambler_UseRandomSlotMachineState = { &M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_fc, 0, 0, 0, M10_M10_Slotmachinegambler_functions, 2, 5, &M10_M10_Slotmachinegambler_root, 0 };
static const SCRIPTIMPORT M10_M10_Slotmachinegambler_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineSitDown;
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineGetUp;
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachinePlay;
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineScratchHead;
extern anim M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineAmbient;
static const SAVEGAMESTATICS M10_M10_Slotmachinegambler_statics[] = { { SGST_RAW, sizeof(M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineSitDown), &M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineSitDown }, { SGST_RAW, sizeof(M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineGetUp), &M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineGetUp }, { SGST_RAW, sizeof(M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachinePlay), &M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachinePlay }, { SGST_RAW, sizeof(M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineScratchHead), &M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineScratchHead }, { SGST_RAW, sizeof(M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineAmbient), &M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineAmbient }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Slotmachinegambler = {
    "M10_M10_Slotmachinegambler",
    sizeof(M10_M10_Slotmachinegambler_Variables),
    sizeof(Alllevels_Civilian_StateVariables),
    &M10_M10_Slotmachinegambler_root,
    &__ob_script_Alllevels_Civilian,
    M10_M10_Slotmachinegambler_virtual_states,
    0,
    M10_M10_Slotmachinegambler_Initialize,
    M10_M10_Slotmachinegambler_statics,
    M10_M10_Slotmachinegambler_Imports,
    M10_M10_Slotmachinegambler_StaticImports,
    M10_M10_Slotmachinegambler_UnpackResources,
    M10_M10_Slotmachinegambler_UnpackStaticResources,
    M10_M10_Slotmachinegambler_properties
};

f32 M10_M10_Slotmachinegambler_SetSeatedAnimations(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile anim getUp, getUpFast, beforeGetUp, afterSitDown, sitDown;
    } SeatedArguments;
    enum { UPDATING_ANIMATION = 1 };
    LocalVarEntry *pFrame;
    M10_M10_Slotmachinegambler_Variables *variables;
    const SeatedArguments *arguments;
    s32 invalidClip;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    arguments = (const SeatedArguments *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= UPDATING_ANIMATION;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (arguments->sitDown != 0 && arguments->getUp != 0 && arguments->getUpFast != 0) {
            invalidClip = variables->invalidAnimId;
            if (arguments->sitDown != invalidClip && arguments->getUp != invalidClip &&
                arguments->getUpFast != invalidClip) {
                variables->sitDownAnim = arguments->sitDown;
                variables->getUpAnim = arguments->getUp;
                variables->getUpFastAnim = arguments->getUpFast;
                variables->sitIdleAnim = arguments->afterSitDown;
                variables->getUpIdleAnim = arguments->beforeGetUp;
            }
        }
        pSS->m_Flags &= ~UPDATING_ANIMATION;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_Frame M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations;
} M10_M10_Slotmachinegambler_root_enter_Children;

f32 M10_M10_Slotmachinegambler_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Slotmachinegambler_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Slotmachinegambler_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Slotmachinegambler_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->idleState = &M10_M10_Slotmachinegambler_UseRandomSlotMachineState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Slotmachinegambler_Imports(ScriptState *pSS) {
    M10_M10_Slotmachinegambler_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->machineList, sizeof(pScriptVariables->machineList));
    SF.Input(&pScriptVariables->roundCount, sizeof(pScriptVariables->roundCount));
}

f32 M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations(ScriptState *pSS) {
    Alllevels_Basefunc_ResolveAnimationId_Frame *next;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next2;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next3;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next4;
    Alllevels_Basefunc_ResolveAnimationId_Frame *next5;
    LocalVarEntry *pFrame;
    volatile M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_Frame *vframe;
    LocalVarEntry *child;
    M10_M10_Slotmachinegambler_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M10_M10_Slotmachinegambler_LookUpSlotMachineAnimations_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next5 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next5->name = "/_Special/SlotMachineSitDown";
        next5->currentClip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineSitDown;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 2:
        next2 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next2->name = "/_Special/SlotMachineGetUp";
        vframe->sitDownAnim = (u16)next2->result;
        M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineSitDown = vframe->sitDownAnim;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineGetUp;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 3:
        next3 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next3->name = "/_Special/SlotMachinePlay";
        vframe->getUpAnim = next3->result;
        M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineGetUp = vframe->getUpAnim;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachinePlay;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 4:
        next = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        vframe->playAnim = next->result;
        M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachinePlay = vframe->playAnim;
        if (pScriptVariables->gender == 0) {
            next->name = "/_Special/SlotMachineScratchHead";
            next->currentClip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineScratchHead;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_ResolveAnimationId_fc);
            return SC_CONTINUE;
        }
        break;
    case 5:
        next4 = (Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables;
        next4->name = "/_Special/SlotMachineAmbient";
        vframe->scratchHeadAnim = next4->result;
        M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineScratchHead = vframe->scratchHeadAnim;
        ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->currentClip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineAmbient;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_ResolveAnimationId_fc);
        return SC_CONTINUE;
    case 6:
        vframe->ambientAnim = ((volatile Alllevels_Basefunc_ResolveAnimationId_Frame *)pFrame->m_pNextVariables)->result;
        M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineAmbient = vframe->ambientAnim;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *alienFunction;
    LocalVarEntry *pFrame;
    M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_Frame *frame;
    volatile M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_Frame *vframe;
    Alllevels_Basefunc_F22_Frame *next;
    LocalVarEntry *child;
    u16 inputSize;
    M10_M10_Slotmachinegambler_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Slotmachinegambler_UseRandomSlotMachineState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_F22_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_F22_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->machineList = pScriptVariables->machineList;
        for (;;) {
        case 2:
            frame->rndref = ScriptImports.Zlist__Getrndref(vframe->machineList);
        case 3:
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4:
            if (vframe->rndref != pScriptVariables->slotMachine) {
                break;
            }
        }
    case 5:
        frame->machineState = SF.FindScriptStateByRef(vframe->rndref, "alllevels.useable.useable_object");
        alienFunction = SF.GetAlienVirtualTableEntry(vframe->machineState, AlienUseableIsReservedOffset);
        if (vframe->machineState != 0) {
            inputSize = alienFunction->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
                return __ob_rt_alien_call(pSS, vframe->machineState, pFrame, 6U, alienFunction);
            }
        }
        return __ob_rt_alien_call(pSS, vframe->machineState, pFrame, 6U, alienFunction);
    case 6:
        next = (Alllevels_Basefunc_F22_Frame *)pFrame->m_pNextVariables;
        frame->actionFlags = (vframe->actionFlags & 0xFE) | ((u8)next->result & 1);
        if (!(vframe->actionFlags & 1)) {
            pScriptVariables->slotMachine = vframe->rndref;
            ((volatile Alllevels_Basefunc_F22_Frame *)next)->object = vframe->rndref;
            *(volatile sptr *)&next->callback = 0;
            *(volatile u8 *)&next->callFlags = *(volatile u8 *)&next->callFlags | 1;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_F22_fc);
            return SC_CONTINUE;
        }
    default:
loop_continue:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 7:
        vframe->callResult = ((volatile Alllevels_Basefunc_F22_Frame *)pFrame->m_pNextVariables)->result;
        goto loop_continue;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M10_M10_Slotmachinegambler_DisableUpperBodyHoldAnimations(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        anim getUp, getUpFast, beforeGetUp, afterSitDown, sitDown;
    } SeatedArguments;
    typedef char CheckSeatedArgumentsLayout[(sizeof(void *) != 4 ||
                                                (SC_MEMBER_OFFSET(SeatedArguments, getUp) == 0x14 &&
                                                    SC_MEMBER_OFFSET(SeatedArguments, sitDown) == 0x1C &&
                                                    sizeof(SeatedArguments) == 0x20))
            ? 1
            : -1];
    LocalVarEntry *pFrame;
    volatile M10_M10_Slotmachinegambler_SetSeatedAnimations_Frame *seated;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(SeatedArguments));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SeatedArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        seated = (volatile M10_M10_Slotmachinegambler_SetSeatedAnimations_Frame *)pFrame->m_pNextVariables;
        seated->sitDown = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineSitDown;
        seated->getUp = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineGetUp;
        seated->getUpFast = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineGetUp;
        seated->afterSitDown = 0;
        seated->beforeGetUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Slotmachinegambler_SetSeatedAnimations_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DisableUpperBodyHoldAnimations_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Slotmachinegambler_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Slotmachinegambler_root_enter_fc);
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

void M10_M10_Slotmachinegambler_StaticImports(ScriptState *pSS) {
}

void M10_M10_Slotmachinegambler_Initialize(void) {
}

f32 M10_M10_Slotmachinegambler_PlaySeatedAnimation(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 playbackMode;
        anim clip;
    } PlayAnimationArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result : 1;
        u8 : 7;
    } UseResult;
    enum { FinishRounds = 3,
        StopUsing = 4,
        LoopPlayback = 1 };
    LocalVarEntry *pFrame;
    M10_M10_Slotmachinegambler_Variables *variables;
    M10_M10_Slotmachinegambler_PlaySeatedAnimation_Frame *gambler;
    volatile M10_M10_Slotmachinegambler_PlaySeatedAnimation_Frame *rounds;
    const FUNCTIONCONTROLLER *stopUsing;
    u16 frameSize = sizeof(PlayAnimationArguments);
    u16 finishSize;
    u16 inputSize;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    gambler = (M10_M10_Slotmachinegambler_PlaySeatedAnimation_Frame *)pFrame;
    rounds = gambler;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        finishSize = SC_VIRTUAL_FUNCTION(pSS, FinishRounds)->m_lInputSize;
        if (frameSize < finishSize) {
            frameSize = finishSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = 12;
    case 1:
        gambler->round = 0;
    case 2:
    case 9:
nextRound:
        if (rounds->round < variables->roundCount) {
            if (variables->gender == 0) {
                gambler->animationRoll = ScriptImports.Engine__Random();
                if (rounds->animationRoll < 0.66f) {
                    if (rounds->animationRoll < 0.33f) {
                        {
                            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                            args->clip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachinePlay;
                            args->playbackMode = LoopPlayback;
                        }
                        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    } else {
                        {
                            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                            args->clip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineScratchHead;
                            args->playbackMode = LoopPlayback;
                        }
                        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                        return SC_CONTINUE;
                    }
                } else {
                    {
                        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                        args->clip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachineAmbient;
                        args->playbackMode = LoopPlayback;
                    }
                    __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                    return SC_CONTINUE;
                }
            } else {
                {
                    volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                    args->clip = M10_M10_Slotmachinegambler_savedAnim__Special_SlotMachinePlay;
                    args->playbackMode = LoopPlayback;
                }
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
                return SC_CONTINUE;
            }
        } else {
        case 10:
            __ob_rt_call(pSS, pFrame, 11, SC_VIRTUAL_FUNCTION(pSS, FinishRounds));
            return SC_CONTINUE;
        }
    case 3:
    case 4:
    case 5:
    case 6:
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_SaveInterruptedState_fc);
        return SC_CONTINUE;
    case 7:
    case 8:
        gambler->round = rounds->round + 1;
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
        goto nextRound;
    case 11:
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
    case 12:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        gambler->machineScript = SF.FindScriptStateByRef(variables->slotMachine, "alllevels.useable.useable_object");
        stopUsing = SF.GetAlienVirtualTableEntry(rounds->machineScript, StopUsing);
        if (rounds->machineScript != 0) {
            inputSize = stopUsing->m_lInputSize;
            if ((u16)pFrame->m_lNextVariablesSize < inputSize) {
                __ob_rt_copy_async(pSS, &pFrame->m_lNextVariablesSize, inputSize);
                return __ob_rt_alien_call(pSS, rounds->machineScript, pFrame, 13U, stopUsing);
            }
        }
        return __ob_rt_alien_call(pSS, rounds->machineScript, pFrame, 13U, stopUsing);
    case 13:
        rounds->leftMachine = ((const UseResult *)pFrame->m_pNextVariables)->result;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M10_M10_Slotmachinegambler_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Slotmachinegambler_UnpackStaticResources(ScriptState *pSS) {
}
