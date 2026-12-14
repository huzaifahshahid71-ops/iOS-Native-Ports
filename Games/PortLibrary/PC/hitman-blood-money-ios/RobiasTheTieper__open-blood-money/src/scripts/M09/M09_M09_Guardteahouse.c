#include "openblood/decompiled.h"
#include "M09_M09_Levelcontrol.h"
#include "M09_M09_Guardwatchdoor.h"
#include "Alllevels/Guard.h"

#define M09_M09_GUARDTEAHOUSE_VARIABLES \
    M09_M09_GUARDWATCHDOOR_VARIABLES \
    union { \
        s32 teahouseFlags; \
        struct { \
            u8 deadDogFound : 1; \
            u8 flag304_1 : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 barkCount; \
    REF importedRef30C; \
    REF deadDog; \
    REF friendGuard; \
    s32 postWaypoint; \
    REF importedRef31C; \
    REF postSpot; \
    s32 timedWait; \
    anim headLookAnim; \
    u8 unknown32A[2];

typedef struct {
    M09_M09_GUARDTEAHOUSE_VARIABLES
} M09_M09_Guardteahouse_Variables;
typedef char check_m09_m09_guardteahouse_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_Variables) == 0x32c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 elapsed;
    f32 time;
    u32 levelControlScript;
} M09_M09_Guardteahouse_CheckHitmanVisible_Frame;
typedef char check_m09_m09_guardteahouse_checkhitmanvisible_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_CheckHitmanVisible_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 deadDog;
} M09_M09_Guardteahouse_ReactIfDogIsDead_Frame;
typedef char check_m09_m09_guardteahouse_reactifdogisdead_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_ReactIfDogIsDead_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} M09_M09_Guardteahouse_SayGuardFindsDeadDogLine_Frame;
typedef char check_m09_m09_guardteahouse_sayguardfindsdeaddogline_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_SayGuardFindsDeadDogLine_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone_Frame;
typedef char check_m09_m09_guardteahouse_warnhitmantoleavedogalone_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
    s32 secondWalkResult;
} M09_M09_Guardteahouse_WaitAtPostState_run_Frame;
typedef char check_m09_m09_guardteahouse_waitatpoststate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_WaitAtPostState_run_Frame) == 0x1c) ? 1 : -1];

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
    SC_POINTER_TYPED_WORD(void *)moveResult;
} M09_M09_Guardteahouse_SitDownAtPostState_run_Frame;
typedef char check_m09_m09_guardteahouse_sitdownatpoststate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_SitDownAtPostState_run_Frame) == 0x1c) ? 1 : -1];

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
    REF levelControlScript;
    s32 moveResult0;
    s32 moveResult1;
    s32 moveResult2;
} M09_M09_Guardteahouse_ReactToDogBarkingState_run_Frame;
typedef char check_m09_m09_guardteahouse_reacttodogbarkingstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_ReactToDogBarkingState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnedTowardDog : 1;
            u8 turnedAfterApproach : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} M09_M09_Guardteahouse_GoToDeadDogState_run_Frame;
typedef char check_m09_m09_guardteahouse_gotodeaddogstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_GoToDeadDogState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M09_M09_Guardteahouse_StayByWindowState_run_Frame;
typedef char check_m09_m09_guardteahouse_staybywindowstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guardteahouse_StayByWindowState_run_Frame) == 0x18) ? 1 : -1];

extern f32 M09_M09_Guardteahouse_savedStatic0;
extern s8 M09_M09_Guardteahouse_savedStatic2;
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
extern const FUNCTIONCONTROLLER Alllevels_Guard_SpeakAttackingPain_fc;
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
extern const STATECONTROLLER Alllevels_Guard_StoreHeldWeaponState;
extern const STATECONTROLLER Alllevels_Guard_DeliverItemToStorageState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetRandomFriendlyMood_fc;
extern const FUNCTIONCONTROLLER Alllevels_Guard_SetReactionLevels_fc;
extern const STATECONTROLLER Alllevels_Guard_NotorietyResponseState;
extern const FUNCTIONCONTROLLER Alllevels_Guard_HandleSurrenderWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guard_PlaySmokingIdleAnimations_fc;
extern const STATECONTROLLER M09_M09_Guard_WarnHitmanState;
extern const FUNCTIONCONTROLLER M09_M09_Guard_SpeakWarningLine_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_root_enter_fc;
extern const FUNCTIONCONTROLLER M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_fc;
extern const SCRIPTCREATOR __ob_script_M09_M09_Guardwatchdoor;
extern const STATECONTROLLER M09_M09_Guardwatchdoor_root;
void M09_M09_Guardwatchdoor_Imports(ScriptState *pSS);
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M09_M09_Guardteahouse_savedStatic3;
extern u8 M09_M09_Guardteahouse_savedBarkReactionActive;
extern u8 M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea;
extern u8 M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea;

