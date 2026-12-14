#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Civilian.h"

#define M03_M03_OPERAACTORSTAGE_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 stageActorFlags; \
        struct { \
            u8 runToStage : 1; \
            u8 : 7; \
            s8 moveEnabled; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 object; \
    REF target3; \
    REF aimPartner; \
    REF stageController; \
    s32 heldItem; \
    REF stagePosition; \
    anim ambientIdle; \
    anim rifleToAmbient; \
    anim takeAim; \
    u8 unknown2B2[2];

typedef struct {
    M03_M03_OPERAACTORSTAGE_VARIABLES
} M03_M03_Operaactorstage_Variables;
typedef char check_m03_m03_operaactorstage_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_Variables) == 0x2b4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 position;
    REF foundMark;
    REF markArgument;
    REF mark;
    u8 unknown2C[12];
    v3 position2;
} M03_M03_Operaactorstage_ComputeAimPosition_Frame;
typedef char check_m03_m03_operaactorstage_computeaimposition_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_ComputeAimPosition_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad;
    u8 unknown16;
    u8 unknown17;
} M03_M03_Operaactorstage_root_enter_Frame;
typedef char check_m03_m03_operaactorstage_root_enter_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[2];
    u8 unknown17;
} M03_M03_Operaactorstage_WaitOnStageState_run_Frame;
typedef char check_m03_m03_operaactorstage_waitonstagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_WaitOnStageState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 sitResult;
    u8 unknown15[3];
    s32 walkResult;
} M03_M03_Operaactorstage_WalkToSeatState_run_Frame;
typedef char check_m03_m03_operaactorstage_walktoseatstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_WalkToSeatState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facedStage : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF returnMark;
    REF faceTarget;
    u8 unknown20[8];
    v3 aimPosition;
} M03_M03_Operaactorstage_AimRifleState_run_Frame;
typedef char check_m03_m03_operaactorstage_aimriflestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_AimRifleState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[8];
} M03_M03_Operaactorstage_ComeToStageState_run_Frame;
typedef char check_m03_m03_operaactorstage_cometostagestate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_ComeToStageState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 counter;
    u8 unknown15[3];
    const STATECONTROLLER *targetObject;
    const STATECONTROLLER *walkResult;
} M03_M03_Operaactorstage_ActBoysState_run_Frame;
typedef char check_m03_m03_operaactorstage_actboysstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_ActBoysState_run_Frame) == 0x20) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void Alllevels_Civilian_Imports(ScriptState *pSS);

