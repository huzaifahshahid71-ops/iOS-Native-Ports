#include "openblood/decompiled.h"
#include "M05_M05_Cameraguard.h"
#include "module-support.h"
#include "Alllevels/Guard.h"

#define M05_M05_DONUTGUARD_VARIABLES \
    M05_M05_CAMERAGUARD_VARIABLES \
    union { \
        s32 donutGuardFlags; \
        struct { \
            u8 donutsPlaced : 1; \
            u8 flag320_1 : 1; \
            u8 flag320_2 : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 primaryDisguiseSuit; \
    s32 currentHitmanSuit; \
    REF cameraLookAt; \
    s32 allowedSuit0; \
    s32 allowedSuit1; \
    s32 allowedSuit2; \
    s32 allowedSuit3; \
    REF colleague; \
    REF door; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    closeDoorWaypoint;

typedef struct {
    M05_M05_DONUTGUARD_VARIABLES
} M05_M05_Donutguard_Variables;
typedef char check_m05_m05_donutguard_variables[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_Variables) == 0x34c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sptr distancebetweenobjects;
} M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame;
typedef char check_m05_m05_donutguard_resumeguardingwhentargetfaraway_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} M05_M05_Donutguard_CloseDoorState_run_Frame;
typedef char check_m05_m05_donutguard_closedoorstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_CloseDoorState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 approachResult;
} M05_M05_Donutguard_PlaceDonutsOnTableState_run_Frame;
typedef char check_m05_m05_donutguard_placedonutsontablestate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_PlaceDonutsOnTableState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 warn1SpeechResult;
    s32 warn2SpeechResult;
    s32 chaseResult;
    s32 finalWarnSpeechResult;
    s32 alertDeadline;
} M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_Frame;
typedef char check_m05_m05_donutguard_followhitmanwithdonutslongstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_Frame) == 0x2c) ? 1 : -1];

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
    s32 warnSpeechResult;
    s32 chaseResult;
    s32 finalWarnSpeechResult;
    s32 alertDeadline;
} M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_Frame;
typedef char check_m05_m05_donutguard_followhitmanwithdonutsshortstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} M05_M05_Donutguard_OfferDonutsState_run_Frame;
typedef char check_m05_m05_donutguard_offerdonutsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_OfferDonutsState_run_Frame) == 0x18) ? 1 : -1];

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
    s32 speechResult;
    s32 approachResult;
} M05_M05_Donutguard_PickUpDonutsState_run_Frame;
typedef char check_m05_m05_donutguard_pickupdonutsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_PickUpDonutsState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} M05_M05_Donutguard_WalkToDonutsState_run_Frame;
typedef char check_m05_m05_donutguard_walktodonutsstate_run_frame[(sizeof(void *) != 4 || sizeof(M05_M05_Donutguard_WalkToDonutsState_run_Frame) == 0x18) ? 1 : -1];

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
extern const FUNCTIONCONTROLLER Alllevels_Cameraguard_OnStandUp_fc;
extern const STATECONTROLLER Alllevels_Cameraguard_MonitorCameraState;
extern const STATECONTROLLER Alllevels_Cameraguard_SitDownState;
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
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceLeftHandItemAtObject_fc;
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
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_LookAtIfNotAlready_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_DispatchPerceptionToHandler_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_F13_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_StorePerception_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ComputePerceptionPriority_fc;
extern const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetAlertLevel_fc;
extern const FUNCTIONCONTROLLER SendPerception_fc;
extern const FUNCTIONCONTROLLER M05_M05_Cameraguard_root_enter_fc;
extern const STATECONTROLLER M05_M05_Cameraguard_EatDonutsState;
extern const FUNCTIONCONTROLLER M05_M05_Cameraguard_HandleDeath_fc;
extern const FUNCTIONCONTROLLER M05_M05_Cameraguard_DisableUpperBodyHoldAnimations_fc;
extern const SCRIPTCREATOR __ob_script_M05_M05_Cameraguard;
extern const STATECONTROLLER M05_M05_Cameraguard_root;
extern const FUNCTIONCONTROLLER M05_M05_Cameraguard_PlaySeatedAnimation_fc;
void M05_M05_Cameraguard_Imports(ScriptState *pSS);
extern anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
extern anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
extern REF Alllevels_Perceptionconverter_savedHitman;