const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactIfDogIsDead_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_WaitAtPostState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_WaitAtPostState_run_fc;
const STATECONTROLLER M09_M09_Guardteahouse_WaitAtPostState;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_SitDownAtPostState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_SitDownAtPostState_run_fc;
const STATECONTROLLER M09_M09_Guardteahouse_SitDownAtPostState;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_root_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_CheckHitmanVisible_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactToDogBarkingState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactToDogBarkingState_destroy_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactToDogBarkingState_run_fc;
const STATECONTROLLER M09_M09_Guardteahouse_ReactToDogBarkingState;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReportDeadDogFound_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactToStrangePerception_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_SayGuardFindsDeadDogLine_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_root_run_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_GoToDeadDogState_enter_fc;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_GoToDeadDogState_run_fc;
const STATECONTROLLER M09_M09_Guardteahouse_GoToDeadDogState;
const STATECONTROLLER M09_M09_Guardteahouse_root;
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_StayByWindowState_run_fc;
const STATECONTROLLER M09_M09_Guardteahouse_StayByWindowState;
f32 M09_M09_Guardteahouse_ReactIfDogIsDead(ScriptState *pSS);
f32 M09_M09_Guardteahouse_WaitAtPostState_enter(ScriptState *pSS);
f32 M09_M09_Guardteahouse_WaitAtPostState_run(ScriptState *pSS);
f32 M09_M09_Guardteahouse_SitDownAtPostState_enter(ScriptState *pSS);
f32 M09_M09_Guardteahouse_SitDownAtPostState_run(ScriptState *pSS);
f32 M09_M09_Guardteahouse_root_enter(ScriptState *pSS);
f32 M09_M09_Guardteahouse_CheckHitmanVisible(ScriptState *pSS);
void M09_M09_Guardteahouse_Imports(ScriptState *pSS);
f32 M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone(ScriptState *pSS);
f32 M09_M09_Guardteahouse_ReactToDogBarkingState_enter(ScriptState *pSS);
f32 M09_M09_Guardteahouse_ReactToDogBarkingState_destroy(ScriptState *pSS);
void M09_M09_Guardteahouse_ReactToDogBarkingState_on_m09_dogbarking(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardteahouse_ReactToDogBarkingState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardteahouse_ReactToDogBarkingState_run(ScriptState *pSS);
void M09_M09_Guardteahouse_on_m09_dogbarking(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardteahouse_on_m09_friendguardfounddeaddog(ScriptState *pSS, ZMSG msg, void *pData);
void M09_M09_Guardteahouse_on_m09_staybythewindow(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardteahouse_ReportDeadDogFound(ScriptState *pSS);
f32 M09_M09_Guardteahouse_ReactToStrangePerception(ScriptState *pSS);
void M09_M09_Guardteahouse_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M09_M09_Guardteahouse_SayGuardFindsDeadDogLine(ScriptState *pSS);
f32 M09_M09_Guardteahouse_root_run(ScriptState *pSS);
f32 M09_M09_Guardteahouse_GoToDeadDogState_enter(ScriptState *pSS);
f32 M09_M09_Guardteahouse_GoToDeadDogState_run(ScriptState *pSS);
void M09_M09_Guardteahouse_StaticImports(ScriptState *pSS);
void M09_M09_Guardteahouse_Initialize(void);
f32 M09_M09_Guardteahouse_StayByWindowState_run(ScriptState *pSS);
void M09_M09_Guardteahouse_UnpackResources(ScriptState *pSS);
void M09_M09_Guardteahouse_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M09_M09_Guardteahouse_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
    &Alllevels_Civilian_ReactToInterestingPerception_fc,
    &M09_M09_Guardteahouse_ReactToStrangePerception_fc,
    &Alllevels_Civilian_ReactToSuspiciousPerception_fc,
    &Alllevels_Civilian_ReactToThreateningPerception_fc,
    &Alllevels_Civilian_ReactToDangerousPerception_fc,
    &Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc,
    &Alllevels_Perceptionconverter_IsContainerSuspicious_fc,
    &M09_M09_Guardwatchdoor_AdjustFinalPerceptionLevel_fc,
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
    &Alllevels_Guard_SpeakAttackingPain_fc,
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
    &M09_M09_Guard_PlaySmokingIdleAnimations_fc,
    &M09_M09_Guard_SpeakWarningLine_fc,
    &M09_M09_Guardteahouse_ReactIfDogIsDead_fc,
    &M09_M09_Guardteahouse_ReportDeadDogFound_fc,
};
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M09_M09_Guardteahouse_virtual_states[] = {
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
    &M09_M09_Guard_WarnHitmanState,
    &M09_M09_Guardteahouse_WaitAtPostState,
    &M09_M09_Guardteahouse_StayByWindowState,
};
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactIfDogIsDead_fc = { M09_M09_Guardteahouse_ReactIfDogIsDead, sizeof(M09_M09_Guardteahouse_ReactIfDogIsDead_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_ReactIfDogIsDead_Frame, deadDog), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_WaitAtPostState_enter_fc = { M09_M09_Guardteahouse_WaitAtPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_WaitAtPostState_run_fc = { M09_M09_Guardteahouse_WaitAtPostState_run, sizeof(M09_M09_Guardteahouse_WaitAtPostState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_WaitAtPostState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_SitDownAtPostState_enter_fc = { M09_M09_Guardteahouse_SitDownAtPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_SitDownAtPostState_run_fc = { M09_M09_Guardteahouse_SitDownAtPostState_run, sizeof(M09_M09_Guardteahouse_SitDownAtPostState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_SitDownAtPostState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_root_enter_fc = { M09_M09_Guardteahouse_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_CheckHitmanVisible_fc = { M09_M09_Guardteahouse_CheckHitmanVisible, sizeof(M09_M09_Guardteahouse_CheckHitmanVisible_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_CheckHitmanVisible_Frame, elapsed), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone_fc = { M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone, sizeof(M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactToDogBarkingState_enter_fc = { M09_M09_Guardteahouse_ReactToDogBarkingState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactToDogBarkingState_destroy_fc = { M09_M09_Guardteahouse_ReactToDogBarkingState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactToDogBarkingState_run_fc = { M09_M09_Guardteahouse_ReactToDogBarkingState_run, sizeof(M09_M09_Guardteahouse_ReactToDogBarkingState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_ReactToDogBarkingState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReportDeadDogFound_fc = { M09_M09_Guardteahouse_ReportDeadDogFound, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_ReactToStrangePerception_fc = { M09_M09_Guardteahouse_ReactToStrangePerception, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_SayGuardFindsDeadDogLine_fc = { M09_M09_Guardteahouse_SayGuardFindsDeadDogLine, sizeof(M09_M09_Guardteahouse_SayGuardFindsDeadDogLine_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_SayGuardFindsDeadDogLine_Frame, roll), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_root_run_fc = { M09_M09_Guardteahouse_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_GoToDeadDogState_enter_fc = { M09_M09_Guardteahouse_GoToDeadDogState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_GoToDeadDogState_run_fc = { M09_M09_Guardteahouse_GoToDeadDogState_run, sizeof(M09_M09_Guardteahouse_GoToDeadDogState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_GoToDeadDogState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M09_M09_Guardteahouse_StayByWindowState_run_fc = { M09_M09_Guardteahouse_StayByWindowState_run, sizeof(M09_M09_Guardteahouse_StayByWindowState_run_Frame), SC_LOCALS_SIZE(M09_M09_Guardteahouse_StayByWindowState_run_Frame, runResult), 0 };
const STATECONTROLLER M09_M09_Guardteahouse_root = { &M09_M09_Guardteahouse_root_run_fc, &M09_M09_Guardteahouse_root_enter_fc, 0, 0, M09_M09_Guardteahouse_functions, 1, 8, &M09_M09_Guardwatchdoor_root, 0 };
const STATECONTROLLER M09_M09_Guardteahouse_WaitAtPostState = { &M09_M09_Guardteahouse_WaitAtPostState_run_fc, &M09_M09_Guardteahouse_WaitAtPostState_enter_fc, 0, 0, M09_M09_Guardteahouse_functions, 2, 8, &M09_M09_Guardteahouse_root, 0 };
const STATECONTROLLER M09_M09_Guardteahouse_SitDownAtPostState = { &M09_M09_Guardteahouse_SitDownAtPostState_run_fc, &M09_M09_Guardteahouse_SitDownAtPostState_enter_fc, 0, 0, M09_M09_Guardteahouse_functions, 2, 8, &M09_M09_Guardteahouse_root, 0 };
const STATECONTROLLER M09_M09_Guardteahouse_ReactToDogBarkingState = { &M09_M09_Guardteahouse_ReactToDogBarkingState_run_fc, &M09_M09_Guardteahouse_ReactToDogBarkingState_enter_fc, &M09_M09_Guardteahouse_ReactToDogBarkingState_destroy_fc, M09_M09_Guardteahouse_ReactToDogBarkingState_messages, M09_M09_Guardteahouse_functions, 2, 8, &M09_M09_Guardteahouse_root, 0 };
const STATECONTROLLER M09_M09_Guardteahouse_GoToDeadDogState = { &M09_M09_Guardteahouse_GoToDeadDogState_run_fc, &M09_M09_Guardteahouse_GoToDeadDogState_enter_fc, 0, 0, M09_M09_Guardteahouse_functions, 2, 8, &M09_M09_Guardteahouse_root, 0 };
const STATECONTROLLER M09_M09_Guardteahouse_StayByWindowState = { &M09_M09_Guardteahouse_StayByWindowState_run_fc, 0, 0, 0, M09_M09_Guardteahouse_functions, 2, 8, &M09_M09_Guardteahouse_root, 0 };
static const SCRIPTIMPORT M09_M09_Guardteahouse_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
extern u8 M09_M09_Guardteahouse_savedBarkReactionActive;
extern u8 M09_M09_Guardteahouse_savedStatic3;
static const SAVEGAMESTATICS M09_M09_Guardteahouse_statics[] = { { SGST_RAW, sizeof(M09_M09_Guardteahouse_savedStatic0), &M09_M09_Guardteahouse_savedStatic0 }, { SGST_RAW, sizeof(M09_M09_Guardteahouse_savedBarkReactionActive), &M09_M09_Guardteahouse_savedBarkReactionActive }, { SGST_RAW, sizeof(M09_M09_Guardteahouse_savedStatic2), &M09_M09_Guardteahouse_savedStatic2 }, { SGST_RAW, sizeof(M09_M09_Guardteahouse_savedStatic3), &M09_M09_Guardteahouse_savedStatic3 }, { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M09_M09_Guardteahouse = {
    "M09_M09_Guardteahouse",
    sizeof(M09_M09_Guardteahouse_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M09_M09_Guardteahouse_root,
    &__ob_script_M09_M09_Guardwatchdoor,
    M09_M09_Guardteahouse_virtual_states,
    M09_M09_Guardteahouse_ProcessMessage,
    M09_M09_Guardteahouse_Initialize,
    M09_M09_Guardteahouse_statics,
    M09_M09_Guardteahouse_Imports,
    M09_M09_Guardteahouse_StaticImports,
    M09_M09_Guardteahouse_UnpackResources,
    M09_M09_Guardteahouse_UnpackStaticResources,
    M09_M09_Guardteahouse_properties
};

f32 M09_M09_Guardteahouse_ReactIfDogIsDead(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guardteahouse_ReactIfDogIsDead_Frame *frame;
    const volatile M09_M09_Guardteahouse_ReactIfDogIsDead_Frame *vframe;
    LocalVarEntry *child;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guardteahouse_ReactIfDogIsDead_Frame *)pFrame;
    vframe = (const volatile M09_M09_Guardteahouse_ReactIfDogIsDead_Frame *)pFrame;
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
        frame->deadDog = pScriptVariables->deadDog;
        if (ScriptImports.Zactor__Isdead(vframe->deadDog)) {
            __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guardteahouse_ReportDeadDogFound_fc);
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

f32 M09_M09_Guardteahouse_WaitAtPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Guardteahouse_SitDownAtPostState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M09_M09_Guardteahouse_WaitAtPostState_run_Children;

f32 M09_M09_Guardteahouse_WaitAtPostState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Guardteahouse_WaitAtPostState_run_Frame *frame;
    LocalVarEntry *child;
    s32 waypointTarget;
    u16 frameSize = sizeof(M09_M09_Guardteahouse_WaitAtPostState_run_Children);
    u16 inputSize;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guardteahouse_WaitAtPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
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
        waypointTarget = pScriptVariables->timedWait;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = waypointTarget;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->walkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        waypointTarget = pScriptVariables->postWaypoint;
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = waypointTarget;
            args->followUp = NULL;
            args->runFollowUp = 1;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 4:
        frame->secondWalkResult = ((volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 5:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 6, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 6:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

f32 M09_M09_Guardteahouse_SitDownAtPostState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M09_M09_Guardteahouse_SitDownAtPostState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_SitDown_Frame Alllevels_Human_SitDown;
} M09_M09_Guardteahouse_SitDownAtPostState_run_Children;

f32 M09_M09_Guardteahouse_SitDownAtPostState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GuardTeahouseVars {
        u8 pad_000[0x28];
        const STATECONTROLLER *resumeState;
        u8 pad_02C[0x2F4];
        REF postSpot;
        s32 timedWait;
    };
    struct PostWaitFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_SitDownAtPostState_run_Frame, moveResult) - (SC_MEMBER_OFFSET(M09_M09_Guardteahouse_SitDownAtPostState_run_Frame, frameFlags) + 1)];
        SC_POINTER_TYPED_WORD(void *volatile) moveResult;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct IdleWaitArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        s32 mode;
        s32 duration;
    };
    typedef char check_gth_s2_layout[(sizeof(void *) != 4 || (sizeof(struct GuardTeahouseVars) == 0x328 && sizeof(struct PostWaitFrame) == 0x1C && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct IdleWaitArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Guardteahouse_Variables *vars = pSS->m_pScriptVariables;
    struct PostWaitFrame *frame = (struct PostWaitFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Guardteahouse_SitDownAtPostState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardteahouse_SitDownAtPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
        moveArgs->spot = vars->postSpot;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct IdleWaitArgs *waitArgs = (volatile struct IdleWaitArgs *)pFrame->m_pNextVariables;
        frame->moveResult = ((const struct MoveToSpotArgs *)waitArgs)->result;
        if (vars->timedWait != 0) {
            waitArgs->duration = 30;
            waitArgs->mode = 2;
            vars->idleState = &M09_M09_Guardteahouse_WaitAtPostState;
            waitArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_SitDown_fc);
            return SC_CONTINUE;
        case 3:
            frame->flags.b0 = ((const struct IdleWaitArgs *)pFrame->m_pNextVariables)->result.b0;
            goto loop_next;
        } else {
            waitArgs->duration = 0;
            waitArgs->mode = 2;
            waitArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_SitDown_fc);
            return SC_CONTINUE;
        case 4:
            frame->flags.b1 = ((const struct IdleWaitArgs *)pFrame->m_pNextVariables)->result.b0;
            goto loop_next;
        }
    }
    default:
loop_next:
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
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Guardteahouse_root_enter_Children;

f32 M09_M09_Guardteahouse_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Guardteahouse_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardteahouse_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guardwatchdoor_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->headLookAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/UpperBody/HeadLook");
        pScriptVariables->barkCount = 0;
        pScriptVariables->deadDogFound = 0;
        pScriptVariables->flag304_1 = 0;
        if (pScriptVariables->postSpot != 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Guardteahouse_SitDownAtPostState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Guardteahouse_CheckHitmanVisible(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guardteahouse_CheckHitmanVisible_Frame *frame;
    const volatile M09_M09_Guardteahouse_CheckHitmanVisible_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guardteahouse_CheckHitmanVisible_Frame *)pFrame;
    vframe = (const volatile M09_M09_Guardteahouse_CheckHitmanVisible_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->levelControlScript = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m09.m09_levelcontrol");
        alien = SF.GetAlienScriptState(vframe->levelControlScript);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if ((M09_M09_Guardwatchdoor_savedHitmanInFirstTriggerArea & 0xFF) || (M09_M09_Guardwatchdoor_savedHitmanInSecondTriggerArea & 0xFF)) {
            if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0 && !(((M09_M09_Levelcontrol_Variables *)alien->m_pScriptVariables)->listeners & 0x100)) {
                break;
            }
        }
        frame->time = ScriptImports.Engine__Gettime();
        frame->elapsed = vframe->time - M09_M09_Guardteahouse_savedStatic0;
        if (10.0f < vframe->elapsed) {
            __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
        break;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Guardteahouse_Imports(ScriptState *pSS) {
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M09_M09_Guardwatchdoor_Imports(pSS);
    SF.Input(&pScriptVariables->deadDog, sizeof(pScriptVariables->deadDog));
    SF.Input(&pScriptVariables->friendGuard, sizeof(pScriptVariables->friendGuard));
    SF.Input(&pScriptVariables->postSpot, sizeof(pScriptVariables->postSpot));
    SF.Input(&pScriptVariables->timedWait, sizeof(pScriptVariables->timedWait));
    SF.Input(&pScriptVariables->postWaypoint, sizeof(pScriptVariables->postWaypoint));
    SF.Input(&pScriptVariables->importedRef31C, sizeof(pScriptVariables->importedRef31C));
    SF.Input(&pScriptVariables->importedRef30C, sizeof(pScriptVariables->importedRef30C));
}

f32 M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct WarnDogFrame {
        LocalVarEntry header;
        s8 result;
        volatile FlagBits8 forceWarn;
        volatile FlagBits8 faceResult;
        u8 pad_17;
    };
    struct FaceHitmanArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    typedef char check_gth_c550_layout[(sizeof(void *) != 4 || (sizeof(struct WarnDogFrame) == 0x18 && sizeof(struct FaceHitmanArgs) == 0x20)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct WarnDogFrame *frame = (struct WarnDogFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(Alllevels_Human_TurnToFaceObject_Frame));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_TurnToFaceObject_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (frame->forceWarn.b0 || ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) {
            volatile struct FaceHitmanArgs *faceArgs = (volatile struct FaceHitmanArgs *)pFrame->m_pNextVariables;
            faceArgs->target = Alllevels_Perceptionconverter_savedHitman;
            faceArgs->flags.b0 = 1;
            ((volatile struct FaceHitmanArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
        frame->result = 0;
        break;
    case 2: {
        frame->faceResult.b0 = ((const struct FaceHitmanArgs *)pFrame->m_pNextVariables)->result.b0;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman);
        switch (M09_M09_Guardteahouse_savedStatic2) {
        case 0:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/LeaveDogAlongInTeaRoom/M09_LDAITR_01WGM");
            break;
        case 1:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/LeaveDogAlongInTeaRoom/M09_LDAITR_02WGM");
            break;
        case 2:
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/LeaveDogAlongInTeaRoom/M09_LDAITR_03WGM");
            break;
        }
        if ((s8)(M09_M09_Guardteahouse_savedStatic2 = (u8)(M09_M09_Guardteahouse_savedStatic2 + 1)) == 3) {
            M09_M09_Guardteahouse_savedStatic2 = 0;
        }
        frame->result = 1;
        break;
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M09_M09_Guardteahouse_ReactToDogBarkingState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SetPriority(pSS, 0);
        pScriptVariables->perception.level = eInterestlevel_Strange;
        if (pScriptVariables->barkCount >= 2) {
            pScriptVariables->barkCount = 1;
        }
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Guardteahouse_ReactToDogBarkingState_destroy(ScriptState *pSS) {
    enum { DeadDogFound = 1,
        SpeakOnArrival = 2 };
    ScriptBool *const barkReactionActive = (ScriptBool *)&M09_M09_Guardteahouse_savedBarkReactionActive;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M09_M09_Guardteahouse_Variables *guard = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        SF.SetPriority(pSS, 6);
        *barkReactionActive = 0;
        ScriptImports.Zactor__Lookat(pSS->m_rThis, 0);
        guard->perception.level = eInterestlevel_Neutral;
    }
    return __ob_rt_return(pSS);
}

void M09_M09_Guardteahouse_ReactToDogBarkingState_on_m09_dogbarking(ScriptState *pSS, ZMSG msg, void *pData) {
    M09_M09_Guardteahouse_savedStatic0 = ScriptImports.Engine__Gettime();
}

void M09_M09_Guardteahouse_ReactToDogBarkingState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_dogbarking:
        M09_M09_Guardteahouse_ReactToDogBarkingState_on_m09_dogbarking(pSS, msg, pData);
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
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M09_M09_Guardteahouse_CheckHitmanVisible_Frame M09_M09_Guardteahouse_CheckHitmanVisible;
    M09_M09_Guardteahouse_ReactIfDogIsDead_Frame M09_M09_Guardteahouse_ReactIfDogIsDead;
    M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone_Frame M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone;
} M09_M09_Guardteahouse_ReactToDogBarkingState_run_Children;

f32 M09_M09_Guardteahouse_ReactToDogBarkingState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct GuardTeahouseVars {
        u8 pad_000[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, barkCount)];
        s32 patrolPhase;
        REF spot2;
        REF lookTarget;
        REF windowActor;
        REF spot0;
        REF spot1;
    };
    struct LevelControlVars {
        u8 pad_00[4];
        ScriptFlagWord flags;
    };
    struct TeahousePatrolFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile REF levelControlScript;
        volatile s32 moveResult0;
        volatile s32 moveResult1;
        volatile s32 moveResult2;
    };
    struct MoveToSpotArgs {
        LocalVarEntry header;
        s32 result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr spot;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FaceTargetArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        uptr target;
    };
    struct WarnDogArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 forceWarn;
    };
    struct IdleAnimArgs {
        LocalVarEntry header;
        sptr mode;
    };
    typedef char check_gth_s3_layout[(sizeof(void *) != 4 || (sizeof(struct GuardTeahouseVars) == 0x320 && sizeof(struct LevelControlVars) == 0x8 && sizeof(struct TeahousePatrolFrame) == 0x28 && sizeof(struct MoveToSpotArgs) == 0x24 && sizeof(struct FaceTargetArgs) == 0x20 && sizeof(struct WarnDogArgs) == 0x18 && sizeof(struct IdleAnimArgs) == 0x18)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct GuardTeahouseVars *vars = (struct GuardTeahouseVars *)pSS->m_pScriptVariables;
    struct TeahousePatrolFrame *frame = (struct TeahousePatrolFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_pNextVariables = SF.Alloc(sizeof(M09_M09_Guardteahouse_ReactToDogBarkingState_run_Children));
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardteahouse_ReactToDogBarkingState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->patrolPhase == 0) {
            volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->spot0;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        case 2:
            frame->moveResult0 = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        } else if (vars->patrolPhase == 1) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                pSS->m_rThis, "/M09/Oneliners/RedNeckWarningLevel3/M09_RNWS3_02WGM");
            SF.SendCommand(vars->windowActor, MSG_m09_staybythewindow, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 3)) {
                return 0.0f;
            }
        case 3: {
            volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->spot1;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_RunToWaypoint_fc);
            return SC_CONTINUE;
        }
        case 4:
            frame->moveResult1 = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        } else if (vars->patrolPhase >= 2) {
            volatile struct MoveToSpotArgs *moveArgs = (volatile struct MoveToSpotArgs *)pFrame->m_pNextVariables;
            moveArgs->spot = vars->spot2;
            moveArgs->callback = NULL;
            moveArgs->flags.b0 = 0;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_WalkToWaypoint_fc);
            return SC_CONTINUE;
        case 5:
            frame->moveResult2 = ((const struct MoveToSpotArgs *)pFrame->m_pNextVariables)->result;
        }
        {
            volatile struct FaceTargetArgs *faceArgs = (volatile struct FaceTargetArgs *)pFrame->m_pNextVariables;
            vars->patrolPhase++;
            faceArgs->target = vars->lookTarget;
            faceArgs->flags.b0 = 1;
            ((volatile struct FaceTargetArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 6:
        frame->flags.b0 = ((const struct FaceTargetArgs *)pFrame->m_pNextVariables)->result.b0;
        __ob_rt_call(pSS, pFrame, 7, &M09_M09_Guardteahouse_ReactIfDogIsDead_fc);
        return SC_CONTINUE;
    case 7: {
        ScriptState *levelCtrlState;
        frame->levelControlScript = SF.FindScriptStateByRef(
            ScriptImports.Silevelcontrol__Getlevelcontrol(), "m09.m09_levelcontrol");
        levelCtrlState = SF.GetAlienScriptState(frame->levelControlScript);
        if (levelCtrlState == NULL) {
            return SC_TERMINATE;
        }
        if (!(((const struct LevelControlVars *)levelCtrlState->m_pScriptVariables)->flags.word & 0x100)) {
            ((volatile struct WarnDogArgs *)pFrame->m_pNextVariables)->forceWarn.b0 = 0;
            __ob_rt_call(pSS, pFrame, 8, &M09_M09_Guardteahouse_WarnHitmanToLeaveDogAlone_fc);
            return SC_CONTINUE;
        case 8:
            frame->flags.b1 = ((const struct WarnDogArgs *)pFrame->m_pNextVariables)->result.b0;
        }
        ((struct IdleAnimArgs *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 9:
        ((struct IdleAnimArgs *)pFrame->m_pNextVariables)->mode = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 10:
        __ob_rt_call(pSS, pFrame, 11, &M09_M09_Guardteahouse_CheckHitmanVisible_fc);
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

void M09_M09_Guardteahouse_on_m09_dogbarking(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    f32 now;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) && !(M09_M09_Guardteahouse_savedBarkReactionActive & 0xFF)) {
        now = ScriptImports.Engine__Gettime();
        if (10.0f < (now - M09_M09_Guardteahouse_savedStatic0)) {
            SF.SetPriority(pSS, 0);
            M09_M09_Guardteahouse_savedStatic0 = now;
            M09_M09_Guardteahouse_savedBarkReactionActive = 1;
            ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Guardteahouse_ReactToDogBarkingState;
            __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
        }
    }
    SF.Free(stateFrame);
}

void M09_M09_Guardteahouse_on_m09_friendguardfounddeaddog(ScriptState *pSS, ZMSG msg, void *pData) {
    enum { DeadDogFound = 1,
        SpeakOnArrival = 2 };
    typedef union {
        u32 value;
        struct {
            u32 deadDogFound : 1;
            u32 speakOnArrival : 1;
        } bits;
    } TeahouseFlags;
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, approachSource)];
        const STATECONTROLLER *returnState;
        u8 beforeInterest[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, perception.level) - SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, protectDoor)];
        eInterestlevel interest;
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, teahouseFlags) - SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, perception.dress)];
        TeahouseFlags flags;
        u8 beforeDeadDog[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, deadDog) - SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, barkCount)];
        REF deadDog;
    } TeahouseGuardVariables;
    typedef char check_teahouse_layout[(sizeof(void *) != 4 || sizeof(TeahouseGuardVariables) == 0x314) ? 1 : -1];
    TeahouseGuardVariables *guard = pSS->m_pScriptVariables;
    LocalVarEntry *pFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));

    if (pFrame == NULL) {
        ZDebugBreak();
    }
    if (guard->interest < eInterestlevel_Threatening) {
        if (!guard->flags.bits.deadDogFound) {
            guard->flags.bits.deadDogFound = 1;
            guard->flags.bits.speakOnArrival = 1;
            ((ScriptStateChangeArguments *)pFrame)->target = &M09_M09_Guardteahouse_GoToDeadDogState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        }
    }
    SF.Free(pFrame);
}

void M09_M09_Guardteahouse_on_m09_staybythewindow(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if ((u32)pScriptVariables->perception.level < eInterestlevel_Suspicious) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M09_M09_Guardteahouse_StayByWindowState;
        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

typedef union {
    M09_M09_Guardteahouse_SayGuardFindsDeadDogLine_Frame M09_M09_Guardteahouse_SayGuardFindsDeadDogLine;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Guardteahouse_ReportDeadDogFound_Children;

f32 M09_M09_Guardteahouse_ReportDeadDogFound(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    s32 teahouseFlags2;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Guardteahouse_ReportDeadDogFound_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardteahouse_ReportDeadDogFound_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        teahouseFlags2 = pScriptVariables->teahouseFlags;
        if (!(teahouseFlags2 & 1)) {
            pScriptVariables->teahouseFlags = teahouseFlags2 | 1;
            __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guardteahouse_SayGuardFindsDeadDogLine_fc);
            return SC_CONTINUE;
        }
        break;
    case 2:
        SF.SendCommand(pScriptVariables->friendGuard, MSG_m09_friendguardfounddeaddog, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M09_M09_Guardteahouse_GoToDeadDogState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    LocalVarEntry header;
    M09_M09_Guardteahouse_ReactIfDogIsDead_Frame M09_M09_Guardteahouse_ReactIfDogIsDead;
} M09_M09_Guardteahouse_ReactToStrangePerception_Children;

f32 M09_M09_Guardteahouse_ReactToStrangePerception(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M09_M09_Guardteahouse_ReactToStrangePerception_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardteahouse_ReactToStrangePerception_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->perception.source == pScriptVariables->deadDog) {
            __ob_rt_call(pSS, pFrame, 2, &M09_M09_Guardteahouse_ReactIfDogIsDead_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Civilian_ReactToStrangePerception_fc);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M09_M09_Guardteahouse_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m09_friendguardfounddeaddog:
        M09_M09_Guardteahouse_on_m09_friendguardfounddeaddog(pSS, msg, pData);
        return;
    case MSG_m09_dogbarking:
        M09_M09_Guardteahouse_on_m09_dogbarking(pSS, msg, pData);
        return;
    case MSG_m09_staybythewindow:
        M09_M09_Guardteahouse_on_m09_staybythewindow(pSS, msg, pData);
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

f32 M09_M09_Guardteahouse_SayGuardFindsDeadDogLine(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile f32 roll;
    } SpeechFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    SpeechFrame *frame = (SpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->roll = ScriptImports.Engine__Random();
        if (frame->roll < 0.5f) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M09/Oneliners/GuardFindsDeadDog/M09_GFDD_01WGM");
        } else {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M09/Oneliners/GuardFindsDeadDog/M09_GFDD_02WGM");
        }
    }
    return __ob_rt_return(pSS);
}

f32 M09_M09_Guardteahouse_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M09_M09_Guardteahouse_root_enter_fc);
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

f32 M09_M09_Guardteahouse_GoToDeadDogState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    u32 inputSize;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Perceptionconverter_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->tension = eInterestlevel_Strange;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
        return SC_CONTINUE;
    case 2:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M09_M09_Guardteahouse_GoToDeadDogState_run_Children;

f32 M09_M09_Guardteahouse_GoToDeadDogState_run(ScriptState *pSS) {
    enum { DeadDogFound = 1,
        SpeakOnArrival = 2 };
    typedef union {
        u32 value;
        struct {
            u32 deadDogFound : 1;
            u32 speakOnArrival : 1;
        } bits;
    } TeahouseFlags;
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, approachSource)];
        const STATECONTROLLER *returnState;
        u8 beforeInterest[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, perception.level) - SC_MEMBER_END(M09_M09_Guardteahouse_Variables, approachSource)];
        eInterestlevel interest;
        u8 beforeFlags[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, teahouseFlags) - SC_MEMBER_END(M09_M09_Guardteahouse_Variables, perception.level)];
        TeahouseFlags flags;
        u8 beforeDeadDog[SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, deadDog) - SC_MEMBER_OFFSET(M09_M09_Guardteahouse_Variables, barkCount)];
        REF deadDog;
    } TeahouseGuardVariables;
    typedef char check_teahouse_layout[(sizeof(void *) != 4 || sizeof(TeahouseGuardVariables) == 0x314) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 turned;
        u8 animate : 1;
        u8 : 7;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } TurnArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 beforeTarget[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        volatile u8 turnedTowardDog : 1;
        volatile u8 turnedAfterApproach : 1;
        u8 : 6;
        u8 padding[3];
        volatile ScriptArgumentWord approachResult;
    } InvestigationFrame;
    LocalVarEntry *pFrame;
    LocalVarEntry *childFrame;
    InvestigationFrame *frame;
    TeahouseGuardVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    frame = (InvestigationFrame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        childFrame = SF.Alloc(sizeof(M09_M09_Guardteahouse_GoToDeadDogState_run_Children));
        pFrame->m_pNextVariables = childFrame;
        if (childFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M09_M09_Guardteahouse_GoToDeadDogState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = variables->deadDog;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnedTowardDog = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->target = variables->deadDog;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        ((volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = variables->deadDog;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 4:
        frame->turnedAfterApproach = ((const TurnArguments *)pFrame->m_pNextVariables)->turned;
        if (variables->flags.value & SpeakOnArrival) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M09/Oneliners/GuardFindsDeadDog/M09_GFDD_03WGM");
        }
        variables->flags.bits.speakOnArrival = 0;
        if (variables->returnState != NULL) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->returnState;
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

void M09_M09_Guardteahouse_StaticImports(ScriptState *pSS) {
}

void M09_M09_Guardteahouse_Initialize(void) {
    M09_M09_Guardteahouse_savedBarkReactionActive = 0;
    M09_M09_Guardteahouse_savedStatic0 = -99.0f;
    M09_M09_Guardteahouse_savedStatic2 = 0;
    M09_M09_Guardteahouse_savedStatic3 = 0;
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M09_M09_Guardteahouse_StayByWindowState_run_Children;

f32 M09_M09_Guardteahouse_StayByWindowState_run(ScriptState *pSS) {
    const FUNCTIONCONTROLLER *virtualFunction;
    LocalVarEntry *pFrame;
    M09_M09_Guardteahouse_StayByWindowState_run_Frame *frame;
    LocalVarEntry *next;
    Alllevels_Basefunc_RunToWaypoint_Frame *next2;
    LocalVarEntry *child;
    u16 frameSize = sizeof(M09_M09_Guardteahouse_StayByWindowState_run_Children);
    u16 inputSize;
    M09_M09_Guardteahouse_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M09_M09_Guardteahouse_StayByWindowState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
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
        next2 = (Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        *(volatile SC_ARGUMENT_SLOT *)&next2->target = SC_ARGUMENT_WORD(pScriptVariables->postWaypoint);
        *(volatile SC_POINTER_SLOT(s32) *)&next2->followUp = 0;
        *(volatile u8 *)&next2->seatIndex = *(volatile u8 *)&next2->seatIndex & 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        frame->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)next)->result;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)next)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4:
        virtualFunction = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle);
        __ob_rt_call(pSS, pFrame, 5, virtualFunction);
        return SC_CONTINUE;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        break;
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    }
    return 0.0f;
}

void M09_M09_Guardteahouse_UnpackResources(ScriptState *pSS) {
}

void M09_M09_Guardteahouse_UnpackStaticResources(ScriptState *pSS) {
}
