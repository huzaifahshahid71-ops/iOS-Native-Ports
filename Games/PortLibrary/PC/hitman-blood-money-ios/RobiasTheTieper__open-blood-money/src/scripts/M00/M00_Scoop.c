#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M00_SCOOP_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        s32 scoopFlags; \
        struct { \
            u8 blowjobStarted : 1; \
            u8 perceivedHitman : 1; \
            u8 preparingShot : 1; \
            u8 : 5; \
            s8 outroIndex; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state4NextState; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    state3NextState; \
    REF showScript; \
    REF demoWeapon; \
    REF weaponSpawnPoint; \
    REF targetActor; \
    anim idleClip; \
    anim shootClip; \
    anim talkUbClip; \
    u8 unknown2FE[2]; \
    REF troopList;

typedef struct {
    M00_SCOOP_VARIABLES
} M00_Scoop_Variables;
typedef char check_m00_scoop_variables[(sizeof(void *) != 4 || sizeof(M00_Scoop_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} M00_Scoop_AdjustFinalPerceptionLevel_Frame;
typedef char check_m00_scoop_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M00_Scoop_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} M00_Scoop_AdjustSoundPerceptionLevel_Frame;
typedef char check_m00_scoop_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M00_Scoop_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechResult;
    ZSC_EVENT unknown18;
} M00_Scoop_SearchAreaState_run_Frame;
typedef char check_m00_scoop_searchareastate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Scoop_SearchAreaState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M00_Scoop_PlayEnjoySpeech_Frame;
typedef char check_m00_scoop_playenjoyspeech_frame[(sizeof(void *) != 4 || sizeof(M00_Scoop_PlayEnjoySpeech_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M00_Scoop_WalkToWaypointState_run_Frame;
typedef char check_m00_scoop_walktowaypointstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Scoop_WalkToWaypointState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkToWaypointResult;
} M00_Scoop_WalkToWaypointTenseState_run_Frame;
typedef char check_m00_scoop_walktowaypointtensestate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Scoop_WalkToWaypointTenseState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 flag14_4 : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s16 putDownFrame;
    s16 shootFrame1;
    s16 shootFrame2;
    s16 shootFrame3;
    s32 speechResult;
    REF savedWeaponTemplate;
    REF restoredTemplate;
    REF copyWeaponDst;
    REF copySpawnDst;
} M00_Scoop_ShootState_run_Frame;
typedef char check_m00_scoop_shootstate_run_frame[(sizeof(void *) != 4 || sizeof(M00_Scoop_ShootState_run_Frame) == 0x34) ? 1 : -1];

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
extern const STATECONTROLLER Alllevels_Civilian_RunToDisturbanceState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToSuspiciousSound_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_WarnAboutTrespassing_fc;
extern const STATECONTROLLER Alllevels_Civilian_ReactToFootstepsState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToInterestingNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_F154_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakStandDown_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_SpeakTrespassWarning_fc;
extern const STATECONTROLLER Alllevels_Civilian_IdleState;
extern const STATECONTROLLER Alllevels_Civilian_PerceptionReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPoster_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToPerceivedThreat_fc;
extern const STATECONTROLLER Alllevels_Civilian_ThreatReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_RespondToNotoriety_fc;
extern const FUNCTIONCONTROLLER Alllevels_Civilian_ReactToBodyFound_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskHitmanState;
extern const STATECONTROLLER Alllevels_Guard_WalkToBodyToBagState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_FinishQuartersTask_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_DenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_root_enter_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToPerceivedEvent_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakWarningForPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetupFriskOperation_fc;
extern const STATECONTROLLER Alllevels_Guard_FriskSearchState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_InvestigateDistractionSound_fc;
extern const STATECONTROLLER Alllevels_Guard_KeyholeReactionState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RespondToTrespassingHitman_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PutAwaySecurityDevice_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToVisibleBody_fc;
extern const STATECONTROLLER Alllevels_Guard_WalkToSuitcasePlaceState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_MoveToWarnedActor_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_OnFriskWeaponWaitFailed_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_PlayFriskOkAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_EnterIdle_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StartFrisk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleItemPickedUp_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_RecoverFromUnconsciousness_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleFriskFailure_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_AfterFriskTurn_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakTrespassWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWithGunWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskOk_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ShouldDenyAccess_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskStart_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandlePickedUpProjectileWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToIntrusion_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskConfiscate_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakFriskWontStandStillWarning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_StoreConfiscatedWeapon_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportDeadBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReportCorpseVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_ReactToDroppedWeapon_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Guard;
extern const STATECONTROLLER Alllevels_Guard_root;
extern const STATECONTROLLER Alllevels_Guard_StoreHeldWeaponState;
extern const STATECONTROLLER Alllevels_Guard_DeliverItemToStorageState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomFriendlyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetReactionLevels_fc;
extern const STATECONTROLLER Alllevels_Guard_NotorietyResponseState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleSurrenderWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromRightHand_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SpeakSeeBody_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PressButton_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_BeforeItemPickup_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayRandomSpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_SearchAroundCovers_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomAngryMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SetRandomHappyMood_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
extern sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M00_Scoop_SearchAreaState_enter_fc;
const FUNCTIONCONTROLLER M00_Scoop_SearchAreaState_destroy_fc;
const FUNCTIONCONTROLLER M00_Scoop_SearchAreaState_run_fc;
const STATECONTROLLER M00_Scoop_SearchAreaState;
const FUNCTIONCONTROLLER M00_Scoop_root_enter_fc;
const FUNCTIONCONTROLLER M00_Scoop_EnjoyShowState_enter_fc;
const FUNCTIONCONTROLLER M00_Scoop_EnjoyShowState_destroy_fc;
const FUNCTIONCONTROLLER M00_Scoop_EnjoyShowState_run_fc;
const STATECONTROLLER M00_Scoop_EnjoyShowState;
const FUNCTIONCONTROLLER M00_Scoop_WalkToWaypointState_enter_fc;
const FUNCTIONCONTROLLER M00_Scoop_WalkToWaypointState_run_fc;
const STATECONTROLLER M00_Scoop_WalkToWaypointState;
const FUNCTIONCONTROLLER M00_Scoop_WalkToWaypointTenseState_enter_fc;
const FUNCTIONCONTROLLER M00_Scoop_WalkToWaypointTenseState_run_fc;
const STATECONTROLLER M00_Scoop_WalkToWaypointTenseState;
const FUNCTIONCONTROLLER M00_Scoop_OnFleeStarted_fc;
const FUNCTIONCONTROLLER M00_Scoop_ReactToSuspiciousPerception_fc;
const FUNCTIONCONTROLLER M00_Scoop_ReactToThreateningPerception_fc;
const FUNCTIONCONTROLLER M00_Scoop_AdjustSoundPerceptionLevel_fc;
const FUNCTIONCONTROLLER M00_Scoop_AdjustFinalPerceptionLevel_fc;
const FUNCTIONCONTROLLER M00_Scoop_SpeakAttackingPain_fc;
const FUNCTIONCONTROLLER M00_Scoop_PlayRelaxedStandAnimation_fc;
const FUNCTIONCONTROLLER M00_Scoop_PlayEnjoySpeech_fc;
const FUNCTIONCONTROLLER M00_Scoop_PlayRandomTalkGesture_fc;
const FUNCTIONCONTROLLER M00_Scoop_PlayTalkingAnimation_fc;
const FUNCTIONCONTROLLER M00_Scoop_root_run_fc;
const STATECONTROLLER M00_Scoop_root;
const FUNCTIONCONTROLLER M00_Scoop_ShootState_enter_fc;
const FUNCTIONCONTROLLER M00_Scoop_ShootState_destroy_fc;
const FUNCTIONCONTROLLER M00_Scoop_ShootState_run_fc;
const STATECONTROLLER M00_Scoop_ShootState;
const FUNCTIONCONTROLLER M00_Scoop_PrepareShootState_enter_fc;
const FUNCTIONCONTROLLER M00_Scoop_PrepareShootState_run_fc;
const STATECONTROLLER M00_Scoop_PrepareShootState;
f32 M00_Scoop_SearchAreaState_enter(ScriptState *pSS);
f32 M00_Scoop_SearchAreaState_destroy(ScriptState *pSS);
void M00_Scoop_SearchAreaState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Scoop_SearchAreaState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Scoop_SearchAreaState_run(ScriptState *pSS);
f32 M00_Scoop_root_enter(ScriptState *pSS);
f32 M00_Scoop_EnjoyShowState_enter(ScriptState *pSS);
f32 M00_Scoop_EnjoyShowState_destroy(ScriptState *pSS);
f32 M00_Scoop_EnjoyShowState_run(ScriptState *pSS);
f32 M00_Scoop_WalkToWaypointState_enter(ScriptState *pSS);
f32 M00_Scoop_WalkToWaypointState_run(ScriptState *pSS);
f32 M00_Scoop_WalkToWaypointTenseState_enter(ScriptState *pSS);
f32 M00_Scoop_WalkToWaypointTenseState_run(ScriptState *pSS);
void M00_Scoop_Imports(ScriptState *pSS);
void M00_Scoop_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Scoop_on_m00_scoopshoot(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Scoop_on_m00_startblowjob(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Scoop_on_m00_stopblowjob(ScriptState *pSS, ZMSG msg, void *pData);
void M00_Scoop_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Scoop_OnFleeStarted(ScriptState *pSS);
f32 M00_Scoop_ReactToSuspiciousPerception(ScriptState *pSS);
f32 M00_Scoop_ReactToThreateningPerception(ScriptState *pSS);
f32 M00_Scoop_AdjustSoundPerceptionLevel(ScriptState *pSS);
f32 M00_Scoop_AdjustFinalPerceptionLevel(ScriptState *pSS);
void M00_Scoop_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M00_Scoop_SpeakAttackingPain(ScriptState *pSS);
f32 M00_Scoop_PlayRelaxedStandAnimation(ScriptState *pSS);
f32 M00_Scoop_PlayEnjoySpeech(ScriptState *pSS);
f32 M00_Scoop_PlayRandomTalkGesture(ScriptState *pSS);
f32 M00_Scoop_PlayTalkingAnimation(ScriptState *pSS);
f32 M00_Scoop_root_run(ScriptState *pSS);
void M00_Scoop_StaticImports(ScriptState *pSS);
void M00_Scoop_Initialize(void);
f32 M00_Scoop_ShootState_enter(ScriptState *pSS);
f32 M00_Scoop_ShootState_destroy(ScriptState *pSS);
f32 M00_Scoop_ShootState_run(ScriptState *pSS);
f32 M00_Scoop_PrepareShootState_enter(ScriptState *pSS);
f32 M00_Scoop_PrepareShootState_run(ScriptState *pSS);
void M00_Scoop_UnpackResources(ScriptState *pSS);
void M00_Scoop_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M00_Scoop_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &Alllevels_Civilian_ReactToStrangePerception_fc,
    &M00_Scoop_ReactToSuspiciousPerception_fc,
    &M00_Scoop_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &M00_Scoop_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M00_Scoop_AdjustFinalPerceptionLevel_fc,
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
    &Alllevels_Guard_RecoverFromUnconsciousness_fc,
    &Alllevels_Basefunc_OnKnockedUnconscious_fc,
    &Alllevels_Basefunc_PrepareForDeath_fc,
    &Alllevels_Basefunc_HandleDeath_fc,
    &Alllevels_Human_StartHurtReaction_fc,
    &Alllevels_Basefunc_StartEventCameraWithPosition_fc,
    &Alllevels_Basefunc_SendDelayedMessageInFork_fc,
    &Alllevels_Human_SetDefaultSitAnimations_fc,
    &Alllevels_Guard_SetRandomMood_fc,
    &Alllevels_Guard_SetRandomFriendlyMood_fc,
    &Alllevels_Human_SetRandomHappyMood_fc,
    &Alllevels_Human_SetRandomAngryMood_fc,
    &Alllevels_Human_SetRandomDistressedMood_fc,
    &Alllevels_Human_SetRandomAnxiousMood_fc,
    &Alllevels_Human_IsActorBeingPushed_fc,
    &M00_Scoop_PlayTalkingAnimation_fc,
    &M00_Scoop_PlayRandomTalkGesture_fc,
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
    &Alllevels_Guard_HandlePickedUpWeapon_fc,
    &Alllevels_Human_HandleLargeWeaponPickup_fc,
    &Alllevels_Guard_ReactToDroppedWeapon_fc,
    &Alllevels_Guard_HandlePickedUpProjectileWeapon_fc,
    &Alllevels_Human_HandleWeaponPickup_fc,
    &Alllevels_Guard_HandleItemPickedUp_fc,
    &Alllevels_Human_BeforeItemPickup_fc,
    &Alllevels_Human_RetrieveItem_fc,
    &Alllevels_Human_SpeakSeeBody_fc,
    &Alllevels_Civilian_SpeakSeeCorpse_fc,
    &Alllevels_Guard_ReportDeadBody_fc,
    &Alllevels_Guard_ReportCorpseVisible_fc,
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
    &M00_Scoop_OnFleeStarted_fc,
    &Alllevels_Human_OnFleeEnded_fc,
    &Alllevels_Human_HolsterWeaponBeforeHiding_fc,
    &Alllevels_Human_HolsterWeaponBeforeMovingToHide_fc,
    &Alllevels_Civilian_F154_fc,
    &Alllevels_Human_BeforeSpeakingToTarget_fc,
    &Alllevels_Human_AfterSpeakingToTarget_fc,
    &Alllevels_Human_StartDialogue_fc,
    &Alllevels_Human_F158_fc,
    &Alllevels_Human_PlayRandomSpeechLine_fc,
    &M00_Scoop_PlayRelaxedStandAnimation_fc,
    &Alllevels_Civilian_SpeakWarning_fc,
    &Alllevels_Civilian_SpeakSuspiciousHitmanBehavior_fc,
    &Alllevels_Civilian_SpeakThreateningHitmanBehavior_fc,
    &Alllevels_Guard_ReactToIntrusion_fc,
    &Alllevels_Civilian_SpeakStandDown_fc,
    &Alllevels_Civilian_SpeakTrespassWarning_fc,
    &Alllevels_Civilian_ReactToBodyFound_fc,
    &Alllevels_Civilian_ShouldReactToVisibleWeapon_fc,
    &Alllevels_Guard_ReactToPerceivedEvent_fc,
    &Alllevels_Guard_ReactToVisibleBody_fc,
    &Alllevels_Civilian_RespondToSuspiciousSound_fc,
    &Alllevels_Guard_SpeakWarningForPerceptionLevel_fc,
    &Alllevels_Guard_InvestigateDistractionSound_fc,
    &Alllevels_Civilian_WarnAboutTrespassing_fc,
    &Alllevels_Civilian_F175_fc,
    &Alllevels_Civilian_ReactToInterestingNotoriety_fc,
    &Alllevels_Civilian_ReactToPerceivedThreat_fc,
    &Alllevels_Civilian_PlayHandGesture_fc,
    &Alllevels_Civilian_ReactToPoster_fc,
    &Alllevels_Civilian_RespondToNotoriety_fc,
    &Alllevels_Guard_SetReactionLevels_fc,
    &Alllevels_Guard_RespondToTrespassingHitman_fc,
    &Alllevels_Guard_FinishQuartersTask_fc,
    &Alllevels_Guard_StoreConfiscatedWeapon_fc,
    &Alllevels_Guard_SetupFriskOperation_fc,
    &Alllevels_Guard_SpeakFriskWontStandStillWarning_fc,
    &Alllevels_Guard_SpeakFriskStart_fc,
    &Alllevels_Guard_SpeakFriskOk_fc,
    &Alllevels_Guard_SpeakFriskConfiscate_fc,
    &M00_Scoop_SpeakAttackingPain_fc,
    &Alllevels_Guard_SpeakFriskWithGunWarning_fc,
    &Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_fc,
    &Alllevels_Guard_SpeakTrespassWarning_fc,
    &Alllevels_Guard_ShouldDenyAccess_fc,
    &Alllevels_Guard_AfterFriskTurn_fc,
    &Alllevels_Guard_PutAwaySecurityDevice_fc,
    &Alllevels_Guard_MoveToWarnedActor_fc,
    &Alllevels_Guard_StartFrisk_fc,
    &Alllevels_Guard_PlayFriskOkAnimation_fc,
    &Alllevels_Guard_OnFriskWeaponWaitFailed_fc,
    &Alllevels_Guard_HandleFriskFailure_fc,
    &Alllevels_Guard_HandleSurrenderWeapon_fc,
    &Alllevels_Guard_DenyAccess_fc,
};
static const STATECONTROLLER *const M00_Scoop_virtual_states[] = {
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
    &Alllevels_Guard_KeyholeReactionState,
    &Alllevels_Civilian_RunToDisturbanceState,
    &Alllevels_Civilian_PerceptionReactionState,
    &Alllevels_Civilian_ThreatReactionState,
    &Alllevels_Guard_WalkToBodyToBagState,
    &Alllevels_Guard_DeliverItemToStorageState,
    &Alllevels_Guard_StoreHeldWeaponState,
    &Alllevels_Guard_WalkToSuitcasePlaceState,
    &Alllevels_Guard_NotorietyResponseState,
    &Alllevels_Guard_FriskSearchState,
    &Alllevels_Guard_FriskHitmanState,
    &M00_Scoop_WalkToWaypointTenseState,
    &M00_Scoop_PrepareShootState,
    &M00_Scoop_SearchAreaState,
};
const FUNCTIONCONTROLLER M00_Scoop_SearchAreaState_enter_fc = { M00_Scoop_SearchAreaState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_SearchAreaState_destroy_fc = { M00_Scoop_SearchAreaState_destroy, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M00_Scoop_SearchAreaState_run_fc_strings[] = { FIXUP_EVENTREFS, SC_MEMBER_OFFSET(M00_Scoop_SearchAreaState_run_Frame, unknown18), SC_MEMBER_END(M00_Scoop_SearchAreaState_run_Frame, unknown18.pData), FIXUP_END };
const FUNCTIONCONTROLLER M00_Scoop_SearchAreaState_run_fc = { M00_Scoop_SearchAreaState_run, sizeof(M00_Scoop_SearchAreaState_run_Frame), SC_LOCALS_SIZE(M00_Scoop_SearchAreaState_run_Frame, speechResult), M00_Scoop_SearchAreaState_run_fc_strings };
const FUNCTIONCONTROLLER M00_Scoop_root_enter_fc = { M00_Scoop_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_EnjoyShowState_enter_fc = { M00_Scoop_EnjoyShowState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_EnjoyShowState_destroy_fc = { M00_Scoop_EnjoyShowState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_EnjoyShowState_run_fc = { M00_Scoop_EnjoyShowState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_WalkToWaypointState_enter_fc = { M00_Scoop_WalkToWaypointState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_WalkToWaypointState_run_fc = { M00_Scoop_WalkToWaypointState_run, sizeof(M00_Scoop_WalkToWaypointState_run_Frame), SC_LOCALS_SIZE(M00_Scoop_WalkToWaypointState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M00_Scoop_WalkToWaypointTenseState_enter_fc = { M00_Scoop_WalkToWaypointTenseState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_WalkToWaypointTenseState_run_fc = { M00_Scoop_WalkToWaypointTenseState_run, sizeof(M00_Scoop_WalkToWaypointTenseState_run_Frame), SC_LOCALS_SIZE(M00_Scoop_WalkToWaypointTenseState_run_Frame, walkToWaypointResult), 0 };
const FUNCTIONCONTROLLER M00_Scoop_OnFleeStarted_fc = { M00_Scoop_OnFleeStarted, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_ReactToSuspiciousPerception_fc = { M00_Scoop_ReactToSuspiciousPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_ReactToThreateningPerception_fc = { M00_Scoop_ReactToThreateningPerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_AdjustSoundPerceptionLevel_fc = { M00_Scoop_AdjustSoundPerceptionLevel, sizeof(M00_Scoop_AdjustSoundPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_AdjustFinalPerceptionLevel_fc = { M00_Scoop_AdjustFinalPerceptionLevel, sizeof(M00_Scoop_AdjustFinalPerceptionLevel_Frame), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_SpeakAttackingPain_fc = { M00_Scoop_SpeakAttackingPain, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_PlayRelaxedStandAnimation_fc = { M00_Scoop_PlayRelaxedStandAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_PlayEnjoySpeech_fc = { M00_Scoop_PlayEnjoySpeech, sizeof(M00_Scoop_PlayEnjoySpeech_Frame), SC_LOCALS_SIZE(M00_Scoop_PlayEnjoySpeech_Frame, roll), 0 };
const FUNCTIONCONTROLLER M00_Scoop_PlayRandomTalkGesture_fc = { M00_Scoop_PlayRandomTalkGesture, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_PlayTalkingAnimation_fc = { M00_Scoop_PlayTalkingAnimation, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_root_run_fc = { M00_Scoop_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_ShootState_enter_fc = { M00_Scoop_ShootState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_ShootState_destroy_fc = { M00_Scoop_ShootState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_ShootState_run_fc = { M00_Scoop_ShootState_run, sizeof(M00_Scoop_ShootState_run_Frame), SC_LOCALS_SIZE(M00_Scoop_ShootState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M00_Scoop_PrepareShootState_enter_fc = { M00_Scoop_PrepareShootState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M00_Scoop_PrepareShootState_run_fc = { M00_Scoop_PrepareShootState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M00_Scoop_root = { &M00_Scoop_root_run_fc, &M00_Scoop_root_enter_fc, 0, 0, M00_Scoop_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M00_Scoop_SearchAreaState = { &M00_Scoop_SearchAreaState_run_fc, &M00_Scoop_SearchAreaState_enter_fc, &M00_Scoop_SearchAreaState_destroy_fc, M00_Scoop_SearchAreaState_messages, M00_Scoop_functions, 2, 6, &M00_Scoop_root, 0 };
const STATECONTROLLER M00_Scoop_EnjoyShowState = { &M00_Scoop_EnjoyShowState_run_fc, &M00_Scoop_EnjoyShowState_enter_fc, &M00_Scoop_EnjoyShowState_destroy_fc, 0, M00_Scoop_functions, 2, 6, &M00_Scoop_root, 0 };
const STATECONTROLLER M00_Scoop_WalkToWaypointState = { &M00_Scoop_WalkToWaypointState_run_fc, &M00_Scoop_WalkToWaypointState_enter_fc, 0, 0, M00_Scoop_functions, 2, 6, &M00_Scoop_root, 0 };
const STATECONTROLLER M00_Scoop_WalkToWaypointTenseState = { &M00_Scoop_WalkToWaypointTenseState_run_fc, &M00_Scoop_WalkToWaypointTenseState_enter_fc, 0, 0, M00_Scoop_functions, 2, 6, &M00_Scoop_root, 0 };
const STATECONTROLLER M00_Scoop_ShootState = { &M00_Scoop_ShootState_run_fc, &M00_Scoop_ShootState_enter_fc, &M00_Scoop_ShootState_destroy_fc, 0, M00_Scoop_functions, 2, 6, &M00_Scoop_root, 0 };
const STATECONTROLLER M00_Scoop_PrepareShootState = { &M00_Scoop_PrepareShootState_run_fc, &M00_Scoop_PrepareShootState_enter_fc, 0, 0, M00_Scoop_functions, 2, 6, &M00_Scoop_root, 0 };
static const SCRIPTIMPORT M00_Scoop_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M00_Scoop_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M00_Scoop = {
    "M00_Scoop",
    sizeof(M00_Scoop_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M00_Scoop_root,
    &__ob_script_Alllevels_Guard,
    M00_Scoop_virtual_states,
    M00_Scoop_ProcessMessage,
    M00_Scoop_Initialize,
    M00_Scoop_statics,
    M00_Scoop_Imports,
    M00_Scoop_StaticImports,
    M00_Scoop_UnpackResources,
    M00_Scoop_UnpackStaticResources,
    M00_Scoop_properties
};

f32 M00_Scoop_SearchAreaState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M00_Scoop_WalkToWaypointState;
        if (pScriptVariables->scoopFlags & 2) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Scoop_WalkToWaypointTenseState;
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

f32 M00_Scoop_SearchAreaState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    }
    return __ob_rt_return(pSS);
}

void M00_Scoop_SearchAreaState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;

    if (payload->type != ePerceptionType_Sound_Distraction) {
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

void M00_Scoop_SearchAreaState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M00_Scoop_SearchAreaState_on_perception(pSS, msg, pData);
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
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    ScriptStateTransitionFrame stateChange;
} M00_Scoop_SearchAreaState_run_Children;

f32 M00_Scoop_SearchAreaState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeIdleClip[SC_MEMBER_OFFSET(M00_Scoop_Variables, idleClip)];
        anim idleClip;
        u8 pad2fa[SC_MEMBER_OFFSET(M00_Scoop_Variables, troopList) - SC_MEMBER_OFFSET(M00_Scoop_Variables, shootClip)];
        volatile REF troopList;
    } ScoopVariables;
    typedef struct {
        LocalVarEntry header;
        s32 speechResult;
        union {
            struct {
                volatile ZMSG zmsg;
                void *volatile pData;
            } fields;
            ZSC_EVENT value;
        } searchEvent;
    } ScoopState1Frame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } PlaySpeechArguments;
    enum { CallFrameSize = sizeof(M00_Scoop_SearchAreaState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const ScoopVariables *vars = (const ScoopVariables *)pSS->m_pScriptVariables;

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
        ScoopState1Frame *frame = (ScoopState1Frame *)pFrame;
        volatile Alllevels_Basefunc_StartAnimationSegment_Frame *animArgs;
        REF troopList;
        frame->searchEvent.fields.pData = NULL;
        troopList = vars->troopList;
        frame->searchEvent.fields.zmsg = MSG_m00_searcharea;
        ScriptImports.Zlist__Sendeventtolist_with_event(troopList, frame->searchEvent.value);
        animArgs = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        animArgs->clip = vars->idleClip;
        animArgs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 2:
        pFrame->m_lFunctionIndex = 3;
        return 15.0f;
    case 3:
        ((PlaySpeechArguments *)pFrame->m_pNextVariables)->line =
            "/M00/Oneliners/SnoopWithTroopsA/M00_SWTA_02Snoop";
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 4: {
        PlaySpeechArguments *args = (PlaySpeechArguments *)pFrame->m_pNextVariables;
        ((ScriptStateTransitionFrame *)args)->target = &M00_Scoop_EnjoyShowState;
        ((ScoopState1Frame *)pFrame)->speechResult = args->result;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M00_Scoop_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Guard_root_enter_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Guard_root_enter_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sit_Shout");
        pScriptVariables->talkUbClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Sit_Talk");
        pScriptVariables->shootClip = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/_Special/Shot_Guard");
        pScriptVariables->blowjobStarted = 0;
        pScriptVariables->outroIndex = 1;
        pScriptVariables->preparingShot = 0;
        pScriptVariables->perceivedHitman = 0;
        pScriptVariables->idleState = &M00_Scoop_WalkToWaypointState;
        ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, 450.0f, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_EnjoyShowState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->showScript, MSG_m00_startblowjob, NULL, pSS->m_rThis);
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_EnjoyShowState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Stopspeech(pSS->m_rThis);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    M00_Scoop_PlayEnjoySpeech_Frame M00_Scoop_PlayEnjoySpeech;
} M00_Scoop_EnjoyShowState_run_Children;

f32 M00_Scoop_EnjoyShowState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Scoop_EnjoyShowState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Scoop_EnjoyShowState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = pScriptVariables->idleClip;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 7:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) == 0 && 0.8f < ScriptImports.Engine__Random()) {
            if (pScriptVariables->scoopFlags & 1) {
                __ob_rt_call(pSS, pFrame, 6, &M00_Scoop_PlayEnjoySpeech_fc);
                return SC_CONTINUE;
            }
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

f32 M00_Scoop_WalkToWaypointState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Scoop_WalkToWaypointState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M00_Scoop_WalkToWaypointState_run_Children;

f32 M00_Scoop_WalkToWaypointState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Scoop_WalkToWaypointState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Scoop_WalkToWaypointState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Scoop_WalkToWaypointState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Scoop_WalkToWaypointState_run_Children);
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
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M00_Scoop_EnjoyShowState;
        frame->walkToWaypointResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M00_Scoop_WalkToWaypointTenseState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Scoop_WalkToWaypointTenseState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M00_Scoop_WalkToWaypointTenseState_run_Children;

f32 M00_Scoop_WalkToWaypointTenseState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M00_Scoop_WalkToWaypointTenseState_run_Frame *vframe;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M00_Scoop_WalkToWaypointTenseState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Scoop_WalkToWaypointTenseState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Scoop_WalkToWaypointTenseState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->state4NextState;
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
            vargs->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
            vargs->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 25.0f;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Scoop_WalkToWaypointState;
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

void M00_Scoop_Imports(ScriptState *pSS) {
    M00_Scoop_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->state3NextState, sizeof(pScriptVariables->state3NextState));
    SF.Input(&pScriptVariables->targetActor, sizeof(pScriptVariables->targetActor));
    SF.Input(&pScriptVariables->demoWeapon, sizeof(pScriptVariables->demoWeapon));
    SF.Input(&pScriptVariables->weaponSpawnPoint, sizeof(pScriptVariables->weaponSpawnPoint));
    SF.Input(&pScriptVariables->troopList, sizeof(pScriptVariables->troopList));
    SF.Input(&pScriptVariables->showScript, sizeof(pScriptVariables->showScript));
    SF.Input(&pScriptVariables->state4NextState, sizeof(pScriptVariables->state4NextState));
}

void M00_Scoop_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    ScriptImports.Zhm3Actor__Setvisionrangesandfovs(pSS->m_rThis, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factorrelaxedfov, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertvisionrange, Alllevels_Perceptionconverter_savedDifficultySettings.factoralertfov);
}

void M00_Scoop_on_m00_scoopshoot(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;

    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    ((ScriptStateChangeArguments *)stateFrame)->target = &M00_Scoop_PrepareShootState;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M00_Scoop_on_m00_startblowjob(ScriptState *pSS, ZMSG msg, void *pData) {
    M00_Scoop_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->blowjobStarted = 1;
}

void M00_Scoop_on_m00_stopblowjob(ScriptState *pSS, ZMSG msg, void *pData) {
    M00_Scoop_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->blowjobStarted = 0;
}

void M00_Scoop_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

    M00_Scoop_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = (const ScriptPerception *)pData;
    REF source = perception->source;

    if (source != vars->targetActor) {
        ePerceptionType type = perception->type;
        if (type != ePerceptionType_Sound_Shot || source == Alllevels_Perceptionconverter_savedHitman) {
            if (type != ePerceptionType_Sound_Impact && type != ePerceptionType_BloodStain) {
                if (type == ePerceptionType_Sound_Explosion) {
                    vars->perceivedHitman = 1;
                    sc_forward_message(pSS, msg, pData);
                } else {
                    sc_forward_message(pSS, msg, pData);
                }
            }
        }
    }
}

f32 M00_Scoop_OnFleeStarted(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M00_Scoop_WalkToWaypointTenseState;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_OnFleeStarted_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_ReactToSuspiciousPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M00_Scoop_WalkToWaypointTenseState;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToSuspiciousPerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_ReactToThreateningPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M00_Scoop_WalkToWaypointTenseState;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_ReactToThreateningPerception_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_AdjustSoundPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Scoop_AdjustSoundPerceptionLevel_Frame *frame;
    const volatile M00_Scoop_AdjustSoundPerceptionLevel_Frame *vframe;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Scoop_AdjustSoundPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M00_Scoop_AdjustSoundPerceptionLevel_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.type == ePerceptionType_Sound_Distraction && (pScriptVariables->scoopFlags & 4)) {
            frame->result = 0;
            break;
        }
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_AdjustFinalPerceptionLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Scoop_AdjustFinalPerceptionLevel_Frame *frame;
    const volatile M00_Scoop_AdjustFinalPerceptionLevel_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M00_Scoop_AdjustFinalPerceptionLevel_Frame *)pFrame;
    vframe = (const volatile M00_Scoop_AdjustFinalPerceptionLevel_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->perception.type == ePerceptionType_HitmanTrespasing) {
            frame->result = 4;
            break;
        }
        frame->result = vframe->level;
    }
    return __ob_rt_return(pSS);
}

void M00_Scoop_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M00_Scoop_on_perception(pSS, msg, pData);
        return;
    case MSG_checkinsideenter:
        M00_Scoop_on_checkinsideenter(pSS, msg, pData);
        return;
    case MSG_m00_stopblowjob:
        M00_Scoop_on_m00_stopblowjob(pSS, msg, pData);
        return;
    case MSG_m00_startblowjob:
        M00_Scoop_on_m00_startblowjob(pSS, msg, pData);
        return;
    case MSG_m00_scoopshoot:
        M00_Scoop_on_m00_scoopshoot(pSS, msg, pData);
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

f32 M00_Scoop_SpeakAttackingPain(ScriptState *pSS) {
    typedef struct {
        u8 beforeOutroIndex[SC_MEMBER_OFFSET(M00_Scoop_Variables, scoopFlags) + 1];
        s8 outroIndex;
    } ScoopVariables;
    typedef char check_scoop_f190_layout[(sizeof(void *) != 4 || (sizeof(ScoopVariables) == 0x2de)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    ScoopVariables *vars = (ScoopVariables *)pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        switch (vars->outroIndex) {
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M00/Oneliners/ScoopOuttros/M00_SO_01Scoop");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M00/Oneliners/ScoopOuttros/M00_SO_02Scoop");
            break;
        case 3:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M00/Oneliners/ScoopOuttros/M00_SO_03Scoop");
            break;
        case 4:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M00/Oneliners/ScoopOuttros/M00_SO_04Scoop");
            vars->outroIndex = 0;
            break;
        }
        vars->outroIndex++;
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_PlayRelaxedStandAnimation(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
    if (!(pFrame->m_lFunctionIndex & SC_EXIT)) {
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_PlayEnjoySpeech(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } EnjoySpeechFrame;
    typedef char check_scoop_enjoy_layout[(sizeof(void *) != 4 || (sizeof(EnjoySpeechFrame) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    EnjoySpeechFrame *frame = (EnjoySpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->roll = ScriptImports.Engine__Random() * 4.0f;
        if (frame->roll < 2.0f) {
            if (frame->roll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M00/Oneliners/SnoopEnjoysHead/M00_SEH_01Snoop");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M00/Oneliners/SnoopEnjoysHead/M00_SEH_02Snoop");
            }
        } else {
            if (frame->roll < 3.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M00/Oneliners/SnoopEnjoysHead/M00_SEH_03Snoop");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M00/Oneliners/SnoopEnjoysHead/M00_SEH_04Snoop");
            }
        }
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M00_Scoop_PlayRandomTalkGesture(ScriptState *pSS) {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        *(volatile u16 *)&next->clip = (u16)pScriptVariables->idleClip;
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

f32 M00_Scoop_PlayTalkingAnimation(ScriptState *pSS) {
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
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
        *(volatile u16 *)&next->clip = (u16)pScriptVariables->talkUbClip;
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

f32 M00_Scoop_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M00_Scoop_root_enter_fc);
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

void M00_Scoop_StaticImports(ScriptState *pSS) {
}

void M00_Scoop_Initialize(void) {
}

f32 M00_Scoop_ShootState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M00_Scoop_SearchAreaState;
        pScriptVariables->visionSuppressed = 1;
        pScriptVariables->hearingSuppressed = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M00_SetSpeechContext_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M00_Scoop_ShootState_destroy_Children;

f32 M00_Scoop_ShootState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Scoop_ShootState_destroy_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Scoop_ShootState_destroy_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M00_SetSpeechContext_Frame *)pFrame->m_pNextVariables)->speechContext = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->hearingSuppressed = 0;
        pScriptVariables->visionSuppressed = 0;
        pScriptVariables->preparingShot = 0;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame Alllevels_Basefunc_PlayAnimationRangeAndWait;
    Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame Alllevels_Basefunc_PlayScriptUbAnimationLooped;
    LocalVarEntry header;
    Alllevels_Human_AimAtTargetOrPosition_Frame Alllevels_Human_AimAtTargetOrPosition;
    Alllevels_Human_AttachItemToRightHand_Frame Alllevels_Human_AttachItemToRightHand;
    Alllevels_Human_DetachItemFromRightHand_Frame Alllevels_Human_DetachItemFromRightHand;
    Alllevels_Human_LoadWeaponSettings_Frame Alllevels_Human_LoadWeaponSettings;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M00_SetSpeechContext_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M00_Scoop_ShootState_run_Children;

f32 M00_Scoop_ShootState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepResults;
        u8 pad15;
        volatile s16 pickupFrame;
        volatile s16 putDownFrame;
        volatile s16 shootFrame1;
        volatile s16 shootFrame2;
        volatile s16 shootFrame3;
        volatile s32 speechResult;
        volatile REF savedWeaponTemplate;
        volatile REF restoredTemplate;
        volatile REF copyWeaponDst;
        volatile REF copySpawnDst;
    } ScoopState5Frame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *line;
    } PlaySpeechArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
    } ModeArguments;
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
        REF weapon;
    } HandWeaponArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        struct { u8 skipAimCheck : 1, turnToTarget : 1; } options;
        u8 pad16[2];
        s32 zeroRange;
        uptr target;
    } FireArguments;
    enum { CallFrameSize = sizeof(M00_Scoop_ShootState_run_Children) };

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M00_Scoop_Variables *vars = pSS->m_pScriptVariables;
    ScoopState5Frame *frame = (ScoopState5Frame *)pFrame;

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
        volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *ub = (volatile Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame *)pFrame->m_pNextVariables;
        ub->clip = vars->talkUbClip;
        ub->mirror = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_PlayScriptUbAnimationLooped_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((PlaySpeechArguments *)pFrame->m_pNextVariables)->line =
            "/M00/Oneliners/SnoopWithTroopsA/M00_SWTA_01Snoop";
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 3:
        frame->speechResult = ((const PlaySpeechArguments *)pFrame->m_pNextVariables)->result;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StopScriptUbAnimation_fc);
        return SC_CONTINUE;
    case 4:
        ((ModeArguments *)pFrame->m_pNextVariables)->mode = 5;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 5: {
        volatile PlaySegmentArguments *seg;
        frame->pickupFrame = (s16)ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->shootClip, eMeta_PICKUP);
        frame->putDownFrame = (s16)ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->shootClip, eMeta_PUT_DOWN);
        frame->shootFrame1 = (s16)ScriptImports.Zlink__Getmetakeyframenr(pSS->m_rThis, vars->shootClip, eMeta_SHOOT_START);
        frame->shootFrame2 = frame->shootFrame1 + 7;
        frame->shootFrame3 = frame->shootFrame1 + 17;
        seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = 0.0f;
        seg->endFrame = frame->pickupFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile HandWeaponArguments *hand;
        ScriptImports.Hm3Weapon__Setprojectilesinmagazine(vars->demoWeapon, 7, 1);
        frame->savedWeaponTemplate = ScriptImports.Zhm3Actor__Getweapontemplate(pSS->m_rThis);
        frame->copySpawnDst = vars->weaponSpawnPoint;
        ScriptImports.Zgeom__Copyobjectposdir(frame->copySpawnDst, vars->demoWeapon);
        ScriptImports.Zhm3Actor__Resetweapon(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Setweapon(pSS->m_rThis, vars->demoWeapon);
        hand = (volatile HandWeaponArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->weapon = vars->demoWeapon;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_AttachItemToRightHand_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        frame->stepResults.b4 = ((const HandWeaponArguments *)seg)->result.b0;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = frame->pickupFrame;
        seg->endFrame = frame->shootFrame1;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        SF.SendScriptCommand(vars->targetActor, MSG_m00_scoopshoot, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 9)) {
            return 0.0f;
        }
    case 9: {
        volatile FireArguments *fire = (volatile FireArguments *)pFrame->m_pNextVariables;
        fire->target = vars->targetActor;
        fire->zeroRange = 0;
        fire->options.skipAimCheck = 1;
        ((volatile FireArguments *)pFrame->m_pNextVariables)->options.turnToTarget = 1;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    }
    case 10: {
        volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        frame->stepResults.b0 = ((const FireArguments *)seg)->result.b0;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = frame->shootFrame1 + 1;
        seg->endFrame = frame->shootFrame2;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 11: {
        volatile FireArguments *fire = (volatile FireArguments *)pFrame->m_pNextVariables;
        fire->target = vars->targetActor;
        fire->zeroRange = 0;
        fire->options.skipAimCheck = 1;
        ((volatile FireArguments *)pFrame->m_pNextVariables)->options.turnToTarget = 1;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    }
    case 12: {
        volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        frame->stepResults.b1 = ((const FireArguments *)seg)->result.b0;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = frame->shootFrame2 + 1;
        seg->endFrame = frame->shootFrame3;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 13, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 13: {
        volatile FireArguments *fire = (volatile FireArguments *)pFrame->m_pNextVariables;
        fire->target = vars->targetActor;
        fire->zeroRange = 0;
        fire->options.skipAimCheck = 1;
        ((volatile FireArguments *)pFrame->m_pNextVariables)->options.turnToTarget = 1;
        __ob_rt_call(pSS, pFrame, 14, &Alllevels_Human_AimAtTargetOrPosition_fc);
        return SC_CONTINUE;
    }
    case 14: {
        volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        frame->stepResults.b2 = ((const FireArguments *)seg)->result.b0;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = frame->shootFrame3 + 1;
        seg->endFrame = frame->putDownFrame;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 15, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 15: {
        volatile HandWeaponArguments *hand = (volatile HandWeaponArguments *)pFrame->m_pNextVariables;
        hand->actor = pSS->m_rThis;
        hand->weapon = vars->demoWeapon;
        __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_DetachItemFromRightHand_fc);
        return SC_CONTINUE;
    }
    case 16:
        frame->stepResults.b3 = ((const HandWeaponArguments *)pFrame->m_pNextVariables)->result.b0;
        frame->copyWeaponDst = vars->demoWeapon;
        ScriptImports.Zgeom__Copyobjectposdir(frame->copyWeaponDst, vars->weaponSpawnPoint);
        ScriptImports.Zhm3Actor__Resetweapon(pSS->m_rThis);
        ScriptImports.Zhm3Actor__Setweapontemplate(pSS->m_rThis, frame->savedWeaponTemplate);
        frame->restoredTemplate = ScriptImports.Zhm3Actor__Getweapontemplate(pSS->m_rThis);
        if (frame->restoredTemplate != 0) {
            volatile Alllevels_Human_LoadWeaponSettings_Frame *equip = (volatile Alllevels_Human_LoadWeaponSettings_Frame *)pFrame->m_pNextVariables;
            equip->weaponTemplate = frame->restoredTemplate;
            equip->profile = eWeaponProfile_AimDelay2x;
            equip->enableRadio = 1;
            __ob_rt_call(pSS, pFrame, 17, &Alllevels_Human_LoadWeaponSettings_fc);
            return SC_CONTINUE;
        }
    case 17: {
        volatile PlaySegmentArguments *seg = (volatile PlaySegmentArguments *)pFrame->m_pNextVariables;
        seg->clip = vars->shootClip;
        seg->mode = ANIMCON_StopMatching;
        seg->startFrame = frame->putDownFrame + 1;
        seg->endFrame = -1.0f;
        seg->speed = 1.0f;
        __ob_rt_call(pSS, pFrame, 18, &Alllevels_Basefunc_PlayAnimationRangeAndWait_fc);
        return SC_CONTINUE;
    }
    case 18:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M00_Scoop_SearchAreaState;
        __ob_rt_call_state(pSS, pFrame, 19, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 19:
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

f32 M00_Scoop_PrepareShootState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SendScriptCommand(pScriptVariables->showScript, MSG_m00_stopblowjob, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        pScriptVariables->idleState = &M00_Scoop_ShootState;
        pScriptVariables->preparingShot = 1;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M00_Scoop_PrepareShootState_run_Children;

f32 M00_Scoop_PrepareShootState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *child;
    M00_Scoop_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M00_Scoop_PrepareShootState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M00_Scoop_PrepareShootState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        *(s32 *)&next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        next->clip = pScriptVariables->talkUbClip;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
    case 4:
    case 6:
        if (__ob_rt_check_timeout(pSS, 5)) {
            return 0.0f;
        }
    case 5:
        pFrame->m_lFunctionIndex = 6;
        return 1.0f;
    case 7:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M00_Scoop_ShootState;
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

void M00_Scoop_UnpackResources(ScriptState *pSS) {
}

void M00_Scoop_UnpackStaticResources(ScriptState *pSS) {
}