const FUNCTIONCONTROLLER M03_M03_Operaactorstage_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_WalkToSeatState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_WalkToSeatState_run_fc;
const STATECONTROLLER M03_M03_Operaactorstage_WalkToSeatState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_StartFollowPathState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_StartFollowPathState_run_fc;
const STATECONTROLLER M03_M03_Operaactorstage_StartFollowPathState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_root_run_fc;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_WalkAndAimState_enter_fc;
const STATECONTROLLER M03_M03_Operaactorstage_WalkAndAimState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_LowerRifleState_run_fc;
const STATECONTROLLER M03_M03_Operaactorstage_LowerRifleState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_AimRifleState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_AimRifleState_run_fc;
const STATECONTROLLER M03_M03_Operaactorstage_AimRifleState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_LeaveStagePerceptionState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_LeaveStagePerceptionState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_ComeToStageState_run_fc;
const STATECONTROLLER M03_M03_Operaactorstage_ComeToStageState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_LeaveStageState_run_fc;
const STATECONTROLLER M03_M03_Operaactorstage_LeaveStageState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_ActBoysState_run_fc;
const STATECONTROLLER M03_M03_Operaactorstage_ActBoysState;
const STATECONTROLLER M03_M03_Operaactorstage_LeaveStagePerceptionState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_WaitOnStageState_run_fc;
const STATECONTROLLER M03_M03_Operaactorstage_WaitOnStageState;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_ComputeAimPosition_fc;
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_GetObject_fc;
const STATECONTROLLER M03_M03_Operaactorstage_root;
f32 M03_M03_Operaactorstage_root_enter(ScriptState *pSS);
f32 M03_M03_Operaactorstage_WalkToSeatState_enter(ScriptState *pSS);
f32 M03_M03_Operaactorstage_WalkToSeatState_run(ScriptState *pSS);
void M03_M03_Operaactorstage_Imports(ScriptState *pSS);
f32 M03_M03_Operaactorstage_StartFollowPathState_enter(ScriptState *pSS);
f32 M03_M03_Operaactorstage_StartFollowPathState_run(ScriptState *pSS);
void M03_M03_Operaactorstage_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operaactorstage_root_run(ScriptState *pSS);
f32 M03_M03_Operaactorstage_WalkAndAimState_enter(ScriptState *pSS);
void M03_M03_Operaactorstage_WalkAndAimState_on_evm03_walkandaim(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_WalkAndAimState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operaactorstage_LowerRifleState_run(ScriptState *pSS);
f32 M03_M03_Operaactorstage_AimRifleState_enter(ScriptState *pSS);
f32 M03_M03_Operaactorstage_AimRifleState_run(ScriptState *pSS);
f32 M03_M03_Operaactorstage_LeaveStagePerceptionState_enter(ScriptState *pSS);
f32 M03_M03_Operaactorstage_LeaveStagePerceptionState_destroy(ScriptState *pSS);
f32 M03_M03_Operaactorstage_ComeToStageState_run(ScriptState *pSS);
f32 M03_M03_Operaactorstage_LeaveStageState_run(ScriptState *pSS);
void M03_M03_Operaactorstage_ComeToStageState_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_ComeToStageState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_ComeToStageState_messages(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_ActBoysState_on_evm03_actboys(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Operaactorstage_ActBoysState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Operaactorstage_ActBoysState_run(ScriptState *pSS);
f32 M03_M03_Operaactorstage_WaitOnStageState_run(ScriptState *pSS);
f32 M03_M03_Operaactorstage_ComputeAimPosition(ScriptState *pSS);
f32 M03_M03_Operaactorstage_GetObject(ScriptState *pSS);
void M03_M03_Operaactorstage_StaticImports(ScriptState *pSS);
void M03_M03_Operaactorstage_Initialize(void);
void M03_M03_Operaactorstage_UnpackResources(ScriptState *pSS);
void M03_M03_Operaactorstage_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Operaactorstage_functions[] = {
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
    &M03_M03_Operaactorstage_ComputeAimPosition_fc,
};
static const STATECONTROLLER *const M03_M03_Operaactorstage_virtual_states[] = {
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
    &M03_M03_Operaactorstage_WalkToSeatState,
};
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_root_enter_fc = { M03_M03_Operaactorstage_root_enter, sizeof(M03_M03_Operaactorstage_root_enter_Frame), SC_LOCALS_SIZE(M03_M03_Operaactorstage_root_enter_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_WalkToSeatState_enter_fc = { M03_M03_Operaactorstage_WalkToSeatState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_WalkToSeatState_run_fc = { M03_M03_Operaactorstage_WalkToSeatState_run, sizeof(M03_M03_Operaactorstage_WalkToSeatState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaactorstage_WalkToSeatState_run_Frame, sitResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_StartFollowPathState_enter_fc = { M03_M03_Operaactorstage_StartFollowPathState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_StartFollowPathState_run_fc = { M03_M03_Operaactorstage_StartFollowPathState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_root_run_fc = { M03_M03_Operaactorstage_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_WalkAndAimState_enter_fc = { M03_M03_Operaactorstage_WalkAndAimState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_LowerRifleState_run_fc = { M03_M03_Operaactorstage_LowerRifleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_AimRifleState_enter_fc = { M03_M03_Operaactorstage_AimRifleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_AimRifleState_run_fc = { M03_M03_Operaactorstage_AimRifleState_run, sizeof(M03_M03_Operaactorstage_AimRifleState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaactorstage_AimRifleState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_LeaveStagePerceptionState_enter_fc = { M03_M03_Operaactorstage_LeaveStagePerceptionState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_LeaveStagePerceptionState_destroy_fc = { M03_M03_Operaactorstage_LeaveStagePerceptionState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_ComeToStageState_run_fc = { M03_M03_Operaactorstage_ComeToStageState_run, sizeof(M03_M03_Operaactorstage_ComeToStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaactorstage_ComeToStageState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_LeaveStageState_run_fc = { M03_M03_Operaactorstage_LeaveStageState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_ActBoysState_run_fc = { M03_M03_Operaactorstage_ActBoysState_run, sizeof(M03_M03_Operaactorstage_ActBoysState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaactorstage_ActBoysState_run_Frame, counter), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_WaitOnStageState_run_fc = { M03_M03_Operaactorstage_WaitOnStageState_run, sizeof(M03_M03_Operaactorstage_WaitOnStageState_run_Frame), SC_LOCALS_SIZE(M03_M03_Operaactorstage_WaitOnStageState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M03_M03_Operaactorstage_ComputeAimPosition_fc = { M03_M03_Operaactorstage_ComputeAimPosition, sizeof(M03_M03_Operaactorstage_ComputeAimPosition_Frame), SC_LOCALS_SIZE(M03_M03_Operaactorstage_ComputeAimPosition_Frame, foundMark), 0 };
typedef struct {
    LocalVarEntry header;
    REF object;
} M03_M03_Operaactorstage_GetObject_Frame;
typedef char check_m03_m03_operaactorstage_getobject_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_GetObject_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M03_M03_Operaactorstage_GetObject_fc = { M03_M03_Operaactorstage_GetObject, sizeof(M03_M03_Operaactorstage_GetObject_Frame), 0, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_root = { &M03_M03_Operaactorstage_root_run_fc, &M03_M03_Operaactorstage_root_enter_fc, 0, 0, M03_M03_Operaactorstage_functions, 1, 5, &Alllevels_Civilian_root, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_WalkToSeatState = { &M03_M03_Operaactorstage_WalkToSeatState_run_fc, &M03_M03_Operaactorstage_WalkToSeatState_enter_fc, 0, 0, M03_M03_Operaactorstage_functions, 2, 5, &M03_M03_Operaactorstage_root, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_StartFollowPathState = { &M03_M03_Operaactorstage_StartFollowPathState_run_fc, &M03_M03_Operaactorstage_StartFollowPathState_enter_fc, 0, 0, M03_M03_Operaactorstage_functions, 2, 5, &M03_M03_Operaactorstage_root, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_WalkAndAimState = { &SuspendState_run_fc, &M03_M03_Operaactorstage_WalkAndAimState_enter_fc, 0, M03_M03_Operaactorstage_WalkAndAimState_messages, M03_M03_Operaactorstage_functions, 3, 5, &M03_M03_Operaactorstage_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_LowerRifleState = { &M03_M03_Operaactorstage_LowerRifleState_run_fc, 0, 0, M03_M03_Operaactorstage_WalkAndAimState_messages, M03_M03_Operaactorstage_functions, 4, 5, &M03_M03_Operaactorstage_WalkAndAimState, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_AimRifleState = { &M03_M03_Operaactorstage_AimRifleState_run_fc, &M03_M03_Operaactorstage_AimRifleState_enter_fc, 0, M03_M03_Operaactorstage_WalkAndAimState_messages, M03_M03_Operaactorstage_functions, 4, 5, &M03_M03_Operaactorstage_WalkAndAimState, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_ComeToStageState = { &M03_M03_Operaactorstage_ComeToStageState_run_fc, 0, 0, M03_M03_Operaactorstage_ComeToStageState_messages, M03_M03_Operaactorstage_functions, 3, 5, &M03_M03_Operaactorstage_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_LeaveStageState = { &M03_M03_Operaactorstage_LeaveStageState_run_fc, 0, 0, M03_M03_Operaactorstage_ComeToStageState_messages, M03_M03_Operaactorstage_functions, 3, 5, &M03_M03_Operaactorstage_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_ActBoysState = { &M03_M03_Operaactorstage_ActBoysState_run_fc, 0, 0, M03_M03_Operaactorstage_ActBoysState_messages, M03_M03_Operaactorstage_functions, 3, 5, &M03_M03_Operaactorstage_LeaveStagePerceptionState, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_LeaveStagePerceptionState = { &SuspendState_run_fc, &M03_M03_Operaactorstage_LeaveStagePerceptionState_enter_fc, &M03_M03_Operaactorstage_LeaveStagePerceptionState_destroy_fc, M03_M03_Operaactorstage_ComeToStageState_messages, M03_M03_Operaactorstage_functions, 2, 5, &M03_M03_Operaactorstage_root, 0 };
const STATECONTROLLER M03_M03_Operaactorstage_WaitOnStageState = { &M03_M03_Operaactorstage_WaitOnStageState_run_fc, 0, 0, M03_M03_Operaactorstage_ComeToStageState_messages, M03_M03_Operaactorstage_functions, 3, 5, &M03_M03_Operaactorstage_LeaveStagePerceptionState, 0 };
static const SCRIPTIMPORT M03_M03_Operaactorstage_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M03_M03_Operaactorstage_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 lowerRifle : 1;
            u8 : 7;
            u8 aimsLeft;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 aimInterval;
    u8 unknown8[52];
} M03_M03_Operaactorstage_WalkAndAimState_Variables;
typedef char check_m03_m03_operaactorstage_walkandaimstate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_WalkAndAimState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 lowerRifle : 1;
            u8 : 7;
            u8 aimsLeft;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 aimInterval;
    f32 nextAimTime;
    u8 unknownC[48];
} M03_M03_Operaactorstage_LowerRifleState_Variables;
typedef char check_m03_m03_operaactorstage_lowerriflestate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_LowerRifleState_Variables) == 0x3c) ? 1 : -1];
typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 aimsLeft;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[4];
    f32 nextAimTime;
    u8 unknownC[48];
} M03_M03_Operaactorstage_AimRifleState_Variables;
typedef char check_m03_m03_operaactorstage_aimriflestate_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Operaactorstage_AimRifleState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M03_M03_Operaactorstage_WalkAndAimState_Variables walkAndAimState;
    M03_M03_Operaactorstage_LowerRifleState_Variables lowerRifleState;
    M03_M03_Operaactorstage_AimRifleState_Variables aimRifleState;
    Alllevels_Civilian_StateVariables inherited;
} M03_M03_Operaactorstage_StateVariables;

const SCRIPTCREATOR __ob_script_M03_M03_Operaactorstage = {
    "M03_M03_Operaactorstage",
    sizeof(M03_M03_Operaactorstage_Variables),
    sizeof(M03_M03_Operaactorstage_StateVariables),
    &M03_M03_Operaactorstage_root,
    &__ob_script_Alllevels_Civilian,
    M03_M03_Operaactorstage_virtual_states,
    M03_M03_Operaactorstage_ProcessMessage,
    M03_M03_Operaactorstage_Initialize,
    M03_M03_Operaactorstage_statics,
    M03_M03_Operaactorstage_Imports,
    M03_M03_Operaactorstage_StaticImports,
    M03_M03_Operaactorstage_UnpackResources,
    M03_M03_Operaactorstage_UnpackStaticResources,
    M03_M03_Operaactorstage_properties
};



typedef union {
    LocalVarEntry header;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
} M03_M03_Operaactorstage_root_enter_Children;

f32 M03_M03_Operaactorstage_root_enter(ScriptState *pSS) {
    Alllevels_Human_AttachItemToRightHand_Frame *next;
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_root_enter_Frame *frame;
    LocalVarEntry *child;
    s16 anim;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operaactorstage_root_enter_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operaactorstage_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaactorstage_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->ambientIdle = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Ambient_Actor");
        pScriptVariables->rifleToAmbient = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Rifle_To_Ambient_Actor");
        anim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Take_Aim_Actor");
        pScriptVariables->moveEnabled = 1;
        pScriptVariables->takeAim = anim;
        pScriptVariables->runToStage = 0;
        if (pScriptVariables->heldItem != 0) {
            next = (Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables;
            next->actor = pSS->m_rThis;
            next->item = pScriptVariables->heldItem;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_AttachItemToRightHand_fc);
            return SC_CONTINUE;
        }
set_stage_idle_state:
        pScriptVariables->civilianPerception = 0;
        pScriptVariables->armedResponse = 0;
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        break;
    case 3:
        frame->frameFlags = (frame->frameFlags & ~1) | (*(volatile u8 *)&((Alllevels_Human_AttachItemToRightHand_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        goto set_stage_idle_state;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operaactorstage_WalkToSeatState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operaactorstage_WalkToSeatState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M03_M03_Operaactorstage_WalkToSeatState_run_Children;

f32 M03_M03_Operaactorstage_WalkToSeatState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_WalkToSeatState_run_Frame *frame;
    volatile M03_M03_Operaactorstage_WalkToSeatState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operaactorstage_WalkToSeatState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Operaactorstage_WalkToSeatState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operaactorstage_WalkToSeatState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaactorstage_WalkToSeatState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M03_M03_Operaactorstage_Variables *variables = pScriptVariables;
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

void M03_M03_Operaactorstage_Imports(ScriptState *pSS) {
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Civilian_Imports(pSS);
    SF.Input(&pScriptVariables->object, sizeof(pScriptVariables->object));
    SF.Input(&pScriptVariables->stagePosition, sizeof(pScriptVariables->stagePosition));
    SF.Input(&pScriptVariables->stageController, sizeof(pScriptVariables->stageController));
    SF.Input(&pScriptVariables->heldItem, sizeof(pScriptVariables->heldItem));
    SF.Input(&pScriptVariables->target3, sizeof(pScriptVariables->target3));
    SF.Input(&pScriptVariables->aimPartner, sizeof(pScriptVariables->aimPartner));
}

f32 M03_M03_Operaactorstage_StartFollowPathState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operaactorstage_StartFollowPathState_run(ScriptState *pSS) {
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
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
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

void M03_M03_Operaactorstage_on_evm03_actorgobackyouarelate(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operaactorstage_WalkToSeatState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operaactorstage_on_evm03_actorleavestage(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operaactorstage_LeaveStageState;
        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operaactorstage_on_evm03_cometostage(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_cometostage_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        pScriptVariables->runToStage = payload->runToStage;
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operaactorstage_ComeToStageState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operaactorstage_on_evm03_cometostageagain(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operaactorstage_ComeToStageState;
        __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operaactorstage_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_cometostage:
        M03_M03_Operaactorstage_on_evm03_cometostage(pSS, msg, pData);
        return;
    case MSG_evm03_actorgobackyouarelate:
        M03_M03_Operaactorstage_on_evm03_actorgobackyouarelate(pSS, msg, pData);
        return;
    case MSG_evm03_actorleavestage:
        M03_M03_Operaactorstage_on_evm03_actorleavestage(pSS, msg, pData);
        return;
    case MSG_evm03_cometostageagain:
        M03_M03_Operaactorstage_on_evm03_cometostageagain(pSS, msg, pData);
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

f32 M03_M03_Operaactorstage_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(M03_M03_Operaactorstage_root_enter_Frame));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operaactorstage_root_enter_fc);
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

f32 M03_M03_Operaactorstage_WalkAndAimState_enter(ScriptState *pSS) {
    typedef struct SC_GCC_LAYOUT {
        u8 civilianVariables[SC_MEMBER_OFFSET(M03_M03_Operaactorstage_Variables, stageActorFlags)];
        u32 runToStage : 1;
        u32 : 7;
        s8 act;
        u8 : 8;
        u8 : 8;
        REF aimMark;
        REF backstageTarget;
        REF aimPartner;
        REF stageController;
        s32 startBehaviour;
        REF stagePosition;
        anim ambientIdle;
        anim rifleToAmbient;
        anim takeAim;
        u8 : 8;
        u8 : 8;
    } ActorStageVariables;
    typedef struct SC_GCC_LAYOUT {
        u32 lowerRifle : 1;
        u32 : 7;
        s8 aimsLeft;
        u8 : 8;
        u8 : 8;
        f32 aimInterval;
        f32 nextAimTime;
        u8 unused[0x30];
    } ActorStageStateVariables;
    typedef char check_actor_stage_variables[(sizeof(void *) != 4 ||
                                                 (sizeof(ActorStageVariables) == 0x2B4 && sizeof(ActorStageStateVariables) == 0x3C))
            ? 1
            : -1];
    enum { FirstAct = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const ActorStageVariables *variables;
    ActorStageStateVariables *state;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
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
        state->lowerRifle = 1;
        if (variables->act == FirstAct) {
            state->aimsLeft = 3;
            state->aimInterval = 15.0f;
        } else {
            state->aimsLeft = 1;
            state->aimInterval = 2.0f;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operaactorstage_LowerRifleState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Operaactorstage_WalkAndAimState_on_evm03_walkandaim(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->aimPartner == 0) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operaactorstage_AimRifleState;
        __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M03_M03_Operaactorstage_WalkAndAimState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_walkandaim:
        M03_M03_Operaactorstage_WalkAndAimState_on_evm03_walkandaim(pSS, msg, pData);
        return;
    }
    M03_M03_Operaactorstage_ComeToStageState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operaactorstage_LowerRifleState_run_Children;

f32 M03_M03_Operaactorstage_LowerRifleState_run(ScriptState *pSS) {
    typedef struct SC_GCC_LAYOUT {
        u32 lowerRifle : 1;
        u32 : 7;
        s8 aimsLeft;
        u8 : 8;
        u8 : 8;
        f32 aimInterval;
        f32 nextAimTime;
        u8 unused[0x30];
    } ActorStageStateVariables;
    enum { PlayOnce = 1 };
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M03_M03_Operaactorstage_Variables *variables;
    ActorStageStateVariables *state;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operaactorstage_LowerRifleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaactorstage_LowerRifleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (state->lowerRifle) {
            state->lowerRifle = 0;
            {
                volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
                args->clip = variables->rifleToAmbient;
                args->playbackMode = PlayOnce;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
            return SC_CONTINUE;
        case 2:
            state->nextAimTime = ScriptImports.Engine__Gettime() + state->aimInterval;
        }
        {
            volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *args = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
            args->clip = variables->ambientIdle;
            args->playbackMode = PlayOnce;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 3:
        if (variables->aimPartner != 0 && state->nextAimTime < ScriptImports.Engine__Gettime()) {
            if (state->aimsLeft > 0) {
                if (variables->aimPartner != 0) {
                    SF.SendScriptCommand(variables->aimPartner, MSG_evm03_walkandaim, NULL, pSS->m_rThis);
                    if (__ob_rt_check_timeout(pSS, 4)) {
                        return 0.0f;
                    }
                }
            case 4:
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operaactorstage_AimRifleState;
                __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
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

f32 M03_M03_Operaactorstage_AimRifleState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_AimRifleState_Variables *pStateVariables;

    pFrame = __ob_rt_frame(pSS);
    pStateVariables = pSS->m_pStateVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pStateVariables->aimsLeft = pStateVariables->aimsLeft - 1;
        pStateVariables->flag0_0 = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    M03_M03_Operaactorstage_ComputeAimPosition_Frame M03_M03_Operaactorstage_ComputeAimPosition;
    M03_M03_Operaactorstage_GetObject_Frame M03_M03_Operaactorstage_GetObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operaactorstage_AimRifleState_run_Children;

f32 M03_M03_Operaactorstage_AimRifleState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } PlaybackArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 facedStage : 1;
        u8 : 7;
        REF returnMark;
        REF faceTarget;
        ScriptArgumentWord returnResult;
        ScriptArgumentWord moveResult;
        v3 aimPosition;
    } AimFrame;
    typedef struct {
        LocalVarEntry header;
        v3 position;
    } PositionResult;
    typedef struct {
        LocalVarEntry header;
        REF object;
    } ObjectResult;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        const FUNCTIONCONTROLLER *followUp;
        v3 destination;
    } MoveArguments;
    typedef struct {
        LocalVarEntry header;
        u8 faced : 1;
        u8 : 7;
        u8 instant : 1;
        u8 : 7;
        f32 tolerance;
        REF target;
    } FaceArguments;
    typedef char check_stage_aim_layout[(sizeof(void *) != 4 ||
                                            (sizeof(AimFrame) == 0x34 && sizeof(PositionResult) == 0x20 && sizeof(ObjectResult) == 0x18 &&
                                                sizeof(MoveArguments) == 0x28 && sizeof(FaceArguments) == 0x20 &&
                                                sizeof(PlaybackArguments) == 0x1C && sizeof(ApproachArguments) == 0x24))
            ? 1
            : -1];
    enum { FaceObject = 50,
        MinimumFrameSize = sizeof(M03_M03_Operaactorstage_AimRifleState_run_Children),
        PlayOnce = 1 };
    const f32 nextAimDelay = 60.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M03_M03_Operaactorstage_Variables *variables;
    M03_M03_Operaactorstage_AimRifleState_Variables *state;
    u16 frameSize = MinimumFrameSize;

    pFrame = __ob_rt_frame(pSS);
    volatile AimFrame *vframe = (volatile AimFrame *)pFrame;
    AimFrame *frame = (AimFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
    state = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (frameSize < SC_VIRTUAL_FUNCTION(pSS, FaceObject)->m_lInputSize) {
            frameSize = SC_VIRTUAL_FUNCTION(pSS, FaceObject)->m_lInputSize;
        }
        child = SF.Alloc(frameSize);
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operaactorstage_ComputeAimPosition_fc);
        return SC_CONTINUE;
    case 3:
        vframe->aimPosition = ((const PositionResult *)pFrame->m_pNextVariables)->position;
        ((volatile MoveArguments *)pFrame->m_pNextVariables)->destination = vframe->aimPosition;
        ((volatile MoveArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        vframe->moveResult = ((const MoveArguments *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 5, &M03_M03_Operaactorstage_GetObject_fc);
        return SC_CONTINUE;
    case 5:
        frame->faceTarget = ((const ObjectResult *)pFrame->m_pNextVariables)->object;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->target = vframe->faceTarget;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->instant = 0;
        ((volatile FaceArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, SC_VIRTUAL_FUNCTION(pSS, FaceObject));
        return SC_CONTINUE;
    case 4:
        vframe->facedStage = ((const FaceArguments *)pFrame->m_pNextVariables)->faced;
        ((volatile PlaybackArguments *)pFrame->m_pNextVariables)->clip = variables->rifleToAmbient;
        ((volatile PlaybackArguments *)pFrame->m_pNextVariables)->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 6:
        ((volatile PlaybackArguments *)pFrame->m_pNextVariables)->clip = variables->takeAim;
        ((volatile PlaybackArguments *)pFrame->m_pNextVariables)->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 1.0f;
    case 8:
        ((volatile PlaybackArguments *)pFrame->m_pNextVariables)->clip = variables->rifleToAmbient;
        ((volatile PlaybackArguments *)pFrame->m_pNextVariables)->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 9:
        ((volatile PlaybackArguments *)pFrame->m_pNextVariables)->clip = variables->ambientIdle;
        ((volatile PlaybackArguments *)pFrame->m_pNextVariables)->mode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    case 10:
        __ob_rt_call(pSS, pFrame, 12, &M03_M03_Operaactorstage_GetObject_fc);
        return SC_CONTINUE;
    case 12:
        frame->returnMark = ((const ObjectResult *)pFrame->m_pNextVariables)->object;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->target = vframe->returnMark;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile ApproachArguments *)pFrame->m_pNextVariables)->runFollowUp = 1;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 11:
        frame->returnResult = ((volatile ApproachArguments *)pFrame->m_pNextVariables)->result;
        state->nextAimTime = ScriptImports.Engine__Gettime() + nextAimDelay;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operaactorstage_LowerRifleState;
        __ob_rt_call_state(pSS, pFrame, 13, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 13:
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

f32 M03_M03_Operaactorstage_LeaveStagePerceptionState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Operaactorstage_LeaveStageState;
        pScriptVariables->perception.type = ePerceptionType_Sound_FootStep;
        pScriptVariables->perception.level = eInterestlevel_Interesting;
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operaactorstage_LeaveStagePerceptionState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if ((u32)pScriptVariables->perception.level < eInterestlevel_Strange) {
            pScriptVariables->perception.level = eInterestlevel_Neutral;
            pScriptVariables->perception.type = ePerceptionType_InterestPoint;
        }
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operaactorstage_ComeToStageState_run_Children;

f32 M03_M03_Operaactorstage_ComeToStageState_run(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord runResult;
        ScriptArgumentWord walkResult;
    } WalkOnFrame;
    typedef char check_walk_on_layout[(sizeof(void *) != 4 ||
                                          (sizeof(WalkOnFrame) == 0x1C && sizeof(ApproachArguments) == 0x24))
            ? 1
            : -1];
    const f32 runDistance = 500.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    const M03_M03_Operaactorstage_Variables *variables;
    REF arrivedActor;

    pFrame = __ob_rt_frame(pSS);
    volatile WalkOnFrame *vframe = (volatile WalkOnFrame *)pFrame;
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operaactorstage_ComeToStageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaactorstage_ComeToStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->runToStage && runDistance < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, variables->stagePosition)) {
            {
                volatile Alllevels_Basefunc_RunToWaypoint_Frame *args = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = variables->stagePosition;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        } else {
            {
                volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
                args->target = variables->stagePosition;
                args->followUp = NULL;
                args->runFollowUp = 1;
            }
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        }
    case 2:
        vframe->runResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
arrived:
        arrivedActor = pSS->m_rThis;
        SF.SendScriptCommand(variables->stageController, MSG_evm03_actorarrived, &arrivedActor, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.0f;
    case 3:
        vframe->walkResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        goto arrived;
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operaactorstage_WaitOnStageState;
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

f32 M03_M03_Operaactorstage_LeaveStageState_run(ScriptState *pSS) {
    u32 messageData;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 resume2;
    u32 self;
    M03_M03_Operaactorstage_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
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
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operaactorstage_StartFollowPathState;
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

void M03_M03_Operaactorstage_ComeToStageState_on_evm03_rehearsal(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_rehearsal_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->moveEnabled = payload->moveEnabled;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operaactorstage_ActBoysState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Operaactorstage_ComeToStageState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    M03_M03_Operaactorstage_Variables *pScriptVariables = pSS->m_pScriptVariables;
    u32 messageData;
    u32 self;

    if ((u32)payload->level >= eInterestlevel_Strange) {
        self = pSS->m_rThis;
        messageData = self;
        SF.SendScriptCommand(pScriptVariables->stageController, MSG_evm03_tellalltoleavestage, &messageData, self);
    }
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

void M03_M03_Operaactorstage_ComeToStageState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_rehearsal:
        M03_M03_Operaactorstage_ComeToStageState_on_evm03_rehearsal(pSS, msg, pData);
        return;
    case MSG_perception:
        M03_M03_Operaactorstage_ComeToStageState_on_perception(pSS, msg, pData);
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

void M03_M03_Operaactorstage_ActBoysState_on_evm03_actboys(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Operaactorstage_WalkAndAimState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Operaactorstage_ActBoysState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_actboys:
        M03_M03_Operaactorstage_ActBoysState_on_evm03_actboys(pSS, msg, pData);
        return;
    }
    M03_M03_Operaactorstage_ComeToStageState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    M03_M03_Operaactorstage_GetObject_Frame M03_M03_Operaactorstage_GetObject;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operaactorstage_ActBoysState_run_Children;

f32 M03_M03_Operaactorstage_ActBoysState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M03_M03_Operaactorstage_ActBoysState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M03_M03_Operaactorstage_ActBoysState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operaactorstage_ActBoysState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaactorstage_ActBoysState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Operaactorstage_GetObject_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkResult = (const STATECONTROLLER *)((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        vframe->counter = 0;
    case 4:
    case 7:
loop_check:
        if ((s8)vframe->counter < 0xA) {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = (sptr)NULL;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 8:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operaactorstage_LeaveStageState;
        __ob_rt_call_state(pSS, pFrame, 9, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        vframe->targetObject = (const STATECONTROLLER *)((M03_M03_Operaactorstage_GetObject_Frame *)pFrame->m_pNextVariables)->object;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)vframe->targetObject;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 5:
    case 6:
        vframe->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto loop_check;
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
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Operaactorstage_WaitOnStageState_run_Children;

f32 M03_M03_Operaactorstage_WaitOnStageState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_WaitOnStageState_run_Frame *frame;
    const volatile M03_M03_Operaactorstage_WaitOnStageState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operaactorstage_WaitOnStageState_run_Frame *)pFrame;
    vframe = (const volatile M03_M03_Operaactorstage_WaitOnStageState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operaactorstage_WaitOnStageState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaactorstage_WaitOnStageState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->counter = 0;
    case 2:
    case 5:
loop_check:
        if ((s8)vframe->counter < 0x14) {
            ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
            return SC_CONTINUE;
        }
    case 6:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Operaactorstage_LeaveStageState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    case 4:
        frame->counter = vframe->counter + 1;
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
        goto loop_check;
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

f32 M03_M03_Operaactorstage_ComputeAimPosition(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        v3 aimPosition;
        REF foundMark;
        REF markArgument;
        REF mark;
        v3 direction;
        v3 position;
    } AimPositionFrame;
    typedef struct {
        LocalVarEntry header;
        REF object;
    } ObjectResult;
    typedef char check_aim_position_layout[(sizeof(void *) != 4 ||
                                               (sizeof(AimPositionFrame) == 0x44 && sizeof(ObjectResult) == 0x18))
            ? 1
            : -1];
    const f32 aimDistance = 350.0f;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    AimPositionFrame *aim;
    volatile AimPositionFrame *frame;

    pFrame = __ob_rt_frame(pSS);
    aim = (AimPositionFrame *)pFrame;
    frame = aim;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Operaactorstage_GetObject_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Operaactorstage_GetObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M03_M03_Operaactorstage_GetObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->foundMark = ((const ObjectResult *)pFrame->m_pNextVariables)->object;
        frame->markArgument = frame->foundMark;
        frame->mark = frame->markArgument;
        ScriptImports.Zgeom__Getposdir(frame->mark, &aim->position, &aim->direction);
        ScriptImports.Math__Vscalar(&aim->direction, &aim->direction, aimDistance);
        ScriptImports.Math__Vneg(&aim->direction);
        ScriptImports.Math__Vadd(&aim->position, &aim->position, &aim->direction);
        aim->aimPosition = frame->position;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Operaactorstage_GetObject(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Operaactorstage_GetObject_Frame *frame;
    M03_M03_Operaactorstage_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Operaactorstage_GetObject_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->object = pScriptVariables->object;
    }
    return __ob_rt_return(pSS);
}

void M03_M03_Operaactorstage_StaticImports(ScriptState *pSS) {
}

void M03_M03_Operaactorstage_Initialize(void) {
}

void M03_M03_Operaactorstage_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Operaactorstage_UnpackStaticResources(ScriptState *pSS) {
}
