#include "openblood/decompiled.h"
#include "Alllevels/Guard.h"

#define M10_M10_CHECKPOINTGUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 flags2DC; \
        struct { \
            u8 mayPass : 1; \
            u8 flag2DC_1 : 1; \
            u8 hitmanSeen : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF frontArea; \
    REF backArea; \
    REF watchTarget; \
    REF firstWatchPost; \
    REF firstWatchArea; \
    REF secondWatchPost; \
    REF secondWatchArea; \
    REF keycards; \
    anim sitRelaxedAnim; \
    u8 unknown302[2]; \
    REF allowedSuits;

typedef struct {
    M10_M10_CHECKPOINTGUARD_VARIABLES
} M10_M10_Checkpointguard_Variables;
typedef char check_m10_m10_checkpointguard_variables[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_Variables) == 0x308) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const char *speech;
    union {
        u32 callFlags;
        struct {
            u8 lookedAtHitman : 1;
            u8 sawHitman : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 approachResult;
    s32 attempt;
} M10_M10_Checkpointguard_DenyAccess_Frame;
typedef char check_m10_m10_checkpointguard_denyaccess_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_DenyAccess_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} M10_M10_Checkpointguard_SetIdleState_Frame;
typedef char check_m10_m10_checkpointguard_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_SetIdleState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 mayPass;
        struct {
            u16 : 8;
            u16 suitAllowed : 1;
            u16 hasKeycard : 1;
            u16 : 6;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M10_M10_Checkpointguard_CheckHitmanMayPass_Frame;
typedef char check_m10_m10_checkpointguard_checkhitmanmaypass_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_CheckHitmanMayPass_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 found;
    u8 unknown15[3];
    s32 index;
} M10_M10_Checkpointguard_HasAnyKeycard_Frame;
typedef char check_m10_m10_checkpointguard_hasanykeycard_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_HasAnyKeycard_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 inside;
    u8 unknown15[3];
    v3 hitmanPosition;
} M10_M10_Checkpointguard_IsHitmanInBackArea_Frame;
typedef char check_m10_m10_checkpointguard_ishitmaninbackarea_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_IsHitmanInBackArea_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 inside;
    u8 unknown15[3];
    v3 hitmanPosition;
} M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame;
typedef char check_m10_m10_checkpointguard_ishitmaninfrontarea_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 inside;
    u8 unknown15[3];
    u32 box;
    u32 obj;
    v3 objectPosition;
} M10_M10_Checkpointguard_IsObjectInsideBox_Frame;
typedef char check_m10_m10_checkpointguard_isobjectinsidebox_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_IsObjectInsideBox_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 found;
    u8 unknown15[3];
    s32 index;
} M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame;
typedef char check_m10_m10_checkpointguard_iswearingallowedsuit_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 minVal;
    s32 maxVal;
    s32 randomValue;
} M10_M10_Checkpointguard_RandomIntInRange_Frame;
typedef char check_m10_m10_checkpointguard_randomintinrange_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_RandomIntInRange_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M10_M10_Checkpointguard_FaceHitmanState_run_Frame;
typedef char check_m10_m10_checkpointguard_facehitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_FaceHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} M10_M10_Checkpointguard_WatchTargetState_run_Frame;
typedef char check_m10_m10_checkpointguard_watchtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(M10_M10_Checkpointguard_WatchTargetState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Human_savedAnim_AI_Deny_Access_01;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M10_M10_Checkpointguard_CheckHitmanMayPass_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_HasAnyKeycard_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_IsWearingAllowedSuit_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_DenyAccess_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_root_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_FaceHitmanState_run_fc;
const STATECONTROLLER M10_M10_Checkpointguard_FaceHitmanState;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_WatchTargetState_run_fc;
const STATECONTROLLER M10_M10_Checkpointguard_WatchTargetState;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_ReturnToWatchState_run_fc;
const STATECONTROLLER M10_M10_Checkpointguard_ReturnToWatchState;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_RandomIntInRange_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_IsHitmanInFrontArea_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_IsHitmanInBackArea_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_IsObjectInsideBox_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_root_run_fc;
const STATECONTROLLER M10_M10_Checkpointguard_root;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_SetIdleState_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_DenyAccessState_enter_fc;
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_DenyAccessState_run_fc;
const STATECONTROLLER M10_M10_Checkpointguard_DenyAccessState;
f32 M10_M10_Checkpointguard_CheckHitmanMayPass(ScriptState *pSS);
f32 M10_M10_Checkpointguard_HasAnyKeycard(ScriptState *pSS);
f32 M10_M10_Checkpointguard_IsWearingAllowedSuit(ScriptState *pSS);
f32 M10_M10_Checkpointguard_DenyAccess(ScriptState *pSS);
f32 M10_M10_Checkpointguard_root_enter(ScriptState *pSS);
f32 M10_M10_Checkpointguard_FaceHitmanState_run(ScriptState *pSS);
void M10_M10_Checkpointguard_Imports(ScriptState *pSS);
f32 M10_M10_Checkpointguard_WatchTargetState_run(ScriptState *pSS);
f32 M10_M10_Checkpointguard_ReturnToWatchState_run(ScriptState *pSS);
f32 M10_M10_Checkpointguard_RandomIntInRange(ScriptState *pSS);
f32 M10_M10_Checkpointguard_IsHitmanInFrontArea(ScriptState *pSS);
f32 M10_M10_Checkpointguard_IsHitmanInBackArea(ScriptState *pSS);
f32 M10_M10_Checkpointguard_IsObjectInsideBox(ScriptState *pSS);
void M10_M10_Checkpointguard_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Checkpointguard_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData);
void M10_M10_Checkpointguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M10_M10_Checkpointguard_root_run(ScriptState *pSS);
void M10_M10_Checkpointguard_StaticImports(ScriptState *pSS);
void M10_M10_Checkpointguard_Initialize(void);
f32 M10_M10_Checkpointguard_SetIdleState(ScriptState *pSS);
void M10_M10_Checkpointguard_UnpackResources(ScriptState *pSS);
void M10_M10_Checkpointguard_UnpackStaticResources(ScriptState *pSS);
f32 M10_M10_Checkpointguard_DenyAccessState_enter(ScriptState *pSS);
f32 M10_M10_Checkpointguard_DenyAccessState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M10_M10_Checkpointguard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &Alllevels_Guard_EnterIdle_fc,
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
    &M10_M10_Checkpointguard_IsObjectInsideBox_fc,
    &M10_M10_Checkpointguard_CheckHitmanMayPass_fc,
    &M10_M10_Checkpointguard_IsWearingAllowedSuit_fc,
    &M10_M10_Checkpointguard_IsHitmanInBackArea_fc,
};
enum {
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M10_M10_Checkpointguard_virtual_states[] = {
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
    &M10_M10_Checkpointguard_WatchTargetState,
    &M10_M10_Checkpointguard_DenyAccessState,
};
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_CheckHitmanMayPass_fc = { M10_M10_Checkpointguard_CheckHitmanMayPass, sizeof(M10_M10_Checkpointguard_CheckHitmanMayPass_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_CheckHitmanMayPass_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_HasAnyKeycard_fc = { M10_M10_Checkpointguard_HasAnyKeycard, sizeof(M10_M10_Checkpointguard_HasAnyKeycard_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_HasAnyKeycard_Frame, index), 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_IsWearingAllowedSuit_fc = { M10_M10_Checkpointguard_IsWearingAllowedSuit, sizeof(M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame, index), 0 };
static unsigned short M10_M10_Checkpointguard_DenyAccess_fc_strings[] = { FIXUP_STRINGS, SC_MEMBER_OFFSET(M10_M10_Checkpointguard_DenyAccess_Frame, speech), SC_MEMBER_END(M10_M10_Checkpointguard_DenyAccess_Frame, speech), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_DenyAccess_fc = { M10_M10_Checkpointguard_DenyAccess, sizeof(M10_M10_Checkpointguard_DenyAccess_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_DenyAccess_Frame, callFlags), M10_M10_Checkpointguard_DenyAccess_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_root_enter_fc = { M10_M10_Checkpointguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_FaceHitmanState_run_fc = { M10_M10_Checkpointguard_FaceHitmanState_run, sizeof(M10_M10_Checkpointguard_FaceHitmanState_run_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_FaceHitmanState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_WatchTargetState_run_fc = { M10_M10_Checkpointguard_WatchTargetState_run, sizeof(M10_M10_Checkpointguard_WatchTargetState_run_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_WatchTargetState_run_Frame, runResult), 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_ReturnToWatchState_run_fc = { M10_M10_Checkpointguard_ReturnToWatchState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_RandomIntInRange_fc = { M10_M10_Checkpointguard_RandomIntInRange, sizeof(M10_M10_Checkpointguard_RandomIntInRange_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_RandomIntInRange_Frame, randomValue), 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_IsHitmanInFrontArea_fc = { M10_M10_Checkpointguard_IsHitmanInFrontArea, sizeof(M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame, hitmanPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_IsHitmanInBackArea_fc = { M10_M10_Checkpointguard_IsHitmanInBackArea, sizeof(M10_M10_Checkpointguard_IsHitmanInBackArea_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_IsHitmanInBackArea_Frame, hitmanPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_IsObjectInsideBox_fc = { M10_M10_Checkpointguard_IsObjectInsideBox, sizeof(M10_M10_Checkpointguard_IsObjectInsideBox_Frame), SC_LOCALS_SIZE(M10_M10_Checkpointguard_IsObjectInsideBox_Frame, objectPosition), 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_root_run_fc = { M10_M10_Checkpointguard_root_run, sizeof(LocalVarEntry), 0, 0 };
static unsigned short M10_M10_Checkpointguard_SetIdleState_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M10_M10_Checkpointguard_SetIdleState_Frame, nextState), SC_MEMBER_END(M10_M10_Checkpointguard_SetIdleState_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_SetIdleState_fc = { M10_M10_Checkpointguard_SetIdleState, sizeof(M10_M10_Checkpointguard_SetIdleState_Frame), 0, M10_M10_Checkpointguard_SetIdleState_fc_strings };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_DenyAccessState_enter_fc = { M10_M10_Checkpointguard_DenyAccessState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M10_M10_Checkpointguard_DenyAccessState_run_fc = { M10_M10_Checkpointguard_DenyAccessState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M10_M10_Checkpointguard_root = { &M10_M10_Checkpointguard_root_run_fc, &M10_M10_Checkpointguard_root_enter_fc, 0, 0, M10_M10_Checkpointguard_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M10_M10_Checkpointguard_FaceHitmanState = { &M10_M10_Checkpointguard_FaceHitmanState_run_fc, 0, 0, 0, M10_M10_Checkpointguard_functions, 2, 6, &M10_M10_Checkpointguard_root, 0 };
const STATECONTROLLER M10_M10_Checkpointguard_WatchTargetState = { &M10_M10_Checkpointguard_WatchTargetState_run_fc, 0, 0, 0, M10_M10_Checkpointguard_functions, 2, 6, &M10_M10_Checkpointguard_root, 0 };
const STATECONTROLLER M10_M10_Checkpointguard_ReturnToWatchState = { &M10_M10_Checkpointguard_ReturnToWatchState_run_fc, 0, 0, 0, M10_M10_Checkpointguard_functions, 2, 6, &M10_M10_Checkpointguard_root, 0 };
const STATECONTROLLER M10_M10_Checkpointguard_DenyAccessState = { &M10_M10_Checkpointguard_DenyAccessState_run_fc, &M10_M10_Checkpointguard_DenyAccessState_enter_fc, 0, 0, M10_M10_Checkpointguard_functions, 2, 6, &M10_M10_Checkpointguard_root, 0 };
static const SCRIPTIMPORT M10_M10_Checkpointguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M10_M10_Checkpointguard_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M10_M10_Checkpointguard = {
    "M10_M10_Checkpointguard",
    sizeof(M10_M10_Checkpointguard_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M10_M10_Checkpointguard_root,
    &__ob_script_Alllevels_Guard,
    M10_M10_Checkpointguard_virtual_states,
    M10_M10_Checkpointguard_ProcessMessage,
    M10_M10_Checkpointguard_Initialize,
    M10_M10_Checkpointguard_statics,
    M10_M10_Checkpointguard_Imports,
    M10_M10_Checkpointguard_StaticImports,
    M10_M10_Checkpointguard_UnpackResources,
    M10_M10_Checkpointguard_UnpackStaticResources,
    M10_M10_Checkpointguard_properties
};

f32 M10_M10_Checkpointguard_CheckHitmanMayPass(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s8 found;
        u8 padding[3];
        s32 index;
    } ListSearchFrame;
    typedef char check_list_search_frame[(sizeof(void *) != 4 || sizeof(ListSearchFrame) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s8 permitted;
        u8 suitAllowed : 1;
        u8 hasKeycard : 1;
    } PermissionFrame;
    typedef char check_permission_frame[(sizeof(void *) != 4 || sizeof(PermissionFrame) == 0x18) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    PermissionFrame *frame = (PermissionFrame *)pFrame;
    volatile M10_M10_Checkpointguard_CheckHitmanMayPass_Frame *checks = (volatile M10_M10_Checkpointguard_CheckHitmanMayPass_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(ListSearchFrame));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ListSearchFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Checkpointguard_IsWearingAllowedSuit_fc);
        return SC_CONTINUE;
    case 2:
        checks->suitAllowed = ((M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame *)pFrame->m_pNextVariables)->found;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Checkpointguard_HasAnyKeycard_fc);
        return SC_CONTINUE;
    case 3:
        checks->hasKeycard = ((M10_M10_Checkpointguard_HasAnyKeycard_Frame *)pFrame->m_pNextVariables)->found;
        frame->permitted = checks->suitAllowed || checks->hasKeycard;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M10_M10_Checkpointguard_HasAnyKeycard(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Checkpointguard_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Checkpointguard_HasAnyKeycard_Frame *frame = (M10_M10_Checkpointguard_HasAnyKeycard_Frame *)pFrame;
    const volatile M10_M10_Checkpointguard_HasAnyKeycard_Frame *saved = (const volatile M10_M10_Checkpointguard_HasAnyKeycard_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->index = 0;
        for (;;) {
        case 2:
        case 4:
            if (saved->index >= ScriptImports.Zlist__Getcount(variables->keycards)) {
                break;
            }
            if (ScriptImports.Silevelcontrol__Isiteminhminventory(
                    ScriptImports.Zlist__Getref(variables->keycards, saved->index))) {
                frame->found = 1;
finish:
                return __ob_rt_return(pSS);
            }
        case 3:
            frame->index = saved->index + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->found = 0;
        goto finish;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Checkpointguard_IsWearingAllowedSuit(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M10_M10_Checkpointguard_Variables *variables = pSS->m_pScriptVariables;
    M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame *frame = (M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame *)pFrame;
    const volatile M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame *saved = (const volatile M10_M10_Checkpointguard_IsWearingAllowedSuit_Frame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->index = 0;
        for (;;) {
        case 2:
        case 4:
            if (saved->index >= ScriptImports.Zlist__Getcount(variables->allowedSuits)) {
                break;
            }
            if (ScriptImports.Zlist__Getref(variables->allowedSuits, saved->index) ==
                ScriptImports.Silevelcontrol__Getcurrenthitmansuit()) {
                frame->found = 1;
finish:
                return __ob_rt_return(pSS);
            }
        case 3:
            frame->index = saved->index + 1;
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        }
    case 5:
        frame->found = 0;
        goto finish;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
} M10_M10_Checkpointguard_DenyAccess_Children;

f32 M10_M10_Checkpointguard_DenyAccess(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const char *speech;
        u8 lookedAtHitman : 1;
        u8 sawHitman : 1;
        u8 padding[3];
        s32 approachResult;
        s32 attempt;
    } DenyAccessFrame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 distance;
        f32 timeLimit;
        REF target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        u8 lookedAt : 1;
        u8 : 7;
        u8 keepLooking : 1;
        u8 : 7;
        u8 padding[2];
        f32 duration;
        uptr target;
    } LookAtArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Checkpointguard_DenyAccess_Children),
        PlayOnce = 1,
        LookAttempts = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile DenyAccessFrame *frame = (volatile DenyAccessFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile ApproachArguments *approach = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = Alllevels_Perceptionconverter_savedHitman;
        approach->timeLimit = -500.0f;
        approach->callback = NULL;
        approach->distance = 20.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_FollowObjectRunning_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->result;
    case 3:
    case 4:
waitForHitman:
        if (!ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            if (__ob_rt_check_timeout(pSS, 5)) {
                return 0.0f;
            }
        case 5:
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->keepLooking = 1;
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 7: {
        volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *playback;
        ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, frame->speech);
        playback = (volatile Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame *)pFrame->m_pNextVariables;
        playback->clip = Alllevels_Human_savedAnim_AI_Deny_Access_01;
        playback->playbackMode = PlayOnce;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6:
        frame->sawHitman = ((const LookAtArguments *)pFrame->m_pNextVariables)->lookedAt;
        goto waitForHitman;
    case 8:
        frame->attempt = 0;
        for (;;) {
        case 9:
        case 13:
            if (frame->attempt >= LookAttempts) {
                break;
            }
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->keepLooking = 1;
            ((volatile LookAtArguments *)pFrame->m_pNextVariables)->duration = 10.0f;
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        case 10:
            frame->lookedAtHitman = ((const LookAtArguments *)pFrame->m_pNextVariables)->lookedAt;
            pFrame->m_lFunctionIndex = 11;
            return 1.0f;
        case 11:
        case 12:
            frame->attempt++;
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
        }
        break;
    case 14:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Guard_root_enter_Frame Alllevels_Guard_root_enter;
    M10_M10_Checkpointguard_SetIdleState_Frame M10_M10_Checkpointguard_SetIdleState;
} M10_M10_Checkpointguard_root_enter_Children;

f32 M10_M10_Checkpointguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M10_M10_Checkpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Checkpointguard_root_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Checkpointguard_root_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->flag2DC_1 = 1;
        pScriptVariables->watchTarget = pScriptVariables->firstWatchPost;
        pScriptVariables->sitRelaxedAnim = ScriptImports.Zlink__Getanim(pSS->m_rThis, "/Sit/SitRelaxed");
        pScriptVariables->mayPass = 0;
        pScriptVariables->hitmanSeen = 0;
        ((M10_M10_Checkpointguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Checkpointguard_ReturnToWatchState;
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Checkpointguard_SetIdleState_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    M10_M10_Checkpointguard_SetIdleState_Frame M10_M10_Checkpointguard_SetIdleState;
} M10_M10_Checkpointguard_FaceHitmanState_run_Children;

f32 M10_M10_Checkpointguard_FaceHitmanState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Checkpointguard_FaceHitmanState_run_Frame *frame;
    volatile M10_M10_Checkpointguard_FaceHitmanState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Checkpointguard_FaceHitmanState_run_Frame *)pFrame;
    vframe = (volatile M10_M10_Checkpointguard_FaceHitmanState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Checkpointguard_FaceHitmanState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Checkpointguard_FaceHitmanState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->target = (s32)(Alllevels_Perceptionconverter_savedHitman);
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->quickTurn = 1;
        ((volatile Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 2:
        frame->turnFlags = (vframe->turnFlags & 0xFE) | (((Alllevels_Human_TurnToFaceObject_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 3:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 4: {
        ((volatile M10_M10_Checkpointguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Checkpointguard_WatchTargetState;
    }
        __ob_rt_call(pSS, pFrame, 5, &M10_M10_Checkpointguard_SetIdleState_fc);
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

void M10_M10_Checkpointguard_Imports(ScriptState *pSS) {
    M10_M10_Checkpointguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->keycards, sizeof(pScriptVariables->keycards));
    SF.Input(&pScriptVariables->allowedSuits, sizeof(pScriptVariables->allowedSuits));
    SF.Input(&pScriptVariables->frontArea, sizeof(pScriptVariables->frontArea));
    SF.Input(&pScriptVariables->backArea, sizeof(pScriptVariables->backArea));
    SF.Input(&pScriptVariables->firstWatchPost, sizeof(pScriptVariables->firstWatchPost));
    SF.Input(&pScriptVariables->secondWatchPost, sizeof(pScriptVariables->secondWatchPost));
    SF.Input(&pScriptVariables->firstWatchArea, sizeof(pScriptVariables->firstWatchArea));
    SF.Input(&pScriptVariables->secondWatchArea, sizeof(pScriptVariables->secondWatchArea));
}

typedef union {
    Alllevels_Basefunc_RunToWaypoint_Frame Alllevels_Basefunc_RunToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
} M10_M10_Checkpointguard_WatchTargetState_run_Children;

f32 M10_M10_Checkpointguard_WatchTargetState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Checkpointguard_WatchTargetState_run_Frame *frame;
    LocalVarEntry *child;
    M10_M10_Checkpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Checkpointguard_WatchTargetState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Checkpointguard_WatchTargetState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Checkpointguard_WatchTargetState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        const M10_M10_Checkpointguard_Variables *variables = pScriptVariables;
        volatile Alllevels_Basefunc_RunToWaypoint_Frame *arguments = (volatile Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables;
        arguments->target = variables->watchTarget;
        arguments->followUp = NULL;
        arguments->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        frame->runResult = ((Alllevels_Basefunc_RunToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        }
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

f32 M10_M10_Checkpointguard_ReturnToWatchState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Checkpointguard_SetIdleState_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Checkpointguard_SetIdleState_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Checkpointguard_SetIdleState_Frame *)pFrame->m_pNextVariables)->nextState = &M10_M10_Checkpointguard_WatchTargetState;
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Checkpointguard_SetIdleState_fc);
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

f32 M10_M10_Checkpointguard_RandomIntInRange(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Checkpointguard_RandomIntInRange_Frame *frame;
    const volatile M10_M10_Checkpointguard_RandomIntInRange_Frame *vframe;
    s32 minVal2;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Checkpointguard_RandomIntInRange_Frame *)pFrame;
    vframe = (const volatile M10_M10_Checkpointguard_RandomIntInRange_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        minVal2 = vframe->minVal;
        frame->randomValue = (s32)((f32)minVal2 + (ScriptImports.Engine__Random() * (f32)((vframe->maxVal - vframe->minVal) + 1)));
        if (vframe->randomValue > vframe->maxVal) {
            frame->randomValue = vframe->maxVal;
        }
        frame->result = vframe->randomValue;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Checkpointguard_IsHitmanInFrontArea(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame *frame;
    v3 *hitmanPosition;
    M10_M10_Checkpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame *)pFrame;
    hitmanPosition = &frame->hitmanPosition;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(hitmanPosition, Alllevels_Perceptionconverter_savedHitman);
        frame->inside = ScriptImports.Scene__Isposinsidebox(pScriptVariables->frontArea, hitmanPosition);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Checkpointguard_IsHitmanInBackArea(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Checkpointguard_IsHitmanInBackArea_Frame *frame;
    v3 *hitmanPosition;
    M10_M10_Checkpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Checkpointguard_IsHitmanInBackArea_Frame *)pFrame;
    hitmanPosition = &frame->hitmanPosition;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(hitmanPosition, Alllevels_Perceptionconverter_savedHitman);
        frame->inside = ScriptImports.Scene__Isposinsidebox(pScriptVariables->backArea, hitmanPosition);
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Checkpointguard_IsObjectInsideBox(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Checkpointguard_IsObjectInsideBox_Frame *frame;
    const volatile M10_M10_Checkpointguard_IsObjectInsideBox_Frame *vframe;
    v3 *objectPosition;

    pFrame = __ob_rt_frame(pSS);
    frame = (M10_M10_Checkpointguard_IsObjectInsideBox_Frame *)pFrame;
    vframe = (const volatile M10_M10_Checkpointguard_IsObjectInsideBox_Frame *)pFrame;
    objectPosition = &frame->objectPosition;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Scene__Getobjectposition(objectPosition, vframe->obj);
        frame->inside = ScriptImports.Scene__Isposinsidebox(vframe->box, objectPosition);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M10_M10_Checkpointguard_CheckHitmanMayPass_Frame M10_M10_Checkpointguard_CheckHitmanMayPass;
    M10_M10_Checkpointguard_IsHitmanInBackArea_Frame M10_M10_Checkpointguard_IsHitmanInBackArea;
    M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame M10_M10_Checkpointguard_IsHitmanInFrontArea;
    M10_M10_Checkpointguard_SetIdleState_Frame M10_M10_Checkpointguard_SetIdleState;
} M10_M10_Checkpointguard_on_checkinsideenter_Children;

void M10_M10_Checkpointguard_on_checkinsideenter(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *nextState;
    } NextStateArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Checkpointguard_on_checkinsideenter_Children),
        WarnBelowAlertLevel = 3,
        ReturnBelowAlertLevel = 4 };
    M10_M10_Checkpointguard_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(ChildFrameSize);
    const REF *area;
    const STATECONTROLLER *state;
    const STATECONTROLLER *watchState;
    volatile u8 insideBackArea;
    volatile u8 permitted;
    volatile u8 insideFrontArea;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
        variables->hitmanSeen = 1;
    }
    watchState = &M10_M10_Checkpointguard_WatchTargetState;
    area = pData;
    state = pSS->m_pStateController;
    if (*area == variables->firstWatchArea) {
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)frame)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, frame, 5, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        variables->watchTarget = variables->firstWatchPost;
        if (state == watchState) {
            ((NextStateArguments *)frame)->nextState = state;
            __ob_rt_call(pSS, frame, 6, &M10_M10_Checkpointguard_SetIdleState_fc);
        }
    } else if (*area == variables->secondWatchArea) {
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)frame)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, frame, 7, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        variables->watchTarget = variables->secondWatchPost;
        if (state == watchState) {
            ((NextStateArguments *)frame)->nextState = state;
            __ob_rt_call(pSS, frame, 8, &M10_M10_Checkpointguard_SetIdleState_fc);
        }
    } else {
        __ob_rt_call(pSS, frame, 9, &M10_M10_Checkpointguard_IsHitmanInBackArea_fc);
        insideBackArea = ((M10_M10_Checkpointguard_CheckHitmanMayPass_Frame *)frame)->mayPass;
        if (*area == variables->frontArea && !insideBackArea) {
            __ob_rt_call(pSS, frame, 10, &M10_M10_Checkpointguard_CheckHitmanMayPass_fc);
            permitted = *(const s8 *)&((M10_M10_Checkpointguard_SetIdleState_Frame *)frame)->nextState;
            variables->mayPass = permitted;
            if (!variables->mayPass && (variables->perception.level) < WarnBelowAlertLevel) {
                ((NextStateArguments *)frame)->nextState = &M10_M10_Checkpointguard_DenyAccessState;
                __ob_rt_call(pSS, frame, 11, &M10_M10_Checkpointguard_SetIdleState_fc);
            }
        } else {
            __ob_rt_call(pSS, frame, 12, &M10_M10_Checkpointguard_IsHitmanInFrontArea_fc);
            insideFrontArea = ((M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame *)frame)->inside;
            if (*area == variables->backArea && !insideFrontArea) {
                variables->mayPass = 1;
            }
        }
    }
    SF.Free(frame);
}

typedef union {
    Alllevels_Human_MakeActorVisible_Frame Alllevels_Human_MakeActorVisible;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M10_M10_Checkpointguard_IsHitmanInBackArea_Frame M10_M10_Checkpointguard_IsHitmanInBackArea;
    M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame M10_M10_Checkpointguard_IsHitmanInFrontArea;
    M10_M10_Checkpointguard_SetIdleState_Frame M10_M10_Checkpointguard_SetIdleState;
} M10_M10_Checkpointguard_on_checkinsideleave_Children;

void M10_M10_Checkpointguard_on_checkinsideleave(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER *nextState;
    } NextStateArguments;
    enum { ChildFrameSize = sizeof(M10_M10_Checkpointguard_on_checkinsideleave_Children),
        WarnBelowAlertLevel = 3,
        ReturnBelowAlertLevel = 4 };
    M10_M10_Checkpointguard_Variables *variables = pSS->m_pScriptVariables;
    LocalVarEntry *frame = SF.Alloc(ChildFrameSize);
    const REF *area = pData;
    volatile u8 insideBackArea;
    volatile u8 insideFrontArea;

    if (frame == NULL) {
        ZDebugBreak();
    }
    if (*area == variables->firstWatchArea) {
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)frame)->target = 0;
        __ob_rt_call(pSS, frame, 13, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
    } else if (*area == variables->secondWatchArea) {
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)frame)->target = 0;
        __ob_rt_call(pSS, frame, 14, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
    } else if (*area == variables->frontArea) {
        __ob_rt_call(pSS, frame, 15, &M10_M10_Checkpointguard_IsHitmanInBackArea_fc);
        insideBackArea = *(u8 *)&((M10_M10_Checkpointguard_SetIdleState_Frame *)frame)->nextState;
        if (!insideBackArea) {
            variables->mayPass = 0;
            if ((variables->perception.level) < ReturnBelowAlertLevel) {
                ((NextStateArguments *)frame)->nextState = &M10_M10_Checkpointguard_WatchTargetState;
                __ob_rt_call(pSS, frame, 16, &M10_M10_Checkpointguard_SetIdleState_fc);
            }
        } else if (!variables->mayPass) {
            ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(pSS->m_rThis, "/M10/Oneliners/GuardMustSeeKeycard/M10_GMSK_04GCM");
            ((Alllevels_Human_MakeActorVisible_Frame *)frame)->actor = Alllevels_Perceptionconverter_savedHitman;
            __ob_rt_call(pSS, frame, 17, &Alllevels_Human_MakeActorVisible_fc);
        }
    } else if (*area == variables->backArea) {
        __ob_rt_call(pSS, frame, 18, &M10_M10_Checkpointguard_IsHitmanInFrontArea_fc);
        insideFrontArea = ((M10_M10_Checkpointguard_IsHitmanInFrontArea_Frame *)frame)->inside;
        if (!insideFrontArea) {
            variables->mayPass = 0;
        }
    }
    SF.Free(frame);
}

void M10_M10_Checkpointguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_checkinsideenter:
        M10_M10_Checkpointguard_on_checkinsideenter(pSS, MSG_checkinsideenter, pData);
        return;
    case MSG_checkinsideleave:
        M10_M10_Checkpointguard_on_checkinsideleave(pSS, MSG_checkinsideleave, pData);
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

f32 M10_M10_Checkpointguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Checkpointguard_root_enter_fc);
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

void M10_M10_Checkpointguard_StaticImports(ScriptState *pSS) {
}

void M10_M10_Checkpointguard_Initialize(void) {
}

f32 M10_M10_Checkpointguard_SetIdleState(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M10_M10_Checkpointguard_SetIdleState_Frame *vframe;
    LocalVarEntry *child;
    u32 inputSize;
    M10_M10_Checkpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M10_M10_Checkpointguard_SetIdleState_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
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
        *(sptr *)&pScriptVariables->idleState = (sptr)vframe->nextState;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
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

void M10_M10_Checkpointguard_UnpackResources(ScriptState *pSS) {
}

void M10_M10_Checkpointguard_UnpackStaticResources(ScriptState *pSS) {
}

f32 M10_M10_Checkpointguard_DenyAccessState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M10_M10_Checkpointguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Strange;
    }
    return __ob_rt_return(pSS);
}

f32 M10_M10_Checkpointguard_DenyAccessState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M10_M10_Checkpointguard_DenyAccess_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M10_M10_Checkpointguard_DenyAccess_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((M10_M10_Checkpointguard_DenyAccess_Frame *)pFrame->m_pNextVariables)->speech = "/M10/Oneliners/GuardMustSeeKeycard/M10_GMSK_01GCM";
        __ob_rt_call(pSS, pFrame, 2, &M10_M10_Checkpointguard_DenyAccess_fc);
        return SC_CONTINUE;
    case 2:
        ((M10_M10_Checkpointguard_DenyAccess_Frame *)pFrame->m_pNextVariables)->speech = "/M10/Oneliners/GuardMustSeeKeycard/M10_GMSK_02GCM";
        __ob_rt_call(pSS, pFrame, 3, &M10_M10_Checkpointguard_DenyAccess_fc);
        return SC_CONTINUE;
    case 3:
        ((M10_M10_Checkpointguard_DenyAccess_Frame *)pFrame->m_pNextVariables)->speech = "/M10/Oneliners/GuardMustSeeKeycard/M10_GMSK_03GCM";
        __ob_rt_call(pSS, pFrame, 4, &M10_M10_Checkpointguard_DenyAccess_fc);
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
