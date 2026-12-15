#include "openblood/decompiled.h"
#include "Alllevels/Civilian.h"
#include "module-support.h"

#define M00_SWINGKING_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 kingFlags; \
        struct { \
            u8 isBegging : 1; \
            u8 flag290_1 : 1; \
            u8 hitmanEnteredRoom : 1; \
            u8 flag290_3 : 1; \
            u8 hasBegged : 1; \
            u8 : 3; \
            s8 begLineIndex; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 wifeSoundHandle; \
    f32 ringTime; \
    REF officePoint; \
    REF phoneObject; \
    REF importedRef2A4; \
    REF hmDialogPoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    followUpState; \
    REF phoneItem; \
    REF importedRef2B4; \
    REF briefcaseItem; \
    REF fleePoint; \
    REF skDialogPoint; \
    REF importedRef2C4; \
    REF secretaryActor; \
    s32 ringSound; \
    s32 phoneSound; \
    anim begIdleClip; \
    anim kneelCryAnim; \
    anim phoneClip; \
    u8 unknown2DA[2]; \
    REF phonePoint;

typedef struct {
    M00_SWINGKING_VARIABLES
} M00_Swingking_Variables;
typedef char check_m00_swingking_variables[(sizeof(void *) != 4 || sizeof(M00_Swingking_Variables) == 0x2e0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
    s32 visualKindMask;
} M00_Swingking_AdjustFinalPerceptionLevel_Frame;
typedef char check_m00_swingking_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_AdjustFinalPerceptionLevel_Frame) == 0x50) ? 1 : -1];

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
} M00_Swingking_HasLastVisualKindBit26_Frame;
typedef char check_m00_swingking_haslastvisualkindbit26_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_HasLastVisualKindBit26_Frame) == 0x18) ? 1 : -1];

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
    s32 speechResult0;
    s32 speechResult1;
    s32 speechResult2;
    s32 speechResult3;
    s32 moveResult;
} M00_Swingking_BegForLifeState_run_Frame;
typedef char check_m00_swingking_begforlifestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_BegForLifeState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 soundHandle;
} M00_Swingking_WaitForPhoneRingState_run_Frame;
typedef char check_m00_swingking_waitforphoneringstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_WaitForPhoneRingState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 soundHandle;
} M00_Swingking_AnswerPhoneState_enter_Frame;
typedef char check_m00_swingking_answerphonestate_enter_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_AnswerPhoneState_enter_Frame) == 0x18) ? 1 : -1];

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
    f32 speechRoll;
    s32 moveResult;
} M00_Swingking_AnswerPhoneState_run_Frame;
typedef char check_m00_swingking_answerphonestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_AnswerPhoneState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M00_Swingking_WalkAndStandRelaxedState_run_Frame;
typedef char check_m00_swingking_walkandstandrelaxedstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_WalkAndStandRelaxedState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M00_Swingking_WaitForBuzzCounterState_run_Frame;
typedef char check_m00_swingking_waitforbuzzcounterstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_WaitForBuzzCounterState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} M00_Swingking_FleeFromThreatState_run_Frame;
typedef char check_m00_swingking_fleefromthreatstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_FleeFromThreatState_run_Frame) == 0x18) ? 1 : -1];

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
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M00_Swingking_DialogueWithCarolAnneState_run_Frame;
typedef char check_m00_swingking_dialoguewithcarolannestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_DialogueWithCarolAnneState_run_Frame) == 0x1c) ? 1 : -1];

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
    f32 giveCaseTime;
    REF hmScript;
    u8 unknown20[36];
    REF deadCheckTarget;
    REF hmPointCopy;
    REF skPointCopy;
} M00_Swingking_PerceptionReactionState_run_Frame;
typedef char check_m00_swingking_perceptionreactionstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Swingking_PerceptionReactionState_run_Frame) == 0x50) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Human_AttachItemToRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
extern anim Alllevels_Human_savedAnim_Talk_Listen_Talk_02;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit26_fc;
const FUNCTIONCONTROLLER M00_Swingking_BegForLifeState_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_BegForLifeState_destroy_fc;
const FUNCTIONCONTROLLER M00_Swingking_BegForLifeState_run_fc;
const STATECONTROLLER M00_Swingking_BegForLifeState;
const FUNCTIONCONTROLLER M00_Swingking_WaitForPhoneRingState_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_WaitForPhoneRingState_run_fc;
const STATECONTROLLER M00_Swingking_WaitForPhoneRingState;
const FUNCTIONCONTROLLER M00_Swingking_root_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_AnswerPhoneState_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_AnswerPhoneState_run_fc;
const STATECONTROLLER M00_Swingking_AnswerPhoneState;
const FUNCTIONCONTROLLER M00_Swingking_WalkAndStandRelaxedState_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_WalkAndStandRelaxedState_run_fc;
const STATECONTROLLER M00_Swingking_WalkAndStandRelaxedState;
const FUNCTIONCONTROLLER M00_Swingking_WaitForBuzzCounterState_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_WaitForBuzzCounterState_run_fc;
const STATECONTROLLER M00_Swingking_WaitForBuzzCounterState;
const FUNCTIONCONTROLLER M00_Swingking_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M00_Swingking_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M00_Swingking_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M00_Swingking_FleeFromThreatState_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_FleeFromThreatState_destroy_fc;
const FUNCTIONCONTROLLER M00_Swingking_FleeFromThreatState_run_fc;
const STATECONTROLLER M00_Swingking_FleeFromThreatState;
const FUNCTIONCONTROLLER M00_Swingking_PlayTalkingAnimation_fc;
const FUNCTIONCONTROLLER M00_Swingking_root_run_fc;
const STATECONTROLLER M00_Swingking_root;
const FUNCTIONCONTROLLER M00_Swingking_DialogueWithCarolAnneState_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_DialogueWithCarolAnneState_run_fc;
const STATECONTROLLER M00_Swingking_DialogueWithCarolAnneState;
const FUNCTIONCONTROLLER M00_Swingking_PerceptionReactionState_enter_fc;
const FUNCTIONCONTROLLER M00_Swingking_PerceptionReactionState_destroy_fc;
const FUNCTIONCONTROLLER M00_Swingking_PerceptionReactionState_run_fc;
const STATECONTROLLER M00_Swingking_PerceptionReactionState;
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit26(ScriptState *pSS);
f32 M00_Swingking_BegForLifeState_enter(ScriptState *pSS);
f32 M00_Swingking_BegForLifeState_destroy(ScriptState *pSS);
f32 M00_Swingking_BegForLifeState_run(ScriptState *pSS);
f32 M00_Swingking_WaitForPhoneRingState_enter(ScriptState *pSS);
f32 M00_Swingking_WaitForPhoneRingState_run(ScriptState *pSS);
f32 M00_Swingking_root_enter(ScriptState *pSS);
f32 M00_Swingking_AnswerPhoneState_enter(ScriptState *pSS);
f32 M00_Swingking_AnswerPhoneState_run(ScriptState *pSS);
f32 M00_Swingking_WalkAndStandRelaxedState_enter(ScriptState *pSS);
f32 M00_Swingking_WalkAndStandRelaxedState_run(ScriptState *pSS);
void M00_Swingking_Imports(ScriptState *pSS);
f32 M00_Swingking_WaitForBuzzCounterState_enter(ScriptState *pSS);
f32 M00_Swingking_WaitForBuzzCounterState_run(ScriptState *pSS);
void M00_Swingking_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Swingking_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Swingking_on_m00_startbuzzcounter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Swingking_on_m00_startdialog(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Swingking_on_m00_swingkingpip(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Swingking_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Swingking_OnFleeStarted(ScriptState *pSS);
f32 M00_Swingking_ReactToThreateningPerception(ScriptState *pSS);
f32 M00_Swingking_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M00_Swingking_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Swingking_FleeFromThreatState_enter(ScriptState *pSS);
f32 M00_Swingking_FleeFromThreatState_destroy(ScriptState *pSS);
f32 M00_Swingking_FleeFromThreatState_run(ScriptState *pSS);
f32 M00_Swingking_PlayTalkingAnimation(ScriptState *pSS);
f32 M00_Swingking_root_run(ScriptState *pSS);
void M00_Swingking_StaticImports(ScriptState *pSS);
void M00_Swingking_Initialize(void);
f32 M00_Swingking_DialogueWithCarolAnneState_enter(ScriptState *pSS);
f32 M00_Swingking_DialogueWithCarolAnneState_run(ScriptState *pSS);
f32 M00_Swingking_PerceptionReactionState_enter(ScriptState *pSS);
f32 M00_Swingking_PerceptionReactionState_destroy(ScriptState *pSS);
void M00_Swingking_PerceptionReactionState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Swingking_PerceptionReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Swingking_PerceptionReactionState_run(ScriptState *pSS);
void M00_Swingking_UnpackResources(ScriptState *pSS);
void M00_Swingking_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_Swingking_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Civilian_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &M00_Swingking_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M00_Swingking_AdjustFinalPerceptionLevel_fc,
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
    &M00_Swingking_PlayTalkingAnimation_fc,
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
    &M00_Swingking_OnFleeStarted_fc,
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
static const STATECONTROLLER *const M00_Swingking_virtual_states[] = {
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
    &M00_Swingking_WaitForPhoneRingState,
    &M00_Swingking_AnswerPhoneState,
    &M00_Swingking_PerceptionReactionState,
    &M00_Swingking_BegForLifeState,
};
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit26_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit26, sizeof(M00_Swingking_HasLastVisualKindBit26_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_BegForLifeState_enter_fc = { M00_Swingking_BegForLifeState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_BegForLifeState_destroy_fc = { M00_Swingking_BegForLifeState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_BegForLifeState_run_fc = { M00_Swingking_BegForLifeState_run, sizeof(M00_Swingking_BegForLifeState_run_Frame), SC_LOCALS_SIZE(M00_Swingking_BegForLifeState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M00_Swingking_WaitForPhoneRingState_enter_fc = { M00_Swingking_WaitForPhoneRingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_WaitForPhoneRingState_run_fc = { M00_Swingking_WaitForPhoneRingState_run, sizeof(M00_Swingking_WaitForPhoneRingState_run_Frame), SC_LOCALS_SIZE(M00_Swingking_WaitForPhoneRingState_run_Frame, soundHandle), 0 };
const FUNCTIONCONTROLLER M00_Swingking_root_enter_fc = { M00_Swingking_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_AnswerPhoneState_enter_fc = { M00_Swingking_AnswerPhoneState_enter, sizeof(M00_Swingking_AnswerPhoneState_enter_Frame), SC_LOCALS_SIZE(M00_Swingking_AnswerPhoneState_enter_Frame, soundHandle), 0 };
const FUNCTIONCONTROLLER M00_Swingking_AnswerPhoneState_run_fc = { M00_Swingking_AnswerPhoneState_run, sizeof(M00_Swingking_AnswerPhoneState_run_Frame), SC_LOCALS_SIZE(M00_Swingking_AnswerPhoneState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M00_Swingking_WalkAndStandRelaxedState_enter_fc = { M00_Swingking_WalkAndStandRelaxedState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_WalkAndStandRelaxedState_run_fc = { M00_Swingking_WalkAndStandRelaxedState_run, sizeof(M00_Swingking_WalkAndStandRelaxedState_run_Frame), SC_LOCALS_SIZE(M00_Swingking_WalkAndStandRelaxedState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M00_Swingking_WaitForBuzzCounterState_enter_fc = { M00_Swingking_WaitForBuzzCounterState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_WaitForBuzzCounterState_run_fc = { M00_Swingking_WaitForBuzzCounterState_run, sizeof(M00_Swingking_WaitForBuzzCounterState_run_Frame), SC_LOCALS_SIZE(M00_Swingking_WaitForBuzzCounterState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M00_Swingking_OnFleeStarted_fc = { M00_Swingking_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_ReactToThreateningPerception_fc = { M00_Swingking_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_AdjustFinalPerceptionLevel_fc = { M00_Swingking_AdjustFinalPerceptionLevel, sizeof(M00_Swingking_AdjustFinalPerceptionLevel_Frame), SC_LOCALS_SIZE(M00_Swingking_AdjustFinalPerceptionLevel_Frame, visualKindMask), 0 };
const FUNCTIONCONTROLLER M00_Swingking_FleeFromThreatState_enter_fc = { M00_Swingking_FleeFromThreatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_FleeFromThreatState_destroy_fc = { M00_Swingking_FleeFromThreatState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_FleeFromThreatState_run_fc = { M00_Swingking_FleeFromThreatState_run, sizeof(M00_Swingking_FleeFromThreatState_run_Frame), SC_LOCALS_SIZE(M00_Swingking_FleeFromThreatState_run_Frame, moveResult), 0 };
const FUNCTIONCONTROLLER M00_Swingking_PlayTalkingAnimation_fc = { M00_Swingking_PlayTalkingAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_root_run_fc = { M00_Swingking_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_DialogueWithCarolAnneState_enter_fc = { M00_Swingking_DialogueWithCarolAnneState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_DialogueWithCarolAnneState_run_fc = { M00_Swingking_DialogueWithCarolAnneState_run, sizeof(M00_Swingking_DialogueWithCarolAnneState_run_Frame), SC_LOCALS_SIZE(M00_Swingking_DialogueWithCarolAnneState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M00_Swingking_PerceptionReactionState_enter_fc = { M00_Swingking_PerceptionReactionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_PerceptionReactionState_destroy_fc = { M00_Swingking_PerceptionReactionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Swingking_PerceptionReactionState_run_fc = { M00_Swingking_PerceptionReactionState_run, sizeof(M00_Swingking_PerceptionReactionState_run_Frame), SC_LOCALS_SIZE(M00_Swingking_PerceptionReactionState_run_Frame, frameFlags), 0 };
const STATECONTROLLER M00_Swingking_root = { &M00_Swingking_root_run_fc, &M00_Swingking_root_enter_fc, 0, 0, M00_Swingking_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M00_Swingking_BegForLifeState = { &M00_Swingking_BegForLifeState_run_fc, &M00_Swingking_BegForLifeState_enter_fc, &M00_Swingking_BegForLifeState_destroy_fc, 0, M00_Swingking_functions, 2, 5, &M00_Swingking_root, 0 };
const STATECONTROLLER M00_Swingking_WaitForPhoneRingState = { &M00_Swingking_WaitForPhoneRingState_run_fc, &M00_Swingking_WaitForPhoneRingState_enter_fc, 0, 0, M00_Swingking_functions, 2, 5, &M00_Swingking_root, 0 };
const STATECONTROLLER M00_Swingking_AnswerPhoneState = { &M00_Swingking_AnswerPhoneState_run_fc, &M00_Swingking_AnswerPhoneState_enter_fc, 0, 0, M00_Swingking_functions, 2, 5, &M00_Swingking_root, 0 };
const STATECONTROLLER M00_Swingking_WalkAndStandRelaxedState = { &M00_Swingking_WalkAndStandRelaxedState_run_fc, &M00_Swingking_WalkAndStandRelaxedState_enter_fc, 0, 0, M00_Swingking_functions, 2, 5, &M00_Swingking_root, 0 };
const STATECONTROLLER M00_Swingking_WaitForBuzzCounterState = { &M00_Swingking_WaitForBuzzCounterState_run_fc, &M00_Swingking_WaitForBuzzCounterState_enter_fc, 0, 0, M00_Swingking_functions, 2, 5, &M00_Swingking_root, 0 };
const STATECONTROLLER M00_Swingking_FleeFromThreatState = { &M00_Swingking_FleeFromThreatState_run_fc, &M00_Swingking_FleeFromThreatState_enter_fc, &M00_Swingking_FleeFromThreatState_destroy_fc, 0, M00_Swingking_functions, 2, 5, &M00_Swingking_root, 0 };
const STATECONTROLLER M00_Swingking_DialogueWithCarolAnneState = { &M00_Swingking_DialogueWithCarolAnneState_run_fc, &M00_Swingking_DialogueWithCarolAnneState_enter_fc, 0, 0, M00_Swingking_functions, 2, 5, &M00_Swingking_root, 0 };
const STATECONTROLLER M00_Swingking_PerceptionReactionState = { &M00_Swingking_PerceptionReactionState_run_fc, &M00_Swingking_PerceptionReactionState_enter_fc, &M00_Swingking_PerceptionReactionState_destroy_fc, M00_Swingking_PerceptionReactionState_messages, M00_Swingking_functions, 2, 5, &M00_Swingking_root, 0 };
static const SCRIPTIMPORT M00_Swingking_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_Swingking_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
        };
    };
    u8 flags0Pad[3];
    u8 unknown4[56];
} M00_Swingking_BegForLifeState_Variables;
typedef char check_m00_swingking_begforlifestate_variables[(sizeof(void *) != 4 || sizeof(M00_Swingking_BegForLifeState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M00_Swingking_BegForLifeState_Variables begForLifeState;
    Alllevels_Civilian_StateVariables inherited;
} M00_Swingking_StateVariables;

const SCRIPTCREATOR __ob_script_M00_Swingking = {
    "M00_Swingking",
    sizeof(M00_Swingking_Variables),
    sizeof(M00_Swingking_StateVariables),
    &M00_Swingking_root,
    &__ob_script_Alllevels_Civilian,
    M00_Swingking_virtual_states,
    M00_Swingking_ProcessMessage,
    M00_Swingking_Initialize,
    M00_Swingking_statics,
    M00_Swingking_Imports,
    M00_Swingking_StaticImports,
    M00_Swingking_UnpackResources,
    M00_Swingking_UnpackStaticResources,
    M00_Swingking_properties
};


f32 Alllevels_Perceptionconverter_HasLastVisualKindBit26(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Swingking_HasLastVisualKindBit26_Frame *frame;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Swingking_HasLastVisualKindBit26_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = ((s32)pScriptVariables->lastVisualKind >> 0x1A) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Swingking_BegForLifeState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Swingking_Variables *pScriptVariables;
    M00_Swingking_BegForLifeState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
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
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m00_killtargethint, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pScriptVariables->isBegging = 1;
        pScriptVariables->hasBegged = 1;
        pStateVariables->stateFlags |= 1;
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 4;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->idleState = &M00_Swingking_BegForLifeState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Swingking_BegForLifeState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Swingking_Variables *pScriptVariables;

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
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->isBegging = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M00_Swingking_BegForLifeState_run_Children;

f32 M00_Swingking_BegForLifeState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforeBegLine[SC_MEMBER_OFFSET(M00_Swingking_Variables, kingFlags) + 1];
        s8 begLineIndex;
        u8 pad292[SC_MEMBER_OFFSET(M00_Swingking_Variables, officePoint) - (SC_MEMBER_OFFSET(M00_Swingking_Variables, kingFlags) + 2)];
        REF officePoint;
        u8 pad2a0[SC_MEMBER_OFFSET(M00_Swingking_Variables, followUpState) - SC_MEMBER_OFFSET(M00_Swingking_Variables, phoneObject)];
        REF officeCheckPoint;
        REF phoneItem;
        u8 pad2b4[SC_MEMBER_OFFSET(M00_Swingking_Variables, briefcaseItem) - SC_MEMBER_OFFSET(M00_Swingking_Variables, importedRef2B4)];
        REF briefcaseItem;
        u8 pad2bc[SC_MEMBER_OFFSET(M00_Swingking_Variables, begIdleClip) - SC_MEMBER_OFFSET(M00_Swingking_Variables, fleePoint)];
        anim begIdleClip;
    } SwingkingVariables;
    typedef struct {
        FlagBits8 firstEntryFlags;
    } SwingkingState1Vars;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turnResult;
        u8 pad15[3];
        volatile s32 speechResult0;
        volatile s32 speechResult1;
        volatile s32 speechResult2;
        volatile s32 speechResult3;
        volatile s32 moveResult;
    } SwingkingState1Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        struct { u8 runFollowUp : 1; } moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } flags;
        u8 pad16[2];
        f32 duration;
        uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } SetAnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } PlaySpeechArguments;
    typedef char check_sk_s1_layout[(sizeof(void *) != 4 || (sizeof(SwingkingVariables) == 0x2d8 && sizeof(SwingkingState1Frame) == 0x2c && sizeof(MoveArguments) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(SetAnimArguments) == 0x1c)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M00_Swingking_BegForLifeState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SwingkingVariables *vars = (SwingkingVariables *)pSS->m_pScriptVariables;
    SwingkingState1Vars *stateVars = (SwingkingState1Vars *)pSS->m_pStateVariables;
    SwingkingState1Frame *frame = (SwingkingState1Frame *)pFrame;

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
        REF owner = ScriptImports.Item__Getowner(vars->phoneItem);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
        if (stateVars->firstEntryFlags.b0) {
            if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->officeCheckPoint) < 150.0f) {
                volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
                move->target = vars->officePoint;
                move->callback = NULL;
                move->moveFlags.runFollowUp = 0;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
                return SC_CONTINUE;
            case 2:
                frame->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->moveResult;
            }
            {
                volatile TurnToArguments *turn = (volatile TurnToArguments *)pFrame->m_pNextVariables;
                turn->target = *(const REF *)&Alllevels_Perceptionconverter_savedHitman;
                turn->flags.quickTurn = 1;
                ((volatile TurnToArguments *)pFrame->m_pNextVariables)->duration = 10.0f;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
        case 3: {
            REF caseOwner;
            frame->turnResult.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
            caseOwner = ScriptImports.Item__Getowner(vars->briefcaseItem);
            if (caseOwner == pSS->m_rThis) {
                ScriptImports.Item__Sliplefthanditem(caseOwner);
            }
            stateVars->firstEntryFlags.b0 = 0;
        }
        }
        {
            volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
            animArgs->clip = vars->begIdleClip;
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    }
    case 4:
        switch (vars->begLineIndex) {
        case 1:
            ((PlaySpeechArguments *)pFrame->m_pNextVariables)->line =
                "M00/Oneliners/SwingKingBegLife/M00_SKBL_01SK";
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 2:
            ((PlaySpeechArguments *)pFrame->m_pNextVariables)->line =
                "M00/Oneliners/SwingKingBegLife/M00_SKBL_02SK";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 3:
            ((PlaySpeechArguments *)pFrame->m_pNextVariables)->line =
                "M00/Oneliners/SwingKingBegLife/M00_SKBL_03SK";
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        case 4:
            ((PlaySpeechArguments *)pFrame->m_pNextVariables)->line =
                "M00/Oneliners/SwingKingBegLife/M00_SKBL_04SK";
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
wait_beg:
        pFrame->m_lFunctionIndex = 9;
        return 4.0f;
    case 5:
        frame->speechResult0 = ((const PlaySpeechArguments *)pFrame->m_pNextVariables)->result;
        vars->begLineIndex++;
        goto wait_beg;
    case 6:
        frame->speechResult1 = ((const PlaySpeechArguments *)pFrame->m_pNextVariables)->result;
        vars->begLineIndex++;
        goto wait_beg;
    case 7:
        frame->speechResult2 = ((const PlaySpeechArguments *)pFrame->m_pNextVariables)->result;
        vars->begLineIndex++;
        goto wait_beg;
    case 8:
        frame->speechResult3 = ((const PlaySpeechArguments *)pFrame->m_pNextVariables)->result;
        vars->begLineIndex = 1;
        goto wait_beg;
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

f32 M00_Swingking_WaitForPhoneRingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Swingking_WalkAndStandRelaxedState;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Swingking_WaitForPhoneRingState_run(ScriptState *pSS) {

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M00_Swingking_WaitForPhoneRingState_run_Frame *frame = (M00_Swingking_WaitForPhoneRingState_run_Frame *)pFrame;
    const M00_Swingking_Variables *vars = pSS->m_pScriptVariables;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->ringTime < ScriptImports.Engine__Gettime()) {
            frame->soundHandle =
                ScriptImports.Audio__Playsound3D(vars->ringSound, vars->phoneObject);
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_WalkAndStandRelaxedState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        pFrame->m_lFunctionIndex = 3;
        return 0.1f;
    case 2:
        goto restart2;
    case 3:
        goto restart3;
    default:
restart2:
restart3:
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

f32 M00_Swingking_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s16 anim;
    M00_Swingking_Variables *pScriptVariables;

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
        pScriptVariables->begIdleClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kneel_Beg");
        pScriptVariables->kneelCryAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Kneel_Cry");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Talk_Phone");
        pScriptVariables->ringTime = 0.0f;
        pScriptVariables->wifeSoundHandle = 0;
        pScriptVariables->phoneClip = anim;
        pScriptVariables->flag290_1 = 0;
        pScriptVariables->isBegging = 0;
        pScriptVariables->hasBegged = 0;
        pScriptVariables->hitmanEnteredRoom = 0;
        pScriptVariables->flag290_3 = 0;
        pScriptVariables->begLineIndex = 1;
        pScriptVariables->idleState = &M00_Swingking_WalkAndStandRelaxedState;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 1100.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Swingking_AnswerPhoneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Swingking_AnswerPhoneState_enter_Frame *frame;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Swingking_AnswerPhoneState_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->soundHandle = ScriptImports.Audio__Playsound3D(pScriptVariables->phoneSound, pScriptVariables->phoneItem);
        pScriptVariables->idleState = &M00_Swingking_AnswerPhoneState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_AttachItemToLeftHand_Frame Alllevels_Human_AttachItemToLeftHand;
} M00_Swingking_AnswerPhoneState_run_Children;

f32 M00_Swingking_AnswerPhoneState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 grabResult;
        u8 pad15[3];
        volatile f32 speechRoll;
        volatile s32 moveResult;
    } SwingkingState3Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        struct { u8 runFollowUp : 1; } moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } SetAnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        f32 startFrame;
        f32 speed;
        f32 endFrame;
        anim clip;
    } PlaySegmentArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } GrabItemArguments;
    enum { CallFrameSize = sizeof(M00_Swingking_AnswerPhoneState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M00_Swingking_Variables *vars = pSS->m_pScriptVariables;
    SwingkingState3Frame *frame = (SwingkingState3Frame *)pFrame;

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
    case 1:
        if (100.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->phonePoint)) {
            volatile MoveArguments *move = (volatile MoveArguments *)pFrame->m_pNextVariables;
            move->target = vars->phonePoint;
            move->callback = NULL;
            move->moveFlags.runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 2: {
            volatile SetAnimArguments *animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
            frame->moveResult = ((const MoveArguments *)animArgs)->moveResult;
            animArgs->clip = (anim)(*(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed);
            animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
        }
    case 3:
        if (ScriptImports.Item__Getowner(vars->phoneItem) != pSS->m_rThis) {
            volatile PlaySegmentArguments *seg;
            ScriptImports.Zgeom__Copyobjectposdir(vars->phonePoint, vars->phoneItem);
            seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
            seg->clip = vars->phoneClip;
            seg->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            seg->startFrame = 0.0f;
            seg->endFrame = 17.0f;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        case 4: {
            volatile GrabItemArguments *grab = (volatile GrabItemArguments *)pFrame->m_pNextVariables;
            grab->actor = pSS->m_rThis;
            grab->item = vars->phoneItem;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_AttachItemToLeftHand_fc);
            return SC_CONTINUE;
        }
        case 5: {
            volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
            frame->grabResult.b0 = ((const GrabItemArguments *)seg)->result.b0;
            seg->clip = vars->phoneClip;
            seg->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            seg->startFrame = 17.0f;
            seg->endFrame = 120.0f;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
        case 6:
            vars->wifeSoundHandle = ScriptImports.Audio__Playsound3D(
                ScriptImports.Zhm3Actor__Getlocalesoundresource(
                    pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_SKWife"),
                pSS->m_rThis);
        }
    case 7:
    case 8:
    case 10:
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 &&
            0.5f < ScriptImports.Engine__Random()) {
            if (ScriptImports.Audio__Gettimeleft(vars->wifeSoundHandle) == 0.0f) {
                vars->wifeSoundHandle = ScriptImports.Audio__Playsound3D(
                    ScriptImports.Zhm3Actor__Getlocalesoundresource(
                        pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_SKWife"),
                    pSS->m_rThis);
            }
            frame->speechRoll = ScriptImports.Engine__Random() * 9.0f;
            if (frame->speechRoll < 5.0f) {
                if (frame->speechRoll < 3.0f) {
                    if (frame->speechRoll < 2.0f) {
                        if (frame->speechRoll < 1.0f) {
                            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                                pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_01SK");
                        } else {
                            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                                pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_02SK");
                        }
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_03SK");
                    }
                } else {
                    if (frame->speechRoll < 4.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_04SK");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_05SK");
                    }
                }
            } else {
                if (frame->speechRoll < 7.0f) {
                    if (frame->speechRoll < 6.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_06SK");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_07SK");
                    }
                } else {
                    if (frame->speechRoll < 8.0f) {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_08SK");
                    } else {
                        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                            pSS->m_rThis, "/M00/Oneliners/SwingKingPhoneCuts/M00_SKPC_09SK");
                    }
                }
            }
        }
        {
            volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
            seg->clip = vars->phoneClip;
            seg->mode = ANIMCON_StopMatching | ANIMCON_Mirror;
            seg->startFrame = 120.0f;
            seg->endFrame = 185.0f;
            seg->speed = 1.0f;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
            return SC_CONTINUE;
        }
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

f32 M00_Swingking_WalkAndStandRelaxedState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Swingking_WalkAndStandRelaxedState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} M00_Swingking_WalkAndStandRelaxedState_run_Children;

f32 M00_Swingking_WalkAndStandRelaxedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M00_Swingking_WalkAndStandRelaxedState_run_Frame *vframe;
    LocalVarEntry *next;
    Alllevels_Basefunc_WalkToWaypoint_Frame *next2;
    LocalVarEntry *child;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_Swingking_WalkAndStandRelaxedState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Swingking_WalkAndStandRelaxedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Swingking_WalkAndStandRelaxedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next2 = (Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->followUpState);
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->user = *(volatile u8 *)&next2->user | 1;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        vframe->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
    case 4:
    case 5:
    case 7:
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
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

void M00_Swingking_Imports(ScriptState *pSS) {
    M00_Swingking_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->secretaryActor, sizeof(pScriptVariables->secretaryActor));
    SF.Input(&pScriptVariables->importedRef2C4, sizeof(pScriptVariables->importedRef2C4));
    SF.Input(&pScriptVariables->importedRef2A4, sizeof(pScriptVariables->importedRef2A4));
    SF.Input(&pScriptVariables->followUpState, sizeof(pScriptVariables->followUpState));
    SF.Input(&pScriptVariables->fleePoint, sizeof(pScriptVariables->fleePoint));
    SF.Input(&pScriptVariables->briefcaseItem, sizeof(pScriptVariables->briefcaseItem));
    SF.Input(&pScriptVariables->phoneItem, sizeof(pScriptVariables->phoneItem));
    SF.Input(&pScriptVariables->phonePoint, sizeof(pScriptVariables->phonePoint));
    SF.Input(&pScriptVariables->importedRef2B4, sizeof(pScriptVariables->importedRef2B4));
    SF.Input(&pScriptVariables->phoneObject, sizeof(pScriptVariables->phoneObject));
    SF.Input(&pScriptVariables->officePoint, sizeof(pScriptVariables->officePoint));
    SF.Input(&pScriptVariables->hmDialogPoint, sizeof(pScriptVariables->hmDialogPoint));
    SF.Input(&pScriptVariables->skDialogPoint, sizeof(pScriptVariables->skDialogPoint));
    SF.Input(&pScriptVariables->ringSound, sizeof(pScriptVariables->ringSound));
    SF.Input(&pScriptVariables->phoneSound, sizeof(pScriptVariables->phoneSound));
}

f32 M00_Swingking_WaitForBuzzCounterState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Swingking_WalkAndStandRelaxedState;
        pScriptVariables->ringTime = (f32)(ScriptImports.Engine__Gettime() + 25.5f);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M00_Swingking_WaitForBuzzCounterState_run_Children;

f32 M00_Swingking_WaitForBuzzCounterState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M00_Swingking_WaitForBuzzCounterState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_Swingking_WaitForBuzzCounterState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Swingking_WaitForBuzzCounterState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Swingking_WaitForBuzzCounterState_run_Children);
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
        next = pFrame->m_pNextVariables;
        vframe->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *vargs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)next;
            vargs->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Swingking_WaitForPhoneRingState;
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

void M00_Swingking_on_checkinsideroomenter(ScriptState *pSS, ZMSG msg, void *pData) {

    M00_Swingking_Variables *vars = pSS->m_pScriptVariables;
    ScriptStateTransitionFrame *frame = (ScriptStateTransitionFrame *)SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    vars->hitmanEnteredRoom = 1;
    if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
        if ((vars->kingFlags & 3U) == 0 && ScriptImports.Silevelcontrol__Gethumanshieldtarget() == 0) {
            frame->target = &M00_Swingking_PerceptionReactionState;
            __ob_rt_call_state(pSS, &frame->header, 8, &__ob_rt_change_state);
        } else if (!vars->isBegging) {
            frame->target = &M00_Swingking_BegForLifeState;
            __ob_rt_call_state(pSS, &frame->header, 9, &__ob_rt_change_state);
        }
    }
    SF.Free(&frame->header);
}

void M00_Swingking_on_checkinsideroomleave(ScriptState *pSS, ZMSG msg, void *pData) {
    M00_Swingking_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->hitmanEnteredRoom = 0;
}

void M00_Swingking_on_m00_startbuzzcounter(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M00_Swingking_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->idleState = &M00_Swingking_WaitForBuzzCounterState;
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Swingking_WaitForBuzzCounterState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M00_Swingking_on_m00_startdialog(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Swingking_DialogueWithCarolAnneState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_Swingking_on_m00_swingkingpip(ScriptState *pSS, ZMSG msg, void *pData) {
    Alllevels_Basefunc_StartEventCamera_Frame *callFrame;

    callFrame = SF.Alloc(sizeof(Alllevels_Basefunc_StartEventCamera_Frame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    {
        volatile Alllevels_Basefunc_StartEventCamera_Frame *vargs = (volatile Alllevels_Basefunc_StartEventCamera_Frame *)callFrame;
        vargs->subject = pSS->m_rThis;
        vargs->type = eEventCameraType_FrontView;
        vargs->priority = 6;
        vargs->duration = 4.0f;
        vargs->lookAt = 0;
    }
    __ob_rt_call_any(pSS, &callFrame->header, 0xA, &Alllevels_Basefunc_StartEventCamera_fc);
    SF.Free(callFrame);
}

void M00_Swingking_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M00_Swingking_Variables, kingFlags)];
        ScriptFlagWord flags;
        u8 pad294[SC_MEMBER_OFFSET(M00_Swingking_Variables, secretaryActor) - SC_MEMBER_OFFSET(M00_Swingking_Variables, wifeSoundHandle)];
        REF secretaryActor;
    } SwingkingVariables;
    typedef char check_sk_perc_layout[(sizeof(void *) != 4 || (sizeof(SwingkingVariables) == 0x2cc && sizeof(ScriptStateTransitionFrame) == 0x24)) ? 1 : -1];

    const SwingkingVariables *vars = (const SwingkingVariables *)pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    ScriptStateTransitionFrame *frame = (ScriptStateTransitionFrame *)SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_HitmanVisible) {
        if (vars->flags.bits.b2) {
            if ((vars->flags.word & 3U) == 0 && ScriptImports.Silevelcontrol__Gethumanshieldtarget() == 0) {
                frame->target = &M00_Swingking_PerceptionReactionState;
                __ob_rt_call_state(pSS, &frame->header, 5, &__ob_rt_change_state);
            } else if (!vars->flags.bits.b0) {
                frame->target = &M00_Swingking_BegForLifeState;
                __ob_rt_call_state(pSS, &frame->header, 6, &__ob_rt_change_state);
            }
        }
    } else if (perception->type == ePerceptionType_CorpseVisible && perception->source == vars->secretaryActor) {
        frame->target = &M00_Swingking_FleeFromThreatState;
        __ob_rt_call_state(pSS, &frame->header, 7, &__ob_rt_change_state);
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(&frame->header);
}

f32 M00_Swingking_OnFleeStarted(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M00_Swingking_Variables, kingFlags)];
        ScriptFlagWord flags;
        u8 pad294[SC_MEMBER_OFFSET(M00_Swingking_Variables, phoneItem) - SC_MEMBER_OFFSET(M00_Swingking_Variables, wifeSoundHandle)];
        REF phoneItem;
    } SwingkingVariables;
    typedef char check_sk_f150_layout[(sizeof(void *) != 4 || (sizeof(SwingkingVariables) == 0x2b4 && sizeof(ScriptStateTransitionFrame) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SwingkingVariables *vars = (SwingkingVariables *)pSS->m_pScriptVariables;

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
    case 1: {
        REF owner = ScriptImports.Item__Getowner(vars->phoneItem);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
        vars->flags.bits.b4 = 1;
        if (!vars->flags.bits.b2) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_FleeFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (!vars->flags.bits.b0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_BegForLifeState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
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
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Swingking_ReactToThreateningPerception(ScriptState *pSS) {
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M00_Swingking_Variables, kingFlags)];
        ScriptFlagWord flags;
        u8 pad294[SC_MEMBER_OFFSET(M00_Swingking_Variables, phoneItem) - SC_MEMBER_OFFSET(M00_Swingking_Variables, wifeSoundHandle)];
        REF phoneItem;
    } SwingkingVariables;
    typedef char check_sk_f7_layout[(sizeof(void *) != 4 || (sizeof(SwingkingVariables) == 0x2b4 && sizeof(ScriptStateTransitionFrame) == 0x24)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SwingkingVariables *vars = (SwingkingVariables *)pSS->m_pScriptVariables;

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
    case 1: {
        REF owner = ScriptImports.Item__Getowner(vars->phoneItem);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
        vars->flags.bits.b4 = 1;
        if (!vars->flags.bits.b2) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_FleeFromThreatState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (!vars->flags.bits.b0) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_BegForLifeState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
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
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Swingking_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M00_Swingking_AdjustFinalPerceptionLevel_Frame *vframe;
    LocalVarEntry *child;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_Swingking_AdjustFinalPerceptionLevel_Frame *)pFrame;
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
        vframe->visualKindMask = 0x62000000;
        if ((vframe->flagsLo & VISIBLE_Attacking) && (vframe->flagsHi & vframe->visualKindMask)) {
            if (!(pScriptVariables->kingFlags & 1)) {
                ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Swingking_BegForLifeState;
                __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 2:
        vframe->result = vframe->level;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M00_Swingking_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideroomleave:
        M00_Swingking_on_checkinsideroomleave(pSS, msg, pData);
        return;
    case MSG_checkinsideroomenter:
        M00_Swingking_on_checkinsideroomenter(pSS, msg, pData);
        return;
    case MSG_m00_swingkingpip:
        M00_Swingking_on_m00_swingkingpip(pSS, msg, pData);
        return;
    case MSG_m00_startbuzzcounter:
        M00_Swingking_on_m00_startbuzzcounter(pSS, msg, pData);
        return;
    case MSG_m00_startdialog:
        M00_Swingking_on_m00_startdialog(pSS, msg, pData);
        return;
    case MSG_perception:
        M00_Swingking_on_perception(pSS, msg, pData);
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

f32 M00_Swingking_FleeFromThreatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Swingking_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M00_Swingking_AnswerPhoneState;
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

f32 M00_Swingking_FleeFromThreatState_destroy(ScriptState *pSS) {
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

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
} M00_Swingking_FleeFromThreatState_run_Children;

f32 M00_Swingking_FleeFromThreatState_run(ScriptState *pSS) {
    enum { CallFrameSize = sizeof(M00_Swingking_FleeFromThreatState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M00_Swingking_FleeFromThreatState_run_Frame *vframe = (volatile M00_Swingking_FleeFromThreatState_run_Frame *)pFrame;
    const M00_Swingking_Variables *vars = pSS->m_pScriptVariables;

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
        REF owner = ScriptImports.Item__Getowner(vars->phoneItem);
        if (owner == pSS->m_rThis) {
            ScriptImports.Item__Sliplefthanditem(owner);
        }
        if (100.0f < ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, vars->fleePoint)) {
            volatile Alllevels_Basefunc_RunToWaypoint_Frame *move = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
            move->target = vars->fleePoint;
            move->followUp = NULL;
            move->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            vframe->moveResult =
                ((s32)((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result);
        }
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *animArgs = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            animArgs->clip = (anim)(*(const u16 *)&Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2);
            animArgs->playbackMode = ANIMCON_StopMatching;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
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

f32 M00_Swingking_PlayTalkingAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables;
        *(volatile u16 *)&next->clip = (u16)Alllevels_Human_savedAnim_Talk_Listen_Talk_02;
        *(volatile u8 *)&next->frameFlags = *(volatile u8 *)&next->frameFlags & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Swingking_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_Swingking_root_enter_fc);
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

void M00_Swingking_StaticImports(ScriptState *pSS) {
}

void M00_Swingking_Initialize(void) {
}

f32 M00_Swingking_DialogueWithCarolAnneState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Swingking_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Swingking_AnswerPhoneState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_StartDialogue_Frame Alllevels_Human_StartDialogue;
    ScriptStateTransitionFrame stateChange;
} M00_Swingking_DialogueWithCarolAnneState_run_Children;

f32 M00_Swingking_DialogueWithCarolAnneState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 dialogResult;
        u8 pad15[SC_MEMBER_OFFSET(M00_Swingking_DialogueWithCarolAnneState_run_Frame, moveResult) - (SC_MEMBER_OFFSET(M00_Swingking_DialogueWithCarolAnneState_run_Frame, frameFlags) + 1)];
        SC_POINTER_TYPED_WORD(void *)moveResult;
    } SwingkingState7Frame;
    typedef struct {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)moveResult;
        FlagBits8 moveFlags;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 result;
        volatile u8 dialogueOption : 1;
        const char *prefix;
        const char *speakerA;
        const char *speakerB;
        REF partnerScript;
        u8 dialogueState;
    } DialogArguments;
    enum { CallFrameSize = sizeof(M00_Swingking_DialogueWithCarolAnneState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_Swingking_Variables *vars = pSS->m_pScriptVariables;
    SwingkingState7Frame *frame = (SwingkingState7Frame *)pFrame;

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
        move->target = ((uptr)vars->followUpState);
        move->callback = NULL;
        move->moveFlags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        DialogArguments *dlg = (DialogArguments *)pFrame->m_pNextVariables;
        DialogArguments *next;
        REF partner;
        frame->moveResult = ((const MoveArguments *)dlg)->moveResult;
        dlg->prefix = "M00/Dialogue/SwingKingCarolAnne/M00_SKCA_";
        partner = SF.FindScriptStateByRef(vars->secretaryActor, "alllevels.human");
        next = (DialogArguments *)pFrame->m_pNextVariables;
        dlg->partnerScript = partner;
        next->speakerA = "SK";
        next->speakerB = "CarolAnne";
        next->dialogueOption = 1;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_StartDialogue_fc);
        return SC_CONTINUE;
    }
    case 3:
        frame->dialogResult.b0 = ((const DialogArguments *)pFrame->m_pNextVariables)->result & 1U;
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_AnswerPhoneState;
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

f32 M00_Swingking_PerceptionReactionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Swingking_Variables *pScriptVariables;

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
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 5;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M00_Swingking_AnswerPhoneState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Swingking_PerceptionReactionState_destroy(ScriptState *pSS) {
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

void M00_Swingking_PerceptionReactionState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if (payload->type != ePerceptionType_HitmanVisible) {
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

void M00_Swingking_PerceptionReactionState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M00_Swingking_PerceptionReactionState_on_perception(pSS, msg, pData);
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
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M00_SetSpeechContext_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    M00_Swingking_HasLastVisualKindBit26_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit26;
    ScriptStateTransitionFrame stateChange;
} M00_Swingking_PerceptionReactionState_run_Children;

f32 M00_Swingking_PerceptionReactionState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M00_Swingking_Variables, idleState)];
        const STATECONTROLLER *returnState;
        uptr beforeFlags[3];
        u8 beforeFlagsTail[SC_MEMBER_OFFSET(M00_Swingking_Variables, kingFlags) - SC_MEMBER_OFFSET(M00_Swingking_Variables, alertLevel)];
        ScriptFlagWord flags;
        s32 wifeSoundHandle;
        u8 pad298[SC_MEMBER_OFFSET(M00_Swingking_Variables, hmDialogPoint) - SC_MEMBER_OFFSET(M00_Swingking_Variables, ringTime)];
        REF hmDialogPoint;
        u32 pad2ac;
        REF phoneItem;
        u8 pad2b4[SC_MEMBER_OFFSET(M00_Swingking_Variables, briefcaseItem) - SC_MEMBER_OFFSET(M00_Swingking_Variables, importedRef2B4)];
        REF briefcaseItem;
        u8 pad2bc[SC_MEMBER_OFFSET(M00_Swingking_Variables, skDialogPoint) - SC_MEMBER_OFFSET(M00_Swingking_Variables, fleePoint)];
        REF skDialogPoint;
        u8 pad2c4[SC_MEMBER_OFFSET(M00_Swingking_Variables, secretaryActor) - SC_MEMBER_OFFSET(M00_Swingking_Variables, importedRef2C4)];
        REF secretaryActor;
    } SwingkingVariables;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepResults;
        u8 pad15[3];
        volatile f32 giveCaseTime;
        volatile REF hmScript;
        v3 skDir;
        v3 hmPos;
        v3 skPos;
        volatile REF deadCheckTarget;
        volatile REF hmPointCopy;
        volatile REF skPointCopy;
    } SwingkingState8Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 quickTurn : 1; } flags;
        u8 pad16[2];
        f32 duration;
        uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
    } CheckThreatArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } SetAnimArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } ModeArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        REF actor;
        REF item;
    } GiveItemArguments;
    typedef char check_sk_s8_layout[(sizeof(void *) != 4 || (sizeof(SwingkingVariables) == 0x2cc && sizeof(SwingkingState8Frame) == 0x50 && sizeof(TurnToArguments) == 0x20 && sizeof(GiveItemArguments) == 0x20)) ? 1 : -1];
    enum { CallFrameSize = sizeof(M00_Swingking_PerceptionReactionState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SwingkingVariables *vars = (SwingkingVariables *)pSS->m_pScriptVariables;
    SwingkingState8Frame *frame = (SwingkingState8Frame *)pFrame;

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
    case 1:
        if (ScriptImports.Item__Getowner(vars->phoneItem) == pSS->m_rThis) {
            ScriptImports.Audio__Stopsound(vars->wifeSoundHandle);
        }
        {
            volatile TurnToArguments *turn = (volatile TurnToArguments *)pFrame->m_pNextVariables;
            turn->target = *(const REF *)&Alllevels_Perceptionconverter_savedHitman;
            turn->flags.quickTurn = 0;
            ((volatile TurnToArguments *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->stepResults.b1 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        if (!vars->flags.bits.b2) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_AnswerPhoneState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 3:
        vars->returnState = &M00_Swingking_BegForLifeState;
        frame->hmScript = SF.FindScriptStateByRef(
            *(const REF *)&Alllevels_Perceptionconverter_savedHitman, "alllevels.human");
        frame->skPointCopy = vars->skDialogPoint;
        ScriptImports.Zgeom__Getposdir(frame->skPointCopy, &frame->skPos, &frame->skDir);
        frame->hmPointCopy = vars->hmDialogPoint;
        ScriptImports.Zgeom__Getposition(&frame->hmPos, frame->hmPointCopy);
        pFrame->m_lFunctionIndex = 4;
        return 0.1f;
    case 4:
        pSS->m_Flags |= SC_KEEP_RUNNING;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_HasLastVisualKindBit26_fc);
        return SC_CONTINUE;
    case 5:
        frame->stepResults.b2 = ((const CheckThreatArguments *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Silevelcontrol__Gethumanshieldtarget() != 0 || frame->stepResults.b2) {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_BegForLifeState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6: {
        volatile SetAnimArguments *animArgs;
        ScriptImports.Pathfinder__Teleportboid(pSS->m_rThis, &frame->skPos);
        ScriptImports.Zactor__Setactorposdir(pSS->m_rThis, &frame->skPos, &frame->skDir);
        animArgs = (volatile SetAnimArguments *)pFrame->m_pNextVariables;
        animArgs->clip = (anim)(*(const u16 *)&Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed);
        animArgs->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7:
        ScriptImports.Dialog__Setdialogskipable(0);
        ScriptImports.Dialog__Sethmposbeforedialog(&frame->hmPos);
        ScriptImports.Dialog__Startdialog(
            pSS->m_rThis,
            Alllevels_Perceptionconverter_savedHitman,
            "/M00/Dialogue/SwingKingMeetHM/M00_SKMHM_",
            "SK",
            "HM");
        pSS->m_Flags &= (u16)~SC_KEEP_RUNNING;
        frame->giveCaseTime = ScriptImports.Engine__Gettime() + 5.0f;
    case 8:
    case 9:
dialog_loop:
        if (!ScriptImports.Dialog__Isplaying()) {
            goto dialog_done;
        }
        if (__ob_rt_check_timeout(pSS, 10)) {
            return 0.0f;
        }
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return 0.3f;
    case 13:
dialog_done:
        ((ModeArguments *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 11:
        if (!vars->flags.bits.b3) {
            if (ScriptImports.Item__Getlhanditem(pSS->m_rThis) != 0) {
                ScriptImports.Item__Sliplefthanditem(pSS->m_rThis);
            }
            if (ScriptImports.Item__Getrhanditem(pSS->m_rThis) != 0) {
                ScriptImports.Item__Sliprighthanditem(pSS->m_rThis);
            }
            if (frame->giveCaseTime < ScriptImports.Engine__Gettime() &&
                ScriptImports.Silevelcontrol__Isiteminhminventory(vars->briefcaseItem) != 0) {
                volatile GiveItemArguments *give;
                ScriptImports.Item__Setowner(pSS->m_rThis, vars->briefcaseItem);
                give = (volatile GiveItemArguments *)pFrame->m_pNextVariables;
                give->actor = pSS->m_rThis;
                give->item = vars->briefcaseItem;
                __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_AttachItemToRightHand_fc);
                return SC_CONTINUE;
            }
        }
        goto dialog_loop;
    case 12:
        frame->stepResults.b0 = ((const GiveItemArguments *)pFrame->m_pNextVariables)->result.b0;
        vars->flags.bits.b3 = 1;
        goto dialog_loop;
    case 14:
        vars->flags.bits.b1 = 1;
        frame->deadCheckTarget = vars->secretaryActor;
        if (!ScriptImports.Zactor__Isdead(frame->deadCheckTarget)) {
            SF.SendScriptCommand(vars->secretaryActor, MSG_m00_callsecretary, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 15)) {
                return 0.0f;
            }
        }
    case 15:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Swingking_BegForLifeState;
        __ob_rt_call_state(pSS, pFrame, 16, &__ob_rt_change_state);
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

void M00_Swingking_UnpackResources(ScriptState *pSS) {
}

void M00_Swingking_UnpackStaticResources(ScriptState *pSS) {
}
