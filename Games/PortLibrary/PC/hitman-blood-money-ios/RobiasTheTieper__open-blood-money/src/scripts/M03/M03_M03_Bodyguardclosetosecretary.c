#include "openblood/decompiled.h"
#include "payloads.h"
#include "Alllevels/Guard.h"
#include "module-support.h"

#define M03_M03_BODYGUARDCLOSETOSECRETARY_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    union { \
        u32 guardFlags; \
        struct { \
            u8 flag2DC_0 : 1; \
            u8 flag2DC_1 : 1; \
            u8 flag2DC_2 : 1; \
            u8 flag2DC_3 : 1; \
            u8 : 4; \
            s8 chatId; \
            s8 chatLine; \
            u8 : 8; \
        }; \
    }; \
    s32 formationSlot; \
    f32 lastChatTime; \
    REF secretary; \
    REF dialogPartner; \
    f32 x; \
    f32 y; \
    f32 z; \
    v3 vector2; \
    v3 vector;

typedef struct {
    M03_M03_BODYGUARDCLOSETOSECRETARY_VARIABLES
} M03_M03_Bodyguardclosetosecretary_Variables;
typedef char check_m03_m03_bodyguardclosetosecretary_variables[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardclosetosecretary_Variables) == 0x314) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKTRESPASSWARNING_ARGUMENTS
} M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning_Frame;
typedef char check_m03_m03_bodyguardclosetosecretary_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_SPEAKTRESPASSWARNING_ARGUMENTS
    f32 speechRoll;
} M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2_Frame;
typedef char check_m03_m03_bodyguardclosetosecretary_speaktrespasswarning2_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 walkToPositionResult;
} M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Frame;
typedef char check_m03_m03_bodyguardclosetosecretary_walktopoststate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 chat2Line3Result;
    s32 chat1Line1Result;
    s32 chat1Line2Result;
    s32 chat1Line3Result;
    s32 chat2Line1Result;
    s32 chat2Line2Result;
} M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_Frame;
typedef char check_m03_m03_bodyguardclosetosecretary_chatwithbodyguardstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
    s32 resetEachPass;
    u8 unknown1C[16];
} M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_Frame;
typedef char check_m03_m03_bodyguardclosetosecretary_escortsecretarystate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_Frame) == 0x2c) ? 1 : -1];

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
    s32 unknown18;
    u8 unknown1C[4];
    f32 returnTime;
    s32 moveResult;
    REF vipRef1;
    REF selfRef;
    REF vipRef2;
    v3 facingDir;
    v3 unknown40;
    u8 unknown4C[24];
} M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_Frame;
typedef char check_m03_m03_bodyguardclosetosecretary_escortsecretaryalertstate_run_frame[(sizeof(void *) != 4 || sizeof(M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_Frame) == 0x64) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayScriptUbAnimationAndWait_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_ResetScriptUbAnimation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_FollowObjectRunning_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPosition_fc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_RunToPositionWithFollowUp_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToPositionWithFollowUp_fc;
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
extern const STATECONTROLLER Alllevels_Human_HuntTargetState;
extern const STATECONTROLLER Alllevels_Human_AttackTargetState;
extern const FUNCTIONCONTROLLER Alllevels_Human_MakeActorVisible_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_SaveInterruptedState_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_StartEatingBites_fc;
extern const STATECONTROLLER Alllevels_Human_ConsumeItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlayWaitingIdle_fc;
extern const STATECONTROLLER Alllevels_Human_DropRightHandItemState;
extern const FUNCTIONCONTROLLER Alllevels_Human_DetachItemFromLeftHand_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_DrawWeapon_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaySpeechLine_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetScriptPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
void Alllevels_Guard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern u8 M03_M03_Bodyguardclosetosecretary_savedTrespassWarningCount;
extern u8 M03_M03_Bodyguardclosetosecretary_savedSecretaryDead;

const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_root_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_WalkToPostState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_WalkToPostState;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_WaitToChatState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_WaitToChatState;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EnterIdle_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryState;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_destroy_fc;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_fc;
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_root_run_fc;
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_root;
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_StartHuntingTarget_fc;
f32 M03_M03_Bodyguardclosetosecretary_root_enter(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_Imports(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_WalkToPostState_enter(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_WalkToPostState_on_evm03_dialogbodyguards(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardclosetosecretary_WalkToPostState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Bodyguardclosetosecretary_WalkToPostState_run(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_WaitToChatState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardclosetosecretary_WaitToChatState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Bodyguardclosetosecretary_WaitToChatState_run(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_on_message_a01(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardclosetosecretary_on_message_a05(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardclosetosecretary_on_message_9ff(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardclosetosecretary_on_message_a02(ScriptState *pSS, ZMSG msg, void *pData);
void M03_M03_Bodyguardclosetosecretary_on_message_a00(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Bodyguardclosetosecretary_EnterIdle(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_enter(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_destroy(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_destroy(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run(ScriptState *pSS);
f32 M03_M03_Bodyguardclosetosecretary_root_run(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_StaticImports(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_Initialize(void);
f32 M03_M03_Bodyguardclosetosecretary_StartHuntingTarget(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_UnpackResources(ScriptState *pSS);
void M03_M03_Bodyguardclosetosecretary_UnpackStaticResources(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M03_M03_Bodyguardclosetosecretary_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M03_M03_Bodyguardclosetosecretary_EnterIdle_fc,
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
    &M03_M03_Bodyguardclosetosecretary_StartHuntingTarget_fc,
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
    &M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning_fc,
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
    &M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2_fc,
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
enum {
    VSlot_SetAlertLevel = 0,
    VSlot_EnterIdle = 3
};
static const STATECONTROLLER *const M03_M03_Bodyguardclosetosecretary_virtual_states[] = {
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
    &M03_M03_Bodyguardclosetosecretary_EscortSecretaryState,
};
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_root_enter_fc = { M03_M03_Bodyguardclosetosecretary_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_WalkToPostState_enter_fc = { M03_M03_Bodyguardclosetosecretary_WalkToPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_fc = { M03_M03_Bodyguardclosetosecretary_WalkToPostState_run, sizeof(M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Frame, turnResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_WaitToChatState_run_fc = { M03_M03_Bodyguardclosetosecretary_WaitToChatState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_fc = { M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run, sizeof(M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_Frame, chat2Line3Result), 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EnterIdle_fc = { M03_M03_Bodyguardclosetosecretary_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2_fc = { M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2, sizeof(M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2_Frame, speechRoll), 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning_fc = { M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning, sizeof(M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning_Frame), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_enter_fc = { M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_destroy_fc = { M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_fc = { M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run, sizeof(M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_Frame, followResult), 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter_fc = { M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_destroy_fc = { M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_fc = { M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run, sizeof(M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_Frame), SC_LOCALS_SIZE(M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_root_run_fc = { M03_M03_Bodyguardclosetosecretary_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M03_M03_Bodyguardclosetosecretary_StartHuntingTarget_fc = { M03_M03_Bodyguardclosetosecretary_StartHuntingTarget, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_root = { &M03_M03_Bodyguardclosetosecretary_root_run_fc, &M03_M03_Bodyguardclosetosecretary_root_enter_fc, 0, 0, M03_M03_Bodyguardclosetosecretary_functions, 1, 6, &Alllevels_Guard_root, 0 };
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_WalkToPostState = { &M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_fc, &M03_M03_Bodyguardclosetosecretary_WalkToPostState_enter_fc, 0, M03_M03_Bodyguardclosetosecretary_WalkToPostState_messages, M03_M03_Bodyguardclosetosecretary_functions, 2, 6, &M03_M03_Bodyguardclosetosecretary_root, 0 };
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_WaitToChatState = { &M03_M03_Bodyguardclosetosecretary_WaitToChatState_run_fc, 0, 0, M03_M03_Bodyguardclosetosecretary_WaitToChatState_messages, M03_M03_Bodyguardclosetosecretary_functions, 3, 6, &M03_M03_Bodyguardclosetosecretary_WalkToPostState, 0 };
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState = { &M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_fc, 0, 0, M03_M03_Bodyguardclosetosecretary_WalkToPostState_messages, M03_M03_Bodyguardclosetosecretary_functions, 3, 6, &M03_M03_Bodyguardclosetosecretary_WalkToPostState, 0 };
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryState = { &M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_fc, &M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_enter_fc, &M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_destroy_fc, 0, M03_M03_Bodyguardclosetosecretary_functions, 2, 6, &M03_M03_Bodyguardclosetosecretary_root, 0 };
const STATECONTROLLER M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState = { &M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_fc, &M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter_fc, &M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_destroy_fc, 0, M03_M03_Bodyguardclosetosecretary_functions, 2, 6, &M03_M03_Bodyguardclosetosecretary_root, 0 };
static const SCRIPTIMPORT M03_M03_Bodyguardclosetosecretary_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_END, 0 } };
extern u8 M03_M03_Bodyguardclosetosecretary_savedSecretaryDead;
extern u8 M03_M03_Bodyguardclosetosecretary_savedTrespassWarningCount;
static const SAVEGAMESTATICS M03_M03_Bodyguardclosetosecretary_statics[] = { { SGST_RAW, sizeof(M03_M03_Bodyguardclosetosecretary_savedSecretaryDead), &M03_M03_Bodyguardclosetosecretary_savedSecretaryDead }, { SGST_RAW, sizeof(M03_M03_Bodyguardclosetosecretary_savedTrespassWarningCount), &M03_M03_Bodyguardclosetosecretary_savedTrespassWarningCount }, { SGST_END, 0, 0 } };
const f32 M03_M03_Bodyguardclosetosecretary_constPatrolOffsetLimit = 1.5e+02f;
const SCRIPTCREATOR __ob_script_M03_M03_Bodyguardclosetosecretary = {
    "M03_M03_Bodyguardclosetosecretary",
    sizeof(M03_M03_Bodyguardclosetosecretary_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M03_M03_Bodyguardclosetosecretary_root,
    &__ob_script_Alllevels_Guard,
    M03_M03_Bodyguardclosetosecretary_virtual_states,
    M03_M03_Bodyguardclosetosecretary_ProcessMessage,
    M03_M03_Bodyguardclosetosecretary_Initialize,
    M03_M03_Bodyguardclosetosecretary_statics,
    M03_M03_Bodyguardclosetosecretary_Imports,
    M03_M03_Bodyguardclosetosecretary_StaticImports,
    M03_M03_Bodyguardclosetosecretary_UnpackResources,
    M03_M03_Bodyguardclosetosecretary_UnpackStaticResources,
    M03_M03_Bodyguardclosetosecretary_properties
};

f32 M03_M03_Bodyguardclosetosecretary_root_enter(ScriptState *pSS) {
    struct BodyguardVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, guardFlags) - SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, approachSource)];
        union {
            ScriptFlagWord flags;
            struct {
                u8 flagsByte;
                s8 chatId;
                s8 chatLine;
            } fields;
        } guard;
        s32 formationSlot;
        f32 lastChatTime;
        u8 pad_2E8[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, x) - SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, secretary)];
        v3 formationOffset;
        v3 initialDir;
        v3 initialPos;
    };
    typedef char CheckBodyguardVars[sizeof(void *) != 4 || sizeof(struct BodyguardVars) == 0x314 ? 1 : -1];

    u16 frameSize = sizeof(Alllevels_Guard_root_enter_Frame);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BodyguardVars *vars = (struct BodyguardVars *)pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        vars->lastChatTime = 0.0f;
        vars->guard.flags.bits.b2 = 0;
        vars->guard.fields.chatId = 1;
        vars->guard.fields.chatLine = 1;
        vars->returnState = &M03_M03_Bodyguardclosetosecretary_WalkToPostState;
        vars->guard.flags.bits.b1 = 0;
        vars->guard.flags.bits.b0 = 1;
        ScriptImports.Zhm3Actor__Setignoredisguise(pSS->m_rThis, 1);
        ScriptImports.Zgeom__Getposdir(pSS->m_rThis, &vars->initialPos, &vars->initialDir);
        vars->formationOffset.y = 0.0f;
        switch (vars->formationSlot) {
        case 1:
            vars->formationOffset.x = 150.0f;
            vars->formationOffset.z = 150.0f;
            break;
        case 2:
            vars->formationOffset.x = -150.0f;
            vars->formationOffset.z = 150.0f;
            break;
        case 3:
            vars->formationOffset.x = 150.0f;
            vars->formationOffset.z = -150.0f;
            break;
        default:
            vars->formationOffset.x = -150.0f;
            vars->formationOffset.z = -150.0f;
            break;
        }
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Bodyguardclosetosecretary_Imports(ScriptState *pSS) {
    u8 importedValue;
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    Alllevels_Guard_Imports(pSS);
    SF.Input(&pScriptVariables->secretary, sizeof(pScriptVariables->secretary));
    SF.Input(&pScriptVariables->formationSlot, sizeof(pScriptVariables->formationSlot));
    SF.Input(&pScriptVariables->dialogPartner, sizeof(pScriptVariables->dialogPartner));
    SF.Input(&importedValue, sizeof(importedValue));
    pScriptVariables->flag2DC_3 = importedValue;
}

f32 M03_M03_Bodyguardclosetosecretary_WalkToPostState_enter(ScriptState *pSS) {
    Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_HolsterWeapon_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_HolsterWeapon_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M03_M03_Bodyguardclosetosecretary_WalkToPostState;
        if (pScriptVariables->weaponType != 0 && (pScriptVariables->actorFlags & HUMAN_FLAG_WEAPON_DRAWN)) {
            next = (Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables;
            *(u8 *)&next->frameFlags = *(u8 *)&next->frameFlags & 0xFE;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_HolsterWeapon_fc);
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

void M03_M03_Bodyguardclosetosecretary_WalkToPostState_on_evm03_dialogbodyguards(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_evm03_dialogbodyguards_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->chatId = payload->dialogState;
    pScriptVariables->chatLine = payload->dialogSubstate;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState;
    __ob_rt_call_state(pSS, stateFrame, 0xF, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Bodyguardclosetosecretary_WalkToPostState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_evm03_dialogbodyguards:
        M03_M03_Bodyguardclosetosecretary_WalkToPostState_on_evm03_dialogbodyguards(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame Alllevels_Basefunc_WalkToPositionWithFollowUp;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Children;

f32 M03_M03_Bodyguardclosetosecretary_WalkToPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Frame *frame;
    volatile M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Frame *vframe;
    LocalVarEntry *child;
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Frame *)pFrame;
    vframe = (volatile M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Bodyguardclosetosecretary_WalkToPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->destination = pScriptVariables->vector;
        ((volatile Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->followUp = NULL;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToPositionWithFollowUp_fc);
        return SC_CONTINUE;
    case 2:
        vframe->walkToPositionResult = ((Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame *)pFrame->m_pNextVariables)->result;
        {
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->direction = pScriptVariables->vector2;
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->quickTurn = 0;
            ((volatile Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->angleTolerance = 10.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 3:
        frame->turnResult = (vframe->turnResult & 0xFE) | (((Alllevels_Human_TurnToFaceDirection_Frame *)pFrame->m_pNextVariables)->frameFlags & 1);
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Bodyguardclosetosecretary_WaitToChatState;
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

void M03_M03_Bodyguardclosetosecretary_WaitToChatState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    ScriptSendPerceptionFrame *callFrame;

    callFrame = SF.Alloc(sizeof(ScriptSendPerceptionFrame));
    if (callFrame == NULL) {
        ZDebugBreak();
    }
    if (payload->type == ePerceptionType_HitmanTrespasing) {
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 250.0f) {
            *(volatile s32 *)&callFrame->type = ePerceptionType_HitmanVisible;
            *(volatile s32 *)&callFrame->level = eInterestlevel_Threatening;
            *(volatile u32 *)&callFrame->obj = Alllevels_Perceptionconverter_savedHitman;
            *(volatile s32 *)&callFrame->info = ePerceptionInfo_TRESPASS;
            __ob_rt_call(pSS, &callFrame->header, 4, &SendPerception_fc);
        }
    } else {
        M03_M03_Bodyguardclosetosecretary_WalkToPostState_messages(pSS, msg, pData);
    }
    SF.Free(callFrame);
}

void M03_M03_Bodyguardclosetosecretary_WaitToChatState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M03_M03_Bodyguardclosetosecretary_WaitToChatState_on_perception(pSS, msg, pData);
        return;
    }
    M03_M03_Bodyguardclosetosecretary_WalkToPostState_messages(pSS, msg, pData);
    bHandled = 0;
}

typedef union {
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardclosetosecretary_WaitToChatState_run_Children;

f32 M03_M03_Bodyguardclosetosecretary_WaitToChatState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M03_M03_Bodyguardclosetosecretary_WaitToChatState_run_Children),
        DialogEnabled = 8 };
    LocalVarEntry *pFrame;
    LocalVarEntry *nextFrame;
    M03_M03_Bodyguardclosetosecretary_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 2:
        if ((variables->guardFlags & DialogEnabled) && variables->dialogPartner != 0) {
            if (ScriptImports.Engine__Gettime() > variables->lastChatTime + 80.0f) {
                ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_Children;

f32 M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run(ScriptState *pSS) {
    struct BodyguardVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, guardFlags) + 1];
        s8 chatId;
        s8 chatLine;
        u8 pad_2DF[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, lastChatTime) - (SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, guardFlags) + 3)];
        f32 lastChatTime;
        u8 pad_2E8[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, dialogPartner) - SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, secretary)];
        REF chatPartner;
    };
    struct ChatFrame {
        LocalVarEntry header;
        volatile s32 chat2Line3Result;
        volatile s32 chat1Line1Result;
        volatile s32 chat1Line2Result;
        volatile s32 chat1Line3Result;
        volatile s32 chat2Line1Result;
        volatile s32 chat2Line2Result;
    };
    struct LookAtArgs {
        LocalVarEntry header;
        uptr target;
    };
    struct SetStanceArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    struct SpeechArgs {
        LocalVarEntry header;
        volatile s32 result;
        const char *speechPath;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    struct ChatSyncMessage {
        s8 chatId;
        s8 chatLine;
    };
    typedef char CheckBodyguardVars[sizeof(void *) != 4 || sizeof(struct BodyguardVars) == 0x2F0 ? 1 : -1];
    typedef char CheckChatFrame[sizeof(void *) != 4 || sizeof(struct ChatFrame) == 0x2C ? 1 : -1];
    enum { CallFrameSize = sizeof(M03_M03_Bodyguardclosetosecretary_ChatWithBodyguardState_run_Children) };

    struct ChatSyncMessage chatMsg;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BodyguardVars *vars = (struct BodyguardVars *)pSS->m_pScriptVariables;
    struct ChatFrame *frame = (struct ChatFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(CallFrameSize);
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = CallFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        ((struct LookAtArgs *)pFrame->m_pNextVariables)->target = vars->chatPartner;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        volatile struct SetStanceArgs *args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 3:
        if (vars->chatId == 1) {
            switch (vars->chatLine) {
            case 1:
                ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M03/Dialogue/BodyGuardsChat1/M03_BGC1_01BGuardA";
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 2:
                ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M03/Dialogue/BodyGuardsChat1/M03_BGC1_02BGuardB";
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 3:
                ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M03/Dialogue/BodyGuardsChat1/M03_BGC1_03BGuardB";
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            default:
                ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state =
                    &M03_M03_Bodyguardclosetosecretary_WaitToChatState;
                __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        } else {
            switch (vars->chatLine) {
            case 1:
                ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M03/Dialogue/BodyGuardsChat2/M03_BGC2_01BGuardA";
                __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 2:
                ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M03/Dialogue/BodyGuardsChat2/M03_BGC2_02BGuardB";
                __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            case 3:
                ((struct SpeechArgs *)pFrame->m_pNextVariables)->speechPath =
                    "/M03/Dialogue/BodyGuardsChat2/M03_BGC2_03BGuardA";
                __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            default:
                ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state =
                    &M03_M03_Bodyguardclosetosecretary_WaitToChatState;
                __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
                return SC_CONTINUE;
            }
        }
    case 4:
        frame->chat1Line1Result = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto clear_look;
    case 5:
        frame->chat1Line2Result = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto clear_look;
    case 6:
        frame->chat1Line3Result = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto clear_look;
    case 8:
        frame->chat2Line1Result = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto clear_look;
    case 9:
        frame->chat2Line2Result = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
        goto clear_look;
    case 10:
        frame->chat2Line3Result = ((volatile Alllevels_Human_PlaySpeechLine_Frame *)pFrame->m_pNextVariables)->result;
    case 7:
    case 11:
clear_look:
        ((volatile struct LookAtArgs *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 12:
        vars->chatLine++;
        if (vars->chatLine >= 4) {
            vars->chatLine = 1;
            vars->chatId = vars->chatId != 1;
            vars->lastChatTime = ScriptImports.Engine__Gettime();
        } else {
            REF partner;
            u8 line;
            REF selfRef;
            chatMsg.chatId = vars->chatId;
            partner = ((volatile struct BodyguardVars *)vars)->chatPartner;
            line = ((volatile struct BodyguardVars *)vars)->chatLine;
            selfRef = ((const volatile ScriptState *)pSS)->m_rThis;
            chatMsg.chatLine = line;
            SF.SendScriptCommand(partner, MSG_evm03_dialogbodyguards, &chatMsg, selfRef);
            if (__ob_rt_check_timeout(pSS, 13)) {
                return 0.0f;
            }
        }
    case 13:
        ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state =
            &M03_M03_Bodyguardclosetosecretary_WaitToChatState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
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

void M03_M03_Bodyguardclosetosecretary_on_message_a01(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Bodyguardclosetosecretary_Variables *variables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;

    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    variables->idleState = &M03_M03_Bodyguardclosetosecretary_WalkToPostState;
    M03_M03_Bodyguardclosetosecretary_savedSecretaryDead = 1;
    __ob_rt_call(pSS, frame, 6, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M03_M03_Bodyguardclosetosecretary_on_message_a05(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->flag2DC_0 = 0;
}

typedef union {
    Alllevels_Perceptionconverter_SetScriptPriority_Frame Alllevels_Perceptionconverter_SetScriptPriority;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardclosetosecretary_on_message_9ff_Children;

void M03_M03_Bodyguardclosetosecretary_on_message_9ff(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(M03_M03_Bodyguardclosetosecretary_on_message_9ff_Children));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->flag2DC_1 = 1;
    ((Alllevels_Perceptionconverter_SetScriptPriority_Frame *)stateFrame)->priority = 0;
    __ob_rt_call(pSS, stateFrame, 3, &Alllevels_Perceptionconverter_SetScriptPriority_fc);
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Bodyguardclosetosecretary_EscortSecretaryState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M03_M03_Bodyguardclosetosecretary_on_message_a02(ScriptState *pSS, ZMSG msg, void *pData) {
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
    LocalVarEntry *frame;
    if (frameSize != 0) {
        frame = SF.Alloc(frameSize);
        if (frame == NULL) {
            ZDebugBreak();
        }
    }
    pScriptVariables->idleState = &M03_M03_Bodyguardclosetosecretary_WalkToPostState;
    __ob_rt_call(pSS, frame, 7, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
    if (frameSize != 0) {
        SF.Free(frame);
    }
}

void M03_M03_Bodyguardclosetosecretary_on_message_a00(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->flag2DC_2 = 1;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

typedef union {
    LocalVarEntry header;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardclosetosecretary_EnterIdle_Children;

f32 M03_M03_Bodyguardclosetosecretary_EnterIdle(ScriptState *pSS) {
    struct BodyguardVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, perception) - SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, approachSource)];
        ePerceptionType perceptionType;
        u8 pad_054[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, perception.level) - SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, perception.distance)];
        s32 interestLevel;
    };
    struct ResetAlertArgs {
        LocalVarEntry header;
        s32 value;
    };
    struct StateChangeArgs {
        LocalVarEntry header;
        const STATECONTROLLER **enterStates;
        u16 enterCount;
        u16 exitCount;
        const STATECONTROLLER *state;
    };
    typedef char CheckBodyguardVars[sizeof(void *) != 4 || sizeof(struct BodyguardVars) == 0x6C ? 1 : -1];

    u16 frameSize = sizeof(M03_M03_Bodyguardclosetosecretary_EnterIdle_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BodyguardVars *vars = (struct BodyguardVars *)pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!*(_Bool *)&M03_M03_Bodyguardclosetosecretary_savedSecretaryDead) {
            if (vars->returnState != NULL) {
                vars->interestLevel = eInterestlevel_Suspicious;
                vars->perceptionType = ePerceptionType_InterestPoint_Toilet;
                ((struct ResetAlertArgs *)pFrame->m_pNextVariables)->value = 0;
                __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, VSlot_SetAlertLevel));
                return SC_CONTINUE;
            }
            break;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Guard_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
        if (vars->returnState != NULL) {
            ((struct StateChangeArgs *)pFrame->m_pNextVariables)->state = vars->returnState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 3:
    case 4:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Bodyguardclosetosecretary_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    u16 message;
    void (*process)(ScriptState *, u16, void *);

    message = msg;
    switch (message) {
    case MSG_evm03_secretaryrunningtosinger:
        M03_M03_Bodyguardclosetosecretary_on_message_9ff(pSS, message, pData);
        return;
    case MSG_evm03_secretarystanding:
        M03_M03_Bodyguardclosetosecretary_on_message_a00(pSS, message, pData);
        return;
    case MSG_evm03_secretarydead:
        M03_M03_Bodyguardclosetosecretary_on_message_a01(pSS, message, pData);
        return;
    case MSG_evm03_secretarysecretarycool:
        M03_M03_Bodyguardclosetosecretary_on_message_a02(pSS, message, pData);
        return;
    default:
        if (pSS->m_pMessageHandler != NULL) {
loop_11:
            handler = pSS->m_pMessageHandler;
            parent = handler->m_pParentCreator;
            process = handler->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (process == NULL) {
                if (parent != NULL) {
                    goto loop_11;
                }
            } else {
                process(pSS, message, pData);
            }
        }
        return;
    case MSG_evm03_secretaryprotectforever:
        M03_M03_Bodyguardclosetosecretary_on_message_a05(pSS, message, pData);
    }
}

f32 M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning2(ScriptState *pSS) {
    struct WarningRollFrame {
        LocalVarEntry header;
        u8 pad_14[4];
        volatile f32 speechRoll;
    };
    typedef char CheckWarningRollFrame[sizeof(void *) != 4 || sizeof(struct WarningRollFrame) == 0x1C ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct WarningRollFrame *frame = (struct WarningRollFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        if ((s8)(++(M03_M03_Bodyguardclosetosecretary_savedTrespassWarningCount)) < 3) {
            frame->speechRoll = 2.0f * ScriptImports.Engine__Random();
            if (frame->speechRoll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/BodyGuardTellsHMBackOff/M03_BGTHMBO_01BGuard");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/BodyGuardTellsHMBackOff/M03_BGTHMBO_02BGuard");
            }
        } else {
            frame->speechRoll = 2.0f * ScriptImports.Engine__Random();
            if (frame->speechRoll < 1.0f) {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/BodyGuardTellsHMBackOff/M03_BGTHMBO_03BGuard");
            } else {
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/BodyGuardTellsHMBackOff/M03_BGTHMBO_04BGuard");
            }
            (M03_M03_Bodyguardclosetosecretary_savedTrespassWarningCount)--;
        }
        break;
    }
    }
    return __ob_rt_return(pSS);
}

f32 M03_M03_Bodyguardclosetosecretary_SpeakTrespassWarning(ScriptState *pSS) {
    struct BodyguardVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, guardFlags)];
        ScriptFlagWord flags;
    };
    struct BackoffSpeechFrame {
        LocalVarEntry header;
        volatile s32 warningLevel;
    };
    typedef char CheckBodyguardVars[sizeof(void *) != 4 || sizeof(struct BodyguardVars) == 0x2E0 ? 1 : -1];
    typedef char CheckBackoffSpeechFrame[sizeof(void *) != 4 || sizeof(struct BackoffSpeechFrame) == 0x18 ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct BodyguardVars *vars = (const struct BodyguardVars *)pSS->m_pScriptVariables;
    const struct BackoffSpeechFrame *frame = (const struct BackoffSpeechFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *next = SF.Alloc(sizeof(struct BackoffSpeechFrame));
        pFrame->m_pNextVariables = next;
        if (next == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(struct BackoffSpeechFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (vars->flags.bits.b1) {
            switch (frame->warningLevel) {
            case 0:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/BodyGuardTellsHMBackOff/M03_BGTHMBO_01BGuard");
                break;
            case 1:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/BodyGuardTellsHMBackOff/M03_BGTHMBO_02BGuard");
                break;
            case 2:
                ScriptImports.Zhm3Actor__Playlocaleresourceasspeech(
                    pSS->m_rThis, "/M03/Oneliners/BodyGuardTellsHMBackOff/M03_BGTHMBO_04BGuard");
                break;
            }
            break;
        }
        ((struct BackoffSpeechFrame *)pFrame->m_pNextVariables)->warningLevel = frame->warningLevel;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Civilian_SpeakTrespassWarning_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M03_M03_Bodyguardclosetosecretary_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->perception.level = eInterestlevel_Strange;
        ((M03_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &M03_M03_Bodyguardclosetosecretary_EscortSecretaryState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M03_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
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
    Alllevels_Basefunc_FollowObjectRunning_Frame Alllevels_Basefunc_FollowObjectRunning;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    ScriptStateTransitionFrame stateChange;
} M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_Children;

f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_Children),
        WeaponDrawn = 1 << 28,
        StopEscort = 1 << 2,
        PathStopped = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_Frame *escort = (volatile M03_M03_Bodyguardclosetosecretary_EscortSecretaryState_run_Frame *)pFrame;
    const M03_M03_Bodyguardclosetosecretary_Variables *variables = pSS->m_pScriptVariables;

resume:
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
    case 1:
        if (variables->weaponType != 0 && !(variables->actorFlags & WeaponDrawn)) {
            volatile Alllevels_Human_DrawWeapon_Frame *draw = (volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables;
            draw->waitForLinkAction = 1;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
            return SC_CONTINUE;
        }
    case 2:
        escort->resetEachPass = 0;
        if (99.99999f < ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, variables->secretary) && variables->pathStatus != PathStopped) {
            volatile Alllevels_Basefunc_FollowObjectRunning_Frame *follow = (volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables;
            follow->target = variables->secretary;
            follow->stopDistance = -99.99999f;
            follow->followUp = NULL;
            follow->angleTol = 20.0f;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_FollowObjectRunning_fc);
            return SC_CONTINUE;
        }
        if ((variables->guardFlags & StopEscort) || variables->pathStatus == PathStopped) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState;
            __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 4:
    default:
wait:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case 3:
        escort->followResult = ((volatile Alllevels_Basefunc_FollowObjectRunning_Frame *)pFrame->m_pNextVariables)->result;
        goto wait;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    M03_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
} M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter_Children;

f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 value;
    } ScriptValueArguments;
    enum { WeaponDrawn = 1 << 28,
        EscortValue = 3,
        WarningsGiven = 3 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M03_M03_Bodyguardclosetosecretary_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        variables->idleState = &M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState;
        M03_M03_Bodyguardclosetosecretary_savedTrespassWarningCount = WarningsGiven;
        ((ScriptValueArguments *)pFrame->m_pNextVariables)->value = EscortValue;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 2:
        if (variables->weaponType != 0 && !(variables->actorFlags & WeaponDrawn)) {
            ((volatile Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables)->waitForLinkAction = 0;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_DrawWeapon_fc);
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

f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M03_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M03_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M03_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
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
    Alllevels_Basefunc_RunToPositionWithFollowUp_Frame Alllevels_Basefunc_RunToPositionWithFollowUp;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceDirection_Frame Alllevels_Human_TurnToFaceDirection;
} M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_Children;

f32 M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct BodyguardVars {
        u8 pad_000[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 pad_02C[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, guardFlags) - SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, approachSource)];
        ScriptFlagWord flags;
        u8 pad_2E0[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, secretary) - SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, formationSlot)];
        REF vipTarget;
        u8 pad_2EC[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, x) - SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, dialogPartner)];
        v3 formationOffset;
    };
    struct EscortFrame {
        LocalVarEntry header;
        volatile FlagBits8 turnFlags;
        u8 pad_15[3];
        volatile s32 reserved;
        u8 pad_1C[4];
        volatile f32 returnTime;
        volatile s32 moveResult;
        volatile REF vipRef1;
        volatile REF selfRef;
        volatile REF vipRef2;
        v3 facingDir;
        v3 escortPos;
        v3 selfPos;
        v3 vipPos;
    };
    struct MovePosArgs {
        LocalVarEntry header;
        volatile s32 result;
        SC_POINTER_SLOT(f32) stopDist;
        v3 position;
    };
    struct TurnDirArgs {
        LocalVarEntry header;
        FlagBits8 finished;
        FlagBits8 turnFlags;
        u8 pad_16[2];
        f32 turnSpeed;
        v3 direction;
    };
    struct SetStanceArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char CheckBodyguardVars[sizeof(void *) != 4 || sizeof(struct BodyguardVars) == 0x2FC ? 1 : -1];
    typedef char CheckEscortFrame[sizeof(void *) != 4 || sizeof(struct EscortFrame) == 0x64 ? 1 : -1];

    u16 frameSize = sizeof(M03_M03_Bodyguardclosetosecretary_EscortSecretaryAlertState_run_Children);
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct BodyguardVars *vars = (struct BodyguardVars *)pSS->m_pScriptVariables;
    struct EscortFrame *frame = (struct EscortFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 inputSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle)->m_lInputSize;
        if (frameSize < inputSize) {
            frameSize = inputSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        frame->reserved = 0;
        frame->vipRef1 = vars->vipTarget;
        ScriptImports.Zgeom__Getposition(&frame->escortPos, frame->vipRef1);
        ((volatile v3 *)&frame->escortPos)->x += vars->formationOffset.x;
        ((volatile v3 *)&frame->escortPos)->z += vars->formationOffset.z;
        ScriptImports.Pathfinder__Getposaroundpos(&frame->escortPos, &frame->escortPos, 70.0f);
        if (ScriptImports.Scene__Getdistbetweenobjectandpos(vars->vipTarget, &frame->escortPos) < 350.0f) {
            volatile struct MovePosArgs *args = (volatile struct MovePosArgs *)pFrame->m_pNextVariables;
            args->position = *(const volatile v3 *)&frame->escortPos;
            args->stopDist = 0.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_RunToPositionWithFollowUp_fc);
            return SC_CONTINUE;
        case 2:
            frame->moveResult = ((const struct MovePosArgs *)pFrame->m_pNextVariables)->result;
        }
        frame->selfRef = pSS->m_rThis;
        frame->vipRef2 = vars->vipTarget;
        ScriptImports.Zgeom__Getposition(&frame->selfPos, frame->selfRef);
        ScriptImports.Zgeom__Getposition(&frame->vipPos, frame->vipRef2);
        ScriptImports.Math__Vsub(&frame->facingDir, &frame->selfPos, &frame->vipPos);
        ScriptImports.Math__Vneg(&frame->facingDir);
        ScriptImports.Math__Vnorm(&frame->facingDir);
        frame->facingDir.y = 0.0f;
        {
            volatile struct TurnDirArgs *args = (volatile struct TurnDirArgs *)pFrame->m_pNextVariables;
            args->direction = frame->facingDir;
            args->turnFlags.b0 = 0;
            ((struct TurnDirArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceDirection_fc);
        return SC_CONTINUE;
    case 3: {
        volatile struct SetStanceArgs *args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b0 = ((const struct TurnDirArgs *)args)->finished.b0;
        args->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 4:
        frame->returnTime = ScriptImports.Engine__Gettime() + 10.0f;
    case 5:
    case 6:
    case 11:
        if (400.0f <= ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, vars->vipTarget)) {
            goto loop_done;
        }
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
    case 7:
        if (vars->flags.bits.b0 && frame->returnTime < ScriptImports.Engine__Gettime()) {
            vars->returnState = &M03_M03_Bodyguardclosetosecretary_WalkToPostState;
            __ob_rt_call(pSS, pFrame, 8, SC_VIRTUAL_FUNCTION(pSS, VSlot_EnterIdle));
            return SC_CONTINUE;
        }
    case 8:
        if (0.9f < ScriptImports.Engine__Random()) {
            ScriptImports.Math__Vneg(&frame->facingDir);
            {
                volatile struct TurnDirArgs *args = (volatile struct TurnDirArgs *)pFrame->m_pNextVariables;
                args->direction = *(const volatile v3 *)&frame->facingDir;
                args->turnFlags.b0 = 0;
                ((struct TurnDirArgs *)pFrame->m_pNextVariables)->turnSpeed = 10.0f;
            }
            __ob_rt_call(pSS, pFrame, 9, &Alllevels_Human_TurnToFaceDirection_fc);
            return SC_CONTINUE;
        }
    case 10:
        pFrame->m_lFunctionIndex = 11;
        return 1.1f;
    case 9: {
        volatile struct SetStanceArgs *args = (volatile struct SetStanceArgs *)pFrame->m_pNextVariables;
        frame->turnFlags.b1 = ((const struct TurnDirArgs *)args)->finished.b0;
        args->clip = Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 12:
    default:
loop_done:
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

f32 M03_M03_Bodyguardclosetosecretary_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M03_M03_Bodyguardclosetosecretary_root_enter_fc);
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

void M03_M03_Bodyguardclosetosecretary_StaticImports(ScriptState *pSS) {
}

void M03_M03_Bodyguardclosetosecretary_Initialize(void) {
    M03_M03_Bodyguardclosetosecretary_savedSecretaryDead = 0;
    M03_M03_Bodyguardclosetosecretary_savedTrespassWarningCount = 0;
}

f32 M03_M03_Bodyguardclosetosecretary_StartHuntingTarget(ScriptState *pSS) {
    typedef union {
        u32 value;
        struct {
            u8 : 2;
            u8 awayFromPost : 1;
            u8 : 5;
            u8 unused[3];
        } bits;
    } BodyguardFlags;
    typedef struct {
        u8 beforeFlags[SC_MEMBER_OFFSET(M03_M03_Bodyguardclosetosecretary_Variables, guardFlags)];
        BodyguardFlags flags;
    } BodyguardVariables;
    typedef char check_bodyguard_response[(sizeof(void *) != 4 || sizeof(BodyguardVariables) == 0x2E0) ? 1 : -1];
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    BodyguardVariables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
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
        if (!M03_M03_Bodyguardclosetosecretary_savedSecretaryDead) {
            variables->flags.bits.awayFromPost = 1;
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M03_M03_Bodyguardclosetosecretary_EscortSecretaryState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Human_HuntTargetState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M03_M03_Bodyguardclosetosecretary_UnpackResources(ScriptState *pSS) {
}

void M03_M03_Bodyguardclosetosecretary_UnpackStaticResources(ScriptState *pSS) {
}
