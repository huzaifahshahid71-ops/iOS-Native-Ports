#include "openblood/decompiled.h"
#include "M11_M11_Baseguard.h"

#define M11_M11_ENTRANCEGUARD_VARIABLES \
    M11_M11_BASEGUARD_VARIABLES \
    union { \
        u32 entranceGuardFlags; \
        struct { \
            u8 firstWarning : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 breakTime; \
    REF confrontSpot; \
    REF watchedSuit; \
    REF routeWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    watchPost; \
    REF breakWaypoint; \
    sptr unknown300;

typedef struct {
    M11_M11_ENTRANCEGUARD_VARIABLES
} M11_M11_Entranceguard_Variables;
typedef char check_m11_m11_entranceguard_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Entranceguard_Variables) == 0x304) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 unknown14;
    s32 unknown18;
    s32 unknown1C;
    s32 unknown20;
    f32 lineChoice;
} M11_M11_Entranceguard_RemarkOnHitmanAsNobody_Frame;
typedef char check_m11_m11_entranceguard_remarkonhitmanasnobody_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Entranceguard_RemarkOnHitmanAsNobody_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 duration;
    f32 waitUntil;
} M11_M11_Entranceguard_WaitSeconds_Frame;
typedef char check_m11_m11_entranceguard_waitseconds_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Entranceguard_WaitSeconds_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facedHitman : 1;
            u8 facedHitmanAgain : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 approachResult;
} M11_M11_Entranceguard_ConfrontHitmanState_run_Frame;
typedef char check_m11_m11_entranceguard_confronthitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Entranceguard_ConfrontHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 routeResult;
    s32 breakResult;
} M11_M11_Entranceguard_WalkRouteUntilBreakState_run_Frame;
typedef char check_m11_m11_entranceguard_walkrouteuntilbreakstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Entranceguard_WalkRouteUntilBreakState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 callResult;
} M11_M11_Entranceguard_WalkToWatchPostState_run_Frame;
typedef char check_m11_m11_entranceguard_walktowatchpoststate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Entranceguard_WalkToWatchPostState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 flags14Pad;
    u8 unknown16;
    u8 unknown17;
} M11_M11_Entranceguard_WatchEntranceState_run_Frame;
typedef char check_m11_m11_entranceguard_watchentrancestate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Entranceguard_WatchEntranceState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit16_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit23_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsContainerSuspicious_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsSameTargetAndDress_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguard_root_enter_fc;
extern const FUNCTIONCONTROLLER M11_M11_Baseguard_EnterIdle_fc;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguard;
extern const STATECONTROLLER M11_M11_Baseguard_root;
extern const FUNCTIONCONTROLLER SuspendState_run_fc;
void M11_M11_Baseguard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit16_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_RemarkOnHitmanAsNobody_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_root_run_fc;
const STATECONTROLLER M11_M11_Entranceguard_root;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WaitSeconds_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_ConfrontHitmanState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_ConfrontHitmanState_run_fc;
const STATECONTROLLER M11_M11_Entranceguard_ConfrontHitmanState;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WalkRouteUntilBreakState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WalkRouteUntilBreakState_run_fc;
const STATECONTROLLER M11_M11_Entranceguard_WalkRouteUntilBreakState;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WalkToWatchPostState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WalkToWatchPostState_run_fc;
const STATECONTROLLER M11_M11_Entranceguard_WalkToWatchPostState;
const STATECONTROLLER M11_M11_Entranceguard_state1;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WatchEntranceState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WatchEntranceState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WatchEntranceState_run_fc;
const STATECONTROLLER M11_M11_Entranceguard_WatchEntranceState;
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit16(ScriptState *pSS);
f32 M11_M11_Entranceguard_root_enter(ScriptState *pSS);
void M11_M11_Entranceguard_Imports(ScriptState *pSS);
f32 M11_M11_Entranceguard_RemarkOnHitmanAsNobody(ScriptState *pSS);
f32 M11_M11_Entranceguard_root_run(ScriptState *pSS);
void M11_M11_Entranceguard_StaticImports(ScriptState *pSS);
void M11_M11_Entranceguard_Initialize(void);
f32 M11_M11_Entranceguard_WaitSeconds(ScriptState *pSS);
void M11_M11_Entranceguard_UnpackResources(ScriptState *pSS);
void M11_M11_Entranceguard_UnpackStaticResources(ScriptState *pSS);
f32 M11_M11_Entranceguard_ConfrontHitmanState_enter(ScriptState *pSS);
f32 M11_M11_Entranceguard_ConfrontHitmanState_run(ScriptState *pSS);
f32 M11_M11_Entranceguard_WalkRouteUntilBreakState_enter(ScriptState *pSS);
f32 M11_M11_Entranceguard_WalkRouteUntilBreakState_run(ScriptState *pSS);
f32 M11_M11_Entranceguard_WalkToWatchPostState_enter(ScriptState *pSS);
f32 M11_M11_Entranceguard_WalkToWatchPostState_run(ScriptState *pSS);
f32 M11_M11_Entranceguard_WatchEntranceState_enter(ScriptState *pSS);
f32 M11_M11_Entranceguard_WatchEntranceState_destroy(ScriptState *pSS);
void M11_M11_Entranceguard_WatchEntranceState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Entranceguard_WatchEntranceState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Entranceguard_WatchEntranceState_run(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M11_M11_Entranceguard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M11_M11_Baseguard_EnterIdle_fc,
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
    &M11_M11_Entranceguard_WaitSeconds_fc,
};
static const STATECONTROLLER *const M11_M11_Entranceguard_virtual_states[] = {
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
};
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit16_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit16, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_root_enter_fc = { M11_M11_Entranceguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_RemarkOnHitmanAsNobody_fc = { M11_M11_Entranceguard_RemarkOnHitmanAsNobody, sizeof(M11_M11_Entranceguard_RemarkOnHitmanAsNobody_Frame), SC_LOCALS_SIZE(M11_M11_Entranceguard_RemarkOnHitmanAsNobody_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_root_run_fc = { M11_M11_Entranceguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WaitSeconds_fc = { M11_M11_Entranceguard_WaitSeconds, sizeof(M11_M11_Entranceguard_WaitSeconds_Frame), SC_LOCALS_SIZE(M11_M11_Entranceguard_WaitSeconds_Frame, waitUntil), 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_ConfrontHitmanState_enter_fc = { M11_M11_Entranceguard_ConfrontHitmanState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_ConfrontHitmanState_run_fc = { M11_M11_Entranceguard_ConfrontHitmanState_run, sizeof(M11_M11_Entranceguard_ConfrontHitmanState_run_Frame), SC_LOCALS_SIZE(M11_M11_Entranceguard_ConfrontHitmanState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WalkRouteUntilBreakState_enter_fc = { M11_M11_Entranceguard_WalkRouteUntilBreakState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WalkRouteUntilBreakState_run_fc = { M11_M11_Entranceguard_WalkRouteUntilBreakState_run, sizeof(M11_M11_Entranceguard_WalkRouteUntilBreakState_run_Frame), SC_LOCALS_SIZE(M11_M11_Entranceguard_WalkRouteUntilBreakState_run_Frame, routeResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WalkToWatchPostState_enter_fc = { M11_M11_Entranceguard_WalkToWatchPostState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WalkToWatchPostState_run_fc = { M11_M11_Entranceguard_WalkToWatchPostState_run, sizeof(M11_M11_Entranceguard_WalkToWatchPostState_run_Frame), SC_LOCALS_SIZE(M11_M11_Entranceguard_WalkToWatchPostState_run_Frame, callResult), 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WatchEntranceState_enter_fc = { M11_M11_Entranceguard_WatchEntranceState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WatchEntranceState_destroy_fc = { M11_M11_Entranceguard_WatchEntranceState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Entranceguard_WatchEntranceState_run_fc = { M11_M11_Entranceguard_WatchEntranceState_run, sizeof(M11_M11_Entranceguard_WatchEntranceState_run_Frame), SC_LOCALS_SIZE(M11_M11_Entranceguard_WatchEntranceState_run_Frame, unknown17), 0 };
static unsigned short M11_M11_Entranceguard_root_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M11_M11_Entranceguard_Variables, unknown300), SC_MEMBER_END(M11_M11_Entranceguard_Variables, unknown300), FIXUP_END };
const STATECONTROLLER M11_M11_Entranceguard_root = { &M11_M11_Entranceguard_root_run_fc, &M11_M11_Entranceguard_root_enter_fc, 0, 0, M11_M11_Entranceguard_functions, 1, 7, &M11_M11_Baseguard_root, M11_M11_Entranceguard_root_strings };
const STATECONTROLLER M11_M11_Entranceguard_ConfrontHitmanState = { &M11_M11_Entranceguard_ConfrontHitmanState_run_fc, &M11_M11_Entranceguard_ConfrontHitmanState_enter_fc, 0, 0, M11_M11_Entranceguard_functions, 3, 7, &M11_M11_Entranceguard_state1, 0 };
const STATECONTROLLER M11_M11_Entranceguard_WalkRouteUntilBreakState = { &M11_M11_Entranceguard_WalkRouteUntilBreakState_run_fc, &M11_M11_Entranceguard_WalkRouteUntilBreakState_enter_fc, 0, 0, M11_M11_Entranceguard_functions, 3, 7, &M11_M11_Entranceguard_state1, 0 };
const STATECONTROLLER M11_M11_Entranceguard_WalkToWatchPostState = { &M11_M11_Entranceguard_WalkToWatchPostState_run_fc, &M11_M11_Entranceguard_WalkToWatchPostState_enter_fc, 0, 0, M11_M11_Entranceguard_functions, 3, 7, &M11_M11_Entranceguard_state1, 0 };
const STATECONTROLLER M11_M11_Entranceguard_state1 = { &SuspendState_run_fc, 0, 0, 0, M11_M11_Entranceguard_functions, 2, 7, &M11_M11_Entranceguard_root, 0 };
const STATECONTROLLER M11_M11_Entranceguard_WatchEntranceState = { &M11_M11_Entranceguard_WatchEntranceState_run_fc, &M11_M11_Entranceguard_WatchEntranceState_enter_fc, &M11_M11_Entranceguard_WatchEntranceState_destroy_fc, M11_M11_Entranceguard_WatchEntranceState_messages, M11_M11_Entranceguard_functions, 3, 7, &M11_M11_Entranceguard_state1, 0 };
static const SCRIPTIMPORT M11_M11_Entranceguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Entranceguard_statics[] = { { SGST_END, 0, 0 } };
typedef struct {
    f32 watchUntil;
    u8 unknown4[56];
} M11_M11_Entranceguard_WatchEntranceState_Variables;
typedef char check_m11_m11_entranceguard_watchentrancestate_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Entranceguard_WatchEntranceState_Variables) == 0x3c) ? 1 : -1];
typedef union {
    M11_M11_Entranceguard_WatchEntranceState_Variables watchEntranceState;
    M11_M11_Baseguard_StateVariables inherited;
} M11_M11_Entranceguard_StateVariables;

const SCRIPTCREATOR __ob_script_M11_M11_Entranceguard = {
    "M11_M11_Entranceguard",
    sizeof(M11_M11_Entranceguard_Variables),
    sizeof(M11_M11_Entranceguard_StateVariables),
    &M11_M11_Entranceguard_root,
    &__ob_script_M11_M11_Baseguard,
    M11_M11_Entranceguard_virtual_states,
    0,
    M11_M11_Entranceguard_Initialize,
    M11_M11_Entranceguard_statics,
    M11_M11_Entranceguard_Imports,
    M11_M11_Entranceguard_StaticImports,
    M11_M11_Entranceguard_UnpackResources,
    M11_M11_Entranceguard_UnpackStaticResources,
    M11_M11_Entranceguard_properties
};


f32 Alllevels_Perceptionconverter_HasLastVisualKindBit16(ScriptState *pSS) {
    s32 resultFlags;
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame *frame;
    M11_M11_Entranceguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        resultFlags = ((s16 *)&pScriptVariables->lastVisualKind)[1];
        frame->result = resultFlags & 1;
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Entranceguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    f32 now;
    M11_M11_Entranceguard_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Baseguard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->unknown300 = 0;
        pScriptVariables->firstWarning = 1;
        now = ScriptImports.Engine__Gettime();
        pScriptVariables->idleState = &M11_M11_Entranceguard_WalkToWatchPostState;
        pScriptVariables->breakTime = (f32)(now + 300.0f);
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Entranceguard_Imports(ScriptState *pSS) {
    M11_M11_Entranceguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M11_M11_Baseguard_Imports(pSS);
    SF.Input(&pScriptVariables->watchedSuit, sizeof(pScriptVariables->watchedSuit));
    SF.Input(&pScriptVariables->watchPost, sizeof(pScriptVariables->watchPost));
    SF.Input(&pScriptVariables->routeWaypoint, sizeof(pScriptVariables->routeWaypoint));
    SF.Input(&pScriptVariables->breakWaypoint, sizeof(pScriptVariables->breakWaypoint));
    SF.Input(&pScriptVariables->confrontSpot, sizeof(pScriptVariables->confrontSpot));
}

f32 M11_M11_Entranceguard_RemarkOnHitmanAsNobody(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 audioHandle;
        const char *line;
    } SpeechArguments;
    typedef char check_speech_arguments[(sizeof(void *) != 4 || sizeof(SpeechArguments) == 0x1C) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s32 lineHandles[4];
        f32 lineChoice;
    } RemarkFrame;
    typedef char check_remark_frame[(sizeof(void *) != 4 || sizeof(RemarkFrame) == 0x28) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Entranceguard_Variables *variables = pSS->m_pScriptVariables;
    RemarkFrame *remark = (RemarkFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(SpeechArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(SpeechArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (ScriptImports.Zhm3Actor__Isspeechplaying(pSS->m_rThis) || variables->watchedSuit != ScriptImports.Silevelcontrol__Getcurrenthitmansuit()) {
            break;
        }
        if (variables->firstWarning) {
            variables->firstWarning = 0;
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M11/Oneliners/HmAsNobody/M11_HAN_03PG";
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        remark->lineChoice = ScriptImports.Engine__Random() * 3.0f;
        if (((volatile RemarkFrame *)remark)->lineChoice < 2.0f) {
            if (((volatile RemarkFrame *)remark)->lineChoice < 1.0f) {
                ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M11/Oneliners/HmAsNobody/M11_HAN_01PG";
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaySpeechLine_fc);
                return SC_CONTINUE;
            }
            ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M11/Oneliners/HmAsNobody/M11_HAN_02PG";
            __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
        ((SpeechArguments *)pFrame->m_pNextVariables)->line = "/M11/Oneliners/HmAsNobody/M11_HAN_03PG";
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 2:
        remark->lineHandles[0] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        break;
    case 3:
        remark->lineHandles[1] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        break;
    case 4:
        remark->lineHandles[2] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        break;
    case 5:
        remark->lineHandles[3] = ((volatile SpeechArguments *)pFrame->m_pNextVariables)->audioHandle;
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Entranceguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Entranceguard_root_enter_fc);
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

void M11_M11_Entranceguard_StaticImports(ScriptState *pSS) {
}

void M11_M11_Entranceguard_Initialize(void) {
}

f32 M11_M11_Entranceguard_WaitSeconds(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Entranceguard_WaitSeconds_Frame *frame;
    const volatile M11_M11_Entranceguard_WaitSeconds_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Entranceguard_WaitSeconds_Frame *)pFrame;
    vframe = (const volatile M11_M11_Entranceguard_WaitSeconds_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->waitUntil = ScriptImports.Engine__Gettime() + vframe->duration;
    case 2:
    case 3:
    case 5:
        if (vframe->waitUntil <= ScriptImports.Engine__Gettime()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    case 6:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Entranceguard_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Entranceguard_UnpackStaticResources(ScriptState *pSS) {
}

f32 M11_M11_Entranceguard_ConfrontHitmanState_enter(ScriptState *pSS) {
    Alllevels_Human_DrawWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Human_DrawWeapon_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Human_DrawWeapon_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (Alllevels_Human_DrawWeapon_Frame *)pFrame->m_pNextVariables;
        next->frameFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Entranceguard_ConfrontHitmanState_run_Children;

f32 M11_M11_Entranceguard_ConfrontHitmanState_run(ScriptState *pSS) {
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_arguments[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        u8 reached : 1;
        u8 : 7;
        u8 waitForArrival : 1;
        f32 radius;
        uptr target;
    } ApproachPointArguments;
    typedef char check_approach_point_arguments[(sizeof(void *) != 4 || sizeof(ApproachPointArguments) == 0x20) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M11_M11_Entranceguard_ConfrontHitmanState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Entranceguard_Variables *variables = pSS->m_pScriptVariables;
    volatile M11_M11_Entranceguard_ConfrontHitmanState_run_Frame *confront = (volatile M11_M11_Entranceguard_ConfrontHitmanState_run_Frame *)pFrame;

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
    case 1: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->confrontSpot;
        arguments->callback = NULL;
        arguments->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        confront->approachResult = ((InteractionArguments *)pFrame->m_pNextVariables)->result;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
        ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        confront->facedHitman = ((ApproachPointArguments *)pFrame->m_pNextVariables)->reached;
    case 4:
    case 5:
    case 8:
        if (!(ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) >= 1000.0f)) {
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
        case 6:
            ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
            ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->waitForArrival = 0;
            ((volatile ApproachPointArguments *)pFrame->m_pNextVariables)->radius = 10.0f;
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    case 9:
        ((volatile Alllevels_Human_HolsterWeapon_Frame *)pFrame->m_pNextVariables)->flag = 0;
        __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_HolsterWeapon_fc);
        return SC_CONTINUE;
    case 7: {
        LocalVarEntry *child = pFrame->m_pNextVariables;
        confront->facedHitmanAgain = ((ApproachPointArguments *)child)->reached;
        ((Alllevels_Human_PlayStandAnimationByTension_Frame *)child)->duration = 0;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
    }
    case 10:
        if (variables->idleState != NULL) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = variables->idleState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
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

f32 M11_M11_Entranceguard_WalkRouteUntilBreakState_enter(ScriptState *pSS) {
    Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Entranceguard_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M11_M11_Entranceguard_WalkRouteUntilBreakState;
        if (pScriptVariables->weaponType != 0 && (pScriptVariables->actorFlags & 0x10000000)) {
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

typedef union {
    Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame Alllevels_Basefunc_WalkToWaypointAndUseObject;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Entranceguard_WalkRouteUntilBreakState_run_Children;

f32 M11_M11_Entranceguard_WalkRouteUntilBreakState_run(ScriptState *pSS) {
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } InteractionArguments;
    typedef char check_interaction_arguments[(sizeof(void *) != 4 || sizeof(InteractionArguments) == 0x24) ? 1 : -1];
    enum { ChildFrameSize = sizeof(M11_M11_Entranceguard_WalkRouteUntilBreakState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M11_M11_Entranceguard_Variables *variables = pSS->m_pScriptVariables;
    M11_M11_Entranceguard_WalkRouteUntilBreakState_run_Frame *route = (M11_M11_Entranceguard_WalkRouteUntilBreakState_run_Frame *)pFrame;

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
    case 1: {
        InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
        arguments->target = variables->routeWaypoint;
        arguments->callback = NULL;
        arguments->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
        return SC_CONTINUE;
    }
    case 2:
        route->routeResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        if (variables->breakTime < ScriptImports.Engine__Gettime()) {
            InteractionArguments *arguments = (InteractionArguments *)pFrame->m_pNextVariables;
            arguments->target = variables->breakWaypoint;
            arguments->callback = NULL;
            arguments->runFollowUp = 1;
            __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypointAndUseObject_fc);
            return SC_CONTINUE;
        case 3:
            route->breakResult = ((volatile Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame *)pFrame->m_pNextVariables)->result;
        }
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Entranceguard_WalkToWatchPostState;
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

f32 M11_M11_Entranceguard_WalkToWatchPostState_enter(ScriptState *pSS) {
    Alllevels_Human_HolsterWeapon_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M11_M11_Entranceguard_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M11_M11_Entranceguard_WalkToWatchPostState;
        if (pScriptVariables->weaponType != 0 && (pScriptVariables->actorFlags & 0x10000000)) {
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

typedef union {
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Entranceguard_WalkToWatchPostState_run_Children;

f32 M11_M11_Entranceguard_WalkToWatchPostState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Entranceguard_WalkToWatchPostState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    M11_M11_Entranceguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Entranceguard_WalkToWatchPostState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Entranceguard_WalkToWatchPostState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Entranceguard_WalkToWatchPostState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->watchPost;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        next = pFrame->m_pNextVariables;
        ((ScriptStateChangeArguments *)next)->target = &M11_M11_Entranceguard_WatchEntranceState;
        frame->callResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)next)->result;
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

f32 M11_M11_Entranceguard_WatchEntranceState_enter(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AmbientArguments;
    typedef char check_ambient_arguments[(sizeof(void *) != 4 || sizeof(AmbientArguments) == 0x1C) ? 1 : -1];
    enum { AmbientPlaybackMode = 5 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M11_M11_Entranceguard_WatchEntranceState_Variables *state = pSS->m_pStateVariables;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(AmbientArguments));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(AmbientArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        state->watchUntil = ScriptImports.Engine__Gettime() + 30.0f;
        {
            volatile AmbientArguments *args = (volatile AmbientArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = AmbientPlaybackMode;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Entranceguard_WatchEntranceState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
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
    Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit23;
    Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit16;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Entranceguard_WatchEntranceState_on_perception_Children;

void M11_M11_Entranceguard_WatchEntranceState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    typedef struct {
        LocalVarEntry header;
        u8 result;
        u8 padding[SC_MEMBER_OFFSET(ScriptStateChangeArguments, target) - sizeof(LocalVarEntry) - 1];
        const STATECONTROLLER *target;
    } CheckFrame;
    typedef char check_check_frame[(sizeof(void *) != 4 || sizeof(CheckFrame) == 0x20) ? 1 : -1];
    enum { CheckFrameSize = sizeof(M11_M11_Entranceguard_WatchEntranceState_on_perception_Children) };
    const ScriptPerception *perception = pData;
    CheckFrame *frame = SF.Alloc(CheckFrameSize);
    volatile u8 firstFlag;
    volatile u8 secondFlag;

    if (frame == NULL) {
        ZDebugBreak();
    }
    __ob_rt_call(pSS, &frame->header, 3, &Alllevels_Perceptionconverter_HasLastVisualKindBit16_fc);
    firstFlag = ((Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame *)frame)->result;
    __ob_rt_call(pSS, &frame->header, 4, &Alllevels_Perceptionconverter_HasLastVisualKindBit23_fc);
    secondFlag = frame->result;
    if (perception->type == ePerceptionType_HitmanVisible && ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 550.0f && ((u8)firstFlag || (u8)secondFlag)) {
        frame->target = &M11_M11_Entranceguard_ConfrontHitmanState;
        __ob_rt_call_state(pSS, &frame->header, 5, &__ob_rt_change_state);
    }
    sc_forward_message(pSS, msg, pData);
    SF.Free(frame);
}

void M11_M11_Entranceguard_WatchEntranceState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M11_M11_Entranceguard_WatchEntranceState_on_perception(pSS, msg, pData);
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
    Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit23;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    M11_M11_Entranceguard_RemarkOnHitmanAsNobody_Frame M11_M11_Entranceguard_RemarkOnHitmanAsNobody;
    Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame Alllevels_Perceptionconverter_HasLastVisualKindBit16;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Entranceguard_WatchEntranceState_run_Children;

f32 M11_M11_Entranceguard_WatchEntranceState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Entranceguard_WatchEntranceState_run_Frame *frame;
    LocalVarEntry *next;
    LocalVarEntry *child;
    f32 now;
    M11_M11_Entranceguard_WatchEntranceState_Variables *pStateVariables;
    M11_M11_Entranceguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Entranceguard_WatchEntranceState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    pStateVariables = pSS->m_pStateVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Entranceguard_WatchEntranceState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Entranceguard_WatchEntranceState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
    case 3:
    case 12:
check_watch_deadline:
        if (pStateVariables->watchUntil <= ScriptImports.Engine__Gettime()) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Entranceguard_WalkRouteUntilBreakState;
            __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.2f;
    case 5:
        if (ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 550.0f && ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0) {
            if (pScriptVariables->watchedSuit == ScriptImports.Silevelcontrol__Getcurrenthitmansuit()) {
                __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_HasLastVisualKindBit16_fc);
                return SC_CONTINUE;
            } else {
                goto check_watch_deadline;
            }
        }
        goto check_watch_deadline;
    case 6:
        frame->frameFlags = (frame->frameFlags & ~1) | (((volatile Alllevels_Perceptionconverter_HasLastVisualKindBit16_Frame *)pFrame->m_pNextVariables)->result & 1);
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Perceptionconverter_HasLastVisualKindBit23_fc);
        return SC_CONTINUE;
    case 7:
        next = pFrame->m_pNextVariables;
        frame->frameFlags = (frame->frameFlags & ~2) | ((((u8)((Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame *)next)->result) & 1) << 1);
        if ((*(volatile u8 *)&frame->frameFlags & 1) || (*(volatile u8 *)&frame->frameFlags & 2)) {
            ((ScriptStateChangeArguments *)next)->target = &M11_M11_Entranceguard_ConfrontHitmanState;
            __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 8:
        ((Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 9:
        __ob_rt_call(pSS, pFrame, 10, &M11_M11_Entranceguard_RemarkOnHitmanAsNobody_fc);
        return SC_CONTINUE;
    case 10:
        now = ScriptImports.Engine__Gettime();
        pFrame->m_lFunctionIndex = 11;
        pStateVariables->watchUntil = (f32)(now + 20.0f);
        return 5.0f;
    case 11:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Entranceguard_WalkToWatchPostState;
        __ob_rt_call_state(pSS, pFrame, 12, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 13:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Entranceguard_WalkRouteUntilBreakState;
        __ob_rt_call_state(pSS, pFrame, 14, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 14:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (SF.CheckTimeout()) {
            return 0.0f;
        }
        goto resume;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}