const FUNCTIONCONTROLLER M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_CloseDoorState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_CloseDoorState_run_fc;
const STATECONTROLLER M05_M05_Donutguard_CloseDoorState;
const FUNCTIONCONTROLLER M05_M05_Donutguard_PlaceDonutsOnTableState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_PlaceDonutsOnTableState_run_fc;
const STATECONTROLLER M05_M05_Donutguard_PlaceDonutsOnTableState;
const FUNCTIONCONTROLLER M05_M05_Donutguard_root_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsLongState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_fc;
const STATECONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsLongState;
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsShortState_destroy_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_fc;
const STATECONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsShortState;
const FUNCTIONCONTROLLER M05_M05_Donutguard_RespondToTrespassState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_RespondToTrespassState_run_fc;
const STATECONTROLLER M05_M05_Donutguard_RespondToTrespassState;
const FUNCTIONCONTROLLER M05_M05_Donutguard_OfferDonutsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_OfferDonutsState_run_fc;
const STATECONTROLLER M05_M05_Donutguard_OfferDonutsState;
const FUNCTIONCONTROLLER M05_M05_Donutguard_EnterIdle_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_PickUpDonutsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_PickUpDonutsState_run_fc;
const STATECONTROLLER M05_M05_Donutguard_PickUpDonutsState;
const FUNCTIONCONTROLLER M05_M05_Donutguard_root_run_fc;
const STATECONTROLLER M05_M05_Donutguard_root;
const FUNCTIONCONTROLLER M05_M05_Donutguard_WalkToDonutsState_enter_fc;
const FUNCTIONCONTROLLER M05_M05_Donutguard_WalkToDonutsState_run_fc;
const STATECONTROLLER M05_M05_Donutguard_WalkToDonutsState;
const FUNCTIONCONTROLLER M05_M05_Donutguard_PlayStandAnimation_fc;
f32 M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway(ScriptState *pSS);
f32 M05_M05_Donutguard_CloseDoorState_enter(ScriptState *pSS);
void M05_M05_Donutguard_CloseDoorState_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Donutguard_CloseDoorState_messages(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Donutguard_CloseDoorState_run(ScriptState *pSS);
f32 M05_M05_Donutguard_PlaceDonutsOnTableState_enter(ScriptState *pSS);
f32 M05_M05_Donutguard_PlaceDonutsOnTableState_run(ScriptState *pSS);
f32 M05_M05_Donutguard_root_enter(ScriptState *pSS);
f32 M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter(ScriptState *pSS);
f32 M05_M05_Donutguard_FollowHitmanWithDonutsLongState_destroy(ScriptState *pSS);
f32 M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run(ScriptState *pSS);
f32 M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter(ScriptState *pSS);
f32 M05_M05_Donutguard_FollowHitmanWithDonutsShortState_destroy(ScriptState *pSS);
f32 M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run(ScriptState *pSS);
f32 M05_M05_Donutguard_RespondToTrespassState_enter(ScriptState *pSS);
f32 M05_M05_Donutguard_RespondToTrespassState_run(ScriptState *pSS);
void M05_M05_Donutguard_Imports(ScriptState *pSS);
f32 M05_M05_Donutguard_OfferDonutsState_enter(ScriptState *pSS);
f32 M05_M05_Donutguard_OfferDonutsState_run(ScriptState *pSS);
void M05_M05_Donutguard_on_m05_donutsplaced(ScriptState *pSS, ZMSG msg, void *pData);
void M05_M05_Donutguard_on_perception(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Donutguard_EnterIdle(ScriptState *pSS);
void M05_M05_Donutguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M05_M05_Donutguard_PickUpDonutsState_enter(ScriptState *pSS);
f32 M05_M05_Donutguard_PickUpDonutsState_run(ScriptState *pSS);
f32 M05_M05_Donutguard_root_run(ScriptState *pSS);
void M05_M05_Donutguard_StaticImports(ScriptState *pSS);
void M05_M05_Donutguard_Initialize(void);
f32 M05_M05_Donutguard_WalkToDonutsState_enter(ScriptState *pSS);
f32 M05_M05_Donutguard_WalkToDonutsState_run(ScriptState *pSS);
void M05_M05_Donutguard_UnpackResources(ScriptState *pSS);
void M05_M05_Donutguard_UnpackStaticResources(ScriptState *pSS);
f32 M05_M05_Donutguard_PlayStandAnimation(ScriptState *pSS);

static const FUNCTIONCONTROLLER *const M05_M05_Donutguard_functions[] = {
    &Alllevels_Perceptionconverter_SetAlertLevel_fc,
    &Alllevels_Perceptionconverter_ComputePerceptionPriority_fc,
    &Alllevels_Perceptionconverter_IsSameTargetAndDress_fc,
    &M05_M05_Donutguard_EnterIdle_fc,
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
    &M05_M05_Cameraguard_HandleDeath_fc,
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
    &M05_M05_Cameraguard_PlaySeatedAnimation_fc,
    &M05_M05_Cameraguard_DisableUpperBodyHoldAnimations_fc,
    &Alllevels_Cameraguard_OnStandUp_fc,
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
    &M05_M05_Donutguard_PlayStandAnimation_fc,
};
static const STATECONTROLLER *const M05_M05_Donutguard_virtual_states[] = {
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
    &Alllevels_Cameraguard_MonitorCameraState,
    &M05_M05_Donutguard_RespondToTrespassState,
    &M05_M05_Donutguard_PickUpDonutsState,
    &M05_M05_Donutguard_PlaceDonutsOnTableState,
    &M05_M05_Donutguard_FollowHitmanWithDonutsShortState,
};
const FUNCTIONCONTROLLER M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_fc = { M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway, sizeof(M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame), SC_LOCALS_SIZE(M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame, distancebetweenobjects), 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_CloseDoorState_enter_fc = { M05_M05_Donutguard_CloseDoorState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_CloseDoorState_run_fc = { M05_M05_Donutguard_CloseDoorState_run, sizeof(M05_M05_Donutguard_CloseDoorState_run_Frame), SC_LOCALS_SIZE(M05_M05_Donutguard_CloseDoorState_run_Frame, walkResult), 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_PlaceDonutsOnTableState_enter_fc = { M05_M05_Donutguard_PlaceDonutsOnTableState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_PlaceDonutsOnTableState_run_fc = { M05_M05_Donutguard_PlaceDonutsOnTableState_run, sizeof(M05_M05_Donutguard_PlaceDonutsOnTableState_run_Frame), SC_LOCALS_SIZE(M05_M05_Donutguard_PlaceDonutsOnTableState_run_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_root_enter_fc = { M05_M05_Donutguard_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter_fc = { M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsLongState_destroy_fc = { M05_M05_Donutguard_FollowHitmanWithDonutsLongState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_fc = { M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run, sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_Frame), SC_LOCALS_SIZE(M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter_fc = { M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsShortState_destroy_fc = { M05_M05_Donutguard_FollowHitmanWithDonutsShortState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_fc = { M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run, sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_Frame), SC_LOCALS_SIZE(M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_RespondToTrespassState_enter_fc = { M05_M05_Donutguard_RespondToTrespassState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_RespondToTrespassState_run_fc = { M05_M05_Donutguard_RespondToTrespassState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_OfferDonutsState_enter_fc = { M05_M05_Donutguard_OfferDonutsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_OfferDonutsState_run_fc = { M05_M05_Donutguard_OfferDonutsState_run, sizeof(M05_M05_Donutguard_OfferDonutsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Donutguard_OfferDonutsState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_EnterIdle_fc = { M05_M05_Donutguard_EnterIdle, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_PickUpDonutsState_enter_fc = { M05_M05_Donutguard_PickUpDonutsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_PickUpDonutsState_run_fc = { M05_M05_Donutguard_PickUpDonutsState_run, sizeof(M05_M05_Donutguard_PickUpDonutsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Donutguard_PickUpDonutsState_run_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_root_run_fc = { M05_M05_Donutguard_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_WalkToDonutsState_enter_fc = { M05_M05_Donutguard_WalkToDonutsState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_WalkToDonutsState_run_fc = { M05_M05_Donutguard_WalkToDonutsState_run, sizeof(M05_M05_Donutguard_WalkToDonutsState_run_Frame), SC_LOCALS_SIZE(M05_M05_Donutguard_WalkToDonutsState_run_Frame, result), 0 };
const FUNCTIONCONTROLLER M05_M05_Donutguard_PlayStandAnimation_fc = { M05_M05_Donutguard_PlayStandAnimation, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER M05_M05_Donutguard_root = { &M05_M05_Donutguard_root_run_fc, &M05_M05_Donutguard_root_enter_fc, 0, 0, M05_M05_Donutguard_functions, 1, 8, &M05_M05_Cameraguard_root, 0 };
const STATECONTROLLER M05_M05_Donutguard_CloseDoorState = { &M05_M05_Donutguard_CloseDoorState_run_fc, &M05_M05_Donutguard_CloseDoorState_enter_fc, 0, M05_M05_Donutguard_CloseDoorState_messages, M05_M05_Donutguard_functions, 2, 8, &M05_M05_Donutguard_root, 0 };
const STATECONTROLLER M05_M05_Donutguard_PlaceDonutsOnTableState = { &M05_M05_Donutguard_PlaceDonutsOnTableState_run_fc, &M05_M05_Donutguard_PlaceDonutsOnTableState_enter_fc, 0, 0, M05_M05_Donutguard_functions, 2, 8, &M05_M05_Donutguard_root, 0 };
const STATECONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsLongState = { &M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_fc, &M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter_fc, &M05_M05_Donutguard_FollowHitmanWithDonutsLongState_destroy_fc, 0, M05_M05_Donutguard_functions, 2, 8, &M05_M05_Donutguard_root, 0 };
const STATECONTROLLER M05_M05_Donutguard_FollowHitmanWithDonutsShortState = { &M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_fc, &M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter_fc, &M05_M05_Donutguard_FollowHitmanWithDonutsShortState_destroy_fc, 0, M05_M05_Donutguard_functions, 2, 8, &M05_M05_Donutguard_root, 0 };
const STATECONTROLLER M05_M05_Donutguard_RespondToTrespassState = { &M05_M05_Donutguard_RespondToTrespassState_run_fc, &M05_M05_Donutguard_RespondToTrespassState_enter_fc, 0, 0, M05_M05_Donutguard_functions, 2, 8, &M05_M05_Donutguard_root, 0 };
const STATECONTROLLER M05_M05_Donutguard_OfferDonutsState = { &M05_M05_Donutguard_OfferDonutsState_run_fc, &M05_M05_Donutguard_OfferDonutsState_enter_fc, 0, 0, M05_M05_Donutguard_functions, 2, 8, &M05_M05_Donutguard_root, 0 };
const STATECONTROLLER M05_M05_Donutguard_PickUpDonutsState = { &M05_M05_Donutguard_PickUpDonutsState_run_fc, &M05_M05_Donutguard_PickUpDonutsState_enter_fc, 0, 0, M05_M05_Donutguard_functions, 2, 8, &M05_M05_Donutguard_root, 0 };
const STATECONTROLLER M05_M05_Donutguard_WalkToDonutsState = { &M05_M05_Donutguard_WalkToDonutsState_run_fc, &M05_M05_Donutguard_WalkToDonutsState_enter_fc, 0, 0, M05_M05_Donutguard_functions, 2, 8, &M05_M05_Donutguard_root, 0 };
static const SCRIPTIMPORT M05_M05_Donutguard_properties[] = { { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_BYTE, 1 }, { SIT_BYTE, 1 }, { SIT_LONG, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M05_M05_Donutguard_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M05_M05_Donutguard = {
    "M05_M05_Donutguard",
    sizeof(M05_M05_Donutguard_Variables),
    sizeof(Alllevels_Guard_StateVariables),
    &M05_M05_Donutguard_root,
    &__ob_script_M05_M05_Cameraguard,
    M05_M05_Donutguard_virtual_states,
    M05_M05_Donutguard_ProcessMessage,
    M05_M05_Donutguard_Initialize,
    M05_M05_Donutguard_statics,
    M05_M05_Donutguard_Imports,
    M05_M05_Donutguard_StaticImports,
    M05_M05_Donutguard_UnpackResources,
    M05_M05_Donutguard_UnpackStaticResources,
    M05_M05_Donutguard_properties
};

f32 M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame *frame;
    const volatile M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame *)pFrame;
    vframe = (const volatile M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame *)pFrame;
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
        frame->distancebetweenobjects = (s32)ScriptImports.Scene__Getdistancebetweenobjects(pSS->m_rThis, (REF)pScriptVariables->target4);
        if (vframe->distancebetweenobjects >= 0x321) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Cameraguard_SitDownState;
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

f32 M05_M05_Donutguard_CloseDoorState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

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
        if (!ScriptImports.Silevelcontrol__Isdooropen(pScriptVariables->door)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Cameraguard_SitDownState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        pScriptVariables->idleState = &M05_M05_Donutguard_CloseDoorState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Donutguard_CloseDoorState_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {

    enum { CallFrameSize = sizeof(ScriptStateTransitionFrame) };
    M05_M05_Donutguard_Variables *vars = pSS->m_pScriptVariables;
    const ScriptPerception *perception = pData;
    LocalVarEntry *frame = SF.Alloc(CallFrameSize);
    if (frame == NULL) {
        ZDebugBreak();
    }
    if (perception->type == ePerceptionType_HitmanVisible &&
        ScriptImports.Scene__Getdistancebetweenobjects(
            (REF)vars->closeDoorWaypoint, ScriptImports.Silevelcontrol__Gethitman()) < 300.0f) {
        if (ScriptImports.Item__Getowner(vars->donutBox) == Alllevels_Perceptionconverter_savedHitman) {
            s32 suit;
            vars->currentHitmanSuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, vars->donutBox);
            suit = vars->currentHitmanSuit;
            if (suit == vars->allowedSuit0 || suit == vars->allowedSuit1 ||
                suit == vars->allowedSuit2 || suit == vars->allowedSuit3) {
                sc_forward_message(pSS, msg, pData);
            } else if (suit == vars->primaryDisguiseSuit) {
                ((ScriptStateTransitionFrame *)frame)->target = &M05_M05_Donutguard_FollowHitmanWithDonutsLongState;
                __ob_rt_call_state(pSS, frame, 9, &__ob_rt_change_state);
            } else {
                ((ScriptStateTransitionFrame *)frame)->target = &M05_M05_Donutguard_FollowHitmanWithDonutsShortState;
                __ob_rt_call_state(pSS, frame, 10, &__ob_rt_change_state);
            }
        } else {
            s32 suit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            vars->currentHitmanSuit = suit;
            if (suit == vars->allowedSuit0 || suit == vars->allowedSuit1 ||
                suit == vars->allowedSuit2 || suit == vars->allowedSuit3) {
                sc_forward_message(pSS, msg, pData);
            } else {
                ((ScriptStateTransitionFrame *)frame)->target = &M05_M05_Donutguard_RespondToTrespassState;
                __ob_rt_call_state(pSS, frame, 11, &__ob_rt_change_state);
            }
        }
    } else {
        sc_forward_message(pSS, msg, pData);
    }
    SF.Free(frame);
}

void M05_M05_Donutguard_CloseDoorState_messages(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_perception:
        M05_M05_Donutguard_CloseDoorState_on_perception(pSS, msg, pData);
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
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlayStandAnimationByTension_Frame Alllevels_Human_PlayStandAnimationByTension;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_CloseDoorState_run_Children;

f32 M05_M05_Donutguard_CloseDoorState_run(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    volatile M05_M05_Donutguard_CloseDoorState_run_Frame *vframe;
    LocalVarEntry *child;
    s32 resume2;
    M05_M05_Donutguard_Variables *pScriptVariables;
    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Donutguard_CloseDoorState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    resume2 = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume2) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Donutguard_CloseDoorState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Donutguard_CloseDoorState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 2: {
        volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
        args->target = (uptr)pScriptVariables->closeDoorWaypoint;
        args->followUp = NULL;
        args->runFollowUp = 1;
    }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 3:
        vframe->walkResult = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 1.0f;
    case 5:
        messageData = 0;
        SF.SendCommand(pScriptVariables->door, MSG_doorclose, &messageData, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((volatile Alllevels_Human_PlayStandAnimationByTension_Frame *)pFrame->m_pNextVariables)->duration = 0;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlayStandAnimationByTension_fc);
        return SC_CONTINUE;
        return 0.0f;
    case 7:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Cameraguard_SitDownState;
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

f32 M05_M05_Donutguard_PlaceDonutsOnTableState_enter(ScriptState *pSS) {
    enum { ChildFrameSize = sizeof(ScriptStateTransitionFrame) };
    LocalVarEntry *pFrame;
    M05_M05_Donutguard_Variables *variables;

    pFrame = __ob_rt_frame(pSS);
    variables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *nextFrame = SF.Alloc(ChildFrameSize);
        pFrame->m_pNextVariables = nextFrame;
        if (nextFrame == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = ChildFrameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        const REF self = pSS->m_rThis;
        if (ScriptImports.Item__Getowner(variables->donutBox) == 0 ? self == 1 : self == 0) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_PickUpDonutsState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    }
    case 2:
        variables->idleState = &M05_M05_Donutguard_PlaceDonutsOnTableState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartEventCameraWithPosition_Frame Alllevels_Basefunc_StartEventCameraWithPosition;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PlaceLeftHandItemAtObject_Frame Alllevels_Human_PlaceLeftHandItemAtObject;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_PlaceDonutsOnTableState_run_Children;

f32 M05_M05_Donutguard_PlaceDonutsOnTableState_run(ScriptState *pSS) {
    typedef struct {
        u8 beforeTable[SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, target4)];
        REF table;
        REF donuts;
        u8 beforeCameraLookAt[SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, cameraLookAt) - SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, importedRef318)];
        REF cameraLookAt;
        u8 beforeColleague[SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, colleague) - SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, allowedSuit0)];
        REF colleague;
    } DonutguardVariables;
    typedef char check_donutguard_variables[(sizeof(void *) != 4 || sizeof(DonutguardVariables) == 0x344) ? 1 : -1];
    typedef volatile struct {
        LocalVarEntry header;
        s32 result;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 padding[3];
        uptr target;
        const FUNCTIONCONTROLLER *followUp;
    } ApproachArguments;
    typedef char check_approach_arguments[(sizeof(void *) != 4 || sizeof(ApproachArguments) == 0x24) ? 1 : -1];
    typedef struct {
        u8 faced : 1;
        u8 : 7;
    } FaceResult;
    typedef struct {
        u8 turn : 1;
        u8 : 7;
    } FaceOptions;
    typedef volatile struct {
        LocalVarEntry header;
        FaceResult result;
        FaceOptions options;
        u8 padding[2];
        f32 tolerance;
        uptr target;
    } FaceArguments;
    typedef struct {
        LocalVarEntry header;
        FaceResult faceResult;
        u8 padding[3];
        s32 approachResult;
    } EatDonutsFrame;
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DonutguardVariables *variables = pSS->m_pScriptVariables;
    EatDonutsFrame *frame = (EatDonutsFrame *)pFrame;

resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(M05_M05_Donutguard_PlaceDonutsOnTableState_run_Children));
        pFrame->m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Donutguard_PlaceDonutsOnTableState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ApproachArguments *approach;

        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        approach = (ApproachArguments *)pFrame->m_pNextVariables;
        approach->target = variables->table;
        approach->followUp = NULL;
        approach->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        REF table = variables->table;

        frame->approachResult = ((ApproachArguments *)pFrame->m_pNextVariables)->result;
        ((FaceArguments *)pFrame->m_pNextVariables)->target = table;
        ((FaceArguments *)pFrame->m_pNextVariables)->options.turn = 1;
        ((FaceArguments *)pFrame->m_pNextVariables)->tolerance = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    }
    case 3: {
        volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *pickUp;
        FaceResult *faceResult = &frame->faceResult;

        faceResult->faced = ((FaceArguments *)pFrame->m_pNextVariables)->result.faced;
        ScriptImports.Item__Setforceunpickablebyhm(variables->donuts, 1);
        pickUp = (volatile Alllevels_Human_PlaceLeftHandItemAtObject_Frame *)pFrame->m_pNextVariables;
        pickUp->item = variables->donuts;
        pickUp->destination = variables->table;
        pickUp->copyDirection = 1;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaceLeftHandItemAtObject_fc);
        return SC_CONTINUE;
    }
    case 4: {
        volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *camera = (volatile Alllevels_Basefunc_StartEventCameraWithPosition_Frame *)pFrame->m_pNextVariables;

        camera->subject = variables->table;
        camera->lookAt = variables->cameraLookAt;
        camera->priority = 50;
        camera->duration = 20.0f;
        camera->position = eEventCameraPosition_DefaultPosition;
        __ob_rt_call_any(pSS, pFrame, 5, &Alllevels_Basefunc_StartEventCameraWithPosition_fc);
        return SC_CONTINUE;
    }
    case 5:
        ScriptImports.Hm3Gui__Displaypipinfo("/M05/Info/GuardsPassedOut");
        SF.SendCommand(variables->colleague, MSG_m05_eatdonuts, NULL, pSS->m_rThis);
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
    case 6:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Cameraguard_EatDonutsState;
        __ob_rt_call_state(pSS, pFrame, 7, &__ob_rt_change_state);
        return SC_CONTINUE;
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

f32 M05_M05_Donutguard_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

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
        __ob_rt_call(pSS, pFrame, 2, &M05_M05_Cameraguard_root_enter_fc);
        return SC_CONTINUE;
    case 2:
        pScriptVariables->idleState = &Alllevels_Cameraguard_SitDownState;
        pScriptVariables->flag320_1 = 0;
        pScriptVariables->donutsPlaced = 0;
        pScriptVariables->flag320_2 = 1;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M05_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter_Children;

f32 M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsLongState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->donutBox) != Alllevels_Perceptionconverter_savedHitman) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_PickUpDonutsState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->idleState = &M05_M05_Donutguard_FollowHitmanWithDonutsLongState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Donutguard_FollowHitmanWithDonutsLongState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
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
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway;
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_Children;

f32 M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 warnFlags;
        u8 pad15[3];
        volatile s32 warn1SpeechResult;
        volatile s32 warn2SpeechResult;
        volatile s32 chaseResult;
        s32 finalWarnSpeechResult;
        volatile s32 alertDeadline;
    } DonutGuardState3Frame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 stopDistance;
        REF target;
        const FUNCTIONCONTROLLER *callback;
    } FollowWithCallbackArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 flag;
    } SingleFlagArguments;
    typedef struct {
        LocalVarEntry header;
        REF source;
        ePerceptionInfo info;
        eInterestlevel level;
        ePerceptionType type;
    } AlertArguments;

    enum { CallFrameSize = sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsLongState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Donutguard_Variables *vars = pSS->m_pScriptVariables;
    DonutGuardState3Frame *frame = (DonutGuardState3Frame *)pFrame;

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
        frame->warnFlags.b1 = 0;
        frame->warnFlags.b2 = 0;
        frame->warnFlags.b0 = 0;
        frame->alertDeadline = (s32)(ScriptImports.Engine__Gettime() + 22.0f);
    case 2:
    case 3:
    case 14:
        if (ScriptImports.Item__Getowner(vars->donutBox) == Alllevels_Perceptionconverter_savedHitman) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4: {
            volatile FollowWithCallbackArguments *args = (volatile FollowWithCallbackArguments *)pFrame->m_pNextVariables;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            args->stopDistance = -100.0f;
            args->callback = &M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_fc;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        }
        } else {
        case 15:
            ((SingleFlagArguments *)pFrame->m_pNextVariables)->flag.b0 = 1;
            __ob_rt_call(pSS, pFrame, 16, &Alllevels_Human_HolsterWeapon_fc);
            return SC_CONTINUE;
        }
    case 5: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->chaseResult = ((const FollowWithCallbackArguments *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 6:
        if (ScriptImports.Engine__Gettime() > (f32)frame->alertDeadline) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male02/All_G_G_E_HMSI_M2_02G";
            __ob_rt_call(pSS, pFrame, 7, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        } else if (!frame->warnFlags.b1) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/FBIDonuts/M05_FBID_01FBIInA";
            __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        } else if (!frame->warnFlags.b2) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/M05/Oneliners/FBIDonuts/M05_FBID_02FBIInB";
            __ob_rt_call(pSS, pFrame, 13, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 11:
wait_recheck:
        pFrame->m_lFunctionIndex = 14;
        return 2.0f;
    case 7:
        frame->finalWarnSpeechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        ((SingleFlagArguments *)pFrame->m_pNextVariables)->flag.b0 = 1;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 8: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 9:
        pFrame->m_lFunctionIndex = 10;
        return 4.0f;
    case 10: {
        REF owner = ScriptImports.Item__Getowner(vars->donutBox);
        if (owner == Alllevels_Perceptionconverter_savedHitman) {
            volatile AlertArguments *args = (volatile AlertArguments *)pFrame->m_pNextVariables;
            args->type = ePerceptionType_HitmanVisible;
            args->level = eInterestlevel_Threatening;
            args->source = owner;
            args->info = ePerceptionInfo_NONE;
            __ob_rt_call(pSS, pFrame, 11, &SendPerception_fc);
            return SC_CONTINUE;
        }
        goto wait_recheck;
    }
    case 12:
        frame->warn1SpeechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        frame->warnFlags.b1 = 1;
        goto wait_recheck;
    case 13:
        frame->warn2SpeechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        frame->warnFlags.b2 = 1;
        goto wait_recheck;
    case 16:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_PickUpDonutsState;
        __ob_rt_call_state(pSS, pFrame, 17, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 17:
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
    M05_SetAlertLevel_Frame Alllevels_Perceptionconverter_SetMinInterestLevel;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter_Children;

f32 M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsShortState_enter_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (ScriptImports.Item__Getowner(pScriptVariables->donutBox) != Alllevels_Perceptionconverter_savedHitman) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_PickUpDonutsState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 2:
        ((M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Suspicious;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Perceptionconverter_SetMinInterestLevel_fc);
        return SC_CONTINUE;
    case 3:
        pScriptVariables->idleState = &M05_M05_Donutguard_FollowHitmanWithDonutsShortState;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M05_M05_Donutguard_FollowHitmanWithDonutsShortState_destroy(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_SetAlertLevel_Frame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_SetAlertLevel_Frame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ((volatile M05_SetAlertLevel_Frame *)pFrame->m_pNextVariables)->alertLevel = eInterestlevel_Neutral;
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
    Alllevels_Basefunc_FollowObjectWalking_Frame Alllevels_Basefunc_FollowObjectWalking;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_DrawWeapon_Frame Alllevels_Human_DrawWeapon;
    Alllevels_Human_HolsterWeapon_Frame Alllevels_Human_HolsterWeapon;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_Frame M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway;
    ScriptSendPerceptionFrame SendPerception;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_Children;

f32 M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 warnFlags;
        u8 pad15[3];
        volatile s32 warnSpeechResult;
        s32 chaseResult;
        volatile s32 finalWarnSpeechResult;
        volatile s32 alertDeadline;
    } DonutGuardState4Frame;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        f32 stopDistance;
        REF target;
        const FUNCTIONCONTROLLER *callback;
    } FollowWithCallbackArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 flag;
    } SingleFlagArguments;
    typedef struct {
        LocalVarEntry header;
        REF source;
        ePerceptionInfo info;
        eInterestlevel level;
        ePerceptionType type;
    } AlertArguments;

    enum { CallFrameSize = sizeof(M05_M05_Donutguard_FollowHitmanWithDonutsShortState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const M05_M05_Donutguard_Variables *vars = pSS->m_pScriptVariables;
    DonutGuardState4Frame *frame = (DonutGuardState4Frame *)pFrame;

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
        frame->warnFlags.b0 = 0;
        frame->alertDeadline = (s32)(ScriptImports.Engine__Gettime() + 10.0f);
    case 2:
    case 3:
    case 9:
    case 13:
check_owner:
        if (ScriptImports.Item__Getowner(vars->donutBox) == Alllevels_Perceptionconverter_savedHitman) {
            if (__ob_rt_check_timeout(pSS, 4)) {
                return 0.0f;
            }
        case 4: {
            volatile FollowWithCallbackArguments *args = (volatile FollowWithCallbackArguments *)pFrame->m_pNextVariables;
            args->target = Alllevels_Perceptionconverter_savedHitman;
            args->stopDistance = -100.0f;
            args->callback = &M05_M05_Donutguard_ResumeGuardingWhenTargetFarAway_fc;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_FollowObjectWalking_fc);
            return SC_CONTINUE;
        }
        } else {
        case 14:
            ((SingleFlagArguments *)pFrame->m_pNextVariables)->flag.b0 = 1;
            __ob_rt_call(pSS, pFrame, 15, &Alllevels_Human_HolsterWeapon_fc);
            return SC_CONTINUE;
        }
    case 5:
        frame->chaseResult = ((const FollowWithCallbackArguments *)pFrame->m_pNextVariables)->result;
        if (ScriptImports.Engine__Gettime() > (f32)frame->alertDeadline) {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male02/All_G_G_E_HMSl_M2_03G";
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        } else {
            ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
                "/AllLevels/Oneliners/Generic/Guards/Extras/HMStealsItem/Male02/All_G_G_E_HMSI_M2_02G";
            __ob_rt_call(pSS, pFrame, 10, &Alllevels_Human_PlaySpeechLine_fc);
            return SC_CONTINUE;
        }
    case 6: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->finalWarnSpeechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 3.0f;
    case 8: {
        REF owner = ScriptImports.Item__Getowner(vars->donutBox);
        if (owner == Alllevels_Perceptionconverter_savedHitman) {
            volatile AlertArguments *args = (volatile AlertArguments *)pFrame->m_pNextVariables;
            args->type = ePerceptionType_HitmanVisible;
            args->level = eInterestlevel_Threatening;
            args->source = owner;
            args->info = ePerceptionInfo_NONE;
            __ob_rt_call(pSS, pFrame, 9, &SendPerception_fc);
            return SC_CONTINUE;
        }
        goto check_owner;
    }
    case 10: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        frame->warnSpeechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 11, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 11:
        ((SingleFlagArguments *)pFrame->m_pNextVariables)->flag.b0 = 1;
        __ob_rt_call(pSS, pFrame, 12, &Alllevels_Human_DrawWeapon_fc);
        return SC_CONTINUE;
    case 12:
        pFrame->m_lFunctionIndex = 13;
        return 4.0f;
    case 15:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_PickUpDonutsState;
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

f32 M05_M05_Donutguard_RespondToTrespassState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Donutguard_CloseDoorState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Guard_RespondToTrespassingHitman_Frame Alllevels_Guard_RespondToTrespassingHitman;
    Alllevels_Perceptionconverter_StorePerception_Frame Alllevels_Perceptionconverter_StorePerception;
} M05_M05_Donutguard_RespondToTrespassState_run_Children;

f32 M05_M05_Donutguard_RespondToTrespassState_run(ScriptState *pSS) {
    typedef struct {
        u32 words[10];
    } PerceptionSnapshot;
    typedef struct {
        u8 beforePerception[SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, perception)];
        PerceptionSnapshot savedPerception;
    } DonutGuardVariables;
    typedef struct {
        LocalVarEntry header;
        PerceptionSnapshot perception;
    } PerceptionForwardArguments;

    enum { CallFrameSize = sizeof(M05_M05_Donutguard_RespondToTrespassState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const DonutGuardVariables *vars = pSS->m_pScriptVariables;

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
    case 1: {
        volatile Alllevels_Perceptionconverter_StorePerception_Frame *args = (volatile Alllevels_Perceptionconverter_StorePerception_Frame *)pFrame->m_pNextVariables;
        args->type = ePerceptionType_HitmanVisible;
        args->level = eInterestlevel_Suspicious;
        args->target = Alllevels_Perceptionconverter_savedHitman;
        args->info = ePerceptionInfo_TRESPASS;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Perceptionconverter_StorePerception_fc);
        return SC_CONTINUE;
    }
    case 2:
        ((PerceptionForwardArguments *)pFrame->m_pNextVariables)->perception = vars->savedPerception;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Guard_RespondToTrespassingHitman_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 10.0f;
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

void M05_M05_Donutguard_Imports(ScriptState *pSS) {
    M05_M05_Donutguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    M05_M05_Cameraguard_Imports(pSS);
    SF.Input(&pScriptVariables->colleague, sizeof(pScriptVariables->colleague));
    SF.Input(&pScriptVariables->cameraLookAt, sizeof(pScriptVariables->cameraLookAt));
    SF.Input(&pScriptVariables->door, sizeof(pScriptVariables->door));
    SF.Input(&pScriptVariables->closeDoorWaypoint, sizeof(pScriptVariables->closeDoorWaypoint));
    SF.Input(&pScriptVariables->primaryDisguiseSuit, sizeof(pScriptVariables->primaryDisguiseSuit));
    SF.Input(&pScriptVariables->allowedSuit0, sizeof(pScriptVariables->allowedSuit0));
    SF.Input(&pScriptVariables->allowedSuit1, sizeof(pScriptVariables->allowedSuit1));
    SF.Input(&pScriptVariables->allowedSuit2, sizeof(pScriptVariables->allowedSuit2));
    SF.Input(&pScriptVariables->allowedSuit3, sizeof(pScriptVariables->allowedSuit3));
}

f32 M05_M05_Donutguard_OfferDonutsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, pScriptVariables->donutBox);
        pScriptVariables->idleState = &Alllevels_Cameraguard_SitDownState;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_OfferDonutsState_run_Children;

f32 M05_M05_Donutguard_OfferDonutsState_run(ScriptState *pSS) {
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 turnResult;
    } DonutGuardState6Frame;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;

    enum { CallFrameSize = sizeof(M05_M05_Donutguard_OfferDonutsState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    M05_M05_Donutguard_Variables *vars = pSS->m_pScriptVariables;
    DonutGuardState6Frame *frame = (DonutGuardState6Frame *)pFrame;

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
    case 1: {
        REF owner = ScriptImports.Item__Getowner(vars->donutBox);
        if (owner == Alllevels_Perceptionconverter_savedHitman) {
            ((TurnToArguments *)pFrame->m_pNextVariables)->target = owner;
            ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
            ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_TurnToFaceObject_fc);
            return SC_CONTINUE;
        }
    }
stand_relaxed:
        {
            volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Basefunc_StartAnimationSegment_fc);
            return SC_CONTINUE;
        }
    case 2:
        frame->turnResult.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis)) {
            s32 suit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
            vars->currentHitmanSuit = suit;
            if (suit == vars->primaryDisguiseSuit) {
                ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, vars->donutBox);
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_FollowHitmanWithDonutsLongState;
                __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 3:
                goto stand_from_3;
            } else {
                ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, vars->donutBox);
                ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_FollowHitmanWithDonutsShortState;
                __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
                return SC_CONTINUE;
            case 4:
                goto stand_from_4;
            }
        }
stand_from_3:
stand_from_4:
        goto stand_relaxed;
    case 5: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 6: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 7: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Human_savedAnim_UpperBody_HeadLook;
        args->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 8:
        ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &Alllevels_Cameraguard_SitDownState;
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

void M05_M05_Donutguard_on_m05_donutsplaced(ScriptState *pSS, ZMSG msg, void *pData) {
    LocalVarEntry *stateFrame;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->donutsPlaced = 1;
    pScriptVariables->idleState = &M05_M05_Donutguard_PickUpDonutsState;
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Donutguard_WalkToDonutsState;
        __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    }
    SF.Free(stateFrame);
}

void M05_M05_Donutguard_on_perception(ScriptState *pSS, ZMSG msg, void *pData) {
    const ScriptPerception *payload = pData;
    LocalVarEntry *stateFrame;
    const SCRIPTCREATOR *parent;
    const SCRIPTCREATOR *handler;
    s32 perceptionType;
    void (*process)(ScriptState *, u16, void *);
    M05_M05_Donutguard_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    if (pScriptVariables->perception.level == eInterestlevel_Neutral) {
        perceptionType = payload->type;
        if (perceptionType == ePerceptionType_ItemVisible && payload->source == pScriptVariables->donutBox) {
            ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Donutguard_PickUpDonutsState;
            __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
        } else {
            if (perceptionType == ePerceptionType_HitmanVisible && ScriptImports.Item__Getowner(pScriptVariables->donutBox) == Alllevels_Perceptionconverter_savedHitman) {
                if (payload->level == eInterestlevel_Neutral) {
                    pScriptVariables->currentHitmanSuit = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
                    ScriptImports.Zhm3Actor__Makeitemvisible(pSS->m_rThis, pScriptVariables->donutBox);
                    if (pScriptVariables->currentHitmanSuit == pScriptVariables->primaryDisguiseSuit) {
                        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Donutguard_FollowHitmanWithDonutsLongState;
                        __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
                    } else {
                        ((ScriptStateChangeArguments *)stateFrame)->target = &M05_M05_Donutguard_FollowHitmanWithDonutsShortState;
                        __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
                    }
                }
            }
        }
    }
    if (pSS->m_pMessageHandler != NULL) {
        for (;;) {
            handler = pSS->m_pMessageHandler;
            parent = handler->m_pParentCreator;
            process = handler->ProcessMessage;
            pSS->m_pMessageHandler = parent;
            if (process != NULL) {
                process(pSS, msg, pData);
                break;
            }
            if (parent == NULL) {
                break;
            }
        }
    }
    SF.Free(stateFrame);
}

f32 M05_M05_Donutguard_EnterIdle(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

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
        if (pScriptVariables->donutGuardFlags & 1) {
            pScriptVariables->idleState = &M05_M05_Donutguard_WalkToDonutsState;
            __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_EnterIdle_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Guard_EnterIdle_fc);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M05_M05_Donutguard_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    int bHandled;

    bHandled = 1;
    switch (msg) {
    case MSG_m05_donutsplaced:
        M05_M05_Donutguard_on_m05_donutsplaced(pSS, msg, pData);
        return;
    case MSG_perception:
        M05_M05_Donutguard_on_perception(pSS, msg, pData);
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

f32 M05_M05_Donutguard_PickUpDonutsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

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
        pScriptVariables->idleState = &M05_M05_Donutguard_PickUpDonutsState;
        if (ScriptImports.Item__Getowner(pScriptVariables->donutBox) == pSS->m_rThis) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_PlaceDonutsOnTableState;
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

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    Alllevels_Human_PickUpItemWithLeftHand_Frame Alllevels_Human_PickUpItemWithLeftHand;
    Alllevels_Human_PlaySpeechLine_Frame Alllevels_Human_PlaySpeechLine;
    Alllevels_Human_TurnToFaceObject_Frame Alllevels_Human_TurnToFaceObject;
    Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame Alllevels_Perceptionconverter_LookAtIfNotAlready;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_PickUpDonutsState_run_Children;

f32 M05_M05_Donutguard_PickUpDonutsState_run(ScriptState *pSS) {
    typedef enum { ScriptReferenceNone = 0 } ScriptReference;
    typedef struct {
        u8 beforeReturnState[SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, idleState)];
        const STATECONTROLLER *returnState;
        u8 beforeDonutBox[SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, donutBox) - SC_MEMBER_OFFSET(M05_M05_Donutguard_Variables, approachSource)];
        ScriptReference donutBox;
    } DonutGuardVariables;
    typedef struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } FlagBits8;
    typedef struct {
        LocalVarEntry header;
        volatile FlagBits8 stepFlags;
        u8 pad15[3];
        s32 speechResult;
        s32 approachResult;
    } DonutGuardState7Frame;
    typedef struct {
        LocalVarEntry header;
        s32 moveResult;
        u8 runFollowUp : 1;
        u8 : 7;
        u8 pad19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    } ApproachArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        volatile struct { u8 quickTurn : 1; } options;
        u8 pad16[2];
        f32 timeout;
        volatile uptr target;
    } TurnToArguments;
    typedef struct {
        LocalVarEntry header;
        FlagBits8 result;
        u8 pad15[3];
        uptr item;
    } PickupItemArguments;
    typedef struct {
        LocalVarEntry header;
        uptr target;
    } LookAtArguments;
    typedef struct {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    } AnimPlayArguments;
    typedef struct {
        LocalVarEntry header;
        s32 result;
        const char *speechResource;
    } SpeechArguments;
    typedef char check_donutguard_state7_layout[(sizeof(void *) != 4 || (sizeof(DonutGuardVariables) == 0x318 && sizeof(DonutGuardState7Frame) == 0x20 && sizeof(ApproachArguments) == 0x24 && sizeof(TurnToArguments) == 0x20 && sizeof(PickupItemArguments) == 0x1C && sizeof(AnimPlayArguments) == 0x1C && sizeof(SpeechArguments) == 0x1C)) ? 1 : -1];

    enum { CallFrameSize = sizeof(M05_M05_Donutguard_PickUpDonutsState_run_Children) };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DonutGuardVariables *vars = pSS->m_pScriptVariables;
    DonutGuardState7Frame *frame = (DonutGuardState7Frame *)pFrame;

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
    case 1: {
        volatile ApproachArguments *args;
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -60.0f);
        args = (volatile ApproachArguments *)pFrame->m_pNextVariables;
        args->target = vars->donutBox;
        args->callback = NULL;
        args->runFollowUp = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2:
        frame->approachResult = ((const ApproachArguments *)pFrame->m_pNextVariables)->moveResult;
        ((TurnToArguments *)pFrame->m_pNextVariables)->target = vars->donutBox;
        ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
        ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_TurnToFaceObject_fc);
        return SC_CONTINUE;
    case 3:
        frame->stepFlags.b0 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((PickupItemArguments *)pFrame->m_pNextVariables)->item = vars->donutBox;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PickUpItemWithLeftHand_fc);
        return SC_CONTINUE;
    case 4:
        frame->stepFlags.b1 = ((const PickupItemArguments *)pFrame->m_pNextVariables)->result.b0;
        if (frame->stepFlags.b1) {
            vars->returnState = &M05_M05_Donutguard_PlaceDonutsOnTableState;
            if (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) != 0 ||
                ScriptImports.Zgeom__Getdistancetoobject(
                    pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 500.0f) {
                ((TurnToArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
                ((TurnToArguments *)pFrame->m_pNextVariables)->options.quickTurn = 0;
                ((TurnToArguments *)pFrame->m_pNextVariables)->timeout = 10.0f;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_TurnToFaceObject_fc);
                return SC_CONTINUE;
            }
        case 9:
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_PlaceDonutsOnTableState;
            __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 10:
            goto loop_from_2;
        } else {
            ((ScriptStateTransitionFrame *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_OfferDonutsState;
            __ob_rt_call_state(pSS, pFrame, 11, &__ob_rt_change_state);
            return SC_CONTINUE;
        case 11:
            goto loop_from_6;
        }
    case 5:
        frame->stepFlags.b2 = ((const TurnToArguments *)pFrame->m_pNextVariables)->result.b0;
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = Alllevels_Perceptionconverter_savedHitman;
        __ob_rt_call(pSS, pFrame, 6, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
    case 6: {
        volatile AnimPlayArguments *args = (volatile AnimPlayArguments *)pFrame->m_pNextVariables;
        args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        args->mode = ANIMCON_StopMatching | ANIMCON_Loop;
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    }
    case 7:
        ((SpeechArguments *)pFrame->m_pNextVariables)->speechResource =
            "/M05/Oneliners/FBIDonuts/M05_FBID_01FBIInA";
        __ob_rt_call(pSS, pFrame, 8, &Alllevels_Human_PlaySpeechLine_fc);
        return SC_CONTINUE;
    case 8:
        frame->speechResult = ((const SpeechArguments *)pFrame->m_pNextVariables)->result;
        ((LookAtArguments *)pFrame->m_pNextVariables)->target = 0;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Perceptionconverter_LookAtIfNotAlready_fc);
        return SC_CONTINUE;
loop_from_2:
loop_from_6:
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

f32 M05_M05_Donutguard_root_run(ScriptState *pSS) {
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
        __ob_rt_call(pSS, pFrame, 3, &M05_M05_Donutguard_root_enter_fc);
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

void M05_M05_Donutguard_StaticImports(ScriptState *pSS) {
}

void M05_M05_Donutguard_Initialize(void) {
}

f32 M05_M05_Donutguard_WalkToDonutsState_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->idleState = &M05_M05_Donutguard_PickUpDonutsState;
        pScriptVariables->donutsPlaced = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_WalkToDonutsState_run_Children;

f32 M05_M05_Donutguard_WalkToDonutsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M05_M05_Donutguard_WalkToDonutsState_run_Frame *vframe;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M05_M05_Donutguard_WalkToDonutsState_run_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Donutguard_WalkToDonutsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Donutguard_WalkToDonutsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zactor__Setstopdistance(pSS->m_rThis, -30.0f);
        {
            volatile Alllevels_Basefunc_WalkToWaypoint_Frame *args = (volatile Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables;
            args->target = (uptr)pScriptVariables->target4;
            args->followUp = NULL;
            args->runFollowUp = 0;
        }
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    case 2:
        vframe->result = ((Alllevels_Basefunc_WalkToWaypoint_Frame *)pFrame->m_pNextVariables)->result;
        {
            volatile Alllevels_Basefunc_StartAnimationSegment_Frame *args = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
            args->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
            args->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
        }
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Basefunc_StartAnimationSegment_fc);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 3.0f;
    case 4:
        ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_PickUpDonutsState;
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

void M05_M05_Donutguard_UnpackResources(ScriptState *pSS) {
}

void M05_M05_Donutguard_UnpackStaticResources(ScriptState *pSS) {
}

typedef union {
    Alllevels_Basefunc_StartAnimationSegment_Frame Alllevels_Basefunc_StartAnimationSegment;
    ScriptStateTransitionFrame stateChange;
} M05_M05_Donutguard_PlayStandAnimation_Children;

f32 M05_M05_Donutguard_PlayStandAnimation(ScriptState *pSS) {
    volatile Alllevels_Basefunc_StartAnimationSegment_Frame *next;
    LocalVarEntry *pFrame;
    LocalVarEntry *child;
    M05_M05_Donutguard_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M05_M05_Donutguard_PlayStandAnimation_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M05_M05_Donutguard_PlayStandAnimation_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile Alllevels_Basefunc_StartAnimationSegment_Frame *)pFrame->m_pNextVariables;
        next->clip = Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
        next->playbackMode = ANIMCON_StopMatching | ANIMCON_Loop;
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
        if (ScriptImports.Silevelcontrol__Isdooropen(pScriptVariables->door)) {
            ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M05_M05_Donutguard_CloseDoorState;
            __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
    case 6:
        pFrame->m_lFunctionIndex = 7;
        return 1.0f;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}
